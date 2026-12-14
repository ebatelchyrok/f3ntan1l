//! Shared class-header machinery: schema field parsing, method naming,
//! special accessors + uniform aliases, base classification, sharding.
//!
//! Curated helpers for the class-header pipeline. Curated
//! tables (type maps, prefixes, reserved sets, uniform alias specs) come
//! from the CUE `classTables` export; the matching heuristics stay inline.

use crate::ident;
use std::collections::{HashMap, HashSet};

#[derive(Debug, Clone)]
pub struct SchemaFieldDef {
    pub raw_name: String,
    pub cpp_type: String,
}

#[derive(Debug, serde::Deserialize)]
pub struct SchemaTypeMap {
    pub from: String,
    pub to: String,
}

#[derive(Debug, serde::Deserialize)]
pub struct BlobType {
    pub size: i64,
    #[serde(rename = "type")]
    pub type_: String,
}

#[derive(Debug, serde::Deserialize)]
pub struct LuaBehaviorFlag {
    pub from: String,
    pub to: String,
}

#[derive(Debug, serde::Deserialize)]
#[serde(rename_all = "camelCase")]
pub struct UniformAlias {
    pub alias: String,
    pub rtype: String,
    pub zero: String,
    pub candidates: Vec<String>,
    pub banned: Vec<String>,
}

#[derive(Debug, serde::Deserialize)]
#[serde(rename_all = "camelCase")]
pub struct ClassTables {
    pub schema_types: Vec<SchemaTypeMap>,
    pub field_prefixes: Vec<String>,
    pub sdk_type_names: Vec<String>,
    pub cpp_win_macros: Vec<String>,
    pub ability_base_reserved: Vec<String>,
    pub item_base_reserved: Vec<String>,
    pub modifier_base_reserved: Vec<String>,
    pub hero_base_reserved: Vec<String>,
    pub blob_types: Vec<BlobType>,
    pub uniform_aliases: Vec<UniformAlias>,
    pub lua_behavior_flags: Vec<LuaBehaviorFlag>,
}

pub fn merge_fields(dst: &mut Vec<SchemaFieldDef>, src: &[SchemaFieldDef]) {
    let mut seen: HashSet<String> = dst.iter().map(|f| f.raw_name.clone()).collect();
    for f in src {
        if seen.insert(f.raw_name.clone()) {
            dst.push(f.clone());
        }
    }
}

/// Mirror of `_comment_size`: trailing ` (N)` of a FIELD comment.
pub(crate) fn comment_size(comment: Option<&str>) -> Option<i32> {
    let c = comment?;
    let c = c.trim_end();
    if !c.ends_with(')') {
        return None;
    }
    let open = c.rfind('(')?;
    c[open + 1..c.len() - 1].trim().parse::<i32>().ok()
}

/// Mirror of `_comment_array_shape`: `...[N][M] (total)` -> (count, total).
pub(crate) fn comment_array_shape(comment: Option<&str>) -> Option<(i64, i32)> {
    let size = comment_size(comment)?;
    let c = comment.unwrap_or("").trim_end();
    // Strip the trailing "(N)".
    let close = c.rfind(')')?;
    let open = c[..close].rfind('(')?;
    let mut dims = c[..open].trim_end().to_string();
    let mut count: i64 = 1;
    let mut any = false;
    while dims.ends_with(']') {
        let o = dims.rfind('[')?;
        let n: i64 = dims[o + 1..dims.len() - 1].parse().ok()?;
        count *= n;
        any = true;
        dims = dims[..o].trim_end().to_string();
    }
    if any {
        Some((count, size))
    } else {
        None
    }
}

fn is_word_start(b: &[u8], i: usize) -> bool {
    i == 0 || !(b[i - 1] as char).is_ascii_alphanumeric() && b[i - 1] != b'_'
}

