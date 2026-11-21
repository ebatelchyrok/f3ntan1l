# PROTOTYPE — Fentanyl generator IR reference model

> **Status: prototype / specification, not production.**
> Production code generation for Fentanyl must be **C++20**. This Python package
> exists only to make the IR/data-model contract executable and testable:
> source precedence, canonical types, normalization, collision policy, manifest
> v2 layout and determinism rules. It does **not** generate SDK headers and is
> **not** wired into `just` or `regen`.

The package reads only existing inputs (dezlock dump JSON, committed internal-SDK
headers, VPK-derived tables) and writes only its own reference manifest. It must
not be presented as the new generator or used as a production build step.

---

## 1. What this prototype pins

| Area | Pinned contract |
|---|---|
| Source precedence | dump `_all-modules.json` → committed `_schema_manifest.hpp` + `_netprops.hpp`/`_globals.hpp` → empty (never raises) |
| Schema fingerprint | `kSchemaDumpId` computed exactly like `tools/schema_manifest.py:compute_manifest` |
| Canonical types | engine spelling → SDK C++ type table from `source2-dump/dezlock-dump/src/import-schema.cpp` (RICH_TYPES, PRIMITIVE_MAP, ALIAS_TABLE, enum width rule) |
| IR tables | modules, classes, fields, enums, globals, netprops, vdata, events, loc |
| Normalization | explicit sort key per table; exact duplicates dropped and counted; FNV-1a 32 collisions reported, never dropped |
| Manifest v2 | sorted-key ASCII JSON, LF, trailing newline, no absolute paths, no run timestamp |
| CLI semantics | `build` / `check` / `diff` behavior incl. degraded-source warnings and drift exit codes |

Run the tests:

```powershell
python -m unittest discover -s tools/fentanyl_codegen/tests -t tools
```

The golden fixtures under `tools/fentanyl_codegen/tests/fixtures/` are **data**
and are intended to be reused by the C++ port:

* `golden/dump/_all-modules.json` — hand-written dump slice covering primitives,
  rich types, handles, arrays, templates, enums, metadata, vtables, globals and
  pattern globals;
* `golden/vpk_cache/` — extracted VPK snapshot (items, abilities, heroes, units,
  ability ids, game events, localization);
* `golden/expected/manifest.json` — byte-exact expected manifest;
* `fallback_repo/` — committed-header fallback slice (schema manifest, netprops,
  globals, events, loc).

---

## 2. C++20 port: module layout

Recommended target (host-side tool, STL allowed — the COFF/CRT-free restrictions
apply to `sdk/include/` and `plugins/`, not to generator tooling):

```
tools/codegen/
├── include/fentanyl/codegen/
│   ├── ir.hpp              # IR structs, enums, hash + canonical type API
│   ├── load.hpp            # dump/header/VPK loaders, source precedence
│   ├── normalize.hpp       # ordering, dedupe, collision audit
│   ├── manifest.hpp        # manifest v2 builder, deterministic JSON writer
│   └── diff.hpp            # manifest diff
├── src/...
├── main.cpp                # CLI: build/check/diff
└── tests/                  # golden-byte, double-run, drift, fallback
```

No new external dependency is required: `source2-dump/dezlock-dump/vendor/json.hpp`
(nlohmann/json) is already vendored in-repo; alternatively implement the narrow
parsers below. VPK/KeyValues readers can be ported 1:1 from the proven Python
readers (`tools/gen_localization.py`, `tools/gen_game_events.py`).

---

## 3. C++20 IR structs

Keep the IR immutable after construction. Use `std::string`/`std::vector` and a
type arena so `CanonicalType` stays a value type without recursive members.

