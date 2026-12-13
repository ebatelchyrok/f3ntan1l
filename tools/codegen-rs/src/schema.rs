//! Schema pipeline port: `write_schema_enums` + `write_schema_fields_header`
//! and its sub-emitters (script/blob surfaces, arrays, blobs, strings).
//!
//! Discovery inputs mirror production: the schema dump (or its
//! `internal-sdk` subdir) plus `third_party/internal-sdk` for the enum
//! registry; curated mechanics live in CUE `schemaTables`.

use crate::ident;
use std::collections::{HashMap, HashSet};

#[derive(Debug, serde::Deserialize)]
pub struct WireSize {
    pub elem: String,
    pub stride: i64,
}

#[derive(Debug, serde::Deserialize)]
pub struct CppSize {
    #[serde(rename = "type")]
    pub type_: String,
    pub size: i64,
}

#[derive(Debug, serde::Deserialize)]
#[serde(rename_all = "camelCase")]
pub struct SchemaTables {
    pub field_cpp_types: Vec<crate::classes::SchemaTypeMap>,
    pub blob_cpp_type_by_size: Vec<crate::classes::BlobType>,
    pub field_array_element_types: Vec<crate::classes::SchemaTypeMap>,
    pub field_array_wire_sizes: Vec<WireSize>,
    pub canonical_cpp_sizes: Vec<CppSize>,
    pub schema_scalar_alias_types: Vec<crate::classes::SchemaTypeMap>,
    pub string_comment_kinds: Vec<crate::classes::SchemaTypeMap>,
    pub schema_enum_deny_exact: Vec<String>,
    pub schema_enum_deny_prefixes: Vec<String>,
    pub core_schema_struct_stems: Vec<String>,
}

/// One parsed enum: (sanitized name, underlying, [(member, value)]).
pub type SchemaEnum = (String, String, Vec<(String, i64)>);

fn sanitize_schema_enum_name(name: &str, win_macros: &HashSet<String>) -> String {
    let mut out = name.replace("::", "_");
    out = out
        .chars()
        .map(|c| {
            if c.is_ascii_alphanumeric() || c == '_' {
                c
            } else {
                '_'
            }
        })
        .collect();
    if out.starts_with(|c: char| c.is_ascii_digit()) {
        out = format!("_{out}");
    }
    if win_macros.contains(&out) {
        out.push('_');
    }
    out
}

/// Parse one `_enums.hpp`: `enum [class] Name : underlying { ... };`.
/// Member lines carry `Name = value` (hex/dec/negative) or nothing
/// (C++ implicit increment, first defaults to 0).
fn parse_schema_enums_file(text: &str) -> Vec<(String, String, Vec<(String, i64)>)> {
    let mut out = Vec::new();
    let mut i = 0usize;
    let b = text.as_bytes();
    while i < b.len() {
        let rest = &text[i..];
        let (rel, raw_name, underlying, body) = match find_enum_head(rest) {
            Some(v) => v,
            None => break,
        };
        let mut members: Vec<(String, i64)> = Vec::new();
        let mut cur: i64 = -1;
        let mut seen: HashSet<String> = HashSet::new();
        for mut line in body.split('\n') {
            if let Some(c) = line.find("//") {
                line = &line[..c];
            }
            let line = line.trim().trim_end_matches(',').trim();
            if line.is_empty() {
                continue;
            }
            let (mname, mval) = match parse_member_line(line) {
                Some(v) => v,
                None => continue,
            };
            if !seen.insert(mname.clone()) {
                continue;
            }
            if let Some(v) = mval {
                cur = v;
            } else {
                cur += 1;
            }
            members.push((mname, cur));
        }
        out.push((raw_name, underlying, members));
        i += rel;
    }
    out
}

/// Match `enum [class] Name : underlying {` at the start of `rest`;
/// returns (bytes consumed through matching `};`, name, underlying, body).
fn find_enum_head(rest: &str) -> Option<(usize, String, String, String)> {
    let mut i = 0usize;
    let b = rest.as_bytes();
    let is_word = |c: u8| c.is_ascii_alphanumeric() || c == b'_';
    loop {
        let p = rest[i..].find("enum")?;
        let mut s = i + p;
        if s > 0 && is_word(b[s - 1]) {
            i = s + 4;
            continue;
        }
        let after = s + 4;
        if after < b.len() && is_word(b[after]) {
            i = s + 4;
            continue;
        }
        s = after;
        while s < b.len() && (b[s] == b' ' || b[s] == b'\t' || b[s] == b'\n' || b[s] == b'\r') {
            s += 1;
        }
        if rest[s..].starts_with("class") {
            let e = s + 5;
            if e >= b.len() || !is_word(b[e]) {
                s = e;
                while s < b.len()
                    && (b[s] == b' ' || b[s] == b'\t' || b[s] == b'\n' || b[s] == b'\r')
                {
                    s += 1;
                }
            }
        }
        let ns = s;
        while s < b.len() && (is_word(b[s]) || b[s] == b':') {
            s += 1;
        }
        let name = rest[ns..s].to_string();
        if name.is_empty() || name.contains("::") && name.starts_with(':') {
            i = after;
            continue;
        }
        while s < b.len() && (b[s] == b' ' || b[s] == b'\t' || b[s] == b'\n' || b[s] == b'\r') {
            s += 1;
        }
        if s >= b.len() || b[s] != b':' {
            i = after;
            continue;
        }
        s += 1;
        while s < b.len() && (b[s] == b' ' || b[s] == b'\t' || b[s] == b'\n' || b[s] == b'\r') {
            s += 1;
        }
        let us = s;
        while s < b.len() && (b[s].is_ascii_alphanumeric() || b[s] == b'_') {
            s += 1;
        }
        let underlying = rest[us..s].to_string();
        if underlying.is_empty() {
            i = after;
            continue;
        }
        while s < b.len() && (b[s] == b' ' || b[s] == b'\t' || b[s] == b'\n' || b[s] == b'\r') {
            s += 1;
        }
        if s >= b.len() || b[s] != b'{' {
            i = after;
            continue;
        }
        let body_start = s + 1;
        let mut depth = 1i32;
        let mut j = body_start;
        while j < b.len() {
            if b[j] == b'{' {
                depth += 1;
            } else if b[j] == b'}' {
                depth -= 1;
                if depth == 0 {
                    break;
                }
            }
            j += 1;
        }
        if j >= b.len() {
            return None;
        }
        let body = rest[body_start..j].to_string();
        let mut k = j + 1;
        while k < b.len() && (b[k] == b' ' || b[k] == b'\t' || b[k] == b'\n' || b[k] == b'\r') {
            k += 1;
        }
        if k >= b.len() || b[k] != b';' {
            i = after;
            continue;
        }
        return Some((k + 1, name, underlying, body));
    }
}

fn parse_int_c(s: &str) -> Option<i64> {
    let s = s.trim();
    let neg = s.starts_with('-');
    let s = if neg { &s[1..] } else { s };
    let v = if s.starts_with("0x") || s.starts_with("0X") {
        i64::from_str_radix(s.trim_start_matches("0x").trim_start_matches("0X"), 16).ok()?
    } else {
        s.parse::<i64>().ok()?
    };
    Some(if neg { -v } else { v })
}

fn parse_member_line(line: &str) -> Option<(String, Option<i64>)> {
    let line = line.trim();
    if line.is_empty() {
        return None;
    }
    let (head, tail) = match line.find('=') {
        Some(p) => (line[..p].trim(), Some(line[p + 1..].trim())),
        None => (line, None),
    };
    if head.is_empty()
        || !head
            .chars()
            .next()
            .map(|c| c.is_ascii_alphabetic() || c == '_')
            .unwrap_or(false)
        || !head.chars().all(|c| c.is_ascii_alphanumeric() || c == '_')
    {
        return None;
    }
    let val = match tail {
        Some(v) => Some(parse_int_c(v)?),
        None => None,
    };
    Some((head.to_string(), val))
}

/// Normalized emission width for one enum.
fn schema_enum_width(members: &[(String, i64)], original: &str) -> String {
    if members.is_empty() {
        return "uint32_t".to_string();
    }
    let vals: Vec<i64> = members.iter().map(|(_, v)| *v).collect();
    let min = vals.iter().min().cloned().unwrap_or(0);
    let max = vals.iter().max().cloned().unwrap_or(0);
    if min < 0 {
        if min >= -(2i64.pow(31)) {
            return "int32_t".to_string();
        }
        return original.to_string();
    }
    if max <= 0xFFFFFFFF {
        return "uint32_t".to_string();
    }
    original.to_string()
}

/// Normalized lookup variants for FieldId -> enum binding.
fn schema_enum_norm_variants(name: &str) -> Vec<String> {
    let raw = name.replace("::", "_").to_lowercase();
    let base: String = raw.chars().filter(|c| c.is_ascii_alphanumeric()).collect();
    let mut out = vec![base.clone()];
    if raw.ends_with("_t") && base.ends_with('t') {
        out.push(base[..base.len() - 1].to_string());
    }
    if base.starts_with('e') && base.len() > 2 {
        out.push(base[1..].to_string());
        if raw.ends_with("_t") && base.ends_with('t') {
            out.push(base[1..base.len() - 1].to_string());
        }
    }
    out
}

/// module -> [(emit_name, width, members)] over
/// `third_party/internal-sdk/*/_enums.hpp`, with deny lists applied.
pub fn parse_all_schema_enums(
    repo_root: &str,
    tables: &SchemaTables,
    win_macros: &HashSet<String>,
) -> HashMap<String, Vec<SchemaEnum>> {
    let mut modules: HashMap<String, Vec<SchemaEnum>> = HashMap::new();
    let deny_exact: HashSet<&str> = tables
        .schema_enum_deny_exact
        .iter()
        .map(|s| s.as_str())
        .collect();
    let deny_prefix: Vec<&str> = tables
        .schema_enum_deny_prefixes
        .iter()
        .map(|s| s.as_str())
        .collect();
    let mut fps: Vec<String> = Vec::new();
    if let Ok(dir) = std::fs::read_dir(format!("{repo_root}/third_party/internal-sdk")) {
        for e in dir.flatten() {
            let p = e.path();
            if p.is_dir() {
                let cand = p.join("_enums.hpp");
                if cand.is_file() {
                    fps.push(cand.to_string_lossy().replace('\\', "/"));
                }
            }
        }
    }
    fps.sort();
    for fp in fps {
        let mod_name = {
            let p = std::path::Path::new(&fp);
            let parent = p.parent().and_then(|x| x.file_name()).unwrap_or_default();
            ident::sanitize_ident(&parent.to_string_lossy())
        };
        let text = match std::fs::read(&fp) {
            Ok(b) => crate::vpk::decode_ignore(&b),
            Err(_) => continue,
        };
        for (raw_name, underlying, members) in parse_schema_enums_file(&text) {
            let name = sanitize_schema_enum_name(&raw_name, win_macros);
            if members.is_empty() || deny_exact.contains(name.as_str()) {
                continue;
            }
            if deny_prefix.iter().any(|p| name.starts_with(p)) {
                continue;
            }
            modules
                .entry(mod_name.clone())
                .or_default()
                .push((name, underlying, members));
        }
    }
    modules
}

pub struct SchemaEnumsOut {
    pub files: Vec<(String, String)>,
    pub index: HashMap<String, (String, String)>,
    pub widths: HashMap<String, String>,
    pub suggested: String,
    pub emitted: usize,
    pub fqns: Vec<String>,
}

