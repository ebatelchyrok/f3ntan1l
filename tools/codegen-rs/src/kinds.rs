//! SpecialKey value-type table: exact port of `write_special_kinds_header`
//! + `infer_special_type` (pins, prev-header authority, naming heuristic).
//!
//! Only the `special_kinds.gen.hpp` bytes are ported. The discovery input
//! is the same SpecialKey list as `--emit special-keys` (canonical table,
//! wrapper TS, live VPK).

use std::collections::{HashMap, HashSet};

#[derive(Debug, serde::Deserialize)]
pub struct TypePin {
    pub key: String,
    pub rtype: String,
}

#[derive(Debug, serde::Deserialize)]
#[serde(rename_all = "camelCase")]
pub struct DurationPair {
    pub first: String,
    pub second: String,
}

#[derive(Debug, serde::Deserialize)]
#[serde(rename_all = "camelCase")]
pub struct KindTables {
    pub pins: Vec<TypePin>,
    pub force_float: Vec<String>,
    pub bool_prefixes: Vec<String>,
    pub qualifiers: Vec<String>,
    pub duration_nouns: Vec<String>,
    pub duration_pairs: Vec<DurationPair>,
    pub generic_excludes: Vec<String>,
    pub distance_nouns: Vec<String>,
}

fn set_of(items: &[String]) -> HashSet<&str> {
    items.iter().map(|s| s.as_str()).collect()
}

/// First token in source order matching `is_match`. Token order (never
/// `HashSet` iteration order): the reported `detail` must be identical on
/// every run, or the codegen-report diff is noise (SAM-135/R1).
fn first_token<'a>(toks: &'a [String], is_match: impl Fn(&str) -> bool) -> Option<&'a str> {
    toks.iter().map(|s| s.as_str()).find(|t| is_match(t))
}

/// `re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", key)` then split on
/// non-`[A-Za-z0-9]` runs, lowercased, empties dropped.
fn tokenize(key: &str) -> Vec<String> {
    let mut spaced = String::with_capacity(key.len() + 4);
    let chars: Vec<char> = key.chars().collect();
    for (i, &c) in chars.iter().enumerate() {
        if i > 0 {
            let p = chars[i - 1];
            if (p.is_ascii_lowercase() || p.is_ascii_digit()) && c.is_ascii_uppercase() {
                spaced.push('_');
            }
        }
        spaced.push(c);
    }
    let lower = spaced.to_lowercase();
    lower
        .split(|c: char| !c.is_ascii_alphanumeric())
        .filter(|f| !f.is_empty())
        .map(|s| s.to_string())
        .collect()
}

/// Mirror of `infer_special_type`: pins, prev table, naming heuristic.
/// Returns the rtype string (`float`/`bool`/`Duration`/…). Provenance lives
/// in [`infer_special_type_fact`]; this wrapper keeps the byte-exact path.
pub fn infer_special_type(
    key: &str,
    pins: &HashMap<&str, &str>,
    prev: &HashMap<u32, String>,
    t: &KindTables,
) -> String {
    infer_special_type_fact(key, pins, prev, t).value
}

