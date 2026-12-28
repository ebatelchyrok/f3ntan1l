/**
 * fenv-walker-self-test — compile-time-safe validation of the live worker
 *
 * There is no injector yet, so the walker is driven against synthetic images in
 * this process's memory:
 *
 *   - a fake CSchemaSystemTypeScope with the two CUtlTSHash tables from the
 *     verified contract (one bucket with a two-node chain), a cross-project
 * entry that must be skipped, a base class reachable only through m_pClass,
 *     class/field/enum metadata and two enums;
 *   - a fake vtable table for `CSchemaSystem::vtable[13]`,
 *     `CSchemaSystemTypeScope::vtable[2]` and `CSchemaType::vtable[3]`, so the
 *     real SEH call wrappers execute;
 *   - a minimal MSVC x64 PE image with TypeDescriptor/COL/CHD/BCA records and a
 *     vtable, to exercise the RTTI scanner end to end.
 *
 * The resulting `fenv::DumpIR` is serialized twice and checked for shape,
 * counters, determinism and the presence of every ported feature.
 */
#include "fenv/ir.hpp"

#include <utility/Module.hpp>
#include <utility/RTTI.hpp>
#include <utility/Scan.hpp>

#include "ir_builder.hpp"
#include "ir_json.hpp"
#include "convars_collector.hpp"
#include "encoding.hpp"
#include "game_probes.hpp"
#include "globals_collector.hpp"
#include "netprops_abi.hpp"
#include "netprops_collector.hpp"
#include "pattern_scan.hpp"
#include "probe_patterns.hpp"
#include "rtti_scan.hpp"
#include "schema_abi.hpp"
#include "schema_probe.hpp"
#include "schema_walker.hpp"
#include "seh_memory.hpp"
#include "wire_capture.hpp"
#include "worker_log.hpp"
#include "worker_paths.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

using fenv::worker::CreateInterfaceStatus;
using fenv::worker::DocumentedInterfaces;
using fenv::worker::GlobalsCollector;
using fenv::worker::GlobalsHost;
using fenv::worker::GlobalsStats;
using fenv::worker::InterfaceSpec;
using fenv::worker::InterfaceSpecsAreValid;
using fenv::worker::LoadedModule;
using fenv::worker::RttiClass;
using fenv::worker::RttiRecord;
using fenv::worker::SchemaWalker;
using fenv::worker::WalkClass;
using fenv::worker::WalkEnum;
using fenv::worker::WalkField;

// ---------------------------------------------------------------------------
// Checker
// ---------------------------------------------------------------------------

struct Checker {
  int passed = 0;
  int failed = 0;

  void Check(bool ok, const std::string &what,
             const std::string &detail = std::string()) {
    std::string line = std::string(ok ? "[PASS] " : "[FAIL] ") + what;
    if (!detail.empty())
      line += " (" + detail + ")";
    std::printf("%s\n", line.c_str());
    if (ok) {
      ++passed;
    } else {
      ++failed;
    }
  }

  int ExitCode() const { return failed == 0 ? 0 : 1; }
};

// ---------------------------------------------------------------------------
// Synthetic image
// ---------------------------------------------------------------------------

class FakeImage {
public:
  explicit FakeImage(std::size_t size) : bytes_(size, 0) {}

  std::uintptr_t base() const {
    return reinterpret_cast<std::uintptr_t>(bytes_.data());
  }
  std::size_t size() const { return bytes_.size(); }
  std::uint8_t *data() { return bytes_.data(); }

  template <typename T> T *At(std::size_t offset) {
    return reinterpret_cast<T *>(bytes_.data() + offset);
  }

  std::uintptr_t Address(std::size_t offset) const { return base() + offset; }

  void SetU8(std::size_t offset, std::uint8_t value) { bytes_[offset] = value; }
  void SetI8(std::size_t offset, std::int8_t value) {
    std::memcpy(bytes_.data() + offset, &value, sizeof(value));
  }
  void SetI16(std::size_t offset, std::int16_t value) {
    std::memcpy(bytes_.data() + offset, &value, sizeof(value));
  }
  void SetU32(std::size_t offset, std::uint32_t value) {
    std::memcpy(bytes_.data() + offset, &value, sizeof(value));
  }
  void SetI32(std::size_t offset, std::int32_t value) {
    std::memcpy(bytes_.data() + offset, &value, sizeof(value));
  }
  void SetI64(std::size_t offset, std::int64_t value) {
    std::memcpy(bytes_.data() + offset, &value, sizeof(value));
  }
  void SetF32(std::size_t offset, float value) {
    std::memcpy(bytes_.data() + offset, &value, sizeof(value));
  }
  void SetPtr(std::size_t offset, std::uintptr_t value) {
    std::memcpy(bytes_.data() + offset, &value, sizeof(value));
  }

  // NUL-terminated string at a fixed offset; returns its absolute address.
  std::uintptr_t SetString(std::size_t offset, const char *text) {
    const std::size_t length = std::strlen(text);
    std::memcpy(bytes_.data() + offset, text, length + 1);
    return Address(offset);
  }

  // String written in place (used for the type-scope name buffer at +0x08).
  void SetStringInline(std::size_t offset, const char *text) {
    const std::size_t length = std::strlen(text);
    std::memcpy(bytes_.data() + offset, text, length + 1);
  }

private:
  std::vector<std::uint8_t> bytes_;
};

// ---------------------------------------------------------------------------
// Fake vtables
// ---------------------------------------------------------------------------

std::uintptr_t g_system_vtable[16] = {};
std::uintptr_t g_type_scope_vtable[8] = {};
std::uintptr_t g_schema_type_vtable[8] = {};

void *FakeFindTypeScope(void *self, const char *, void *) {
  return *reinterpret_cast<void **>(reinterpret_cast<std::uintptr_t>(self) +
                                    0x08);
}

void FakeFindDeclaredClass(void *self, void **out, const char *) {
  *out = *reinterpret_cast<void **>(reinterpret_cast<std::uintptr_t>(self) +
                                    0x100);
}

bool FakeSchemaTypeGetSizes(void *self, int *size, std::uint8_t *unknown) {
  *size = *reinterpret_cast<const std::int32_t *>(
      reinterpret_cast<std::uintptr_t>(self) + 0x10);
  *unknown = 0;
  return true;
}

struct FakeSchemaSystem {
  void **vtable = nullptr;
  void *scope = nullptr;
};

// ---------------------------------------------------------------------------
// Synthetic schema image
// ---------------------------------------------------------------------------

constexpr std::size_t kImageSize = 0x10000;

namespace abi = fenv::worker::schema_abi;

constexpr std::size_t kScopeVtable = 0x0000;
constexpr std::size_t kScopeName = abi::kTypeScopeNameOffset;
constexpr std::size_t kScopeDeclaredClass = 0x0100;
constexpr std::size_t kClassHash = abi::kTypeScopeClassHashOffset;
constexpr std::size_t kEnumHash = abi::kTypeScopeEnumHashOffset;

constexpr std::size_t kStrModuleClient = 0x4000;
constexpr std::size_t kStrModuleServer = 0x4020;
constexpr std::size_t kStrCurrent = 0x4040;
constexpr std::size_t kStrHidden = 0x4060;
constexpr std::size_t kStrBaseEntity = 0x4080;
constexpr std::size_t kStrServerOnly = 0x40A0;
constexpr std::size_t kStrEnumFlags = 0x40C0;
constexpr std::size_t kStrEnumMode = 0x40E0;
constexpr std::size_t kStrFieldHealth = 0x4100;
constexpr std::size_t kStrFieldMana = 0x4120;
constexpr std::size_t kStrFieldAlive = 0x4140;
constexpr std::size_t kStrTypeInt = 0x4160;
constexpr std::size_t kStrTypeFloat = 0x4180;
constexpr std::size_t kStrTypeBool = 0x41A0;
constexpr std::size_t kStrMetaNetwork = 0x41C0;
constexpr std::size_t kStrFieldModel = 0x41E0;
constexpr std::size_t kStrTypeU16 = 0x4200;
constexpr std::size_t kStrClassMeta = 0x4220;
constexpr std::size_t kStrFlagA = 0x4260;
constexpr std::size_t kStrFlagB = 0x4280;
constexpr std::size_t kStrFlagC = 0x42A0;
constexpr std::size_t kStrModeOn = 0x42C0;
constexpr std::size_t kStrModeOff = 0x42E0;
constexpr std::size_t kStrEnumMeta = 0x4300;
constexpr std::size_t kStrPreReg = 0x4320;

constexpr std::size_t kTypeInt = 0x4400;
constexpr std::size_t kTypeFloat = 0x4440;
constexpr std::size_t kTypeBool = 0x4480;
constexpr std::size_t kTypeU16 = 0x44C0;

constexpr std::size_t kFieldsCurrent = 0x4600;
constexpr std::size_t kFieldMetaEntry = 0x4660;
constexpr std::size_t kBasesCurrent = 0x4680;
constexpr std::size_t kClassMetaEntry = 0x46A0;
constexpr std::size_t kEnumMetaEntry = 0x46C0;
constexpr std::size_t kFieldsBaseEntity = 0x4700;

constexpr std::size_t kClassCurrent = 0x4800;
constexpr std::size_t kClassHidden = 0x4900;
constexpr std::size_t kClassBaseEntity = 0x4A00;
constexpr std::size_t kClassServerOnly = 0x4B00;
constexpr std::size_t kEnumFlags = 0x4C00;
constexpr std::size_t kEnumFlagsValues = 0x4C40;
constexpr std::size_t kEnumMode = 0x4D00;
constexpr std::size_t kEnumModeValues = 0x4D40;

// P0 probe fixtures (§0): kept out of the class hash so walker counts are
// unaffected. kProbeRun holds 128 non-NUL bytes for the unterminated-name
// drift case.
constexpr std::size_t kProbePreReg = 0x6000;
constexpr std::size_t kProbeDup = 0x6100;
constexpr std::size_t kProbeDupBad = 0x6200;
constexpr std::size_t kProbeDriftSize = 0x6300;
constexpr std::size_t kProbeDriftFields = 0x6380;
constexpr std::size_t kProbeDriftScope = 0x6400;
constexpr std::size_t kProbeDriftCanonical = 0x6480;
constexpr std::size_t kProbeDriftName = 0x6500;
constexpr std::size_t kProbeDriftBases = 0x6600;
constexpr std::size_t kProbeDriftNullName = 0x6680;
constexpr std::size_t kProbeRun = 0x6700;

// Hash nodes. The class hash keeps one two-node bucket, so the walker must
// follow m_pNext from the bucket tail (+0x10) to the older head (+0x08).
constexpr std::size_t kNodeCurrent = 0x5000;
constexpr std::size_t kNodeBaseEntity = 0x5020;
constexpr std::size_t kNodeServerOnly = 0x5040;
constexpr std::size_t kNodeCurrentDup = 0x5060;
constexpr std::size_t kNodeEnumFlags = 0x5100;
constexpr std::size_t kNodeEnumMode = 0x5120;
constexpr std::size_t kNodeEnumFlagsDup = 0x5140;

std::uintptr_t WriteType(FakeImage &image, std::size_t offset,
                         std::size_t name_offset, std::int32_t size) {
  image.SetPtr(offset + 0x00,
               reinterpret_cast<std::uintptr_t>(g_schema_type_vtable));
  image.SetPtr(offset + 0x08, image.Address(name_offset));
  image.SetI32(offset + 0x10, size);
  return image.Address(offset);
}

void WriteField(FakeImage &image, std::size_t offset, std::size_t name_offset,
                std::size_t type_offset, std::int32_t field_offset,
                std::size_t metadata_offset, std::int16_t metadata_count) {
  auto *field = image.At<abi::ClassFieldData>(offset);
  field->m_pszName = reinterpret_cast<const char *>(image.Address(name_offset));
  field->m_pType = reinterpret_cast<void *>(image.Address(type_offset));
  field->m_nOffset = field_offset;
  field->m_nMetadataCount = static_cast<std::uint16_t>(metadata_count);
  field->m_pMetadata = metadata_count > 0
                           ? image.At<abi::MetadataEntryData>(metadata_offset)
                           : nullptr;
}

void WriteBase(FakeImage &image, std::size_t offset, std::int32_t base_offset,
               std::size_t class_offset) {
  auto *base = image.At<abi::BaseClassData>(offset);
  base->m_nOffset = base_offset;
  base->m_pClassInfo = image.At<abi::ClassInfoData>(class_offset);
}

// Writes one SchemaClassInfoData_t exactly as schema_abi.hpp declares it, so
// the walker's offsets and the contract declaration are exercised together.
// Scope/align/flags complete the P0 probe slice (§0): live records always
// carry a resolved scope, a nonzero align and the observed flag word.
void WriteClass(FakeImage &image, std::size_t offset, std::size_t name_offset,
                std::size_t project_offset, std::int32_t size,
                std::size_t fields_offset, std::int16_t field_count,
                std::size_t bases_offset, std::int8_t base_count,
                std::size_t metadata_offset, std::int16_t metadata_count,
                std::uintptr_t scope_address, std::uint8_t align,
                std::uint32_t flags) {
  auto *cls = image.At<abi::ClassInfoData>(offset);
  cls->m_pCanonical = reinterpret_cast<void *>(image.Address(offset));
  cls->m_pszName = reinterpret_cast<const char *>(image.Address(name_offset));
  cls->m_pszProject =
      reinterpret_cast<const char *>(image.Address(project_offset));
  cls->m_nSize = size;
  cls->m_nFieldCount = static_cast<std::uint16_t>(field_count);
  cls->m_nStaticMetadataCount = static_cast<std::uint16_t>(metadata_count);
  cls->m_nAlign = align;
  cls->m_nBaseClassCount = static_cast<std::uint8_t>(base_count);
  cls->m_pFields =
      field_count > 0 ? image.At<abi::ClassFieldData>(fields_offset) : nullptr;
  cls->m_pBaseClasses =
      base_count > 0 ? image.At<abi::BaseClassData>(bases_offset) : nullptr;
  cls->m_pStaticMetadata =
      metadata_count > 0 ? image.At<abi::MetadataEntryData>(metadata_offset)
                         : nullptr;
  cls->m_pTypeScope = reinterpret_cast<void *>(scope_address);
  cls->m_nFlags = flags;
}

void WriteEnum(FakeImage &image, std::size_t offset, std::size_t name_offset,
               std::int8_t size, std::int16_t count, std::size_t values_offset,
               std::size_t metadata_offset = 0,
               std::int16_t metadata_count = 0) {
  auto *entry = image.At<abi::EnumInfoData>(offset);
  entry->m_pCanonical = reinterpret_cast<void *>(image.Address(offset));
  entry->m_pszName = reinterpret_cast<const char *>(image.Address(name_offset));
  entry->m_pszProject =
      reinterpret_cast<const char *>(image.Address(kStrModuleClient));
  entry->m_nSize = static_cast<std::uint8_t>(size);
  entry->m_nEnumeratorCount = static_cast<std::uint16_t>(count);
  entry->m_pEnumerators = image.At<abi::EnumeratorInfoData>(values_offset);
  entry->m_nStaticMetadataCount = static_cast<std::uint16_t>(metadata_count);
  entry->m_pStaticMetadata =
      metadata_count > 0 ? image.At<abi::MetadataEntryData>(metadata_offset)
                         : nullptr;
}

void WriteEnumerator(FakeImage &image, std::size_t offset,
                     std::size_t name_offset, std::int64_t value) {
  auto *entry = image.At<abi::EnumeratorInfoData>(offset);
  entry->m_pszName = reinterpret_cast<const char *>(image.Address(name_offset));
  entry->m_nValue = value;
}

void WriteMetadata(FakeImage &image, std::size_t offset,
                   std::size_t name_offset) {
  auto *entry = image.At<abi::MetadataEntryData>(offset);
  entry->m_pszName = reinterpret_cast<const char *>(image.Address(name_offset));
  entry->m_pszValue = nullptr;
}

struct ChainNode {
  std::size_t node;
  std::uintptr_t data;
};

// Writes one CUtlTSHash exactly as the contract describes it: element count at
// +0x0C, bucket array at +0x60. Each bucket lists its nodes in insertion order
// (head .. tail); the writer links tail -> m_pNext -> .. -> head, matching
// 0x180018920.
void WriteHash(FakeImage &image, std::size_t hash_offset,
               const std::vector<std::pair<std::size_t, std::vector<ChainNode>>>
                   &buckets) {
  std::int32_t total = 0;
  for (const auto &[bucket_index, chain] : buckets) {
    (void)bucket_index;
    total += static_cast<std::int32_t>(chain.size());
  }
  image.SetI32(hash_offset + abi::kHashElementCountOffset, total);
  // m_PeakAlloc at +0x10: the enum-hash probe requires peak >= blocks, which
  // is what separates a real container from a mis-aligned offset.
  image.SetI32(hash_offset + abi::kHashElementCountOffset + 4, total + 8);

  const std::size_t bucket_base = hash_offset + abi::kHashBucketsOffset;
  for (const auto &[bucket_index, chain] : buckets) {
    if (chain.empty())
      continue;
    const std::size_t bucket =
        bucket_base + bucket_index * abi::kHashBucketStride;
    image.SetPtr(bucket + abi::kHashBucketFirstOffset,
                 image.Address(chain.front().node));
    image.SetPtr(bucket + abi::kHashBucketChainHeadOffset,
                 image.Address(chain.back().node));

    for (std::size_t index = 0; index < chain.size(); ++index) {
      auto *node = image.At<abi::HashNode>(chain[index].node);
      node->m_nHash = static_cast<std::uint32_t>(index);
      node->m_pNext =
          index > 0 ? image.At<abi::HashNode>(chain[index - 1].node) : nullptr;
      node->m_pValue = reinterpret_cast<void *>(chain[index].data);
    }
  }
}