/// Byte-exact `schema_enums*.gen.hpp` + umbrella + suggested aliases.
pub fn render_schema_enums(
    banner: &str,
    modules: &HashMap<String, Vec<SchemaEnum>>,
) -> SchemaEnumsOut {
    let client: HashMap<&str, (&String, &Vec<(String, i64)>)> = modules
        .get("client")
        .map(|v| v.iter().map(|(n, u, m)| (n.as_str(), (u, m))).collect())
        .unwrap_or_default();
    let server: HashMap<&str, (&String, &Vec<(String, i64)>)> = modules
        .get("server")
        .map(|v| v.iter().map(|(n, u, m)| (n.as_str(), (u, m))).collect())
        .unwrap_or_default();
    let mut shared: HashMap<String, (String, Vec<(String, i64)>)> = HashMap::new();
    {
        let mut names: Vec<&str> = client
            .keys()
            .filter(|k| server.contains_key(**k))
            .cloned()
            .collect();
        names.sort();
        for name in names {
            let (cu, cm) = client[name];
            let (_, sm) = server[name];
            if cm == sm {
                shared.insert(name.to_string(), (cu.clone(), cm.clone()));
            }
        }
    }
    let mut per_module: HashMap<String, Vec<SchemaEnum>> = HashMap::new();
    {
        let mut mods: Vec<&String> = modules.keys().collect();
        mods.sort();
        for m in mods {
            for (name, underlying, members) in &modules[m] {
                if m == "client" && shared.contains_key(name) {
                    continue;
                }
                if m == "server" && shared.contains_key(name) {
                    continue;
                }
                let mut emit_name = name.clone();
                if (m == "client" || m == "server")
                    && client.contains_key(name.as_str())
                    && server.contains_key(name.as_str())
                {
                    emit_name =
                        format!("{name}_{}", if m == "client" { "Client" } else { "Server" });
                }
                let width = schema_enum_width(members, underlying);
                per_module
                    .entry(m.clone())
                    .or_default()
                    .push((emit_name, width, members.clone()));
            }
        }
    }
    {
        let mut names: Vec<String> = shared.keys().cloned().collect();
        names.sort();
        for name in names {
            let (underlying, members) = shared[&name].clone();
            per_module.entry("shared".to_string()).or_default().push((
                name,
                schema_enum_width(&members, &underlying),
                members,
            ));
        }
    }
    // Fail loudly on same-namespace collisions (mirrors the assert).
    for (m, enums) in &per_module {
        let mut seen: HashSet<&str> = HashSet::new();
        for (emit_name, _, _) in enums {
            if !seen.insert(emit_name.as_str()) {
                panic!("duplicate schema enum {m}::{emit_name}");
            }
        }
    }

    let mut files: Vec<(String, String)> = Vec::new();
    let mut umbrella = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Domain-useful engine schema enums.".to_string(),
        "// No automatic `using` into dota::Enum: curate aliases by hand in".to_string(),
        "// sdk/include/dota/enum_aliases.hpp (see tools/schema_enum_aliases.suggested.txt)."
            .to_string(),
        String::new(),
    ];
    let mut mods: Vec<&String> = per_module.keys().collect();
    mods.sort();
    let mut emitted = 0usize;
    for m in mods {
        let enums = &per_module[m];
        let mut lines = vec![
            "#pragma once".to_string(),
            String::new(),
            banner.to_string(),
            format!("// Schema enums ({m})."),
            String::new(),
            "#include <cstdint>".to_string(),
            String::new(),
            format!("namespace dota::schema_enum::{m} {{"),
            String::new(),
        ];
        let mut sorted_enums = enums.clone();
        sorted_enums.sort();
        for (emit_name, width, members) in &sorted_enums {
            lines.push(format!("enum class {emit_name} : {width} {{"));
            for (mname, mval) in members {
                lines.push(format!("    {mname} = {mval},"));
            }
            lines.push("};".to_string());
            lines.push(format!(
                "inline constexpr size_t k{emit_name}MemberCount = {len};",
                len = members.len()
            ));
            lines.push(format!(
                "static_assert(sizeof({emit_name}) == sizeof({width}), \"{emit_name} width\");"
            ));
            lines.push(String::new());
            emitted += 1;
        }
        lines.push(format!("}} // namespace dota::schema_enum::{m}"));
        lines.push(String::new());
        files.push((format!("schema_enums_{m}.gen.hpp"), lines.join("\n")));
        umbrella.push(format!(
            "#include \"dota/generated/schema_enums_{m}.gen.hpp\""
        ));
    }
    umbrella.push(String::new());
    umbrella.push(String::new());
    files.push(("schema_enums.gen.hpp".to_string(), umbrella.join("\n")));

    let mut ordered_fqns: Vec<(String, String, String)> = Vec::new();
    {
        let mut mods: Vec<String> = ["server", "client", "shared"]
            .iter()
            .map(|s| s.to_string())
            .collect();
        let mut rest: Vec<String> = per_module
            .keys()
            .filter(|m| *m != "server" && *m != "client" && *m != "shared")
            .cloned()
            .collect();
        rest.sort();
        mods.extend(rest);
        for m in mods {
            if let Some(enums) = per_module.get(&m) {
                let mut sorted_enums = enums.clone();
                sorted_enums.sort();
                for (emit_name, width, _) in &sorted_enums {
                    ordered_fqns.push((m.clone(), emit_name.clone(), width.clone()));
                }
            }
        }
    }
    let mut index: HashMap<String, (String, String)> = HashMap::new();
    let mut widths: HashMap<String, String> = HashMap::new();
    for (m, emit_name, width) in &ordered_fqns {
        let fqn = format!("dota::schema_enum::{m}::{emit_name}");
        widths.entry(fqn.clone()).or_insert_with(|| width.clone());
        for variant in schema_enum_norm_variants(emit_name) {
            index
                .entry(variant)
                .or_insert_with(|| (fqn.clone(), width.clone()));
        }
    }

    let mut alias_lines = vec![
        "# Suggested dota::Enum aliases for manual curation into".to_string(),
        "# sdk/include/dota/enum_aliases.hpp. This file is NEVER included".to_string(),
        "# by codegen output; promote a line only after human review.".to_string(),
        "# Format: <FQN>  # <reason>".to_string(),
        String::new(),
    ];
    let mut fqns: Vec<String> = Vec::new();
    for m in per_module
        .keys()
        .collect::<Vec<_>>()
        .into_iter()
        .collect::<Vec<_>>()
    {
        let _ = m;
    }
    {
        let mut mods: Vec<&String> = per_module.keys().collect();
        mods.sort();
        for m in mods {
            let mut enums = per_module[m].clone();
            enums.sort();
            for (emit_name, width, members) in &enums {
                let fqn = format!("dota::schema_enum::{m}::{emit_name}");
                fqns.push(fqn.clone());
                let reason = if m == "server" || m == "client" || m == "shared" {
                    format!("gameplay schema enum, {} members", members.len())
                } else {
                    format!("{m} module enum, {} members", members.len())
                };
                let _ = width;
                alias_lines.push(format!("{fqn}  # {reason}"));
            }
        }
    }
    fqns.sort();
    alias_lines.push(String::new());
    SchemaEnumsOut {
        files,
        index,
        widths,
        suggested: alias_lines.join("\n"),
        emitted,
        fqns,
    }
}

// ---------------------------------------------------------------------------
// Schema fields registry.
// ---------------------------------------------------------------------------

fn is_word_byte(c: u8) -> bool {
    c.is_ascii_alphanumeric() || c == b'_'
}

/// `FIELD` with an explicit continuation: plain (next char is not a word
/// char) or one of the suffixed macros. Returns (pos, suffix).
fn find_field_token(text: &str, from: usize) -> Option<(usize, &'static str)> {
    let b = text.as_bytes();
    let mut i = from;
    while i + 5 <= b.len() {
        if &b[i..i + 5] == b"FIELD" && (i == 0 || !is_word_byte(b[i - 1])) {
            let rest = &b[i + 5..];
            let suffix = if rest.starts_with(b"_PTR") {
                "_PTR"
            } else if rest.starts_with(b"_BLOB") {
                "_BLOB"
            } else if rest.starts_with(b"_ARRAY") {
                "_ARRAY"
            } else if rest.is_empty() || !is_word_byte(rest[0]) {
                ""
            } else {
                i += 1;
                continue;
            };
            return Some((i, suffix));
        }
        i += 1;
    }
    None
}

fn find_token(text: &str, token: &str, from: usize) -> Option<usize> {
    let b = text.as_bytes();
    let t = token.as_bytes();
    let mut i = from;
    while i + t.len() <= b.len() {
        if &b[i..i + t.len()] == t
            && (i == 0 || !is_word_byte(b[i - 1]))
            && (i + t.len() >= b.len() || !is_word_byte(b[i + t.len()]))
        {
            return Some(i);
        }
        i += 1;
    }
    None
}

/// Parse `(...)` starting at `open` (index of `(`); returns (inner, index past `)`).
fn parse_parens(text: &str, open: usize) -> Option<(String, usize)> {
    let b = text.as_bytes();
    if b.get(open) != Some(&b'(') {
        return None;
    }
    let mut depth = 0i32;
    let mut j = open;
    let mut in_str: Option<u8> = None;
    while j < b.len() {
        let c = b[j];
        if let Some(q) = in_str {
            if c == b'\\' {
                j += 2;
                continue;
            }
            if c == q {
                in_str = None;
            }
        } else if c == b'"' || c == b'\'' {
            in_str = Some(c);
        } else if c == b'(' {
            depth += 1;
        } else if c == b')' {
            depth -= 1;
            if depth == 0 {
                return Some((text[open + 1..j].to_string(), j + 1));
            }
        }
        j += 1;
    }
    None
}

fn split_top_level(s: &str) -> Vec<String> {
    let mut parts = Vec::new();
    let mut depth = 0i32;
    let mut cur = String::new();
    let mut in_str: Option<char> = None;
    let mut it = s.chars().peekable();
    while let Some(c) = it.next() {
        if let Some(q) = in_str {
            cur.push(c);
            if c == '\\' {
                if let Some(n) = it.next() {
                    cur.push(n);
                }
            } else if c == q {
                in_str = None;
            }
            continue;
        }
        match c {
            '"' | '\'' => {
                in_str = Some(c);
                cur.push(c);
            }
            '(' | '<' => {
                depth += 1;
                cur.push(c);
            }
            ')' | '>' => {
                depth -= 1;
                cur.push(c);
            }
            ',' if depth == 0 => {
                parts.push(cur.trim().to_string());
                cur = String::new();
            }
            _ => cur.push(c),
        }
    }
    parts.push(cur.trim().to_string());
    parts
}

fn is_ident(s: &str) -> bool {
    let mut ch = s.chars();
    match ch.next() {
        Some(c) if c.is_ascii_alphabetic() || c == '_' => {}
        _ => return false,
    }
    s.chars().all(|c| c.is_ascii_alphanumeric() || c == '_')
}

fn comment_head(comment: &str) -> String {
    let cut = comment
        .find(|c: char| c.is_whitespace() || c == '(' || c == '<')
        .unwrap_or(comment.len());
    comment[..cut].trim_end_matches('*').to_string()
}

fn cpp_scalar_norm(s: &str) -> String {
    let mut t = s.to_lowercase();
    if let Some(stripped) = t.strip_suffix("_t") {
        t = stripped.to_string();
    }
    while t.ends_with(|c: char| c.is_ascii_digit()) {
        t.pop();
    }
    t
}

fn looks_like_enum_alias(comment: &str, cpp_ty: &str) -> bool {
    if comment.is_empty() {
        return false;
    }
    let ok_first = comment
        .chars()
        .next()
        .map(|c| c.is_ascii_alphabetic() || c == '_')
        .unwrap_or(false);
    if !ok_first {
        return false;
    }
    let rest_ok = comment
        .chars()
        .all(|c| c.is_ascii_alphanumeric() || c == '_' || c == ':');
    if !rest_ok {
        return false;
    }
    if comment.contains("::") {
        let parts: Vec<&str> = comment.split("::").collect();
        if parts.len() != 2 || parts.iter().any(|p| p.is_empty()) {
            return false;
        }
    }
    if cpp_scalar_norm(comment) == cpp_scalar_norm(cpp_ty) {
        return false;
    }
    comment.ends_with("_t") || comment.ends_with("_T")
}

fn schema_struct_tier(path: &str, core_stems: &HashSet<String>) -> i32 {
    let normalized = path.replace('\\', "/");
    let parts: Vec<&str> = normalized.split('/').collect();
    let grandparent = if parts.len() >= 3 {
        parts[parts.len() - 3].to_lowercase()
    } else {
        String::new()
    };
    let stem = parts
        .last()
        .and_then(|f| f.strip_suffix(".hpp"))
        .unwrap_or("");
    if grandparent == "client" {
        if core_stems.contains(stem) {
            0
        } else {
            1
        }
    } else if grandparent == "server" {
        2
    } else {
        3
    }
}

/// SAM-136/K11: schema module owning a dump header: first path component
/// under the dump root (`<module>/structs/*.hpp` or the `client`/`server`
/// root files). Unknown layouts land in the shared shard (never lost).
fn schema_field_module(roots: &[String], path: &str) -> String {
    let normalized = path.replace('\\', "/");
    for root in roots {
        let r = root.replace('\\', "/");
        if let Some(rel) = normalized.strip_prefix(&format!("{r}/")) {
            return rel.split('/').next().unwrap_or("shared").to_string();
        }
    }
    "shared".to_string()
}