```cpp
namespace fentanyl::codegen {

inline constexpr uint32_t kIrVersion = 1;
inline constexpr uint32_t kManifestVersion = 2;

constexpr uint32_t Fnv1a32(std::string_view text) noexcept;

struct CanonicalType {
  enum class Kind : uint8_t {
    Empty, Primitive, Rich, Alias, Handle, Pointer,
    Bitfield, Array, Template, Enum, Unknown
  };
  Kind kind = Kind::Empty;
  std::string cpp;        // "" when the mapping is not unambiguous
  int32_t size = -1;      // canonical SDK size; FieldIR keeps the wire size
  uint32_t element = 0;   // index into TypeArena, 0 = none (arrays)
  int32_t count = 0;      // element count (arrays)
};

struct TypeArena { std::vector<CanonicalType> types; };

struct FieldIR {
  std::string name;
  uint32_t hash = 0;
  std::string type_name;      // dump/VPK spelling, preserved verbatim
  CanonicalType canonical;
  int32_t offset = 0;
  int32_t wire_size = 0;
  std::string module;
  std::string class_name;
  std::vector<std::string> metadata;
  bool is_static = false;
};

struct ClassIR {
  std::string name;
  uint32_t hash = 0;
  std::string module;
  int32_t size = 0;
  std::string parent;
  std::vector<std::string> inheritance;
  std::vector<std::string> metadata;
  std::vector<std::pair<std::string, int32_t>> components;
  std::vector<FieldIR> fields;
  std::vector<FieldIR> static_fields;
  uintptr_t vtable_rva = 0;
  uint32_t vtable_functions = 0;
};

struct EnumValueIR { std::string name; uint32_t hash; int64_t value; };

struct EnumIR {
  std::string name;
  uint32_t hash = 0;
  std::string module;
  int32_t size = 0;
  std::vector<EnumValueIR> values;
};

enum class GlobalKind : uint8_t { Static, Pointer, Pattern };

struct GlobalIR {
  std::string name;
  uint32_t hash = 0;
  std::string module;
  GlobalKind kind = GlobalKind::Pattern;
  uintptr_t rva = 0;
  uintptr_t vtable_rva = 0;
  bool has_schema = false;
  std::string parent;
  uint32_t function_count = 0;
};

struct NetPropIR {
  std::string class_name; uint32_t class_hash;
  std::string field_name; uint32_t field_hash;   // empty/0 = class-level row
  std::string meta;       uint32_t meta_hash;
};

enum class ModuleBuild : uint8_t { Client, Server, Engine, External };

struct ModuleIR {
  std::string name;
  ModuleBuild build = ModuleBuild::External;
  int32_t class_count = 0;
  int32_t enum_count = 0;
  int32_t field_count = 0;    // -1 = source has no per-module field detail
  int32_t vtable_count = -1;  // -1 = unknown
  uint32_t global_count = 0;
  std::vector<std::string> interfaces;
  std::vector<ClassIR> classes;
};

struct VDataEntryIR {
  std::string table;  // items | abilities | heroes | units | ability_ids
  std::string name;
  uint32_t hash = 0;
  std::vector<std::pair<std::string, std::string>> fields;  // sorted scalars
};

struct EventIR {
  std::string name;
  uint32_t hash = 0;
  std::vector<std::pair<std::string, std::string>> keys;  // (key, type)
};

struct LocTokenIR {
  std::string token;       // empty for hash-only header fallback
  uint32_t hash = 0;
  uint8_t kind = 0;        // 0 name, 1 description, 2 icon
  uint32_t internal_hash = 0;
};

struct MetaIR {
  uint32_t ir_version = kIrVersion;
  std::string dump_timestamp;
  uint32_t schema_dump_id = 0;
  uint32_t total_classes = 0;
  uint32_t total_enums = 0;
  uint32_t total_fields = 0;
  uint32_t total_static_fields = 0;
  uint32_t total_enumerators = 0;
  std::map<std::string, std::string> sources;   // category -> source label
  std::map<std::string, int64_t> skips;         // counter -> count
};

struct DumpIR {
  MetaIR meta;
  std::vector<ModuleIR> modules;
  std::vector<ClassIR> classes;      // flat canonical table
  std::vector<FieldIR> fields;       // flat canonical table (static flag set)
  std::vector<EnumIR> enums;
  std::vector<GlobalIR> globals;
  std::vector<NetPropIR> netprops;
  std::vector<VDataEntryIR> vdata;
  std::vector<EventIR> events;
  std::vector<LocTokenIR> loc;
};

struct CollisionIR { std::string kind; uint32_t hash; std::vector<std::string> names; };
struct NormalizeReport {
  std::vector<CollisionIR> collisions;
  std::vector<std::string> problems;
};

}  // namespace fentanyl::codegen
```

