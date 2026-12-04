//! Tail sections: exact port of the FacetId / TalentSlot / NeutralTier /
//! DamageFlags / SingletonId tail of `write_domain_ids`.
//!
//! Only the tail bytes are ported: from `enum class FacetId` through the
//! closing `} // namespace dota` + trailing newline. Inputs: VPK hero/unit
//! blocks (facets), VPK items (token tiers), dump `_enums.hpp` (damage
//! flags), lua facet names (probe JSON). TalentSlot and SingletonId rows
//! are static text, like in the Python reference.

use crate::{ident, kv, vpk};
use std::collections::HashSet;

/// Mirror of the truthiness Python relies on (`block.get("BaseClass")`):
/// a present-but-empty string or table counts as absent.
fn kv_truthy(v: Option<&kv::Kv>) -> bool {
    match v {
        None => false,
        Some(kv::Kv::Str(s)) => !s.is_empty(),
        Some(kv::Kv::Table(t)) => !t.is_empty(),
    }
}

/// All `Facets` keys of hero/unit blocks (insertion order irrelevant:
/// the emitter sorts).
fn vpk_facet_names(vpk_dir: &str) -> Result<Vec<String>, String> {
    let vpk = vpk::VpkDir::open(std::path::Path::new(vpk_dir))?;
    let mut blocks: Vec<kv::OrderedMap> = Vec::new();
    for rel in vpk.list("scripts/npc/heroes/") {
        if let Ok(t) = vpk.read_text(&rel) {
            let parsed = kv::parse(&t);
            let root = match parsed.get("DOTAHeroes") {
                Some(kv::Kv::Table(t)) => t.clone(),
                _ => parsed,
            };
            for (_, b) in root.iter() {
                if let kv::Kv::Table(t) = b {
                    blocks.push(t.clone());
                }
            }
        }
    }
    if vpk.contains("scripts/npc/npc_heroes.txt") {
        if let Ok(t) = vpk.read_text("scripts/npc/npc_heroes.txt") {
            let parsed = kv::parse(&t);
            let root = match parsed.get("DOTAHeroes") {
                Some(kv::Kv::Table(t)) => t.clone(),
                _ => parsed,
            };
            let mut seen: HashSet<String> = HashSet::new();
            for (name, b) in root.iter() {
                if seen.contains(name) {
                    continue;
                }
                seen.insert(name.to_string());
                if let kv::Kv::Table(t) = b {
                    blocks.push(t.clone());
                }
            }
        }
    }
    if vpk.contains("scripts/npc/npc_units.txt") {
        if let Ok(t) = vpk.read_text("scripts/npc/npc_units.txt") {
            let parsed = kv::parse(&t);
            let root = match parsed.get("DOTAUnits") {
                Some(kv::Kv::Table(t)) => t.clone(),
                _ => parsed,
            };
            for (name, b) in root.iter() {
                if let kv::Kv::Table(t) = b {
                    if kv_truthy(t.get("BaseClass")) || name.starts_with("npc_dota_") {
                        blocks.push(t.clone());
                    }
                }
            }
        }
    }
    let mut out = Vec::new();
    for b in &blocks {
        if let Some(kv::Kv::Table(f)) = b.get("Facets") {
            for (k, _) in f.iter() {
                out.push(k.to_string());
            }
        }
    }
    Ok(out)
}

/// TokenTier values of `item_tierN_token` blocks, filtered 0..=5.
fn vpk_neutral_tiers(vpk_dir: &str) -> Result<Vec<i32>, String> {
    let vpk = vpk::VpkDir::open(std::path::Path::new(vpk_dir))?;
    let mut out = Vec::new();
    let text = match vpk.read_text("scripts/npc/items.txt") {
        Ok(t) => t,
        Err(_) => return Ok(out),
    };
    let mut items = kv::OrderedMap::new();
    crate::discover::collect_ability_blocks(&kv::parse(&text), &mut items);
    for (iname, block) in items.iter() {
        if !(iname.starts_with("item_tier") && iname.ends_with("_token")) {
            continue;
        }
        if let kv::Kv::Table(b) = block {
            if let Some(kv::Kv::Str(tok)) = b.get("TokenTier") {
                if let Ok(v) = tok.parse::<i32>() {
                    if (0..=5).contains(&v) {
                        out.push(v);
                    }
                }
            }
        }
    }
    Ok(out)
}

