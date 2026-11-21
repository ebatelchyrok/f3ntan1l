/**
 * fenv-walker-self-test — compile-time-safe validation of the live worker
 *
 * There is no injector yet, so the walker is driven against synthetic images in
 * this process's memory:
 *
 *   - a fake CSchemaSystemTypeScope with two CUtlTSHash tables, one class of
 *     each detected layout (current + legacy), a cross-module entry that must
 * be skipped, a base class reachable only through m_pClass, class/field
 *     metadata, static fields and two enums;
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
#include "ir_builder.hpp"
#include "ir_json.hpp"
#include "rtti_scan.hpp"
#include "schema_walker.hpp"
#include "seh_memory.hpp"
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
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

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

constexpr std::size_t kScopeVtable = 0x0000;
constexpr std::size_t kScopeName = 0x0008;
constexpr std::size_t kScopeDeclaredClass = 0x0100;
constexpr std::size_t kClassHash = 0x0560;
constexpr std::size_t kEnumHash = 0x1DE0;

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
constexpr std::size_t kStrStaticInstance = 0x4220;
constexpr std::size_t kStrTypeEntityPtr = 0x4240;
constexpr std::size_t kStrFlagA = 0x4260;
constexpr std::size_t kStrFlagB = 0x4280;
constexpr std::size_t kStrFlagC = 0x42A0;
constexpr std::size_t kStrModeOn = 0x42C0;
constexpr std::size_t kStrModeOff = 0x42E0;

constexpr std::size_t kTypeInt = 0x4400;
constexpr std::size_t kTypeFloat = 0x4440;
constexpr std::size_t kTypeBool = 0x4480;
constexpr std::size_t kTypeU16 = 0x44C0;
constexpr std::size_t kTypeEntityPtr = 0x4500;

constexpr std::size_t kFieldsCurrent = 0x4600;
constexpr std::size_t kFieldMetaEntry = 0x4660;
constexpr std::size_t kBasesCurrent = 0x4680;
constexpr std::size_t kFieldsBaseEntity = 0x4700;
constexpr std::size_t kStaticsBaseEntity = 0x4720;

constexpr std::size_t kClassCurrent = 0x4800;
constexpr std::size_t kClassHidden = 0x4900;
constexpr std::size_t kClassBaseEntity = 0x4A00;
constexpr std::size_t kClassServerOnly = 0x4B00;
constexpr std::size_t kEnumFlags = 0x4C00;
constexpr std::size_t kEnumFlagsValues = 0x4C40;
constexpr std::size_t kEnumMode = 0x4D00;
constexpr std::size_t kEnumModeValues = 0x4D40;

constexpr std::size_t kNodeClass0 = 0x5000;
constexpr std::size_t kNodeClass1 = 0x5020;
constexpr std::size_t kNodeClass2 = 0x5040;
constexpr std::size_t kNodeEnum0 = 0x5100;
constexpr std::size_t kNodeEnum1 = 0x5120;
constexpr std::size_t kNodeEnum2 = 0x5140;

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
  image.SetPtr(offset + 0x00, image.Address(name_offset));
  image.SetPtr(offset + 0x08, image.Address(type_offset));
  image.SetI32(offset + 0x10, field_offset);
  image.SetI16(offset + 0x14, metadata_count);
  image.SetPtr(offset + 0x18,
               metadata_count > 0 ? image.Address(metadata_offset) : 0);
}

void WriteCurrentClass(FakeImage &image, std::size_t offset,
                       std::size_t name_offset, std::size_t module_offset,
                       std::int32_t size, std::size_t fields_offset,
                       std::int16_t field_count, std::size_t bases_offset,
                       std::int8_t base_count) {
  image.SetPtr(offset + 0x00, image.Address(offset)); // m_pSelf
  image.SetPtr(offset + 0x08, image.Address(name_offset));
  image.SetPtr(offset + 0x10, image.Address(module_offset));
  image.SetPtr(offset + 0x18, image.Address(name_offset)); // duplicate name
  image.SetI32(offset + 0x20, size);
  image.SetI16(offset + 0x24, field_count);
  image.SetI16(offset + 0x26, 0);
  image.SetU8(offset + 0x28, 0xFF);
  image.SetI8(offset + 0x29, base_count);
  image.SetI16(offset + 0x2A, 0);
  image.SetI16(offset + 0x2C, 0);
  image.SetPtr(offset + 0x30,
               field_count > 0 ? image.Address(fields_offset) : 0);
  image.SetPtr(offset + 0x38, base_count > 0 ? image.Address(bases_offset) : 0);
  image.SetPtr(offset + 0x40, 0);
  image.SetPtr(offset + 0x48, 0);
}

void WriteLegacyClass(FakeImage &image, std::size_t offset,
                      std::size_t name_offset, std::size_t module_offset,
                      std::int32_t size, std::size_t fields_offset,
                      std::int16_t field_count,
                      std::size_t static_fields_offset,
                      std::int16_t static_field_count) {
  image.SetPtr(offset + 0x00, image.Address(offset)); // m_pSelf
  image.SetPtr(offset + 0x08, image.Address(name_offset));
  image.SetPtr(offset + 0x10, image.Address(module_offset));
  image.SetI32(offset + 0x18, size); // never a valid name pointer
  image.SetI16(offset + 0x1C, field_count);
  image.SetI16(offset + 0x1E, static_field_count);
  image.SetI16(offset + 0x20, 0);
  image.SetU8(offset + 0x22, 4);
  image.SetI8(offset + 0x23, 0);
  image.SetPtr(offset + 0x28,
               field_count > 0 ? image.Address(fields_offset) : 0);
  image.SetPtr(offset + 0x30, static_field_count > 0
                                  ? image.Address(static_fields_offset)
                                  : 0);
  image.SetPtr(offset + 0x38, 0);
  image.SetPtr(offset + 0x48, 0);
}

void WriteEnum(FakeImage &image, std::size_t offset, std::size_t name_offset,
               std::int8_t size, std::int16_t count,
               std::size_t values_offset) {
  image.SetPtr(offset + 0x00, image.Address(offset));
  image.SetPtr(offset + 0x08, image.Address(name_offset));
  image.SetPtr(offset + 0x10, image.Address(kStrModuleClient));
  image.SetI8(offset + 0x18, size);
  image.SetI16(offset + 0x1C, count);
  image.SetPtr(offset + 0x20, image.Address(values_offset));
}

void WriteEnumerator(FakeImage &image, std::size_t offset,
                     std::size_t name_offset, std::int64_t value) {
  image.SetPtr(offset + 0x00, image.Address(name_offset));
  image.SetI64(offset + 0x08, value);
}

// A V2 CUtlTSHash: pool header, bucket base at hash+0x60, one node per bucket.
void WriteHash(FakeImage &image, std::size_t hash_offset,
               const std::vector<std::size_t> &node_offsets,
               const std::vector<std::uintptr_t> &data_pointers) {
  const auto count = static_cast<std::int32_t>(data_pointers.size());
  image.SetI32(hash_offset + 0x0C, count);
  image.SetI32(hash_offset + 0x10, count);

  const std::size_t buckets = hash_offset + 0x60;
  for (std::size_t index = 0; index < data_pointers.size(); ++index) {
    const std::size_t bucket = buckets + index * 0x18;
    image.SetPtr(bucket + 0x08, 0);
    image.SetPtr(bucket + 0x10, image.Address(node_offsets[index]));

    const std::size_t node = node_offsets[index];
    image.SetI64(node + 0x00, static_cast<std::int64_t>(index));
    image.SetPtr(node + 0x08, 0);
    image.SetPtr(node + 0x10, data_pointers[index]);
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
  image.SetString(kStrStaticInstance, "s_pInstance");
  image.SetString(kStrTypeEntityPtr, "C_BaseEntity*");
  image.SetString(kStrFlagA, "FLAG_A");
  image.SetString(kStrFlagB, "FLAG_B");
  image.SetString(kStrFlagC, "FLAG_C");
  image.SetString(kStrModeOn, "MODE_ON");
  image.SetString(kStrModeOff, "MODE_OFF");

  WriteType(image, kTypeInt, kStrTypeInt, 4);
  WriteType(image, kTypeFloat, kStrTypeFloat, 4);
  WriteType(image, kTypeBool, kStrTypeBool, 1);
  WriteType(image, kTypeU16, kStrTypeU16, 2);
  WriteType(image, kTypeEntityPtr, kStrTypeEntityPtr, 8);

  // Current-layout class: three fields, one metadata entry, one base.
  WriteField(image, kFieldsCurrent + 0 * 0x20, kStrFieldHealth, kTypeInt, 0x10,
             kFieldMetaEntry, 1);
  WriteField(image, kFieldsCurrent + 1 * 0x20, kStrFieldMana, kTypeFloat, 0x14,
             0, 0);
  WriteField(image, kFieldsCurrent + 2 * 0x20, kStrFieldAlive, kTypeBool, 0x18,
             0, 0);

  image.SetPtr(kFieldMetaEntry, image.Address(kStrMetaNetwork));
  image.SetPtr(kFieldMetaEntry + 0x08, 0);

  image.SetI32(kBasesCurrent, 0);
  image.SetPtr(kBasesCurrent + 0x08, image.Address(kClassHidden));

  WriteCurrentClass(image, kClassCurrent, kStrCurrent, kStrModuleClient, 0x200,
                    kFieldsCurrent, 3, kBasesCurrent, 1);
  WriteCurrentClass(image, kClassHidden, kStrHidden, kStrModuleClient, 0x80, 0,
                    0, 0, 0);

  // Legacy-layout class: one instance field, one static field.
  WriteField(image, kFieldsBaseEntity, kStrFieldModel, kTypeU16, 0x08, 0, 0);
  WriteField(image, kStaticsBaseEntity, kStrStaticInstance, kTypeEntityPtr, 0,
             0, 0);
  WriteLegacyClass(image, kClassBaseEntity, kStrBaseEntity, kStrModuleClient,
                   0x100, kFieldsBaseEntity, 1, kStaticsBaseEntity, 1);

  // Cross-module entry that the walker must skip.
  WriteCurrentClass(image, kClassServerOnly, kStrServerOnly, kStrModuleServer,
                    0x40, 0, 0, 0, 0);

  WriteEnum(image, kEnumFlags, kStrEnumFlags, 4, 3, kEnumFlagsValues);
  WriteEnumerator(image, kEnumFlagsValues + 0 * 0x20, kStrFlagA, 1);
  WriteEnumerator(image, kEnumFlagsValues + 1 * 0x20, kStrFlagB, 2);
  WriteEnumerator(image, kEnumFlagsValues + 2 * 0x20, kStrFlagC, 4);

  WriteEnum(image, kEnumMode, kStrEnumMode, 1, 2, kEnumModeValues);
  WriteEnumerator(image, kEnumModeValues + 0 * 0x20, kStrModeOff, 0);
  WriteEnumerator(image, kEnumModeValues + 1 * 0x20, kStrModeOn, 1);

  // Three buckets per hash: FindBucketBase requires at least three hits.
  WriteHash(image, kClassHash, {kNodeClass0, kNodeClass1, kNodeClass2},
            {image.Address(kClassCurrent), image.Address(kClassBaseEntity),
             image.Address(kClassServerOnly)});
  WriteHash(image, kEnumHash, {kNodeEnum0, kNodeEnum1, kNodeEnum2},
            {image.Address(kEnumFlags), image.Address(kEnumMode),
             image.Address(kEnumFlags)});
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

const WalkField *FindStaticField(const WalkClass &walked,
                                 const std::string &name) {
  for (const WalkField &field : walked.static_fields) {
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

} // namespace

int main() {
  fenv::worker::SetLogEnabled(false);

  g_system_vtable[13] = reinterpret_cast<std::uintptr_t>(&FakeFindTypeScope);
  g_type_scope_vtable[2] =
      reinterpret_cast<std::uintptr_t>(&FakeFindDeclaredClass);
  g_schema_type_vtable[3] =
      reinterpret_cast<std::uintptr_t>(&FakeSchemaTypeGetSizes);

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

  // ---- class / enum walk --------------------------------------------------
  const bool walked = walker.WalkScope(scope, "client.dll");
  checker.Check(walked, "WalkScope resolves classes and enums");
  checker.Check(walker.classes().size() == 3, "three client classes collected",
                std::to_string(walker.classes().size()));
  checker.Check(walker.enums().size() == 2, "two enums collected",
                std::to_string(walker.enums().size()));
  checker.Check(!walker.HasClass("client.dll", "C_ServerOnly"),
                "cross-module hash entry skipped");
  checker.Check(walker.HasClass("client.dll", "C_HiddenBase"),
                "base class discovered through m_pClass");

  const WalkClass *current = walker.FindClass("client.dll", "C_Current");
  checker.Check(current != nullptr, "C_Current present");
  if (current != nullptr) {
    checker.Check(current->layout == fenv::ClassLayout::Current,
                  "C_Current detected as current layout");
    checker.Check(current->size == 0x200, "C_Current size read",
                  std::to_string(current->size));
    checker.Check(current->fields.size() == 3, "C_Current has three fields",
                  std::to_string(current->fields.size()));
    checker.Check(current->bases.size() == 1 &&
                      current->bases[0].name == "C_HiddenBase" &&
                      current->bases[0].offset == 0,
                  "C_Current base class recorded with offset");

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
    checker.Check(base->layout == fenv::ClassLayout::Legacy,
                  "legacy class-layout detection");
    checker.Check(base->size == 0x100, "legacy sizeof read",
                  std::to_string(base->size));
    const WalkField *model = FindField(*base, "m_nModelIndex");
    checker.Check(model != nullptr && model->offset == 0x08 &&
                      model->size == 2 && model->type == "uint16",
                  "legacy instance field");
    const WalkField *instance = FindStaticField(*base, "s_pInstance");
    checker.Check(instance != nullptr && instance->type == "C_BaseEntity*" &&
                      instance->size == 8,
                  "legacy static field");
  }

  const WalkClass *hidden = walker.FindClass("client.dll", "C_HiddenBase");
  checker.Check(hidden != nullptr && hidden->size == 0x80 &&
                    hidden->fields.empty(),
                "discovered base class resolved");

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
  fenv::Canonicalize(ir);

  checker.Check(ir.meta.mode == "live", "IR meta marks a live dump");
  checker.Check(ir.classes.size() == 3, "IR classes",
                std::to_string(ir.classes.size()));
  checker.Check(ir.fields.size() == 4, "IR instance fields",
                std::to_string(ir.fields.size()));
  checker.Check(ir.statics.size() == 1, "IR static fields",
                std::to_string(ir.statics.size()));
  checker.Check(ir.enums.size() == 2, "IR enums",
                std::to_string(ir.enums.size()));
  checker.Check(ir.rtti_classes.size() == 1, "IR RTTI rows",
                std::to_string(ir.rtti_classes.size()));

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
                      client_module->static_field_count == 1 &&
                      client_module->enum_count == 2 &&
                      client_module->rtti_class_count == 1,
                  "per-module counters");
  }

  checker.Check(
      ir.meta.schema_class_count == 3 && ir.meta.schema_field_count == 4 &&
          ir.meta.schema_static_field_count == 1 &&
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
                "current class layout serialized");
  checker.Check(Contains(pretty, "\"layout\": \"legacy\""),
                "legacy class layout serialized");
  checker.Check(Contains(pretty, "\"MNetworkEnable\""),
                "field metadata serialized");
  checker.Check(Contains(pretty, "\"s_pInstance\""), "static field serialized");
  checker.Check(Contains(pretty, "\"statics\""), "statics collection present");
  checker.Check(Contains(pretty, "\"ESampleFlags\""), "enum serialized");
  checker.Check(Contains(pretty, "\"rtti_classes\""),
                "RTTI collection present");
  checker.Check(Contains(pretty, "\"CFoo\"") && Contains(pretty, "\"CBar\""),
                "RTTI rows serialized");
  checker.Check(Contains(pretty, "\"schema_class_count\": 3"),
                "meta class count serialized");
  checker.Check(Contains(pretty, "\"schema_enumerator_count\": 5"),
                "meta enumerator count serialized");
  checker.Check(pretty_again == pretty, "second serialization is identical");

  checker.Check(Contains(pretty, "\"C_ServerOnly\"") == false,
                "cross-module class is absent from the JSON");

  std::printf("\n%d check(s) passed, %d failed\n", checker.passed,
              checker.failed);
  return checker.ExitCode();
}