`CanonicalType::element` indexes the arena because C++ cannot contain an optional
of an incomplete type. Serialization and sorting only need the flat `cpp/size`
fields; the element index is retained for array codegen.

### 3.1 Canonical type resolution order

Must match `import-schema.cpp` and `tools/fentanyl_codegen/ir.py`:

1. empty → `Empty`
2. `RICH_TYPES` (`Vector*`, `QAngle`, `Color`) → `Rich`
3. `PRIMITIVE_MAP` (`int32`, `float32`, …) → `Primitive`
4. `ALIAS_TABLE` scalar entries → `Alias`
5. `CHandle<…>`/`CEntityHandle` → `Handle`, cpp `Handle`, canonical size 8
   (the dump wire size 4 stays in `FieldIR::wire_size`)
6. trailing `*` → `Pointer`, cpp `uintptr_t`
7. `bitfield:N` → `Bitfield`
8. `char[N]` → `Array`, cpp `char[N]`
9. `Base[N]` → recurse on `Base`; unknown base stays `Array` with empty cpp
10. any `<…>` template (incl. `CUtlVector`, `CNetworkUtlVectorBase`) → `Template`
11. known enum name → `Enum`, underlying type by enum `/size`:
    `1→uint8_t`, `2→int16_t`, `4→int32_t`, `8→int64_t`
12. otherwise → `Unknown` and bump `field_type_unknown`

Never guess a C++ type for `Unknown`/`Template`.

---

## 4. Input JSON schema — `_all-modules.json` (dump v1)

Verified against `source2-dump/dezlock-dump/worker.cpp` and consumed by
`tools/import_schema.py` / `schema_manifest.py`. Parse tolerantly; every skipped
entry increments a counter.

```jsonc
{
  "timestamp": "2026-11-19T06:58:58",     // string
  "rtti_classes": 0,                       // int (optional)
  "total_classes": 16566,                  // int
  "total_fields": 44635,                   // int (instance fields)
  "total_static_fields": 0,                // int (optional)
  "total_enums": 875,                      // int
  "total_enumerators": 0,                  // int (optional)
  "modules": [
    {
      "name": "client.dll",
      "class_count": 2,
      "enum_count": 1,
      "classes": [
        {
          "name": "C_Foo",
          "size": 128,
          "metadata": ["MPropertyFriendlyName"],   // optional
          "parent": "C_BaseEntity",                 // string|null
          "inheritance": ["C_BaseEntity"],
          "components": [{"name": "C_BaseEntity", "offset": 0}], // optional
          "fields": [
            {"name": "m_iHealth", "type": "int32", "offset": 8, "size": 4,
             "metadata": ["MNetworkChangeCallback"]}
          ],
          "static_fields": [                         // optional
            {"name": "m_s_pInstance", "type": "void*", "offset": 0, "size": 8}
          ]
        }
      ],
      "enums": [
        {"name": "EFoo", "size": 4,
         "values": [{"name": "EFoo_Alpha", "value": 0}]}
      ],
      "vtables": [                                   // optional
        {"class": "C_Foo", "vtable_rva": "0x1A2B",
         "functions": [{"index": 0, "rva": "0x11"}]}
      ]
    }
  ],
  "globals": {                                       // optional
    "client.dll": [
      {"class": "C_ClientGlobal", "rva": "0x1000", "vtable_rva": "0x900",
       "type": "pointer", "has_schema": true, "parent": "C_Base",
       "function_count": 2}
    ]
  },
  "pattern_globals": {                               // optional
    "engine2.dll": {
      "dwViewMatrix": {"rva": "0x2000", "pattern": "48 8B 05 ?? ?? ?? ??",
                       "rip_offset": 3}
    }
  }
}
```

Rules:

* `class_count`/`enum_count` are authoritative declared counts (may exceed the
  number of emitted detail rows; the dump skips non-JSON-safe names).
* Hashes are **never** read from the dump: always `Fnv1a32(name)`.
* `_all-modules.json` is the only dump file the generator needs.
* Numeric RVAs are read as hex strings when prefixed `0x`, else decimal.

