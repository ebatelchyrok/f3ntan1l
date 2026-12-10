//! ConVar registry: IDA-verified name/type/flags/help per script-relevant
//! engine convar, rendered from the canonicalConvars CUE export.
//!
//! Provenance: client.dll static initializers — RegisterConVar direct
//! pattern plus float64/string/typed constructor wrappers. Type indices
//! decoded via the engine type table, flag bits via the engine flag
//! printer (FCVAR_CHEAT = 0x4000). Emits convars.gen.hpp, which owns
//! dota::Enum::ConVarId, kConVarSpecs and the Find helpers (included by
//! dota/types.hpp); the previous handwritten block is deleted.

#[derive(serde::Deserialize)]
struct ConvarEntry {
    ident: String,
    name: String,
    kind: String,
    flags: u64,
    cheat: bool,
    help: String,
    parent: String,
    verified: bool,
}

fn kind_variant(kind: &str) -> Result<&'static str, String> {
    match kind {
        "int8" => Ok("Int8"),
        "uint8" => Ok("UInt8"),
        "int16" => Ok("Int16"),
        "uint16" => Ok("UInt16"),
        "int32" => Ok("Int32"),
        "uint32" => Ok("UInt32"),
        "int64" => Ok("Int64"),
        "uint64" => Ok("UInt64"),
        "float32" => Ok("Float32"),
        "float64" => Ok("Float64"),
        "string" => Ok("String"),
        "color" => Ok("Color"),
        "vector2" => Ok("Vector2"),
        "vector3" => Ok("Vector3"),
        "vector4" => Ok("Vector4"),
        "qangle" => Ok("QAngle"),
        "vectorws" => Ok("VectorWs"),
        "undefined" => Ok("Undefined"),
        "unknown" => Ok("Unknown"),
        other => Err(format!("unknown convar kind: {other}")),
    }
}

fn is_cpp_ident(s: &str) -> bool {
    let mut c = s.chars();
    match c.next() {
        Some(f) if f.is_ascii_alphabetic() || f == '_' => (),
        _ => return false,
    }
    s.bytes().all(|b| b.is_ascii_alphanumeric() || b == b'_')
}

fn cpp_escape(s: &str) -> String {
    let mut out = String::with_capacity(s.len() + 2);
    for ch in s.chars() {
        match ch {
            '\\' => out.push_str("\\\\"),
            '"' => out.push_str("\\\""),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if (c < '\u{20}' || c == '\u{7f}') => out.push_str(&format!("\\x{:02x}", c as u32)),
            c => out.push(c),
        }
    }
    out
}

fn fnv1a_32(s: &str) -> u32 {
    let mut h: u32 = 2166136261;
    for b in s.bytes() {
        h ^= b as u32;
        h = h.wrapping_mul(16777619);
    }
    h
}

