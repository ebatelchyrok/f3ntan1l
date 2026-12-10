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

pub fn render_concommands(
    banner: &str,
    json_text: &str,
) -> Result<(String, usize), String> {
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

    let mut enum_rows: Vec<String> = Vec::new();
    let mut spec_rows: Vec<String> = Vec::new();
    for e in &entries {
        enum_rows.push(format!("  {} = 0x{:08X}u,", e.ident, fnv1a_32(&e.name)));
        let parent = if e.parent.is_empty() {
            "0".to_string()
        } else {
            format!(
                "static_cast<std::uint32_t>(Enum::ConCommandId::{})",
                e.parent
            )
        };
        let cheat = if e.cheat { "true" } else { "false" };
        let mut doc = String::new();
        if !e.verified {
            doc = " // engine-side: absent from client.dll".to_string();
        }
        spec_rows.push(format!(
            "  {{Enum::ConCommandId::{}, \"{}\", {:#x}, {}, \"{}\", {}}}, {doc}",
            e.ident,
            e.name,
            e.flags,
            cheat,
            cpp_escape(&e.help),
            parent,
        ));
    }

    let text = format!(
        "#pragma once\n\n{banner}\n\n#include <cstdint>\n#include <string_view>\n\nnamespace dota::Enum {{\n\nenum class ConCommandId : uint32_t {{\n{}\n}};\n\n}} // namespace dota::Enum\n\nnamespace dota {{\n\n// Compile-time console-command registry. Commands take free-form string\n// args at call time (see ConCommand::Run in dota/query.hpp); typed arg\n// descriptors are a follow-up needing callback-signature analysis.\nstruct ConCommandSpec {{\n  Enum::ConCommandId id;\n  std::string_view name;\n  std::uint64_t flags;\n  bool cheat_protected = false;\n  std::string_view help;\n  std::uint32_t parent = 0; // 0 == root command\n}};\n\ninline constexpr ConCommandSpec kConCommandSpecs[{}] = {{\n{}\n}};\n\nconstexpr const ConCommandSpec *FindConCommandSpec(std::uint32_t name_hash) noexcept {{\n  for (const auto &spec : kConCommandSpecs) {{\n    if (static_cast<std::uint32_t>(spec.id) == name_hash) {{\n      return &spec;\n    }}\n  }}\n  return nullptr;\n}}\n\nconstexpr std::string_view ConCommandName(Enum::ConCommandId id) noexcept {{\n  const ConCommandSpec *spec = FindConCommandSpec(static_cast<std::uint32_t>(id));\n  return spec ? spec->name : std::string_view{{}};\n}}\n\nconstexpr bool IsConCommandChildOf(Enum::ConCommandId parent,\n                                   Enum::ConCommandId child) noexcept {{\n  const ConCommandSpec *spec = FindConCommandSpec(static_cast<std::uint32_t>(child));\n  return spec != nullptr && spec->parent != 0 &&\n         spec->parent == static_cast<std::uint32_t>(parent);\n}}\n\n}} // namespace dota\n",
        enum_rows.join("\n"),
        entries.len(),
        spec_rows.join("\n")
    );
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
