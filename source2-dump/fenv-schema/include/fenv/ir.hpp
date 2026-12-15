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
 *   - the injected worker (`worker/`), which fills classes, fields, statics,
 *     enums, RTTI rows, interface-resolved engine globals and (from
 *     `networksystem.dll`) netprop rows from the running game, plus the
 *     read-only gameplay probe rows and the embedded `FileDescriptorProto`
 *     blobs (`probes`, `wire`).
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
#include <utility>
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
  // Reproducibility header (additive, written by Canonicalize; never an input).
  // `build_id`: identity of the scanned build, derived only from PE facts of
  // the game modules (client/schemasystem/server: timestamp + SizeOfImage), so
  // a static probe and a live dump of one build agree; empty when none of
  // those modules is present. `schema_hash`: 16 hex digits of FNV-1a 64 over
  // the canonical schema content (classes, fields, statics, enums, RTTI,
  // netprops) - no paths, counters or timestamps - empty without schema rows.
  // `resource_names`/`field_ranges` are observations and stay out of the hash.
  std::string build_id;
  std::string schema_hash;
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
  // Engine `m_nAlign` (SchemaClassInfoData_t +0x28, see worker/schema_abi.hpp).
  // 0 means the dump did not carry it (offline probe, historical live dumps).
  std::uint32_t alignment = 0;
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

// One resource identity name that plugins used to spell as a string literal
// (plan_v3 §D-02). `kind` uses the stable spellings `ability`, `item`,
// `modifier`, `particle`, `sound`, `talent`, `facet`, `unit`, `gameevent`.
// `module` is the owning module when the name came from one, else "" (KV/VPK
// sources have no module). Rows are observations, not schema facts, so they
// stay out of `meta.schema_hash`.
struct ResourceNameIR {
  std::string module;
  std::string kind;
  std::string name;
};

// Observed value range of one schema field, collected only in recording mode
// together with the recorder (plan_v3 §D-02): min/max/typical engine spellings
// plus the sample count behind them. Values are strings because the declared
// type and the actual spelling do not always agree (same rule as ConVarIR).
// A field without recording has no row. Rows are run-dependent observations,
// so they stay out of `meta.schema_hash`: equal builds hash equal with or
// without a recording pass.
struct FieldRangeIR {
  std::string module;
  std::string class_name;
  std::string field_name;
  std::string min_value;
  std::string max_value;
  std::string typical_value;
  std::uint32_t samples = 0;
};

// One flattened-serializer field (netprops collector). `table` carries the
// serializer/class name and `name` the field name, matching the existing IR
// column names; both are engine-verified strings. `flags` is the per-field
// serializer flag byte (`0x04` fake, `0x10` signed enum, `0x40` polymorphic).
//
// The keys below `flags` were added additively to IR v1 for the live
// `networksystem` collector (docs/ida_contracts/netprops_full.md). `path` is
// derived as `<table>.<name>` so a consumer has the same stable field path the
// SDK FNV-1a keys use; it is not an engine field (the engine `CFieldPath`
// layout is still UNRESOLVED, §10.5). `bit_count`/`encode_flags` come from the
// encoder range probe (§8.1) and stay 0 when the probe is unavailable.
struct NetpropIR {
  std::string module;
  std::string table; // flattened serializer / class name
  std::string name;  // field name
  std::string type;
  std::uint32_t offset = 0; // storage byte offset inside the user group
  std::uint32_t flags = 0;
  std::string path;               // derived "<table>.<name>"
  std::uint32_t bit_count = 0;    // encoder wire width, 0 if unknown
  std::uint32_t encode_flags = 0; // QFE_* bits from the encoder probe
  std::uint32_t priority = 0;     // 7-bit field priority
  std::string encoder;            // encoder object name
  std::string user_group;         // send-node / user-group name
  std::int32_t offset_delta = 0;  // per-field extra offset (`[+%d]`)
  std::int32_t serializer_version = 0;
  std::string change_callback;  // first change-callback name, if any
  std::uint32_t change_tag = 0; // first change-callback tag
  std::uint8_t group_index = 0; // field +0x2C user-group index
  std::int32_t polymorphic_count = 0;
};