/// Same decision with provenance (SAM-135/K1). Exact-key pins are
/// `Curated`; everything else is `Heuristic` with the rule that fired
/// (the prev table has no independent source, so it is `Heuristic` too).
pub fn infer_special_type_fact(
    key: &str,
    pins: &HashMap<&str, &str>,
    prev: &HashMap<u32, String>,
    t: &KindTables,
) -> crate::fact::Fact<String> {
    use crate::fact::Fact;
    if let Some(p) = pins.get(key) {
        return Fact::curated(p.to_string(), format!("pin:{key}"));
    }
    let toks = tokenize(key);
    if toks.is_empty() {
        return Fact::heuristic("float".to_string(), "empty-name:float-fallback");
    }
    // SAM-62 P8/R1: an explicit `*_percent` / `*Pct` suffix wins over the
    // frozen prev table below. Pins above still win (curated overrides stay
    // frozen), but a stale prev Float/Duration must not pin the existing
    // corpus to the old kind forever: the heuristic reclassifies `*_percent`
    // keys on regen, so it covers the corpus, not just new keys.
    if let Some(last) = toks.last() {
        if matches!(last.as_str(), "percent" | "percentage" | "pct" | "perc") {
            return Fact::heuristic("Percent".to_string(), "percent-suffix");
        }
    }
    if let Some(p) = prev.get(&crate::fnv1a_32(key)) {
        return Fact::heuristic(p.clone(), "prev-table");
    }
    let tset: HashSet<&str> = toks.iter().map(|s| s.as_str()).collect();
    let force_float = set_of(&t.force_float);
    let bool_prefixes = set_of(&t.bool_prefixes);
    let qualifiers = set_of(&t.qualifiers);
    let duration_nouns = set_of(&t.duration_nouns);
    let generic_excludes = set_of(&t.generic_excludes);
    let distance_nouns = set_of(&t.distance_nouns);
    if let Some(hit) = first_token(&toks, |t| force_float.contains(t)) {
        return Fact::heuristic("float".to_string(), format!("force-float-list:{hit}"));
    }
    if bool_prefixes.contains(toks[0].as_str()) {
        return Fact::heuristic("bool".to_string(), format!("bool-prefix:{}", toks[0]));
    }
    let qual_tail: Vec<&str> = toks
        .iter()
        .map(|s| s.as_str())
        .filter(|x| !qualifiers.contains(x))
        .collect();
    let qlast = qual_tail
        .last()
        .copied()
        .unwrap_or(toks.last().unwrap().as_str());
    let qpair: Vec<&str> = if qual_tail.len() >= 2 {
        qual_tail[qual_tail.len() - 2..].to_vec()
    } else {
        Vec::new()
    };
    let in_pairs = t
        .duration_pairs
        .iter()
        .any(|p| qpair.len() == 2 && p.first == qpair[0] && p.second == qpair[1]);
    if duration_nouns.contains(qlast) || in_pairs {
        if !tset.contains("regen") || qlast == "duration" {
            let rule = if in_pairs {
                format!("duration-pair:{}+{}", qpair[0], qpair[1])
            } else {
                format!("duration-noun:{qlast}")
            };
            return Fact::heuristic("Duration".to_string(), rule);
        }
    }
    let no_duration = [
        "damage", "dmg", "radius", "aoe", "range", "distance", "width", "length", "mana",
        "manacost", "health", "hp", "heal", "regen",
    ];
    if let Some(hit) = first_token(&toks, |t| duration_nouns.contains(t)) {
        if !toks.iter().any(|t| no_duration.contains(&t.as_str())) {
            return Fact::heuristic("Duration".to_string(), format!("duration-anywhere:{hit}"));
        }
    }
    if let Some(hit) = first_token(&toks, |t| generic_excludes.contains(t)) {
        return Fact::heuristic("float".to_string(), format!("generic-exclude:{hit}"));
    }
    if distance_nouns.contains(qlast) || key.to_lowercase() == "area_of_effect" {
        return Fact::heuristic("Distance".to_string(), format!("distance-noun:{qlast}"));
    }
    let no_distance = [
        "damage", "dmg", "duration", "cooldown", "delay", "time", "interval", "mana", "manacost",
        "health", "hp", "heal", "regen",
    ];
    if !toks.iter().any(|t| no_distance.contains(&t.as_str())) {
        if let Some(hit) = first_token(&toks, |t| distance_nouns.contains(t)) {
            return Fact::heuristic("Distance".to_string(), format!("distance-anywhere:{hit}"));
        }
    }
    let no_damage_head = ["health", "hp", "heal", "mana", "manacost", "regen", "block"];
    if (qlast == "damage" || qlast == "dmg" || key.to_lowercase().contains("damage_absorb"))
        && !toks.iter().any(|t| no_damage_head.contains(&t.as_str()))
    {
        return Fact::heuristic("Damage".to_string(), "damage-head".to_string());
    }
    let no_damage = [
        "duration", "cooldown", "delay", "time", "interval", "radius", "aoe", "range", "distance",
        "width", "length", "mana", "manacost", "health", "hp", "heal", "regen", "block",
    ];
    if (tset.contains("damage") || tset.contains("dmg"))
        && !toks.iter().any(|t| no_damage.contains(&t.as_str()))
    {
        return Fact::heuristic("Damage".to_string(), "damage-anywhere".to_string());
    }
    let no_mana = [
        "damage", "dmg", "duration", "cooldown", "delay", "time", "interval", "radius", "aoe",
        "range", "distance", "width", "length", "health", "hp", "heal", "regen", "pool", "scepter",
    ];
    if (tset.contains("mana") || tset.contains("manacost"))
        && !toks.iter().any(|t| no_mana.contains(&t.as_str()))
    {
        let mana_gain = [
            "restore",
            "gain",
            "amount",
            "cost",
            "manacost",
            "burned",
            "burn",
            "replenish",
            "bonus",
            "drain",
        ];
        if let Some(hit) = first_token(&toks, |t| mana_gain.contains(&t)) {
            return Fact::heuristic("Mana".to_string(), format!("mana-gain:{hit}"));
        }
    }
    let no_health = [
        "damage", "dmg", "duration", "cooldown", "delay", "time", "interval", "radius", "aoe",
        "range", "distance", "width", "length", "mana", "manacost", "regen", "pool",
    ];
    if (tset.contains("health") || tset.contains("hp") || tset.contains("heal"))
        && !toks.iter().any(|t| no_health.contains(&t.as_str()))
    {
        let health_gain = [
            "restore",
            "gain",
            "amount",
            "cost",
            "sacrifice",
            "lost",
            "replenish",
            "bonus",
            "heal",
            "additive",
        ];
        if let Some(hit) = first_token(&toks, |t| health_gain.contains(&t)) {
            return Fact::heuristic("Health".to_string(), format!("health-gain:{hit}"));
        }
    }
    Fact::heuristic("float".to_string(), "float-fallback")
}