void BuildSchemaImage(FakeImage &image) {
  image.SetPtr(kScopeVtable,
               reinterpret_cast<std::uintptr_t>(g_type_scope_vtable));
  image.SetStringInline(kScopeName, "client.dll");
  image.SetPtr(kScopeDeclaredClass, image.Address(kClassCurrent));

  image.SetString(kStrModuleClient, "client.dll");
  image.SetString(kStrModuleServer, "server.dll");
  image.SetString(kStrCurrent, "C_Current");
  image.SetString(kStrHidden, "C_HiddenBase");
  image.SetString(kStrBaseEntity, "C_BaseEntity");
  image.SetString(kStrServerOnly, "C_ServerOnly");
  image.SetString(kStrEnumFlags, "ESampleFlags");
  image.SetString(kStrEnumMode, "EMode");
  image.SetString(kStrFieldHealth, "m_iHealth");
  image.SetString(kStrFieldMana, "m_flMana");
  image.SetString(kStrFieldAlive, "m_bAlive");
  image.SetString(kStrTypeInt, "int32");
  image.SetString(kStrTypeFloat, "float32");
  image.SetString(kStrTypeBool, "bool");
  image.SetString(kStrMetaNetwork, "MNetworkEnable");
  image.SetString(kStrFieldModel, "m_nModelIndex");
  image.SetString(kStrTypeU16, "uint16");
  image.SetString(kStrClassMeta, "MClassMeta");
  image.SetString(kStrEnumMeta, "EFlagsMeta");
  image.SetString(kStrFlagA, "FLAG_A");
  image.SetString(kStrFlagB, "FLAG_B");
  image.SetString(kStrFlagC, "FLAG_C");
  image.SetString(kStrModeOn, "MODE_ON");
  image.SetString(kStrModeOff, "MODE_OFF");
  image.SetString(kStrPreReg, "C_PreReg");

  WriteType(image, kTypeInt, kStrTypeInt, 4);
  WriteType(image, kTypeFloat, kStrTypeFloat, 4);
  WriteType(image, kTypeBool, kStrTypeBool, 1);
  WriteType(image, kTypeU16, kStrTypeU16, 2);

  // Class record: three fields, field + class metadata (+0x26/+0x48), one base.
  WriteField(image, kFieldsCurrent + 0 * 0x20, kStrFieldHealth, kTypeInt, 0x10,
             kFieldMetaEntry, 1);
  WriteField(image, kFieldsCurrent + 1 * 0x20, kStrFieldMana, kTypeFloat, 0x14,
             0, 0);
  WriteField(image, kFieldsCurrent + 2 * 0x20, kStrFieldAlive, kTypeBool, 0x18,
             0, 0);

  WriteMetadata(image, kFieldMetaEntry, kStrMetaNetwork);
  WriteMetadata(image, kClassMetaEntry, kStrClassMeta);
  WriteMetadata(image, kEnumMetaEntry, kStrEnumMeta);

  WriteBase(image, kBasesCurrent, 0, kClassHidden);

  // The observed flag word in both game modules; align matches the 8-byte
  // scope/header granularity the walker fixtures use.
  const std::uintptr_t scope_address = image.Address(0);
  constexpr std::uint8_t kAlign = 8;
  constexpr std::uint32_t kFlags = 0x243;

  WriteClass(image, kClassCurrent, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, kBasesCurrent, 1, kClassMetaEntry, 1,
             scope_address, kAlign, kFlags);
  WriteClass(image, kClassHidden, kStrHidden, kStrModuleClient, 0x80, 0, 0, 0,
             0, 0, 0, scope_address, kAlign, kFlags);

  // Second class, reachable only through the two-node hash chain.
  WriteField(image, kFieldsBaseEntity, kStrFieldModel, kTypeU16, 0x08, 0, 0);
  WriteClass(image, kClassBaseEntity, kStrBaseEntity, kStrModuleClient, 0x100,
             kFieldsBaseEntity, 1, 0, 0, 0, 0, scope_address, kAlign, kFlags);

  // Cross-project entry that the walker must skip.
  WriteClass(image, kClassServerOnly, kStrServerOnly, kStrModuleServer, 0x40, 0,
             0, 0, 0, 0, 0, scope_address, kAlign, kFlags);

  WriteEnum(image, kEnumFlags, kStrEnumFlags, 4, 3, kEnumFlagsValues,
            kEnumMetaEntry, 1);
  WriteEnumerator(image, kEnumFlagsValues + 0 * 0x20, kStrFlagA, 1);
  WriteEnumerator(image, kEnumFlagsValues + 1 * 0x20, kStrFlagB, 2);
  WriteEnumerator(image, kEnumFlagsValues + 2 * 0x20, kStrFlagC, 4);

  WriteEnum(image, kEnumMode, kStrEnumMode, 1, 2, kEnumModeValues);
  WriteEnumerator(image, kEnumModeValues + 0 * 0x20, kStrModeOff, 0);
  WriteEnumerator(image, kEnumModeValues + 1 * 0x20, kStrModeOn, 1);

  // Class hash: bucket 0 is a two-node chain (tail = C_Current), bucket 1 holds
  // the cross-project class, bucket 2 duplicates C_Current to exercise dedup.
  WriteHash(image, kClassHash,
            {{0,
              {{kNodeBaseEntity, image.Address(kClassBaseEntity)},
               {kNodeCurrent, image.Address(kClassCurrent)}}},
             {1, {{kNodeServerOnly, image.Address(kClassServerOnly)}}},
             {2, {{kNodeCurrentDup, image.Address(kClassCurrent)}}}});
  WriteHash(image, kEnumHash,
            {{0, {{kNodeEnumFlags, image.Address(kEnumFlags)}}},
             {1, {{kNodeEnumMode, image.Address(kEnumMode)}}},
             {2, {{kNodeEnumFlagsDup, image.Address(kEnumFlags)}}}});

  // ---- P0 probe fixtures (§0) -------------------------------------------
  // Pre-registration record: canonical == 0, scope unresolved, valid name and
  // shape. The walker never sees it (absent from the hash); the probe must
  // accept it as pre-registration.
  WriteClass(image, kProbePreReg, kStrPreReg, kStrModuleClient, 0x40, 0, 0, 0,
             0, 0, 0, 0, kAlign, 0);
  image.At<abi::ClassInfoData>(kProbePreReg)->m_pCanonical = nullptr;

  // Duplicate registration: canonical points at the first-registered record
  // with the same name. Accepted; the walker path never emits duplicates.
  WriteClass(image, kProbeDup, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, kBasesCurrent, 1, kClassMetaEntry, 1,
             scope_address, kAlign, kFlags);
  image.At<abi::ClassInfoData>(kProbeDup)->m_pCanonical =
      image.At<abi::ClassInfoData>(kClassCurrent);

  // Same shape, but canonical carries a different class name: drift.
  WriteClass(image, kProbeDupBad, kStrHidden, kStrModuleClient, 0x80, 0, 0, 0,
             0, 0, 0, scope_address, kAlign, kFlags);
  image.At<abi::ClassInfoData>(kProbeDupBad)->m_pCanonical =
      image.At<abi::ClassInfoData>(kClassCurrent);

  // Drift records, one failing check each (all start from a valid shape).
  WriteClass(image, kProbeDriftSize, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, kBasesCurrent, 1, kClassMetaEntry, 1,
             scope_address, kAlign, kFlags);
  image.At<abi::ClassInfoData>(kProbeDriftSize)->m_nSize = 0;

  WriteClass(image, kProbeDriftFields, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, kBasesCurrent, 1, kClassMetaEntry, 1,
             scope_address, kAlign, kFlags);
  image.At<abi::ClassInfoData>(kProbeDriftFields)->m_pFields = nullptr;

  WriteClass(image, kProbeDriftScope, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, kBasesCurrent, 1, kClassMetaEntry, 1,
             scope_address, kAlign, kFlags);
  image.At<abi::ClassInfoData>(kProbeDriftScope)->m_pTypeScope = nullptr;

  WriteClass(image, kProbeDriftCanonical, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, kBasesCurrent, 1, kClassMetaEntry, 1,
             scope_address, kAlign, kFlags);
  image.At<abi::ClassInfoData>(kProbeDriftCanonical)->m_pCanonical =
      reinterpret_cast<void *>(~std::uintptr_t(0)); // kernel address: faults

  WriteClass(image, kProbeDriftName, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, kBasesCurrent, 1, kClassMetaEntry, 1,
             scope_address, kAlign, kFlags);
  image.At<abi::ClassInfoData>(kProbeDriftName)->m_pszName =
      reinterpret_cast<const char *>(image.Address(kProbeRun));
  for (std::size_t i = 0; i < 128; ++i)
    image.SetU8(kProbeRun + i, static_cast<std::uint8_t>('A')); // no NUL

  WriteClass(image, kProbeDriftBases, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, 0, 0, kClassMetaEntry, 1, scope_address, kAlign,
             kFlags);
  image.At<abi::ClassInfoData>(kProbeDriftBases)->m_nBaseClassCount = 33;

  WriteClass(image, kProbeDriftNullName, kStrCurrent, kStrModuleClient, 0x200,
             kFieldsCurrent, 3, kBasesCurrent, 1, kClassMetaEntry, 1,
             scope_address, kAlign, kFlags);
  image.At<abi::ClassInfoData>(kProbeDriftNullName)->m_pszName = nullptr;
}

// ---------------------------------------------------------------------------
// Synthetic RTTI PE image
// ---------------------------------------------------------------------------

constexpr std::size_t kRttiImageSize = 0x3000;
constexpr std::size_t kRttiDosOffset = 0x0000;
constexpr std::size_t kRttiNtOffset = 0x0080;
constexpr std::size_t kRttiRdataRva = 0x1000;
constexpr std::size_t kRttiTextRva = 0x2000;

void BuildRttiImage(FakeImage &image) {
  auto *dos = image.At<IMAGE_DOS_HEADER>(kRttiDosOffset);
  dos->e_magic = IMAGE_DOS_SIGNATURE;
  dos->e_lfanew = static_cast<LONG>(kRttiNtOffset);

  auto *nt = image.At<IMAGE_NT_HEADERS64>(kRttiNtOffset);
  nt->Signature = IMAGE_NT_SIGNATURE;
  nt->FileHeader.Machine = IMAGE_FILE_MACHINE_AMD64;
  nt->FileHeader.NumberOfSections = 2;
  nt->FileHeader.SizeOfOptionalHeader =
      static_cast<WORD>(sizeof(IMAGE_OPTIONAL_HEADER64));
  nt->OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR64_MAGIC;

  const std::size_t section_offset =
      kRttiNtOffset + offsetof(IMAGE_NT_HEADERS64, OptionalHeader) +
      sizeof(IMAGE_OPTIONAL_HEADER64);
  auto *sections =
      reinterpret_cast<IMAGE_SECTION_HEADER *>(image.data() + section_offset);

  std::memcpy(sections[0].Name, ".rdata", 7);
  sections[0].VirtualAddress = static_cast<DWORD>(kRttiRdataRva);
  sections[0].Misc.VirtualSize = 0x1000;

  std::memcpy(sections[1].Name, ".text", 6);
  sections[1].VirtualAddress = static_cast<DWORD>(kRttiTextRva);
  sections[1].Misc.VirtualSize = 0x1000;

  // TypeDescriptors: header at name-0x10, name at +0x10.
  image.SetString(kRttiRdataRva + 0x010, ".?AVCFoo@@");
  image.SetString(kRttiRdataRva + 0x050, ".?AVCBar@@");

  // CompleteObjectLocator at rdata+0x100.
  const std::size_t col = kRttiRdataRva + 0x100;
  image.SetU32(col + 0x00, 1); // signature
  image.SetU32(col + 0x04, 0); // offset (primary vtable)
  image.SetU32(col + 0x08, 0); // cd_offset
  image.SetI32(col + 0x0C, static_cast<std::int32_t>(kRttiRdataRva + 0x000));
  image.SetI32(col + 0x10, static_cast<std::int32_t>(kRttiRdataRva + 0x140));
  image.SetI32(col + 0x14, static_cast<std::int32_t>(col));

  // ClassHierarchyDescriptor + BaseClassArray.
  const std::size_t hierarchy = kRttiRdataRva + 0x140;
  image.SetU32(hierarchy + 0x00, 0);
  image.SetU32(hierarchy + 0x04, 0);
  image.SetU32(hierarchy + 0x08, 2);
  image.SetI32(hierarchy + 0x0C,
               static_cast<std::int32_t>(kRttiRdataRva + 0x160));

  const std::size_t base_array = kRttiRdataRva + 0x160;
  image.SetI32(base_array + 0x00,
               static_cast<std::int32_t>(kRttiRdataRva + 0x180));
  image.SetI32(base_array + 0x04,
               static_cast<std::int32_t>(kRttiRdataRva + 0x1A0));

  // BaseClassDescriptors: self then parent.
  image.SetI32(kRttiRdataRva + 0x180,
               static_cast<std::int32_t>(kRttiRdataRva + 0x000));
  image.SetI32(kRttiRdataRva + 0x1A0,
               static_cast<std::int32_t>(kRttiRdataRva + 0x040));

  // vtable[-1] = COL address, then two function pointers into .text.
  image.SetPtr(kRttiRdataRva + 0x200, image.Address(col));
  image.SetPtr(kRttiRdataRva + 0x208, image.Address(kRttiTextRva + 0x000));
  image.SetPtr(kRttiRdataRva + 0x210, image.Address(kRttiTextRva + 0x010));
}

// ---------------------------------------------------------------------------
// JSON shape helper (no parser dependency)
// ---------------------------------------------------------------------------

bool JsonWellFormed(const std::string &text) {
  int depth = 0;
  bool in_string = false;
  bool escaped = false;
  bool saw_value = false;
  for (char c : text) {
    if (in_string) {
      if (escaped) {
        escaped = false;
      } else if (c == '\\') {
        escaped = true;
      } else if (c == '"') {
        in_string = false;
      }
      continue;
    }
    switch (c) {
    case '"':
      in_string = true;
      saw_value = true;
      break;
    case '{':
    case '[':
      ++depth;
      saw_value = true;
      break;
    case '}':
    case ']':
      --depth;
      if (depth < 0)
        return false;
      break;
    case '\n':
    case '\r':
    case '\t':
    case ' ':
    case ',':
    case ':':
      break;
    default:
      saw_value = true;
      break;
    }
  }
  return !in_string && !escaped && depth == 0 && saw_value;
}

bool Contains(const std::string &haystack, const std::string &needle) {
  return haystack.find(needle) != std::string::npos;
}

std::string Hex(std::uint32_t value) {
  char buffer[16] = {};
  std::snprintf(buffer, sizeof(buffer), "0x%X", value);
  return buffer;
}

const WalkField *FindField(const WalkClass &walked, const std::string &name) {
  for (const WalkField &field : walked.fields) {
    if (field.name == name)
      return &field;
  }
  return nullptr;
}

const WalkEnum *FindEnum(const SchemaWalker &walker, const std::string &name) {
  for (const WalkEnum &entry : walker.enums()) {
    if (entry.name == name)
      return &entry;
  }
  return nullptr;
}

const fenv::ClassIR *FindClassIR(const fenv::DumpIR &ir,
                                 const std::string &name) {
  for (const fenv::ClassIR &entry : ir.classes) {
    if (entry.name == name)
      return &entry;
  }
  return nullptr;
}

const fenv::FieldIR *FindFieldIR(const fenv::DumpIR &ir,
                                 const std::string &class_name,
                                 const std::string &name) {
  for (const fenv::FieldIR &entry : ir.fields) {
    if (entry.class_name == class_name && entry.name == name)
      return &entry;
  }
  return nullptr;
}

const fenv::ModuleIR *FindModuleIR(const fenv::DumpIR &ir,
                                   const std::string &name) {
  for (const fenv::ModuleIR &entry : ir.modules) {
    if (entry.name == name)
      return &entry;
  }
  return nullptr;
}

// ---------------------------------------------------------------------------
// Synthetic flattened-serializer image (netprops collector)
// ---------------------------------------------------------------------------

// Fake encoder vtable: slot 2 returns the name stored at encoder+0x20, slot 3
// returns the packed `bit_count | (encode_flags << 12)` stored at encoder+0x28.
// Both mirror the contract §8.1 call sites used by the collector.
std::uintptr_t g_encoder_vtable[4] = {};

int g_encoder_name_calls = 0;

const char *FakeEncoderName(void *self) {
  ++g_encoder_name_calls;
  return *reinterpret_cast<const char **>(
      reinterpret_cast<std::uintptr_t>(self) + 0x20);
}

int g_encoder_range_calls = 0;

std::int32_t FakeEncoderRange(void *self, float *range, std::int32_t variant) {
  (void)variant;
  ++g_encoder_range_calls;
  if (range != nullptr) {
    range[0] = 0.0f;
    range[1] = 1.0f;
  }
  return *reinterpret_cast<const std::int32_t *>(
      reinterpret_cast<std::uintptr_t>(self) + 0x28);
}

constexpr std::size_t kNetpropsImageSize = 0x10000;

// Serializer map: 32 pages of 0x90 starting at fs+0x48. Only six pages carry
// entries; the rest stay zero.
constexpr std::size_t kNetPage0Entries = 0x2E00;
constexpr std::size_t kNetPage1Entries = 0x2E40;
constexpr std::size_t kNetPage2Entries = 0x2E80;
constexpr std::size_t kNetPage4Entries = 0x2EC0;

// Serializer records (CFlattenedSerializer, 0x230 bytes each).
constexpr std::size_t kNetSerA = 0x1400;
constexpr std::size_t kNetSerAPerm = 0x1700;
constexpr std::size_t kNetSerB = 0x1A00;
constexpr std::size_t kNetSerC = 0x1D00;

// 46-byte field records.
constexpr std::size_t kNetFieldsA = 0x2000;
constexpr std::size_t kNetFieldsAPerm = 0x2100;
constexpr std::size_t kNetFieldsB = 0x2200;
constexpr std::size_t kNetFieldsC = 0x2300;

// Per-field serializer objects.
constexpr std::size_t kNetObjHealth = 0x2400;
constexpr std::size_t kNetObjMana = 0x2500;
constexpr std::size_t kNetObjFlags = 0x2600;
constexpr std::size_t kNetObjB = 0x2700;
constexpr std::size_t kNetObjC = 0x2800;
constexpr std::size_t kNetObjPerm = 0x2900;