// ---------------------------------------------------------------------------
// Engine slot / static-accessor surface (additive; IR v2 rows in v1 format)
// ---------------------------------------------------------------------------
//
// These collections were added without renaming or reinterpreting any v1 key,
// so `kIrFormatVersion` stays 1 and consumers that do not know them ignore the
// keys. A slot row is identity only: module + class + method spelling + the
// zero-based vtable index. No process address and no absolute vtable RVA is
// emitted, so a consumer never has to trust a build-specific address.
//
// `kind` separates a virtual method slot from a class-level static accessor:
// a static accessor names the backing static field (`field`), while a virtual
// slot leaves it empty. `index` is the vtable slot for `Virtual` and the
// discovery ordinal for `StaticAccessor` (the engine exposes static fields as
// accessor entries, not vtable methods).
enum class SlotKind : std::uint8_t {
  Virtual = 0,        // virtual method in the class vtable
  StaticAccessor = 1, // class-level static field accessor
  Unknown = 2,        // discovered but not classified
};

struct SlotIR {
  std::string module;     // owning ModuleIR::name
  std::string class_name; // declaring / owning class
  std::string name;       // method or accessor spelling
  std::string field;      // backing static field for StaticAccessor, else ""
  std::string type;       // accessor return / field type, "" when unknown
  std::uint32_t index = 0;
  SlotKind kind = SlotKind::Virtual;
};

// ---------------------------------------------------------------------------
// Console variables (additive)
// ---------------------------------------------------------------------------
//
// One row per convar the worker could read through the documented ConVar
// surface. `default_value` is the engine-reported default spelling; it is
// never parsed into a typed value here, because the declared type and the
// actual value do not always agree.
struct ConVarIR {
  std::string module;        // module that answered, "" if process-wide
  std::string name;          // convar name
  std::string type;          // "string" | "int" | "float" | ...
  std::string default_value; // engine default spelling
  std::uint32_t flags = 0;   // engine FCVAR_* bits, 0 if unknown
};

// ---------------------------------------------------------------------------
// Extended game events (additive)
// ---------------------------------------------------------------------------
//
// `GameEventsIR` is the VPK `game.gameevents` view already used by codegen;
// this row carries the engine event id plus the key/type pairs so a consumer
// can build typed payloads without re-reading the VPK. Key order is meaningful
// (wire order), so it is preserved.
struct GameEventKeyIR {
  std::string name;
  std::string type;
};

struct GameEventExIR {
  std::string name;
  std::uint32_t id = 0; // engine event id, 0 when unknown
  std::vector<GameEventKeyIR> keys;
  std::string source; // "vpk" | "header" | "live", "" when unstated
};

// ---------------------------------------------------------------------------
// Resource system identities (additive)
// ---------------------------------------------------------------------------
//
// One row per resource-system interface identity. `obtain` records the
// documented acquisition path (`create-interface`, `query-interface-only`,
// `unstated`) and `evidence` the doc/observation label; neither is inferred.
struct ResourceIR {
  std::string module;   // module that owns the identity, "" when global
  std::string name;     // interface / resource identity spelling
  std::string obtain;   // documented acquisition path
  std::string evidence; // doc citation or observation label
  bool in_dump = false; // the live interface list carries the same name
};

// ---------------------------------------------------------------------------
// HUD identities (additive)
// ---------------------------------------------------------------------------
//
// HUD is not schema: a row is an identity only (class, panel id or layout
// path). `kind` uses the stable spellings `class`, `panel`, `layout`.
struct HudIR {
  std::string module; // owning module for class rows, "" otherwise
  std::string name;   // class name, panel id or layout path
  std::string kind;   // "class" | "panel" | "layout"
  std::string base;   // panel base class, "" when unstated
  bool verified = false; // backed by a verified literal
};

// ---------------------------------------------------------------------------
// Engine globals (worker read-only observation)
// ---------------------------------------------------------------------------
//
// One row per engine singleton the worker could resolve. Acquisition is
// interface-name only: the worker calls a loaded module's own
// `CreateInterface("<name>")` (the same documented mechanism the schema
// collector uses for `SchemaSystem_001`), reads the returned object's vtable
// pointer through the SEH primitives and resolves the C++ class name from the
// RTTI already scanned for that image. No RVA, offset or process address is
// baked into the code, and none is emitted: the identity is (module, class).
// A slice that cannot be proven end-to-end (missing module, missing export,
// unregistered name, unreadable pointer, vtable outside an image, no RTTI
// record) is counted as a skip and produces no row -- never a guess.
enum class GlobalKind : std::uint8_t {
  Static = 0,  // object lives in a module's writable data (not emitted yet)
  Pointer = 1, // factory-returned singleton pointer (CreateInterface path)
  Pattern = 2, // signature-resolved global (not emitted by this worker)
};