pub fn render_convars(banner: &str, json_text: &str) -> Result<(String, usize), String> {
    let entries: Vec<ConvarEntry> = serde_json::from_str(json_text)
        .map_err(|e| format!("cannot parse canonical convars: {e}"))?;
    if entries.is_empty() {
        return Err("canonicalConvars is empty".to_string());
    }
    let mut seen = std::collections::HashSet::new();
    for e in &entries {
        if !is_cpp_ident(&e.ident) {
            return Err(format!("bad convar ident: {}", e.ident));
        }
        if e.name.is_empty()
            || !e
                .name
                .bytes()
                .all(|b| b.is_ascii_alphanumeric() || b == b'_')
        {
            return Err(format!("bad convar name: {}", e.name));
        }
        if !seen.insert(e.ident.clone()) {
            return Err(format!("duplicate convar ident: {}", e.ident));
        }
        if (e.flags & 0x4000 != 0) != e.cheat {
            return Err(format!(
                "convar {} cheat flag mismatch with 0x4000 bit",
                e.name
            ));
        }
        kind_variant(&e.kind)?;
        if !e.parent.is_empty() && !seen.contains(&e.parent) {
            // Parent must be another roster member (declared or later;
            // full check below after the set is complete).
        }
    }
    let idents: std::collections::HashSet<&str> =
        entries.iter().map(|e| e.ident.as_str()).collect();
    for e in &entries {
        if !e.parent.is_empty() && !idents.contains(e.parent.as_str()) {
            return Err(format!("convar {} has unknown parent {}", e.name, e.parent));
        }
    }

    let mut enum_rows: Vec<String> = Vec::new();
    let mut spec_rows: Vec<String> = Vec::new();
    // Enum values are FNV-1a hashes of the convar name, identical to what
    // dota::Hash("name") folds to (see dota/types.hpp). Literals keep this
    // header dependency-free, like domain_ids.gen.hpp.
    for e in &entries {
        enum_rows.push(format!("  {} = 0x{:08X}u,", e.ident, fnv1a_32(&e.name)));
        let parent = if e.parent.is_empty() {
            "0".to_string()
        } else {
            format!("static_cast<std::uint32_t>(Enum::ConVarId::{})", e.parent)
        };
        let cheat = if e.cheat { "true" } else { "false" };
        let mut doc = String::new();
        if !e.verified {
            doc = " // engine-side: absent from client.dll".to_string();
        }
        spec_rows.push(format!(
            "  {{Enum::ConVarId::{}, \"{}\", ConVarKind::{}, {:#x}, {}, \"{}\", {}}},{doc}",
            e.ident,
            e.name,
            kind_variant(&e.kind)?,
            e.flags,
            cheat,
            cpp_escape(&e.help),
            parent,
        ));
    }

    let text = format!(
        "#pragma once\n\n{banner}\n\n#include <cstdint>\n#include <string_view>\n\nnamespace dota::Enum {{\n\nenum class ConVarId : uint32_t {{\n{}\n}};\n\n}} // namespace dota::Enum\n\nnamespace dota {{\n\n// Engine value type of a registered ConVar (client.dll type table:\n// 0=int8 1=uint8 2=int16 3=uint16 4=int32 5=uint32 6=int64 7=uint64\n// 8=float32 9=float64 10=string 11=color 12=vector2 13=vector3\n// 14=vector4 15=qangle 16=vectorws 17=undefined).\nenum class ConVarKind : uint8_t {{\n  Int8,\n  UInt8,\n  Int16,\n  UInt16,\n  Int32,\n  UInt32,\n  Int64,\n  UInt64,\n  Float32,\n  Float64,\n  String,\n  Color,\n  Vector2,\n  Vector3,\n  Vector4,\n  QAngle,\n  VectorWs,\n  Undefined,\n  Unknown,\n}};\n\nstruct ConVarSpec {{\n  Enum::ConVarId id;\n  std::string_view name;\n  ConVarKind kind;\n  std::uint64_t flags;\n  bool cheat_protected = false;\n  std::string_view help;\n  std::uint32_t parent = 0; // 0 == root ConVar (uint32_t keeps this header dependency-free)\n}};\n\ninline constexpr ConVarSpec kConVarSpecs[{}] = {{\n{}\n}};\n\nconstexpr const ConVarSpec *FindConVarSpec(std::uint32_t name_hash) noexcept {{\n  for (const auto &spec : kConVarSpecs) {{\n    if (static_cast<std::uint32_t>(spec.id) == name_hash) {{\n      return &spec;\n    }}\n  }}\n  return nullptr;\n}}\n\nconstexpr std::string_view ConVarName(Enum::ConVarId id) noexcept {{\n  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(id));\n  return spec ? spec->name : std::string_view{{}};\n}}\n\nconstexpr bool IsConVarChildOf(Enum::ConVarId parent,\n                               Enum::ConVarId child) noexcept {{\n  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(child));\n  return spec != nullptr && spec->parent != 0 &&\n         spec->parent == static_cast<std::uint32_t>(parent);\n}}\n\nconstexpr ConVarKind ConVarKindOf(Enum::ConVarId id) noexcept {{\n  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(id));\n  return spec ? spec->kind : ConVarKind::Unknown;\n}}\n\n}} // namespace dota\n",
        enum_rows.join("\n"),
        entries.len(),
        spec_rows.join("\n")
    );
    Ok((text, entries.len()))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn kind_table_covers_proven_indices() {
        for k in [
            "int8",
            "uint8",
            "int16",
            "uint16",
            "int32",
            "uint32",
            "int64",
            "uint64",
            "float32",
            "float64",
            "string",
            "color",
            "vector2",
            "vector3",
            "vector4",
            "qangle",
            "vectorws",
            "undefined",
            "unknown",
        ] {
            assert!(kind_variant(k).is_ok(), "{k}");
        }
        assert!(kind_variant("bool").is_err());
    }

    // Fixed banner for render tests (production callers thread the real
    // `just gen` banner: `Args::banner()` from --ir-hash/--dota-build).
    const TEST_BANNER: &str = "// Сгенерировано: just gen (IR TEST, Dota build 0). Не править.";

    #[test]
    fn cheat_bit_consistency_is_enforced() {
        let bad = r#"[{"ident":"X","name":"x_y","kind":"int8","flags":16384,"cheat":false,"help":"","parent":"","verified":true}]"#;
        assert!(render_convars(TEST_BANNER, bad).is_err());
        let ok = r#"[{"ident":"X","name":"x_y","kind":"int8","flags":16384,"cheat":true,"help":"","parent":"","verified":true}]"#;
        assert!(render_convars(TEST_BANNER, ok).is_ok());
    }

    #[test]
    fn cpp_escape_handles_quotes() {
        assert_eq!(cpp_escape("a\"b\\c"), "a\\\"b\\\\c");
    }
}
