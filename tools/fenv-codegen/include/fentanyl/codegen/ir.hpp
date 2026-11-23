#pragma once
#ifndef FENTANYL_CODEGEN_IR_HPP
#define FENTANYL_CODEGEN_IR_HPP

// Fentanyl codegen IR (host-side tooling, STL allowed).
//
// This is the executable data model pinned by
// tools/fentanyl_codegen/PROTOTYPE.md: schema modules/classes/fields/enums/
// globals/netprops plus VPK-derived gameplay tables, game events and
// localization tokens, all hashed with FNV-1a 32 (`dota::Hash32` domain ids).
//
// The dumper contract itself is *not* duplicated here: `fenv/ir.hpp` from
// source2-dump/fenv-schema is the single source of truth for the project
// dumper's DumpIR (format version, module/export/interface records), and
// ir_load.cpp parses that document into `fenv::DumpIR` before adapting it to
// this model. `_all-modules.json` (dezlock dump v1) is read directly.
//
// Every identifier keeps the spelling the dump/VPK gave it; a field also
// carries an explicitly classified CanonicalType so later stages decide once
// instead of re-parsing strings. Nothing here guesses a C++ type for an unknown
// spelling.

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "fenv/ir.hpp" // shared dumper DumpIR contract (fenv::kIrFormatVersion)
#include "fnv.hpp"     // Fnv1a32 (single hash contract for the tool)