// Encoder objects, callback vector, send-node name array and poly table.
constexpr std::size_t kNetEncQuantized = 0x2A00;
constexpr std::size_t kNetEncFull = 0x2A80;
constexpr std::size_t kNetCallbackVector = 0x2B00;
constexpr std::size_t kNetCallbackElement = 0x2B40;
constexpr std::size_t kNetNamesArray = 0x2C00;
constexpr std::size_t kNetNameCellBase = 0x2C40;
constexpr std::size_t kNetNameCellGroup = 0x2C48;
constexpr std::size_t kNetPolyTable = 0x2D00;

// String pool.
constexpr std::size_t kNetStrEntity = 0x3000;
constexpr std::size_t kNetStrOther = 0x3040;
constexpr std::size_t kNetStrThird = 0x3080;
constexpr std::size_t kNetStrHealth = 0x30C0;
constexpr std::size_t kNetStrMana = 0x3100;
constexpr std::size_t kNetStrFlags = 0x3140;
constexpr std::size_t kNetStrPerm = 0x3180;
constexpr std::size_t kNetStrModel = 0x31C0;
constexpr std::size_t kNetStrThirdField = 0x3200;
constexpr std::size_t kNetStrTypeInt = 0x3240;
constexpr std::size_t kNetStrTypeFloat = 0x3280;
constexpr std::size_t kNetStrTypeBool = 0x32C0;
constexpr std::size_t kNetStrTypeU16 = 0x3300;
constexpr std::size_t kNetStrEncQuantized = 0x3340;
constexpr std::size_t kNetStrEncNormal = 0x3380;
constexpr std::size_t kNetStrGroupBase = 0x33C0;
constexpr std::size_t kNetStrGroupMana = 0x3400;
constexpr std::size_t kNetStrCallback = 0x3440;

namespace netabi = fenv::worker::netprops_abi;

void WriteNetEncoder(FakeImage &image, std::size_t offset,
                     std::size_t name_offset, std::int32_t packed) {
  image.SetPtr(offset + 0x00,
               reinterpret_cast<std::uintptr_t>(g_encoder_vtable));
  image.SetPtr(offset + 0x20, image.Address(name_offset));
  image.SetI32(offset + 0x28, packed);
}

// Writes one FlattenedSerializerField_t at its exact 46-byte stride.
void WriteNetFieldRecord(FakeImage &image, std::size_t offset,
                         std::uintptr_t object, std::uintptr_t child,
                         std::int32_t polymorphic_count,
                         std::uintptr_t polymorphic_table,
                         std::uint16_t priority, std::uint16_t storage_offset,
                         std::uint8_t send_node_index,
                         std::uint8_t user_group_index,
                         std::uint8_t group_bucket_index) {
  auto *record = image.At<netabi::FieldRecord>(offset);
  record->m_pFieldSerializer = object;
  record->m_pChildSerializer = child;
  record->m_nPolymorphicCount = polymorphic_count;
  record->m_alignmentPadding14 = 0;
  record->m_pPolymorphic = polymorphic_table;
  record->m_nPriorityFlags = priority;
  record->m_nStorageOffset = storage_offset;
  record->m_nSendNodeIndex = send_node_index;
  record->m_nChangeCallbackSlots = 0;
  record->m_nUserGroupIndex = user_group_index;
  record->m_nGroupBucketIndex = group_bucket_index;
}

// Writes a CFlattenedSerializer. `names_array` may be 0 for a serializer with
// no send-node table.
void WriteNetSerializer(FakeImage &image, std::size_t offset,
                        std::size_t name_offset, std::uintptr_t next,
                        std::int32_t field_count, std::size_t fields_offset,
                        std::uintptr_t names_array, std::int32_t version) {
  image.SetPtr(offset + netabi::kSerializerNameOffset,
               image.Address(name_offset));
  image.SetPtr(offset + netabi::kSerializerNextOffset, next);
  image.SetI32(offset + netabi::kSerializerFieldCountOffset, field_count);
  image.SetPtr(offset + netabi::kSerializerFieldsOffset,
               field_count > 0 ? image.Address(fields_offset) : 0);
  image.SetPtr(offset + netabi::kSerializerSendNodeNamesOffset, names_array);
  image.SetI32(offset + netabi::kSerializerVersionOffset, version);
}

// Writes a per-field serializer object. A non-zero length selects the sized
// `CBufferString`-shaped name/type instead of the short/fallback pointer.
void WriteNetFieldObject(FakeImage &image, std::size_t offset,
                         std::size_t name_offset, std::size_t type_offset,
                         std::int16_t priority, std::uintptr_t encoder,
                         std::uint8_t flags, std::uint8_t variant,
                         std::int32_t offset_delta,
                         std::uintptr_t callback_vector) {
  image.SetPtr(offset + netabi::kFieldSerializerShortNameOffset,
               image.Address(name_offset));
  image.SetI16(offset + netabi::kFieldSerializerPriorityOffset, priority);
  image.SetPtr(offset + netabi::kFieldSerializerEncoderOffset, encoder);
  image.SetI32(offset + netabi::kFieldSerializerOffsetDeltaOffset,
               offset_delta);
  image.SetPtr(offset + netabi::kFieldSerializerCallbacksOffset,
               callback_vector);
  image.SetI32(offset + netabi::kFieldSerializerNameSizeOffset, 1);
  image.SetPtr(offset + netabi::kFieldSerializerNamePtrOffset,
               image.Address(name_offset));
  image.SetI32(offset + netabi::kFieldSerializerTypeSizeOffset, 1);
  image.SetPtr(offset + netabi::kFieldSerializerTypePtrOffset,
               image.Address(type_offset));
  image.SetU8(offset + netabi::kFieldSerializerVariantIndexOffset, variant);
  image.SetU8(offset + netabi::kFieldSerializerFlagsOffset, flags);
}

void BuildNetpropsImage(FakeImage &image) {
  image.SetString(kNetStrEntity, "C_TestEntity");
  image.SetString(kNetStrOther, "C_OtherEntity");
  image.SetString(kNetStrThird, "C_ThirdEntity");
  image.SetString(kNetStrHealth, "m_iHealth");
  image.SetString(kNetStrMana, "m_flMana");
  image.SetString(kNetStrFlags, "m_bNetworkFlags");
  image.SetString(kNetStrPerm, "m_flPermuted");
  image.SetString(kNetStrModel, "m_nModelIndex");
  image.SetString(kNetStrThirdField, "m_bThird");
  image.SetString(kNetStrTypeInt, "int32");
  image.SetString(kNetStrTypeFloat, "float32");
  image.SetString(kNetStrTypeBool, "bool");
  image.SetString(kNetStrTypeU16, "uint16");
  image.SetString(kNetStrEncQuantized, "quantized_float");
  image.SetString(kNetStrEncNormal, "normal");
  image.SetString(kNetStrGroupBase, "base");
  image.SetString(kNetStrGroupMana, "mana_group");
  image.SetString(kNetStrCallback, "OnHealthChanged");

  // Encoders: 12-bit field with QFE flag 3; a full-width 32-bit field whose
  // flags must be normalised to zero by the collector.
  WriteNetEncoder(image, kNetEncQuantized, kNetStrEncQuantized,
                  static_cast<std::int32_t>(12 | (3 << 12)));
  WriteNetEncoder(image, kNetEncFull, kNetStrEncNormal,
                  static_cast<std::int32_t>(32 | (0x1F << 12)));

  // One change callback with tag 5 (a second entry exercises truncation).
  image.SetI32(kNetCallbackVector + netabi::kVectorCountOffset, 2);
  image.SetPtr(kNetCallbackVector + netabi::kVectorDataOffset,
               image.Address(kNetCallbackElement));
  image.SetPtr(kNetCallbackElement + netabi::kChangeCallbackNameOffset,
               image.Address(kNetStrCallback));
  image.SetI32(kNetCallbackElement + netabi::kChangeCallbackTagOffset, 5);

  // Send-node name array: slot 0 -> "base", slot 1 -> "mana_group".
  image.SetPtr(kNetNamesArray + 0, image.Address(kNetNameCellBase));
  image.SetPtr(kNetNamesArray + 8, image.Address(kNetNameCellGroup));
  image.SetPtr(kNetNameCellBase, image.Address(kNetStrGroupBase));
  image.SetPtr(kNetNameCellGroup, image.Address(kNetStrGroupMana));

  // Polymorphic table: {serializer, typeId}; the collector only counts it.
  image.SetPtr(kNetPolyTable + 0, image.Address(kNetSerAPerm));
  image.SetU32(kNetPolyTable + 8, 0x42);
  image.SetPtr(kNetPolyTable + 16, 0);
  image.SetU32(kNetPolyTable + 24, 0);

  WriteNetFieldObject(image, kNetObjHealth, kNetStrHealth, kNetStrTypeInt, 0x20,
                      image.Address(kNetEncQuantized), 0x00, 0xFF, 4,
                      image.Address(kNetCallbackVector));
  WriteNetFieldObject(image, kNetObjMana, kNetStrMana, kNetStrTypeFloat, 0x40,
                      image.Address(kNetEncFull), 0x00, 0xFF, 0, 0);
  WriteNetFieldObject(image, kNetObjFlags, kNetStrFlags, kNetStrTypeBool, 0x7F,
                      image.Address(kNetEncQuantized), 0x14, 0x01, 0, 0);
  WriteNetFieldObject(image, kNetObjB, kNetStrModel, kNetStrTypeU16, 0x40, 0,
                      0x00, 0xFF, 0, 0);
  WriteNetFieldObject(image, kNetObjC, kNetStrThirdField, kNetStrTypeBool, 0x40,
                      0, 0x40, 0xFF, 0, 0);
  WriteNetFieldObject(image, kNetObjPerm, kNetStrPerm, kNetStrTypeFloat, 0x40,
                      image.Address(kNetEncQuantized), 0x00, 0xFF, 0, 0);

  // C_TestEntity: three fields, one with a child serializer and polymorphic
  // table. Priority/offset/send-node/group come from the record.
  WriteNetFieldRecord(image, kNetFieldsA + 0 * netabi::kFieldRecordStride,
                      image.Address(kNetObjHealth), 0, 0, 0, 0x20, 0x10, 0, 0,
                      0);
  WriteNetFieldRecord(image, kNetFieldsA + 1 * netabi::kFieldRecordStride,
                      image.Address(kNetObjMana), image.Address(kNetSerB), 0, 0,
                      0x40, 0x18, 1, 1, 0);
  WriteNetFieldRecord(image, kNetFieldsA + 2 * netabi::kFieldRecordStride,
                      image.Address(kNetObjFlags), 0, 2,
                      image.Address(kNetPolyTable), 0x7F, 0x1C, 0, 0, 2);
  WriteNetFieldRecord(image, kNetFieldsAPerm, image.Address(kNetObjPerm), 0, 0,
                      0, 0x40, 0x20, 0, 0, 0);
  WriteNetFieldRecord(image, kNetFieldsB, image.Address(kNetObjB), 0, 0, 0,
                      0x40, 0x08, 0, 0, 0);
  // Second B record has a null field-serializer pointer and must be skipped.
  WriteNetFieldRecord(image, kNetFieldsB + netabi::kFieldRecordStride, 0, 0, 0,
                      0, 0x40, 0, 0, 0, 0);
  WriteNetFieldRecord(image, kNetFieldsC, image.Address(kNetObjC), 0, 0, 0,
                      0x40, 0x10, 0, 0, 0);

  // C_TestEntity chain: A -> A permutation -> A (cycle). The second page
  // registers A again to exercise pointer de-duplication. C has no send-node
  // array, so its user group is unavailable.
  WriteNetSerializer(image, kNetSerA, kNetStrEntity,
                     image.Address(kNetSerAPerm), 3, kNetFieldsA,
                     image.Address(kNetNamesArray), 7);
  WriteNetSerializer(image, kNetSerAPerm, kNetStrEntity,
                     image.Address(kNetSerA), 1, kNetFieldsAPerm,
                     image.Address(kNetNamesArray), 8);
  WriteNetSerializer(image, kNetSerB, kNetStrOther, 0, 2, kNetFieldsB,
                     image.Address(kNetNamesArray), 3);
  WriteNetSerializer(image, kNetSerC, kNetStrThird, 0, 1, kNetFieldsC, 0, 1);

  // Pages 0/1: valid serializers (A duplicated). Page 2: null serializer.
  // Page 3: null entry array. Page 4: pointer below the valid-address floor.
  // Page 5: unreadable entry array. The remaining pages stay empty.
  const std::size_t page_base = netabi::kPagesBaseOffset;
  const auto set_page = [&image, page_base](std::size_t index,
                                            std::size_t count,
                                            std::uintptr_t entries) {
    image.SetI16(page_base + netabi::kPageStride * index +
                     netabi::kPageCountOffset,
                 static_cast<std::int16_t>(count));
    image.SetPtr(page_base + netabi::kPageStride * index +
                     netabi::kPageEntriesOffset,
                 entries);
  };

  image.SetPtr(kNetPage0Entries + 0 * netabi::kEntryStride + 8,
               image.Address(kNetSerA));
  image.SetPtr(kNetPage0Entries + 1 * netabi::kEntryStride + 8,
               image.Address(kNetSerB));
  image.SetPtr(kNetPage1Entries + 0 * netabi::kEntryStride + 8,
               image.Address(kNetSerA));
  image.SetPtr(kNetPage1Entries + 1 * netabi::kEntryStride + 8,
               image.Address(kNetSerC));
  image.SetPtr(kNetPage2Entries + 0 * netabi::kEntryStride + 8, 0);
  image.SetPtr(kNetPage4Entries + 0 * netabi::kEntryStride + 8, 0x10);

  set_page(0, 2, image.Address(kNetPage0Entries));
  set_page(1, 2, image.Address(kNetPage1Entries));
  set_page(2, 1, image.Address(kNetPage2Entries));
  set_page(3, 1, 0);
  set_page(4, 1, image.Address(kNetPage4Entries));
  set_page(5, 1, 0x10);
}

const fenv::NetpropIR *FindNetprop(const std::vector<fenv::NetpropIR> &rows,
                                   const std::string &table,
                                   const std::string &name,
                                   std::int32_t version) {
  for (const fenv::NetpropIR &row : rows) {
    if (row.table == table && row.name == name &&
        row.serializer_version == version)
      return &row;
  }
  return nullptr;
}

const fenv::NetpropIR *FindNetprop(const std::vector<fenv::NetpropIR> &rows,
                                   const std::string &table,
                                   const std::string &name) {
  for (const fenv::NetpropIR &row : rows) {
    if (row.table == table && row.name == name)
      return &row;
  }
  return nullptr;
}

// ---------------------------------------------------------------------------
// Globals collector fixture
//
// One fake image named `client.dll` (so the synthetic schema walker proves
// `has_schema=true` for `C_Current`), one RTTI record for its vtable, and a
// resolver that returns every failure mode the collector must count. The
// unreadable case is a reserved (never committed) page that the module list
// still claims, so containment succeeds and the guarded read faults.
// ---------------------------------------------------------------------------

struct GlobalsFixture {
  std::uintptr_t good_object = 0;
  std::uintptr_t unreadable_object = 0;
  std::uintptr_t outside_object = 0;
  std::uintptr_t bad_vtable_object = 0;
  std::uintptr_t no_rtti_object = 0;
};

fenv::worker::CreateInterfaceStatus
FakeGlobalsResolver(void *context, const fenv::worker::LoadedModule &module,
                    const char *name, void *&out) {
  const auto *fixture = static_cast<const GlobalsFixture *>(context);
  out = nullptr;
  if (module.name != "client.dll")
    return fenv::worker::CreateInterfaceStatus::NotRegistered;
  if (std::strcmp(name, "Good") == 0 || std::strcmp(name, "GoodAgain") == 0) {
    out = reinterpret_cast<void *>(fixture->good_object);
    return fenv::worker::CreateInterfaceStatus::Resolved;
  }
  if (std::strcmp(name, "ExportAbsent") == 0)
    return fenv::worker::CreateInterfaceStatus::ExportAbsent;
  if (std::strcmp(name, "Fault") == 0)
    return fenv::worker::CreateInterfaceStatus::Faulted;
  if (std::strcmp(name, "Unreadable") == 0) {
    out = reinterpret_cast<void *>(fixture->unreadable_object);
    return fenv::worker::CreateInterfaceStatus::Resolved;
  }
  if (std::strcmp(name, "OutsideImage") == 0) {
    out = reinterpret_cast<void *>(fixture->outside_object);
    return fenv::worker::CreateInterfaceStatus::Resolved;
  }
  if (std::strcmp(name, "BadVtable") == 0) {
    out = reinterpret_cast<void *>(fixture->bad_vtable_object);
    return fenv::worker::CreateInterfaceStatus::Resolved;
  }
  if (std::strcmp(name, "NoRtti") == 0) {
    out = reinterpret_cast<void *>(fixture->no_rtti_object);
    return fenv::worker::CreateInterfaceStatus::Resolved;
  }
  return fenv::worker::CreateInterfaceStatus::NotRegistered;
}

void CaptureLogLine(const char *line, void *context) {
  static_cast<std::vector<std::string> *>(context)->emplace_back(line);
}

// ---------------------------------------------------------------------------
// ConVar collector fixture
//
// A synthetic `ICvar` over real committed pages of the fixture image:
// `kCvarObject` holds the instance (vtable pointer + chained 16-bit handles),
// `kCvarVtable` carries real `__fastcall` shims for slots 18/19/44, and two
// records (`dota_range_indicator` flags `0x00020002`, `sv_cheats` flags 0) sit
// at offsets the `ImageContaining` gate accepts. The fixture never executes
// engine code: every vtable call lands in a shim that operates purely on
// the `ConVarFixture` context.
// ---------------------------------------------------------------------------

// Fake-image layout for the ConVar fixture (all inside one FakeImage).
constexpr std::size_t kCvarObject = 0x1000;
constexpr std::size_t kCvarVtable = 0x1100;
constexpr std::size_t kCvarRecordFirst = 0x1200;
constexpr std::size_t kCvarRecordSecond = 0x1240;
constexpr std::size_t kCvarNameFirst = 0x1300;
constexpr std::size_t kCvarNameSecond = 0x1320;
constexpr std::size_t kCvarHelpFirst = 0x1340;
constexpr std::size_t kCvarHelpSecond = 0x1360;

