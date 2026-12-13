//! Special upgrade facts (SAM-140/K5): per-level base runs plus talent,
//! Aghanim's Scepter/Shard and facet deltas from VPK `AbilityValues`
//! nested tables. Every fact carries a K1 [`FactSource`].
//!
//! Only the parsing lives here. The emitted `ability_specials.gen.hpp`
//! bytes stay in `specials.rs` (same delta math through the shared
//! helpers); this module feeds the codegen-report upgrade section and the
//! per-ability `kData` tables rendered into ability headers.

use crate::fact::FactSource;
use crate::kv::{Kv, OrderedMap};
use crate::specials::{parse_base, parse_delta, parse_deltas};

/// One facet-gated delta run (`special_bonus_facet_*` nested key).
#[derive(Debug, Clone, PartialEq)]
pub struct FacetDelta {
    pub name: String,
    pub delta: Vec<f64>,
    /// Original op as written (`+`, `-`, `x`, `=`, `%` or `\0`).
    pub op: char,
}

/// Shortest human spelling of a per-level value for doc comments
/// (SAM-143/K6): integral floats print without decimals.
pub fn fmt_value(v: f64) -> String {
    if v.fract() == 0.0 && v.abs() < 1e15 {
        format!("{}", v as i64)
    } else {
        format!("{v}")
    }
}

/// One-line game-data summary of a special (SAM-143/K6): per-level values,
/// linked talent, scepter/shard deltas — the `///` doc above the accessor
/// and the `// kData` comment share this text.
pub fn doc_line(raw: &str, up: &SpecialUpgrade) -> String {
    let run = |vals: &[f64]| {
        vals.iter()
            .map(|v| fmt_value(*v))
            .collect::<Vec<_>>()
            .join("/")
    };
    let mut s = format!("{raw}: {}", run(&up.base));
    if let Some(t) = &up.talent_name {
        if up.talent.is_empty() {
            s += &format!(" · талант {t}");
        } else {
            s += &format!(" · талант {t}: {}{}", up.talent_op, run(&up.talent));
        }
    }
    if !up.scepter.is_empty() {
        s += " · scepter";
    }
    if !up.shard.is_empty() {
        s += " · shard";
    }
    if up.requires_scepter {
        s += " · requires-scepter";
    }
    if up.requires_shard {
        s += " · requires-shard";
    }
    if let Some(b) = &up.linked_bonus {
        s += &format!(" · linked: {b}");
    }
    s
}

/// Upgrade facts for one `(ability, special)` pair. Runs are additive
/// per-level deltas resolved at generation time, exactly like the
/// `ability_specials.gen.hpp` rows; an empty run means "no such upgrade
/// in the data".
#[derive(Debug, Clone, PartialEq, Default)]
pub struct SpecialUpgrade {
    pub base: Vec<f64>,
    pub talent_name: Option<String>,
    pub talent: Vec<f64>,
    /// Original talent op as written (`+`, `-`, `x`, `=`, `%` or `\0`).
    pub talent_op: char,
    pub scepter: Vec<f64>,
    pub shard: Vec<f64>,
    pub facets: Vec<FacetDelta>,
    pub requires_scepter: bool,
    pub requires_shard: bool,
    /// Old-style `LinkedSpecialBonus` link without its own value run.
    pub linked_bonus: Option<String>,
}

impl SpecialUpgrade {
    /// Provenance of every recorded upgrade kind (SAM-135/K1): parsed
    /// nested `AbilityValues` tables are game data (`Kv`).
    pub fn source(&self) -> FactSource {
        FactSource::Kv
    }

    /// True when the row carries anything beyond the base run.
    pub fn has_upgrades(&self) -> bool {
        self.talent_name.is_some()
            || !self.talent.is_empty()
            || !self.scepter.is_empty()
            || !self.shard.is_empty()
            || !self.facets.is_empty()
            || self.requires_scepter
            || self.requires_shard
            || self.linked_bonus.is_some()
    }
}

/// `LinkedSpecialBonusOperation` spelling to the written op character.
fn linked_op_name(op: &str) -> char {
    match op {
        s if s.contains("PERCENTAGE") => '%',
        s if s.contains("MULTIPLY") => 'x',
        s if s.contains("SUBTRACT") => '-',
        s if s.contains("ADD") => '+',
        _ => '?',
    }
}

/// Op character of the first token of a delta run.
fn first_op(raw: &str) -> char {
    let first = raw
        .replace(',', " ")
        .split_whitespace()
        .next()
        .unwrap_or("")
        .to_string();
    if first.is_empty() {
        return '\0';
    }
    match parse_delta(&first) {
        Some((op, _, _)) => op,
        None => '?',
    }
}

fn is_truthy_flag(v: Option<&Kv>) -> bool {
    match v {
        Some(Kv::Str(s)) => s == "1" || s.eq_ignore_ascii_case("true"),
        _ => false,
    }
}