/// Mirror of `parse_schema_fields`: `FIELD(m_x, T); // comment` rows with
/// scalar type mapping (array-shaped comments skipped), then
/// `FIELD_BLOB(m_x, N)` rows for known small sizes.
pub fn parse_schema_fields(text: &str, t: &ClassTables) -> Vec<SchemaFieldDef> {
    let type_map: HashMap<&str, &str> = t
        .schema_types
        .iter()
        .map(|e| (e.from.as_str(), e.to.as_str()))
        .collect();
    let blob_map: HashMap<i64, &str> = t
        .blob_types
        .iter()
        .map(|e| (e.size, e.type_.as_str()))
        .collect();
    let b = text.as_bytes();
    let mut out: Vec<SchemaFieldDef> = Vec::new();
    let mut seen: HashSet<String> = HashSet::new();
    let mut i = 0usize;
    while i + 6 < b.len() {
        if &b[i..i + 6] == b"FIELD(" && is_word_start(b, i) {
            let mut j = i + 6;
            // `(m_\w+)` captured whole, like the Python group.
            let ns = j;
            while j < b.len() && ((b[j] as char).is_ascii_alphanumeric() || b[j] == b'_') {
                j += 1;
            }
            let fname = &text[ns..j];
            if !(fname.starts_with("m_") && fname.len() > 2) {
                i += 1;
                continue;
            }
            while j < b.len() && (b[j] as char).is_whitespace() {
                j += 1;
            }
            if b.get(j) != Some(&b',') {
                i += 1;
                continue;
            }
            j += 1;
            while j < b.len() && (b[j] as char).is_whitespace() {
                j += 1;
            }
            // Type runs to the matching close paren (no nesting in practice).
            if let Some(rel) = text[j..].find(')') {
                let ftype = text[j..j + rel].trim().to_string();
                j += rel + 1;
                while j < b.len() && (b[j] == b' ' || b[j] == b'\t') {
                    j += 1;
                }
                if b.get(j) != Some(&b';') {
                    i += 1;
                    continue;
                }
                j += 1;
                while j < b.len() && (b[j] == b' ' || b[j] == b'\t') {
                    j += 1;
                }
                let mut comment: Option<String> = None;
                if j + 1 < b.len() && b[j] == b'/' && b[j + 1] == b'/' {
                    j += 2;
                    while j < b.len() && (b[j] == b' ' || b[j] == b'\t') {
                        j += 1;
                    }
                    let cs = j;
                    while j < b.len() && b[j] != b'\n' {
                        j += 1;
                    }
                    comment = Some(text[cs..j].to_string());
                }
                if !seen.contains(fname) {
                    if comment_array_shape(comment.as_deref()).is_some() {
                        seen.insert(fname.to_string());
                    } else if let Some(mapped) = type_map.get(ftype.as_str()) {
                        seen.insert(fname.to_string());
                        out.push(SchemaFieldDef {
                            raw_name: fname.to_string(),
                            cpp_type: mapped.to_string(),
                        });
                    }
                }
                i = j;
                continue;
            }
        }
        i += 1;
    }
    // FIELD_BLOB pass.
    let mut i = 0usize;
    while i + 11 < b.len() {
        if &b[i..i + 11] == b"FIELD_BLOB(" && is_word_start(b, i) {
            let mut j = i + 11;
            let ns = j;
            while j < b.len() && ((b[j] as char).is_ascii_alphanumeric() || b[j] == b'_') {
                j += 1;
            }
            let fname = &text[ns..j];
            if !(fname.starts_with("m_") && fname.len() > 2) {
                i += 1;
                continue;
            }
            while j < b.len() && (b[j] as char).is_whitespace() {
                j += 1;
            }
            if b.get(j) != Some(&b',') {
                i += 1;
                continue;
            }
            j += 1;
            while j < b.len() && (b[j] as char).is_whitespace() {
                j += 1;
            }
            let ds = j;
            while j < b.len() && (b[j] as char).is_ascii_digit() {
                j += 1;
            }
            if ds < j {
                if let Ok(size) = text[ds..j].parse::<i64>() {
                    if !seen.contains(fname) {
                        if let Some(mapped) = blob_map.get(&size) {
                            seen.insert(fname.to_string());
                            out.push(SchemaFieldDef {
                                raw_name: fname.to_string(),
                                cpp_type: mapped.to_string(),
                            });
                        }
                    }
                }
            }
            i = j;
            continue;
        }
        i += 1;
    }
    out
}