struct ConVarFixture {
  FakeImage *image = nullptr;
  unsigned first_handle = fenv::worker::kCvarHandleInvalid;
  unsigned second_handle = fenv::worker::kCvarHandleInvalid;
  bool fail_first = false;
  bool fail_second_record = false;
  // The `slot 19` / `slot 44` failure shapes are exercised by dropping the
  // slot through these flags; the collector counts `slots_missing` without
  // running engine code.
  bool drop_slot_19 = false;
  bool drop_slot_44 = false;
};

void FakeCvarGetFirst(void *self, std::uint16_t *out) {
  const auto *fixture = static_cast<const ConVarFixture *>(
      *reinterpret_cast<void **>(reinterpret_cast<std::uintptr_t>(self) +
                                 sizeof(void *)));
  if (fixture->fail_first) {
    *out = static_cast<std::uint16_t>(fenv::worker::kCvarHandleInvalid);
    return;
  }
  *out = static_cast<std::uint16_t>(fixture->first_handle);
}

void FakeCvarGetNext(void *self, std::uint16_t *out, int prev) {
  const auto *fixture = static_cast<const ConVarFixture *>(
      *reinterpret_cast<void **>(reinterpret_cast<std::uintptr_t>(self) +
                                 sizeof(void *)));
  if (static_cast<unsigned>(prev) == fixture->first_handle)
    *out = static_cast<std::uint16_t>(fixture->second_handle);
  else
    *out = static_cast<std::uint16_t>(fenv::worker::kCvarHandleInvalid);
}

void *FakeCvarHandleToRecord(void *self, std::uint16_t handle) {
  const auto *fixture = static_cast<ConVarFixture *>(
      *reinterpret_cast<void **>(reinterpret_cast<std::uintptr_t>(self) +
                                 sizeof(void *)));
  if (fixture->fail_second_record &&
      handle == static_cast<std::uint16_t>(fixture->second_handle))
    return nullptr;
  if (handle == static_cast<std::uint16_t>(fixture->first_handle))
    return reinterpret_cast<void *>(fixture->image->Address(
        kCvarRecordFirst));
  if (handle == static_cast<std::uint16_t>(fixture->second_handle))
    return reinterpret_cast<void *>(fixture->image->Address(
        kCvarRecordSecond));
  return nullptr;
}

void *FakeConVarResolve(void *context) {
  const auto *fixture = static_cast<const ConVarFixture *>(context);
  return reinterpret_cast<void *>(fixture->image->Address(kCvarObject));
}

bool FakeConVarReadSlot(void *context, void *instance, unsigned slot,
                        void *&out) {
  const auto *fixture = static_cast<const ConVarFixture *>(context);
  out = nullptr;
  if (instance !=
      reinterpret_cast<void *>(fixture->image->Address(kCvarObject)))
    return false;
  // The fixture vtable is built over real __fastcall shims; slot 19/44 can
  // be dropped to exercise `slots_missing` without engine code.
  if (fixture->drop_slot_19 &&
      slot == fenv::worker::kCvarSlotGetNextConVar)
    return false;
  if (fixture->drop_slot_44 &&
      slot == fenv::worker::kCvarSlotHandleToRecord)
    return false;
  if (slot == fenv::worker::kCvarSlotGetFirstConVar) {
    out = reinterpret_cast<void *>(&FakeCvarGetFirst);
    return true;
  }
  if (slot == fenv::worker::kCvarSlotGetNextConVar) {
    out = reinterpret_cast<void *>(&FakeCvarGetNext);
    return true;
  }
  if (slot == fenv::worker::kCvarSlotHandleToRecord) {
    out = reinterpret_cast<void *>(&FakeCvarHandleToRecord);
    return true;
  }
  return false;
}

bool FakeConVarGetFirst(void *context, void *slot_fn, void *instance,
                        unsigned &out_handle) {
  const auto *fixture = static_cast<const ConVarFixture *>(context);
  if (instance !=
      reinterpret_cast<void *>(fixture->image->Address(kCvarObject)))
    return false;
  // The collector's SEH wrapper runs in production; the fake executes the
  // same out-param contract directly.
  auto fn = reinterpret_cast<fenv::worker::ConVarGetFirstFn>(slot_fn);
  std::uint16_t handle = 0;
  fn(instance, &handle);
  out_handle = handle;
  return true;
}

bool FakeConVarGetNext(void *context, void *slot_fn, void *instance,
                       unsigned prev, unsigned &out_handle) {
  const auto *fixture = static_cast<const ConVarFixture *>(context);
  if (instance !=
      reinterpret_cast<void *>(fixture->image->Address(kCvarObject)))
    return false;
  auto fn = reinterpret_cast<fenv::worker::ConVarGetNextFn>(slot_fn);
  std::uint16_t handle = 0;
  fn(instance, &handle, static_cast<int>(prev));
  out_handle = handle;
  return true;
}

bool FakeConVarHandleToRecord(void *context, void *slot_fn, void *instance,
                              unsigned handle, void *&out_record) {
  const auto *fixture = static_cast<const ConVarFixture *>(context);
  if (instance !=
      reinterpret_cast<void *>(fixture->image->Address(kCvarObject)))
    return false;
  auto fn =
      reinterpret_cast<fenv::worker::ConVarHandleToRecordFn>(slot_fn);
  out_record = fn(instance, static_cast<std::uint16_t>(handle));
  return out_record != nullptr;
}

fenv::worker::ConVarHost MakeFakeConVarHost(ConVarFixture *fixture) {
  fenv::worker::ConVarHost host;
  host.resolve_singleton = &FakeConVarResolve;
  host.read_vtable_slot = &FakeConVarReadSlot;
  host.get_first = &FakeConVarGetFirst;
  host.get_next = &FakeConVarGetNext;
  host.handle_to_record = &FakeConVarHandleToRecord;
  host.context = fixture;
  return host;
}

void BuildConVarImage(FakeImage &image, ConVarFixture &fixture) {
  fixture.image = &image;
  fixture.first_handle = 7;
  fixture.second_handle = 9;
  // Instance: vtable pointer at +0x00, fixture context at +0x08. The
  // context round-trip keeps the shims pure data (no engine globals).
  image.SetPtr(kCvarObject, image.Address(kCvarVtable));
  image.SetPtr(kCvarObject + sizeof(std::uintptr_t),
               reinterpret_cast<std::uintptr_t>(&fixture));
  // Vtable: the three documented slots point at the real shims above; the
  // rest stay null so an out-of-range slot read resolves to nullptr.
  image.SetPtr(
      kCvarVtable +
          fenv::worker::kCvarSlotGetFirstConVar * sizeof(std::uintptr_t),
      reinterpret_cast<std::uintptr_t>(&FakeCvarGetFirst));
  image.SetPtr(
      kCvarVtable + fenv::worker::kCvarSlotGetNextConVar * sizeof(std::uintptr_t),
      reinterpret_cast<std::uintptr_t>(&FakeCvarGetNext));
  image.SetPtr(
      kCvarVtable +
          fenv::worker::kCvarSlotHandleToRecord * sizeof(std::uintptr_t),
      reinterpret_cast<std::uintptr_t>(&FakeCvarHandleToRecord));
  // Records: name pointer at +0x00, help pointer at +0x08, flags at +0x10.
  const std::uintptr_t name_first =
      image.SetString(kCvarNameFirst, "dota_range_indicator");
  const std::uintptr_t help_first =
      image.SetString(kCvarHelpFirst, "range overlay");
  image.SetPtr(kCvarRecordFirst + fenv::worker::kCvarRecordNameOffset,
               name_first);
  image.SetPtr(kCvarRecordFirst + fenv::worker::kCvarRecordHelpOffset,
               help_first);
  image.SetU32(kCvarRecordFirst + fenv::worker::kCvarRecordFlagsOffset,
               0x00020002u);
  const std::uintptr_t name_second = image.SetString(kCvarNameSecond,
                                                     "sv_cheats");
  const std::uintptr_t help_second =
      image.SetString(kCvarHelpSecond, "cheats enabled");
  image.SetPtr(kCvarRecordSecond + fenv::worker::kCvarRecordNameOffset,
               name_second);
  image.SetPtr(kCvarRecordSecond + fenv::worker::kCvarRecordHelpOffset,
               help_second);
  image.SetU32(kCvarRecordSecond + fenv::worker::kCvarRecordFlagsOffset, 0u);
}

// kananlib self-check anchor: referenced by real (noinline) code below so
// the string genuinely lives in .rdata with a code xref in .text.
const char kKananAnchor[] = "FENV_KANANLIB_SELFTEST_ANCHOR_9f3c1d";

#if defined(_MSC_VER)
#define FENV_NOINLINE __declspec(noinline)
#else
#define FENV_NOINLINE __attribute__((noinline))
#endif

FENV_NOINLINE const char *KananAnchorUser() { return kKananAnchor; }

} // namespace