/// Mirror of `parse_dotadamage_flags`: `[(SUFFIX, value)]` from the first
/// `server|client/_enums.hpp` containing the enum, empty when absent.
fn dump_damage_flags(dump_dir: &str) -> Vec<(String, i32)> {
    let cand = format!("{dump_dir}/internal-sdk");
    let base = if std::path::Path::new(&cand).is_dir() {
        cand
    } else {
        dump_dir.to_string()
    };
    for sub in ["server", "client"] {
        let fp = format!("{base}/{sub}/_enums.hpp");
        let bytes = match std::fs::read(&fp) {
            Ok(b) => b,
            Err(_) => continue,
        };
        let text = vpk::decode_ignore(&bytes);
        if let Some(body) = enum_body(&text, "DOTADamageFlag_t") {
            let mut out = Vec::new();
            let mut seen: HashSet<(String, i32)> = HashSet::new();
            for (name, val) in find_damage_flags(&body) {
                if seen.insert((name.clone(), val)) {
                    out.push((name, val));
                }
            }
            if !out.is_empty() {
                return out;
            }
        }
    }
    Vec::new()
}

/// Non-greedy `enum class NAME ... {body};` scan. The base type is
/// unconstrained (`\s*:\s*[^{]*\{`), like the Python reference.
fn enum_body(text: &str, name: &str) -> Option<String> {
    let marker = format!("enum class {name}");
    let start = text.find(&marker)? + marker.len();
    let rest = &text[start..];
    let mut i = 0usize;
    let b = rest.as_bytes();
    while i < b.len() && (b[i] as char).is_whitespace() {
        i += 1;
    }
    if b.get(i) != Some(&b':') {
        return None;
    }
    i += 1;
    let open = rest[i..].find('{')?;
    let body = &rest[i + open + 1..];
    let end = body.find("};")?;
    Some(body[..end].to_string())
}

fn is_w(c: u8) -> bool {
    (c as char).is_whitespace()
}

fn is_wd(c: u8) -> bool {
    (c as char).is_ascii_alphanumeric() || c == b'_'
}

/// `DOTA_DAMAGE_FLAG_<SUFFIX> = <int>` rows, in file order. Mirrors the
/// Python regex exactly (no trailing-semicolon requirement).
fn find_damage_flags(body: &str) -> Vec<(String, i32)> {
    let mut out = Vec::new();
    let mut i = 0usize;
    let b = body.as_bytes();
    while i < b.len() {
        let rest = match body.get(i..) {
            Some(r) => r,
            None => break,
        };
        let stripped = match rest.strip_prefix("DOTA_DAMAGE_FLAG_") {
            Some(s) => s,
            None => {
                i += 1;
                continue;
            }
        };
        let sb = stripped.as_bytes();
        let mut k = 0usize;
        while k < sb.len() && is_wd(sb[k]) {
            k += 1;
        }
        let name = &stripped[..k];
        if name.is_empty() {
            i += 1;
            continue;
        }
        let mut m = k;
        while m < sb.len() && is_w(sb[m]) {
            m += 1;
        }
        if sb.get(m) != Some(&b'=') {
            i += 1;
            continue;
        }
        m += 1;
        while m < sb.len() && is_w(sb[m]) {
            m += 1;
        }
        let mut e = m;
        if sb.get(e) == Some(&b'-') {
            e += 1;
        }
        let ds = e;
        while e < sb.len() && (sb[e] as char).is_ascii_digit() {
            e += 1;
        }
        if e > ds {
            if let Ok(v) = stripped[m..e].parse::<i32>() {
                out.push((name.to_string(), v));
                i += "DOTA_DAMAGE_FLAG_".len() + e;
                continue;
            }
        }
        i += 1;
    }
    out
}

pub struct TailInputs {
    pub vpk_dir: Option<String>,
    pub dump_dir: Option<String>,
    pub lua_facets: Vec<String>,
}