struct GlobalIR {
  std::string module; // image that answered and contains the singleton
  std::string name;   // RTTI class name of the singleton, e.g. "CCvar"
  std::string parent; // RTTI direct parent, empty for a root class
  GlobalKind kind = GlobalKind::Pointer;
  bool has_schema = false; // a schema class with this (module, name) exists
  std::uint32_t function_count = 0; // primary vtable slots, 0 if unknown
  // The documented CreateInterface token that resolved this global. Provenance
  // only; consumers that key on (module, name) ignore it.
  std::string interface_name;
};

// ---------------------------------------------------------------------------
// Live gameplay probes (worker read-only observation)
// ---------------------------------------------------------------------------
//
// One row per probe, always emitted (even when the probe could not run), so a
// consumer can tell "absent" from "not attempted". A probe never guesses: a
// slice whose layout byte is unverified reports `Blocked` with a reason token
// and leaves the counters at 0. `observed` / `resolved` / `skipped` are the
// probe's own counts; no process address is ever emitted (only module-relative
// RVAs, which are build-stable).
enum class ProbeStatus : std::uint8_t {
  Ok = 0,      // every claimed slice was read and validated
  Blocked = 1, // a dependency of the probe is UNVERIFIED; nothing was guessed
  Skip = 2,    // prerequisite absent in this process (module/entity/field)
};

// A signature anchor the probe actually resolved in the live image. `value`
// is the displacement the signature carried when the pattern pins one
// (`expect`); 0 when the anchor only proves the function exists.
struct ProbeAnchorIR {
  std::string module;
  std::string name;
  std::uint32_t rva = 0;
  std::uint32_t value = 0;
};

struct ProbeIR {
  std::string name; // stable probe id, e.g. "order_queue"
  ProbeStatus status = ProbeStatus::Skip;
  std::string reason; // stable token, empty when status == Ok
  std::string module; // module the probe resolved against, empty if none
  std::vector<ProbeAnchorIR> anchors;
  std::uint32_t observed = 0; // primary count the probe could read
  std::uint32_t resolved = 0; // layout anchors/fields resolved
  std::uint32_t skipped = 0;  // counted skips inside the probe
};

// One serialized `FileDescriptorProto` blob found in a loaded module. This is
// the live input `fenv-codegen` needs for wire message ids: it is the engine's
// own descriptor, never a hand-written reconstruction. `data_base64` holds the
// exact byte range; `sha256` identifies it independently of the build.
struct WireBlobIR {
  std::string module;
  std::string name; // FileDescriptorProto field 1, e.g. "netmessages.proto"
  std::string package;
  std::string syntax;
  std::uint32_t rva = 0;
  std::uint32_t size = 0;
  std::uint32_t message_count = 0;
  std::uint32_t enum_count = 0;
  std::uint32_t service_count = 0;
  std::string sha256; // lowercase hex of the blob
  std::string data_base64;
  // Relative path of the raw copy under the dump's `wire/` directory (written
  // by the worker as `<module>__<name>.bin`, the form `fenv-codegen --emit
  // wire-ids` scans for). Empty when the copy could not be written.
  std::string file;
  // Raw bytes; used by the worker to write `file`, never serialized (the JSON
  // carries `data_base64` instead) and therefore excluded from the sort key.
  std::string data;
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
  std::vector<GlobalIR> globals;
  std::vector<NetpropIR> netprops;
  std::vector<SlotIR> slots;
  std::vector<ConVarIR> convars;
  std::vector<GameEventExIR> gameevents_ex;
  std::vector<ResourceIR> resources;
  std::vector<HudIR> huds;
  std::vector<ProbeIR> probes;
  std::vector<WireBlobIR> wire;
  std::vector<ResourceNameIR> resource_names;
  std::vector<FieldRangeIR> field_ranges;
};

// Sorts every collection into the canonical order used by the JSON writer and
// refreshes `meta` and per-module counters from the actual collection sizes.
// Two runs over the same inputs therefore serialize to identical bytes.
void Canonicalize(DumpIR &ir);

const char *ToString(PeArch arch);
const char *ToString(InterfaceSource source);
const char *ToString(ClassLayout layout);
const char *ToString(GlobalKind kind);
const char *ToString(ProbeStatus status);
const char *ToString(SlotKind kind);

} // namespace fenv

#endif // FENV_IR_HPP
