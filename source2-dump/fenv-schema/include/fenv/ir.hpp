/**
 * fenv-schema — Dump IR
 *
 * In-memory contract for everything the dumper emits. The IR is intentionally
 * flat: `exports` and `interfaces` are top-level collections attributed to a
 * module by name, because that is the shape JSON consumers diff against.
 *
 * Two producers share this contract:
 *   - the offline PE probe (`src/`), which fills modules/exports/interfaces and
 *     leaves the live collections empty;
 *   - the injected SchemaSystem worker (`worker/`), which fills classes,
 *     fields, statics, enums and RTTI rows from the running game.
 *
 * Additive evolution only: v1 collections may gain optional fields/keys, so
 * consumers must ignore keys they do not know. `kIrFormatVersion` is bumped
 * only when an existing field is renamed/removed or changes meaning.
 */
#pragma once
#ifndef FENV_IR_HPP
#define FENV_IR_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace fenv {

// On-disk IR format version. Bump when a field is renamed/removed or a value
// changes meaning, so consumers can reject incompatible dumps.
inline constexpr int kIrFormatVersion = 1;

inline constexpr char kToolName[] = "fenv-schema";
inline constexpr char kToolVersion[] = "0.1.0";

// ---------------------------------------------------------------------------
// Metadata
// ---------------------------------------------------------------------------

struct MetaIR {
  std::string tool = kToolName;
  std::string tool_version = kToolVersion;
  int format_version = kIrFormatVersion;
  // "static" for the offline PE probe, "live" for the injected worker.
  std::string mode = "static";
  std::string scan_root; // directory the modules were read from (as passed in)
  std::uint32_t module_count = 0;
  std::uint32_t export_count = 0;
  std::uint32_t interface_count = 0;
  // Live schema collections (always 0 for the offline probe).
  std::uint32_t schema_class_count = 0;
  std::uint32_t schema_field_count = 0;
  std::uint32_t schema_static_field_count = 0;
  std::uint32_t schema_enum_count = 0;
  std::uint32_t schema_enumerator_count = 0;
  std::uint32_t rtti_class_count = 0;
};

// ---------------------------------------------------------------------------
// Modules and exports
// ---------------------------------------------------------------------------

enum class PeArch : std::uint8_t {
  Unknown = 0,
  X86 = 1,
  X64 = 2,
};

struct ModuleIR {
  std::string name;        // file name on disk, e.g. "schemasystem.dll"
  std::string export_name; // IMAGE_EXPORT_DIRECTORY::Name, e.g. "schemasystem"
  PeArch arch = PeArch::Unknown;
  std::uint16_t machine = 0;       // IMAGE_FILE_HEADER::Machine
  std::uint32_t pe_timestamp = 0;  // IMAGE_FILE_HEADER::TimeDateStamp
  std::uint32_t size_of_image = 0; // IMAGE_OPTIONAL_HEADER::SizeOfImage
  std::uint32_t checksum = 0;      // IMAGE_OPTIONAL_HEADER::CheckSum
  std::uint64_t file_size = 0;
  std::uint32_t export_count = 0;
  std::uint32_t interface_count = 0;
  // Live schema counters, refreshed by Canonicalize from the flat collections.
  std::uint32_t class_count = 0;
  std::uint32_t field_count = 0;
  std::uint32_t static_field_count = 0;
  std::uint32_t enum_count = 0;
  std::uint32_t rtti_class_count = 0;
};

struct ExportIR {
  std::string module;        // owning ModuleIR::name
  std::string name;          // empty for ordinal-only exports
  std::uint32_t ordinal = 0; // absolute ordinal (Base + index)
  std::uint32_t rva = 0;
  bool forwarder = false;
  std::string forward_target; // "OTHERDLL.Function" when forwarder is true
};

// How an interface-like name was discovered.
enum class InterfaceSource : std::uint8_t {
  ExportName = 0,        // an PE export name matched the pattern
  StringSuffix = 1,      // embedded "*_001" style string
  StringVersionWord = 2, // embedded "*Version001" style string
};