namespace fentanyl::codegen {

inline constexpr std::uint32_t kIrVersion = 1;
inline constexpr std::uint32_t kManifestVersion = 2;
// Manifest generator block is part of the byte-stable contract; bump together
// with PROTOTYPE.md and the golden fixture.
inline constexpr char kGeneratorName[] = "fentanyl_codegen";
inline constexpr char kGeneratorVersion[] = "0.1.0";

// ---------------------------------------------------------------------------
// Canonical types
// ---------------------------------------------------------------------------

enum class TypeKind : std::uint8_t {
  Empty = 0, // no spelling
  Primitive,
  Rich,
  Alias,
  Handle,
  Pointer,
  Bitfield,
  Array,
  Template,
  Enum,
  Unknown,
};

const char *ToString(TypeKind kind) noexcept;

struct CanonicalType {
  TypeKind kind = TypeKind::Empty;
  // Canonical SDK C++ spelling; empty when the mapping is not unambiguous.
  std::string cpp;
  // Canonical SDK size in bytes; -1 unknown. FieldIR keeps the dump wire size.
  std::int32_t size = -1;
  // Array base (0 or 1 entries). A vector keeps the value recursive without an
  // arena or a pointer graph; sorting/serialization only read cpp/size.
  std::vector<CanonicalType> elements;
  // Array element count (0 for non-arrays).
  std::int32_t count = 0;
};

// Classifies a dump/VPK type spelling without inventing a C++ type.
// Resolution order mirrors dezlock-dump/src/import-schema.cpp:
// rich, primitive, scalar alias, handle, pointer, bitfield, char array, fixed
// array, template, enum (by declared width), else Unknown.
CanonicalType
ClassifyType(const std::string &type_name,
             const std::map<std::string, std::int32_t> &enum_sizes);

// ---------------------------------------------------------------------------
// Schema IR
// ---------------------------------------------------------------------------

struct FieldIR {
  std::string name;
  std::uint32_t hash = 0;
  std::string type_name; // dump/VPK spelling, preserved verbatim
  CanonicalType canonical;
  std::int32_t offset = 0;
  std::int32_t wire_size = 0;
  std::string module;
  std::string class_name;
  std::vector<std::string> metadata;
  bool is_static = false;
};

struct ClassIR {
  std::string name;
  std::uint32_t hash = 0;
  std::string module;
  std::int32_t size = 0;
  std::string parent;
  std::vector<std::string> inheritance; // order preserved (semantics)
  std::vector<std::string> metadata;    // canonicalized to sorted unique
  std::vector<std::pair<std::string, std::int32_t>> components;
  std::vector<FieldIR> fields;
  std::vector<FieldIR> static_fields;
  std::uint64_t vtable_rva = 0;
  std::uint32_t vtable_functions = 0;
};

struct EnumValueIR {
  std::string name;
  std::uint32_t hash = 0;
  std::int64_t value = 0;
};

struct EnumIR {
  std::string name;
  std::uint32_t hash = 0;
  std::string module;
  std::int32_t size = 0;
  std::vector<EnumValueIR> values;
};

enum class GlobalKind : std::uint8_t {
  Static = 0,  // dump-discovered singleton field
  Pointer = 1, // dump-discovered pointer singleton
  Pattern = 2, // source2-dump/patterns.json resolver
};

const char *ToString(GlobalKind kind) noexcept;

struct GlobalIR {
  std::string name;
  std::uint32_t hash = 0;
  std::string module;
  GlobalKind kind = GlobalKind::Pattern;
  std::uint64_t rva = 0;
  std::uint64_t vtable_rva = 0;
  bool has_schema = false;
  std::string parent;
  std::uint32_t function_count = 0;
};

// One row per (class, field, metadata flag). Field/name empty and hashes 0
// denote a class-level row.
struct NetPropIR {
  std::string class_name;
  std::uint32_t class_hash = 0;
  std::string field_name;
  std::uint32_t field_hash = 0;
  std::string meta;
  std::uint32_t meta_hash = 0;
};

// ---------------------------------------------------------------------------
// Additive v2 rows (dumper `slots`/`convars`/`gameevents_ex`/`resources`/`huds`)
// ---------------------------------------------------------------------------
//
// These rows are additive to the v1 model: no existing field changes meaning,
// so `kIrVersion` stays 1. A row is identity only (module/class/name/index);
// no process address, absolute vtable RVA or build-specific offset is stored.
// Every hash is FNV-1a 32 of the spelling it sits next to, exactly like the
// other domain ids.

// One vtable slot or class-level static accessor. `kind` is the dumper's
// `fenv::SlotKind`; `field` names the backing static field for
// `StaticAccessor` rows and is empty for virtual methods.
struct SlotIR {
  std::string module;
  std::string class_name;
  std::uint32_t class_hash = 0;
  std::string name;
  std::uint32_t hash = 0;
  std::string field; // backing static field, "" for a virtual method
  std::uint32_t field_hash = 0;
  std::string type_name;
  std::uint32_t index = 0;
  fenv::SlotKind kind = fenv::SlotKind::Virtual;
};

// A static-accessor row split out of `slots` (kind == StaticAccessor) so an
// emitter can consume accessors without filtering virtual methods itself.
struct StaticAccessorIR {
  std::string module;
  std::string class_name;
  std::uint32_t class_hash = 0;
  std::string field_name;
  std::uint32_t field_hash = 0;
  std::string type_name;
  std::uint32_t index = 0;
};

struct ConVarIR {
  std::string module; // "" for a process-wide convar
  std::string name;
  std::uint32_t hash = 0;
  std::string type_name;
  std::string default_value; // engine default spelling, never parsed
  std::uint32_t flags = 0;
};

// Extended game event: identity plus engine id and key/type rows. Key order is
// the dump's order (wire order) and is preserved.
struct GameEventExIR {
  std::string name;
  std::uint32_t hash = 0;
  std::uint32_t id = 0;
  std::string source; // vpk | header | live, "" when unstated
  std::vector<std::pair<std::string, std::string>> keys; // (name, type)
};

struct ResourceIR {
  std::string module;
  std::string name;
  std::uint32_t hash = 0;
  std::string obtain;   // documented acquisition path
  std::string evidence; // doc citation or observation label
  bool in_dump = false;
};

struct HudIR {
  std::string module;
  std::string name;
  std::uint32_t hash = 0;
  std::string kind; // class | panel | layout
  std::string base;
  bool verified = false;
};

enum class ModuleBuild : std::uint8_t {
  Client = 0,
  Server = 1,
  Engine = 2,
  External = 3,
};

const char *ToString(ModuleBuild build) noexcept;
ModuleBuild ClassifyBuild(const std::string &module_name,
                          const std::map<std::string, bool> &engine_modules);

// `client.dll` -> `client` (dump and header spellings coexist).
std::string ModuleStem(const std::string &name);

struct ModuleIR {
  std::string name;
  ModuleBuild build = ModuleBuild::External;
  std::int32_t class_count = 0;
  std::int32_t enum_count = 0;
  // -1 means "this source does not carry per-module field detail".
  std::int32_t field_count = 0;
  // -1 means "unknown" (committed manifest header fallback).
  std::int32_t vtable_count = -1;
  std::uint32_t global_count = 0;
  std::vector<std::string> interfaces; // sorted unique
  std::vector<ClassIR> classes;
};

// ---------------------------------------------------------------------------
// VPK-derived IR
// ---------------------------------------------------------------------------

struct VDataEntryIR {
  std::string table; // items | abilities | heroes | units | ability_ids
  std::string name;
  std::uint32_t hash = 0;
  std::vector<std::pair<std::string, std::string>> fields; // sorted scalars
};

struct EventIR {
  std::string name;
  std::uint32_t hash = 0;
  std::vector<std::pair<std::string, std::string>> keys; // (key, type)
};

struct LocTokenIR {
  std::string token; // empty for hash-only header fallback
  std::uint32_t hash = 0;
  std::uint8_t kind = 0; // 0 name, 1 description, 2 icon
  std::uint32_t internal_hash = 0;
};

// ---------------------------------------------------------------------------
// Root
// ---------------------------------------------------------------------------

struct MetaIR {
  std::uint32_t ir_version = kIrVersion;
  std::string dump_timestamp;
  std::uint32_t schema_dump_id = 0;
  std::uint32_t total_classes = 0;
  std::uint32_t total_enums = 0;
  std::uint32_t total_fields = 0;
  std::uint32_t total_static_fields = 0;
  std::uint32_t total_enumerators = 0;
  std::map<std::string, std::string> sources; // category -> source label
  std::map<std::string, std::int64_t> skips;  // counter -> count
};

struct DumpIR {
  MetaIR meta;
  std::vector<ModuleIR> modules;
  std::vector<ClassIR> classes; // flat canonical table
  std::vector<FieldIR> fields;  // flat canonical table (is_static set)
  std::vector<EnumIR> enums;
  std::vector<GlobalIR> globals;
  std::vector<NetPropIR> netprops;
  // Flattened-serializer netprop rows from the project dumper's DumpIR
  // (`fenv::NetpropIR`). Kept separate from `netprops` (the legacy
  // metadata-flag mirror) because these rows carry the verified serializer
  // graph — type, field path, encoder, wire width, flags, user group and
  // change callback — and feed `--emit netprops`. The dumper contract stays
  // the single source of truth for the row shape.
  std::vector<fenv::NetpropIR> serializer_netprops;
  // Additive v2 rows. Each dumper collection is mirrored one-to-one; a row
  // whose identity string is empty is counted as a skip instead of vanishing.
  std::vector<SlotIR> slots;
  std::vector<StaticAccessorIR> static_accessors;
  std::vector<ConVarIR> convars;
  std::vector<GameEventExIR> gameevents_ex;
  std::vector<ResourceIR> resources;
  std::vector<HudIR> huds;
  std::vector<VDataEntryIR> vdata;
  std::vector<EventIR> events;
  std::vector<LocTokenIR> loc;
};

struct CollisionIR {
  std::string kind;
  std::uint32_t hash = 0;
  std::vector<std::string> names; // sorted unique
};

struct NormalizeReport {
  std::vector<CollisionIR> collisions; // sorted by (kind, hash, names)
  std::vector<std::string> problems;   // sorted
};

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_IR_HPP