/// SAM-136/K11: shard owning a dump field: its single schema module, or
/// `shared` for multi-module and unattributed fields.
fn schema_field_shard(field_modules: &HashMap<String, HashSet<String>>, fname: &str) -> String {
    match field_modules.get(fname) {
        Some(mods) if mods.len() == 1 => mods
            .iter()
            .next()
            .cloned()
            .unwrap_or_else(|| "shared".to_string()),
        _ => "shared".to_string(),
    }
}

fn blob_kind(comment: &str, string_kinds: &HashMap<String, String>) -> String {
    // NOTE: membership in the kinds table, not its value: every string-ish
    // head maps to the coarse `String` blob kind (values are only used by
    // the strings header).
    let head = comment_head(comment);
    if head == "CUtlVector" || head == "CNetworkUtlVectorBase" {
        return "UtlVector".to_string();
    }
    if string_kinds.contains_key(&head) {
        return "String".to_string();
    }
    if head.starts_with("KeyValues") {
        return "KeyValues".to_string();
    }
    "Opaque".to_string()
}

/// `resolved` row: (ident, hash, cpp_ty, fname, fqn).
pub type ResolvedField = (String, u32, String, String, Option<String>);
/// array row: (ident, elem, count, hash, dump_bytes).
pub type ArrayRow = (String, String, i64, u32, i64);

/// Insertion-ordered counter: `most_common` mirrors Python
/// `Counter.most_common(1)` exactly (ties -> first seen in file order).
/// A plain HashMap iteration would be nondeterministic here.
#[derive(Default)]
struct OrderCounter {
    counts: HashMap<String, (i64, i64)>,
    next_seq: i64,
}

impl OrderCounter {
    fn add(&mut self, key: String) {
        if let Some(slot) = self.counts.get_mut(&key) {
            slot.0 += 1;
        } else {
            self.counts.insert(key, (1, self.next_seq));
            self.next_seq += 1;
        }
    }

    fn most_common(&self) -> Option<String> {
        let mut best: Option<(&String, i64, i64)> = None;
        for (k, (n, seq)) in &self.counts {
            let take = match best {
                None => true,
                Some((_, bn, bseq)) => (*n, -seq) > (bn, -bseq),
            };
            if take {
                best = Some((k, *n, *seq));
            }
        }
        best.map(|(k, _, _)| k.clone())
    }
}

/// Insertion-ordered int counter (dump widths, blob sizes).
#[derive(Default)]
struct OrderIntCounter {
    counts: HashMap<i64, (i64, i64)>,
    next_seq: i64,
}

impl OrderIntCounter {
    fn add(&mut self, key: i64) {
        if let Some(slot) = self.counts.get_mut(&key) {
            slot.0 += 1;
        } else {
            self.counts.insert(key, (1, self.next_seq));
            self.next_seq += 1;
        }
    }

    fn most_common(&self) -> Option<(i64, i64)> {
        let mut best: Option<(i64, i64, i64)> = None;
        for (k, (n, seq)) in &self.counts {
            let take = match best {
                None => true,
                Some((_, bn, bseq)) => (*n, -seq) > (bn, -bseq),
            };
            if take {
                best = Some((*k, *n, *seq));
            }
        }
        best.map(|(k, n, _)| (k, n))
    }

    fn is_empty(&self) -> bool {
        self.counts.is_empty()
    }

    fn len(&self) -> usize {
        self.counts.len()
    }

    fn max_by_count(&self) -> Option<i64> {
        self.most_common().map(|(k, _)| k)
    }
}

pub struct SchemaFieldsOut {
    pub files: Vec<(String, String)>,
    pub resolved: Vec<ResolvedField>,
    pub arrays: Vec<ArrayRow>,
    pub bound: HashMap<String, Vec<String>>,
    pub suggested_final: String,
}

