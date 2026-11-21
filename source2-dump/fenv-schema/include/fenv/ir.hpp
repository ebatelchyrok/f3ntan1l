/**
 * fenv-schema — Dump IR
 *
 * In-memory contract for everything the dumper emits. The IR is intentionally
 * flat: `exports` and `interfaces` are top-level collections attributed to a
 * module by name, because that is the shape JSON consumers diff against.
 *
 * `classes` / `fields` / `enums` / `netprops` are placeholders. They are in the
 * schema (and always serialized as empty arrays) so downstream tooling can code
 * against a stable shape before the SchemaSystem walker lands.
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
  std::string scan_root; // directory the modules were read from (as passed in)
  std::uint32_t module_count = 0;
  std::uint32_t export_count = 0;
  std::uint32_t interface_count = 0;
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
// Placeholders (populated by the future SchemaSystem / netprop passes)
// ---------------------------------------------------------------------------

struct ClassIR {
  std::string module;
  std::string name;
  std::string parent;
  std::uint32_t size = 0;
};

struct FieldIR {
  std::string module;
  std::string class_name;
  std::string name;
  std::string type;
  std::uint32_t offset = 0;
  std::uint32_t size = 0;
};

struct EnumValueIR {
  std::string name;
  std::int64_t value = 0;
};

struct EnumIR {
  std::string module;
  std::string name;
  std::vector<EnumValueIR> values;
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
  std::vector<EnumIR> enums;
  std::vector<NetpropIR> netprops;
};

// Sorts every collection into the canonical order used by the JSON writer and
// refreshes `meta` counts from the actual collection sizes. Two runs over the
// same inputs therefore serialize to identical bytes.
void Canonicalize(DumpIR &ir);

const char *ToString(PeArch arch);
const char *ToString(InterfaceSource source);

} // namespace fenv

#endif // FENV_IR_HPP
