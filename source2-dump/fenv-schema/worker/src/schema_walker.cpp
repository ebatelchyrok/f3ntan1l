/**
 * fenv-schema worker — live SchemaSystem walker (implementation)
 *
 * Every engine pointer dereference goes through `seh_memory.hpp`. The
 * enumeration logic mirrors the proven dezlock-dump walker:
 *
 *   1. `CSchemaSystemTypeScope::CUtlTSHash` at +0x0560 for classes;
 *   2. a probed CUtlTSHash for enums after the class hash;
 *   3. per-class layout detection (legacy vs current SchemaClassInfoData_t).
 *
 * Deliberate differences from the reference:
 *   - output is `WalkClass`/`WalkEnum`, converted to the project IR by
 *     `ir_builder.cpp`;
 *   - no field-offset query helpers are needed for a full dump;
 *   - every rejection is logged, so a build where the probe contract moved is
 *     diagnosable instead of silently producing an empty dump.
 */
#include "schema_walker.hpp"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <unordered_set>
#include <utility>

#include "module_list.hpp"
#include "seh_memory.hpp"
#include "worker_log.hpp"

namespace fenv::worker {
namespace {

// ---------------------------------------------------------------------------
// SchemaClassInfoData_t layout detection
// ---------------------------------------------------------------------------
//
// The engine changed this struct between builds. `detect_class_layout` decides
// per class which offsets apply:
//   legacy   size 0x18, fields 0x28, statics 0x30, bases 0x38
//   current  duplicate class-name pointer at 0x18, fields 0x30, bases 0x38,
//            no static-field array
struct ClassInfoLayout {
  std::uintptr_t size_of;
  std::uintptr_t field_count;
  std::uintptr_t static_field_count;
  std::uintptr_t metadata_count;
  std::uintptr_t base_count;
  std::uintptr_t fields;
  std::uintptr_t static_fields;
  std::uintptr_t bases;
  std::uintptr_t metadata;
};

constexpr ClassInfoLayout kLegacyClassLayout = {
    .size_of = 0x18,
    .field_count = 0x1C,
    .static_field_count = 0x1E,
    .metadata_count = 0x22,
    .base_count = 0x23,
    .fields = 0x28,
    .static_fields = 0x30,
    .bases = 0x38,
    .metadata = 0x48,
};

constexpr ClassInfoLayout kCurrentClassLayout = {
    .size_of = 0x20,
    .field_count = 0x24,
    .static_field_count = 0,
    .metadata_count = 0x26,
    .base_count = 0x29,
    .fields = 0x30,
    .static_fields = 0,
    .bases = 0x38,
    .metadata = 0x48,
};

// A current-layout class stores a second copy of its name at +0x18. In the
// legacy layout that offset holds m_nSizeOf/m_nFieldSize, which does not read
// as a pointer to a matching string (an unreadable address turns into
// "legacy" through SEH).
ClassLayout DetectClassLayout(std::uintptr_t class_info,
                              const char *class_name) {
  std::uintptr_t alternate_name = 0;
  const char *alternate = nullptr;
  if (ReadPtr(class_info + 0x18, alternate_name) && alternate_name != 0 &&
      ReadString(alternate_name, alternate) && alternate != nullptr &&
      std::strncmp(alternate, class_name, 128) == 0) {
    return ClassLayout::Current;
  }
  return ClassLayout::Legacy;
}

// ---------------------------------------------------------------------------
// SEH-isolated vtable calls
// ---------------------------------------------------------------------------

// CSchemaSystem::vtable[13] — FindTypeScopeForModule
void *CallFindTypeScope(void *schema_system, const char *module) {
  void *result = nullptr;
  __try {
    auto **vtable = *reinterpret_cast<std::uintptr_t ***>(schema_system);
    auto fn =
        reinterpret_cast<void *(__fastcall *)(void *, const char *, void *)>(
            vtable[kSchemaSystemFindTypeScopeSlot]);
    result = fn(schema_system, module, nullptr);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    result = nullptr;
  }
  return result;
}

// CSchemaSystemTypeScope::vtable[2] — FindDeclaredClass (out-param shape)
void *CallFindDeclaredClass(void *type_scope, const char *class_name) {
  void *result = nullptr;
  __try {
    auto **vtable = *reinterpret_cast<std::uintptr_t ***>(type_scope);
    auto fn =
        reinterpret_cast<void(__fastcall *)(void *, void **, const char *)>(
            vtable[kTypeScopeFindDeclaredClassSlot]);
    fn(type_scope, &result, class_name);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    result = nullptr;
  }
  return result;
}

// CSchemaType::vtable[3] — GetSizes
int CallSchemaTypeSize(void *schema_type) {
  int size = 0;
  __try {
    auto **vtable = *reinterpret_cast<std::uintptr_t ***>(schema_type);
    auto fn =
        reinterpret_cast<bool(__fastcall *)(void *, int *, std::uint8_t *)>(
            vtable[kSchemaTypeGetSizesSlot]);
    std::uint8_t unknown = 0;
    fn(schema_type, &size, &unknown);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    size = 0;
  }
  return size;
}

// ---------------------------------------------------------------------------
// Hash-node validators (SEH-isolated)
// ---------------------------------------------------------------------------

// A plausible CSchemaClassInfo*: name pointer at +0x08, class-style first
// character (uppercase or '_') and a printable run.
bool ValidateClassInfo(std::uintptr_t candidate) {
  __try {
    if (candidate < kMinValidAddress)
      return false;
    const std::uintptr_t name_ptr =
        *reinterpret_cast<const std::uintptr_t *>(candidate + 0x08);
    if (name_ptr < kMinValidAddress)
      return false;
    const char *name = reinterpret_cast<const char *>(name_ptr);
    const char first = name[0];
    if (first < 0x20 || first > 0x7E)
      return false;
    if (!((first >= 'A' && first <= 'Z') || first == '_'))
      return false;
    for (int i = 1; i < 4 && name[i] != '\0'; ++i) {
      const char c = name[i];
      if (c < 0x20 || c > 0x7E)
        return false;
    }
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

// A plausible SchemaEnumInfoData_t*: name pointer at +0x08, identifier-style
// first character (enums may start lowercase).
bool ValidateEnumInfo(std::uintptr_t candidate) {
  __try {
    if (candidate < kMinValidAddress)
      return false;
    const std::uintptr_t name_ptr =
        *reinterpret_cast<const std::uintptr_t *>(candidate + 0x08);
    if (name_ptr < kMinValidAddress)
      return false;
    const char *name = reinterpret_cast<const char *>(name_ptr);
    const char first = name[0];
    if (first < 0x20 || first > 0x7E)
      return false;
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z') ||
          first == '_'))
      return false;
    for (int i = 1; i < 4 && name[i] != '\0'; ++i) {
      const char c = name[i];
      if (c < 0x20 || c > 0x7E)
        return false;
    }
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

// ---------------------------------------------------------------------------
// CUtlTSHash V2 traversal
// ---------------------------------------------------------------------------
//
//   +0x00  CUtlMemoryPoolBase
//     +0x0C  m_BlocksAllocated (int32)
//     +0x10  m_PeakAlloc (int32)
//     +0x20  m_FreeBlocks.m_Head.Next (ptr)
//   +0x60  HashBucket_t[256] (0x18 each)
//     +0x08  m_pFirst
//     +0x10  m_pFirstUncommitted
//   HashFixedData_t: +0x00 key, +0x08 next, +0x10 data
std::uintptr_t ReadHashNodeData(std::uintptr_t node) {
  std::uintptr_t data = 0;
  if (!ReadPtr(node + kHashFrameDataOffset, data))
    return 0;
  return data;
}

std::uintptr_t ReadHashNodeNext(std::uintptr_t node) {
  std::uintptr_t next = 0;
  if (!ReadPtr(node + kHashFrameNextOffset, next))
    return 0;
  return next;
}

bool ProbeBucketAt(std::uintptr_t bucket, bool (*validator)(std::uintptr_t)) {
  __try {
    std::uintptr_t node =
        *reinterpret_cast<const std::uintptr_t *>(bucket + 0x10);
    if (node < kMinValidAddress) {
      node = *reinterpret_cast<const std::uintptr_t *>(bucket + 0x08);
      if (node < kMinValidAddress)
        return false;
    }
    const std::uintptr_t data =
        *reinterpret_cast<const std::uintptr_t *>(node + 0x10);
    return data >= kMinValidAddress && validator(data);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

std::uintptr_t FindBucketBase(std::uintptr_t hash_base,
                              bool (*validator)(std::uintptr_t),
                              const char *label) {
  // The pool header size varies between builds; probe the known candidates and
  // require several bucket hits so a coincidental pointer cannot win.
  static constexpr int kPoolSizes[] = {0x60, 0x28, 0x30, 0x38, 0x40, 0x48,
                                       0x50, 0x58, 0x68, 0x70, 0x78, 0x80,
                                       0x88, 0x90, 0x98, 0xA0};
  for (const int pool_size : kPoolSizes) {
    const std::uintptr_t candidate = hash_base + pool_size;
    int hits = 0;
    for (int bucket = 0; bucket < kHashBucketCount; ++bucket) {
      if (ProbeBucketAt(candidate + bucket * kHashBucketStride, validator)) {
        if (++hits >= 3) {
          LogLine("%s: bucket base at hash+0x%X (pool_size=0x%X)", label,
                  pool_size, pool_size);
          return candidate;
        }
      }
    }
  }
  return 0;
}

std::vector<std::uintptr_t>
CollectHashEntries(std::uintptr_t hash_base, bool (*validator)(std::uintptr_t),
                   const char *label) {
  std::vector<std::uintptr_t> results;
  std::unordered_set<std::uintptr_t> seen;

  std::int32_t blocks_allocated = 0;
  std::int32_t peak_alloc = 0;
  ReadI32(hash_base + 0x0C, blocks_allocated);
  ReadI32(hash_base + 0x10, peak_alloc);
  LogLine("%s: blocks_allocated=%d peak_alloc=%d", label, blocks_allocated,
          peak_alloc);

  if (blocks_allocated <= 0 && peak_alloc <= 0) {
    LogLine("%s: empty hash table", label);
    return results;
  }

  // Phase 1: committed bucket chains.
  const std::uintptr_t buckets = FindBucketBase(hash_base, validator, label);
  int bucket_entries = 0;
  if (buckets != 0) {
    for (int bucket = 0; bucket < kHashBucketCount; ++bucket) {
      const std::uintptr_t bucket_address =
          buckets + bucket * kHashBucketStride;
      for (const std::uintptr_t chain_offset : {0x10, 0x08}) {
        std::uintptr_t node = 0;
        if (!ReadPtr(bucket_address + chain_offset, node))
          continue;

        int chain_length = 0;
        while (node >= kMinValidAddress && chain_length < 4096) {
          ++chain_length;
          const std::uintptr_t data = ReadHashNodeData(node);
          if (data >= kMinValidAddress && validator(data)) {
            if (seen.insert(data).second) {
              results.push_back(data);
              ++bucket_entries;
            }
          }
          node = ReadHashNodeNext(node);
        }
        if (chain_length > 0)
          break;
      }
    }
  }
  LogLine("%s: phase 1 (buckets) found %d entries", label, bucket_entries);

  // Phase 2: free-list chain. V1 keeps the head at +0x18, V2 at +0x20.
  int free_entries = 0;
  for (const std::uintptr_t free_offset : {0x18, 0x20, 0x28}) {
    std::uintptr_t node = 0;
    if (!ReadPtr(hash_base + free_offset, node))
      continue;
    if (node < kMinValidAddress)
      continue;

    std::uintptr_t first_data = 0;
    if (!ReadPtr(node + 0x10, first_data))
      continue;
    if (first_data < kMinValidAddress || !validator(first_data))
      continue;

    LogLine("%s: free-list head at pool+0x%X", label, free_offset);
    int chain_length = 0;
    while (node >= kMinValidAddress && chain_length < 100000) {
      ++chain_length;
      std::uintptr_t data = 0;
      if (ReadPtr(node + 0x10, data) && data >= kMinValidAddress &&
          validator(data)) {
        if (seen.insert(data).second) {
          results.push_back(data);
          ++free_entries;
        }
      }
      std::uintptr_t next = 0;
      if (!ReadPtr(node + 0x00, next))
        break;
      if (next == node)
        break;
      node = next;
    }
    break; // first plausible free-list head wins
  }

  if (free_entries > 0)
    LogLine("%s: phase 2 (free list) found %d additional entries", label,
            free_entries);
  LogLine("%s: total %d unique entries", label,
          static_cast<int>(results.size()));
  return results;
}

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

std::string ModuleStem(const char *module_name) {
  std::string stem = module_name ? module_name : "";
  const auto dot = stem.rfind('.');
  if (dot != std::string::npos)
    stem.resize(dot);
  return stem;
}

bool EqualsIgnoreCase(const std::string &left, const std::string &right) {
  if (left.size() != right.size())
    return false;
  for (std::size_t i = 0; i < left.size(); ++i) {
    if (std::tolower(static_cast<unsigned char>(left[i])) !=
        std::tolower(static_cast<unsigned char>(right[i]))) {
      return false;
    }
  }
  return true;
}

bool EqualsIgnoreCase(const std::string &left, const char *right) {
  return right != nullptr && EqualsIgnoreCase(left, std::string(right));
}

// Reads the module name a schema record claims. Returns false when the field is
// missing (treated as "belongs to this module" by the caller).
bool ReadRecordModule(std::uintptr_t record, std::string &out) {
  std::uintptr_t module_ptr = 0;
  if (!ReadPtr(record + 0x10, module_ptr) || module_ptr < kMinValidAddress)
    return false;
  const char *text = nullptr;
  if (!ReadString(module_ptr, text) || text == nullptr)
    return false;
  out.assign(text);
  return true;
}

bool RecordBelongsToModule(std::uintptr_t record, const char *module_name,
                           const std::string &module_stem) {
  std::string record_module;
  if (!ReadRecordModule(record, record_module))
    return true; // unreadable: do not throw away a class we can resolve
  if (EqualsIgnoreCase(record_module, module_name))
    return true;
  if (!module_stem.empty() && EqualsIgnoreCase(record_module, module_stem))
    return true;
  return false;
}

void AppendMetadata(std::uintptr_t metadata_ptr, std::int16_t count,
                    std::vector<std::string> &out) {
  if (metadata_ptr < kMinValidAddress || count <= 0 || count >= 64)
    return;
  out.reserve(out.size() + static_cast<std::size_t>(count));
  for (std::int16_t index = 0; index < count; ++index) {
    const std::uintptr_t entry = metadata_ptr + index * kMetadataEntryStride;
    std::uintptr_t name_ptr = 0;
    if (!ReadPtr(entry, name_ptr) || name_ptr < kMinValidAddress)
      continue;
    const char *name = nullptr;
    if (!ReadString(name_ptr, name) || name == nullptr || name[0] == '\0')
      continue;
    out.emplace_back(name);
  }
}

void AppendFields(std::uintptr_t fields_ptr, std::int16_t count,
                  bool static_fields, std::vector<WalkField> &out) {
  if (fields_ptr < kMinValidAddress || count <= 0 || count >= 4096)
    return;
  out.reserve(out.size() + static_cast<std::size_t>(count));

  for (std::int16_t index = 0; index < count; ++index) {
    const std::uintptr_t field_address = fields_ptr + index * kClassFieldStride;

    WalkField field;

    std::uintptr_t name_ptr = 0;
    if (!ReadPtr(field_address + 0x00, name_ptr) ||
        name_ptr < kMinValidAddress) {
      continue;
    }
    const char *name = nullptr;
    if (!ReadString(name_ptr, name) || name == nullptr || name[0] == '\0')
      continue;
    field.name = name;

    std::uintptr_t type_ptr = 0;
    if (ReadPtr(field_address + 0x08, type_ptr) &&
        type_ptr >= kMinValidAddress) {
      std::uintptr_t type_name_ptr = 0;
      if (ReadPtr(type_ptr + 0x08, type_name_ptr) &&
          type_name_ptr >= kMinValidAddress) {
        const char *type_name = nullptr;
        if (ReadString(type_name_ptr, type_name) && type_name != nullptr)
          field.type = type_name;
      }
      field.size = CallSchemaTypeSize(reinterpret_cast<void *>(type_ptr));
    }

    if (static_fields) {
      // +0x10 is m_pInstance, a process-specific global address, not an
      // offset. It is deliberately dropped. Its metadata block overlaps the
      // pointer's upper half, so it is not read (same decision as the
      // reference walker).
      field.offset = 0;
    } else {
      std::int32_t offset = 0;
      ReadI32(field_address + 0x10, offset);
      field.offset = offset;

      std::int16_t metadata_count = 0;
      std::uintptr_t metadata_ptr = 0;
      ReadI16(field_address + 0x14, metadata_count);
      ReadPtr(field_address + 0x18, metadata_ptr);
      AppendMetadata(metadata_ptr, metadata_count, field.metadata);
    }

    out.push_back(std::move(field));
  }
}

} // namespace

// ---------------------------------------------------------------------------
// SchemaWalker
// ---------------------------------------------------------------------------

SchemaWalker::SchemaWalker(void *schema_system)
    : schema_system_(schema_system) {}

void *SchemaWalker::FindTypeScope(const char *module) const {
  if (schema_system_ == nullptr || module == nullptr)
    return nullptr;
  return CallFindTypeScope(schema_system_, module);
}

void *SchemaWalker::FindDeclaredClass(void *type_scope,
                                      const char *class_name) const {
  if (type_scope == nullptr || class_name == nullptr)
    return nullptr;
  return CallFindDeclaredClass(type_scope, class_name);
}

bool SchemaWalker::HasClass(const std::string &module,
                            const std::string &name) const {
  return class_index_.find(module + "::" + name) != class_index_.end();
}

const WalkClass *SchemaWalker::FindClass(const std::string &module,
                                         const std::string &name) const {
  const auto it = class_index_.find(module + "::" + name);
  if (it == class_index_.end())
    return nullptr;
  return &classes_[it->second];
}

void SchemaWalker::InsertClass(const std::string &module,
                               const std::string &key_name, WalkClass &&value) {
  const std::string key = module + "::" + key_name;
  if (class_index_.find(key) != class_index_.end())
    return;
  class_index_.emplace(key, classes_.size());
  classes_.push_back(std::move(value));
}

void SchemaWalker::InsertEnum(const std::string &module, WalkEnum &&value) {
  const std::string key = module + "::" + value.name;
  if (enum_index_.find(key) != enum_index_.end())
    return;
  enum_index_.emplace(key, enums_.size());
  enums_.push_back(std::move(value));
}

bool SchemaWalker::ResolveClass(void *class_info, const char *module_name,
                                WalkClass &out) const {
  if (class_info == nullptr || module_name == nullptr)
    return false;

  const std::uintptr_t ci = reinterpret_cast<std::uintptr_t>(class_info);

  std::uintptr_t name_ptr = 0;
  if (!ReadPtr(ci + 0x08, name_ptr) || name_ptr < kMinValidAddress)
    return false;
  const char *name = nullptr;
  if (!ReadString(name_ptr, name) || name == nullptr || name[0] == '\0')
    return false;

  out = WalkClass{};
  out.name = name;
  out.module = module_name;

  const ClassLayout layout = DetectClassLayout(ci, name);
  out.layout = layout;
  const ClassInfoLayout &offsets =
      layout == ClassLayout::Current ? kCurrentClassLayout : kLegacyClassLayout;

  std::int32_t size = 0;
  ReadI32(ci + offsets.size_of, size);
  out.size = size;

  std::int16_t field_count = 0;
  std::uintptr_t fields_ptr = 0;
  ReadI16(ci + offsets.field_count, field_count);
  ReadPtr(ci + offsets.fields, fields_ptr);
  AppendFields(fields_ptr, field_count, /*static_fields=*/false, out.fields);

  std::int8_t base_count = 0;
  std::uintptr_t bases_ptr = 0;
  ReadI8(ci + offsets.base_count, base_count);
  ReadPtr(ci + offsets.bases, bases_ptr);
  if (bases_ptr >= kMinValidAddress && base_count > 0 && base_count < 32) {
    out.bases.reserve(static_cast<std::size_t>(base_count));
    for (std::int8_t index = 0; index < base_count; ++index) {
      const std::uintptr_t entry = bases_ptr + index * kBaseClassStride;

      std::int32_t base_offset = 0;
      ReadI32(entry + 0x00, base_offset);

      std::uintptr_t base_class = 0;
      ReadPtr(entry + 0x08, base_class);
      if (base_class < kMinValidAddress)
        continue;

      std::uintptr_t base_name_ptr = 0;
      if (!ReadPtr(base_class + 0x08, base_name_ptr) ||
          base_name_ptr < kMinValidAddress) {
        continue;
      }
      const char *base_name = nullptr;
      if (!ReadString(base_name_ptr, base_name) || base_name == nullptr ||
          base_name[0] == '\0') {
        continue;
      }
      out.bases.push_back(WalkBase{base_name, base_offset, base_class});
    }
  }

  if (offsets.static_fields != 0) {
    std::int16_t static_count = 0;
    std::uintptr_t static_fields_ptr = 0;
    ReadI16(ci + offsets.static_field_count, static_count);
    ReadPtr(ci + offsets.static_fields, static_fields_ptr);
    AppendFields(static_fields_ptr, static_count, /*static_fields=*/true,
                 out.static_fields);
  }

  std::int16_t class_metadata_count = 0;
  std::uintptr_t class_metadata_ptr = 0;
  ReadI16(ci + offsets.metadata_count, class_metadata_count);
  ReadPtr(ci + offsets.metadata, class_metadata_ptr);
  AppendMetadata(class_metadata_ptr, class_metadata_count, out.metadata);

  return true;
}

bool SchemaWalker::ResolveEnum(void *enum_info, const char *module_name,
                               WalkEnum &out) const {
  if (enum_info == nullptr || module_name == nullptr)
    return false;

  const std::uintptr_t ei = reinterpret_cast<std::uintptr_t>(enum_info);

  std::uintptr_t name_ptr = 0;
  if (!ReadPtr(ei + 0x08, name_ptr) || name_ptr < kMinValidAddress)
    return false;
  const char *name = nullptr;
  if (!ReadString(name_ptr, name) || name == nullptr || name[0] == '\0')
    return false;

  out = WalkEnum{};
  out.name = name;
  out.module = module_name;

  std::int8_t size = 0;
  ReadI8(ei + 0x18, size);
  out.size = size;

  std::int16_t enumerator_count = 0;
  std::uintptr_t enumerators_ptr = 0;
  ReadI16(ei + 0x1C, enumerator_count);
  ReadPtr(ei + 0x20, enumerators_ptr);

  if (enumerators_ptr >= kMinValidAddress && enumerator_count > 0 &&
      enumerator_count < 4096) {
    out.values.reserve(static_cast<std::size_t>(enumerator_count));
    for (std::int16_t index = 0; index < enumerator_count; ++index) {
      const std::uintptr_t entry = enumerators_ptr + index * kEnumeratorStride;

      std::uintptr_t value_name_ptr = 0;
      if (!ReadPtr(entry + 0x00, value_name_ptr) ||
          value_name_ptr < kMinValidAddress) {
        continue;
      }
      const char *value_name = nullptr;
      if (!ReadString(value_name_ptr, value_name) || value_name == nullptr ||
          value_name[0] == '\0') {
        continue;
      }

      EnumValueIR value;
      value.name = value_name;
      if (!ReadI64(entry + 0x08, value.value))
        continue;
      out.values.push_back(std::move(value));
    }
  }

  return true;
}

bool SchemaWalker::EnumerateClasses(void *type_scope, const char *module_name) {
  const std::uintptr_t scope = reinterpret_cast<std::uintptr_t>(type_scope);
  const std::uintptr_t class_hash = scope + kTypeScopeClassHashOffset;
  const std::string stem = ModuleStem(module_name);

  const std::string label = std::string(module_name) + " classes";
  const std::vector<std::uintptr_t> entries =
      CollectHashEntries(class_hash, ValidateClassInfo, label.c_str());

  int classes_found = 0;
  int skipped_cross_module = 0;
  for (const std::uintptr_t class_info : entries) {
    if (!RecordBelongsToModule(class_info, module_name, stem)) {
      ++skipped_cross_module;
      continue;
    }
    WalkClass resolved;
    if (ResolveClass(reinterpret_cast<void *>(class_info), module_name,
                     resolved)) {
      const std::string resolved_name = resolved.name;
      const bool known = HasClass(module_name, resolved_name);
      InsertClass(module_name, resolved_name, std::move(resolved));
      if (!known)
        ++classes_found;
    }
  }

  if (skipped_cross_module > 0) {
    LogLine("%s: skipped %d cross-module entries", module_name,
            skipped_cross_module);
  }

  // Phase 2: base classes referenced from a class but absent from the hash.
  // They may be server-side classes, so the same module check applies.
  int discovered = 0;
  bool found_new = true;
  while (found_new) {
    found_new = false;

    std::vector<std::pair<std::uintptr_t, std::string>> pending;
    for (const WalkClass &walked : classes_) {
      if (walked.module != module_name)
        continue;
      for (const WalkBase &base : walked.bases) {
        if (base.class_info == 0 || base.name.empty())
          continue;
        if (HasClass(module_name, base.name))
          continue;
        pending.emplace_back(base.class_info, base.name);
      }
    }

    for (const auto &[class_info, base_name] : pending) {
      if (HasClass(module_name, base_name))
        continue;
      if (!RecordBelongsToModule(class_info, module_name, stem))
        continue;

      WalkClass resolved;
      if (!ResolveClass(reinterpret_cast<void *>(class_info), module_name,
                        resolved)) {
        continue;
      }
      InsertClass(module_name, base_name, std::move(resolved));
      found_new = true;
      ++discovered;
    }
  }

  if (discovered > 0)
    LogLine("%s: +%d base classes discovered via m_pClass", module_name,
            discovered);

  classes_found += discovered;
  LogLine("%s: %d classes from hash table and base discovery", module_name,
          classes_found);
  return classes_found > 0;
}

bool SchemaWalker::EnumerateEnums(void *type_scope, const char *module_name) {
  const std::uintptr_t scope = reinterpret_cast<std::uintptr_t>(type_scope);

  // The class CUtlTSHash spans 0x0560..0x1DE0 (pool + 256 buckets). The enum
  // hash lives after it on V2 builds; the legacy V1 offset is kept as a
  // fallback. The list matches the proven walker.
  static constexpr int kEnumOffsets[] = {
      0x1DD0, 0x1DD8, 0x1DE0, 0x1DE8, 0x1DF0, 0x1DF8, 0x1E00, 0x1E08,
      0x1E10, 0x1E18, 0x1E20, 0x1E28, 0x1E30, 0x1E38, 0x1E40, 0x1E48,
      0x1E50, 0x0BE8, 0x0BF0, 0x0BF8, 0x0C00, 0x0C08, 0x0C10,
  };

  const std::string label = std::string(module_name) + " enums";

  const auto harvest = [&](const std::vector<std::uintptr_t> &entries) {
    int enums_found = 0;
    for (const std::uintptr_t enum_info : entries) {
      WalkEnum resolved;
      if (!ResolveEnum(reinterpret_cast<void *>(enum_info), module_name,
                       resolved)) {
        continue;
      }
      const std::string name = resolved.name;
      const bool known = enum_index_.find(std::string(module_name) +
                                          "::" + name) != enum_index_.end();
      InsertEnum(module_name, std::move(resolved));
      if (!known)
        ++enums_found;
    }
    return enums_found;
  };

  for (const int candidate : kEnumOffsets) {
    const std::uintptr_t hash_base = scope + candidate;

    std::int32_t blocks_allocated = 0;
    std::int32_t peak_alloc = 0;
    if (!ReadI32(hash_base + 0x0C, blocks_allocated))
      continue;
    if (!ReadI32(hash_base + 0x10, peak_alloc))
      continue;
    if (blocks_allocated < 0 || blocks_allocated > 100000)
      continue;
    if (peak_alloc <= 0 || peak_alloc > 100000)
      continue;

    const std::vector<std::uintptr_t> entries =
        CollectHashEntries(hash_base, ValidateEnumInfo, label.c_str());
    if (entries.empty())
      continue;

    LogLine("%s: enum CUtlTSHash at scope+0x%X", module_name,
            static_cast<unsigned>(candidate));
    const int enums_found = harvest(entries);
    LogLine("%s: %d enums resolved", module_name, enums_found);
    return enums_found > 0;
  }

  // Broader scan for builds that moved the enum hash further out.
  for (int offset = 0x1D00; offset <= 0x2800; offset += 8) {
    const std::uintptr_t hash_base = scope + offset;

    std::int32_t blocks_allocated = 0;
    if (!ReadI32(hash_base + 0x0C, blocks_allocated))
      continue;
    if (blocks_allocated <= 0 || blocks_allocated > 100000)
      continue;
    if (FindBucketBase(hash_base, ValidateEnumInfo, label.c_str()) == 0)
      continue;

    const std::vector<std::uintptr_t> entries =
        CollectHashEntries(hash_base, ValidateEnumInfo, label.c_str());
    LogLine("%s: enum CUtlTSHash discovered at scope+0x%X", module_name,
            static_cast<unsigned>(offset));
    const int enums_found = harvest(entries);
    LogLine("%s: %d enums resolved", module_name, enums_found);
    return enums_found > 0;
  }

  LogLine("%s: enum CUtlTSHash not found", module_name);
  return false;
}

bool SchemaWalker::WalkScope(void *type_scope, const char *module_name) {
  if (type_scope == nullptr || module_name == nullptr)
    return false;

  LogLine("walking %s (scope=%p)", module_name, type_scope);
  const bool classes_ok = EnumerateClasses(type_scope, module_name);
  const bool enums_ok = EnumerateEnums(type_scope, module_name);
  return classes_ok || enums_ok;
}

int SchemaWalker::WalkAllModules() {
  if (schema_system_ == nullptr) {
    LogLine("no SchemaSystem interface; nothing to walk");
    return 0;
  }

  const std::vector<LoadedModule> loaded = ListLoadedModules();
  LogLine("scanning %d loaded modules for schema scopes",
          static_cast<int>(loaded.size()));

  int dumped = 0;
  for (const LoadedModule &module : loaded) {
    void *scope = FindTypeScope(module.name.c_str());
    if (scope == nullptr)
      continue;

    // FindTypeScopeForModule returns a default/shared scope for unknown names.
    // Only accept a scope whose own name buffer matches the module.
    const std::uintptr_t scope_address =
        reinterpret_cast<std::uintptr_t>(scope);
    const char *scope_name = nullptr;
    if (!ReadString(scope_address + kTypeScopeNameOffset, scope_name) ||
        scope_name == nullptr || scope_name[0] == '\0') {
      continue;
    }
    if (!EqualsIgnoreCase(module.name, scope_name))
      continue;

    LogLine("found schema scope for %s", module.name.c_str());
    if (WalkScope(scope, module.name.c_str())) {
      modules_.push_back(module.name);
      ++dumped;
    }
  }

  LogLine("dumped %d modules with schema data", dumped);
  return dumped;
}

} // namespace fenv::worker