/// Full fields discovery + render over dump + third_party roots.
pub fn render_schema_fields(
    banner: &str,
    dump_dir: Option<&str>,
    repo_root: &str,
    tables: &SchemaTables,
    class_prefixes: &[String],
    win_macros: &HashSet<String>,
    enum_index: &HashMap<String, (String, String)>,
    enum_widths: &HashMap<String, String>,
    suggested_input: &str,
) -> Result<SchemaFieldsOut, String> {
    let cpp_types: HashMap<&str, &str> = tables
        .field_cpp_types
        .iter()
        .map(|e| (e.from.as_str(), e.to.as_str()))
        .collect();
    let blob_sizes: HashMap<i64, &str> = tables
        .blob_cpp_type_by_size
        .iter()
        .map(|e| (e.size, e.type_.as_str()))
        .collect();
    let array_elems: HashMap<&str, &str> = tables
        .field_array_element_types
        .iter()
        .map(|e| (e.from.as_str(), e.to.as_str()))
        .collect();
    let wire: HashMap<&str, i64> = tables
        .field_array_wire_sizes
        .iter()
        .map(|e| (e.elem.as_str(), e.stride))
        .collect();
    let canon_sizes: HashMap<&str, i64> = tables
        .canonical_cpp_sizes
        .iter()
        .map(|e| (e.type_.as_str(), e.size))
        .collect();
    let scalar_alias: HashMap<&str, &str> = tables
        .schema_scalar_alias_types
        .iter()
        .map(|e| (e.from.as_str(), e.to.as_str()))
        .collect();
    let string_kinds: HashMap<String, String> = tables
        .string_comment_kinds
        .iter()
        .map(|e| (e.from.clone(), e.to.clone()))
        .collect();
    let core_stems: HashSet<String> = tables.core_schema_struct_stems.iter().cloned().collect();
    let handle_wire = *wire.get("Handle").unwrap_or(&4);

    let mut roots: Vec<String> = Vec::new();
    if let Some(d) = dump_dir {
        let cand = format!("{d}/internal-sdk");
        let base = if std::path::Path::new(&cand).exists() {
            cand
        } else {
            d.to_string()
        };
        if std::path::Path::new(&base).exists() {
            roots.push(base);
        }
    }
    let tp = format!("{repo_root}/third_party/internal-sdk");
    if std::path::Path::new(&tp).exists() && !roots.contains(&tp) {
        roots.push(tp);
    }

    // (tier, path) file order, sorted within each root like production
    // (struct files from every */structs dir, then client/*.hpp +
    // server/*.hpp root files).
    let mut ordered: Vec<(i32, String)> = Vec::new();
    for root in &roots {
        let mut struct_files: Vec<String> = Vec::new();
        if let Ok(subs) = std::fs::read_dir(root) {
            for s in subs.flatten() {
                let sp = s.path();
                if !sp.is_dir() {
                    continue;
                }
                let structs_dir = sp.join("structs");
                if !structs_dir.is_dir() {
                    continue;
                }
                if let Ok(inner) = std::fs::read_dir(&structs_dir) {
                    for f in inner.flatten() {
                        let fp = f.path();
                        if fp.is_file() && fp.extension().map(|x| x == "hpp").unwrap_or(false) {
                            struct_files.push(fp.to_string_lossy().replace('\\', "/"));
                        }
                    }
                }
            }
        }
        let mut root_files: Vec<String> = Vec::new();
        for sub in ["client", "server"] {
            let dir = format!("{root}/{sub}");
            if let Ok(entries) = std::fs::read_dir(&dir) {
                for e in entries.flatten() {
                    let p = e.path();
                    if p.is_file() && p.extension().map(|x| x == "hpp").unwrap_or(false) {
                        root_files.push(p.to_string_lossy().replace('\\', "/"));
                    }
                }
            }
        }
        let mut per_root: Vec<(i32, String)> = Vec::new();
        struct_files.sort();
        for f in struct_files {
            per_root.push((schema_struct_tier(&f, &core_stems), f));
        }
        root_files.sort();
        for f in root_files {
            per_root.push((schema_struct_tier(&f, &core_stems), f));
        }
        // struct_files and root_files are each sorted by (tier, path);
        // struct tiers (0-2) always precede root tier 3, matching the
        // concatenation order.
        per_root.sort();
        ordered.extend(per_root);
    }

    // Per-field accumulation.
    let mut candidates: HashMap<String, HashMap<(i32, String), i64>> = HashMap::new();
    let mut first_seen: HashMap<String, HashMap<String, i64>> = HashMap::new();
    let mut order_seq: i64 = 0;
    let mut comment_hints: HashMap<String, OrderCounter> = HashMap::new();
    let mut dump_sizes: HashMap<(String, String), OrderIntCounter> = HashMap::new();
    let mut blob_sizes_by_name: HashMap<String, OrderIntCounter> = HashMap::new();
    let mut blob_comments: HashMap<String, OrderCounter> = HashMap::new();
    let mut array_candidates: HashMap<String, HashMap<(i32, String, i64, i64), i64>> =
        HashMap::new();
    let mut array_first_seen: HashMap<String, i64> = HashMap::new();
    let mut array_seq: i64 = 0;
    // SAM-136/K11: schema module owning each dump field (dump dir name:
    // `<module>/structs/*.hpp` or the `client`/`server` root files). Drives
    // the per-module schema_fields shards; multi-module fields land in
    // the shared shard.
    let mut field_modules: HashMap<String, HashSet<String>> = HashMap::new();

    for (_, path) in &ordered {
        let tier = schema_struct_tier(path, &core_stems);
        let module = schema_field_module(&roots, path);
        let bytes = match std::fs::read(path) {
            Ok(b) => b,
            Err(_) => continue,
        };
        let txt = crate::vpk::decode_ignore(&bytes);
        let fname_disp = path.rsplit('/').next().unwrap_or(path);

        // Pass 1: CHandle[N] arrays (scalar FIELD + array comment).
        let mut handle_arrays: HashSet<String> = HashSet::new();
        {
            let mut pos = 0usize;
            while let Some((found, suffix)) = find_field_token(&txt, pos) {
                // Skip FIELD_BLOB / FIELD_ARRAY / FIELD_PTR here.
                if suffix != "" {
                    pos = found + 5;
                    continue;
                }
                let after = found + 5;
                let mut p = after;
                while p < txt.len() && txt.as_bytes()[p].is_ascii_whitespace() {
                    p += 1;
                }
                if txt[p..].starts_with('(') {
                    if let Some((inner, mut end)) = parse_parens(&txt, p) {
                        let args = split_top_level(&inner);
                        if args.len() == 2
                            && is_ident(args[0].trim())
                            && args[1].trim() == "CHandle"
                        {
                            while end < txt.len()
                                && (txt.as_bytes()[end] == b' ' || txt.as_bytes()[end] == b'\t')
                            {
                                end += 1;
                            }
                            if txt[end..].starts_with(';') {
                                end += 1;
                                let mut cend = end;
                                while cend < txt.len()
                                    && (txt.as_bytes()[cend] == b' '
                                        || txt.as_bytes()[cend] == b'\t')
                                {
                                    cend += 1;
                                }
                                let mut comment: Option<String> = None;
                                if txt[cend..].starts_with("//") {
                                    let eol = txt[cend..]
                                        .find('\n')
                                        .map(|i| cend + i)
                                        .unwrap_or(txt.len());
                                    comment = Some(txt[cend + 2..eol].trim().to_string());
                                }
                                let fname = args[0].trim().to_string();
                                field_modules
                                    .entry(fname.clone())
                                    .or_default()
                                    .insert(module.clone());
                                if let Some(shape) = comment
                                    .as_deref()
                                    .and_then(|c| crate::classes::comment_array_shape(Some(c)))
                                {
                                    let (count, dump_bytes) = shape;
                                    if count as i64 * handle_wire != dump_bytes as i64 {
                                        return Err(format!(
                                            "{fname_disp}: CHandle array {fname} declares {count} elements x {handle_wire} bytes but a {dump_bytes}-byte field"
                                        ));
                                    }
                                    handle_arrays.insert(fname.clone());
                                    let entry = array_candidates.entry(fname.clone()).or_default();
                                    let key =
                                        (tier, "Handle".to_string(), count, dump_bytes as i64);
                                    *entry.entry(key).or_insert(0) += 1;
                                    if !array_first_seen.contains_key(&fname) {
                                        array_first_seen.insert(fname, array_seq);
                                        array_seq += 1;
                                    }
                                }
                            }
                        }
                        pos = end.max(found + 1);
                        continue;
                    }
                }
                pos = found + 1;
            }
        }

        // Pass 2: scalar FIELD / FIELD_PTR.
        {
            let mut pos = 0usize;
            while let Some((found, suffix)) = find_field_token(&txt, pos) {
                if suffix == "_BLOB" || suffix == "_ARRAY" {
                    pos = found + 5;
                    continue;
                }
                let is_ptr = suffix == "_PTR";
                let after = found + 5;
                let mut p = after + if is_ptr { 4 } else { 0 };
                while p < txt.len() && txt.as_bytes()[p].is_ascii_whitespace() {
                    p += 1;
                }
                if !txt[p..].starts_with('(') {
                    pos = found + 1;
                    continue;
                }
                let (inner, mut end) = match parse_parens(&txt, p) {
                    Some(v) => v,
                    None => {
                        pos = found + 1;
                        continue;
                    }
                };
                let args = split_top_level(&inner);
                if args.len() != 2 {
                    pos = end.max(found + 1);
                    continue;
                }
                let fname = args[0].trim().to_string();
                field_modules
                    .entry(fname.clone())
                    .or_default()
                    .insert(module.clone());
                let raw_ty = args[1].trim().to_string();
                while end < txt.len()
                    && (txt.as_bytes()[end] == b' ' || txt.as_bytes()[end] == b'\t')
                {
                    end += 1;
                }
                // Pattern requires `;` (whitespace incl. newlines allowed
                // before it, mirroring \s*).
                let mut se = end;
                while se < txt.len() && txt.as_bytes()[se].is_ascii_whitespace() {
                    se += 1;
                }
                if !txt[se..].starts_with(';') {
                    pos = end.max(found + 1);
                    continue;
                }
                se += 1;
                let mut ce = se;
                while ce < txt.len() && (txt.as_bytes()[ce] == b' ' || txt.as_bytes()[ce] == b'\t')
                {
                    ce += 1;
                }
                let mut comment: Option<String> = None;
                if txt[ce..].starts_with("//") {
                    let eol = txt[ce..].find('\n').map(|i| ce + i).unwrap_or(txt.len());
                    comment = Some(txt[ce + 2..eol].trim().to_string());
                }
                pos = end.max(found + 1);
                if !is_ident(&fname) {
                    continue;
                }
                let cpp_ty = match cpp_types.get(raw_ty.as_str()) {
                    Some(t) => t.to_string(),
                    None => continue,
                };
                if handle_arrays.contains(&fname) {
                    continue;
                }
                let cmt = comment.as_deref().unwrap_or("").trim().to_string();
                let head = if cmt.is_empty() {
                    None
                } else {
                    Some(comment_head(&cmt))
                };
                let counts = candidates.entry(fname.clone()).or_default();
                let key = (tier, cpp_ty.clone());
                *counts.entry(key).or_insert(0) += 1;
                let seen_map = first_seen.entry(fname.clone()).or_default();
                if !seen_map.contains_key(&cpp_ty) {
                    seen_map.insert(cpp_ty.clone(), order_seq);
                    order_seq += 1;
                }
                if let Some(h) = head {
                    comment_hints.entry(fname.clone()).or_default().add(h);
                }
                if let Some(sz) = comment
                    .as_deref()
                    .and_then(|c| crate::classes::comment_size(Some(c)))
                {
                    dump_sizes
                        .entry((fname.clone(), cpp_ty))
                        .or_default()
                        .add(sz as i64);
                }
            }
        }

        // Pass 3: FIELD_BLOB (line-anchored comment).
        for (lineno, line) in txt.split('\n').enumerate() {
            let _ = lineno;
            let tline = line.trim_start();
            if !(tline.starts_with("FIELD_BLOB") && !tline.starts_with("FIELD_BLOBX")) {
                // word-boundary check below handles the rest
            }
            let Some(found) = find_token(line, "FIELD_BLOB", 0) else {
                continue;
            };
            let after = found + 10;
            let mut p = after;
            let lb = line.as_bytes();
            while p < lb.len() && (lb[p] == b' ' || lb[p] == b'\t') {
                p += 1;
            }
            if line[p..].starts_with('(') {
                let Some((inner, mut end)) = parse_parens(line, p) else {
                    continue;
                };
                let args = split_top_level(&inner);
                if args.len() != 2 || !is_ident(args[0].trim()) {
                    continue;
                }
                let fname = args[0].trim().to_string();
                field_modules
                    .entry(fname.clone())
                    .or_default()
                    .insert(module.clone());
                let size: i64 = match args[1].trim().parse() {
                    Ok(v) => v,
                    Err(_) => continue,
                };
                while end < lb.len()
                    && (lb[end] == b' ' || lb[end] == b'\t' || lb[end] == b'\n' || lb[end] == b'\r')
                {
                    end += 1;
                }
                if !line[end..].starts_with(';') {
                    continue;
                }
                end += 1;
                while end < lb.len()
                    && (lb[end] == b' ' || lb[end] == b'\t' || lb[end] == b'\n' || lb[end] == b'\r')
                {
                    end += 1;
                }
                let mut comment: Option<String> = None;
                if line[end..].starts_with("//") {
                    comment = Some(line[end + 2..].trim().to_string());
                }
                if let Some(c) = comment {
                    if !c.is_empty() {
                        blob_comments.entry(fname.clone()).or_default().add(c);
                    }
                }
                if let Some(cpp_ty) = blob_sizes.get(&size) {
                    let counts = candidates.entry(fname.clone()).or_default();
                    *counts.entry((tier, cpp_ty.to_string())).or_insert(0) += 1;
                    let seen_map = first_seen.entry(fname.clone()).or_default();
                    if !seen_map.contains_key(*cpp_ty) {
                        seen_map.insert(cpp_ty.to_string(), order_seq);
                        order_seq += 1;
                    }
                    dump_sizes
                        .entry((fname.clone(), cpp_ty.to_string()))
                        .or_default()
                        .add(size);
                } else {
                    blob_sizes_by_name.entry(fname).or_default().add(size);
                }
            }
        }

        // Pass 4: FIELD_ARRAY (line-anchored comment).
        for line in txt.split('\n') {
            let Some(found) = find_token(line, "FIELD_ARRAY", 0) else {
                continue;
            };
            let after = found + 11;
            let mut p = after;
            let lb = line.as_bytes();
            while p < lb.len() && (lb[p] == b' ' || lb[p] == b'\t') {
                p += 1;
            }
            if !line[p..].starts_with('(') {
                continue;
            }
            let Some((inner, mut end)) = parse_parens(line, p) else {
                continue;
            };
            let args = split_top_level(&inner);
            if args.len() != 3 {
                continue;
            }
            let fname = args[0].trim().to_string();
            field_modules
                .entry(fname.clone())
                .or_default()
                .insert(module.clone());
            let raw_elem = args[1].trim().to_string();
            let count: i64 = match args[2].trim().parse() {
                Ok(v) => v,
                Err(_) => continue,
            };
            if !is_ident(&fname) {
                continue;
            }
            while end < lb.len()
                && (lb[end] == b' ' || lb[end] == b'\t' || lb[end] == b'\n' || lb[end] == b'\r')
            {
                end += 1;
            }
            if !line[end..].starts_with(';') {
                continue;
            }
            end += 1;
            while end < lb.len()
                && (lb[end] == b' ' || lb[end] == b'\t' || lb[end] == b'\n' || lb[end] == b'\r')
            {
                end += 1;
            }
            let mut comment: Option<String> = None;
            if line[end..].starts_with("//") {
                comment = Some(line[end + 2..].trim().to_string());
            }
            let elem = match array_elems.get(raw_elem.as_str()) {
                Some(e) => e.to_string(),
                None => continue,
            };
            if count <= 0 {
                continue;
            }
            let wire_sz = match wire.get(elem.as_str()) {
                Some(w) => *w,
                None => continue,
            };
            let dump_bytes: i64 = match comment
                .as_deref()
                .and_then(|c| crate::classes::comment_size(Some(c)))
            {
                Some(v) => v as i64,
                None => count * wire_sz,
            };
            if dump_bytes != count * wire_sz {
                return Err(format!(
                    "{fname_disp}: FIELD_ARRAY {fname} declares {count} x {elem} ({wire_sz} bytes) but a {dump_bytes}-byte field"
                ));
            }
            let entry = array_candidates.entry(fname.clone()).or_default();
            *entry.entry((tier, elem, count, dump_bytes)).or_insert(0) += 1;
            if !array_first_seen.contains_key(&fname) {
                array_first_seen.insert(fname, array_seq);
                array_seq += 1;
            }
        }
    }

    // ---- arrays resolution ----
    let mut array_rows: Vec<ArrayRow> = Vec::new();
    {
        let mut used_names: HashSet<String> = HashSet::new();
        let mut fnames: Vec<String> = array_candidates.keys().cloned().collect();
        fnames.sort();
        for fname in fnames {
            let counts = &array_candidates[&fname];
            let min_tier = counts.keys().map(|(t, _, _, _)| *t).min().unwrap_or(0);
            let mut choices: Vec<(i64, i64, String, i64, i64)> = Vec::new();
            for ((t, elem, count, dump_bytes), cnt) in counts {
                if *t == min_tier {
                    choices.push((
                        *cnt,
                        -array_first_seen.get(&fname).cloned().unwrap_or(0),
                        elem.clone(),
                        *count,
                        *dump_bytes,
                    ));
                }
            }
            choices.sort();
            choices.reverse();
            let (_, _, elem, count, dump_bytes) = choices[0].clone();
            let base = crate::classes::schema_field_ident(&fname, win_macros);
            let mut ident = base.clone();
            let mut suffix = 2i64;
            while used_names.contains(&ident) {
                ident = format!("{base}_{suffix}");
                suffix += 1;
            }
            used_names.insert(ident.clone());
            array_rows.push((ident, elem, count, crate::fnv1a_32(&fname), dump_bytes));
        }
    }

    // ---- fields resolution ----
    let mut resolved: Vec<ResolvedField> = Vec::new();
    let mut alias_bound: Vec<(String, u32, String)> = Vec::new();
    let mut dump_size_by_ident: HashMap<String, (i64, bool)> = HashMap::new();
    let mut used_enum_names: HashSet<String> = HashSet::new();
    {
        let mut fnames: Vec<String> = candidates.keys().cloned().collect();
        fnames.sort();
        for fname in fnames {
            let counts = &candidates[&fname];
            let min_tier = counts.keys().map(|(t, _)| *t).min().unwrap_or(0);
            let mut tier_choices: Vec<(i64, i64, String)> = Vec::new();
            for ((t, ty), cnt) in counts {
                if *t == min_tier {
                    let fs = first_seen
                        .get(&fname)
                        .and_then(|m| m.get(ty))
                        .cloned()
                        .unwrap_or(0);
                    tier_choices.push((*cnt, -fs, ty.clone()));
                }
            }
            tier_choices.sort();
            tier_choices.reverse();
            let chosen_ty = tier_choices[0].2.clone();
            let enum_ident = crate::classes::schema_field_ident(&fname, win_macros);
            if used_enum_names.contains(&enum_ident) {
                continue;
            }
            used_enum_names.insert(enum_ident.clone());
            let comment: Option<String> = comment_hints.get(&fname).and_then(|h| h.most_common());
            let fqn = match comment.as_deref() {
                Some(c) if looks_like_enum_alias(c, &chosen_ty) => {
                    let mut hit = None;
                    for variant in schema_enum_norm_variants(c) {
                        if let Some((f, _)) = enum_index.get(&variant) {
                            hit = Some(f.clone());
                            break;
                        }
                    }
                    hit
                }
                _ => None,
            };
            if fqn.is_none() {
                if let Some(c) = comment.as_deref() {
                    if let Some(want) = scalar_alias.get(c) {
                        if *want == chosen_ty {
                            alias_bound.push((
                                enum_ident.clone(),
                                crate::fnv1a_32(c),
                                c.to_string(),
                            ));
                        }
                    } else if looks_like_enum_alias(c, &chosen_ty) {
                        let _ = scalar_alias.get(c);
                    }
                }
            }
            resolved.push((
                enum_ident.clone(),
                crate::fnv1a_32(&fname),
                chosen_ty.clone(),
                fname.clone(),
                fqn,
            ));
            if let Some(sizes) = dump_sizes.get(&(fname.clone(), chosen_ty.clone())) {
                if sizes.is_empty() {
                    continue;
                }
                let (dump_size, _) = sizes.most_common().unwrap_or((0, 0));
                if sizes.len() > 1 {
                    dump_size_by_ident.insert(enum_ident.clone(), (dump_size, false));
                    continue;
                }
                if chosen_ty == "Handle" {
                    if dump_size == handle_wire {
                        dump_size_by_ident.insert(enum_ident.clone(), (dump_size, true));
                    } else {
                        dump_size_by_ident.insert(enum_ident.clone(), (dump_size, false));
                    }
                } else if let Some(cs) = canon_sizes.get(chosen_ty.as_str()) {
                    if dump_size == *cs {
                        dump_size_by_ident.insert(enum_ident.clone(), (dump_size, true));
                    } else {
                        dump_size_by_ident.insert(enum_ident.clone(), (dump_size, false));
                    }
                } else {
                    dump_size_by_ident.insert(enum_ident.clone(), (dump_size, false));
                }
            }
        }
    }

    let mut files: Vec<(String, String)> = Vec::new();
    // SAM-136/K11: shards emitted by this run (sorted), shared with the
    // narrow-include selection of the schema-layer consumers below.
    let mut emitted_shards: Vec<String> = Vec::new();

    // ---- schema_fields.gen.hpp (+ per-module shards, SAM-136/K11) ----
    // FieldId domain -> schema_field_ids.gen.hpp; FieldTrait/FieldAliasTrait
    // specializations -> schema_fields_<module>.gen.hpp (single-module
    // fields) + schema_fields_shared.gen.hpp (multi-module fields).
    // schema_fields.gen.hpp stays the umbrella (ids + every shard + the
    // opaque blob block), so existing includes compile unchanged.
    {
        let mut ids_lines = vec![
            "#pragma once".to_string(),
            String::new(),
            banner.to_string(),
            "// Typed Source 2 schema field registry: FieldId domain.".to_string(),
            "// Per-module FieldTrait specializations live in".to_string(),
            "// schema_fields_<module>.gen.hpp (umbrella: schema_fields.gen.hpp).".to_string(),
            String::new(),
            "#include \"dota/field_traits.hpp\"".to_string(),
            "#include \"dota/types.hpp\"".to_string(),
            "#include <cstdint>".to_string(),
            String::new(),
            "namespace dota::schema {".to_string(),
            String::new(),
            "enum class FieldId : uint32_t {".to_string(),
        ];
        for (ident, hval, _, _, _) in &resolved {
            ids_lines.push(format!("    {ident} = 0x{hval:08X}u,"));
        }
        ids_lines.extend([
            "};".to_string(),
            String::new(),
            "} // namespace dota::schema".to_string(),
            String::new(),
        ]);
        files.push(("schema_field_ids.gen.hpp".to_string(), ids_lines.join("\n")));
        // ident -> dump field name (schema_field_ident is identity except a
        // `_` suffix on Windows-macro collisions).
        let ident_to_fname: HashMap<String, String> = resolved
            .iter()
            .map(|(i, _, _, f, _)| (i.clone(), f.clone()))
            .collect();
        let shard_of = |ident: &str| -> String {
            match ident_to_fname.get(ident) {
                Some(fname) => schema_field_shard(&field_modules, fname),
                None => "shared".to_string(),
            }
        };
        // Partition FieldTrait lines by shard, keeping dump order; collect
        // the per-shard enum-bound Raw forward declarations on the way.
        let mut shard_lines: HashMap<String, Vec<String>> = HashMap::new();
        let mut shard_fwd: HashMap<String, HashMap<String, Vec<(String, String)>>> = HashMap::new();
        for (ident, hval, cpp_ty, _fname, fqn) in &resolved {
            let (raw_ty, is_enum) = match fqn {
                Some(f) => (f.clone(), "true"),
                None => (cpp_ty.clone(), "false"),
            };
            let dump = dump_size_by_ident.get(ident);
            let dump_field = match dump {
                Some((d, _)) => format!(" static constexpr uint32_t kDumpSize = {d};"),
                None => String::new(),
            };
            let (check, note) = match dump {
                Some((_, true)) if cpp_ty == "Handle" => (
                    " static_assert(kDumpSize == sizeof(CHandle), \"Handle field wire size drifted from the 4-byte CHandle\");".to_string(),
                    String::new(),
                ),
                Some((d, false)) => (
                    String::new(),
                    format!(" // dump width {d} != sizeof({cpp_ty}): counted as field_dump_width_mismatch, not asserted"),
                ),
                _ => (String::new(), String::new()),
            };
            let line = format!(
                "template <> struct FieldTrait<FieldId::{ident}> {{ using ValueType = {cpp_ty}; using Raw = {raw_ty}; static constexpr Hash32 kHash = 0x{hval:08X}u;{dump_field} static constexpr bool kKnown = true; static constexpr bool kIsEnum = {is_enum};{check} }};{note}"
            );
            let shard = shard_of(ident);
            if let Some(f) = fqn {
                let parts: Vec<&str> = f.split("::").collect();
                if parts.len() >= 3 {
                    let m = parts[2].to_string();
                    let name = parts[parts.len() - 1].to_string();
                    let width = enum_widths
                        .get(f)
                        .cloned()
                        .unwrap_or_else(|| "uint32_t".to_string());
                    let bucket = shard_fwd
                        .entry(shard.clone())
                        .or_default()
                        .entry(m)
                        .or_default();
                    if !bucket.iter().any(|(n, w)| n == &name && w == &width) {
                        bucket.push((name, width));
                    }
                }
            }
            shard_lines.entry(shard).or_default().push(line);
        }
        // Alias traits follow their field's shard (same order as before).
        let mut alias_by_shard: HashMap<String, Vec<String>> = HashMap::new();
        if !alias_bound.is_empty() {
            let mut alias_head: HashSet<String> = HashSet::new();
            for (ident, ahash, aname) in &alias_bound {
                let shard = shard_of(ident);
                let bucket = alias_by_shard.entry(shard.clone()).or_default();
                if alias_head.insert(shard) {
                    bucket.extend(
                        [
                            "",
                            "// Engine aliases that look like enums (`*_t`) but are scalar",
                            "// typedefs: identity only, never a schema_enum cast. kAliasHash is",
                            "// FNV-1a 32 of the dump spelling (e.g. GameTime_t).",
                        ]
                        .iter()
                        .map(|s| s.to_string()),
                    );
                }
                bucket.push(format!(
                    "template <> struct FieldAliasTrait<FieldId::{ident}> {{ static constexpr Hash32 kAliasHash = 0x{ahash:08X}u; static constexpr bool kIsScalarAlias = true; }}; // {aname}"
                ));
            }
        }
        // Umbrella body: ids + every non-empty shard (sorted) + the opaque
        // blob block below.
        let mut shard_names: Vec<String> = shard_lines.keys().cloned().collect();
        shard_names.sort();
        emitted_shards = shard_names.clone();
        let mut lines = vec![
            "#pragma once".to_string(),
            String::new(),
            banner.to_string(),
            "// Typed Source 2 schema field registry (umbrella).".to_string(),
            "// FieldId domain: schema_field_ids.gen.hpp; per-module FieldTrait".to_string(),
            "// specializations: schema_fields_<module>.gen.hpp + schema_fields_shared.gen.hpp."
                .to_string(),
            String::new(),
            "#include \"dota/field_traits.hpp\"".to_string(),
            "#include \"dota/types.hpp\"".to_string(),
            "#include <cstdint>".to_string(),
            String::new(),
            "#include \"dota/generated/schema_field_ids.gen.hpp\"".to_string(),
        ];
        for s in &shard_names {
            lines.push(format!(
                "#include \"dota/generated/schema_fields_{s}.gen.hpp\""
            ));
        }
        // Opaque fixed-size fields without a scalar FieldTrait: typed hash
        // constants for explicit overlay-struct reads. Names already covered
        // by FieldId are skipped. This block closes the umbrella, like the
        // oracle.
        {
            let mut blob_entries: Vec<(String, u32, i64)> = Vec::new();
            let mut fnames: Vec<&String> = blob_sizes_by_name.keys().collect();
            fnames.sort();
            for fname in fnames {
                let ident = crate::classes::schema_field_ident(fname, win_macros);
                let mut seen_resolved = false;
                for (ri, _, _, _, _) in &resolved {
                    if *ri == ident {
                        seen_resolved = true;
                        break;
                    }
                }
                if seen_resolved {
                    continue;
                }
                let size = blob_sizes_by_name[fname].max_by_count().unwrap_or(0);
                blob_entries.push((ident, crate::fnv1a_32(fname), size));
            }
            if !blob_entries.is_empty() {
                lines.extend(
                    [
                        "",
                        "namespace dota::schema::blob {",
                        "",
                        "// Opaque BLOB field hashes (no scalar FieldTrait). Read with an",
                        "// explicit overlay struct sized as annotated.",
                    ]
                    .iter()
                    .map(|s| s.to_string()),
                );
                for (ident, hval, size) in &blob_entries {
                    lines.push(format!(
                        "inline constexpr Hash32 {ident} = 0x{hval:08X}u; // BLOB size {size}"
                    ));
                }
                lines.extend([
                    "".to_string(),
                    "} // namespace dota::schema::blob".to_string(),
                    "".to_string(),
                ]);
            }
        }
        files.push(("schema_fields.gen.hpp".to_string(), lines.join("\n")));
        // Per-module shard files (fwd subset + traits + aliases of one shard).
        for s in &shard_names {
            let mut slines = vec![
                "#pragma once".to_string(),
                String::new(),
                banner.to_string(),
                format!("// Typed Source 2 schema field registry: {s} module shard."),
                "// Umbrella: schema_fields.gen.hpp (FieldId domain: schema_field_ids.gen.hpp)."
                    .to_string(),
                String::new(),
                "#include \"dota/field_traits.hpp\"".to_string(),
                "#include \"dota/generated/schema_field_ids.gen.hpp\"".to_string(),
                "#include \"dota/types.hpp\"".to_string(),
                "#include <cstdint>".to_string(),
                String::new(),
            ];
            if let Some(fwd) = shard_fwd.get(s) {
                let mut emods: Vec<&String> = fwd.keys().collect();
                emods.sort();
                for em in emods {
                    slines.push(format!("namespace dota::schema_enum::{em} {{"));
                    let mut names = fwd[em].clone();
                    names.sort();
                    for (name, width) in &names {
                        slines.push(format!("enum class {name} : {width};"));
                    }
                    slines.push(format!("}} // namespace dota::schema_enum::{em}"));
                }
                slines.push(String::new());
            }
            slines.push("namespace dota::schema {".to_string());
            slines.push(String::new());
            if let Some(tls) = shard_lines.get(s) {
                slines.extend(tls.clone());
            }
            if let Some(als) = alias_by_shard.get(s) {
                slines.extend(als.clone());
            }
            slines.extend([
                "".to_string(),
                "} // namespace dota::schema".to_string(),
                "".to_string(),
            ]);
            files.push((format!("schema_fields_{s}.gen.hpp"), slines.join("\n")));
        }
    }

    // ---- script / blob surfaces + arrays / blobs / strings ----
    let resolved_names: HashSet<String> =
        resolved.iter().map(|(i, _, _, _, _)| i.clone()).collect();
    files.push((
        "script_surface.gen.hpp".to_string(),
        render_script_surface(
            banner,
            repo_root,
            &class_prefixes,
            &resolved,
            &field_modules,
            &emitted_shards,
        )?,
    ));
    files.push((
        "blob_surface.gen.hpp".to_string(),
        render_blob_surface(banner, &blob_sizes_by_name)?,
    ));
    files.push((
        "schema_arrays.gen.hpp".to_string(),
        render_schema_arrays(banner, &array_rows, &wire)?,
    ));
    files.push((
        "schema_blobs.gen.hpp".to_string(),
        render_schema_blobs(
            banner,
            &blob_sizes_by_name,
            &blob_comments,
            &resolved_names,
            &string_kinds,
            win_macros,
        ),
    ));
    files.push((
        "schema_strings.gen.hpp".to_string(),
        render_schema_strings(
            banner,
            &array_rows,
            &resolved,
            &comment_hints,
            &blob_sizes_by_name,
            &blob_comments,
            &string_kinds,
            win_macros,
        )?,
    ));

    let mut bound: HashMap<String, Vec<String>> = HashMap::new();
    for (_, _, _, fname, fqn) in &resolved {
        if let Some(f) = fqn {
            bound.entry(f.clone()).or_default().push(fname.clone());
        }
    }

    let suggested_final = enrich_suggested(suggested_input, &bound);
    Ok(SchemaFieldsOut {
        files,
        resolved,
        arrays: array_rows,
        bound,
        suggested_final,
    })
}

