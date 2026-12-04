//! Engine ABI id sections: exact port of `discover_engine_descriptors`
//! (dota2dumped `interfaces.hpp` / `offsets.hpp` / `buttons.hpp`, with
//! prev-header verbatim fallback) and the InterfaceId, EngineGlobalId and
//! InButtonId sections of `write_domain_ids`.
//!
//! Ported bytes: `};`, blank, the three enums with `NS_Member = 0xHASHu,`
//! rows (hash over `NS::member`) or verbatim prev rows, `};`.
use std::collections::HashSet;

fn is_ws(c: char) -> bool {
    c.is_whitespace()
}

fn is_word(c: char) -> bool {
    c.is_ascii_alphanumeric() || c == '_'
}

/// Skip ASCII/Unicode whitespace (Python `\s`; real headers are ASCII).
fn skip_ws(s: &[char], mut i: usize) -> usize {
    while i < s.len() && is_ws(s[i]) {
        i += 1;
    }
    i
}

/// Parse an identifier `(\w+)` at `i` (ASCII word chars, like real headers).
fn parse_ident(s: &[char], i: usize) -> Option<(String, usize)> {
    let mut j = i;
    while j < s.len() && is_word(s[j]) {
        j += 1;
    }
    if j == i {
        return None;
    }
    Some((s[i..j].iter().collect(), j))
}

fn lit(s: &[char], i: usize, token: &str) -> Option<usize> {
    let t: Vec<char> = token.chars().collect();
    if i + t.len() <= s.len() && s[i..i + t.len()] == t[..] {
        Some(i + t.len())
    } else {
        None
    }
}

/// Match `constexpr std::ptrdiff_t <Name> = <0xHEX|-?dec> ;`, returning the
/// name end... actually the name. Value shape validated like the Python
/// regex (non-matching rows are skipped).
fn parse_constexpr_row(s: &[char], i: usize) -> Option<(String, usize)> {
    let mut j = lit(&s, i, "constexpr")?;
    j = skip_ws(&s, j);
    j = lit(&s, j, "std::ptrdiff_t")?;
    j = skip_ws(&s, j);
    let (name, k) = parse_ident(&s, j)?;
    j = skip_ws(&s, k);
    j = lit(&s, j, "=")?;
    j = skip_ws(&s, j);
    if j + 1 < s.len() && s[j] == '0' && (s[j + 1] == 'x' || s[j + 1] == 'X') {
        j += 2;
        let start = j;
        while j < s.len() && s[j].is_ascii_hexdigit() {
            j += 1;
        }
        if j == start {
            return None;
        }
    } else {
        if j < s.len() && s[j] == '-' {
            j += 1;
        }
        let start = j;
        while j < s.len() && s[j].is_ascii_digit() {
            j += 1;
        }
        if j == start {
            return None;
        }
    }
    j = skip_ws(&s, j);
    j = lit(&s, j, ";")?;
    Some((name, j))
}