/// Parse one `AbilityValues` entry (plain run or nested table) into
/// upgrade facts. Mirrors the `specials.rs` row loop — including its
/// fail-closed rules (`dynamic_value` skipped, ambiguous double-talent
/// rows skipped) — but keeps talent names, ops, facet runs and
/// `Requires*` flags instead of dropping them.
pub fn parse_special_upgrade(node: &Kv) -> Option<SpecialUpgrade> {
    let mut up = SpecialUpgrade::default();
    match node {
        Kv::Str(s) => {
            up.base = parse_base(s)?;
        }
        Kv::Table(map) => {
            let skip = match map.get("dynamic_value") {
                None => false,
                Some(Kv::Str(s)) => !s.is_empty(),
                Some(Kv::Table(t)) => !t.is_empty(),
            };
            if skip {
                return None;
            }
            match map.get("value") {
                None => {}
                Some(Kv::Str(s)) => {
                    up.base = parse_base(s)?;
                }
                Some(Kv::Table(_)) => return None,
            }
            if let Some(Kv::Str(s)) = map.get("LinkedSpecialBonus") {
                if !s.is_empty() {
                    up.linked_bonus = Some(s.clone());
                    if let Some(Kv::Str(op)) = map.get("LinkedSpecialBonusOperation") {
                        up.talent_op = linked_op_name(op);
                    }
                }
            }
            up.requires_scepter = is_truthy_flag(map.get("RequiresScepter"));
            up.requires_shard = is_truthy_flag(map.get("RequiresShard"));
            for (dk, dv) in map.iter() {
                let dv = match dv {
                    Kv::Str(s) => s,
                    Kv::Table(_) => continue,
                };
                if dk == "special_bonus_scepter" {
                    up.scepter = parse_deltas(dv, &up.base)?;
                } else if dk == "special_bonus_shard" {
                    up.shard = parse_deltas(dv, &up.base)?;
                } else if dk.starts_with("special_bonus_facet_") {
                    let delta = parse_deltas(dv, &up.base)?;
                    up.facets.push(FacetDelta {
                        name: dk.to_string(),
                        delta,
                        op: first_op(dv),
                    });
                } else if dk.starts_with("special_bonus_") {
                    if up.talent_name.is_some() {
                        return None;
                    }
                    up.talent = parse_deltas(dv, &up.base)?;
                    up.talent_op = first_op(dv);
                    up.talent_name = Some(dk.to_string());
                }
            }
        }
    }
    if up.base.is_empty() && !up.has_upgrades() {
        return None;
    }
    Some(up)
}

/// All `(ability, special, upgrade)` triples from collected
/// `AbilityValues` tables, sorted by `(ability, special)`.
pub fn collect_upgrades(values: &OrderedMap) -> Vec<(String, String, SpecialUpgrade)> {
    let mut names: Vec<String> = values.iter().map(|(k, _)| k.to_string()).collect();
    names.sort();
    let mut out = Vec::new();
    for av_name in names {
        let av = match values.get(&av_name) {
            Some(Kv::Table(t)) => t,
            _ => continue,
        };
        let mut keys: Vec<String> = av.iter().map(|(k, _)| k.to_string()).collect();
        keys.sort();
        for key_name in keys {
            let node = match av.get(&key_name) {
                Some(n) => n,
                None => continue,
            };
            if let Some(up) = parse_special_upgrade(node) {
                out.push((av_name.clone(), key_name, up));
            }
        }
    }
    out
}