### 4.1 VPK inputs

Logical paths (read from `pak01_dir.vpk` + shards, or an extracted snapshot):

```
scripts/npc/items.txt
scripts/npc/npc_abilities.txt
scripts/npc/npc_heroes.txt
scripts/npc/npc_units.txt
scripts/npc/npc_ability_ids.txt
scripts/npc/heroes/npc_dota_hero_*.txt
resource/game.gameevents
resource/localization/dota_english.txt
resource/localization/abilities_english.txt
```

KeyValues parsing, hero merge precedence (`npc_heroes.txt` first, per-hero files
fill gaps) and localization prefix filtering must match
`tools/gen_localization.py` and `tools/gen_game_events.py`.

---

## 5. Source precedence and labels

```
schema:      dump_json | manifest_header | none
netprops:    dump_json | netprops_header | none
globals:     dump_json | globals_header | none
interfaces:  d2d_header | generated_header | none
vdata:       vpk | cache | none
events:      vpk | host_header | sdk_header | none
loc:         vpk | loc_header | none
```

* Explicit `--dump-dir`/`--vpk-dir`/`--vpk-cache` are trusted only if valid; do
  not silently fall back to another machine path when an explicit path is bad.
* Implicit discovery: `$FENTANYL_DUMP_DIR`, `source2-dump/schema-dump/*`
  (newest mtime), `$FENTANYL_VPK_DIR`, Steam registry, `$FENTANYL_VPK_CACHE`,
  `source2-dump/vpk`.
* A missing input is warn + continue; `check` skips drift when `schema=none`.

---

## 6. Normalization contract

Sort keys (ascending; strings compared by UTF-8 bytes, which equals code-point
order for UTF-8 and matches Python `sorted` for these ASCII identifiers):

| Table | Sort key |
|---|---|
| modules | `name` |
| class.fields / class.static_fields | `(offset, name, type_name, is_static)` |
| flat classes | `(module, name)` |
| flat fields | `(module, class_name, offset, name, is_static, type_name)` |
| enums | `(module, name)` |
| enum values | `(value, name)` |
| globals | `(module, name, kind)` |
| netprops | `(class_hash, field_hash, meta_hash, class_name, field_name, meta)` |
| vdata | `(table, name)` |
| events | `(hash, name)` |
| loc | `(hash, kind, internal_hash, token)` |
| collisions | `(kind, hash, names)` |

Dedupe by the same key after sorting (first wins) and increment
`duplicate_<table>` counters. Module interfaces are `sorted(unique(...))`.
Metadata lists are `sorted(unique(...))`; inheritance order is preserved
(semantics).

Collision audit (different names, same FNV-1a 32) for: class, field, enum,
enum_value, global, event, meta, `vdata:<table>`, loc token (skip empty fallback
tokens). Collisions are reported in the manifest and never removed.

Skip counters are additive and only emitted when non-zero. Stable keys used by
the prototype: `class_unnamed`, `field_unnamed`, `field_type_unknown`,
`enum_unnamed`, `enum_size_conflict`, `dump_json_missing`,
`dump_json_unreadable`, `schema_source_missing`, `vdata_file_missing`,
`vdata_entry_non_dict`, `vdata_nested_blocks_skipped`,
`events_source_missing`, `loc_source_missing`, `interfaces_source_missing`,
`duplicate_*`, `schema_class_details_missing`, `global_module_unknown`,
`interface_module_unknown`.

---

## 7. Manifest v2 schema

Object keys are emitted sorted; arrays keep their normalized order. Values are
integers except where noted; `null` means "source does not carry this detail".