/// Mirror of `pick_unique_method`: reserved/keyword/used/digit guard with a
/// `m_`-stripped `Field_`-style fallback, then `_2` suffixing.
pub fn pick_unique_method(
    cand: &str,
    fallback_prefix: &str,
    reserved: &HashSet<String>,
    used: &mut HashSet<String>,
    raw_hint: &str,
) -> String {
    let mut c = cand.to_string();
    if reserved.contains(&c)
        || ident::is_cpp_keyword_or_macro(&c)
        || used.contains(&c)
        || c.starts_with(|ch: char| ch.is_ascii_digit())
    {
        let stripped = raw_hint.strip_prefix("m_").unwrap_or(raw_hint);
        let parts: Vec<&str> = stripped.split('_').filter(|p| !p.is_empty()).collect();
        c = if parts.is_empty() {
            format!("{fallback_prefix}{raw_hint}")
        } else {
            let mut s = String::new();
            for p in parts {
                let mut ch = p.chars();
                if let Some(f) = ch.next() {
                    s.extend(f.to_uppercase());
                    s.push_str(ch.as_str());
                }
            }
            format!("{fallback_prefix}{s}")
        };
    }
    let base = c.clone();
    let mut idx = 2u32;
    while reserved.contains(&c) || ident::is_cpp_keyword_or_macro(&c) || used.contains(&c) {
        c = format!("{base}_{idx}");
        idx += 1;
    }
    used.insert(c.clone());
    c
}

/// Mirror of `field_to_method_name`: strip one Hungarian prefix, PascalCase,
/// then unique-ify.
pub fn field_to_method_name(
    raw_name: &str,
    extra_reserved: &HashSet<String>,
    used: &mut HashSet<String>,
    prefixes: &[String],
) -> String {
    let mut s = raw_name;
    for p in prefixes {
        if s.starts_with(p.as_str()) && s.len() > p.len() {
            s = &s[p.len()..];
            break;
        }
    }
    let parts: Vec<&str> = s.split('_').filter(|p| !p.is_empty()).collect();
    let cand = if parts.is_empty() {
        format!("Field_{raw_name}")
    } else {
        let mut c = String::new();
        for p in parts {
            let mut ch = p.chars();
            if let Some(f) = ch.next() {
                c.extend(f.to_uppercase());
                c.push_str(ch.as_str());
            }
        }
        c
    };
    pick_unique_method(&cand, "Field_", extra_reserved, used, raw_name)
}

/// Mirror of `schema_field_ident`: `FieldId` member, `_`-suffixed on clash
/// with Windows macros.
pub fn schema_field_ident(raw_name: &str, win_macros: &HashSet<String>) -> String {
    if win_macros.contains(raw_name) {
        format!("{raw_name}_")
    } else {
        raw_name.to_string()
    }
}

/// Mirror of `emit_schema_methods`: typed `ReadField` getters with doc names.
pub fn emit_schema_methods(
    fields: &[SchemaFieldDef],
    base_reserved: &HashSet<String>,
    used: &mut HashSet<String>,
    win_macros: &HashSet<String>,
    prefixes: &[String],
    indent: &str,
) -> Vec<String> {
    let mut lines = Vec::new();
    for f in fields {
        let mname = field_to_method_name(&f.raw_name, base_reserved, used, prefixes);
        let ident = schema_field_ident(&f.raw_name, win_macros);
        lines.push(format!(
            "{indent}{} {mname}() const noexcept {{ return ReadField<{}>(schema::FieldId::{ident}); }} // {}",
            f.cpp_type, f.cpp_type, f.raw_name
        ));
    }
    lines
}

/// Three-pass member lookup for uniform aliases: exact, `_`-affix, substring.
fn uniform_pick(present: &[&str], wants: &[String], banned: &[String]) -> Option<String> {
    let lowered: Vec<(&str, String)> = present.iter().map(|m| (*m, m.to_lowercase())).collect();
    for want in wants {
        let w = want.to_lowercase();
        for (member, low) in &lowered {
            if *low == w && !banned.iter().any(|b| low.contains(b)) {
                return Some(member.to_string());
            }
        }
    }
    for want in wants {
        let w = want.to_lowercase();
        for (member, low) in &lowered {
            if (low.starts_with(&format!("{w}_")) || low.ends_with(&format!("_{w}")))
                && !banned.iter().any(|b| low.contains(b))
            {
                return Some(member.to_string());
            }
        }
    }
    for want in wants {
        let w = want.to_lowercase();
        for (member, low) in &lowered {
            if low.contains(&w) && !banned.iter().any(|b| low.contains(b)) {
                return Some(member.to_string());
            }
        }
    }
    None
}