/// Convenience over [`collect_upgrades`]: empty when no VPK oracle is
/// configured (loud skip belongs to the caller).
pub fn load_upgrades(
    vpk_dir: Option<&str>,
) -> Result<Vec<(String, String, SpecialUpgrade)>, String> {
    match vpk_dir {
        None => Ok(Vec::new()),
        Some(dir) => {
            let values = crate::specials::collect_ability_values(dir)?;
            Ok(collect_upgrades(&values))
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::fact::FactSource;
    use crate::kv::{self, Kv, OrderedMap};

    /// Finger-of-Death-shaped `AbilityValues` block: 3-level damage run,
    /// scepter delta, talent-linked per-kill damage, one facet variant and
    /// a scepter-gated radius. Numbers mirror the checked-in
    /// `ability_specials.gen.hpp` rows for `lion_finger_of_death`
    /// (damage 570/685/800 +100 scepter; damage_per_kill 20 +20 talent).
    fn finger_values() -> OrderedMap {
        kv::parse(
            "\"lion_finger_of_death\" {\"AbilityValues\" {\
             \"damage\" {\"value\" \"570 685 800\" \"special_bonus_scepter\" \"+100\"} \
             \"damage_per_kill\" {\"value\" \"20\" \"special_bonus_unique_lion_8\" \"+20\"} \
             \"splash_radius_scepter\" {\"value\" \"300\" \"RequiresScepter\" \"1\"} \
             \"punch_bonus_damage_base\" {\"value\" \"50 60 70\" \"special_bonus_facet_lion_1\" \"+10\"} \
             }}",
        )
    }

    fn ability_values() -> OrderedMap {
<<<<<<< HEAD
        let binding = finger_values();
        let ab = match binding.get("lion_finger_of_death") {
=======
        let fv = finger_values();
        let ab = match fv.get("lion_finger_of_death") {
>>>>>>> origin/dev
            Some(Kv::Table(t)) => t,
            _ => panic!("fixture ability missing"),
        };
        match ab.get("AbilityValues") {
            Some(Kv::Table(t)) => t.clone(),
            _ => panic!("fixture AbilityValues missing"),
        }
    }

    #[test]
    fn finger_damage_levels_match_kv() {
        let av = ability_values();
        let up = parse_special_upgrade(av.get("damage").unwrap()).expect("damage row");
        assert_eq!(up.base, vec![570.0, 685.0, 800.0]);
        assert_eq!(up.source(), FactSource::Kv);
        assert!(up.source().is_trusted());
    }

    #[test]
    fn finger_scepter_value_is_recorded() {
        let av = ability_values();
        let up = parse_special_upgrade(av.get("damage").unwrap()).expect("damage row");
        assert_eq!(up.scepter, vec![100.0]);
        assert!(up.talent_name.is_none());
    }

    #[test]
    fn finger_talent_is_linked_to_damage_special() {
        let av = ability_values();
        let up = parse_special_upgrade(av.get("damage_per_kill").unwrap()).expect("per-kill row");
        assert_eq!(
            up.talent_name.as_deref(),
            Some("special_bonus_unique_lion_8")
        );
        assert_eq!(up.talent, vec![20.0]);
        assert_eq!(up.talent_op, '+');
        assert_eq!(up.source(), FactSource::Kv);
    }

    #[test]
    fn finger_requires_scepter_flag_is_kept() {
        let av = ability_values();
        let up =
            parse_special_upgrade(av.get("splash_radius_scepter").unwrap()).expect("radius row");
        assert!(up.requires_scepter);
        assert!(!up.requires_shard);
        assert_eq!(up.base, vec![300.0]);
    }

    #[test]
    fn finger_facet_variant_is_a_fact_not_skipped() {
        let av = ability_values();
        let up =
            parse_special_upgrade(av.get("punch_bonus_damage_base").unwrap()).expect("facet row");
        assert_eq!(up.facets.len(), 1);
        assert_eq!(up.facets[0].name, "special_bonus_facet_lion_1");
        assert_eq!(up.facets[0].delta, vec![10.0]);
    }

    #[test]
    fn dynamic_and_ambiguous_rows_are_skipped_like_specials() {
        let dyn_table = kv::parse(
            "\"a\" {\"AbilityValues\" {\"x\" {\"value\" \"1 2\" \"dynamic_value\" \"1\"}}}",
        );
        let av = match dyn_table.get("a") {
            Some(Kv::Table(t)) => match t.get("AbilityValues") {
                Some(Kv::Table(v)) => v,
                _ => panic!("fixture AbilityValues"),
            },
            _ => panic!("fixture"),
        };
        let av = match av.get("AbilityValues") {
            Some(Kv::Table(t)) => t,
            _ => panic!("fixture"),
        };
        assert!(parse_special_upgrade(av.get("x").unwrap()).is_none());
        let amb = kv::parse(
            "\"a\" {\"AbilityValues\" {\"x\" {\"value\" \"100\" \
             \"special_bonus_unique_a_1\" \"+10\" \"special_bonus_unique_a_2\" \"+20\"}}}",
        );
        let av = match amb.get("a") {
            Some(Kv::Table(t)) => match t.get("AbilityValues") {
                Some(Kv::Table(v)) => v,
                _ => panic!("fixture AbilityValues"),
            },
            _ => panic!("fixture"),
        };
        let av = match av.get("AbilityValues") {
            Some(Kv::Table(t)) => t,
            _ => panic!("fixture"),
        };
        assert!(parse_special_upgrade(av.get("x").unwrap()).is_none());
    }

    #[test]
    fn collect_upgrades_sorts_and_keeps_names() {
        let mut values = OrderedMap::new();
        values.insert(
            "lion_finger_of_death".to_string(),
            Kv::Table(ability_values()),
        );
        let all = collect_upgrades(&values);
        assert_eq!(all.len(), 4);
        let keys: Vec<&str> = all.iter().map(|(_, k, _)| k.as_str()).collect();
        assert_eq!(
            keys,
            vec![
                "damage",
                "damage_per_kill",
                "punch_bonus_damage_base",
                "splash_radius_scepter"
            ]
        );
        assert!(all.iter().all(|(_, _, u)| u.source() == FactSource::Kv));
    }
}
