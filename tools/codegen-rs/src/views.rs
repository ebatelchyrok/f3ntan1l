//! Schema views (SAM-93): typed per-class views over SchemaSystem_001.
//!
//! The roster (`cue export -e schemaViews`) pins view structs: engine class,
//! schema module, and (field, accessor, schema type) rows. C++ types come
//! from the `classTables.schemaTypes` map. Fail-closed: an unknown type, a
//! bad identifier, a duplicate view/field/accessor, or an empty roster aborts
//! the render instead of emitting a half-true header. Only
//! `schema_views.gen.hpp` bytes are produced here.

use std::collections::{HashMap, HashSet};

#[derive(Debug, serde::Deserialize)]
struct SchemaViewFieldRaw {
    field: String,
    accessor: String,
    #[serde(rename = "type")]
    type_: String,
}

#[derive(Debug, serde::Deserialize)]
struct SchemaViewRaw {
    view: String,
    cls: String,
    module: String,
    fields: Vec<SchemaViewFieldRaw>,
}

fn is_cxx_ident(name: &str) -> bool {
    let mut chars = name.chars();
    match chars.next() {
        Some(c) if c.is_ascii_alphabetic() => (),
        _ => return false,
    }
    name.len() <= 64 && chars.all(|c| c.is_ascii_alphanumeric() || c == '_')
}

fn check_roster(roster: &[SchemaViewRaw], types: &HashMap<String, String>) -> Result<(), String> {
    if roster.is_empty() {
        return Err("schema views roster is empty".to_string());
    }
    let mut seen_views: HashSet<&str> = HashSet::new();
    for v in roster {
        if !is_cxx_ident(&v.view) {
            return Err(format!("bad view name '{}'", v.view));
        }
        if v.cls.len() < 2 || !v.cls.starts_with('C') || !is_cxx_ident(&v.cls) {
            return Err(format!("bad class name '{}'", v.cls));
        }
        if v.module != "client" && v.module != "server" {
            return Err(format!("bad module '{}'", v.module));
        }
        if !seen_views.insert(v.view.as_str()) {
            return Err(format!("duplicate view '{}'", v.view));
        }
        if v.fields.is_empty() {
            return Err(format!("view '{}' has no fields", v.view));
        }
        let mut seen_field: HashSet<&str> = HashSet::new();
        let mut seen_accessor: HashSet<&str> = HashSet::new();
        for f in &v.fields {
            if !is_cxx_ident(&f.field) {
                return Err(format!("bad field name '{}'", f.field));
            }
            if !is_cxx_ident(&f.accessor) {
                return Err(format!("bad accessor name '{}'", f.accessor));
            }
            if !seen_field.insert(f.field.as_str()) {
                return Err(format!(
                    "duplicate field '{}' in view '{}'",
                    f.field, v.view
                ));
            }
            if !seen_accessor.insert(f.accessor.as_str()) {
                return Err(format!(
                    "duplicate accessor '{}' in view '{}'",
                    f.accessor, v.view
                ));
            }
            if !types.contains_key(&f.type_) {
                return Err(format!(
                    "view '{}' field '{}': unknown schema type '{}'",
                    v.view, f.field, f.type_
                ));
            }
        }
    }
    Ok(())
}