fn load_script_surface_overrides(repo_root: &str) -> Result<Vec<(String, String)>, String> {
    let path = format!("{repo_root}/tools/script_surface_aliases.json");
    let text = std::fs::read_to_string(&path)
        .map_err(|e| format!("missing script surface alias data: {path}: {e}"))?;
    let v: serde_json::Value =
        serde_json::from_str(&text).map_err(|e| format!("cannot parse {path}: {e}"))?;
    let aliases = v
        .get("aliases")
        .ok_or_else(|| format!("{path}: 'aliases' must be a JSON object"))?;
    let map = aliases
        .as_object()
        .ok_or_else(|| format!("{path}: 'aliases' must be a JSON object"))?;
    for (raw, alias) in map {
        if alias.as_str().is_none() {
            return Err(format!("{path}: aliases must map strings to strings"));
        }
        let _ = raw;
    }
    // File order matters (later overrides pop derived entries installed by
    // earlier ones); serde_json sorts keys, so recover file order by scan.
    let mut ordered: Vec<(String, String)> = Vec::new();
    let mut scan = text.as_str();
    // Narrow to the aliases object span.
    if let Some(start) = text.find("\"aliases\"") {
        scan = &text[start..];
        let mut depth = 0i32;
        let mut end = scan.len();
        let mut k = 0usize;
        let sb = scan.as_bytes();
        while k < sb.len() {
            if sb[k] == b'{' {
                depth += 1;
            } else if sb[k] == b'}' {
                depth -= 1;
                if depth == 0 {
                    end = k + 1;
                    break;
                }
            }
            k += 1;
        }
        scan = &scan[..end];
    }
    let mut i = 0usize;
    let sb = scan.as_bytes();
    while i < sb.len() {
        if sb[i] == b'"' {
            if let Some((key, ni)) = scan_string(scan, i) {
                let mut j = ni;
                while j < sb.len() && (sb[j].is_ascii_whitespace() || sb[j] == b':') {
                    if sb[j] == b':' {
                        j += 1;
                        break;
                    }
                    j += 1;
                }
                while j < sb.len() && sb[j].is_ascii_whitespace() {
                    j += 1;
                }
                if j < sb.len() && sb[j] == b'"' {
                    if let Some((val, nj)) = scan_string(scan, j) {
                        if map.get(&key).and_then(|v| v.as_str()) == Some(val.as_str()) {
                            ordered.push((key, val));
                        }
                        i = nj;
                        continue;
                    }
                }
            }
        }
        i += 1;
    }
    let expect = map.len();
    if ordered.len() != expect {
        return Err(format!("{path}: cannot recover alias file order"));
    }
    Ok(ordered)
}