/// Mirror of `emit_uniform_data_aliases`: same native-surface aliases with
/// zero fallbacks so every class compiles the identical surface.
pub fn emit_uniform_data_aliases(
    sp_keys: &[String],
    sp_str_to_enum: &HashMap<String, String>,
    used: &mut HashSet<String>,
    aliases: &[UniformAlias],
    indent: &str,
) -> Vec<String> {
    let mut present: Vec<&str> = Vec::new();
    let mut seen_members: HashSet<&str> = HashSet::new();
    for sp in sp_keys {
        if let Some(member) = sp_str_to_enum.get(sp) {
            if seen_members.insert(member.as_str()) {
                present.push(member.as_str());
            }
        }
    }
    let mut lines = Vec::new();
    for spec in aliases {
        if used.contains(&spec.alias) {
            continue;
        }
        used.insert(spec.alias.clone());
        let hit = uniform_pick(&present, &spec.candidates, &spec.banned);
        match hit {
            Some(member) => lines.push(format!(
                "{indent}{} {}(int32_t lvl = -1) const noexcept {{ return ReadSpecial<{}>(SpecialKey::{member}, lvl); }}",
                spec.rtype, spec.alias, spec.rtype
            )),
            None => lines.push(format!(
                "{indent}{} {}(int32_t = -1) const noexcept {{ return {}; }}",
                spec.rtype, spec.alias, spec.zero
            )),
        }
    }
    lines
}

/// Domain value types (SAM-143/K6): a same-named special accessor hides the
/// type inside the class scope, so the accessor keeps its faithful name
/// while the return type is qualified
/// (`Special<dota::Damage> Damage()`, never `DamageValue()`).
pub const SPECIAL_DOMAIN_TYPES: &[&str] = &[
    "Damage", "Duration", "Distance", "Speed", "Mana", "Health", "Percent", "AngleDeg", "QAngle",
    "Vec2", "Vec3", "WorldPos",
];

/// `Special<T>` spelling for an inferred rtype: domain types qualify with
/// `dota::`, primitives pass through.
pub fn cpp_special_type(rtype: &str) -> String {
    if SPECIAL_DOMAIN_TYPES.contains(&rtype) {
        format!("dota::{rtype}")
    } else {
        rtype.to_string()
    }
}

/// One CUE semantic pin matched to an ability (SAM-143/K6): the `special`
/// raw key renders only as this method, never as a plain accessor.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct MatchedSemantic {
    pub method: String,
    pub special: String,
}

/// Match CUE semantic pins to one ability, fail-closed (SAM-143/K6): every
/// pin must name this ability and one of its specials, each special feeds
/// at most one method, and no pin may shadow a base member or another
/// special's plain accessor.
pub fn match_semantic_pins(
    raw_name: &str,
    specials: &[String],
    pins: &[crate::abilities::SemanticPin],
    method_reserved: &HashSet<String>,
) -> Result<Vec<MatchedSemantic>, String> {
    let mut out = Vec::new();
    let mut consumed: HashSet<&str> = HashSet::new();
    let mut methods: HashSet<&str> = HashSet::new();
    for p in pins.iter().filter(|p| p.ability == raw_name) {
        if !specials.iter().any(|s| s == &p.special) {
            return Err(format!(
                "semanticMethods: {}.{} names unknown special '{}'",
                p.ability, p.method, p.special
            ));
        }
        if p.method.is_empty()
            || !p
                .method
                .chars()
                .all(|c| c.is_ascii_alphanumeric() || c == '_')
            || p.method
                .starts_with(|c: char| c.is_ascii_digit() || c == '_')
            || ident::is_cpp_keyword_or_macro(&p.method)
        {
            return Err(format!(
                "semanticMethods: {}.{} is not a usable method name",
                p.ability, p.method
            ));
        }
        if method_reserved.contains(&p.method) {
            return Err(format!(
                "semanticMethods: {}.{} hides a base member",
                p.ability, p.method
            ));
        }
        if !methods.insert(p.method.as_str()) {
            return Err(format!(
                "semanticMethods: {}.{} names two specials",
                p.ability, p.method
            ));
        }
        if !consumed.insert(p.special.as_str()) {
            return Err(format!(
                "semanticMethods: {} consumes '{}' twice",
                p.ability, p.special
            ));
        }
        for other in specials {
            if other != &p.special && ident::to_pascal(other) == p.method {
                return Err(format!(
                    "semanticMethods: {}.{} shadows the '{}' accessor",
                    p.ability, p.method, other
                ));
            }
        }
        out.push(MatchedSemantic {
            method: p.method.clone(),
            special: p.special.clone(),
        });
    }
    Ok(out)
}