/// rtype -> enum member (Python `kind_member`); unknown rtypes fail closed.
pub fn member_for(rtype: &str) -> Result<&'static str, String> {
    match rtype {
        "float" => Ok("Float"),
        "bool" => Ok("Bool"),
        "Duration" => Ok("Duration"),
        "Distance" => Ok("Distance"),
        "Damage" => Ok("Damage"),
        "Mana" => Ok("Mana"),
        "Health" => Ok("Health"),
        "Percent" => Ok("Percent"),
        other => Err(format!("unknown SpecialKey rtype: {other}")),
    }
}

/// member -> rtype (Python `_PREV_KIND_TO_RTYPE`); unknown members skipped.
pub fn rtype_for_member(member: &str) -> Option<&'static str> {
    match member {
        "Float" => Some("float"),
        "Bool" => Some("bool"),
        "Duration" => Some("Duration"),
        "Distance" => Some("Distance"),
        "Damage" => Some("Damage"),
        "Mana" => Some("Mana"),
        "Health" => Some("Health"),
        "Percent" => Some("Percent"),
        _ => None,
    }
}

/// Mirror of `load_prev_special_kinds`: hash -> rtype from the previous
/// table's `{0xHASHu, SpecialValueKind::Member}` rows.
pub fn load_prev_kinds(path: Option<&str>) -> HashMap<u32, String> {
    let mut out = HashMap::new();
    let p = match path {
        Some(p) => p,
        None => return out,
    };
    let bytes = match std::fs::read(p) {
        Ok(b) => b,
        Err(_) => return out,
    };
    let text = crate::vpk::decode_ignore(&bytes);
    let b = text.as_bytes();
    let mut i = 0usize;
    while i + 3 < b.len() {
        if b[i] == b'{' && b[i + 1] == b'0' && (b[i + 2] == b'x' || b[i + 2] == b'X') {
            if let Some(rest) = text.get(i + 3..) {
                let mut hex = String::new();
                for c in rest.chars().take(8) {
                    if !c.is_ascii_hexdigit() {
                        break;
                    }
                    hex.push(c);
                }
                if hex.len() == 8 {
                    let tail = &rest[8..];
                    let mut k = 0usize;
                    let tb = tail.as_bytes();
                    while k < tb.len() && (tb[k] as char).is_whitespace() {
                        k += 1;
                    }
                    if tail[k..].starts_with('u') {
                        k += 1;
                        while k < tb.len() && (tb[k] as char).is_whitespace() {
                            k += 1;
                        }
                        if tail[k..].starts_with(',') {
                            k += 1;
                            while k < tb.len() && (tb[k] as char).is_whitespace() {
                                k += 1;
                            }
                            let marker = "SpecialValueKind::";
                            if tail[k..].starts_with(marker) {
                                let mstart = k + marker.len();
                                let mut m = mstart;
                                while m < tb.len()
                                    && ((tb[m] as char).is_ascii_alphanumeric() || tb[m] == b'_')
                                {
                                    m += 1;
                                }
                                let member = &tail[mstart..m];
                                if let (Some(rtype), Ok(h)) =
                                    (rtype_for_member(member), u32::from_str_radix(&hex, 16))
                                {
                                    out.entry(h).or_insert_with(|| rtype.to_string());
                                }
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

/// Header template: the unified `just gen` banner first, then the SpecialKey
/// value-type table docs. Canonical pins first, then the `*_percent` / `*Pct`
/// heuristic (P8/R1: the suffix reclassifies stale prev rows on regen, so
/// the corpus is covered, not just new keys), then the previously generated
/// table, then the naming heuristic.
fn header(banner: &str) -> String {
    format!(
        "#pragma once\n\n{banner}\n// SpecialKey value-type table. Canonical pins first, then the `*_percent` / `*Pct`\n// heuristic (P8/R1: the suffix reclassifies stale prev rows on regen, so\n// the corpus is covered, not just new keys), then the previously generated\n// table, then the naming heuristic.\n\n#include \"dota/generated/domain_ids.gen.hpp\"\n#include \"dota/units.hpp\"\n#include <cstddef>\n#include <cstdint>\n\nnamespace dota {{\n\nenum class SpecialValueKind : uint8_t {{"
    )
}

const HEADER_TAIL: &str = "\n    Float = 0,\n    Bool,\n    Duration,\n    Distance,\n    Damage,\n    Mana,\n    Health,\n    // SAM-62 P8: `*_percent` / `*Pct` KV specials. Appended last so existing\n    // enumerator values are stable; emitted by this generator (Percent pins\n    // in specialKindTables win, then the `*_percent` / `*Pct` heuristic\n    // over the prev table, then the naming heuristic).\n    Percent,\n};\n\nstruct SpecialKindEntry {\n    uint32_t hash;\n    SpecialValueKind kind;\n};\n\ninline constexpr SpecialKindEntry kSpecialKinds[] = {";

const TRAILER: &str = "};\n\nconstexpr SpecialValueKind FindSpecialKind(uint32_t h) noexcept {\n    size_t lo = 0;\n    size_t hi = sizeof(kSpecialKinds) / sizeof(kSpecialKinds[0]);\n    while (lo < hi) {\n        size_t mid = lo + ((hi - lo) >> 1);\n        uint32_t k = kSpecialKinds[mid].hash;\n        if (k < h) lo = mid + 1;\n        else if (k > h) hi = mid;\n        else return kSpecialKinds[mid].kind;\n    }\n    return SpecialValueKind::Float;\n}\n\ntemplate <SpecialValueKind K>\nstruct SpecialKindType {};\ntemplate <> struct SpecialKindType<SpecialValueKind::Float> { using Type = float; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Bool> { using Type = bool; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Duration> { using Type = Duration; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Distance> { using Type = Distance; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Damage> { using Type = Damage; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Mana> { using Type = Mana; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Health> { using Type = Health; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Percent> { using Type = Percent; };\n\ntemplate <SpecialKey Key>\nusing SpecialType = typename SpecialKindType<FindSpecialKind(static_cast<uint32_t>(Key))>::Type;\n\n} // namespace dota\n";

/// Byte-exact `special_kinds.gen.hpp`: header, sorted `(hash, kind)` rows,
/// binary-search + trait tail.
pub fn emit_kinds(
    banner: &str,
    raws: &[(String, String)],
    tables: &KindTables,
    prev: &HashMap<u32, String>,
) -> Result<(String, usize), String> {
    let pins: HashMap<&str, &str> = tables
        .pins
        .iter()
        .map(|p| (p.key.as_str(), p.rtype.as_str()))
        .collect();
    let mut kind_rows: HashMap<u32, String> = HashMap::new();
    for (_, kstr) in raws {
        let h = crate::fnv1a_32(kstr);
        if kind_rows.contains_key(&h) {
            continue;
        }
        let rtype = infer_special_type(kstr, &pins, prev, tables);
        // Unknown rtypes fail closed like the Python KeyError would.
        kind_rows.insert(h, member_for(&rtype)?.to_string());
    }
    let mut hashes: Vec<u32> = kind_rows.keys().copied().collect();
    hashes.sort();
    let mut out = header(banner);
    out.push_str(HEADER_TAIL);
    for h in &hashes {
        out.push_str(&format!(
            "\n    {{0x{h:08X}u, SpecialValueKind::{}}},",
            kind_rows[h]
        ));
    }
    out.push_str(&format!("\n{TRAILER}"));
    Ok((out, hashes.len()))
}

#[cfg(test)]
mod tests {
    use super::*;

    // Fixed banner for emit_kinds tests (production callers thread the real
    // `just gen` banner: `Args::banner()` from --ir-hash/--dota-build).
    const TEST_BANNER: &str = "// Сгенерировано: just gen (IR TEST, Dota build 0). Не править.";

    fn tables() -> KindTables {
        KindTables {
            pins: vec![TypePin {
                key: "blink_range".to_string(),
                rtype: "Distance".to_string(),
            }],
            force_float: vec![],
            bool_prefixes: vec!["has".to_string(), "is".to_string()],
            qualifiers: vec!["scepter".to_string()],
            duration_nouns: vec!["duration".to_string(), "cooldown".to_string()],
            duration_pairs: vec![],
            generic_excludes: vec!["chance".to_string()],
            distance_nouns: vec!["radius".to_string()],
        }
    }

    #[test]
    fn tokenize_mirrors_python_split() {
        assert_eq!(tokenize("AbilityCooldown"), vec!["ability", "cooldown"]);
        assert_eq!(tokenize("radius"), vec!["radius"]);
        assert!(tokenize("!!!").is_empty());
    }

    #[test]
    fn percent_suffix_maps_new_keys_to_percent() {
        let t = tables();
        let pins: HashMap<&str, &str> = t
            .pins
            .iter()
            .map(|p| (p.key.as_str(), p.rtype.as_str()))
            .collect();
        let prev = HashMap::new();
        assert_eq!(
            infer_special_type("bonus_damage_percent", &pins, &prev, &t),
            "Percent"
        );
        assert_eq!(
            infer_special_type("spell_amp_pct", &pins, &prev, &t),
            "Percent"
        );
        assert_eq!(
            infer_special_type("evasion_chance_percent", &pins, &prev, &t),
            "Percent"
        );
        assert_eq!(
            infer_special_type("crit_chance", &pins, &prev, &t),
            "float"
        );
    }

    #[test]
    fn pins_still_beat_percent_suffix() {
        let t = tables();
        // An explicit pin wins (curated overrides stay frozen under regen).
        let mut pins: HashMap<&str, &str> = HashMap::new();
        pins.insert("custom_pct", "float");
        assert_eq!(
            infer_special_type("custom_pct", &pins, &HashMap::new(), &t),
            "float"
        );
    }

    #[test]
    fn percent_suffix_upgrades_stale_prev_rows() {
        // SAM-62 P8/R1: a stale prev-table row must not pin a `*_percent`
        // key to its old kind. The heuristic covers the existing corpus,
        // not just new keys.
        let t = tables();
        let mut prev = HashMap::new();
        prev.insert(crate::fnv1a_32("legacy_percent"), "float".to_string());
        assert_eq!(
            infer_special_type("legacy_percent", &HashMap::new(), &prev, &t),
            "Percent"
        );
        // A stale prev Duration for a `*_percent` key upgrades too.
        let mut prev_dur = HashMap::new();
        prev_dur.insert(
            crate::fnv1a_32("cold_feet_stun_duration_pct"),
            "Duration".to_string(),
        );
        assert_eq!(
            infer_special_type(
                "cold_feet_stun_duration_pct",
                &HashMap::new(),
                &prev_dur,
                &t
            ),
            "Percent"
        );
    }

    #[test]
    fn prev_table_still_freezes_non_percent_rows() {
        // Stability for the rest of the corpus: prev authority is unchanged
        // for keys the Percent heuristic does not match.
        let t = tables();
        let mut prev = HashMap::new();
        prev.insert(crate::fnv1a_32("legacy_value"), "Duration".to_string());
        assert_eq!(
            infer_special_type("legacy_value", &HashMap::new(), &prev, &t),
            "Duration"
        );
    }

    #[test]
    fn percent_member_round_trip() {
        assert_eq!(member_for("Percent"), Ok("Percent"));
        assert_eq!(rtype_for_member("Percent"), Some("Percent"));
        assert_eq!(rtype_for_member(member_for("Percent").unwrap()), Some("Percent"));
    }

    #[test]
    fn cue_percent_pins_emit_percent_rows() {
        // Mirrors the Percent pins in tools/codegen-cue/canonical_special_kinds.cue
        // (SAM-62 P8: `damage_pct` / `slow_pct` are percentages, not floats).
        // Guards the "Percent is dead" review finding: these rows must render
        // as Percent through the full pins -> prev -> heuristic chain.
        let t = KindTables {
            pins: vec![
                TypePin { key: "damage_pct".to_string(), rtype: "Percent".to_string() },
                TypePin { key: "slow_pct".to_string(), rtype: "Percent".to_string() },
            ],
            force_float: vec![],
            bool_prefixes: vec![],
            qualifiers: vec![],
            duration_nouns: vec![],
            duration_pairs: vec![],
            generic_excludes: vec![],
            distance_nouns: vec![],
        };
        let raws = vec![
            ("DamagePct".to_string(), "damage_pct".to_string()),
            ("SlowPct".to_string(), "slow_pct".to_string()),
        ];
        let (out, n) = emit_kinds(TEST_BANNER, &raws, &t, &HashMap::new()).unwrap();
        assert_eq!(n, 2);
        for key in ["damage_pct", "slow_pct"] {
            let h = crate::fnv1a_32(key);
            assert!(
                out.contains(&format!("{{0x{h:08X}u, SpecialValueKind::Percent}}")),
                "key {key} must render as Percent"
            );
            assert!(
                !out.contains(&format!("{{0x{h:08X}u, SpecialValueKind::Float}}")),
                "key {key} must not render as Float"
            );
        }
    }

    #[test]
    fn emit_upgrades_stale_prev_percent_rows() {
        // End-to-end proof that regen reclassifies the corpus, not just new
        // keys: prev rows frozen as Float/Duration for `*_percent` keys
        // still render Percent through the full emit_kinds chain.
        let t = KindTables {
            pins: vec![],
            force_float: vec![],
            bool_prefixes: vec![],
            qualifiers: vec![],
            duration_nouns: vec![],
            duration_pairs: vec![],
            generic_excludes: vec![],
            distance_nouns: vec![],
        };
        let raws = vec![
            ("BonusDamagePct".to_string(), "bonus_damage_pct".to_string()),
            ("MaxHealthPct".to_string(), "max_health_pct".to_string()),
            (
                "ColdFeetStunDurationPct".to_string(),
                "cold_feet_stun_duration_pct".to_string(),
            ),
        ];
        let mut prev = HashMap::new();
        prev.insert(crate::fnv1a_32("bonus_damage_pct"), "float".to_string());
        prev.insert(crate::fnv1a_32("max_health_pct"), "float".to_string());
        prev.insert(
            crate::fnv1a_32("cold_feet_stun_duration_pct"),
            "Duration".to_string(),
        );
        let (out, n) = emit_kinds(TEST_BANNER, &raws, &t, &prev).unwrap();
        assert_eq!(n, 3);
        for key in [
            "bonus_damage_pct",
            "max_health_pct",
            "cold_feet_stun_duration_pct",
        ] {
            let h = crate::fnv1a_32(key);
            assert!(
                out.contains(&format!("{{0x{h:08X}u, SpecialValueKind::Percent}}")),
                "key {key} must render as Percent"
            );
        }
    }

    #[test]
    fn header_and_trailer_carry_percent() {
        assert!(header(TEST_BANNER).contains("enum class SpecialValueKind"));
        assert!(HEADER_TAIL.contains("Percent,"));
        assert!(TRAILER.contains("SpecialKindType<SpecialValueKind::Percent>"));
    }

    #[test]
    fn fact_source_pin_is_curated_word_rule_is_heuristic() {
        // SAM-135/K1: a pin fact is Curated, a word-rule fact is Heuristic
        // with the rule name, a KV-derived value would be Kv (see fact.rs).
        let t = tables();
        let pins: HashMap<&str, &str> = t
            .pins
            .iter()
            .map(|p| (p.key.as_str(), p.rtype.as_str()))
            .collect();
        let f = infer_special_type_fact("blink_range", &pins, &HashMap::new(), &t);
        assert_eq!(f.value, "Distance");
        assert_eq!(f.source, crate::fact::FactSource::Curated);
        assert_eq!(f.detail, "pin:blink_range");
        let f = infer_special_type_fact("bonus_damage_percent", &pins, &HashMap::new(), &t);
        assert_eq!(f.value, "Percent");
        assert_eq!(f.source, crate::fact::FactSource::Heuristic);
        assert_eq!(f.detail, "percent-suffix");
    }

    #[test]
    fn inference_prefers_pins_then_heuristics() {
        let t = tables();
        let pins: HashMap<&str, &str> = t
            .pins
            .iter()
            .map(|p| (p.key.as_str(), p.rtype.as_str()))
            .collect();
        let prev = HashMap::new();
        assert_eq!(
            infer_special_type("blink_range", &pins, &prev, &t),
            "Distance"
        );
        assert_eq!(infer_special_type("has_scepter", &pins, &prev, &t), "bool");
        assert_eq!(
            infer_special_type("stun_cooldown", &pins, &prev, &t),
            "Duration"
        );
        assert_eq!(
            infer_special_type("blast_radius", &pins, &prev, &t),
            "Distance"
        );
        assert_eq!(infer_special_type("crit_chance", &pins, &prev, &t), "float");
        assert_eq!(infer_special_type("mystery_xyz", &pins, &prev, &t), "float");
    }

    #[test]
    fn emit_kinds_golden_shape_sorted_and_deterministic() {
        // Byte-shape golden for the full emit_kinds chain (hermetic, no VPK):
        // rows sorted by hash (the FindSpecialKind binary-search contract),
        // header/TRAILER wiring, the Percent enumerator + trait emitted by
        // the generator template itself (never by hand-editing the .gen.hpp),
        // and byte-identical reruns (the pipeline renders twice).
        let t = KindTables {
            pins: vec![
                TypePin { key: "damage_pct".to_string(), rtype: "Percent".to_string() },
                TypePin { key: "blink_range".to_string(), rtype: "Distance".to_string() },
            ],
            force_float: vec![],
            bool_prefixes: vec!["has".to_string()],
            qualifiers: vec![],
            duration_nouns: vec!["cooldown".to_string()],
            duration_pairs: vec![],
            generic_excludes: vec![],
            distance_nouns: vec!["radius".to_string()],
        };
        let raws = vec![
            ("DamagePct".to_string(), "damage_pct".to_string()),
            ("SplashPct".to_string(), "splash_pct".to_string()),
            ("BlinkRange".to_string(), "blink_range".to_string()),
            ("StunCooldown".to_string(), "stun_cooldown".to_string()),
            ("HasScepter".to_string(), "has_scepter".to_string()),
        ];
        let mut prev = HashMap::new();
        prev.insert(crate::fnv1a_32("splash_pct"), "float".to_string());
        let (out, n) = emit_kinds(TEST_BANNER, &raws, &t, &prev).unwrap();
        assert_eq!(n, raws.len());
        let (out2, n2) = emit_kinds(TEST_BANNER, &raws, &t, &prev).unwrap();
        assert_eq!((out.clone(), n), (out2, n2));
        // Template wiring: enum member and trait come from HEADER/TRAILER.
        let head = header(TEST_BANNER);
        assert!(out.starts_with(&head));
        assert!(out.ends_with(TRAILER));
        assert!(out.contains("    Percent,\n"));
        assert!(out.contains(
            "SpecialKindType<SpecialValueKind::Percent> { using Type = Percent; }"
        ));
        // Row contract: `{0xHASHu, SpecialValueKind::Kind},` lines, strictly
        // ascending by hash between HEADER and TRAILER.
        let body = &out[head.len()..out.len() - TRAILER.len()];
        let mut hashes: Vec<u32> = Vec::new();
        for line in body.lines() {
            let line = line.trim();
            if line.is_empty() {
                continue;
            }
            assert!(line.starts_with("{0x") && line.ends_with("},"), "row shape: {line}");
            hashes.push(u32::from_str_radix(&line[3..11], 16).unwrap());
        }
        assert_eq!(hashes.len(), raws.len());
        let mut sorted = hashes.clone();
        sorted.sort_unstable();
        assert_eq!(hashes, sorted, "rows must be sorted by hash");
        // Kind mapping for this corpus: pin, suffix-beats-stale-prev, pin,
        // duration noun, bool prefix.
        for (raw, member) in [
            ("damage_pct", "Percent"),
            ("splash_pct", "Percent"),
            ("blink_range", "Distance"),
            ("stun_cooldown", "Duration"),
            ("has_scepter", "Bool"),
        ] {
            let h = crate::fnv1a_32(raw);
            assert!(
                out.contains(&format!("{{0x{h:08X}u, SpecialValueKind::{member}}}")),
                "key {raw} must render as {member}"
            );
        }
    }

    #[test]
    fn distance_anywhere_returns_heuristic_fact() {
        // SAM-135/R1: the distance-anywhere branch once returned a bare
        // `String` (would not compile); it is a Heuristic with the rule.
        let t = tables();
        let f = infer_special_type_fact("bonus_radius_value", &HashMap::new(), &HashMap::new(), &t);
        assert_eq!(f.value, "Distance");
        assert_eq!(f.source, crate::fact::FactSource::Heuristic);
        assert_eq!(f.detail, "distance-anywhere:radius");
    }

    #[test]
    fn heuristic_detail_is_deterministic_in_token_order() {
        // Several force-float words in one key: the reported rule is the
        // first token in source order, never HashSet iteration order.
        let mut t = tables();
        t.force_float = vec![
            "bonus".to_string(),
            "value".to_string(),
            "amount".to_string(),
        ];
        let first =
            infer_special_type_fact("bonus_value_amount", &HashMap::new(), &HashMap::new(), &t);
        assert_eq!(first.value, "float");
        assert_eq!(first.detail, "force-float-list:bonus");
        for _ in 0..50 {
            let again = infer_special_type_fact(
                "bonus_value_amount",
                &HashMap::new(),
                &HashMap::new(),
                &t,
            );
            assert_eq!(again.detail, first.detail);
        }
    }
}
