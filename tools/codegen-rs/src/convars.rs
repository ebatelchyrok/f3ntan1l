//! ConVar registry: IDA-verified name/type/flags/help per script-relevant
//! engine convar, rendered from the canonicalConvars CUE export.
//!
//! Provenance: client.dll static initializers — RegisterConVar direct
//! pattern plus float64/string/typed constructor wrappers. Type indices
//! decoded via the engine type table, flag bits via the engine flag
//! printer (FCVAR_CHEAT = 0x4000). Emits convars.gen.hpp, which owns
//! dota::Enum::ConVarId, kConVarSpecs and the Find helpers (included by
//! dota/types.hpp); the previous handwritten block is deleted.

use askama::Template;

/// One rendered registry row; all formatting happens here, the template
/// (templates/convars.hpp) only places values.
struct Row {
    ident: String,
    hash: String,
    name: String,
    kind: &'static str,
    flags: String,
    cheat: &'static str,
    help: String,
    parent: String,
    doc: &'static str,
}

#[derive(Template)]
#[template(path = "convars.hpp", escape = "none")]
struct ConVars<'a> {
    banner: &'a str,
    rows: &'a [Row],
    count: usize,
}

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

    // Enum values are FNV-1a hashes of the convar name, identical to what
    // dota::Hash("name") folds to (see dota/types.hpp). Literals keep this
    // header dependency-free, like domain_ids.gen.hpp.
    let mut rows: Vec<Row> = Vec::with_capacity(entries.len());
    for e in &entries {
        rows.push(Row {
            ident: e.ident.clone(),
            hash: format!("{:08X}", fnv1a_32(&e.name)),
            name: e.name.clone(),
            kind: kind_variant(&e.kind)?,
            flags: format!("{:#x}", e.flags),
            cheat: if e.cheat { "true" } else { "false" },
            help: cpp_escape(&e.help),
            parent: if e.parent.is_empty() {
                "0".to_string()
            } else {
                format!("static_cast<std::uint32_t>(Enum::ConVarId::{})", e.parent)
            },
            doc: if e.verified {
                ""
            } else {
                " // engine-side: absent from client.dll"
            },
        });
    }

    let text = ConVars {
        banner,
        rows: &rows,
        count: entries.len(),
    }
    .render()
    .map_err(|e| format!("convars template: {e}"))?;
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