```jsonc
{
  "collisions": [
    {"hash": 123, "hash_hex": "0x0000007b", "kind": "field",
     "names": ["a", "b"]}
  ],
  "counts": {
    "classes": 16566,          // declared dump total (meta)
    "classes_ir": 16566,       // rows actually modeled
    "collisions": 0,
    "enumerators": 0,
    "enums": 875, "enums_ir": 875,
    "event_keys": 0, "events": 0,
    "fields": 44635,           // declared dump total
    "fields_ir": 44635,        // modeled instance fields
    "globals": 0,
    "loc_tokens": 0,
    "modules": 99,
    "netprops": 0,             // unique (class,field,meta) rows
    "static_fields": 0, "static_fields_ir": 0,
    "vdata_entries": 0,
    "vdata_tables": {"abilities": 0, "ability_ids": 0, "heroes": 0,
                     "items": 0, "units": 0}
  },
  "generator": {
    "ir_version": 1, "manifest_version": 2,
    "name": "fentanyl_codegen", "version": "0.1.0"
  },
  "modules": [
    {
      "build": "client",       // client | server | engine | external
      "counts": {
        "classes": 2, "classes_ir": 2,
        "enums": 1, "enums_ir": 1,
        "fields": 8,           // null when only counts are available
        "fields_ir": 8,
        "globals": 1,
        "interfaces": 0,
        "vtables": 1            // null when unknown
      },
      "interfaces": ["Source2Client002"],
      "name": "client.dll"
    }
  ],
  "problems": [],
  "schema": {
    "dump_timestamp": "2026-11-19T06:58:58",
    "kSchemaDumpId": 2454978623,
    "kSchemaDumpIdHex": "0x9253e03f"
  },
  "skips": {"field_type_unknown": 0},
  "sources": {"schema": "dump_json", "vdata": "vpk"}
}
```

Build classification: `client`/`server` by module stem; `engine` when
`third_party/internal-sdk/<stem>/` exists; otherwise `external` (Steam/OS
RTTI-only DLLs). Module name spelling is preserved (`client.dll` stays
`client.dll`); matching globals/interfaces to modules uses the lowercased stem.

### 7.1 Deterministic JSON writer

* object keys sorted by UTF-8 bytes at every depth; arrays in IR order;
* 2-space indent, `": "` after keys, one item per line, `"[\n"`/`"{}\n"` rules
  identical to `json.dumps(..., indent=2, sort_keys=True, ensure_ascii=True)`;
* ASCII only: non-ASCII escaped as `\uXXXX`; `\\`, `\"`, `\n`, `\r`, `\t`,
  other controls as `\u00XX`;
* integers only (hashes, counts, RVA); no floats;
* no absolute paths, no run timestamp, no unordered containers;
* LF line endings, exactly one trailing `\n`.

The C++ writer must reproduce `tools/fentanyl_codegen/tests/fixtures/golden/expected/manifest.json`
byte-for-byte.

---

## 8. CLI parity

```
build [--repo-root DIR] [--dump-dir DIR] [--vpk-dir DIR] [--vpk-cache DIR]
      [--out PATH]                 # default tools/fentanyl_codegen/manifest.json
check ... [--manifest PATH]        # 0 identical, 1 drift/unreadable, 0 skip (schema=none)
diff  ... [--manifest PATH] [--current PATH] [--fail-on-diff]
```

`check` compares rendered bytes, then explains drift through the manifest diff
(schema id/timestamp, sources, per-count, per-module counts/interfaces, skips,
collision count, problems).

---

## 9. What is directly reusable for the C++20 implementation

Reuse as **data/fixtures and behavioral spec**, not as runtime code:

1. `tests/fixtures/golden/` and `tests/fixtures/fallback_repo/` — golden inputs
   and expected manifest bytes.
2. `tests/test_ir.py` — executable acceptance criteria to port (golden bytes,
   double-run identity, drift, fallback, missing sources, binary VPK, canonical
   types, collisions).
3. Canonical type tables in `ir.py` — transcription source, itself derived from
   `import-schema.cpp`; the C++ port should keep the same precedence order.
4. `compute_schema_dump_id` — must stay bit-identical to
   `tools/schema_manifest.py`; cross-check in a C++ test using a known fixture.
5. Source precedence, module build rules, normalization keys, skip/collision
   policy and manifest schema above.
6. VPK directory walk + KeyValues parsing (~150 lines) — port from
   `ir_load.py`/`gen_localization.py`; validated by the binary-VPK test.

Do **not** reuse: the Python dataclasses (replace with the structs above), Python
`json`/`argparse`, or the prototype CLI as a production entry point. Do not wire
the prototype into `just`/`regen`; replace it with the C++ binary once ported.