fn render(
    banner: &str,
    roster: &[SchemaViewRaw],
    types: &HashMap<String, String>,
) -> Result<String, String> {
    check_roster(roster, types)?;
    let mut views: Vec<&SchemaViewRaw> = roster.iter().collect();
    views.sort_by(|a, b| a.view.cmp(&b.view));
    let mut out = format!(
        "#pragma once\n\
         \n\
         {banner}\n\
         // Typed schema views over SchemaSystem_001: every view resolves its\n\
         // field offsets once via Schema_ResolveOffsetByHash (Hash32 -> offset,\n\
         // host-side SchemaSystem_001 cache) and caches them per view object.\n\
         // No hardcoded offsets: hashes are recomputed from names (dota::Hash,\n\
         // FNV-1a), never stored. Roster:\n\
         // tools/codegen-cue/canonical_schema_views.cue (view + class + module\n\
         // + fields); C++ types: classTables.schemaTypes (GameIR kv tables).\n\
         // Reads go through Schema_ResolveRawPtr + cached offset; a dead handle,\n\
         // an unknown field, or an absent backend yields the fallback.\n\
         \n\
         #include <cstdint>\n\
         #include <cstring>\n\
         \n\
         #include \"dota/detail/abi_autogen.hpp\"\n\
         #include \"dota/types.hpp\"\n\
         \n\
         namespace dota::views {{\n\
         \n\
         // -2 = offset not resolved yet; -1 = host does not know (module, class, field).\n\
         inline constexpr int32_t kOffsetUnresolved = -2;\n\
         inline constexpr int32_t kOffsetUnknown = -1;\n\
         \n\
         namespace detail {{\n\
         // Reads `n` bytes at (raw + off) into `out`. False on a dead handle, an\n\
         // unknown offset, or an absent backend — the caller keeps its fallback.\n\
         inline bool ReadRawAt(Handle h, int32_t off, void *out, size_t n) noexcept {{\n\
         \x20   if (!h.IsValid() || off < 0 || out == nullptr || n == 0) return false;\n\
         \x20   const auto *api = dota::detail::g_Api;\n\
         \x20   if (api == nullptr || api->Schema_ResolveRawPtr == nullptr) return false;\n\
         \x20   const void *raw = api->Schema_ResolveRawPtr(h);\n\
         \x20   if (raw == nullptr) return false;\n\
         \x20   std::memcpy(out, static_cast<const uint8_t *>(raw) + off, n);\n\
         \x20   return true;\n\
         }}\n\
         }} // namespace detail\n",
    );
    for v in &views {
        let mut fields: Vec<&SchemaViewFieldRaw> = v.fields.iter().collect();
        fields.sort_by(|a, b| a.field.cmp(&b.field));
        out.push_str(&format!(
            "\n\
             struct {view} {{\n\
             \x20   static constexpr Hash32 kModHash = Hash(\"{module}\");\n\
             \x20   static constexpr Hash32 kClassHash = Hash(\"{cls}\");\n\
             \n\
             \x20   explicit {view}(Handle h) noexcept : h_(h) {{}}\n\
             \n\
             \x20   Handle h_{{}};\n",
            view = v.view,
            module = v.module,
            cls = v.cls,
        ));
        for f in &fields {
            out.push_str(&format!(
                "\x20   mutable int32_t off_{field}_ = kOffsetUnresolved;\n",
                field = f.field,
            ));
        }
        for f in &fields {
            let cxx = &types[&f.type_];
            out.push_str(&format!(
                "\n\
                 \x20   {cxx} {accessor}({cxx} fallback = {cxx}{{}}) const noexcept {{ // {cls}::{field}\n\
                 \x20       int32_t off = off_{field}_;\n\
                 \x20       if (off == kOffsetUnresolved) {{\n\
                 \x20           const auto *api = dota::detail::g_Api;\n\
                 \x20           off = off_{field}_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)\n\
                 \x20               ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash(\"{field}\"))\n\
                 \x20               : kOffsetUnknown;\n\
                 \x20       }}\n",
                cxx = cxx,
                accessor = f.accessor,
                cls = v.cls,
                field = f.field,
            ));
            if cxx == "Handle" {
                out.push_str(
                    "\x20       CHandle wire{};\n\
                     \x20       if (!detail::ReadRawAt(h_, off, &wire, sizeof(wire))) return fallback;\n\
                     \x20       const Handle got = wire.to_handle();\n\
                     \x20       return got.IsValid() ? got : fallback;\n\
                     \x20   }\n",
                );
            } else {
                out.push_str(&format!(
                    "\x20       {cxx} out = fallback;\n\
                     \x20       detail::ReadRawAt(h_, off, &out, sizeof(out));\n\
                     \x20       return out;\n\
                     \x20   }}\n",
                    cxx = cxx,
                ));
            }
        }
        out.push_str("};\n");
    }
    out.push_str("\n} // namespace dota::views\n");
    Ok(out)
}

/// Pure core: fail-closed validation plus the byte-exact render. Filesystem
/// stays in `emit_schema_views` so unit tests exercise this same function.
fn check_and_render(
    banner: &str,
    roster: &[SchemaViewRaw],
    tables: &crate::classes::ClassTables,
) -> Result<(String, usize), String> {
    let types: HashMap<String, String> = tables
        .schema_types
        .iter()
        .map(|e| (e.from.clone(), e.to.clone()))
        .collect();
    let text = render(banner, roster, &types)?;
    let count = roster.iter().map(|v| v.fields.len()).sum();
    Ok((text, count))
}

/// Byte-exact `schema_views.gen.hpp` from the roster JSON plus the curated
/// class tables (which own the schema-type -> C++ map).
pub fn emit_schema_views(
    banner: &str,
    roster_json: Option<String>,
    class_tables: Option<String>,
) -> Result<(String, usize), String> {
    let roster_path = roster_json.ok_or("--emit schema-views needs --schema-views JSON")?;
    let roster_text = std::fs::read_to_string(&roster_path)
        .map_err(|e| format!("cannot read schema views roster {roster_path}: {e}"))?;
    let roster: Vec<SchemaViewRaw> = serde_json::from_str(&roster_text)
        .map_err(|e| format!("cannot parse schema views roster {roster_path}: {e}"))?;
    let tables_path = class_tables.ok_or("--emit schema-views needs --class-tables JSON")?;
    let tables = crate::load_class_tables(&tables_path)?;
    check_and_render(banner, &roster, &tables)
}