fn scan_string(s: &str, from: usize) -> Option<(String, usize)> {
    let b = s.as_bytes();
    if b.get(from) != Some(&b'"') {
        return None;
    }
    let mut out = String::new();
    let mut i = from + 1;
    while i < b.len() {
        let c = b[i];
        if c == b'\\' {
            if i + 1 >= b.len() {
                return None;
            }
            let e = b[i + 1];
            match e {
                b'"' => out.push('"'),
                b'\\' => out.push('\\'),
                b'/' => out.push('/'),
                b'n' => out.push('\n'),
                b't' => out.push('\t'),
                b'r' => out.push('\r'),
                b'u' => {
                    if i + 5 >= b.len() {
                        return None;
                    }
                    let hex = &s[i + 2..i + 6];
                    let cp = u32::from_str_radix(hex, 16).ok()?;
                    out.push(char::from_u32(cp)?);
                    i += 4;
                }
                _ => return None,
            }
            i += 2;
            continue;
        }
        if c == b'"' {
            return Some((out, i + 1));
        }
        out.push(c as char);
        i += 1;
    }
    None
}

fn is_cxx_ident(s: &str) -> bool {
    let mut ch = s.chars();
    match ch.next() {
        Some(c) if c.is_ascii_alphabetic() || c == '_' => {}
        _ => return false,
    }
    s.chars().all(|c| c.is_ascii_alphanumeric() || c == '_')
}

fn collect_script_surface_aliases(
    repo_root: &str,
    resolved: &[ResolvedField],
    field_prefixes: &[String],
) -> Result<Vec<(String, String, String)>, String> {
    let ident_by_raw: HashMap<&str, &str> = resolved
        .iter()
        .map(|(ident, _, _, fname, _)| (fname.as_str(), ident.as_str()))
        .collect();
    let overrides = load_script_surface_overrides(repo_root)?;
    let mut lost: Vec<&str> = overrides
        .iter()
        .filter(|(raw, _)| !ident_by_raw.contains_key(raw.as_str()))
        .map(|(raw, _)| raw.as_str())
        .collect();
    lost.sort();
    if !lost.is_empty() {
        return Err(format!(
            "tools/script_surface_aliases.json references fields missing from this dump: {}",
            lost.join(", ")
        ));
    }
    let mut derived: HashMap<String, Vec<String>> = HashMap::new();
    let mut derived_order: Vec<String> = Vec::new();
    {
        let mut raws: Vec<&str> = ident_by_raw.keys().cloned().collect();
        raws.sort();
        for raw in raws {
            let alias = crate::classes::field_to_method_name(
                raw,
                &HashSet::new(),
                &mut HashSet::new(),
                field_prefixes,
            );
            if !derived.contains_key(&alias) {
                derived_order.push(alias.clone());
            }
            derived.entry(alias).or_default().push(raw.to_string());
        }
    }
    let mut alias_to_raw: HashMap<String, String> = HashMap::new();
    for alias in &derived_order {
        if let Some(raws) = derived.get(alias) {
            if raws.len() == 1 {
                alias_to_raw.insert(alias.clone(), raws[0].clone());
            }
        }
    }
    let api_symbols: HashSet<&str> = [
        "Read",
        "TryRead",
        "Write",
        "FindSurfaceField",
        "IsScriptVisible",
        "SurfaceFieldInfo",
        "kSurfaceFields",
        "kSurfaceFieldCount",
    ]
    .iter()
    .cloned()
    .collect();
    {
        // File order (Python dict order), NOT sorted: later overrides pop
        // derived entries installed by earlier mapping of the same raw.
        for (raw, alias) in &overrides {
            if !is_cxx_ident(alias) {
                return Err(format!(
                    "tools/script_surface_aliases.json: alias is not a C++ identifier: {alias}"
                ));
            }
            if api_symbols.contains(alias.as_str()) {
                return Err(format!(
                    "tools/script_surface_aliases.json: alias collides with generated API: {alias}"
                ));
            }
            if let Some(occupied) = alias_to_raw.get(alias) {
                if occupied.as_str() != raw.as_str() {
                    return Err(format!(
                        "tools/script_surface_aliases.json: alias {alias} already names {occupied}"
                    ));
                }
            }
            for (d_alias, raws) in derived.iter() {
                if raws.iter().any(|r| r.as_str() == raw.as_str()) {
                    alias_to_raw.remove(d_alias);
                }
            }
            alias_to_raw.insert(alias.clone(), raw.clone());
        }
    }
    let mut used: HashSet<String> = HashSet::new();
    for root_name in ["sdk/include", "host/src", "plugins", "tests"] {
        let root = format!("{repo_root}/{root_name}");
        if !std::path::Path::new(&root).is_dir() {
            continue;
        }
        let mut stack = vec![root];
        let mut files: Vec<String> = Vec::new();
        while let Some(dir) = stack.pop() {
            let entries = match std::fs::read_dir(&dir) {
                Ok(e) => e,
                Err(_) => continue,
            };
            for e in entries.flatten() {
                let p = e.path();
                if p.is_dir() {
                    stack.push(p.to_string_lossy().replace('\\', "/"));
                } else if p.is_file() {
                    let ps = p.to_string_lossy().replace('\\', "/");
                    let is_src = ps.ends_with(".hpp")
                        || ps.ends_with(".h")
                        || ps.ends_with(".cpp")
                        || ps.ends_with(".inl");
                    if is_src && !ps.split('/').any(|c| c == "generated") {
                        files.push(ps);
                    }
                }
            }
        }
        files.sort();
        for f in files {
            let text = match std::fs::read(&f) {
                Ok(b) => crate::vpk::decode_ignore(&b),
                Err(_) => continue,
            };
            let mut i = 0usize;
            let b = text.as_bytes();
            let tag = b"fields::";
            while i + tag.len() <= b.len() {
                if &b[i..i + tag.len()] == tag
                    && (i == 0 || !(b[i - 1].is_ascii_alphanumeric() || b[i - 1] == b'_'))
                {
                    let mut j = i + tag.len();
                    let start = j;
                    while j < b.len() && (b[j].is_ascii_alphanumeric() || b[j] == b'_') {
                        j += 1;
                    }
                    let name = &text[start..j];
                    if !name.is_empty()
                        && (name.as_bytes()[0].is_ascii_alphabetic() || name.as_bytes()[0] == b'_')
                    {
                        used.insert(name.to_string());
                    }
                    i = j;
                } else {
                    i += 1;
                }
            }
        }
    }
    used.retain(|u| !api_symbols.contains(u.as_str()));
    let mut unresolved: Vec<&str> = used
        .iter()
        .filter(|a| !alias_to_raw.contains_key(a.as_str()))
        .map(|s| s.as_str())
        .collect();
    unresolved.sort();
    if !unresolved.is_empty() {
        return Err(format!(
            "script surface aliases have no backing schema field: {}",
            unresolved.join(", ")
        ));
    }
    let mut entries: Vec<(String, String, String)> = Vec::new();
    let mut raw_owner: HashMap<String, String> = HashMap::new();
    let mut aliases: Vec<&String> = used.iter().collect();
    aliases.sort();
    for alias in aliases {
        let raw = alias_to_raw[alias.as_str()].clone();
        if let Some(prev) = raw_owner.get(&raw) {
            return Err(format!(
                "script surface aliases share one schema field: {prev} and {alias} -> {raw}"
            ));
        }
        raw_owner.insert(raw.clone(), alias.clone());
        let ident = ident_by_raw[raw.as_str()].to_string();
        entries.push((alias.clone(), ident, raw));
    }
    Ok(entries)
}