/// Mirror of `_parse_d2d_nested_symbols`: `[(sanitized_ns, [sanitized]])`.
/// Outer scope is greedy to the last `}` with only trailing whitespace
/// (like `(.*)\}\s*$`); inner blocks are non-greedy to the first `}`.
pub fn parse_nested_symbols(text: &str, outer_ns: &str) -> Vec<(String, Vec<String>)> {
    let s: Vec<char> = text.chars().collect();
    let mut scope = text;
    // Find `namespace <outer> {`.
    let mut i = 0usize;
    let mut found = None;
    while i < s.len() {
        if lit(&s, i, "namespace").is_some() {
            let mut j = skip_ws(&s, i + "namespace".len());
            if let Some((ident, k)) = parse_ident(&s, j) {
                if ident == outer_ns {
                    j = skip_ws(&s, k);
                    if let Some(o) = lit(&s, j, "{") {
                        found = Some(o);
                        break;
                    }
                }
            }
        }
        i += 1;
    }
    if let Some(open) = found {
        // Greedy close: last `}` with only whitespace after it.
        let mut close = None;
        let mut j = s.len();
        while j > open {
            j -= 1;
            if s[j] == '}' {
                if s[j + 1..].iter().all(|c| is_ws(*c)) {
                    close = Some(j);
                    break;
                }
            }
        }
        if let Some(c) = close {
            scope = &text[open..c];
        }
    }
    let b: Vec<char> = scope.chars().collect();
    let mut out = Vec::new();
    let mut i = 0usize;
    while i < b.len() {
        if lit(&b, i, "namespace").is_some() {
            let j = skip_ws(&b, i + "namespace".len());
            if let Some((sub, k)) = parse_ident(&b, j) {
                let m = skip_ws(&b, k);
                if let Some(o) = lit(&b, m, "{") {
                    // Non-greedy: first `}` closes the block.
                    if let Some(rel) = b[o..].iter().position(|c| *c == '}') {
                        let body: String = b[o..o + rel].iter().collect();
                        let bc: Vec<char> = body.chars().collect();
                        let mut names = Vec::new();
                        let mut q = 0usize;
                        while q < bc.len() {
                            if let Some((name, n)) = parse_constexpr_row(&bc, q) {
                                names.push(crate::ident::sanitize_ident(&name));
                                q = n;
                            } else {
                                q += 1;
                            }
                        }
                        out.push((crate::ident::sanitize_ident(&sub), names));
                        i = o + rel + 1;
                        continue;
                    }
                }
            }
        }
        i += 1;
    }
    out
}

/// Mirror of the buttons scan: every matching constexpr name, sanitized.
pub fn parse_buttons(text: &str) -> Vec<String> {
    let s: Vec<char> = text.chars().collect();
    let mut out = Vec::new();
    let mut i = 0usize;
    while i < s.len() {
        if let Some((name, j)) = parse_constexpr_row(&s, i) {
            out.push(crate::ident::sanitize_ident(&name));
            i = j;
        } else {
            i += 1;
        }
    }
    out
}

/// Mirror of `_read_prev_enum_rows`: verbatim member rows (blank and `//`
/// lines dropped), empty when the header is absent/unparsable.
pub fn read_prev_enum_rows(header_path: Option<&str>, enum_name: &str) -> Vec<String> {
    let path = match header_path {
        Some(p) => p,
        None => return Vec::new(),
    };
    let bytes = match std::fs::read(path) {
        Ok(b) => b,
        Err(_) => return Vec::new(),
    };
    let text = crate::vpk::decode_ignore(&bytes);
    let marker = format!("enum class {enum_name}");
    let pos = match text.find(&marker) {
        Some(p) => p + marker.len(),
        None => return Vec::new(),
    };
    let rest = &text[pos..];
    // `\s*:\s*uint32_t\s*\{` then non-greedy body to the first `};`.
    let mut k = 0usize;
    let rc: Vec<char> = rest.chars().collect();
    k = skip_ws(&rc, k);
    k = match lit(&rc, k, ":") {
        Some(n) => n,
        None => return Vec::new(),
    };
    k = skip_ws(&rc, k);
    k = match lit(&rc, k, "uint32_t") {
        Some(n) => n,
        None => return Vec::new(),
    };
    k = skip_ws(&rc, k);
    let open = match lit(&rc, k, "{") {
        Some(n) => n,
        None => return Vec::new(),
    };
    let body = &rest[open..];
    let end = match body.find("};") {
        Some(e) => e,
        None => return Vec::new(),
    };
    body[..end]
        .lines()
        .filter(|l| {
            let t = l.trim();
            !t.is_empty() && !t.starts_with("//")
        })
        .map(|l| l.to_string())
        .collect()
}