/// SAM-143/K6 ability accessors: one `Special<T>` per SpecialKey, semver
/// semantic methods in place of their consumed specials, no `Value` tails
/// (type conflicts qualify the return type instead), no `Special_*`
/// aliases, no stub block — a missing meaning is a missing method.
#[allow(clippy::too_many_arguments)]
pub fn emit_ability_specials(
    sp_keys: &[String],
    sp_str_to_enum: &HashMap<String, String>,
    used: &mut HashSet<String>,
    base_reserved: &HashSet<String>,
    infer: &dyn Fn(&str) -> String,
    semantics: &[MatchedSemantic],
    doc_lines: &HashMap<String, String>,
    indent: &str,
) -> Vec<String> {
    let mut lines = Vec::new();
    for sp in sp_keys {
        let member = match sp_str_to_enum.get(sp) {
            Some(m) => m.clone(),
            None => continue,
        };
        let ctype = cpp_special_type(&infer(sp));
        let data = format!("k{member}Data");
        if let Some(sem) = semantics.iter().find(|s| s.special == *sp) {
            if let Some(d) = doc_lines.get(sp) {
                lines.push(format!("{indent}/// {d}"));
            }
            lines.push(format!(
                "{indent}Special<{ctype}> {method}() const noexcept {{ return Special<{ctype}>{{h_, &{data}}}; }}",
                method = sem.method,
            ));
            used.insert(sem.method.clone());
            continue;
        }
        let mut name = ident::to_pascal(sp);
        if name.is_empty() {
            name = format!("Special_{}", ident::sanitize_ident(sp));
        }
        let type_like = SPECIAL_DOMAIN_TYPES.contains(&name.as_str());
        if (!type_like && base_reserved.contains(&name))
            || ident::is_cpp_keyword_or_macro(&name)
            || used.contains(&name)
            || name.starts_with(|c: char| c.is_ascii_digit())
        {
            // Hides a base member or ties in-class: legacy numeric tail.
            // Never fires on real KV (per-ability raws are distinct); kept
            // so the header stays complete come what may.
            let base = name.clone();
            let mut idx = 2u32;
            while (!type_like && base_reserved.contains(&name))
                || ident::is_cpp_keyword_or_macro(&name)
                || used.contains(&name)
            {
                name = format!("{base}_{idx}");
                idx += 1;
            }
        }
        used.insert(name.clone());
        if let Some(d) = doc_lines.get(sp) {
            lines.push(format!("{indent}/// {d}"));
        }
        lines.push(format!(
            "{indent}Special<{ctype}> {name}() const noexcept {{ return Special<{ctype}>{{h_, &{data}}}; }}"
        ));
    }
    lines
}

/// Mirror of `emit_special_methods`: one typed accessor per SpecialKey plus
/// deprecated `Special_*` aliases and the uniform alias surface.
#[allow(clippy::too_many_arguments)]
pub fn emit_special_methods(
    sp_keys: &[String],
    sp_str_to_enum: &HashMap<String, String>,
    used: &mut HashSet<String>,
    base_reserved: &HashSet<String>,
    infer: &dyn Fn(&str) -> String,
    canonical_by_key: Option<HashMap<String, (String, String)>>,
    aliases: &[UniformAlias],
    indent: &str,
) -> Vec<String> {
    let mut lines = Vec::new();
    let mut key_to_canon: HashMap<String, (String, String)> = canonical_by_key.unwrap_or_default();
    let mut old_used: HashSet<String> = used.clone();
    for sp in sp_keys {
        let enum_member = match sp_str_to_enum.get(sp) {
            Some(m) => m.clone(),
            None => continue,
        };
        let rtype = infer(sp);
        let cand = {
            let p = ident::to_pascal(sp);
            if p.is_empty() {
                format!("Special_{}", ident::sanitize_ident(sp))
            } else {
                p
            }
        };
        let old_name = pick_unique_method(&cand, "Special_", base_reserved, &mut old_used, sp);
        if let Some((canon_name, _)) = key_to_canon.get(&enum_member).cloned() {
            if old_name != canon_name {
                lines.push(format!(
                    "{indent}[[deprecated(\"Use {canon_name}()\")]] {rtype} {old_name}(int32_t lvl = -1) const noexcept {{ return ReadSpecial<{rtype}>(SpecialKey::{enum_member}, lvl); }}"
                ));
            }
            continue;
        }
        let mut new_cand = cand;
        if base_reserved.contains(&new_cand)
            || ident::is_cpp_keyword_or_macro(&new_cand)
            || used.contains(&new_cand)
            || new_cand.starts_with(|c: char| c.is_ascii_digit())
        {
            new_cand.push_str("Value");
        }
        let new_name = pick_unique_method(&new_cand, "Special_", base_reserved, used, sp);
        key_to_canon.insert(enum_member.clone(), (new_name.clone(), rtype.clone()));
        lines.push(format!(
            "{indent}{rtype} {new_name}(int32_t lvl = -1) const noexcept {{ return ReadSpecial<{rtype}>(SpecialKey::{enum_member}, lvl); }}"
        ));
        // The legacy Special_* spelling survives as a deprecated alias next
        // to the canonical row (same iteration, not a second key).
        if old_name != new_name {
            lines.push(format!(
                "{indent}[[deprecated(\"Use {new_name}()\")]] {rtype} {old_name}(int32_t lvl = -1) const noexcept {{ return ReadSpecial<{rtype}>(SpecialKey::{enum_member}, lvl); }}"
            ));
        }
    }
    lines.extend(emit_uniform_data_aliases(
        sp_keys,
        sp_str_to_enum,
        used,
        aliases,
        indent,
    ));
    lines
}