fn render_script_surface(
    banner: &str,
    repo_root: &str,
    field_prefixes: &[String],
    resolved: &[ResolvedField],
    field_modules: &HashMap<String, HashSet<String>>,
    emitted_shards: &[String],
) -> Result<String, String> {
    let entries = collect_script_surface_aliases(repo_root, resolved, field_prefixes)?;
    // SAM-136/K11: include only the shards owning the aliased fields
    // (FieldId domain + covering shards). Unknown or all-shard coverage
    // falls back to the umbrella.
    let ident_to_fname: HashMap<&str, &str> = resolved
        .iter()
        .map(|(i, _, _, f, _)| (i.as_str(), f.as_str()))
        .collect();
    let mut cover: HashSet<String> = HashSet::new();
    let mut fallback_umbrella = false;
    for (_alias, ident, _raw) in &entries {
        match ident_to_fname.get(ident.as_str()) {
            Some(fname) => {
                cover.insert(schema_field_shard(field_modules, fname));
            }
            None => {
                fallback_umbrella = true;
            }
        }
    }
    let mut cover_list: Vec<String> = cover.into_iter().collect();
    cover_list.sort();
    let narrow =
        !fallback_umbrella && !cover_list.is_empty() && cover_list.len() < emitted_shards.len();
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Script-visible schema fields.".to_string(),
        "//".to_string(),
        "// The alias set is data-driven: names are derived from the dump field".to_string(),
        "// names with the ergonomic overrides in tools/script_surface_aliases.json,".to_string(),
        "// and only aliases referenced by hand-written sources are emitted. A".to_string(),
        "// dump that drops a referenced field fails regen instead of silently".to_string(),
        "// reading 0 at runtime.".to_string(),
        String::new(),
    ];
    if narrow {
        lines.push("#include \"dota/generated/schema_field_ids.gen.hpp\"".to_string());
        for s in &cover_list {
            lines.push(format!(
                "#include \"dota/generated/schema_fields_{s}.gen.hpp\""
            ));
        }
    } else {
        lines.push("#include \"dota/generated/schema_fields.gen.hpp\"".to_string());
    }
    lines.extend(
        [
            "#include \"dota/field_traits.hpp\"",
            "#include \"dota/low.hpp\"",
            "#include <optional>",
            "",
            "namespace dota::fields {",
            "",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    for (alias, ident, _raw) in &entries {
        lines.push(format!(
            "inline constexpr schema::FieldId {alias} = schema::FieldId::{ident};"
        ));
        lines.push(format!(
            "static_assert(schema::FieldTrait<{alias}>::kKnown);"
        ));
    }
    lines.extend(
        [
            "",
            "// ---- compile-time registry -------------------------------------------",
            "// Every script-visible alias with its field hash, id, enum flag and",
            "// dump spelling. Intended for menus, debug HUDs and tooling that must",
            "// enumerate the typed surface without re-hardcoding names.",
            "struct SurfaceFieldInfo {",
            "  Hash32 hash;",
            "  schema::FieldId id;",
            "  bool is_enum;",
            "  const char *raw_name;",
            "};",
            "",
            "inline constexpr SurfaceFieldInfo kSurfaceFields[] = {",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    for (alias, _ident, raw) in &entries {
        lines.push(format!(
            "    {{schema::FieldTrait<{alias}>::kHash, {alias}, schema::FieldTrait<{alias}>::kIsEnum, \"{raw}\"}},"
        ));
    }
    lines.extend(
        [
            "};",
            "inline constexpr uint32_t kSurfaceFieldCount =",
            "    static_cast<uint32_t>(sizeof(kSurfaceFields) / sizeof(kSurfaceFields[0]));",
            "",
            "[[nodiscard]] inline constexpr const SurfaceFieldInfo *",
            "FindSurfaceField(Hash32 name_hash) noexcept {",
            "  for (uint32_t i = 0; i < kSurfaceFieldCount; ++i) {",
            "    if (kSurfaceFields[i].hash == name_hash)",
            "      return kSurfaceFields + i;",
            "  }",
            "  return nullptr;",
            "}",
            "",
            "// True when Id is part of the generated script surface. Compile-time",
            "// friendly: usable in static_assert and if constexpr.",
            "template <schema::FieldId Id>",
            "[[nodiscard]] inline constexpr bool IsScriptVisible() noexcept {",
            "  for (uint32_t i = 0; i < kSurfaceFieldCount; ++i) {",
            "    if (kSurfaceFields[i].id == Id)",
            "      return true;",
            "  }",
            "  return false;",
            "}",
            "",
            "// ---- ergonomic typed accessors ---------------------------------------",
            "// Compile-time safe: FieldTrait<Id> fixes the return type and rejects",
            "// stale ids. ObjectT is normally CEntity/CNPC/CHero or any CObject.",
            "",
            "template <schema::FieldId Id, typename ObjectT>",
            "[[nodiscard]] inline typename schema::FieldTrait<Id>::ValueType",
            "Read(const ObjectT &object) noexcept {",
            "  static_assert(schema::FieldTrait<Id>::kKnown, \"unknown schema FieldId\");",
            "  return object.template Read<Id>();",
            "}",
            "",
            "template <schema::FieldId Id, typename ObjectT>",
            "[[nodiscard]] inline std::optional<typename schema::FieldTrait<Id>::ValueType>",
            "TryRead(const ObjectT &object) noexcept {",
            "  static_assert(schema::FieldTrait<Id>::kKnown, \"unknown schema FieldId\");",
            "  return object.template TryRead<Id>();",
            "}",
            "",
            "template <schema::FieldId Id, typename ObjectT>",
            "[[nodiscard]] inline bool",
            "Write(const ObjectT &object,",
            "      const typename schema::FieldTrait<Id>::ValueType &value) noexcept {",
            "  static_assert(schema::FieldTrait<Id>::kKnown, \"unknown schema FieldId\");",
            "  // SAM-63 §4.1: the write verb moved out of CObject; the typed surface",
            "  // delegates to low::SetField with the object's own module scope.",
            "  return ::dota::low::SetField(object.Id(), object.ModuleScope(),",
            "                               schema::FieldTrait<Id>::kHash, value);",
            "}",
            "",
            "} // namespace dota::fields",
            "",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    Ok(lines.join("\n"))
}

const BLOB_SURFACE_FIELDS: [(&str, &str, i64); 1] =
    [("CurrentQueuedOrder", "m_CurrentQueuedOrder", 64)];

fn render_blob_surface(
    banner: &str,
    blob_sizes_by_name: &HashMap<String, OrderIntCounter>,
) -> Result<String, String> {
    let has = |raw: &str, size: i64| -> bool {
        blob_sizes_by_name
            .get(raw)
            .map(|m| m.counts.contains_key(&size))
            .unwrap_or(false)
    };
    let mut missing: Vec<String> = Vec::new();
    for (alias, raw, size) in BLOB_SURFACE_FIELDS {
        if !has(raw, size) {
            missing.push(format!("{alias} ({raw}, {size}B)"));
        }
    }
    if !missing.is_empty() {
        return Err(format!(
            "blob surface lost schema fields after this dump: {}",
            missing.join(", ")
        ));
    }
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Opaque BLOB fields the static surface reads.".to_string(),
        String::new(),
        "#include \"dota/generated/schema_fields.gen.hpp\"".to_string(),
        String::new(),
        "namespace dota::blobs {".to_string(),
        String::new(),
    ];
    for (alias, raw, size) in BLOB_SURFACE_FIELDS {
        let _ = raw;
        lines.push(format!(
            "// {size}B overlay struct (see CNPC::CurrentOrder)."
        ));
        lines.push(format!(
            "inline constexpr Hash32 k{alias} = schema::blob::{raw};"
        ));
    }
    lines.extend([
        "".to_string(),
        "} // namespace dota::blobs".to_string(),
        "".to_string(),
    ]);
    Ok(lines.join("\n"))
}

fn render_schema_arrays(
    banner: &str,
    arrays: &[ArrayRow],
    wire: &HashMap<&str, i64>,
) -> Result<String, String> {
    let probe_floor: i64 = 2048;
    let mut probe = arrays
        .iter()
        .map(|(_, elem, count, _, _)| count * wire.get(elem.as_str()).cloned().unwrap_or(0))
        .max()
        .unwrap_or(0);
    if probe < probe_floor {
        probe = probe_floor;
    }
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Fixed inline FIELD_ARRAY registry.".to_string(),
        "// registry (element type + dump count + FNV-1a 32 field hash).".to_string(),
        "// Read with CObject::ReadArrayInto / ArrayAt / ReadArray; sizes are".to_string(),
        "// pinned by static_asserts so a dump drift breaks the build.".to_string(),
        String::new(),
        "#include \"dota/field_traits.hpp\"".to_string(),
        "#include \"dota/types.hpp\"".to_string(),
        "#include <cstdint>".to_string(),
        String::new(),
        "namespace dota::schema {".to_string(),
        String::new(),
        "enum class FieldArrayId : uint32_t {".to_string(),
    ];
    let mut seen_hashes: HashMap<u32, String> = HashMap::new();
    for (ident, _, _, hval, _) in arrays {
        if let Some(prev) = seen_hashes.get(hval) {
            return Err(format!(
                "FieldArrayId FNV-1a collision: {prev} and {ident} share 0x{hval:08x}"
            ));
        }
        seen_hashes.insert(*hval, ident.clone());
        lines.push(format!("    {ident} = 0x{hval:08X}u,"));
    }
    lines.extend(
        [
            "};",
            "",
            &format!("inline constexpr uint32_t kFieldArrayProbeBytes = {probe}u;"),
            "",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    for (ident, elem, count, hval, dump_bytes) in arrays {
        let stride = wire.get(elem.as_str()).cloned().unwrap_or(0);
        let is_char = if elem == "char" { "true" } else { "false" };
        let is_handle = if elem == "Handle" { "true" } else { "false" };
        if count * stride != *dump_bytes {
            return Err(format!(
                "field array {ident}: {count} x {stride} bytes != dump-declared {dump_bytes} bytes"
            ));
        }
        lines.push(format!(
            "template <> struct FieldArrayTrait<FieldArrayId::{ident}> {{ using Element = {elem}; static constexpr uint32_t kCount = {count}; static constexpr uint32_t kStride = {stride}; static constexpr uint32_t kBytes = {b}; static constexpr uint32_t kDumpBytes = {dump_bytes}; static constexpr uint32_t kHash = 0x{hval:08X}u; static constexpr bool kKnown = true; static constexpr bool kIsCharArray = {is_char}; static constexpr bool kHandleWire = {is_handle}; }};",
            b = count * stride
        ));
        lines.push(format!(
            "static_assert(FieldArrayTrait<FieldArrayId::{ident}>::kCount * FieldArrayTrait<FieldArrayId::{ident}>::kStride == FieldArrayTrait<FieldArrayId::{ident}>::kDumpBytes, \"field array size drifted from the dump\");"
        ));
        if elem == "Handle" {
            lines.push(format!(
                "static_assert(FieldArrayTrait<FieldArrayId::{ident}>::kStride == sizeof(CHandle) && sizeof(FieldArrayTrait<FieldArrayId::{ident}>::Element) == sizeof(Handle), \"CHandle[N] must keep a 4-byte wire stride\");"
            ));
        } else {
            lines.push(format!(
                "static_assert(sizeof(FieldArrayTrait<FieldArrayId::{ident}>::Element) == FieldArrayTrait<FieldArrayId::{ident}>::kStride);"
            ));
        }
    }
    lines.extend([
        "".to_string(),
        "} // namespace dota::schema".to_string(),
        "".to_string(),
    ]);
    Ok(lines.join("\n"))
}

fn render_schema_blobs(
    banner: &str,
    blob_sizes_by_name: &HashMap<String, OrderIntCounter>,
    blob_comments: &HashMap<String, OrderCounter>,
    scalar_idents: &HashSet<String>,
    string_kinds: &HashMap<String, String>,
    win_macros: &HashSet<String>,
) -> String {
    let mut entries: Vec<(String, i64, String)> = Vec::new();
    let mut fnames: Vec<&String> = blob_sizes_by_name.keys().collect();
    fnames.sort();
    for fname in fnames {
        let ident = crate::classes::schema_field_ident(fname, win_macros);
        if scalar_idents.contains(&ident) {
            continue;
        }
        let sizes = &blob_sizes_by_name[fname];
        let size = sizes.max_by_count().unwrap_or(0);
        let comment = blob_comments
            .get(fname)
            .and_then(|h| h.most_common())
            .unwrap_or_default();
        entries.push((ident, size, blob_kind(&comment, string_kinds)));
    }
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Opaque FIELD_BLOB overlays.".to_string(),
        "// Every BLOB > 8 bytes gets an exact-size byte overlay (BlobBytes<Name>)".to_string(),
        "// and a coarse kind (vector / string / KeyValues / opaque) so plugins".to_string(),
        "// never hardcode a byte count. CUtlVector headers decode to".to_string(),
        "// schema::UtlVectorHeader (data pointer + counts).".to_string(),
        String::new(),
        "#include \"dota/field_traits.hpp\"".to_string(),
        "#include \"dota/generated/schema_fields.gen.hpp\"".to_string(),
        "#include <cstdint>".to_string(),
        String::new(),
        "namespace dota::schema {".to_string(),
        String::new(),
    ];
    for (ident, size, kind) in &entries {
        lines.push(format!(
            "template <> struct BlobTrait<blob::{ident}> {{ static constexpr uint32_t kSize = {size}; static constexpr bool kKnown = true; static constexpr BlobKind kKind = BlobKind::{kind}; }};"
        ));
    }
    lines.extend([
        "".to_string(),
        "} // namespace dota::schema".to_string(),
        "".to_string(),
    ]);
    lines.join("\n")
}

fn render_schema_strings(
    banner: &str,
    arrays: &[ArrayRow],
    resolved: &[ResolvedField],
    comment_hints: &HashMap<String, OrderCounter>,
    blob_sizes_by_name: &HashMap<String, OrderIntCounter>,
    blob_comments: &HashMap<String, OrderCounter>,
    string_kinds: &HashMap<String, String>,
    win_macros: &HashSet<String>,
) -> Result<String, String> {
    // (kind, inline_s, cap, inline, name) by hash.
    let mut entries: HashMap<u32, (String, String, i64, bool, String)> = HashMap::new();
    let mut add_entry =
        |hval: u32, kind: &str, cap: i64, inline: bool, name: String| -> Result<(), String> {
            if let Some(prev) = entries.get(&hval) {
                if prev.4 != name {
                    return Err(format!(
                        "string-field hash collision: {} and {name} share 0x{hval:08x}",
                        prev.4
                    ));
                }
                return Ok(());
            }
            entries.insert(
                hval,
                (
                    kind.to_string(),
                    if inline {
                        "true".to_string()
                    } else {
                        "false".to_string()
                    },
                    cap,
                    inline,
                    name,
                ),
            );
            Ok(())
        };
    let best_hint =
        |hints: Option<&OrderCounter>| -> Option<String> { hints.and_then(|h| h.most_common()) };
    for (ident, elem, count, hval, _dump_bytes) in arrays {
        if elem == "char" {
            add_entry(*hval, "CharArray", *count, true, ident.clone())?;
        }
    }
    {
        let mut fnames: Vec<&String> = blob_sizes_by_name.keys().collect();
        fnames.sort();
        for fname in fnames {
            let hints = match blob_comments.get(fname) {
                Some(h) => h,
                None => continue,
            };
            let top = match best_hint(Some(hints)) {
                Some(t) => t,
                None => continue,
            };
            let kind = match string_kinds.get(&comment_head(&top)) {
                Some(k) => k.clone(),
                None => continue,
            };
            let sizes = &blob_sizes_by_name[fname];
            let cap = sizes.max_by_count().unwrap_or(0);
            add_entry(
                crate::fnv1a_32(fname),
                &kind,
                cap,
                false,
                crate::classes::schema_field_ident(fname, win_macros),
            )?;
        }
    }
    for (_ident, hval, _cpp_ty, fname, _fqn) in resolved {
        let top = match best_hint(comment_hints.get(fname)) {
            Some(t) => t,
            None => continue,
        };
        let kind = match string_kinds.get(&comment_head(&top)) {
            Some(k) => k.clone(),
            None => continue,
        };
        let cap = blob_sizes_by_name
            .get(fname)
            .and_then(|sizes| sizes.max_by_count())
            .unwrap_or(0);
        add_entry(
            *hval,
            &kind,
            cap,
            false,
            crate::classes::schema_field_ident(fname, win_macros),
        )?;
    }
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Engine string/KV field identity.".to_string(),
        "// identity. Keyed by schema field hash (uint32_t), so it works for".to_string(),
        "// FieldId, FieldArrayId and blob::* names alike.".to_string(),
        "//".to_string(),
        "// Inline `char[N]` arrays (m_sz/m_isz/m_str) are readable through".to_string(),
        "// CObject::ReadStringInto / ReadStringArrayInto. Pointer-backed engine".to_string(),
        "// strings (CUtlSymbolLarge, CUtlString, KeyValues, ...) keep the".to_string(),
        "// uintptr_t fallback: StringPointer() returns the raw pointer, the".to_string(),
        "// engine-side dereference stays outside this header-only facade.".to_string(),
        "//".to_string(),
        "// kCapacity semantics (two distinct meanings, see field_traits.hpp):".to_string(),
        "//   kInline == true  -> byte size of the inline char[N] buffer as".to_string(),
        "//                       authored in the dump (includes the NUL byte).".to_string(),
        "//                       ReadStringInto() allocates exactly this many".to_string(),
        "//                       bytes on its stack scratch and bounds the copy.".to_string(),
        "//   kInline == false -> largest blob byte size the dump observed for".to_string(),
        "//                       this field's carrier (CUtlString/CUtlSymbolLarge/".to_string(),
        "//                       KeyValues/...). Informational only: it is NOT a".to_string(),
        "//                       string length and NOT a storage guarantee; the".to_string(),
        "//                       dereferenced string lives in engine memory.".to_string(),
        "//   0 means the dump reported no size (either kind); never treat 0 as".to_string(),
        "//   \"unbounded string\" - inline buffers always carry a non-zero N or".to_string(),
        "//   they would not be emitted as CharArray.".to_string(),
        String::new(),
        "#include \"dota/field_traits.hpp\"".to_string(),
        "#include <cstdint>".to_string(),
        String::new(),
        "namespace dota::schema {".to_string(),
        String::new(),
    ];
    let mut hvals: Vec<u32> = entries.keys().cloned().collect();
    hvals.sort();
    for hval in hvals {
        let (kind, inline_s, cap, _inline, name) = &entries[&hval];
        lines.push(format!(
            "template <> struct StringFieldTrait<0x{hval:08X}u> {{ static constexpr bool kKnown = true; static constexpr StringKind kKind = StringKind::{kind}; static constexpr uint32_t kCapacity = {cap}; static constexpr uint32_t kHash = 0x{hval:08X}u; static constexpr bool kInline = {inline_s}; }}; // {name}"
        ));
    }
    lines.extend([
        "".to_string(),
        "} // namespace dota::schema".to_string(),
        "".to_string(),
    ]);
    Ok(lines.join("\n"))
}

/// Rewrite suggested-alias reasons with FieldId binding info.
pub fn enrich_suggested(suggested_input: &str, bound: &HashMap<String, Vec<String>>) -> String {
    let mut fqns: Vec<String> = Vec::new();
    for ln in suggested_input.split('\n') {
        let s = ln.trim();
        if s.is_empty() || s.starts_with('#') {
            continue;
        }
        fqns.push(s.split('#').next().unwrap_or("").trim().to_string());
    }
    fqns.sort();
    fqns.dedup();
    let mut lines = vec![
        "# Suggested dota::Enum aliases for manual curation into".to_string(),
        "# sdk/include/dota/enum_aliases.hpp. This file is NEVER included".to_string(),
        "# by codegen output; promote a line only after human review.".to_string(),
        "# Format: <FQN>  # <reason>".to_string(),
        String::new(),
    ];
    for fqn in fqns {
        let reason = match bound.get(&fqn) {
            Some(fields) if !fields.is_empty() => {
                let mut shown = fields.clone();
                shown.sort();
                let shown: Vec<String> = shown.into_iter().take(5).collect();
                let extra = if fields.len() > 5 {
                    format!(" +{} more", fields.len() - 5)
                } else {
                    String::new()
                };
                format!(
                    "bound by {} FieldIds ({}{})",
                    fields.len(),
                    shown.join(", "),
                    extra
                )
            }
            _ if fqn.contains(".schema_enum::server::")
                || fqn.contains(".schema_enum::shared::") =>
            {
                "gameplay schema enum, no FieldId bound yet".to_string()
            }
            _ if fqn.contains(".schema_enum::client::") => {
                "client schema enum, no FieldId bound yet".to_string()
            }
            _ => "engine module enum, no FieldId bound yet".to_string(),
        };
        lines.push(format!("{fqn}  # {reason}"));
    }
    lines.push(String::new());
    lines.join("\n")
}

/// Byte-exact `protobuf_fields.gen.hpp`, or None when the dump has no
/// `_protobuf` inputs (mirrors the warn+skip path: never emit emptiness).
pub fn render_protobuf_fields(banner: &str, dump_dir: &str) -> Option<String> {
    let mut pb_files: Vec<(String, String)> = Vec::new();
    for sub in ["sdk/client/_protobuf", "sdk/server/_protobuf"] {
        let dir = format!("{dump_dir}/{sub}");
        let entries = match std::fs::read_dir(&dir) {
            Ok(e) => e,
            Err(_) => continue,
        };
        let mut files: Vec<(String, String)> = Vec::new();
        for e in entries.flatten() {
            let p = e.path();
            if p.is_file() && p.extension().map(|x| x == "hpp").unwrap_or(false) {
                if let Some(n) = p.file_name().and_then(|x| x.to_str()) {
                    files.push((n.to_string(), p.to_string_lossy().replace('\\', "/")));
                }
            }
        }
        files.sort();
        let seen: HashSet<String> = pb_files.iter().map(|(n, _)| n.clone()).collect();
        for (n, p) in files {
            if !seen.contains(&n) {
                pb_files.push((n, p));
            }
        }
    }
    if pb_files.is_empty() {
        return None;
    }
    pb_files.sort_by(|a, b| a.0.cmp(&b.0));
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// ALL protobuf message field constants.".to_string(),
        String::new(),
        "namespace dota::proto {".to_string(),
        String::new(),
    ];
    let mut seen_ns: HashSet<String> = HashSet::new();
    for (_, path) in &pb_files {
        let text = match std::fs::read(path) {
            Ok(b) => crate::vpk::decode_ignore(&b),
            Err(_) => continue,
        };
        for (ns_name, body) in find_fields_namespaces(&text) {
            if !seen_ns.insert(ns_name.clone()) {
                continue;
            }
            let mut consts: Vec<(String, String)> = Vec::new();
            let mut used_c: HashSet<String> = HashSet::new();
            for (cname, cval) in find_constexpr_ints(&body) {
                let mut safe_c = crate::ident::sanitize_ident(&cname);
                while !used_c.insert(safe_c.clone()) {
                    safe_c.push('_');
                }
                consts.push((safe_c, cval));
            }
            if consts.is_empty() {
                continue;
            }
            lines.push(format!("namespace {ns_name} {{"));
            for (safe_c, cval) in &consts {
                lines.push(format!("    inline constexpr int {safe_c} = {cval};"));
            }
            lines.push(format!("}} // namespace {ns_name}"));
            lines.push(String::new());
        }
    }
    lines.extend(["} // namespace dota::proto".to_string(), "".to_string()]);
    Some(lines.join("\n"))
}

/// `namespace <X_fields> { ... }` spans (non-greedy to first `}`).
fn find_fields_namespaces(text: &str) -> Vec<(String, String)> {
    let b = text.as_bytes();
    let mut out = Vec::new();
    let mut i = 0usize;
    while i + 9 <= b.len() {
        if &b[i..i + 9] == b"namespace"
            && (i == 0 || !is_word_byte(b[i - 1]))
            && (i + 9 >= b.len() || !is_word_byte(b[i + 9]))
        {
            let mut j = i + 9;
            while j < b.len() && b[j].is_ascii_whitespace() {
                j += 1;
            }
            let ns = j;
            while j < b.len() && (b[j].is_ascii_alphanumeric() || b[j] == b'_') {
                j += 1;
            }
            let name = text[ns..j].to_string();
            let mut k = j;
            while k < b.len() && b[k].is_ascii_whitespace() {
                k += 1;
            }
            if name.ends_with("_fields") && k < b.len() && b[k] == b'{' {
                if let Some(end) = text[k..].find('}') {
                    out.push((name, text[k + 1..k + end].to_string()));
                    i = k + end + 1;
                    continue;
                }
            }
        }
        i += 1;
    }
    out
}

/// `constexpr int <Name> = <int>;` rows.
fn find_constexpr_ints(body: &str) -> Vec<(String, String)> {
    let b = body.as_bytes();
    let mut out = Vec::new();
    let mut i = 0usize;
    while i + 9 <= b.len() {
        if &b[i..i + 9] == b"constexpr"
            && (i == 0 || !is_word_byte(b[i - 1]))
            && (i + 9 >= b.len() || !is_word_byte(b[i + 9]))
        {
            let mut j = i + 9;
            while j < b.len() && b[j].is_ascii_whitespace() {
                j += 1;
            }
            if body[j..].starts_with("int") && (j + 3 >= b.len() || !is_word_byte(b[j + 3])) {
                j += 3;
                while j < b.len() && b[j].is_ascii_whitespace() {
                    j += 1;
                }
                let ns = j;
                while j < b.len() && (b[j].is_ascii_alphanumeric() || b[j] == b'_') {
                    j += 1;
                }
                if ns < j {
                    let name = body[ns..j].to_string();
                    while j < b.len() && b[j].is_ascii_whitespace() {
                        j += 1;
                    }
                    if j < b.len() && b[j] == b'=' {
                        j += 1;
                        while j < b.len() && b[j].is_ascii_whitespace() {
                            j += 1;
                        }
                        let vs = j;
                        if j < b.len() && b[j] == b'-' {
                            j += 1;
                        }
                        while j < b.len() && b[j].is_ascii_digit() {
                            j += 1;
                        }
                        let valid = vs < j && !(j - vs == 1 && b[vs] == b'-');
                        if valid {
                            let val = body[vs..j].to_string();
                            while j < b.len() && b[j].is_ascii_whitespace() {
                                j += 1;
                            }
                            if j < b.len() && b[j] == b';' {
                                out.push((name, val));
                                i = j + 1;
                                continue;
                            }
                        }
                    }
                }
            }
        }
        i += 1;
    }
    out
}
