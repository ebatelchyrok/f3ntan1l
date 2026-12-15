/**
 * fenv-schema worker — live SchemaSystem walker (implementation)
 *
 * Every engine pointer dereference goes through `seh_memory.hpp`. Offsets come
 * from `schema_abi.hpp`, which mirrors `docs/ida_contracts/schema_abi_full.md`:
 *
 *   1. `CSchemaSystemTypeScope::CUtlTSHash` at +0x560 for classes;
 *   2. the enum `CUtlTSHash` at +0x1DD0 (same pool/bucket/node geometry);
 *   3. one `SchemaClassInfoData_t` layout (+0x20 size, +0x24 field count,
 *      +0x26 static-metadata count, +0x30 fields, +0x38 bases, +0x48 metadata).
 *
 * There is no second/legacy class layout (§4.4) and nothing is probed for: the
 * bucket array is at hash+0x60 and the enum hash at scope+0x1DD0.
 *
 * Output is `WalkClass`/`WalkEnum`, converted to the project IR by
 * `ir_builder.cpp`. Every rejection is logged so a build where the contract
 * moved is diagnosable instead of silently producing an empty dump.
 */
#include "schema_walker.hpp"

#include <cctype>
#include <cstdint>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "module_list.hpp"
#include "schema_abi.hpp"
#include "schema_probe.hpp"
#include "seh_memory.hpp"
#include "worker_log.hpp"

namespace fenv::worker {
namespace {

namespace abi = schema_abi;

// Safety limits applied to engine-supplied counts before iterating. The
// verified field types are narrower (uint16 fields, uint8 bases); these bounds
// only reject values that cannot be a real registration.
constexpr std::int16_t kMaxFieldCount = 4096;
constexpr std::int8_t kMaxBaseCount = 32;
constexpr std::int16_t kMaxMetadataCount = 64;
constexpr std::int16_t kMaxEnumeratorCount = 4096;
constexpr int kMaxHashChainLength = 4096;
constexpr std::int32_t kMaxHashElements = 1'000'000;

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
            vtable[abi::kSchemaSystemFindTypeScopeSlot]);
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
            vtable[abi::kTypeScopeFindDeclaredClassSlot]);
    fn(type_scope, &result, class_name);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    result = nullptr;
  }
  return result;
}