/// Byte-exact tail: FacetId, TalentSlot, NeutralTier, DamageFlags (when the
/// dump has it), SingletonId, namespace close.
pub fn emit_tail(inp: &TailInputs) -> Result<(String, usize), String> {
    let mut count = 0usize;
    let mut out = String::from("enum class FacetId : uint32_t {");

    // FacetId: VPK facet keys + lua facet names, sorted, suffixed on clash.
    let mut facet_names: Vec<String> = Vec::new();
    if let Some(dir) = inp.vpk_dir.as_deref() {
        facet_names.extend(vpk_facet_names(dir)?);
    }
    facet_names.extend(inp.lua_facets.iter().cloned());
    facet_names.sort();
    facet_names.dedup();
    {
        let mut seen: HashSet<String> = HashSet::new();
        for f in &facet_names {
            let mut ident = ident::sanitize_ident(&ident::to_pascal(f));
            if ident.is_empty() {
                ident = "Facet".to_string();
            }
            if ident::is_cpp_keyword_or_macro(&ident) {
                ident.push('_');
            }
            let base = ident.clone();
            let mut idx = 2u32;
            while seen.contains(&ident.to_lowercase()) {
                ident = format!("{base}_{idx}");
                idx += 1;
            }
            seen.insert(ident.to_lowercase());
            out.push_str(&format!("\n    {ident} = 0x{:08X}u,", crate::fnv1a_32(f)));
            count += 1;
        }
    }
    out.push_str("\n};\n\nenum class TalentSlot : uint8_t {");
    for i in 0..8 {
        out.push_str(&format!(
            "\n    Slot{i} = {i},  // hero block Ability{}",
            10 + i
        ));
        count += 1;
    }
    out.push_str("\n};\n\nenum class NeutralTier : uint8_t {\n    None = 0,");
    count += 1;
    if let Some(dir) = inp.vpk_dir.as_deref() {
        let mut tiers = vpk_neutral_tiers(dir)?;
        tiers.sort();
        tiers.dedup();
        for t in tiers {
            if (1..=5).contains(&t) {
                out.push_str(&format!("\n    Tier{t} = {t},"));
                count += 1;
            }
        }
    }
    out.push_str("\n};\n");
    if let Some(dir) = inp.dump_dir.as_deref() {
        let flags = dump_damage_flags(dir);
        if !flags.is_empty() {
            out.push_str("\nenum class DamageFlags : int32_t {");
            let mut seen: HashSet<String> = HashSet::new();
            for (suffix, val) in &flags {
                let mut ident = ident::sanitize_ident(&ident::to_pascal(&suffix.to_lowercase()));
                if ident.is_empty() {
                    ident = "Flag".to_string();
                }
                if ident::is_cpp_keyword_or_macro(&ident) {
                    ident.push('_');
                }
                let base = ident.clone();
                let mut idx = 2u32;
                while seen.contains(&ident.to_lowercase()) {
                    ident = format!("{base}_{idx}");
                    idx += 1;
                }
                seen.insert(ident.to_lowercase());
                out.push_str(&format!("\n    {ident} = {val},"));
                count += 1;
            }
            out.push_str(
                "\n};\n\nconstexpr DamageFlags operator|(DamageFlags a, DamageFlags b) noexcept {\n    using U = int32_t;\n    return static_cast<DamageFlags>(static_cast<U>(a) | static_cast<U>(b));\n}\nconstexpr DamageFlags operator&(DamageFlags a, DamageFlags b) noexcept {\n    using U = int32_t;\n    return static_cast<DamageFlags>(static_cast<U>(a) & static_cast<U>(b));\n}\nconstexpr bool HasDamageFlag(DamageFlags v, DamageFlags f) noexcept {\n    using U = int32_t;\n    return (static_cast<U>(v) & static_cast<U>(f)) != 0;\n}\n",
            );
        }
    }
    out.push_str("\nnamespace SingletonId {");
    for (label, name) in [
        ("GameRules", "C_DOTAGamerules"),
        ("PlayerResource", "C_DOTA_PlayerResource"),
        ("LocalPlayerController", "C_DOTAPlayerController"),
        ("LocalHero", "LocalHero"),
        ("TempestDouble", "TempestDouble"),
    ] {
        out.push_str(&format!(
            "\ninline constexpr uint32_t {label} = 0x{:08X}u; // \"{name}\"",
            crate::fnv1a_32(name)
        ));
        count += 1;
    }
    out.push_str("\n} // namespace SingletonId\n\n\n} // namespace dota\n");
    Ok((out, count))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn damage_flag_rows_mirror_python_regex() {
        let body = "DOTA_DAMAGE_FLAG_FOO = 3;\nDOTA_DAMAGE_FLAG_BAR=-12 ;\nDOTA_DAMAGE_FLAG_COMMA = 7,\nDOTA_DAMAGE_FLAG_SKIP = CONST;\n";
        assert_eq!(
            find_damage_flags(body),
            vec![
                ("FOO".to_string(), 3),
                ("BAR".to_string(), -12),
                ("COMMA".to_string(), 7)
            ]
        );
    }

    #[test]
    fn enum_body_is_non_greedy_to_first_close() {
        let text = "enum class DOTADamageFlag_t : int { A = 1; }; junk };";
        assert!(enum_body(text, "DOTADamageFlag_t").is_some());
        assert!(enum_body(text, "Other").is_none());
    }
}