struct InterfaceIR {
  std::string module; // owning ModuleIR::name
  std::string name;
  InterfaceSource source = InterfaceSource::StringSuffix;
};

// ---------------------------------------------------------------------------
// Live schema (populated by the SchemaSystem worker)
// ---------------------------------------------------------------------------

// Class-info layout label retained by IR v1. The verified engine build has a
// single SchemaClassInfoData_t layout (docs/ida_contracts/schema_abi_full.md
// §4.4), so a live dump always reports `Current`; `Legacy` only describes dumps
// produced before that contract was established and is never emitted now.
enum class ClassLayout : std::uint8_t {
  Unknown = 0, // not inspected (offline probe)
  Legacy = 1,  // historical dumps only: +0x10 size, +0x20 fields
  Current = 2, // verified layout: +0x20 size, +0x30 fields, +0x48 metadata
};

struct BaseClassIR {
  std::string name;
  std::uint32_t offset = 0; // offset of the base within the derived class
};

struct ClassIR {
  std::string module;
  std::string name;
  // Schema primary base name (first SchemaBaseClassInfoData_t entry). RTTI
  // parents live in RttiClassIR so the two sources never overwrite each other.
  std::string parent;
  std::uint32_t size = 0;
  ClassLayout layout = ClassLayout::Unknown;
  std::vector<BaseClassIR> bases;
  std::vector<std::string> metadata; // schema metadata entry names
};

struct FieldIR {
  std::string module;
  std::string class_name;
  std::string name;
  std::string type;
  std::uint32_t offset = 0; // relative to the declaring class
  std::uint32_t size = 0; // byte width from CSchemaType::GetSizes, 0 if unknown
  std::vector<std::string> metadata; // schema metadata entry names
};

// A class-level static member. The engine stores an instance pointer, not an
// offset; that address is process-specific and deliberately not emitted.
struct StaticFieldIR {
  std::string module;
  std::string class_name;
  std::string name;
  std::string type;
  std::uint32_t size = 0;
  std::vector<std::string> metadata;
};

struct EnumValueIR {
  std::string name;
  std::int64_t value = 0;
};

struct EnumIR {
  std::string module;
  std::string name;
  std::uint8_t size = 0; // byte width of the underlying integer, 0 if unknown
  std::vector<EnumValueIR> values;
  // Reserved: the enum record has no verified metadata pointer yet.
  std::vector<std::string> metadata;
};

// MSVC x64 RTTI row. Emitted for every virtual class the scanner finds,
// including classes that have no SchemaSystem type entry (needed for hooking).
struct RttiClassIR {
  std::string module;
  std::string name;
  std::string parent;             // direct parent, empty for a root class
  std::vector<std::string> chain; // [self, parent, grandparent, ...]
  std::uint32_t vtable_rva = 0;   // module-relative RVA of vtable[0], 0 if none
  std::uint32_t function_count = 0; // number of vtable slots found in .text
};

struct NetpropIR {
  std::string module;
  std::string table;
  std::string name;
  std::string type;
  std::uint32_t offset = 0;
  std::uint32_t flags = 0;
};

// ---------------------------------------------------------------------------
// Root
// ---------------------------------------------------------------------------

struct DumpIR {
  MetaIR meta;
  std::vector<ModuleIR> modules;
  std::vector<ExportIR> exports;
  std::vector<InterfaceIR> interfaces;
  std::vector<ClassIR> classes;
  std::vector<FieldIR> fields;
  std::vector<StaticFieldIR> statics;
  std::vector<EnumIR> enums;
  std::vector<RttiClassIR> rtti_classes;
  std::vector<NetpropIR> netprops;
};

// Sorts every collection into the canonical order used by the JSON writer and
// refreshes `meta` and per-module counters from the actual collection sizes.
// Two runs over the same inputs therefore serialize to identical bytes.
void Canonicalize(DumpIR &ir);

const char *ToString(PeArch arch);
const char *ToString(InterfaceSource source);
const char *ToString(ClassLayout layout);

} // namespace fenv

#endif // FENV_IR_HPP