// CSchemaType::vtable[3] — GetSizes (contract §8.2)
int CallSchemaTypeSize(void *schema_type) {
  int size = 0;
  __try {
    auto **vtable = *reinterpret_cast<std::uintptr_t ***>(schema_type);
    auto fn =
        reinterpret_cast<bool(__fastcall *)(void *, int *, std::uint8_t *)>(
            vtable[abi::kSchemaTypeGetSizesSlot]);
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
    const std::uintptr_t name_ptr = *reinterpret_cast<const std::uintptr_t *>(
        candidate + abi::kClassInfoNameOffset);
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
    const std::uintptr_t name_ptr = *reinterpret_cast<const std::uintptr_t *>(
        candidate + abi::kEnumInfoNameOffset);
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
// CUtlTSHash traversal (contract §7, corrected against live evidence)
// ---------------------------------------------------------------------------
//
//   +0x00  CUtlMemoryPoolBase; committed element count at +0x0C
//   +0x60  HashBucket[256] (0x18 each): lock, m_pFirst, m_pFirstUncommitted
//   node (0x18): +0x00 hash (next when uncommitted), +0x08 m_pNext, +0x10 value
//
// Insertion prepends, so a bucket chain runs from its head towards the oldest
// node, whose `m_pNext` is null. The chain is anchored at `+0x10`
// (`m_pFirstUncommitted`); `+0x08` is the committed head of the same list.
//
// This is the correction that the first live dump forced: the original walk
// started at `+0x10` but stopped as soon as it reached the `+0x08` node, which
// is the *first* element of the chain when both pointers are equal — so exactly
// one node per bucket was collected (256 of 7116 pool elements for client.dll,
// i.e. 288 classes instead of ~8k). Both anchors are now walked and merged, so
// either orientation of the two pointers yields the full chain, and a chain is
// bounded by a visited set (cycle) plus a hard node cap.
//
// Phase 2 walks the pool's free/uncommitted chain (`hash+0x18..0x28`, linked
// through the node's `+0x00`, data still at `+0x10`), which holds allocated
// entries that are not present in any bucket chain.
std::uintptr_t ReadHashNodeData(std::uintptr_t node) {
  std::uintptr_t data = 0;
  if (!ReadPtr(node + abi::kHashNodeValueOffset, data))
    return 0;
  return data;
}

std::uintptr_t ReadHashNodeNext(std::uintptr_t node) {
  std::uintptr_t next = 0;
  if (!ReadPtr(node + abi::kHashNodeNextOffset, next))
    return 0;
  return next;
}

struct HashWalkLimits {
  int max_nodes = 400000;
  std::size_t max_entries = kMaxHashElements;
};

struct HashWalkStats {
  int buckets = 0;
  int chain_nodes = 0;
  int truncated_chains = 0;
  int free_entries = 0;
  int budget_exhausted = 0;
  int unreadable = 0;
};

std::vector<std::uintptr_t>
CollectHashEntries(std::uintptr_t hash_base, bool (*validator)(std::uintptr_t),
                   const char *label,
                   const HashWalkLimits &limits = HashWalkLimits{},
                   HashWalkStats *out_stats = nullptr, bool log = true) {
  std::vector<std::uintptr_t> results;
  std::unordered_set<std::uintptr_t> seen;
  HashWalkStats stats;

  std::int32_t element_count = 0;
  if (!ReadI32(hash_base + abi::kHashElementCountOffset, element_count)) {
    if (log)
      LogLine("%s: element count at hash+0x%X is unreadable", label,
              static_cast<unsigned>(abi::kHashElementCountOffset));
    if (out_stats != nullptr)
      *out_stats = stats;
    return results;
  }
  std::int32_t peak_alloc = 0;
  (void)ReadI32(hash_base + abi::kHashElementCountOffset + 4, peak_alloc);
  if (element_count <= 0 && peak_alloc <= 0) {
    if (log)
      LogLine("%s: empty hash table", label);
    if (out_stats != nullptr)
      *out_stats = stats;
    return results;
  }
  if (element_count > 0 &&
      static_cast<std::size_t>(element_count) <= limits.max_entries)
    results.reserve(static_cast<std::size_t>(element_count));

  int nodes_visited = 0;
  const std::uintptr_t buckets = hash_base + abi::kHashBucketsOffset;
  for (std::uintptr_t index = 0; index < abi::kHashBucketCount; ++index) {
    const std::uintptr_t bucket = buckets + index * abi::kHashBucketStride;

    // Per-bucket cycle guard: the two anchors usually share one chain.
    std::unordered_set<std::uintptr_t> chain_nodes;
    bool bucket_had_chain = false;

    for (const std::uintptr_t chain_offset :
         {abi::kHashBucketChainHeadOffset, abi::kHashBucketFirstOffset}) {
      std::uintptr_t node = 0;
      if (!ReadPtr(bucket + chain_offset, node)) {
        ++stats.unreadable;
        continue;
      }
      if (node < kMinValidAddress)
        continue;

      int chain_length = 0;
      while (node >= kMinValidAddress && chain_length < kMaxHashChainLength) {
        if (!chain_nodes.insert(node).second)
          break; // cycle or second anchor re-entering the same chain
        ++chain_length;
        ++nodes_visited;
        ++stats.chain_nodes;
        bucket_had_chain = true;

        const std::uintptr_t data = ReadHashNodeData(node);
        if (data >= kMinValidAddress && validator(data)) {
          if (seen.insert(data).second) {
            results.push_back(data);
            if (results.size() >= limits.max_entries)
              break;
          }
        }
        if (results.size() >= limits.max_entries)
          break;

        const std::uintptr_t next = ReadHashNodeNext(node);
        if (next == 0 || next == node)
          break;
        node = next;
      }
      if (chain_length >= kMaxHashChainLength) {
        ++stats.truncated_chains;
        if (log)
          LogLine("%s: bucket %u chain truncated at %d nodes", label,
                  static_cast<unsigned>(index), chain_length);
      }
      if (results.size() >= limits.max_entries)
        break;
      if (nodes_visited >= limits.max_nodes) {
        ++stats.budget_exhausted;
        break;
      }
    }
    if (bucket_had_chain)
      ++stats.buckets;
    if (nodes_visited >= limits.max_nodes ||
        results.size() >= limits.max_entries)
      break;
  }

  // Phase 2: uncommitted/free chain. The node's `+0x00` is reused as the link;
  // the payload is still at `+0x10`.
  if (results.size() < limits.max_entries && nodes_visited < limits.max_nodes) {
    for (const std::uintptr_t free_offset :
         {abi::kHashFreeListOffsetV2, abi::kHashFreeListOffsetV1,
          abi::kHashFreeListOffsetAlt}) {
      std::uintptr_t head = 0;
      if (!ReadPtr(hash_base + free_offset, head) || head < kMinValidAddress)
        continue;
      const std::uintptr_t first_data = ReadHashNodeData(head);
      if (first_data < kMinValidAddress || !validator(first_data))
        continue;

      if (log)
        LogLine("%s: free/uncommitted chain at pool+0x%X", label,
                static_cast<unsigned>(free_offset));
      std::unordered_set<std::uintptr_t> free_nodes;
      std::uintptr_t node = head;
      int chain_length = 0;
      while (node >= kMinValidAddress && chain_length < kMaxHashChainLength) {
        if (!free_nodes.insert(node).second)
          break;
        ++chain_length;
        ++nodes_visited;
        const std::uintptr_t data = ReadHashNodeData(node);
        if (data >= kMinValidAddress && validator(data) &&
            seen.insert(data).second) {
          results.push_back(data);
          ++stats.free_entries;
          if (results.size() >= limits.max_entries)
            break;
        }
        std::uintptr_t next = 0;
        if (!ReadPtr(node + 0x00, next) || next == 0 || next == node)
          break;
        node = next;
      }
      break; // the first plausible free chain is the pool's
    }
  }

  if (out_stats != nullptr)
    *out_stats = stats;
  if (element_count > 0 &&
      static_cast<std::int32_t>(results.size()) < element_count) {
    if (log)
      LogLine("%s: collected %d of %d pool elements (%d chain nodes, %d free, "
              "%d truncated, %d unreadable)",
              label, static_cast<int>(results.size()), element_count,
              stats.chain_nodes, stats.free_entries, stats.truncated_chains,
              stats.unreadable);
  } else {
    if (log)
      LogLine("%s: %d entries (%d chain nodes, %d free)", label,
              static_cast<int>(results.size()), stats.chain_nodes,
              stats.free_entries);
  }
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

// Copies an engine-owned name into `out`. The characters are read inside the
// SEH guard (`ReadStringCopy`), so no std::string is ever built from a raw
// pointer that may be unterminated or straddle an unmapped page. Rejects empty
// and non-printable strings.
bool ReadNameCopy(std::uintptr_t address, std::string &out) {
  char buffer[kMaxStringLength + 1] = {};
  if (!ReadStringCopy(address, buffer, sizeof(buffer)))
    return false;
  out.assign(buffer);
  return true;
}

// Reads the project string a schema record was registered for (+0x10 in both
// records, contract §4/§5). Returns false when the field is missing (treated as
// "belongs to this module" by the caller).
bool ReadRecordProject(std::uintptr_t record, std::string &out) {
  std::uintptr_t project_ptr = 0;
  if (!ReadPtr(record + abi::kClassInfoProjectOffset, project_ptr) ||
      project_ptr < kMinValidAddress)
    return false;
  return ReadNameCopy(project_ptr, out);
}

bool RecordBelongsToProject(std::uintptr_t record, const char *module_name,
                            const std::string &module_stem) {
  std::string record_project;
  if (!ReadRecordProject(record, record_project))
    return true; // unreadable: do not throw away a class we can resolve
  if (EqualsIgnoreCase(record_project, module_name))
    return true;
  if (!module_stem.empty() && EqualsIgnoreCase(record_project, module_stem))
    return true;
  return false;
}

void AppendMetadata(std::uintptr_t metadata_ptr, std::int16_t count,
                    std::vector<std::string> &out) {
  if (metadata_ptr < kMinValidAddress || count <= 0 ||
      count >= kMaxMetadataCount) {
    return;
  }
  out.reserve(out.size() + static_cast<std::size_t>(count));
  for (std::int16_t index = 0; index < count; ++index) {
    const std::uintptr_t entry =
        metadata_ptr + index * abi::kMetadataEntryStride;
    std::uintptr_t name_ptr = 0;
    if (!ReadPtr(entry + abi::kMetadataEntryNameOffset, name_ptr) ||
        name_ptr < kMinValidAddress) {
      continue;
    }
    std::string name;
    if (!ReadNameCopy(name_ptr, name))
      continue;
    out.push_back(std::move(name));
  }
}

void AppendFields(std::uintptr_t fields_ptr, std::int16_t count,
                  std::vector<WalkField> &out) {
  if (fields_ptr < kMinValidAddress || count <= 0 || count > kMaxFieldCount)
    return;
  out.reserve(out.size() + static_cast<std::size_t>(count));

  for (std::int16_t index = 0; index < count; ++index) {
    const std::uintptr_t field_address =
        fields_ptr + index * abi::kClassFieldStride;

    WalkField field;

    std::uintptr_t name_ptr = 0;
    if (!ReadPtr(field_address + abi::kClassFieldNameOffset, name_ptr) ||
        name_ptr < kMinValidAddress) {
      continue;
    }
    if (!ReadNameCopy(name_ptr, field.name))
      continue;

    std::uintptr_t type_ptr = 0;
    if (ReadPtr(field_address + abi::kClassFieldTypeOffset, type_ptr) &&
        type_ptr >= kMinValidAddress) {
      std::uintptr_t type_name_ptr = 0;
      if (ReadPtr(type_ptr + abi::kSchemaTypeNameOffset, type_name_ptr) &&
          type_name_ptr >= kMinValidAddress) {
        ReadNameCopy(type_name_ptr, field.type);
      }
      field.size = CallSchemaTypeSize(reinterpret_cast<void *>(type_ptr));
    }

    std::int32_t offset = 0;
    ReadI32(field_address + abi::kClassFieldOffsetOffset, offset);
    field.offset = offset;

    std::int16_t metadata_count = 0;
    std::uintptr_t metadata_ptr = 0;
    ReadI16(field_address + abi::kClassFieldMetadataCountOffset,
            metadata_count);
    ReadPtr(field_address + abi::kClassFieldMetadataOffset, metadata_ptr);
    AppendMetadata(metadata_ptr, metadata_count, field.metadata);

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

  // P0 live probe (docs/dota_internals/README.md §0): B = P - 8 with
  // qword[B] == 0 pre-registration and qword[B+8] == name, then the §0 slice
  // (size/count/align/fields/bases/scope/flags) under SEH. Any drift skips the
  // record with a counted reason; nothing downstream sees a fallback value.
  schema_probe::ProbeResult probe;
  const char *probe_reason = "unreachable";
  if (!schema_probe::ProbeClassRecord(ci, probe, probe_reason)) {
    ++probe_skips_;
    LogLine("probe skip %s: %s",
            module_name != nullptr ? module_name : "<null>", probe_reason);
    return false;
  }

  std::uintptr_t name_ptr = 0;
  if (!ReadPtr(ci + abi::kClassInfoNameOffset, name_ptr) ||
      name_ptr < kMinValidAddress) {
    return false;
  }

  out = WalkClass{};
  if (!ReadNameCopy(name_ptr, out.name))
    return false;
  out.module = module_name;
  // One verified layout (§4.4): no duplicate-name probe, no legacy table.
  out.layout = ClassLayout::Current;

  std::int32_t size = 0;
  ReadI32(ci + abi::kClassInfoSizeOffset, size);
  out.size = size;

  std::int8_t align = 0;
  ReadI8(ci + abi::kClassInfoAlignOffset, align);
  out.align = align;

  std::int16_t field_count = 0;
  std::uintptr_t fields_ptr = 0;
  ReadI16(ci + abi::kClassInfoFieldCountOffset, field_count);
  ReadPtr(ci + abi::kClassInfoFieldsOffset, fields_ptr);
  AppendFields(fields_ptr, field_count, out.fields);

  std::int8_t base_count = 0;
  std::uintptr_t bases_ptr = 0;
  ReadI8(ci + abi::kClassInfoBaseClassCountOffset, base_count);
  ReadPtr(ci + abi::kClassInfoBaseClassesOffset, bases_ptr);
  if (bases_ptr >= kMinValidAddress && base_count > 0 &&
      base_count <= kMaxBaseCount) {
    out.bases.reserve(static_cast<std::size_t>(base_count));
    for (std::int8_t index = 0; index < base_count; ++index) {
      const std::uintptr_t entry = bases_ptr + index * abi::kBaseClassStride;

      std::int32_t base_offset = 0;
      ReadI32(entry + abi::kBaseClassOffsetOffset, base_offset);

      std::uintptr_t base_class = 0;
      ReadPtr(entry + abi::kBaseClassInfoOffset, base_class);
      if (base_class < kMinValidAddress)
        continue;

      std::uintptr_t base_name_ptr = 0;
      if (!ReadPtr(base_class + abi::kClassInfoNameOffset, base_name_ptr) ||
          base_name_ptr < kMinValidAddress) {
        continue;
      }
      std::string base_name;
      if (!ReadNameCopy(base_name_ptr, base_name))
        continue;
      out.bases.push_back(WalkBase{base_name, base_offset, base_class});
    }
  }

  std::int16_t class_metadata_count = 0;
  std::uintptr_t class_metadata_ptr = 0;
  ReadI16(ci + abi::kClassInfoStaticMetadataCountOffset, class_metadata_count);
  ReadPtr(ci + abi::kClassInfoStaticMetadataOffset, class_metadata_ptr);
  AppendMetadata(class_metadata_ptr, class_metadata_count, out.metadata);

  return true;
}

bool SchemaWalker::ResolveEnum(void *enum_info, const char *module_name,
                               WalkEnum &out) const {
  if (enum_info == nullptr || module_name == nullptr)
    return false;

  const std::uintptr_t ei = reinterpret_cast<std::uintptr_t>(enum_info);

  std::uintptr_t name_ptr = 0;
  if (!ReadPtr(ei + abi::kEnumInfoNameOffset, name_ptr) ||
      name_ptr < kMinValidAddress) {
    return false;
  }

  out = WalkEnum{};
  if (!ReadNameCopy(name_ptr, out.name))
    return false;
  out.module = module_name;

  std::int8_t size = 0;
  ReadI8(ei + abi::kEnumInfoByteSizeOffset, size);
  out.size = size;

  std::int16_t enumerator_count = 0;
  std::uintptr_t enumerators_ptr = 0;
  ReadI16(ei + abi::kEnumInfoEnumeratorCountOffset, enumerator_count);
  ReadPtr(ei + abi::kEnumInfoEnumeratorsOffset, enumerators_ptr);

  if (enumerators_ptr >= kMinValidAddress && enumerator_count > 0 &&
      enumerator_count <= kMaxEnumeratorCount) {
    out.values.reserve(static_cast<std::size_t>(enumerator_count));
    for (std::int16_t index = 0; index < enumerator_count; ++index) {
      const std::uintptr_t entry =
          enumerators_ptr + index * abi::kEnumeratorStride;

      std::uintptr_t value_name_ptr = 0;
      if (!ReadPtr(entry + abi::kEnumeratorNameOffset, value_name_ptr) ||
          value_name_ptr < kMinValidAddress) {
        continue;
      }
      EnumValueIR value;
      if (!ReadNameCopy(value_name_ptr, value.name))
        continue;
      if (!ReadI64(entry + abi::kEnumeratorValueOffset, value.value))
        continue;
      out.values.push_back(std::move(value));
    }
  }

  std::int16_t metadata_count = 0;
  std::uintptr_t metadata_ptr = 0;
  ReadI16(ei + abi::kEnumInfoStaticMetadataCountOffset, metadata_count);
  ReadPtr(ei + abi::kEnumInfoStaticMetadataOffset, metadata_ptr);
  AppendMetadata(metadata_ptr, metadata_count, out.metadata);

  return true;
}

bool SchemaWalker::EnumerateClasses(void *type_scope, const char *module_name) {
  const std::uintptr_t scope = reinterpret_cast<std::uintptr_t>(type_scope);
  const std::uintptr_t class_hash = scope + abi::kTypeScopeClassHashOffset;
  const std::string stem = ModuleStem(module_name);

  const std::string label = std::string(module_name) + " classes";
  HashWalkStats walk_stats;
  const std::vector<std::uintptr_t> entries =
      CollectHashEntries(class_hash, ValidateClassInfo, label.c_str(),
                         HashWalkLimits{}, &walk_stats);

  int classes_found = 0;
  int skipped_cross_project = 0;
  for (const std::uintptr_t class_info : entries) {
    if (!RecordBelongsToProject(class_info, module_name, stem)) {
      ++skipped_cross_project;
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

  if (skipped_cross_project > 0) {
    LogLine("%s: skipped %d cross-project entries", module_name,
            skipped_cross_project);
  }

  // Phase 2: base classes referenced from a class but absent from the hash.
  // They may be server-side classes, so the same project check applies.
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
      if (!RecordBelongsToProject(class_info, module_name, stem))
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
  LogLine("%s: %d classes from hash table and base discovery (%d probe skips; "
          "%d buckets, %d chain nodes, %d free, %d truncated)",
          module_name, classes_found, probe_skips_, walk_stats.buckets,
          walk_stats.chain_nodes, walk_stats.free_entries,
          walk_stats.truncated_chains);
  return classes_found > 0;
}

bool SchemaWalker::EnumerateEnums(void *type_scope, const char *module_name) {
  const std::uintptr_t scope = reinterpret_cast<std::uintptr_t>(type_scope);
  const std::string label = std::string(module_name) + " enums";

  // The enum container is a second CUtlTSHash after the class one, at a
  // build-dependent offset (the class hash's own bucket array ends around
  // +0x1DE0). Probe the documented candidates and keep the container that
  // yields the most validated enum bindings: the first live dump showed a
  // hardcoded +0x1DD0 resolving only 7 of client.dll's 119 enums, because it
  // read a smaller overlapping structure.
  struct Selection {
    std::uintptr_t offset = 0;
    std::int32_t blocks = 0;
    std::int32_t peak = 0;
    std::vector<std::uintptr_t> entries;
  } best;
  std::size_t best_count = 0;
  // Probing must stay cheap even when a candidate has a plausible header but a
  // corrupt chain: each candidate gets a small node budget and the whole search
  // a hard total.
  constexpr int kPerCandidateNodes = 50000;
  constexpr int kTotalProbeNodes = 1000000;
  int probed_nodes = 0;

  const auto consider = [&](std::uintptr_t offset) {
    const std::uintptr_t hash_base = scope + offset;
    std::int32_t blocks = 0;
    std::int32_t peak = 0;
    if (!ReadI32(hash_base + abi::kHashElementCountOffset, blocks) ||
        !ReadI32(hash_base + abi::kHashElementCountOffset + 4, peak))
      return;
    if (blocks < 1 || blocks > 100000 || peak < blocks || peak > 100000)
      return;
    HashWalkLimits limits;
    limits.max_nodes = kPerCandidateNodes;
    limits.max_entries = 8192;
    HashWalkStats walk_stats;
    std::vector<std::uintptr_t> entries =
        CollectHashEntries(hash_base, ValidateEnumInfo, label.c_str(), limits,
                           &walk_stats, /*log=*/false);
    probed_nodes += walk_stats.chain_nodes + walk_stats.free_entries;
    // Coherence gate: a real container resolves roughly as many bindings as it
    // declares allocated. A mis-aligned offset that lands inside another
    // structure's pool declares a count that its "buckets" cannot back.
    if (static_cast<std::int64_t>(entries.size()) * 2 + 16 <
        static_cast<std::int64_t>(blocks))
      return;
    if (entries.size() > best_count) {
      best_count = entries.size();
      best.offset = offset;
      best.blocks = blocks;
      best.peak = peak;
      best.entries = std::move(entries);
    }
  };

  for (const std::uintptr_t candidate : abi::kEnumHashCandidates) {
    if (probed_nodes >= kTotalProbeNodes)
      break;
    consider(candidate);
  }
  if (best.entries.empty()) {
    // Somewhere the documented offsets are all wrong: scan the region after
    // the class hash for a container that both looks like a pool and yields
    // validated enum bindings.
    LogLine("%s: no enum hash at known offsets, scanning scope+0x%X..0x%X",
            module_name, static_cast<unsigned>(abi::kEnumHashScanFirst),
            static_cast<unsigned>(abi::kEnumHashScanLast));
    for (std::uintptr_t offset = abi::kEnumHashScanFirst;
         offset <= abi::kEnumHashScanLast; offset += 8) {
      if (probed_nodes >= kTotalProbeNodes)
        break;
      consider(offset);
    }
  }

  if (best.entries.empty()) {
    LogLine("%s: no enum bindings found for %s", label.c_str(), module_name);
    return false;
  }
  LogLine("%s: enum CUtlTSHash at scope+0x%X (blocks=%d peak=%d, %d entries)",
          module_name, static_cast<unsigned>(best.offset), best.blocks,
          best.peak, static_cast<int>(best.entries.size()));

  int enums_found = 0;
  for (const std::uintptr_t enum_info : best.entries) {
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

  LogLine("%s: %d enums resolved", module_name, enums_found);
  return enums_found > 0;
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
    std::string scope_name;
    if (!ReadNameCopy(scope_address + abi::kTypeScopeNameOffset, scope_name))
      continue;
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
