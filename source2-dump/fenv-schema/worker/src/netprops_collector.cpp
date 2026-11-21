/**
 * fenv-schema worker — live flattened-serializer (netprops) collector
 *
 * Implementation notes:
 *   - every engine read goes through `seh_memory.hpp`;
 *   - the two encoder vtable calls live in tiny SEH-isolated helpers with no
 *     unwindable objects (MSVC C2712);
 *   - the page snapshot copies pointers under the page's shared SRWLOCK and
 *     drops the lock before walking serializer objects, so the engine's
 *     writers are never blocked for the length of the dump;
 *   - pointer de-duplication and a per-chain cycle guard make the walk
 *     terminate even on a corrupted `+0x20` chain.
 */
#include "netprops_collector.hpp"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "netprops_abi.hpp"
#include "seh_memory.hpp"
#include "worker_log.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

namespace fenv::worker {
namespace {

namespace abi = netprops_abi;

using CreateInterfaceFn = void *(*)(const char *, int *);

// Bounds applied to engine-supplied counts before iterating. The verified
// record width is narrower; these only reject values that cannot be a real
// registration.
constexpr std::int32_t kMaxFieldsPerSerializer = 0x4000;
constexpr std::uintptr_t kMaxPermutationDepth = 64;
constexpr std::size_t kMaxNodes = 1u << 20;
constexpr std::size_t kStringCapacity = kMaxStringLength + 1;

// ---------------------------------------------------------------------------
// SEH-isolated engine access
// ---------------------------------------------------------------------------

// Reads one page's count and entry-array pointer under its shared SRWLOCK.
// The lock is always released, including when the page itself faults.
bool ReadPageSnapshot(std::uintptr_t page, std::uint16_t &count,
                      std::uintptr_t &entries) {
  __try {
    auto *lock = reinterpret_cast<SRWLOCK *>(page + abi::kPageLockOffset);
    AcquireSRWLockShared(lock);
    __try {
      count = *reinterpret_cast<const std::uint16_t *>(page +
                                                       abi::kPageCountOffset);
      entries = *reinterpret_cast<const std::uintptr_t *>(
          page + abi::kPageEntriesOffset);
    } __finally {
      ReleaseSRWLockShared(lock);
    }
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

// Encoder vtable slot +0x10 (contract §8.1): returns the encoder name. The
// argument list is INFERRED there; the call is therefore SEH-guarded and its
// result is re-validated as a printable engine string.
bool CallEncoderName(std::uintptr_t function, std::uintptr_t self,
                     std::uintptr_t &out) {
  __try {
    auto fn = reinterpret_cast<const char *(*)(void *)>(function);
    const char *name = fn(reinterpret_cast<void *>(self));
    out = reinterpret_cast<std::uintptr_t>(name);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

// Encoder vtable slot +0x18 (contract §8.1): packed range probe. Low 12 bits
// are the bit count and `>>12` is `encode_flags`. Return convention VERIFIED,
// argument list INFERRED, so the caller sanity-checks the value.
bool CallEncoderRange(std::uintptr_t function, std::uintptr_t self,
                      std::int32_t variant, std::int32_t &packed) {
  float range[8] = {};
  __try {
    auto fn = reinterpret_cast<std::int32_t (*)(void *, float *, std::int32_t)>(
        function);
    packed = fn(reinterpret_cast<void *>(self), range, variant);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

// ---------------------------------------------------------------------------
// Record readers
// ---------------------------------------------------------------------------

// A `CBufferString`-shaped pair: non-zero size dword at `size_offset`, pointer
// at `ptr_offset` (`+0x80/+0x88` name, `+0x90/+0x98` type; §6).
bool ReadSizedString(std::uintptr_t object, std::uintptr_t size_offset,
                     std::uintptr_t ptr_offset, char *buffer,
                     std::size_t capacity) {
  buffer[0] = '\0';
  std::uint32_t length = 0;
  if (!ReadU32(object + size_offset, length) || length == 0)
    return false;
  std::uintptr_t text = 0;
  if (!ReadPtr(object + ptr_offset, text))
    return false;
  return ReadStringCopy(text, buffer, capacity);
}

// Field name: sized name at +0x80/+0x88, fallback short name at +0x08.
bool ReadFieldName(std::uintptr_t object, char *buffer, std::size_t capacity) {
  if (ReadSizedString(object, abi::kFieldSerializerNameSizeOffset,
                      abi::kFieldSerializerNamePtrOffset, buffer, capacity))
    return true;
  std::uintptr_t text = 0;
  if (!ReadPtr(object + abi::kFieldSerializerShortNameOffset, text))
    return false;
  return ReadStringCopy(text, buffer, capacity);
}

// Field type: sized type at +0x90/+0x98, fallback pointer at +0xB0 (§9.2).
bool ReadFieldType(std::uintptr_t object, char *buffer, std::size_t capacity) {
  if (ReadSizedString(object, abi::kFieldSerializerTypeSizeOffset,
                      abi::kFieldSerializerTypePtrOffset, buffer, capacity))
    return true;
  std::uintptr_t text = 0;
  if (!ReadPtr(object + abi::kFieldSerializerTypeFallbackOffset, text))
    return false;
  return ReadStringCopy(text, buffer, capacity);
}

// Send-node / user-group name: `serializer+0xA8` is an array of owning
// `CUtlString*` slots; the slot is dereferenced once (§9.2).
bool ReadUserGroupName(std::uintptr_t names_array, std::uint8_t index,
                       char *buffer, std::size_t capacity) {
  buffer[0] = '\0';
  if (names_array < kMinValidAddress)
    return false;
  std::uintptr_t slot = 0;
  if (!ReadPtr(names_array + sizeof(std::uintptr_t) * index, slot) ||
      slot < kMinValidAddress)
    return false;
  std::uintptr_t text = 0;
  if (!ReadPtr(slot, text) || text < kMinValidAddress)
    return false;
  return ReadStringCopy(text, buffer, capacity);
}

// First `ChangeCallback_t` of `fieldSerializer+0x68` (§6.1).
bool ReadFirstChangeCallback(std::uintptr_t object, char *buffer,
                             std::size_t capacity, std::uint32_t &tag,
                             bool &truncated) {
  buffer[0] = '\0';
  tag = 0;
  truncated = false;
  std::uintptr_t vector = 0;
  if (!ReadPtr(object + abi::kFieldSerializerCallbacksOffset, vector) ||
      vector < kMinValidAddress)
    return false;
  std::int32_t count = 0;
  std::uintptr_t data = 0;
  if (!ReadI32(vector + abi::kVectorCountOffset, count) || count <= 0 ||
      !ReadPtr(vector + abi::kVectorDataOffset, data) ||
      data < kMinValidAddress)
    return false;
  truncated = count > 1;
  std::uintptr_t text = 0;
  if (ReadPtr(data + abi::kChangeCallbackNameOffset, text))
    (void)ReadStringCopy(text, buffer, capacity);
  std::int32_t raw_tag = 0;
  if (ReadI32(data + abi::kChangeCallbackTagOffset, raw_tag))
    tag = static_cast<std::uint32_t>(raw_tag);
  return buffer[0] != '\0';
}

// Encoder name plus the packed range probe (§8.1).
void ReadEncoder(std::uintptr_t object, std::uint8_t variant, char *buffer,
                 std::size_t capacity, std::uint32_t &bit_count,
                 std::uint32_t &encode_flags, NetpropsStats &stats) {
  buffer[0] = '\0';
  bit_count = 0;
  encode_flags = 0;

  std::uintptr_t encoder = 0;
  if (!ReadPtr(object + abi::kFieldSerializerEncoderOffset, encoder) ||
      encoder < kMinValidAddress)
    return;
  std::uintptr_t vtable = 0;
  if (!ReadPtr(encoder, vtable) || vtable < kMinValidAddress)
    return;

  std::uintptr_t name_function = 0;
  if (ReadPtr(vtable + abi::kEncoderNameSlot, name_function) &&
      name_function >= kMinValidAddress) {
    std::uintptr_t text = 0;
    if (!CallEncoderName(name_function, encoder, text) ||
        !ReadStringCopy(text, buffer, capacity))
      buffer[0] = '\0';
  }
  if (buffer[0] == '\0') {
    // Without a readable name the vtable shape is not confirmed, so the range
    // probe is not attempted either.
    ++stats.encoder_unavailable;
    ++stats.bitcount_unavailable;
    return;
  }

  std::uintptr_t range_function = 0;
  if (!ReadPtr(vtable + abi::kEncoderRangeSlot, range_function) ||
      range_function < kMinValidAddress) {
    ++stats.bitcount_unavailable;
    return;
  }
  // `variant` is the field's `+0xC9` byte (0xFF = none), the same value the
  // emit path uses when it addresses the variant base. The probe argument list
  // is INFERRED (§8.1); a fault or an implausible result only zeroes bit_count.
  std::int32_t packed = 0;
  if (!CallEncoderRange(range_function, encoder,
                        static_cast<std::int32_t>(variant), packed)) {
    ++stats.bitcount_unavailable;
    return;
  }
  const std::int32_t bits = packed & abi::kBitCountMask;
  if (bits > abi::kMaxBitCount) {
    ++stats.bitcount_unavailable;
    return;
  }
  bit_count = static_cast<std::uint32_t>(bits);
  // The emit path zeroes `encode_flags` for a full-width field (§8.1).
  encode_flags =
      bits == abi::kFullWidthBitCount
          ? 0u
          : static_cast<std::uint32_t>((packed >> abi::kEncodeFlagsShift) &
                                       abi::kEncodeFlagsMask);
}

} // namespace

NetpropsCollector::NetpropsCollector(void *singleton) : singleton_(singleton) {}

void *NetpropsCollector::ResolveSingleton() {
  const HMODULE module = ::GetModuleHandleA(kModuleName);
  if (module == nullptr) {
    LogLine("netprops: %s is not loaded", kModuleName);
    return nullptr;
  }
  const auto create_interface = reinterpret_cast<CreateInterfaceFn>(
      ::GetProcAddress(module, "CreateInterface"));
  if (create_interface == nullptr) {
    LogLine("netprops: %s has no CreateInterface export", kModuleName);
    return nullptr;
  }
  int error = 1;
  void *singleton = create_interface(kInterfaceName, &error);
  if (singleton == nullptr || error != 0) {
    LogLine("netprops: %s unavailable (error=%d)", kInterfaceName, error);
    return nullptr;
  }
  LogLine("netprops: %s = %p", kInterfaceName, singleton);
  return singleton;
}

void NetpropsCollector::SnapshotSerializers(std::vector<std::uintptr_t> &out) {
  const auto base = reinterpret_cast<std::uintptr_t>(singleton_);
  for (std::uintptr_t page_index = 0; page_index < abi::kPageCount;
       ++page_index) {
    const std::uintptr_t page =
        base + abi::kPagesBaseOffset + abi::kPageStride * page_index;
    std::uint16_t count = 0;
    std::uintptr_t entries = 0;
    if (!ReadPageSnapshot(page, count, entries)) {
      ++stats_.page_errors;
      continue;
    }
    if (count == 0)
      continue;
    ++stats_.pages;
    if (entries < kMinValidAddress) {
      ++stats_.invalid_serializers;
      continue;
    }
    for (std::uint16_t index = 0; index < count; ++index) {
      std::uintptr_t serializer = 0;
      if (!ReadPtr(entries + abi::kEntryStride * index +
                       abi::kEntrySerializerOffset,
                   serializer)) {
        ++stats_.invalid_serializers;
        continue;
      }
      ++stats_.page_entries;
      if (serializer < kMinValidAddress) {
        ++stats_.invalid_serializers;
        continue;
      }
      out.push_back(serializer);
    }
  }
}

void NetpropsCollector::WalkSerializer(std::uintptr_t serializer,
                                       std::vector<fenv::NetpropIR> &rows) {
  char serializer_name[kStringCapacity] = {};
  std::uintptr_t name_text = 0;
  if (!ReadPtr(serializer + abi::kSerializerNameOffset, name_text) ||
      !ReadStringCopy(name_text, serializer_name, sizeof(serializer_name))) {
    ++stats_.invalid_serializers;
    return;
  }

  std::int32_t field_count = 0;
  if (!ReadI32(serializer + abi::kSerializerFieldCountOffset, field_count) ||
      field_count < 0 || field_count > kMaxFieldsPerSerializer) {
    ++stats_.invalid_serializers;
    return;
  }
  std::uintptr_t fields = 0;
  if (field_count > 0 &&
      (!ReadPtr(serializer + abi::kSerializerFieldsOffset, fields) ||
       fields < kMinValidAddress)) {
    ++stats_.invalid_serializers;
    return;
  }

  std::int32_t version = 0;
  if (!ReadI32(serializer + abi::kSerializerVersionOffset, version))
    version = 0;

  std::uintptr_t names_array = 0;
  if (!ReadPtr(serializer + abi::kSerializerSendNodeNamesOffset, names_array))
    names_array = 0;

  for (std::int32_t index = 0; index < field_count; ++index) {
    abi::FieldRecord record{};
    if (!ReadBytes(fields + abi::kFieldRecordStride * index, &record,
                   abi::kFieldRecordStride)) {
      ++stats_.invalid_fields;
      continue;
    }
    const std::uintptr_t object = record.m_pFieldSerializer;
    if (object < kMinValidAddress) {
      ++stats_.invalid_fields;
      continue;
    }

    char field_name[kStringCapacity] = {};
    if (!ReadFieldName(object, field_name, sizeof(field_name))) {
      ++stats_.unreadable_strings;
      ++stats_.invalid_fields;
      continue;
    }

    char field_type[kStringCapacity] = {};
    if (!ReadFieldType(object, field_type, sizeof(field_type)))
      ++stats_.unreadable_strings;

    std::uint32_t priority = 0;
    std::int16_t raw_priority = 0;
    if (ReadI16(object + abi::kFieldSerializerPriorityOffset, raw_priority)) {
      priority = static_cast<std::uint16_t>(raw_priority) & abi::kPriorityMask;
    }

    std::int32_t offset_delta = 0;
    (void)ReadI32(object + abi::kFieldSerializerOffsetDeltaOffset,
                  offset_delta);

    std::uint8_t flags = 0;
    (void)ReadBytes(object + abi::kFieldSerializerFlagsOffset, &flags,
                    sizeof(flags));
    std::uint8_t variant = 0xFF;
    (void)ReadBytes(object + abi::kFieldSerializerVariantIndexOffset, &variant,
                    sizeof(variant));

    char encoder[kStringCapacity] = {};
    std::uint32_t bit_count = 0;
    std::uint32_t encode_flags = 0;
    ReadEncoder(object, variant, encoder, sizeof(encoder), bit_count,
                encode_flags, stats_);

    char user_group[kStringCapacity] = {};
    if (!ReadUserGroupName(names_array, record.m_nSendNodeIndex, user_group,
                           sizeof(user_group)))
      ++stats_.user_group_missing;

    char callback[kStringCapacity] = {};
    std::uint32_t callback_tag = 0;
    bool callback_truncated = false;
    (void)ReadFirstChangeCallback(object, callback, sizeof(callback),
                                  callback_tag, callback_truncated);
    if (callback_truncated)
      ++stats_.callback_truncated;

    fenv::NetpropIR row;
    row.module = kModuleName;
    row.table = serializer_name;
    row.name = field_name;
    row.type = field_type;
    row.offset = record.m_nStorageOffset;
    row.flags = flags;
    row.path = std::string(serializer_name) + "." + field_name;
    row.bit_count = bit_count;
    row.encode_flags = encode_flags;
    row.priority = priority;
    row.encoder = encoder;
    row.user_group = user_group;
    row.offset_delta = offset_delta;
    row.serializer_version = version;
    row.change_callback = callback;
    row.change_tag = callback_tag;
    row.group_index = record.m_nUserGroupIndex;
    row.polymorphic_count =
        record.m_nPolymorphicCount > 0 ? record.m_nPolymorphicCount : 0;
    rows.push_back(std::move(row));
    ++stats_.fields;
  }
}

bool NetpropsCollector::Collect(std::vector<fenv::NetpropIR> &rows) {
  stats_ = NetpropsStats{};
  if (singleton_ == nullptr)
    return false;

  std::vector<std::uintptr_t> roots;
  SnapshotSerializers(roots);

  const std::size_t rows_before = rows.size();
  std::unordered_set<std::uintptr_t> visited;
  visited.reserve(std::min<std::size_t>(roots.size() * 2 + 1, kMaxNodes));

  for (const std::uintptr_t root : roots) {
    std::uintptr_t node = root;
    std::vector<std::uintptr_t> chain;
    for (std::uintptr_t depth = 0; node != 0; ++depth) {
      if (depth >= kMaxPermutationDepth) {
        ++stats_.truncated_chains;
        break;
      }
      if (std::find(chain.begin(), chain.end(), node) != chain.end()) {
        ++stats_.cycles;
        break;
      }
      chain.push_back(node);
      if (!visited.insert(node).second) {
        ++stats_.duplicate_entries;
        break; // this chain was already emitted from another root
      }
      if (visited.size() > kMaxNodes) {
        ++stats_.truncated_chains;
        break;
      }
      ++stats_.serializers;
      if (depth > 0)
        ++stats_.permutations;
      WalkSerializer(node, rows);

      std::uintptr_t next = 0;
      if (!ReadPtr(node + abi::kSerializerNextOffset, next))
        break;
      node = next;
    }
  }

  stats_.rows = static_cast<int>(rows.size() - rows_before);
  return stats_.rows > 0;
}

} // namespace fenv::worker