/// Hash input for engine rows: `NS::member`.
/// Byte-exact `engine_interfaces.gen.hpp` (descriptors only; the empty-input
/// warn+skip path is the caller's decision).
pub fn render_engine_interfaces(
    interfaces: &[(String, Vec<String>)],
    offsets: &[(String, Vec<String>)],
    buttons: &[String],
) -> String {
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        "// Auto-generated by tools/gen/gen_domain_sdk.py — zero hardcoded RVAs/offsets (hash-based descriptors)".to_string(),
        String::new(),
        "#include \"dota/generated/domain_ids.gen.hpp\"".to_string(),
        "#include <cstdint>".to_string(),
        String::new(),
        "namespace dota::engine {".to_string(),
        String::new(),
        "template <InterfaceId Id, uint32_t ModuleHash, uint32_t VersionHash>".to_string(),
        "struct InterfaceDescriptor {".to_string(),
        "    static constexpr InterfaceId kId = Id;".to_string(),
        "    static constexpr uint32_t kModuleHash = ModuleHash;".to_string(),
        "    static constexpr uint32_t kVersionHash = VersionHash;".to_string(),
        "};".to_string(),
        String::new(),
        "template <EngineGlobalId Id, uint32_t ModuleHash, uint32_t SymbolHash>".to_string(),
        "struct GlobalDescriptor {".to_string(),
        "    static constexpr EngineGlobalId kId = Id;".to_string(),
        "    static constexpr uint32_t kModuleHash = ModuleHash;".to_string(),
        "    static constexpr uint32_t kSymbolHash = SymbolHash;".to_string(),
        "};".to_string(),
        String::new(),
        "template <InButtonId Id>".to_string(),
        "struct ButtonDescriptor {".to_string(),
        "    static constexpr InButtonId kId = Id;".to_string(),
        "};".to_string(),
        String::new(),
    ];
    let mut emit_group = |wrap_ns: &str,
                          enum_cls: &str,
                          desc_tpl: &str,
                          groups: &[(String, Vec<String>)],
                          lines: &mut Vec<String>| {
        lines.push(format!("namespace {wrap_ns} {{"));
        for (sub_ns, names) in groups {
            let mod_dll = match sub_ns.strip_suffix("_dll") {
                Some(s) => format!("{s}.dll"),
                None => sub_ns.clone(),
            };
            let mod_h = crate::fnv1a_32(&mod_dll);
            lines.push(format!("    namespace {sub_ns} {{"));
            for k in names {
                let sym_h = crate::fnv1a_32(k);
                lines.push(format!(
                    "        using {k} = {desc_tpl}<{enum_cls}::{sub_ns}_{k}, 0x{mod_h:08X}u, 0x{sym_h:08X}u>;"
                ));
            }
            lines.push(format!("    }} // namespace {sub_ns}"));
        }
        lines.push(format!("}} // namespace {wrap_ns}"));
        lines.push(String::new());
    };
    emit_group(
        "interfaces",
        "InterfaceId",
        "InterfaceDescriptor",
        interfaces,
        &mut lines,
    );
    emit_group(
        "offsets",
        "EngineGlobalId",
        "GlobalDescriptor",
        offsets,
        &mut lines,
    );
    if !buttons.is_empty() {
        lines.push("namespace buttons {".to_string());
        for k in buttons {
            lines.push(format!(
                "    using {k} = ButtonDescriptor<InButtonId::{k}>;"
            ));
        }
        lines.push("} // namespace buttons".to_string());
        lines.push(String::new());
    }
    lines.extend(["} // namespace dota::engine".to_string(), "".to_string()]);
    lines.join("\n")
}

pub fn engine_hash(ns: &str, member: &str) -> u32 {
    crate::fnv1a_32(&format!("{ns}::{member}"))
}

/// (member, hash) rows for namespace-grouped symbols; hash over `NS::k`.
fn ns_rows(groups: &[(String, Vec<String>)]) -> Vec<(String, u32)> {
    let mut rows = Vec::new();
    let mut seen: HashSet<String> = HashSet::new();
    for (ns, names) in groups {
        for k in names {
            let member = format!("{ns}_{k}");
            if seen.contains(&member.to_lowercase()) {
                continue;
            }
            seen.insert(member.to_lowercase());
            rows.push((member, engine_hash(ns, k)));
        }
    }
    rows
}