#[cfg(test)]
mod tests {
    use super::*;

    // Fixed banner for render tests (production callers thread the real
    // `just gen` banner: `Args::banner()` from --ir-hash/--dota-build).
    const TEST_BANNER: &str = "// Сгенерировано: just gen (IR TEST, Dota build 0). Не править.";

    fn types() -> HashMap<String, String> {
        HashMap::from([
            ("float".to_string(), "float".to_string()),
            ("int32_t".to_string(), "int32_t".to_string()),
            ("CHandle".to_string(), "Handle".to_string()),
        ])
    }

    fn field(name: &str, accessor: &str, type_: &str) -> SchemaViewFieldRaw {
        SchemaViewFieldRaw {
            field: name.to_string(),
            accessor: accessor.to_string(),
            type_: type_.to_string(),
        }
    }

    fn roster() -> Vec<SchemaViewRaw> {
        vec![
            SchemaViewRaw {
                view: "ZebraView".to_string(),
                cls: "C_Zebra".to_string(),
                module: "server".to_string(),
                fields: vec![
                    field("m_zulu", "Zulu", "int32_t"),
                    field("m_alpha", "Alpha", "float"),
                ],
            },
            SchemaViewRaw {
                view: "AppleView".to_string(),
                cls: "C_Apple".to_string(),
                module: "client".to_string(),
                fields: vec![field("m_hSeed", "Seed", "CHandle")],
            },
        ]
    }

    #[test]
    fn golden_two_views_sorted() {
        let text = render(TEST_BANNER, &roster(), &types()).unwrap();
        let want = "#pragma once\n\
             \n\
             // Сгенерировано: just gen (IR TEST, Dota build 0). Не править.\n\
             // Typed schema views over SchemaSystem_001: every view resolves its\n\
             // field offsets once via Schema_ResolveOffsetByHash (Hash32 -> offset,\n\
             // host-side SchemaSystem_001 cache) and caches them per view object.\n\
             // No hardcoded offsets: hashes are recomputed from names (dota::Hash,\n\
             // FNV-1a), never stored. Roster:\n\
             // tools/codegen-cue/canonical_schema_views.cue (view + class + module\n\
             // + fields); C++ types: classTables.schemaTypes (GameIR kv tables).\n\
             // Reads go through Schema_ResolveRawPtr + cached offset; a dead handle,\n\
             // an unknown field, or an absent backend yields the fallback.\n\
             \n\
             #include <cstdint>\n\
             #include <cstring>\n\
             \n\
             #include \"dota/detail/abi_autogen.hpp\"\n\
             #include \"dota/types.hpp\"\n\
             \n\
             namespace dota::views {\n\
             \n\
             // -2 = offset not resolved yet; -1 = host does not know (module, class, field).\n\
             inline constexpr int32_t kOffsetUnresolved = -2;\n\
             inline constexpr int32_t kOffsetUnknown = -1;\n\
             \n\
             namespace detail {\n\
             // Reads `n` bytes at (raw + off) into `out`. False on a dead handle, an\n\
             // unknown offset, or an absent backend — the caller keeps its fallback.\n\
             inline bool ReadRawAt(Handle h, int32_t off, void *out, size_t n) noexcept {\n\
             \x20   if (!h.IsValid() || off < 0 || out == nullptr || n == 0) return false;\n\
             \x20   const auto *api = dota::detail::g_Api;\n\
             \x20   if (api == nullptr || api->Schema_ResolveRawPtr == nullptr) return false;\n\
             \x20   const void *raw = api->Schema_ResolveRawPtr(h);\n\
             \x20   if (raw == nullptr) return false;\n\
             \x20   std::memcpy(out, static_cast<const uint8_t *>(raw) + off, n);\n\
             \x20   return true;\n\
             }\n\
             } // namespace detail\n\
             \n\
             struct AppleView {\n\
             \x20   static constexpr Hash32 kModHash = Hash(\"client\");\n\
             \x20   static constexpr Hash32 kClassHash = Hash(\"C_Apple\");\n\
             \n\
             \x20   explicit AppleView(Handle h) noexcept : h_(h) {}\n\
             \n\
             \x20   Handle h_{};\n\
             \x20   mutable int32_t off_m_hSeed_ = kOffsetUnresolved;\n\
             \n\
             \x20   Handle Seed(Handle fallback = Handle{}) const noexcept { // C_Apple::m_hSeed\n\
             \x20       int32_t off = off_m_hSeed_;\n\
             \x20       if (off == kOffsetUnresolved) {\n\
             \x20           const auto *api = dota::detail::g_Api;\n\
             \x20           off = off_m_hSeed_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)\n\
             \x20               ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash(\"m_hSeed\"))\n\
             \x20               : kOffsetUnknown;\n\
             \x20       }\n\
             \x20       CHandle wire{};\n\
             \x20       if (!detail::ReadRawAt(h_, off, &wire, sizeof(wire))) return fallback;\n\
             \x20       const Handle got = wire.to_handle();\n\
             \x20       return got.IsValid() ? got : fallback;\n\
             \x20   }\n\
             };\n\
             \n\
             struct ZebraView {\n\
             \x20   static constexpr Hash32 kModHash = Hash(\"server\");\n\
             \x20   static constexpr Hash32 kClassHash = Hash(\"C_Zebra\");\n\
             \n\
             \x20   explicit ZebraView(Handle h) noexcept : h_(h) {}\n\
             \n\
             \x20   Handle h_{};\n\
             \x20   mutable int32_t off_m_alpha_ = kOffsetUnresolved;\n\
             \x20   mutable int32_t off_m_zulu_ = kOffsetUnresolved;\n\
             \n\
             \x20   float Alpha(float fallback = float{}) const noexcept { // C_Zebra::m_alpha\n\
             \x20       int32_t off = off_m_alpha_;\n\
             \x20       if (off == kOffsetUnresolved) {\n\
             \x20           const auto *api = dota::detail::g_Api;\n\
             \x20           off = off_m_alpha_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)\n\
             \x20               ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash(\"m_alpha\"))\n\
             \x20               : kOffsetUnknown;\n\
             \x20       }\n\
             \x20       float out = fallback;\n\
             \x20       detail::ReadRawAt(h_, off, &out, sizeof(out));\n\
             \x20       return out;\n\
             \x20   }\n\
             \n\
             \x20   int32_t Zulu(int32_t fallback = int32_t{}) const noexcept { // C_Zebra::m_zulu\n\
             \x20       int32_t off = off_m_zulu_;\n\
             \x20       if (off == kOffsetUnresolved) {\n\
             \x20           const auto *api = dota::detail::g_Api;\n\
             \x20           off = off_m_zulu_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)\n\
             \x20               ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash(\"m_zulu\"))\n\
             \x20               : kOffsetUnknown;\n\
             \x20       }\n\
             \x20       int32_t out = fallback;\n\
             \x20       detail::ReadRawAt(h_, off, &out, sizeof(out));\n\
             \x20       return out;\n\
             \x20   }\n\
             };\n\
             \n\
             } // namespace dota::views\n";
        assert_eq!(text, want);
    }