int main(int argc, char **argv) {
  fenv::worker::SetLogEnabled(false);

  g_system_vtable[13] = reinterpret_cast<std::uintptr_t>(&FakeFindTypeScope);
  g_type_scope_vtable[2] =
      reinterpret_cast<std::uintptr_t>(&FakeFindDeclaredClass);
  g_schema_type_vtable[3] =
      reinterpret_cast<std::uintptr_t>(&FakeSchemaTypeGetSizes);
  g_encoder_vtable[2] = reinterpret_cast<std::uintptr_t>(&FakeEncoderName);
  g_encoder_vtable[3] = reinterpret_cast<std::uintptr_t>(&FakeEncoderRange);

  Checker checker;

  // ---- synthetic scope ----------------------------------------------------
  FakeImage schema(kImageSize);
  BuildSchemaImage(schema);

  FakeSchemaSystem system;
  system.vtable = reinterpret_cast<void **>(g_system_vtable);
  system.scope = reinterpret_cast<void *>(schema.Address(0));

  SchemaWalker walker(&system);
  checker.Check(walker.Ready(), "walker accepts a SchemaSystem pointer");

  void *scope = walker.FindTypeScope("client.dll");
  checker.Check(scope == reinterpret_cast<void *>(schema.Address(0)),
                "CSchemaSystem vtable[13] returns the type scope");

  void *declared = walker.FindDeclaredClass(scope, "C_Current");
  checker.Check(declared ==
                    reinterpret_cast<void *>(schema.Address(kClassCurrent)),
                "CSchemaSystemTypeScope vtable[2] returns the class");

  checker.Check(walker.FindTypeScope(nullptr) == nullptr,
                "vtable wrapper rejects a null module name");

  // Poison the legacy-layout sizeof slot (m_NameSymbol low dword at +0x18): a
  // regression to the +0x18 class-layout heuristic would read it as the size.
  schema.At<abi::ClassInfoData>(kClassCurrent)->m_NameSymbol = 0xDEADBEEFull;

  // ---- class / enum walk --------------------------------------------------
  const bool walked = walker.WalkScope(scope, "client.dll");
  checker.Check(walked, "WalkScope resolves classes and enums");
  checker.Check(walker.classes().size() == 3, "three client classes collected",
                std::to_string(walker.classes().size()));
  checker.Check(walker.enums().size() == 2, "two enums collected",
                std::to_string(walker.enums().size()));
  checker.Check(!walker.HasClass("client.dll", "C_ServerOnly"),
                "cross-project hash entry skipped");
  checker.Check(walker.HasClass("client.dll", "C_HiddenBase"),
                "base class discovered through m_pClass");
  checker.Check(walker.HasClass("client.dll", "C_BaseEntity"),
                "second node of a hash bucket chain resolved");

  const WalkClass *current = walker.FindClass("client.dll", "C_Current");
  checker.Check(current != nullptr, "C_Current present");
  if (current != nullptr) {
    checker.Check(current->layout == fenv::ClassLayout::Current,
                  "C_Current uses the single verified layout");
    checker.Check(current->size == 0x200, "C_Current size read from +0x20",
                  std::to_string(current->size));
    checker.Check(current->fields.size() == 3,
                  "C_Current field count from +0x24",
                  std::to_string(current->fields.size()));
    checker.Check(current->bases.size() == 1 &&
                      current->bases[0].name == "C_HiddenBase" &&
                      current->bases[0].offset == 0,
                  "C_Current base class recorded with offset");
    checker.Check(current->metadata.size() == 1 &&
                      current->metadata[0] == "MClassMeta",
                  "class static metadata read from +0x26/+0x48");

    const WalkField *health = FindField(*current, "m_iHealth");
    checker.Check(health != nullptr, "m_iHealth resolved");
    if (health != nullptr) {
      checker.Check(health->offset == 0x10 && health->size == 4 &&
                        health->type == "int32",
                    "m_iHealth offset/size/type",
                    std::to_string(health->offset) + "/" +
                        std::to_string(health->size) + "/" + health->type);
      checker.Check(health->metadata.size() == 1 &&
                        health->metadata[0] == "MNetworkEnable",
                    "field metadata preserved");
    }

    const WalkField *mana = FindField(*current, "m_flMana");
    checker.Check(mana != nullptr && mana->offset == 0x14 && mana->size == 4 &&
                      mana->type == "float32",
                  "m_flMana offset/size/type");
    const WalkField *alive = FindField(*current, "m_bAlive");
    checker.Check(alive != nullptr && alive->offset == 0x18 &&
                      alive->size == 1 && alive->type == "bool",
                  "m_bAlive offset/size/type");
  }

  const WalkClass *base = walker.FindClass("client.dll", "C_BaseEntity");
  checker.Check(base != nullptr, "C_BaseEntity present");
  if (base != nullptr) {
    checker.Check(base->layout == fenv::ClassLayout::Current,
                  "second class uses the single verified layout");
    checker.Check(base->size == 0x100, "C_BaseEntity sizeof read",
                  std::to_string(base->size));
    const WalkField *model = FindField(*base, "m_nModelIndex");
    checker.Check(model != nullptr && model->offset == 0x08 &&
                      model->size == 2 && model->type == "uint16",
                  "instance field resolved");
    checker.Check(base->metadata.empty(), "class without metadata stays empty");
  }

  const WalkClass *hidden = walker.FindClass("client.dll", "C_HiddenBase");
  checker.Check(hidden != nullptr && hidden->size == 0x80 &&
                    hidden->fields.empty(),
                "discovered base class resolved");
  checker.Check(walker.probe_skips() == 0, "no probe skips on valid fixtures",
                std::to_string(walker.probe_skips()));

  // ---- P0 probe: B = P - 8 ----------------------------------------------
  namespace probe = fenv::worker::schema_probe;
  {
    const std::uintptr_t record_base = schema.Address(kClassCurrent);
    const std::uintptr_t slot =
        record_base + 8; // P: slot holding the name pointer
    checker.Check(probe::ClassBaseFromNameSlot(slot) == record_base,
                  "B = P - 8 maps the name slot to the record base");
    checker.Check(probe::ClassBaseFromNameSlot(7) == 0,
                  "name-slot underflow is not a base");

    probe::ProbeResult result;
    const char *reason = nullptr;
    checker.Check(probe::ProbeClassFromNameSlot(slot, result, reason) &&
                      result.base == record_base &&
                      result.name == "C_Current" && result.size == 0x200 &&
                      result.field_count == 3 && result.base_count == 1 &&
                      result.fields == schema.Address(kFieldsCurrent) &&
                      result.bases == schema.Address(kBasesCurrent) &&
                      result.scope == schema.Address(0) &&
                      result.flags == 0x243 && !result.pre_registration,
                  "live record probes through P with the full §0 slice");

    probe::ProbeResult pre;
    checker.Check(
        probe::ProbeClassRecord(schema.Address(kProbePreReg), pre, reason) &&
            pre.pre_registration && pre.name == "C_PreReg" && pre.scope == 0 &&
            pre.size == 0x40,
        "pre-registration record (canonical 0, scope 0) accepted");

    probe::ProbeResult dup;
    checker.Check(
        probe::ProbeClassRecord(schema.Address(kProbeDup), dup, reason) &&
            !dup.pre_registration && dup.name == "C_Current",
        "duplicate canonical with the same name accepted");

    struct DriftCase {
      std::size_t offset;
      const char *reason;
    };
    const DriftCase drift_cases[] = {
        {kProbeDupBad, "canonical-name-mismatch"},
        {kProbeDriftSize, "size-out-of-range"},
        {kProbeDriftFields, "fields-null-with-count"},
        {kProbeDriftScope, "scope-null-post-registration"},
        {kProbeDriftCanonical, "canonical-name-mismatch"},
        {kProbeDriftName, "name-unreadable"},
        {kProbeDriftBases, "base-count-out-of-range"},
        {kProbeDriftNullName, "name-pointer-invalid"},
    };
    for (const DriftCase &drift : drift_cases) {
      probe::ProbeResult bad;
      const char *drift_reason = nullptr;
      const bool ok = probe::ProbeClassRecord(schema.Address(drift.offset), bad,
                                              drift_reason);
      checker.Check(!ok && drift_reason != nullptr &&
                        std::strcmp(drift_reason, drift.reason) == 0 &&
                        bad.base == 0 && bad.size == 0 && bad.name.empty() &&
                        bad.fields == 0,
                    "drift rejected without fallback values", drift.reason);
    }

    probe::ProbeResult zero;
    const char *zero_reason = nullptr;
    checker.Check(!probe::ProbeClassRecord(0, zero, zero_reason) &&
                      std::strcmp(zero_reason, "base-below-valid-floor") == 0,
                  "null base is drift");
    probe::ProbeResult underflow;
    const char *underflow_reason = nullptr;
    checker.Check(
        !probe::ProbeClassFromNameSlot(0, underflow, underflow_reason) &&
            std::strcmp(underflow_reason, "name-slot-underflow") == 0,
        "null name slot is drift");

    WalkClass drift_out;
    const int skips_before = walker.probe_skips();
    checker.Check(!walker.ResolveClass(
                      reinterpret_cast<void *>(schema.Address(kProbeDriftSize)),
                      "client.dll", drift_out) &&
                      walker.probe_skips() == skips_before + 1,
                  "walker fail-closes a drifted record with a counted skip");
  }

  const WalkEnum *flags = FindEnum(walker, "ESampleFlags");
  checker.Check(flags != nullptr && flags->size == 4 &&
                    flags->values.size() == 3,
                "enum width and values");
  if (flags != nullptr && flags->values.size() == 3) {
    checker.Check(
        flags->values[0].name == "FLAG_A" && flags->values[0].value == 1 &&
            flags->values[1].value == 2 && flags->values[2].value == 4,
        "enumerator names and values");
  }
  const WalkEnum *mode = FindEnum(walker, "EMode");
  checker.Check(mode != nullptr && mode->size == 1 &&
                    mode->values.size() == 2 && mode->values[1].value == 1,
                "second enum resolved");
  checker.Check(flags != nullptr && flags->metadata.size() == 1 &&
                    flags->metadata[0] == "EFlagsMeta",
                "enum static metadata read from +0x1E/+0x30");

  // ---- RTTI ---------------------------------------------------------------
  FakeImage rtti_image(kRttiImageSize);
  BuildRttiImage(rtti_image);

  checker.Check(fenv::worker::DemangleRttiName(".?AVC_BaseEntity@@") ==
                    "C_BaseEntity",
                "RTTI name demangling");
  checker.Check(fenv::worker::DemangleRttiName("C_BaseEntity").empty(),
                "non-RTTI names are rejected");

  // ---- unterminated engine strings ---------------------------------------
  {
    char run[200];
    std::memset(run, 'A', sizeof(run));
    const std::uintptr_t run_address = reinterpret_cast<std::uintptr_t>(run);
    const char *raw = nullptr;
    checker.Check(!fenv::worker::ReadString(run_address, raw),
                  "ReadString rejects a string without a NUL in 127 chars");
    char copy[128];
    std::memset(copy, 'x', sizeof(copy));
    checker.Check(
        !fenv::worker::ReadStringCopy(run_address, copy, sizeof(copy)) &&
            copy[0] == '\0',
        "ReadStringCopy rejects an unterminated string");

    char max_length[200] = {};
    std::memset(max_length, 'A', 127);
    checker.Check(fenv::worker::ReadString(
                      reinterpret_cast<std::uintptr_t>(max_length), raw) &&
                      std::strlen(raw) == 127,
                  "a 127-character string is accepted");

    char nul_at_128[200] = {};
    std::memset(nul_at_128, 'A', 128);
    checker.Check(!fenv::worker::ReadString(
                      reinterpret_cast<std::uintptr_t>(nul_at_128), raw),
                  "a terminator at index 128 is rejected");

    char small[8];
    std::memset(small, 'x', sizeof(small));
    checker.Check(!fenv::worker::ReadStringCopy(
                      reinterpret_cast<std::uintptr_t>(max_length), small,
                      sizeof(small)) &&
                      small[0] == '\0',
                  "ReadStringCopy rejects a string that does not fit");
  }

  // A predictable run ending exactly at an inaccessible page must be rejected
  // without touching the next page: this is the over-read the 127-char bound
  // is meant to prevent.
  {
    SYSTEM_INFO system_info = {};
    ::GetSystemInfo(&system_info);
    const std::size_t page = system_info.dwPageSize;
    auto *memory = static_cast<char *>(::VirtualAlloc(
        nullptr, page * 2, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    checker.Check(memory != nullptr && page >= 256,
                  "guard-page fixture allocated");
    if (memory != nullptr && page >= 256) {
      DWORD previous = 0;
      ::VirtualProtect(memory + page, page, PAGE_NOACCESS, &previous);
      char *edge = memory + page - 128;

      std::memset(edge, 'B', 128); // no terminator inside the readable page
      const char *raw = nullptr;
      char copy[128];
      checker.Check(!fenv::worker::ReadString(
                        reinterpret_cast<std::uintptr_t>(edge), raw),
                    "ReadString rejects a run ending at an unmapped page");
      checker.Check(
          !fenv::worker::ReadStringCopy(reinterpret_cast<std::uintptr_t>(edge),
                                        copy, sizeof(copy)),
          "ReadStringCopy rejects a run ending at an unmapped page");

      std::memset(edge, 'B', 127);
      edge[127] = '\0';
      checker.Check(fenv::worker::ReadString(
                        reinterpret_cast<std::uintptr_t>(edge), raw) &&
                        std::strlen(raw) == 127,
                    "a terminated string at the page edge is accepted");
      ::VirtualFree(memory, 0, MEM_RELEASE);
    }
  }

  // ---- bounded RTTI names -------------------------------------------------
  {
    char padded[300];
    std::memset(padded, 'A', sizeof(padded));
    std::memcpy(padded, ".?AV", 4);
    checker.Check(
        fenv::worker::DemangleRttiNameBounded(padded, sizeof(padded)).empty(),
        "RTTI demangler rejects a name without '@@' in range");
    checker.Check(fenv::worker::DemangleRttiNameBounded(".?AVCFoo@@", 10) ==
                      "CFoo",
                  "bounded RTTI demangler resolves a terminated descriptor");
    checker.Check(fenv::worker::DemangleRttiNameBounded(".?AV", 3).empty(),
                  "bounded RTTI demangler rejects a short buffer");
  }

  // ---- shared %TEMP% resolution ------------------------------------------
  {
    const std::wstring suffix = L"fenv-schema-self-test-probe";
    const std::wstring probe = fenv::worker::TempPathW(suffix.c_str());
    checker.Check(!probe.empty() && probe.size() > suffix.size() &&
                      probe.compare(probe.size() - suffix.size(), suffix.size(),
                                    suffix) == 0,
                  "worker resolves %TEMP% through the wide API");
    if (!probe.empty()) {
      checker.Check(fenv::worker::WriteTextFileW(probe, "probe"),
                    "worker writes through a wide %TEMP% path");
      ::DeleteFileW(probe.c_str());
    }
  }

  const std::vector<RttiClass> rtti =
      fenv::worker::ScanRttiModule(rtti_image.base(), rtti_image.size());
  checker.Check(rtti.size() == 1, "one RTTI class discovered",
                std::to_string(rtti.size()));
  if (rtti.size() == 1) {
    checker.Check(rtti[0].name == "CFoo", "RTTI class name");
    checker.Check(rtti[0].parent == "CBar", "RTTI direct parent");
    checker.Check(rtti[0].chain.size() == 2 && rtti[0].chain[0] == "CFoo" &&
                      rtti[0].chain[1] == "CBar",
                  "RTTI inheritance chain");
    checker.Check(rtti[0].vtable_rva == 0x1208, "RTTI vtable RVA",
                  Hex(rtti[0].vtable_rva));
    checker.Check(rtti[0].function_count == 2, "RTTI vtable slot count",
                  std::to_string(rtti[0].function_count));
  }

  // A section header is untrusted input: a VirtualSize larger than the module
  // must be clamped to SizeOfImage instead of widening the unguarded .rdata
  // scan, and a VA outside the image must drop the section entirely.
  {
    const std::size_t section_offset =
        kRttiNtOffset + offsetof(IMAGE_NT_HEADERS64, OptionalHeader) +
        sizeof(IMAGE_OPTIONAL_HEADER64);
    FakeImage oversized(kRttiImageSize);
    BuildRttiImage(oversized);
    auto *sections = reinterpret_cast<IMAGE_SECTION_HEADER *>(oversized.data() +
                                                              section_offset);
    sections[0].Misc.VirtualSize = 0xFFFFFFFF;
    const std::vector<RttiClass> clamped =
        fenv::worker::ScanRttiModule(oversized.base(), oversized.size());
    checker.Check(clamped.size() == 1 && clamped[0].name == "CFoo" &&
                      clamped[0].vtable_rva == 0x1208,
                  "an oversized .rdata size is clamped to the module",
                  std::to_string(clamped.size()));

    FakeImage outside(kRttiImageSize);
    BuildRttiImage(outside);
    auto *outside_sections = reinterpret_cast<IMAGE_SECTION_HEADER *>(
        outside.data() + section_offset);
    outside_sections[0].VirtualAddress = 0x100000;
    const std::vector<RttiClass> skipped =
        fenv::worker::ScanRttiModule(outside.base(), outside.size());
    checker.Check(skipped.size() == 1 && skipped[0].name == "CFoo" &&
                      skipped[0].vtable_rva == 0,
                  "a .rdata VA outside the image is ignored",
                  std::to_string(skipped.size()));
  }

  // ---- IR + JSON ----------------------------------------------------------
  std::vector<RttiRecord> records;
  if (!rtti.empty())
    records.push_back(RttiRecord{"client.dll", rtti[0]});

  fenv::DumpIR ir;
  fenv::worker::BuildDumpIR(walker, records, ir);

  // ---- netprops collector -------------------------------------------------
  FakeImage netprops_image(kNetpropsImageSize);
  BuildNetpropsImage(netprops_image);

  std::vector<fenv::NetpropIR> netprops_rows;
  fenv::worker::NetpropsCollector netprops_collector(
      reinterpret_cast<void *>(netprops_image.base()));
  checker.Check(netprops_collector.Ready(),
                "netprops collector accepts a singleton pointer");
  checker.Check(netprops_collector.Collect(netprops_rows),
                "netprops collector emits rows");
  const fenv::worker::NetpropsStats netstats = netprops_collector.stats();

  checker.Check(netprops_rows.size() == 6,
                "six netprop rows (dedupe + one permutation)",
                std::to_string(netprops_rows.size()));
  checker.Check(netstats.pages == 6 && netstats.page_errors == 0,
                "six pages snapshotted under their shared locks",
                std::to_string(netstats.pages) + "/" +
                    std::to_string(netstats.page_errors));
  checker.Check(netstats.page_entries == 6 && netstats.invalid_serializers == 4,
                "page entry and invalid-pointer skip counters",
                std::to_string(netstats.page_entries) + "/" +
                    std::to_string(netstats.invalid_serializers));
  checker.Check(netstats.serializers == 4 && netstats.permutations == 1,
                "unique serializers and permutation counters",
                std::to_string(netstats.serializers) + "/" +
                    std::to_string(netstats.permutations));
  checker.Check(netstats.duplicate_entries == 1 && netstats.cycles == 1,
                "duplicate entry and cycle guarded",
                std::to_string(netstats.duplicate_entries) + "/" +
                    std::to_string(netstats.cycles));
  checker.Check(netstats.invalid_fields == 1,
                "null field-serializer record skipped",
                std::to_string(netstats.invalid_fields));
  // 4 of the 6 fixture rows carry an encoder pointer; every one of them is
  // reported unavailable instead of being called.
  checker.Check(netstats.encoder_unavailable == 4 &&
                    netstats.bitcount_unavailable == 4,
                "encoder presence counted as an honest skip",
                std::to_string(netstats.encoder_unavailable) + "/" +
                    std::to_string(netstats.bitcount_unavailable));
  checker.Check(g_encoder_name_calls == 0 && g_encoder_range_calls == 0,
                "no encoder vtable slot was ever called",
                std::to_string(g_encoder_name_calls) + "/" +
                    std::to_string(g_encoder_range_calls));
  checker.Check(netstats.user_group_missing == 1,
                "missing send-node table counted",
                std::to_string(netstats.user_group_missing));
  checker.Check(netstats.callback_truncated == 1,
                "second change callback counted as truncated",
                std::to_string(netstats.callback_truncated));

  const fenv::NetpropIR *health_row =
      FindNetprop(netprops_rows, "C_TestEntity", "m_iHealth", 7);
  checker.Check(health_row != nullptr, "health netprop row present");
  if (health_row != nullptr) {
    checker.Check(health_row->module == "networksystem.dll" &&
                      health_row->type == "int32" && health_row->offset == 0x10,
                  "netprop module/type/storage offset");
    checker.Check(health_row->priority == 0x20 && health_row->flags == 0 &&
                      health_row->group_index == 0,
                  "netprop priority/flags/group");
    checker.Check(health_row->bit_count == 0 && health_row->encode_flags == 0 &&
                      health_row->encoder.empty(),
                  "encoder slice reported as unavailable, not guessed",
                  std::to_string(health_row->bit_count) + "/" +
                      std::to_string(health_row->encode_flags));
    checker.Check(health_row->user_group == "base" &&
                      health_row->path == "C_TestEntity.m_iHealth",
                  "send-node name and derived field path");
    checker.Check(health_row->change_callback == "OnHealthChanged" &&
                      health_row->change_tag == 5,
                  "change callback name/tag");
    checker.Check(health_row->offset_delta == 4, "per-field offset delta");
  }

  const fenv::NetpropIR *mana_row =
      FindNetprop(netprops_rows, "C_TestEntity", "m_flMana", 7);
  checker.Check(mana_row != nullptr && mana_row->bit_count == 0 &&
                    mana_row->encode_flags == 0 && mana_row->encoder.empty() &&
                    mana_row->user_group == "mana_group" &&
                    mana_row->group_index == 1,
                "encoder slice unavailable; send-node group still resolved");

  const fenv::NetpropIR *flags_row =
      FindNetprop(netprops_rows, "C_TestEntity", "m_bNetworkFlags", 7);
  checker.Check(flags_row != nullptr && flags_row->flags == 0x14 &&
                    flags_row->priority == 0x7F &&
                    flags_row->polymorphic_count == 2 &&
                    flags_row->bit_count == 0,
                "fake/signed-enum flags, lowest priority, polymorphic count");

  const fenv::NetpropIR *perm_row =
      FindNetprop(netprops_rows, "C_TestEntity", "m_flPermuted", 8);
  checker.Check(perm_row != nullptr && perm_row->offset == 0x20,
                "permutation chained through serializer+0x20 emitted");

  const fenv::NetpropIR *third_row =
      FindNetprop(netprops_rows, "C_ThirdEntity", "m_bThird", 1);
  checker.Check(third_row != nullptr && third_row->user_group.empty() &&
                    third_row->flags == 0x40,
                "serializer without send-node table keeps an empty user group");

  std::vector<fenv::NetpropIR> empty_rows;
  fenv::worker::NetpropsCollector unavailable(nullptr);
  checker.Check(!unavailable.Ready() && !unavailable.Collect(empty_rows) &&
                    empty_rows.empty(),
                "null singleton is a zero-row result, not a crash");

  ir.netprops = netprops_rows;
  fenv::Canonicalize(ir);

  checker.Check(ir.meta.mode == "live", "IR meta marks a live dump");
  checker.Check(ir.classes.size() == 3, "IR classes",
                std::to_string(ir.classes.size()));
  checker.Check(ir.fields.size() == 4, "IR instance fields",
                std::to_string(ir.fields.size()));
  checker.Check(ir.statics.empty(),
                "IR has no static-field rows (absent from the verified ABI)",
                std::to_string(ir.statics.size()));
  checker.Check(ir.enums.size() == 2, "IR enums",
                std::to_string(ir.enums.size()));
  checker.Check(ir.rtti_classes.size() == 1, "IR RTTI rows",
                std::to_string(ir.rtti_classes.size()));
  checker.Check(ir.netprops.size() == 6, "IR netprops rows",
                std::to_string(ir.netprops.size()));

  const fenv::ClassIR *current_ir = FindClassIR(ir, "C_Current");
  checker.Check(current_ir != nullptr, "IR has C_Current");
  if (current_ir != nullptr) {
    checker.Check(current_ir->layout == fenv::ClassLayout::Current &&
                      current_ir->parent == "C_HiddenBase" &&
                      current_ir->bases.size() == 1,
                  "IR class layout/parent/bases");
  }
  const fenv::FieldIR *health_ir = FindFieldIR(ir, "C_Current", "m_iHealth");
  checker.Check(health_ir != nullptr && health_ir->offset == 0x10 &&
                    health_ir->size == 4 && health_ir->metadata.size() == 1,
                "IR field offset/size/metadata");

  const fenv::ModuleIR *client_module = FindModuleIR(ir, "client.dll");
  checker.Check(client_module != nullptr, "IR module row for client.dll");
  if (client_module != nullptr) {
    checker.Check(client_module->class_count == 3 &&
                      client_module->field_count == 4 &&
                      client_module->static_field_count == 0 &&
                      client_module->enum_count == 2 &&
                      client_module->rtti_class_count == 1,
                  "per-module counters");
  }

  checker.Check(
      ir.meta.schema_class_count == 3 && ir.meta.schema_field_count == 4 &&
          ir.meta.schema_static_field_count == 0 &&
          ir.meta.schema_enum_count == 2 &&
          ir.meta.schema_enumerator_count == 5 && ir.meta.rtti_class_count == 1,
      "IR meta counters");

  const std::string pretty = fenv::Serialize(ir, true);
  const std::string pretty_again = fenv::Serialize(ir, true);
  const std::string compact = fenv::Serialize(ir, false);

  checker.Check(fenv::Serialize(ir, true) == pretty,
                "serializer is idempotent");
  checker.Check(JsonWellFormed(pretty), "pretty JSON is structurally valid");
  checker.Check(JsonWellFormed(compact), "compact JSON is structurally valid");
  checker.Check(compact.find('\n') == compact.size() - 1,
                "compact form is a single line");

  checker.Check(Contains(pretty, "\"mode\": \"live\""), "mode serialized");
  checker.Check(Contains(pretty, "\"format_version\": 1"),
                "IR format version serialized");
  checker.Check(Contains(pretty, "\"layout\": \"current\""),
                "single verified class layout serialized");
  checker.Check(Contains(pretty, "\"MNetworkEnable\""),
                "field metadata serialized");
  checker.Check(Contains(pretty, "\"MClassMeta\""),
                "class static metadata serialized");
  checker.Check(Contains(pretty, "\"EFlagsMeta\""),
                "enum static metadata serialized");
  checker.Check(Contains(pretty, "\"statics\""), "statics collection present");
  checker.Check(Contains(pretty, "\"ESampleFlags\""), "enum serialized");
  checker.Check(Contains(pretty, "\"rtti_classes\""),
                "RTTI collection present");
  checker.Check(Contains(pretty, "\"CFoo\"") && Contains(pretty, "\"CBar\""),
                "RTTI rows serialized");
  checker.Check(Contains(pretty, "\"netprops\""),
                "netprops collection present");
  checker.Check(Contains(pretty, "\"path\": \"C_TestEntity.m_iHealth\""),
                "derived netprop field path serialized");
  checker.Check(Contains(pretty, "\"bit_count\": 0"),
                "unavailable bit count serialized as 0");
  checker.Check(Contains(pretty, "\"encoder\": \"\"") &&
                    !Contains(pretty, "quantized_float"),
                "no fabricated encoder name serialized");
  checker.Check(Contains(pretty, "\"user_group\": \"mana_group\""),
                "netprop user group serialized");
  checker.Check(Contains(pretty, "\"change_callback\": \"OnHealthChanged\""),
                "netprop change callback serialized");
  checker.Check(Contains(pretty, "\"serializer_version\": 8"),
                "permutation serializer version serialized");
  checker.Check(Contains(pretty, "\"schema_class_count\": 3"),
                "meta class count serialized");
  checker.Check(Contains(pretty, "\"schema_enumerator_count\": 5"),
                "meta enumerator count serialized");
  checker.Check(pretty_again == pretty, "second serialization is identical");

  checker.Check(Contains(pretty, "\"C_ServerOnly\"") == false,
                "cross-project class is absent from the JSON");


  // ---- live-shape hash traversal (regression for the first live dump) ------
  //
  // The first live dump collected exactly one class per bucket (256 of 7116
  // pool elements for client.dll) because the bucket walk stopped at the
  // `m_pFirst` node before following the chain; enums were worse (7 of 119)
  // because the enum container was read from a hardcoded offset. These
  // fixtures encode the live shape and the corrected contract:
  //   * a 40-node chain whose m_pFirst == m_pFirstUncommitted (live shape);
  //   * a chain anchored at m_pFirst with the uncommitted head at its tail;
  //   * a free/uncommitted chain reachable only from pool+0x20;
  //   * a plausible-looking decoy header at the old +0x1DD0 and the real enum
  //     container at +0x1DE0.
  {
    constexpr std::size_t kLiveImageSize = 0x8000;
    constexpr int kLiveChain = 40;
    constexpr std::size_t kLiveNames = 0x3800;
    constexpr std::size_t kLiveNodes = 0x4000;
    constexpr std::size_t kAltNodes = 0x4400;
    constexpr std::size_t kFreeNodes = 0x4500;
    constexpr std::size_t kAltRecords = 0x4800;
    constexpr std::size_t kFreeRecords = 0x4B00;
    constexpr std::size_t kLiveRecords = 0x5000;
    constexpr std::size_t kLiveEnums = 0x7C00;
    constexpr std::size_t kLiveEnumValues = 0x7E00;
    constexpr std::size_t kLiveEnumHash = 0x1DE0;
    constexpr std::size_t kDecoyEnumHash = 0x1DD0;
    constexpr std::size_t kLiveModuleName = 0x3F00;

    FakeImage live_image(kLiveImageSize);
    const std::uintptr_t live_scope = live_image.Address(0);
    live_image.SetString(kLiveModuleName, "fixture.dll");

    const auto live_name = [&](int index) {
      return kLiveNames + static_cast<std::size_t>(index) * 0x20;
    };
    const auto live_record = [&](int index) {
      return kLiveRecords + static_cast<std::size_t>(index) * 0x100;
    };

    // 40 classes for the live-shape chain.
    for (int i = 0; i < kLiveChain; ++i) {
      const std::string name = "C_Live" + std::to_string(i);
      live_image.SetString(live_name(i), name.c_str());
      WriteClass(live_image, live_record(i), live_name(i), kLiveModuleName, 0x40,
                 0, 0, 0, 0, 0, 0, live_scope, 8, 0x243);
    }
    // Chain: head is both anchors, nodes link forward.
    for (int i = 0; i < kLiveChain; ++i) {
      const std::size_t node = kLiveNodes + static_cast<std::size_t>(i) * 0x18;
      live_image.SetPtr(node + abi::kHashNodeNextOffset,
                        i + 1 < kLiveChain
                            ? live_image.Address(kLiveNodes +
                                                 static_cast<std::size_t>(i + 1) * 0x18)
                            : 0);
      live_image.SetPtr(node + abi::kHashNodeValueOffset,
                        live_image.Address(live_record(i)));
    }
    const std::size_t live_bucket =
        abi::kHashBucketsOffset; // bucket 0 of the class hash
    live_image.SetPtr(abi::kTypeScopeClassHashOffset + live_bucket +
                          abi::kHashBucketFirstOffset,
                      live_image.Address(kLiveNodes));
    live_image.SetPtr(abi::kTypeScopeClassHashOffset + live_bucket +
                          abi::kHashBucketChainHeadOffset,
                      live_image.Address(kLiveNodes));

    // Reverse orientation: m_pFirst is the head, m_pFirstUncommitted the tail.
    for (int i = 0; i < 3; ++i) {
      const std::string name = "C_Alt" + std::to_string(i);
      live_image.SetString(live_name(40 + i), name.c_str());
      WriteClass(live_image, kAltRecords + static_cast<std::size_t>(i) * 0x100,
                 live_name(40 + i), kLiveModuleName, 0x40, 0, 0, 0, 0, 0, 0,
                 live_scope, 8, 0x243);
      const std::size_t node =
          kAltNodes + static_cast<std::size_t>(i) * 0x18;
      live_image.SetPtr(node + abi::kHashNodeNextOffset,
                        i + 1 < 3 ? live_image.Address(
                                        kAltNodes + static_cast<std::size_t>(i + 1) * 0x18)
                                  : 0);
      live_image.SetPtr(node + abi::kHashNodeValueOffset,
                        live_image.Address(kAltRecords +
                                           static_cast<std::size_t>(i) * 0x100));
    }
    const std::size_t alt_bucket =
        abi::kHashBucketsOffset + 1 * abi::kHashBucketStride;
    live_image.SetPtr(abi::kTypeScopeClassHashOffset + alt_bucket +
                          abi::kHashBucketFirstOffset,
                      live_image.Address(kAltNodes));
    live_image.SetPtr(abi::kTypeScopeClassHashOffset + alt_bucket +
                          abi::kHashBucketChainHeadOffset,
                      live_image.Address(kAltNodes + 2 * 0x18));

    // Free/uncommitted chain: only reachable from pool+0x20, linked via +0x00.
    for (int i = 0; i < 2; ++i) {
      const std::string name = "C_Free" + std::to_string(i);
      live_image.SetString(live_name(43 + i), name.c_str());
      WriteClass(live_image, kFreeRecords + static_cast<std::size_t>(i) * 0x100,
                 live_name(43 + i), kLiveModuleName, 0x40, 0, 0, 0, 0, 0, 0,
                 live_scope, 8, 0x243);
      const std::size_t node =
          kFreeNodes + static_cast<std::size_t>(i) * 0x18;
      live_image.SetPtr(node, i + 1 < 2 ? live_image.Address(
                                             kFreeNodes + 0x18)
                                       : 0);
      live_image.SetPtr(node + abi::kHashNodeValueOffset,
                        live_image.Address(kFreeRecords +
                                           static_cast<std::size_t>(i) * 0x100));
    }
    live_image.SetPtr(abi::kTypeScopeClassHashOffset +
                          abi::kHashFreeListOffsetV2,
                      live_image.Address(kFreeNodes));

    // Declared pool counts: 45 blocks allocated, 50 peak.
    live_image.SetI32(abi::kTypeScopeClassHashOffset +
                          abi::kHashElementCountOffset,
                      kLiveChain + 3 + 2);
    live_image.SetI32(abi::kTypeScopeClassHashOffset +
                          abi::kHashElementCountOffset + 4,
                      kLiveChain + 10);

    // Decoy header at the previously hardcoded enum offset: a plausible count
    // whose bucket array backs nothing, so the coherence gate must reject it.
    live_image.SetI32(kDecoyEnumHash + abi::kHashElementCountOffset, 100);

    // Real enum container at +0x1DE0 with three bindings.
    for (int i = 0; i < 3; ++i) {
      const std::string name = "E_Shift" + std::to_string(i);
      live_image.SetString(live_name(45 + i), name.c_str());
      const std::size_t values =
          kLiveEnumValues + static_cast<std::size_t>(i) * 0x20;
      live_image.SetString(live_name(50 + i), ("E_ShiftValue" + std::to_string(i)).c_str());
      WriteEnumerator(live_image, values, live_name(50 + i), i);
      WriteEnum(live_image, kLiveEnums + static_cast<std::size_t>(i) * 0x50,
                live_name(45 + i), 4, 1, values);
      const std::size_t node =
          kAltNodes + 0x200 + static_cast<std::size_t>(i) * 0x18;
      live_image.SetPtr(node + abi::kHashNodeNextOffset, 0);
      live_image.SetPtr(node + abi::kHashNodeValueOffset,
                        live_image.Address(kLiveEnums +
                                           static_cast<std::size_t>(i) * 0x50));
      live_image.SetPtr(kLiveEnumHash + abi::kHashBucketsOffset +
                            static_cast<std::size_t>(i) * abi::kHashBucketStride +
                            abi::kHashBucketFirstOffset,
                        live_image.Address(node));
      live_image.SetPtr(kLiveEnumHash + abi::kHashBucketsOffset +
                            static_cast<std::size_t>(i) * abi::kHashBucketStride +
                            abi::kHashBucketChainHeadOffset,
                        live_image.Address(node));
    }
    live_image.SetI32(kLiveEnumHash + abi::kHashElementCountOffset, 3);
    live_image.SetI32(kLiveEnumHash + abi::kHashElementCountOffset + 4, 3);

    SchemaWalker live_walker(nullptr);
    const bool walked_live =
        live_walker.WalkScope(reinterpret_cast<void *>(live_scope),
                              "fixture.dll");
    checker.Check(walked_live, "live-shape scope walked");
    checker.Check(live_walker.classes().size() == 45,
                  "40-node chain + reverse chain + free chain fully collected",
                  std::to_string(live_walker.classes().size()));
    checker.Check(live_walker.HasClass("fixture.dll", "C_Live0") &&
                      live_walker.HasClass("fixture.dll", "C_Live39"),
                  "first and last node of the live-shape chain resolved");
    checker.Check(live_walker.HasClass("fixture.dll", "C_Alt0") &&
                      live_walker.HasClass("fixture.dll", "C_Alt2"),
                  "reverse-oriented chain fully collected");
    checker.Check(live_walker.HasClass("fixture.dll", "C_Free0") &&
                      live_walker.HasClass("fixture.dll", "C_Free1"),
                  "free/uncommitted chain collected");
    checker.Check(live_walker.enums().size() == 3,
                  "enum container found by probing, not by a fixed offset",
                  std::to_string(live_walker.enums().size()));
    bool saw_shift_enum = false;
    for (const WalkEnum &entry : live_walker.enums()) {
      if (entry.name == "E_Shift2" && entry.values.size() == 1)
        saw_shift_enum = true;
    }
    checker.Check(saw_shift_enum, "shifted enum container bindings resolved");
  }

  // ---- encoding known-answer vectors -------------------------------------
  {
    checker.Check(fenv::worker::Base64Encode(nullptr, 0).empty(),
                  "base64 of an empty buffer is empty");
    const std::string abc = "abc";
    checker.Check(fenv::worker::Base64Encode(
                      reinterpret_cast<const std::uint8_t *>(abc.data()),
                      abc.size()) == "YWJj",
                  "base64 known answer (abc)");
    const std::string ab = "ab";
    checker.Check(fenv::worker::Base64Encode(
                      reinterpret_cast<const std::uint8_t *>(ab.data()),
                      ab.size()) == "YWI=",
                  "base64 padding (ab)");
    checker.Check(fenv::worker::Sha256Hex(nullptr, 0) ==
                      "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855",
                  "sha256 known answer (empty)");
    checker.Check(fenv::worker::Sha256Hex(
                      reinterpret_cast<const std::uint8_t *>(abc.data()),
                      abc.size()) ==
                      "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
                  "sha256 known answer (abc)");
    struct ShaVector {
      std::size_t length;
      const char *digest;
    };
    const ShaVector vectors[] = {
        {55, "9f4390f8d30c2dd92ec9f095b65e2b9ae9b0a925a5258e241c9f1e910f734318"},
        {56, "b35439a4ac6f0948b6d6f9e3c6af0f5f590ce20f1bde7090ef7970686ec6738a"},
        {63, "7d3e74a05d7db15bce4ad9ec0658ea98e3f06eeecf16b4c6fff2da457ddc2f34"},
        {64, "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb"},
        {65, "635361c48bb9eab14198e76ea8ab7f1a41685d6ad62aa9146d301d4f17eb0ae0"},
        {128, "6836cf13bac400e9105071cd6af47084dfacad4e5e302c94bfed24e013afb73e"},
    };
    for (const ShaVector &vector : vectors) {
      const std::string text(vector.length, 'a');
      checker.Check(
          fenv::worker::Sha256Hex(
              reinterpret_cast<const std::uint8_t *>(text.data()),
              text.size()) == vector.digest,
          "sha256 known answer (a x " + std::to_string(vector.length) + ")");
    }
  }

  // ---- probe + wire IR contract -----------------------------------------
  {
    fenv::ProbeIR probe;
    probe.name = "order_queue";
    probe.status = fenv::ProbeStatus::Blocked;
    probe.reason = "order-manager-root-unverified";
    probe.module = "client.dll";
    probe.observed = 0;
    probe.resolved = 3;
    probe.skipped = 0;
    fenv::ProbeAnchorIR anchor_row;
    anchor_row.module = "client.dll";
    anchor_row.name = "OrderQueueCount";
    anchor_row.rva = 0x1C1A181;
    anchor_row.value = 0x9A0;
    probe.anchors.push_back(anchor_row);

    fenv::WireBlobIR blob;
    blob.module = "engine2.dll";
    blob.name = "netmessages.proto";
    blob.package = "protocol";
    blob.syntax = "proto2";
    blob.rva = 0x564AB0;
    blob.size = 3;
    blob.message_count = 65;
    blob.enum_count = 11;
    blob.sha256 = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";
    blob.data_base64 = "YWJj";
    blob.file = "fenv-wire/engine2.dll__netmessages.proto.bin";

    fenv::DumpIR probe_ir;
    probe_ir.probes.push_back(probe);
    probe_ir.wire.push_back(blob);
    const std::string probe_json = fenv::Serialize(probe_ir, true);
    checker.Check(Contains(probe_json, "\"probes\"") &&
                      Contains(probe_json, "\"status\": \"blocked\"") &&
                      Contains(probe_json, "\"reason\": \"order-manager-root-unverified\"") &&
                      Contains(probe_json, "\"value\": 2464"),
                  "probe row serialized with its anchor displacement");
    checker.Check(Contains(probe_json, "\"wire\"") &&
                      Contains(probe_json, "\"name\": \"netmessages.proto\"") &&
                      Contains(probe_json, "\"data_base64\": \"YWJj\"") &&
                      Contains(probe_json, "\"file\": \"fenv-wire/engine2.dll__netmessages.proto.bin\"") &&
                      Contains(probe_json, "\"sha256\": \"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad\""),
                  "wire blob serialized with digest and payload");
    checker.Check(fenv::Serialize(probe_ir, true) == probe_json,
                  "probe/wire serialization is deterministic");

    // The offline walker IR has no probe/wire rows but still emits both keys.
    checker.Check(ir.probes.empty() && ir.wire.empty(),
                  "walker IR leaves probe/wire collections empty");
    checker.Check(Contains(pretty, "\"probes\": []") &&
                      Contains(pretty, "\"wire\": []"),
                  "empty probe/wire collections are serialized as []");

  }

  // ---- order-queue reader (count only, fail closed) ----------------------
  {
    FakeImage queue_image(0x4000);
    constexpr std::size_t kOwner = 0x0100;
    constexpr std::size_t kEntries = 0x2000;
    const std::uintptr_t owner = queue_image.Address(kOwner);
    const std::uintptr_t entries = queue_image.Address(kEntries);

    fenv::worker::OrderQueueView view;
    const char *reason = nullptr;
    queue_image.SetI32(kOwner + 0x9A0, 3);
    queue_image.SetPtr(kOwner + 0x9A8, entries);
    checker.Check(fenv::worker::ReadOrderQueue(owner, view, reason) &&
                      view.count == 3 && view.entries_readable &&
                      std::strcmp(reason, "ok") == 0,
                  "order queue count+entries read for a resolved owner");

    queue_image.SetI32(kOwner + 0x9A0, 0);
    checker.Check(fenv::worker::ReadOrderQueue(owner, view, reason) &&
                      view.count == 0 && view.entries_readable,
                  "empty order queue needs no entry dereference");

    queue_image.SetI32(kOwner + 0x9A0, -1);
    checker.Check(!fenv::worker::ReadOrderQueue(owner, view, reason) &&
                      std::strcmp(reason, "count-negative") == 0,
                  "negative queue count is drift");
    queue_image.SetI32(kOwner + 0x9A0, 1000);
    checker.Check(!fenv::worker::ReadOrderQueue(owner, view, reason) &&
                      std::strcmp(reason, "count-out-of-range") == 0,
                  "implausible queue count is drift");
    queue_image.SetI32(kOwner + 0x9A0, 2);
    queue_image.SetPtr(kOwner + 0x9A8, 0);
    checker.Check(!fenv::worker::ReadOrderQueue(owner, view, reason) &&
                      std::strcmp(reason, "entries-invalid") == 0,
                  "null entry array with a non-zero count is drift");
    queue_image.SetPtr(kOwner + 0x9A8, 0x10);
    checker.Check(!fenv::worker::ReadOrderQueue(owner, view, reason) &&
                      std::strcmp(reason, "entries-invalid") == 0,
                  "entry array below the valid-address floor is drift");
    queue_image.SetPtr(kOwner + 0x9A8, entries);
    checker.Check(!fenv::worker::ReadOrderQueue(0, view, reason) &&
                      std::strcmp(reason, "owner-invalid") == 0,
                  "null owner is never read");
  }

  // ---- projectile-store reader (layout slice, fail closed) ---------------
  {
    FakeImage store_image(0x20000);
    constexpr std::size_t kManager = 0x0100;
    constexpr std::size_t kElement = 0x8000;
    constexpr std::size_t kLinearBase = kManager + 0x2038;
    constexpr std::size_t kTrackingBase = kManager + 0x38;
    const std::uintptr_t manager = store_image.Address(kManager);
    const std::uintptr_t element = store_image.Address(kElement);

    // Sparse linear store: slot 1 occupied while slot 0 is a hole, proving the
    // scan does not stop at the first NULL (insertion reuses holes).
    store_image.SetPtr(kLinearBase + 1 * sizeof(std::uintptr_t), element);
    store_image.SetU32(kElement + 0x40, 0x1234);
    store_image.SetF32(kElement + 0x44, 1.5f);
    store_image.SetF32(kElement + 0x48, -2.25f);
    store_image.SetF32(kElement + 0x4C, 3.0f);
    store_image.SetF32(kElement + 0x5C, 4.0f);
    store_image.SetF32(kElement + 0x60, 5.0f);
    store_image.SetF32(kElement + 0x64, 6.0f);
    store_image.SetU32(kElement + 0x90, 0xABCD);
    // Tracking array: stable pointers counted only, never dereferenced.
    store_image.SetPtr(kTrackingBase + 0 * sizeof(std::uintptr_t), element);
    store_image.SetPtr(kTrackingBase + 2 * sizeof(std::uintptr_t), element);

    fenv::worker::ProjectileStoreView view;
    const char *reason = nullptr;
    checker.Check(fenv::worker::ReadProjectileStore(manager, view, reason) &&
                      view.linear_occupied == 1 && view.linear_decoded == 1 &&
                      view.tracking_occupied == 2 &&
                      view.unreadable_slots == 0 &&
                      std::strcmp(reason, "ok") == 0,
                  "projectile store decodes a sparse linear slot and counts tracking slots");

    fenv::worker::LinearProjectileView decoded;
    const std::uint8_t *entry =
        reinterpret_cast<const std::uint8_t *>(element);
    checker.Check(fenv::worker::DecodeLinearProjectileElement(entry, decoded,
                                                              reason) &&
                      decoded.handle_id == 0x1234 &&
                      decoded.origin[0] == 1.5f &&
                      decoded.origin[1] == -2.25f &&
                      decoded.origin[2] == 3.0f &&
                      decoded.velocity[2] == 6.0f &&
                      decoded.source_handle == 0xABCD,
                  "linear element handle/origin/velocity/source decoded");

    // A low pointer in a slot is a fault, counted without dereference.
    store_image.SetPtr(kLinearBase + 3 * sizeof(std::uintptr_t), 0x10);
    checker.Check(fenv::worker::ReadProjectileStore(manager, view, reason) &&
                      view.linear_decoded == 1 &&
                      view.unreadable_slots == 1,
                  "out-of-range slot pointer is counted, not dereferenced");
    store_image.SetPtr(kLinearBase + 3 * sizeof(std::uintptr_t), 0);

    // Zero handle and non-finite floats fail the element plausibility gate.
    const std::uintptr_t bad_element = store_image.Address(0x9000);
    const std::uint8_t *bad_bytes =
        reinterpret_cast<const std::uint8_t *>(bad_element);
    store_image.SetU32(0x9000 + 0x40, 0);
    checker.Check(!fenv::worker::DecodeLinearProjectileElement(bad_bytes,
                                                               decoded, reason) &&
                      std::strcmp(reason, "handle-zero") == 0,
                  "zero linear handle is rejected");
    store_image.SetU32(0x9000 + 0x40, 0x55);
    store_image.SetF32(0x9000 + 0x44,
                       std::numeric_limits<float>::quiet_NaN());
    checker.Check(!fenv::worker::DecodeLinearProjectileElement(bad_bytes,
                                                               decoded, reason) &&
                      std::strcmp(reason, "non-finite") == 0,
                  "non-finite linear origin is rejected");

    checker.Check(!fenv::worker::ReadProjectileStore(0, view, reason) &&
                      std::strcmp(reason, "manager-invalid") == 0,
                  "null projectile manager is never read");
  }

  // ---- world-tree diff (pure function) -----------------------------------
  {
    std::uint8_t before[16] = {};
    std::uint8_t after[16] = {};
    fenv::worker::WorldTreeDiff diff =
        fenv::worker::DiffWorldTreeState(before, after, sizeof(before));
    checker.Check(diff.valid && diff.changed_words == 0 && diff.set_bits == 0,
                  "identical world-tree samples have no diff");
    after[9] = 0x81; // two bits in word 1
    diff = fenv::worker::DiffWorldTreeState(before, after, sizeof(before));
    checker.Check(diff.valid && diff.changed_words == 1 && diff.set_bits == 2,
                  "world-tree diff counts changed words and flipped bits");
    checker.Check(!fenv::worker::DiffWorldTreeState(before, after, 12).valid,
                  "world-tree diff rejects a non-64-bit sample");
  }

  // ---- schema base walk (field resolution through the chain) -------------
  {
    const fenv::worker::InstanceFieldRef health =
        fenv::worker::ResolveInstanceField(walker, "client.dll", "C_Current",
                                           "m_iHealth");
    checker.Check(health.ok && health.offset == 0x10 && health.size == 4 &&
                      health.owner == "C_Current",
                  "instance field resolved on the declaring class");
    const fenv::worker::InstanceFieldRef missing =
        fenv::worker::ResolveInstanceField(walker, "client.dll", "C_Current",
                                           "m_NoSuchField");
    checker.Check(!missing.ok, "missing field fails closed");
  }


  // ---- signature scan (anchors) -----------------------------------------
  {
    using fenv::worker::LoadedModule;
    using fenv::worker::ProbePattern;
    using fenv::worker::PatternScanResult;
    using fenv::worker::ScanPattern;

    // The real OrderQueueEntries signature, applied to a synthetic image.
    const ProbePattern spec{"TestEntries", "client.dll",
                            "48 63 DF 48 C1 E3 ?? 49 03 9E A8 09 00 00", 6, 1,
                            6};
    FakeImage image(0x2000);
    const std::size_t site = 0x0400;
    const std::uint8_t body[] = {0x48, 0x63, 0xDF, 0x48, 0xC1, 0xE3, 0x06, 0x49,
                                 0x03, 0x9E, 0xA8, 0x09, 0x00, 0x00};
    std::memcpy(image.data() + site, body, sizeof(body));
    const LoadedModule module{"client.dll", "client.dll", image.base(),
                              image.size()};

    PatternScanResult scan = ScanPattern(module, spec);
    checker.Check(scan.found && scan.matches == 1 && scan.rva == site &&
                      scan.value == 6,
                  "unique anchor resolved with its displacement");

    // Duplicate: the same bytes twice are ambiguous, never "the first one".
    std::memcpy(image.data() + site + 0x100, body, sizeof(body));
    scan = ScanPattern(module, spec);
    checker.Check(!scan.found && scan.matches == 2 &&
                      std::strcmp(scan.reason, "ambiguous") == 0,
                  "ambiguous anchor is rejected");
    std::memset(image.data() + site + 0x100, 0, sizeof(body));

    // Drift: the stride immediate changed (shl 5 instead of shl 6).
    image.SetU8(site + 6, 5);
    scan = ScanPattern(module, spec);
    checker.Check(!scan.found && std::strcmp(scan.reason, "expect-mismatch") == 0,
                  "displacement drift disables the anchor");
    image.SetU8(site + 6, 6);

    // Absent: an image with no match.
    FakeImage empty(0x1000);
    const LoadedModule empty_module{"server.dll", "server.dll", empty.base(),
                                    empty.size()};
    scan = ScanPattern(empty_module, spec);
    checker.Check(!scan.found && scan.matches == 0 &&
                      std::strcmp(scan.reason, "not-found") == 0,
                  "missing anchor is reported, not guessed");
    scan = ScanPattern(std::vector<LoadedModule>{empty_module}, spec);
    checker.Check(!scan.found && std::strcmp(scan.reason, "module-absent") == 0,
                  "anchor in an unloaded module is skipped");
  }

  // ---- embedded FileDescriptorProto capture -----------------------------
  {
    using fenv::worker::CaptureWireDescriptors;
    using fenv::worker::LoadedModule;
    using fenv::worker::WireCaptureStats;

    const auto append_varint = [](std::vector<std::uint8_t> &out,
                                  std::uint32_t value) {
      while (value >= 0x80) {
        out.push_back(static_cast<std::uint8_t>((value & 0x7F) | 0x80));
        value >>= 7;
      }
      out.push_back(static_cast<std::uint8_t>(value));
    };
    const auto append_field = [&](std::vector<std::uint8_t> &out, int field,
                                  const std::vector<std::uint8_t> &payload) {
      append_varint(out, static_cast<std::uint32_t>((field << 3) | 2));
      append_varint(out, static_cast<std::uint32_t>(payload.size()));
      out.insert(out.end(), payload.begin(), payload.end());
    };
    const auto append_string = [&](std::vector<std::uint8_t> &out, int field,
                                   const char *text) {
      append_field(out, field,
                   std::vector<std::uint8_t>(text, text + std::strlen(text)));
    };
    const auto append_named = [&](std::vector<std::uint8_t> &out, int field,
                                  const char *name) {
      std::vector<std::uint8_t> nested;
      append_string(nested, 1, name);
      append_field(out, field, nested);
    };

    std::vector<std::uint8_t> descriptor;
    append_string(descriptor, 1, "sdktest.proto");
    append_string(descriptor, 2, "sdktest");
    append_string(descriptor, 3, "dep.proto");
    append_named(descriptor, 4, "TestMsg");
    append_named(descriptor, 5, "ETest");
    append_named(descriptor, 6, "TestSvc");
    append_string(descriptor, 12, "proto2");
    std::size_t padding = 4;
    while ((descriptor.size() + padding) % 8 != 0)
      ++padding;
    descriptor.insert(descriptor.end(), padding, 0);

    constexpr std::size_t kWireImage = 0x12000;
    constexpr std::size_t kWireSite = 0x1000;
    FakeImage wire_image(kWireImage);
    std::memcpy(wire_image.data() + kWireSite, descriptor.data(),
                descriptor.size());
    const LoadedModule wire_module{"engine2.dll", "engine2.dll",
                                   wire_image.base(), wire_image.size()};

    std::vector<fenv::WireBlobIR> blobs;
    WireCaptureStats stats;
    CaptureWireDescriptors(wire_module, blobs, stats);
    checker.Check(blobs.size() == 1 && stats.blobs == 1,
                  "one descriptor captured", std::to_string(blobs.size()));
    if (blobs.size() == 1) {
      const fenv::WireBlobIR &blob = blobs[0];
      checker.Check(blob.name == "sdktest.proto" &&
                        blob.package == "sdktest" && blob.syntax == "proto2",
                    "descriptor identity read from the message");
      checker.Check(blob.message_count == 1 && blob.enum_count == 1 &&
                        blob.service_count == 1,
                    "nested message/enum/service counted");
      checker.Check(blob.rva == kWireSite && blob.size == descriptor.size() - padding,
                    "descriptor rva and byte length (padding excluded)");
      checker.Check(blob.sha256 ==
                        "058ecba93af2381529550573d351dc44634d4da038421f1541c0a4e311590966",
                    "descriptor digest matches the known answer");
      checker.Check(blob.data_base64 ==
                        "Cg1zZGt0ZXN0LnByb3RvEgdzZGt0ZXN0GglkZXAucHJvdG8iCQoHVGVzdE1zZyoHCgVFVGVzdDIJCgdUZXN0U3ZjYgZwcm90bzI=",
                    "descriptor bytes carried verbatim");
    }

    // Drift: padding shorter than the realignment requires.
    FakeImage bad_pad(kWireImage);
    std::memcpy(bad_pad.data() + kWireSite, descriptor.data(),
                descriptor.size());
    bad_pad.SetU8(kWireSite + descriptor.size() - 1, 0xFF);
    blobs.clear();
    stats = WireCaptureStats{};
    CaptureWireDescriptors(
        LoadedModule{"engine2.dll", "engine2.dll", bad_pad.base(),
                     bad_pad.size()},
        blobs, stats);
    checker.Check(blobs.empty() && stats.rejected > 0,
                  "bad realignment padding is rejected");

    // Drift: a truncated message has no valid terminator.
    FakeImage truncated(kWireImage);
    std::memcpy(truncated.data() + kWireSite, descriptor.data(),
                descriptor.size() / 2);
    blobs.clear();
    stats = WireCaptureStats{};
    CaptureWireDescriptors(
        LoadedModule{"engine2.dll", "engine2.dll", truncated.base(),
                     truncated.size()},
        blobs, stats);
    checker.Check(blobs.empty(), "truncated descriptor is not captured");

    // Drift: a descriptor without any message/enum/service is not a table entry.
    std::vector<std::uint8_t> bare;
    append_string(bare, 1, "bare.proto");
    padding = 4;
    while ((bare.size() + padding) % 8 != 0)
      ++padding;
    bare.insert(bare.end(), padding, 0);
    FakeImage bare_image(kWireImage);
    std::memcpy(bare_image.data() + kWireSite, bare.data(), bare.size());
    blobs.clear();
    stats = WireCaptureStats{};
    CaptureWireDescriptors(
        LoadedModule{"engine2.dll", "engine2.dll", bare_image.base(),
                     bare_image.size()},
        blobs, stats);
    checker.Check(blobs.empty(), "descriptor without bindings is rejected");

    // No descriptors at all: a counted empty result, never a fabrication.
    FakeImage empty_wire(kWireImage);
    blobs.clear();
    stats = WireCaptureStats{};
    CaptureWireDescriptors(
        LoadedModule{"engine2.dll", "engine2.dll", empty_wire.base(),
                     empty_wire.size()},
        blobs, stats);
    checker.Check(blobs.empty() && stats.blobs == 0,
                  "module without descriptors yields no rows");

    const fenv::ProbeIR wire_probe =
        fenv::worker::ProbeWireDescriptors(0, 3, 5);
    checker.Check(wire_probe.status == fenv::ProbeStatus::Skip &&
                      wire_probe.reason == "descriptors-absent" &&
                      wire_probe.resolved == 3 && wire_probe.skipped == 5,
                  "absent descriptors reported as a counted skip");
  }

  // ---- probe rows for the blocked slices --------------------------------
  {
    const std::vector<fenv::worker::LoadedModule> no_modules;
    const fenv::ProbeIR queue = fenv::worker::ProbeOrderQueue(no_modules);
    checker.Check(queue.name == "order_queue" &&
                      queue.status == fenv::ProbeStatus::Skip &&
                      queue.reason == "client-dll-absent",
                  "order queue probe without client.dll is a skip");
    const fenv::ProbeIR nav = fenv::worker::ProbeNavMesh(no_modules);
    checker.Check(nav.name == "nav_mesh_instance" &&
                      nav.status == fenv::ProbeStatus::Skip &&
                      nav.reason == "server-dll-absent",
                  "nav mesh probe without server.dll is a skip");
    const fenv::ProbeIR projectiles =
        fenv::worker::ProbeProjectileStore(no_modules);
    checker.Check(projectiles.name == "projectile_store" &&
                      projectiles.status == fenv::ProbeStatus::Skip,
                  "projectile probe without client.dll is a skip");
  }


  // ---- descriptor capture against a real image (optional) ----------------
  //
  // The synthetic fixtures above prove the parser's contract; this pass proves
  // the same code finds the engine's own descriptors in a real module. It is
  // skipped (not failed) when no image is supplied, so the test stays runnable
  // without the game installed:
  //   fenv-walker-self-test --module "<...>\engine2.dll"
  {
    std::vector<std::string> module_paths;
    for (int index = 1; index < argc; ++index) {
      const std::string argument = argv[index];
      if (argument == "--module" && index + 1 < argc) {
        module_paths.emplace_back(argv[++index]);
      }
    }
    const char *from_env = std::getenv("FENTANYL_WIRE_FIXTURE");
    if (module_paths.empty() && from_env != nullptr && *from_env != '\0')
      module_paths.emplace_back(from_env);

    if (module_paths.empty()) {
      std::printf("[SKIP] real descriptor scan: no --module image supplied\n");
    } else {
      for (const std::string &path : module_paths) {
        std::FILE *file = std::fopen(path.c_str(), "rb");
        if (file == nullptr) {
          std::printf("[SKIP] real descriptor scan: cannot open %s\n",
                      path.c_str());
          continue;
        }
        std::fseek(file, 0, SEEK_END);
        const long length = std::ftell(file);
        std::fseek(file, 0, SEEK_SET);
        if (length <= 0) {
          std::fclose(file);
          std::printf("[SKIP] real descriptor scan: empty %s\n", path.c_str());
          continue;
        }
        std::vector<std::uint8_t> image(static_cast<std::size_t>(length));
        const std::size_t read = std::fread(image.data(), 1, image.size(), file);
        std::fclose(file);
        if (read != image.size()) {
          std::printf("[SKIP] real descriptor scan: short read %s\n",
                      path.c_str());
          continue;
        }

        std::vector<fenv::WireBlobIR> real_blobs;
        fenv::worker::WireCaptureStats real_stats;
        fenv::worker::CaptureWireDescriptors(
            fenv::worker::LoadedModule{
                "fixture-image.dll", path,
                reinterpret_cast<std::uintptr_t>(image.data()), image.size()},
            real_blobs, real_stats);

        const fenv::WireBlobIR *netmessages = nullptr;
        for (const fenv::WireBlobIR &row : real_blobs) {
          if (row.name == "netmessages.proto")
            netmessages = &row;
        }
        checker.Check(!real_blobs.empty(),
                      "real image: descriptors captured",
                      std::to_string(real_blobs.size()) + " blobs");
        checker.Check(netmessages != nullptr,
                      "real image: netmessages.proto present");
        if (netmessages != nullptr) {
          checker.Check(netmessages->message_count == 65 &&
                            netmessages->enum_count == 11 &&
                            netmessages->size == 12097,
                        "real image: netmessages counts match the contract",
                        std::to_string(netmessages->message_count) + "/" +
                            std::to_string(netmessages->enum_count) + "/" +
                            std::to_string(netmessages->size));
        }
        checker.Check(real_stats.bytes > 0 && real_stats.blobs > 0,
                      "real image: capture stats counted");
      }
    }
  }


  // ---- wire directory handoff -------------------------------------------
  {
    checker.Check(fenv::worker::SanitizeFileName(
                      "dota_gcmessages/client.proto") ==
                      "dota_gcmessages_client.proto",
                  "descriptor names are sanitized into file names");
    checker.Check(fenv::worker::SanitizeFileName(nullptr).empty(),
                  "null descriptor name has no file name");

    const std::wstring path =
        fenv::worker::TempSubdirectoryFileW(L"fenv-wire-self-test", L"probe.bin");
    checker.Check(!path.empty(), "wire subdirectory resolved under %TEMP%");
    if (!path.empty()) {
      const std::string payload("\x0A\x03pro", 5);
      checker.Check(fenv::worker::WriteBinaryFileW(path, payload),
                    "raw descriptor copy written");
      std::FILE *file = ::_wfopen(path.c_str(), L"rb");
      char buffer[8] = {};
      const std::size_t read =
          file != nullptr ? std::fread(buffer, 1, sizeof(buffer), file) : 0;
      if (file != nullptr)
        std::fclose(file);
      checker.Check(read == payload.size() &&
                        std::memcmp(buffer, payload.data(), payload.size()) == 0,
                    "raw descriptor copy reads back byte-identical");
      ::DeleteFileW(path.c_str());
    }
  }

  // ---- interface-name globals collector ---------------------------------
  //
  // Proves the three properties the collector claims: (1) a proven singleton
  // yields exactly one (module, class) row named from RTTI, (2) every failure
  // path is a counted skip instead of a row or a crash, (3) a serialized row
  // carries no RVA/address at all.
  {
    FakeImage globals_image(0x10000);
    FakeImage other_image(0x1000);

    constexpr std::size_t kGlobalObject = 0x1000;
    constexpr std::size_t kGlobalVtable = 0x2000;
    constexpr std::size_t kBadVtableObject = 0x1100;
    constexpr std::size_t kNoRttiObject = 0x1200;
    constexpr std::size_t kNoRttiVtable = 0x3000;

    globals_image.SetPtr(kGlobalObject, globals_image.Address(kGlobalVtable));
    globals_image.SetPtr(kBadVtableObject, other_image.Address(0));
    globals_image.SetPtr(kNoRttiObject, globals_image.Address(kNoRttiVtable));

    // Reserved but never committed memory that the module list still claims:
    // containment succeeds and the guarded read must fail without taking the
    // process down. This is the "module image with an unreadable page" case.
    void *unreadable_module =
        ::VirtualAlloc(nullptr, 0x1000, MEM_RESERVE, PAGE_NOACCESS);
    checker.Check(unreadable_module != nullptr,
                  "globals fixture: reserved unreadable module page");

    RttiClass globals_class;
    globals_class.name = "C_Current";
    globals_class.parent = "C_BaseEntity";
    globals_class.chain = {"C_Current", "C_BaseEntity"};
    globals_class.vtable_rva = kGlobalVtable;
    globals_class.function_count = 7;
    std::vector<RttiRecord> globals_rtti;
    globals_rtti.push_back(RttiRecord{"client.dll", globals_class});

    std::vector<LoadedModule> globals_modules;
    globals_modules.push_back(
        LoadedModule{"client.dll", "C:\\fixture\\client.dll",
                     globals_image.base(), globals_image.size()});
    globals_modules.push_back(LoadedModule{
        "unreadable.dll", "C:\\fixture\\unreadable.dll",
        reinterpret_cast<std::uintptr_t>(unreadable_module), 0x1000});

    GlobalsFixture fixture;
    fixture.good_object = globals_image.Address(kGlobalObject);
    fixture.unreadable_object =
        reinterpret_cast<std::uintptr_t>(unreadable_module);
    fixture.outside_object = other_image.Address(0);
    fixture.bad_vtable_object = globals_image.Address(kBadVtableObject);
    fixture.no_rtti_object = globals_image.Address(kNoRttiObject);

    GlobalsHost host;
    host.create_interface = &FakeGlobalsResolver;
    host.context = &fixture;

    std::vector<InterfaceSpec> specs = {
        {"client.dll", "Good"},         {"client.dll", "GoodAgain"},
        {"client.dll", "ExportAbsent"}, {"client.dll", "NotRegistered"},
        {"client.dll", "Fault"},        {"client.dll", "Unreadable"},
        {"client.dll", "OutsideImage"}, {"client.dll", "BadVtable"},
        {"client.dll", "NoRtti"},       {"absent.dll", "Good"},
    };

    std::vector<std::string> log_lines;
    fenv::worker::SetLogSink(&CaptureLogLine, &log_lines);
    fenv::worker::LogGlobalsBegin(static_cast<int>(specs.size()),
                                  static_cast<int>(globals_modules.size()),
                                  static_cast<int>(globals_rtti.size()), true);

    GlobalsCollector collector(globals_modules, globals_rtti, &walker, host,
                               specs);
    std::vector<fenv::GlobalIR> rows;
    collector.Collect(rows);
    const GlobalsStats &stats = collector.stats();
    fenv::worker::LogGlobalsDone(stats);
    fenv::worker::SetLogSink(nullptr, nullptr);

    checker.Check(rows.size() == 1 && stats.rows == 1,
                  "globals: one proven identity emitted",
                  std::to_string(rows.size()));
    if (rows.size() == 1) {
      checker.Check(rows[0].module == "client.dll" &&
                        rows[0].name == "C_Current",
                    "globals: module/class come from the owning image + RTTI");
      checker.Check(rows[0].parent == "C_BaseEntity" &&
                        rows[0].function_count == 7,
                    "globals: RTTI parent and slot count carried");
      checker.Check(rows[0].kind == fenv::GlobalKind::Pointer,
                    "globals: interface singleton is a pointer row");
      checker.Check(rows[0].has_schema,
                    "globals: schema class cross-link resolved");
      checker.Check(rows[0].interface_name == "Good",
                    "globals: resolving interface token recorded");
    }
    checker.Check(stats.specs == 10, "globals: every spec attempted",
                  std::to_string(stats.specs));
    checker.Check(stats.module_absent == 1, "globals: missing module counted");
    checker.Check(stats.export_absent == 1,
                  "globals: missing CreateInterface export counted");
    checker.Check(stats.not_registered == 1,
                  "globals: unregistered name counted");
    checker.Check(stats.faults == 1, "globals: factory fault counted");
    checker.Check(stats.instance_outside_image == 1,
                  "globals: pointer outside every image counted");
    checker.Check(stats.vtable_unreadable == 1,
                  "globals: unreadable vtable read counted");
    checker.Check(stats.vtable_outside_image == 1,
                  "globals: vtable outside every image counted");
    checker.Check(stats.rtti_unresolved == 1,
                  "globals: vtable without RTTI counted");
    checker.Check(stats.duplicate == 1, "globals: duplicate identity counted");
    const auto has_line = [&log_lines](const std::string &needle) {
      for (const std::string &line : log_lines) {
        if (line.find(needle) != std::string::npos)
          return true;
      }
      return false;
    };
    checker.Check(has_line("globals: begin specs=10"),
                  "globals: begin log line emitted");
    checker.Check(has_line("globals: done rows=1") &&
                      has_line("module_absent=1"),
                  "globals: done log line carries rows and skips");
    for (const char *reason : {"skip=module-absent",
                               "skip=export-absent",
                               "skip=not-registered",
                               "skip=factory-fault",
                               "skip=instance-outside-image",
                               "skip=vtable-unreadable",
                               "skip=vtable-outside-image",
                               "skip=rtti-unresolved",
                               "skip=duplicate-identity"}) {
      checker.Check(has_line(reason),
                    std::string("globals: reason logged ") + reason);
    }
    checker.Check(has_line("-> client.dll.C_Current"),
                  "globals: resolved log line emitted");

    fenv::DumpIR globals_ir;
    globals_ir.meta.mode = "live";
    globals_ir.globals = rows;
    const std::string globals_json = fenv::Serialize(globals_ir, true);
    const std::string globals_json_again = fenv::Serialize(globals_ir, true);
    checker.Check(globals_json == globals_json_again,
                  "globals: IR serializes deterministically");
    checker.Check(globals_json.find("\"globals\"") != std::string::npos &&
                      globals_json.find("C_Current") != std::string::npos &&
                      globals_json.find("\"interface\"") != std::string::npos,
                  "globals: row shape is present in JSON");
    checker.Check(globals_json.find("\"rva\"") == std::string::npos &&
                      globals_json.find("vtable") == std::string::npos,
                  "globals: serialized rows carry no RVA/address key");
    fenv::DumpIR empty_globals_ir;
    empty_globals_ir.meta.mode = "live";
    const std::string empty_globals_json =
        fenv::Serialize(empty_globals_ir, true);
    checker.Check(empty_globals_ir.globals.empty() &&
                      empty_globals_json.find("\"globals\": []") !=
                          std::string::npos,
                  "globals: empty collection is not dropped by the writer");

    checker.Check(InterfaceSpecsAreValid(DocumentedInterfaces()) &&
                      !DocumentedInterfaces().empty(),
                  "globals: documented interface table is well formed");
    bool has_schema_system = false;
    for (const InterfaceSpec &spec : DocumentedInterfaces()) {
      if (std::strcmp(spec.module, "schemasystem.dll") == 0 &&
          std::strcmp(spec.name, "SchemaSystem_001") == 0)
        has_schema_system = true;
    }
    checker.Check(has_schema_system,
                  "globals: table carries SchemaSystem_001 by name");

    // The production host path, without game code: an export-less module must
    // report ExportAbsent (not a crash and not a guessed pointer).
    fenv::worker::GlobalsHost process_host =
        fenv::worker::MakeProcessGlobalsHost();
    HMODULE kernel = ::GetModuleHandleA("kernel32.dll");
    if (kernel != nullptr) {
      void *probe = nullptr;
      const CreateInterfaceStatus status = process_host.create_interface(
          process_host.context,
          LoadedModule{"kernel32.dll", "",
                       reinterpret_cast<std::uintptr_t>(kernel), 0x1000},
          "SchemaSystem_001", probe);
      checker.Check(status == CreateInterfaceStatus::ExportAbsent &&
                        probe == nullptr,
                    "globals: process host reports a missing "
                    "CreateInterface export");
    }

    if (unreadable_module != nullptr)
      ::VirtualFree(unreadable_module, 0, MEM_RELEASE);
  }

  // ---- convar collector -------------------------------------------------
  // Synthetic ICvar over committed fixture pages: a two-handle chain
  // (7 -> 9 -> 0xFFFF) through slots 18/19/44 with real __fastcall shims.
  {
    FakeImage cvar_image(0x2000);
    ConVarFixture cvar_fixture;
    BuildConVarImage(cvar_image, cvar_fixture);
    std::vector<LoadedModule> cvar_modules;
    cvar_modules.push_back(LoadedModule{
        "tier0.dll", "C:\\fixture\\tier0.dll", cvar_image.base(),
        cvar_image.size()});

    std::vector<std::string> cvar_log;
    fenv::worker::SetLogSink(&CaptureLogLine, &cvar_log);
    fenv::worker::LogConVarsBegin(true);
    fenv::worker::ConVarCollector collector(
        cvar_modules, MakeFakeConVarHost(&cvar_fixture));
    std::vector<fenv::ConVarIR> cvar_rows;
    collector.Collect(cvar_rows);
    const fenv::worker::ConVarStats &cvar_stats = collector.stats();
    fenv::worker::LogConVarsDone(cvar_stats);
    fenv::worker::SetLogSink(nullptr, nullptr);

    checker.Check(cvar_rows.size() == 2 && cvar_stats.rows == 2,
                  "convars: two-row chain enumerated",
                  std::to_string(cvar_rows.size()));
    if (cvar_rows.size() == 2) {
      checker.Check(cvar_rows[0].name == "dota_range_indicator" &&
                        cvar_rows[0].module == "tier0.dll",
                    "convars: first row identity");
      checker.Check(cvar_rows[0].flags == 0x00020002u,
                    "convars: first row flags carried");
      checker.Check(cvar_rows[0].type.empty() &&
                        cvar_rows[0].default_value.empty(),
                    "convars: value/type stay empty (STATUS-ONLY)");
      checker.Check(cvar_rows[1].name == "sv_cheats" &&
                        cvar_rows[1].flags == 0u,
                    "convars: chain second row enumerated");
    }
    const auto cvar_has = [&cvar_log](const std::string &needle) {
      for (const std::string &line : cvar_log) {
        if (line.find(needle) != std::string::npos)
          return true;
      }
      return false;
    };
    checker.Check(cvar_has("convars: begin host=1"),
                  "convars: begin log line emitted");
    checker.Check(cvar_has("convars: done rows=2"),
                  "convars: done log line carries row count");

    fenv::DumpIR cvar_ir;
    cvar_ir.meta.mode = "live";
    cvar_ir.convars = cvar_rows;
    const std::string cvar_json = fenv::Serialize(cvar_ir, true);
    checker.Check(cvar_json == fenv::Serialize(cvar_ir, true),
                  "convars: IR serializes deterministically");
    checker.Check(cvar_json.find("\"convars\"") != std::string::npos &&
                      cvar_json.find("dota_range_indicator") !=
                          std::string::npos,
                  "convars: row shape is present in JSON");
    checker.Check(cvar_json.find("\"rva\"") == std::string::npos,
                  "convars: serialized rows carry no RVA key");
    fenv::DumpIR empty_cvar_ir;
    empty_cvar_ir.meta.mode = "live";
    checker.Check(empty_cvar_ir.convars.empty() &&
                      fenv::Serialize(empty_cvar_ir, true).find(
                          "\"convars\": []") != std::string::npos,
                  "convars: empty collection is not dropped by the writer");

    // Dropped slot 19: `slots_missing`, zero rows, no engine call.
    {
      ConVarFixture dropped = cvar_fixture;
      dropped.drop_slot_19 = true;
      dropped.image = &cvar_image;
      fenv::worker::ConVarCollector missing_collector(
          cvar_modules, MakeFakeConVarHost(&dropped));
      std::vector<fenv::ConVarIR> missing_rows;
      missing_collector.Collect(missing_rows);
      checker.Check(missing_rows.empty() &&
                        missing_collector.stats().slots_missing == 1,
                    "convars: dropped slot counted, zero rows");
    }
    // Second record faults: first row kept, `handle_failed` counted.
    {
      ConVarFixture partial = cvar_fixture;
      partial.fail_second_record = true;
      partial.image = &cvar_image;
      // The shims read their fixture through the context pointer stored
      // in the image; rebind it to the copy carrying the fault flag.
      cvar_image.SetPtr(kCvarObject + sizeof(std::uintptr_t),
                        reinterpret_cast<std::uintptr_t>(&partial));
      fenv::worker::ConVarCollector partial_collector(
          cvar_modules, MakeFakeConVarHost(&partial));
      std::vector<fenv::ConVarIR> partial_rows;
      partial_collector.Collect(partial_rows);
      checker.Check(partial_rows.size() == 1 &&
                        partial_collector.stats().handle_failed == 1,
                    "convars: fault aborts keeping emitted rows");
    }
    // Empty chain: GetFirst yields the 0xFFFF terminator, zero rows.
    {
      ConVarFixture empty = cvar_fixture;
      empty.fail_first = true;
      empty.image = &cvar_image;
      cvar_image.SetPtr(kCvarObject + sizeof(std::uintptr_t),
                        reinterpret_cast<std::uintptr_t>(&empty));
      fenv::worker::ConVarCollector empty_collector(
          cvar_modules, MakeFakeConVarHost(&empty));
      std::vector<fenv::ConVarIR> empty_cvar_rows;
      empty_collector.Collect(empty_cvar_rows);
      checker.Check(empty_cvar_rows.empty() &&
                        empty_collector.stats().rows == 0 &&
                        empty_collector.stats().first_failed == 0,
                    "convars: terminator chain yields zero rows");
    }
    // Null host boundary: fail-closed `singleton_missing`.
    {
      fenv::worker::ConVarHost null_host;
      fenv::worker::ConVarCollector null_collector(cvar_modules, null_host);
      std::vector<fenv::ConVarIR> null_rows;
      null_collector.Collect(null_rows);
      checker.Check(null_rows.empty() &&
                        null_collector.stats().singleton_missing == 1,
                    "convars: null host is a counted skip");
    }
  }

  // kananlib capability proof (vendored at third_party/kananlib): the same
  // primitives future string-anchored/emulated probes will use, exercised
  // against this very binary (no game modules loaded).
  {
    const HMODULE self = ::GetModuleHandleW(nullptr);
    checker.Check(self != nullptr, "kananlib: own module handle resolves");

    struct KananProbe {
      virtual ~KananProbe() = default;
      virtual int tag() const { return 7; }
    };
    // typeid().name() is the exact key find_vtable matches on (no guessing
    // the mangled spelling).
    const auto vtable = utility::rtti::find_vtable(self, typeid(KananProbe).name());
    checker.Check(vtable.has_value(),
                  "kananlib: find_vtable resolves a local class");
    if (vtable.has_value()) {
      KananProbe probe;
      const auto vptr = *reinterpret_cast<std::uintptr_t*>(&probe);
      checker.Check(*vtable == vptr,
                    "kananlib: found vtable equals the live vptr");
      const auto all = utility::rtti::find_all_vtables(self);
      checker.Check(std::find(all.begin(), all.end(), vptr) != all.end(),
                    "kananlib: find_all_vtables contains the live vptr");
    }
    // String anchor: kKananAnchor is referenced by real (noinline) code,
    // so the lookup must resolve to a function inside this module.
    checker.Check(utility::find_function_from_string_ref(self, kKananAnchor)
                      .has_value(),
                  "kananlib: string anchor resolves to a function");
    checker.Check(std::strcmp(KananAnchorUser(), kKananAnchor) == 0,
                  "kananlib: anchor string is really referenced");
  }

  std::printf("\n%d check(s) passed, %d failed\n", checker.passed,
              checker.failed);
  return checker.ExitCode();
}
