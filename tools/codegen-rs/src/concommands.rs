//! Console-command registry: IDA-verified name/flags/help per
//! script-relevant engine command, rendered from the canonicalConCommands
//! CUE export.
//!
//! Provenance: client.dll RegisterConCommand call sites (0x183B8C050).
//! Flag bits decoded via the engine cvarlist printer (FCVAR_CHEAT = 0x4000).
//! Emits concommands.gen.hpp, which owns dota::Enum::ConCommandId and the
//! Find helpers (included by dota/types.hpp). Invocation stays handwritten
//! (ConCommand::Run over Engine_ExecuteCommand, see dota/query.hpp) because
//! commands take free-form string args.

use askama::Template;

/// One rendered registry row. All numeric/escaped formatting happens here in
/// typed Rust; the template only places values (see templates/concommands.hpp).
struct Row {
    ident: String,
    hash: String,
    name: String,
    flags: String,
    cheat: &'static str,
    help: String,
    parent: String,
    doc: &'static str,
}

#[derive(Template)]
#[template(path = "concommands.hpp", escape = "none")]
struct ConCommands<'a> {
    banner: &'a str,
    rows: &'a [Row],
    count: usize,
}

#[derive(serde::Deserialize)]
struct CommandEntry {
    ident: String,
    name: String,
    flags: u64,
    cheat: bool,
    help: String,
    parent: String,
    verified: bool,
}

fn fnv1a_32(s: &str) -> u32 {
    let mut h: u32 = 2166136261;
    for b in s.bytes() {
        h ^= b as u32;
        h = h.wrapping_mul(16777619);
    }
    h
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

pub fn render_concommands(banner: &str, json_text: &str) -> Result<(String, usize), String> {
    let entries: Vec<CommandEntry> = serde_json::from_str(json_text)
        .map_err(|e| format!("cannot parse canonical commands: {e}"))?;
    if entries.is_empty() {
        return Err("canonicalConCommands is empty".to_string());
    }
    let mut seen = std::collections::HashSet::new();
    for e in &entries {
        if !is_cpp_ident(&e.ident) {
            return Err(format!("bad command ident: {}", e.ident));
        }
        if e.name.is_empty()
            || !e
                .name
                .bytes()
                .all(|b| b.is_ascii_alphanumeric() || b == b'_')
        {
            return Err(format!("bad command name: {}", e.name));
        }
        if !seen.insert(e.ident.clone()) {
            return Err(format!("duplicate command ident: {}", e.ident));
        }
        if (e.flags & 0x4000 != 0) != e.cheat {
            return Err(format!(
                "command {} cheat flag mismatch with 0x4000 bit",
                e.name
            ));
        }
        if !e.parent.is_empty() && !seen.contains(&e.parent) {
            // Parent must be another roster member (declared or later;
            // full check below after the set is complete).
        }
    }
    let idents: std::collections::HashSet<&str> =
        entries.iter().map(|e| e.ident.as_str()).collect();
    for e in &entries {
        if !e.parent.is_empty() && !idents.contains(e.parent.as_str()) {
            return Err(format!(
                "command {} has unknown parent {}",
                e.name, e.parent
            ));
        }
    }

    let rows: Vec<Row> = entries
        .iter()
        .map(|e| Row {
            ident: e.ident.clone(),
            hash: format!("{:08X}", fnv1a_32(&e.name)),
            name: e.name.clone(),
            flags: format!("{:#x}", e.flags),
            cheat: if e.cheat { "true" } else { "false" },
            help: cpp_escape(&e.help),
            parent: if e.parent.is_empty() {
                "0".to_string()
            } else {
                format!(
                    "static_cast<std::uint32_t>(Enum::ConCommandId::{})",
                    e.parent
                )
            },
            doc: if e.verified {
                ""
            } else {
                " // engine-side: absent from client.dll"
            },
        })
        .collect();

    let text = ConCommands {
        banner,
        rows: &rows,
        count: entries.len(),
    }
    .render()
    .map_err(|e| format!("concommands template: {e}"))?;
    Ok((text, entries.len()))
}

#[cfg(test)]
mod tests {
    use super::*;

    // Fixed banner for render tests (production callers thread the real
    // `just gen` banner: `Args::banner()` from --ir-hash/--dota-build).
    const TEST_BANNER: &str = "// Сгенерировано: just gen (IR TEST, Dota build 0). Не править.";

    #[test]
    fn cheat_bit_consistency_is_enforced() {
        let bad = r#"[{"ident":"X","name":"x_y","flags":16384,"cheat":false,"help":"","parent":"","verified":true}]"#;
        assert!(render_concommands(TEST_BANNER, bad).is_err());
        let ok = r#"[{"ident":"X","name":"x_y","flags":2,"cheat":false,"help":"h","parent":"","verified":true}]"#;
        let (text, n) = render_concommands(TEST_BANNER, ok).unwrap();
        assert_eq!(n, 1);
        assert!(text.contains("ConCommandId"));
    }

    #[test]
    fn parent_must_exist() {
        let bad = r#"[{"ident":"X","name":"x_y","flags":0,"cheat":false,"help":"","parent":"Nope","verified":true}]"#;
        assert!(render_concommands(TEST_BANNER, bad).is_err());
    }
}