/// (member, hash) rows for buttons; hash over the name itself.
fn btn_rows(buttons: &[String]) -> Vec<(String, u32)> {
    let mut rows = Vec::new();
    let mut seen: HashSet<String> = HashSet::new();
    for k in buttons {
        if seen.contains(&k.to_lowercase()) {
            continue;
        }
        seen.insert(k.to_lowercase());
        rows.push((k.clone(), crate::fnv1a_32(k)));
    }
    rows
}

fn emit_one(
    out: &mut String,
    count: &mut usize,
    enum_name: &str,
    rows: &[(String, u32)],
    prev_rows: &[String],
    is_first: bool,
) {
    if is_first {
        out.push_str("};\n\n");
    } else {
        out.push_str("\n\n");
    }
    out.push_str(&format!("enum class {enum_name} : uint32_t {{"));
    if rows.is_empty() && !prev_rows.is_empty() {
        eprintln!(
            "WARN: no dota2dumped input; keeping {} {enum_name} members from the previous header",
            prev_rows.len()
        );
    }
    if !rows.is_empty() {
        for (member, hash) in rows {
            out.push_str(&format!("\n    {member} = 0x{hash:08X}u,"));
            *count += 1;
        }
    } else {
        for row in prev_rows {
            out.push_str("\n");
            out.push_str(row);
            *count += 1;
        }
    }
    out.push_str("\n};");
}

/// Byte-exact InterfaceId + EngineGlobalId + InButtonId block.
pub fn emit_engine_ids(
    interfaces: &[(String, Vec<String>)],
    offsets: &[(String, Vec<String>)],
    buttons: &[String],
    prev_header: Option<&str>,
) -> (String, usize) {
    let mut out = String::new();
    let mut count = 0usize;
    emit_one(
        &mut out,
        &mut count,
        "InterfaceId",
        &ns_rows(interfaces),
        &read_prev_enum_rows(prev_header, "InterfaceId"),
        true,
    );
    emit_one(
        &mut out,
        &mut count,
        "EngineGlobalId",
        &ns_rows(offsets),
        &read_prev_enum_rows(prev_header, "EngineGlobalId"),
        false,
    );
    emit_one(
        &mut out,
        &mut count,
        "InButtonId",
        &btn_rows(buttons),
        &read_prev_enum_rows(prev_header, "InButtonId"),
        false,
    );
    (out, count)
}

#[cfg(test)]
mod tests {
    use super::*;

    const SAMPLE: &str = r#"namespace interfaces {
namespace Engine {
constexpr std::ptrdiff_t Version = 0x1;
constexpr std::ptrdiff_t Build = 42;
constexpr std::ptrdiff_t SkipMe = SOME_CONST;
}
namespace Client {
constexpr std::ptrdiff_t Flags = -7;
}
}
"#;

    #[test]
    fn nested_symbols_mirror_python() {
        let got = parse_nested_symbols(SAMPLE, "interfaces");
        assert_eq!(
            got,
            vec![
                (
                    "Engine".to_string(),
                    vec!["Version".to_string(), "Build".to_string()]
                ),
                ("Client".to_string(), vec!["Flags".to_string()]),
            ]
        );
        // Missing outer namespace falls back to the whole text.
        assert_eq!(
            parse_nested_symbols("constexpr std::ptrdiff_t A = 1;", "nope"),
            vec![]
        );
        assert_eq!(
            parse_buttons("constexpr std::ptrdiff_t B = 0x2;"),
            vec!["B".to_string()]
        );
    }

    #[test]
    fn prev_rows_keep_verbatim_lines() {
        let dir = std::env::temp_dir();
        let fp = dir.join("engine_prev_probe.hpp");
        std::fs::write(
            &fp,
            "enum class InterfaceId : uint32_t {\n    A_B = 0x12345678u,\n\n    // comment\n    C_D = 0x9ABCDEF0u,\n};\n",
        )
        .unwrap();
        let rows = read_prev_enum_rows(fp.to_str(), "InterfaceId");
        assert_eq!(
            rows,
            vec!["    A_B = 0x12345678u,", "    C_D = 0x9ABCDEF0u,"]
        );
        let _ = std::fs::remove_file(&fp);
    }
}