    #[test]
    fn empty_roster_fails_closed() {
        let empty: Vec<SchemaViewRaw> = Vec::new();
        assert!(render(TEST_BANNER, &empty, &types()).is_err());
    }

    #[test]
    fn empty_fields_fails_closed() {
        let mut r = roster();
        r[0].fields.clear();
        assert!(render(TEST_BANNER, &r, &types()).is_err());
    }

    #[test]
    fn duplicate_view_fails_closed() {
        let mut r = roster();
        r.push(SchemaViewRaw {
            view: "ZebraView".to_string(),
            cls: "C_Other".to_string(),
            module: "client".to_string(),
            fields: vec![field("m_x", "X", "float")],
        });
        assert!(render(TEST_BANNER, &r, &types()).is_err());
    }

    #[test]
    fn duplicate_field_fails_closed() {
        let mut r = roster();
        r[0].fields.push(field("m_zulu", "Other", "float"));
        assert!(render(TEST_BANNER, &r, &types()).is_err());
    }

    #[test]
    fn duplicate_accessor_fails_closed() {
        let mut r = roster();
        r[0].fields.push(field("m_other", "Zulu", "float"));
        assert!(render(TEST_BANNER, &r, &types()).is_err());
    }

    #[test]
    fn unknown_type_fails_closed() {
        let mut r = roster();
        r[0].fields[0].type_ = "CUtlVector".to_string();
        assert!(render(TEST_BANNER, &r, &types()).is_err());
    }

    #[test]
    fn bad_ident_fails_closed() {
        let mut r = roster();
        r[0].view = "0bad".to_string();
        assert!(render(TEST_BANNER, &r, &types()).is_err());
    }

    #[test]
    fn bad_module_fails_closed() {
        let mut r = roster();
        r[0].module = "engine".to_string();
        assert!(render(TEST_BANNER, &r, &types()).is_err());
    }
}