/// Mirror of `classify_ability_base` over DOTA_ABILITY_BEHAVIOR_* flags.
pub fn classify_ability_base(behaviors: &HashSet<String>, is_item: bool) -> &'static str {
    let has = |f: &str| behaviors.contains(f);
    let unit = has("DOTA_ABILITY_BEHAVIOR_UNIT_TARGET");
    let point = has("DOTA_ABILITY_BEHAVIOR_POINT");
    let auto = has("DOTA_ABILITY_BEHAVIOR_AUTOCAST");
    let toggle = has("DOTA_ABILITY_BEHAVIOR_TOGGLE");
    let no_target = has("DOTA_ABILITY_BEHAVIOR_NO_TARGET");
    if has("DOTA_ABILITY_BEHAVIOR_VECTOR_TARGETING") {
        return if is_item {
            "CVectorTargetItem"
        } else {
            "CVectorTargetAbility"
        };
    }
    if unit && point {
        return if is_item {
            "CTargetedPointOrUnitItem"
        } else {
            "CTargetedPointOrUnitAbility"
        };
    }
    if auto && unit && !is_item {
        return "CAutoCastAbility";
    }
    if unit {
        return if is_item {
            "CTargetedUnitItem"
        } else {
            "CTargetedUnitAbility"
        };
    }
    if point {
        return if is_item {
            "CTargetedPointItem"
        } else {
            "CTargetedPointAbility"
        };
    }
    if toggle {
        return if is_item {
            "CToggleItem"
        } else {
            "CToggleAbility"
        };
    }
    if no_target {
        return if is_item {
            "CNoTargetItem"
        } else {
            "CNoTargetAbility"
        };
    }
    if is_item {
        "CPassiveItem"
    } else {
        "CAbilityBase"
    }
}

pub const ABILITY_SHARD_LINES: usize = 2000;

/// Mirror of `pack_ability_shards`: per-group line-budget sharding.
pub fn pack_ability_shards(
    groups: &[(String, Vec<(String, Vec<String>)>)],
) -> Vec<(String, Vec<(String, Vec<String>)>)> {
    let mut packed: Vec<(String, Vec<(String, Vec<String>)>)> = Vec::new();
    for (gkey, entries) in groups {
        let mut shard: Vec<(String, Vec<String>)> = Vec::new();
        let mut shard_lines = 0usize;
        let mut shard_idx = 1u32;
        for (cls, body) in entries {
            let cost = body.len() + 2;
            if !shard.is_empty() && shard_lines + cost > ABILITY_SHARD_LINES {
                let name = if shard_idx == 1 {
                    gkey.clone()
                } else {
                    format!("{gkey}__{shard_idx}")
                };
                packed.push((name, std::mem::take(&mut shard)));
                shard_lines = 0;
                shard_idx += 1;
            }
            shard_lines += cost;
            shard.push((cls.clone(), body.clone()));
        }
        if !shard.is_empty() {
            let name = if shard_idx == 1 {
                gkey.clone()
            } else {
                format!("{gkey}__{shard_idx}")
            };
            packed.push((name, shard));
        }
    }
    packed
}

/// Adds `static_assert(sizeof(X) == sizeof(Base) && __is_trivially_copyable(X), ...)` after
/// every top-level `class X : public Base { ... };`: generated wrappers must stay
/// handle-sized value types (AGENTS.md section 4). Pure text pass, shard sizes unaffected.
pub fn with_layout_asserts(text: &str) -> String {
    let mut out: Vec<String> = Vec::new();
    let mut open: Option<(String, String)> = None;
    for line in text.split('\n') {
        out.push(line.to_string());
        if let Some(rest) = line.strip_prefix("class ") {
            if let Some(head) = rest.strip_suffix(" {") {
                if let Some((cls, base)) = head.split_once(" : public ") {
                    open = Some((cls.to_string(), base.to_string()));
                }
            }
        } else if line == "};" {
            if let Some((cls, base)) = open.take() {
                out.push(format!(
                    "static_assert(sizeof({cls}) == sizeof({base}) && __is_trivially_copyable({cls}), \"{cls} must stay a {base}-sized trivially copyable wrapper\");"
                ));
            }
        }
    }
    out.join("\n")
}

/// Mirror of `group_include_lines` (callers pass sorted group stems).
pub fn group_include_lines(groups: &[String], subdir: &str) -> Vec<String> {
    groups
        .iter()
        .map(|g| format!("#include \"dota/generated/{subdir}/{g}.gen.hpp\""))
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn layout_asserts_follow_each_class() {
        let src = "namespace a {\nclass X : public B {\n    struct In {\n    };\n};\nclass Y;\n}";
        let got = with_layout_asserts(src);
        assert_eq!(got.matches("static_assert").count(), 1);
        assert!(got.contains("};\nstatic_assert(sizeof(X) == sizeof(B)"));
    }

    #[test]
    fn bases_classify_like_python() {
        let unit: HashSet<String> = ["DOTA_ABILITY_BEHAVIOR_UNIT_TARGET".to_string()]
            .into_iter()
            .collect();
        assert_eq!(classify_ability_base(&unit, false), "CTargetedUnitAbility");
        assert_eq!(classify_ability_base(&unit, true), "CTargetedUnitItem");
        let both: HashSet<String> = [
            "DOTA_ABILITY_BEHAVIOR_UNIT_TARGET".to_string(),
            "DOTA_ABILITY_BEHAVIOR_POINT".to_string(),
        ]
        .into_iter()
        .collect();
        assert_eq!(
            classify_ability_base(&both, false),
            "CTargetedPointOrUnitAbility"
        );
        let empty: HashSet<String> = HashSet::new();
        assert_eq!(classify_ability_base(&empty, false), "CAbilityBase");
        assert_eq!(classify_ability_base(&empty, true), "CPassiveItem");
    }

    #[test]
    fn field_rows_parse_and_skip_arrays() {
        let tables = ClassTables {
            schema_types: vec![SchemaTypeMap {
                from: "int32_t".to_string(),
                to: "int32_t".to_string(),
            }],
            field_prefixes: vec!["m_".to_string()],
            sdk_type_names: vec![],
            cpp_win_macros: vec!["far".to_string()],
            ability_base_reserved: vec![],
            item_base_reserved: vec![],
            modifier_base_reserved: vec![],
            hero_base_reserved: vec![],
            blob_types: vec![BlobType {
                size: 4,
                type_: "int32_t".to_string(),
            }],
            uniform_aliases: vec![],
            lua_behavior_flags: vec![],
        };
        let text = "FIELD(m_iFoo, int32_t); // plain\nFIELD(m_arr, int32_t); // int32_t[4] (16)\nFIELD_BLOB(m_blob, 4);\nFIELD_BLOB(m_big, 24);\n";
        let fields = parse_schema_fields(text, &tables);
        // Array comment skips the scalar; unknown blob size skipped.
        assert_eq!(fields.len(), 2);
        assert_eq!(fields[0].raw_name, "m_iFoo");
        assert_eq!(fields[1].raw_name, "m_blob");
        assert_eq!(
            schema_field_ident("far", &tables.cpp_win_macros.iter().cloned().collect()),
            "far_"
        );
    }
}
