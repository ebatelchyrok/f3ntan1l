//! Ability effects + roles from game facts (SAM-138/K4).
//!
//! Wrapper-master.zip roles (`INuke`/`IDisable`/…) are a stale third-party
//! source: `LionImpale` (stun) and `LionVoodoo` (hex) read `kIsDisable =
//! false` from it. Roles here derive from game data instead:
//!
//! - ability → modifiers: naming convention (`modifier_<ability>[_suffix]`,
//!   Heuristic), KV-declared references (`AbilityModifierSupportValue` et
//!   al., Kv), CUE pins (`abilityModifiers`, Curated). Schema
//!   `CDOTA_Modifier_*` classes feed the known-modifier set (existence).
//! - Nuke: damage in `AbilityValues`/`AbilityDamage` plus a set
//!   `AbilityUnitDamageType` (Kv).
//! - Disable: an applied modifier carries a CC state (Stunned, Hexed,
//!   Rooted, Silenced, Muted, Disarmed, Sleep, Fear, Taunt, Break).
//!   Invulnerable, MagicImmune and Invisible are self-states and never
//!   imply Disable (BKB grants MagicImmune to self — not a Disable).
//! - Shield, HealthRestore, ManaRestore: CUE `modifierStates` role column
//!   (Curated).
//!
//! Gate (codegen_v4.md §1 п.3): a role reaches `kIs*` only from a trusted
//! source. Heuristic links yield Heuristic role facts, which the caller
//! must not publish without a CUE pin.

use std::collections::{HashMap, HashSet};

use crate::fact::{Fact, FactSource};
use crate::kv::{Kv, OrderedMap};

/// All 13 modifier states (task K4), in canonical order.
pub const MODIFIER_STATES: [&str; 13] = [
    "Stunned",
    "Hexed",
    "Rooted",
    "Silenced",
    "Muted",
    "Disarmed",
    "Sleep",
    "Fear",
    "Taunt",
    "Break",
    "Invulnerable",
    "MagicImmune",
    "Invisible",
];

/// CC states that make an ability a Disable. The remaining three states
/// (`Invulnerable`, `MagicImmune`, `Invisible`) are self-buff states.
pub const DISABLE_STATES: [&str; 10] = [
    "Stunned", "Hexed", "Rooted", "Silenced", "Muted", "Disarmed", "Sleep", "Fear", "Taunt",
    "Break",
];

/// Role slots, matching `AbilityMeta.roles` order
/// (Nuke, Disable, Shield, HealthRestore, ManaRestore).
pub const ROLE_NAMES: [&str; 5] = ["Nuke", "Disable", "Shield", "HealthRestore", "ManaRestore"];

/// One curated `modifierStates` row (mirrors `canonical_effects.cue`).
#[derive(Debug, Clone, Default, serde::Deserialize)]
pub struct ModifierSemantics {
    #[serde(default)]
    pub states: Vec<String>,
    #[serde(default)]
    pub roles: Vec<String>,
}

/// Ability → modifier pins from `abilityModifiers` (ability raw name →
/// curated modifier names).
pub type AbilityModifierPins = HashMap<String, Vec<String>>;

/// Modifier → semantics from `modifierStates`.
pub type ModifierSemanticsTable = HashMap<String, ModifierSemantics>;

/// Lowercase alphanumeric + `_`: the space where `SheepStick` (schema),
// `sheepstick` (game KV) and `sheep_stick` spellings all meet.
pub fn normalize_modifier(name: &str) -> String {
    name.chars()
        .flat_map(|c| c.to_lowercase())
        .filter(|c| c.is_ascii_alphanumeric() || *c == '_')
        .collect()
}

/// Known-modifier lookup: normalized name → canonical spelling (first wins,
/// so the table order is the priority order).
pub fn known_modifier_map(names: impl IntoIterator<Item = String>) -> HashMap<String, String> {
    let mut out = HashMap::new();
    for n in names {
        out.entry(normalize_modifier(&n)).or_insert(n);
    }
    out
}

/// Naming-convention links: exact `modifier_<ability>` plus
/// `modifier_<ability>[_...]` prefix hits. Heuristic facts.
pub fn name_convention_links(
    ability_raw: &str,
    known: &HashMap<String, String>,
) -> Vec<Fact<String>> {
    let base = format!("modifier_{}", normalize_modifier(ability_raw));
    let prefix = format!("{base}_");
    let mut hits: Vec<&String> = known
        .iter()
        .filter(|(norm, _)| *norm == &base || norm.starts_with(&prefix))
        .map(|(_, canon)| canon)
        .collect();
    hits.sort();
    hits.dedup();
    hits.into_iter()
        .map(|m| Fact::heuristic(m.clone(), format!("name-convention:{ability_raw}->{m}")))
        .collect()
}

/// Known-modifier tokens inside one KV string value (whitespace-separated,
// `modifier_…` only), canonical spellings, sorted.
fn kv_modifier_tokens(value: &str, known: &HashMap<String, String>) -> Vec<String> {
    let mut out = Vec::new();
    for tok in value.split_whitespace() {
        let norm = normalize_modifier(tok);
        if !norm.starts_with("modifier_") {
            continue;
        }
        if let Some(canon) = known.get(&norm) {
            if !out.contains(canon) {
                out.push(canon.clone());
            }
        }
    }
    out.sort();
    out
}

/// KV-declared modifier references: values of keys mentioning `modifier`
/// (`AbilityModifierSupportValue` et al.) at the top level or inside
/// `AbilityValues`. Kv facts.
pub fn kv_modifier_links(
    ability_raw: &str,
    block: &OrderedMap,
    known: &HashMap<String, String>,
) -> Vec<Fact<String>> {
    let mut mods: Vec<String> = Vec::new();
    let mut scan = |key: &str, value: &Kv| {
        if !key.to_lowercase().contains("modifier") {
            return;
        }
        let text = match value {
            Kv::Str(s) => s.clone(),
            Kv::Table(t) => t.get_str("value").unwrap_or_default().to_string(),
        };
        for m in kv_modifier_tokens(&text, known) {
            if !mods.contains(&m) {
                mods.push(m);
            }
        }
    };
    for (k, v) in block.iter() {
        scan(k, v);
    }
    if let Some(av) = block.get_table("AbilityValues") {
        for (k, v) in av.iter() {
            scan(k, v);
        }
    }
    mods.sort();
    mods.into_iter()
        .map(|m| {
            Fact::kv(
                m.clone(),
                format!("{ability_raw}:AbilityModifierSupportValue->{m}"),
            )
        })
        .collect()
}

/// Curated `abilityModifiers` pins. Curated facts.
pub fn pinned_modifier_links(ability_raw: &str, pins: &AbilityModifierPins) -> Vec<Fact<String>> {
    let mut mods: Vec<String> = pins.get(ability_raw).cloned().unwrap_or_default();
    mods.sort();
    mods.dedup();
    mods.into_iter()
        .map(|m| Fact::curated(m.clone(), format!("abilityModifiers:{ability_raw}->{m}")))
        .collect()
}

/// All ability → modifier links: pins + KV + naming convention, deduped by
/// modifier (first source wins: Curated, then Kv, then Heuristic).
pub fn ability_modifier_links(
    ability_raw: &str,
    block: Option<&OrderedMap>,
    pins: &AbilityModifierPins,
    known: &HashMap<String, String>,
) -> Vec<Fact<String>> {
    let mut out: Vec<Fact<String>> = Vec::new();
    let mut seen: HashSet<String> = HashSet::new();
    for f in pinned_modifier_links(ability_raw, pins)
        .into_iter()
        .chain(
            block
                .map(|b| kv_modifier_links(ability_raw, b, known))
                .unwrap_or_default(),
        )
        .chain(name_convention_links(ability_raw, known))
    {
        if seen.insert(f.value.clone()) {
            out.push(f);
        }
    }
    out.sort_by(|a, b| a.value.cmp(&b.value));
    out
}

/// Any nonzero numeric token in a whitespace-separated value list.
fn has_nonzero_number(value: &str) -> bool {
    value
        .split_whitespace()
        .filter_map(|t| t.parse::<f64>().ok())
        .any(|n| n != 0.0)
}

/// Damage value behind one `AbilityValues`/special entry (plain string or
/// `{ value "…" }` table).
fn entry_damage(value: &Kv) -> bool {
    match value {
        Kv::Str(s) => has_nonzero_number(s),
        Kv::Table(t) => t.get_str("value").map(has_nonzero_number).unwrap_or(false),
    }
}

/// Nuke from KV: damage in `AbilityDamage` or any `AbilityValues` /
/// `AbilitySpecial` `*damage*` entry, plus a set non-`NONE`
/// `AbilityUnitDamageType`. Kv fact; without a KV block the caller keeps
/// the wrapper fallback (unknown, not false).
pub fn nuke_from_kv(ability_raw: &str, block: &OrderedMap) -> Fact<bool> {
    let dtype = block.get_str("AbilityUnitDamageType").unwrap_or_default();
    if dtype.is_empty() || dtype == "DAMAGE_TYPE_NONE" {
        return Fact::kv(
            false,
            format!("{ability_raw}:AbilityUnitDamageType missing-or-none"),
        );
    }
    let mut damage = block
        .get_str("AbilityDamage")
        .map(has_nonzero_number)
        .unwrap_or(false);
    if !damage {
        if let Some(av) = block.get_table("AbilityValues") {
            damage = av
                .iter()
                .filter(|(k, _)| k.to_lowercase().contains("damage"))
                .any(|(_, v)| entry_damage(v));
        }
    }
    if !damage {
        if let Some(spec) = block.get_table("AbilitySpecial") {
            damage = spec.iter().any(|(_, sub)| match sub {
                Kv::Table(t) => t
                    .iter()
                    .filter(|(k, _)| *k != "var_type" && k.to_lowercase().contains("damage"))
                    .any(|(_, v)| entry_damage(v)),
                Kv::Str(s) => has_nonzero_number(s),
            });
        }
    }
    Fact::kv(
        damage,
        format!("{ability_raw}:AbilityDamage+AbilityUnitDamageType"),
    )
}

/// Inferred roles plus the exact disabling states (`DisableSet`, K6 form).
#[derive(Debug, Clone)]
pub struct RoleInference {
    pub roles: [Fact<bool>; 5],
    pub disables: Vec<String>,
}

fn no_role(detail: &str) -> Fact<bool> {
    Fact::heuristic(false, detail.to_string())
}

/// Roles from applied-modifier links + the curated semantics table.
/// A role is trusted iff a trusted link contributes it; Heuristic links
/// yield Heuristic role facts (blocked from `kIs*` without a CUE pin).
pub fn roles_from_effects(
    ability_raw: &str,
    links: &[Fact<String>],
    semantics: &ModifierSemanticsTable,
) -> RoleInference {
    let mut disable_src: Option<&Fact<String>> = None;
    let mut disables: Vec<String> = Vec::new();
    let mut shield_src: Option<&Fact<String>> = None;
    let mut heal_src: Option<&Fact<String>> = None;
    let mut mana_src: Option<&Fact<String>> = None;
    let mut ordered: Vec<&Fact<String>> = links.iter().collect();
    ordered.sort_by(|a, b| a.value.cmp(&b.value));
    for link in ordered {
        let sem = match semantics.get(&link.value) {
            Some(s) => s,
            None => continue,
        };
        for st in &sem.states {
            if DISABLE_STATES.contains(&st.as_str()) {
                if !disables.contains(st) {
                    disables.push(st.clone());
                }
                if disable_src
                    .map(|f: &Fact<String>| !f.source.is_trusted())
                    .unwrap_or(true)
                    && link.source.is_trusted()
                {
                    disable_src = Some(link);
                }
            }
        }
        // One inline block per role slot (same shape as `disable_src` above):
        // direct assignment keeps the borrow in the covariant `Option`
        // position, which the pinned CI toolchain accepts.
        if sem.roles.iter().any(|r| r == "Shield")
            && shield_src
                .map(|f: &Fact<String>| !f.source.is_trusted())
                .unwrap_or(true)
            && link.source.is_trusted()
        {
            shield_src = Some(link);
        }
        if sem.roles.iter().any(|r| r == "HealthRestore")
            && heal_src
                .map(|f: &Fact<String>| !f.source.is_trusted())
                .unwrap_or(true)
            && link.source.is_trusted()
        {
            heal_src = Some(link);
        }
        if sem.roles.iter().any(|r| r == "ManaRestore")
            && mana_src
                .map(|f: &Fact<String>| !f.source.is_trusted())
                .unwrap_or(true)
            && link.source.is_trusted()
        {
            mana_src = Some(link);
        }
    }
    disables.sort();
    let role = |slot: Option<&Fact<String>>, name: &str, value: bool| -> Fact<bool> {
        match slot {
            Some(link) => Fact::new(
                value,
                link.source,
                format!("{ability_raw}:{name} via {} ({})", link.value, link.detail),
            ),
            None if value => {
                Fact::heuristic(true, format!("{ability_raw}:{name} via untrusted link"))
            }
            None => no_role(&format!("{ability_raw}:no {name} in effects")),
        }
    };
    let has_disable = !disables.is_empty();
    RoleInference {
        roles: [
            no_role(&format!("{ability_raw}:nuke needs KV damage facts")),
            role(disable_src, "Disable", has_disable),
            role(shield_src, "Shield", shield_src.is_some()),
            role(heal_src, "HealthRestore", heal_src.is_some()),
            role(mana_src, "ManaRestore", mana_src.is_some()),
        ],
        disables,
    }
}

/// Weakest-link check for the report: every role/link fact must either be
/// trusted or CUE-pinned. Heuristic facts never reach `kIs*` (the caller
/// gates on `FactSource::is_trusted`).
pub fn untrusted_blockers(links: &[Fact<String>], roles: &[Fact<bool>; 5]) -> Vec<String> {
    let mut out: Vec<String> = links
        .iter()
        .filter(|f| !f.source.is_trusted())
        .map(|f| format!("link {} ({})", f.value, f.detail))
        .collect();
    for (role, fact) in ROLE_NAMES.iter().zip(roles.iter()) {
        if fact.value && !fact.source.is_trusted() {
            out.push(format!("role {role} ({})", fact.detail));
        }
    }
    out.sort();
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    fn table(rows: &[(&str, &[&str], &[&str])]) -> ModifierSemanticsTable {
        rows.iter()
            .map(|(m, st, r)| {
                (
                    m.to_string(),
                    ModifierSemantics {
                        states: st.iter().map(|s| s.to_string()).collect(),
                        roles: r.iter().map(|s| s.to_string()).collect(),
                    },
                )
            })
            .collect()
    }

    fn known(names: &[&str]) -> HashMap<String, String> {
        known_modifier_map(names.iter().map(|s| s.to_string()))
    }

    fn block(text: &str) -> OrderedMap {
        crate::kv::parse(text)
    }

    /// Every `modifier_…` literal in `canonical_effects.cue` names a
    /// committed `BuffId` enumerator (QA: each table row references an
    /// existing modifier). Offline: reads the two committed files, no `cue`.
    fn cue_modifier_literals(text: &str) -> Vec<String> {
        let mut out = Vec::new();
        let mut rest = text;
        while let Some(i) = rest.find("\"modifier_") {
            let s = &rest[i + 1..];
            if let Some(end) = s.find('"') {
                let lit = &s[..end];
                if lit
                    .chars()
                    .all(|c| c.is_ascii_lowercase() || c.is_ascii_digit() || c == '_')
                    && !out.contains(&lit.to_string())
                {
                    out.push(lit.to_string());
                }
                rest = &s[end + 1..];
            } else {
                break;
            }
        }
        out.sort();
        out
    }

    #[test]
    fn cue_table_rows_reference_existing_modifiers() {
        let root = concat!(env!("CARGO_MANIFEST_DIR"), "/../..");
        let cue =
            std::fs::read_to_string(format!("{root}/tools/codegen-cue/canonical_effects.cue"))
                .expect("canonical_effects.cue must be readable");
        let lits = cue_modifier_literals(&cue);
        assert!(!lits.is_empty(), "CUE table must pin at least one modifier");
        let dom = std::fs::read_to_string(format!(
            "{root}/sdk/include/dota/generated/domain_ids.gen.hpp"
        ))
        .expect("domain_ids.gen.hpp must be readable");
        let buffs: std::collections::HashSet<String> =
            crate::report::parse_enum_idents(&dom, "BuffId")
                .into_iter()
                .collect();
        assert!(!buffs.is_empty(), "BuffId enum must parse");
        for m in &lits {
            let stem = m.strip_prefix("modifier_").unwrap_or(m);
            let ident = format!("Modifier_{}", crate::ident::to_pascal(stem));
            assert!(
                buffs.contains(&ident),
                "CUE row {m} has no BuffId::{ident} in domain_ids.gen.hpp"
            );
        }
    }

    #[test]
    fn lion_voodoo_is_disable_hex() {
        // QA: LionVoodoo → Disable(Hex); link is a Curated pin.
        let pins: AbilityModifierPins = [(
            "lion_voodoo".to_string(),
            vec!["modifier_lion_voodoo".to_string()],
        )]
        .into_iter()
        .collect();
        let sem = table(&[("modifier_lion_voodoo", &["Hexed"], &[])]);
        let links = ability_modifier_links("lion_voodoo", None, &pins, &known(&[]));
        assert_eq!(links.len(), 1);
        assert_eq!(links[0].source, FactSource::Curated);
        let inf = roles_from_effects("lion_voodoo", &links, &sem);
        assert!(inf.roles[1].value);
        assert_eq!(inf.roles[1].source, FactSource::Curated);
        assert!(inf.roles[1].source.is_trusted());
        assert_eq!(inf.disables, vec!["Hexed".to_string()]);
        assert!(!inf.roles[0].value); // Nuke needs KV, not effects
    }

    #[test]
    fn lion_impale_is_nuke_and_disable_stun() {
        // QA: LionImpale → Nuke + Disable(Stun).
        let b = block(
            "\"lion_impale\" {\"AbilityDamage\" \"80 140 200 260\" \
             \"AbilityUnitDamageType\" \"DAMAGE_TYPE_MAGICAL\" \
             \"AbilityValues\" {\"damage\" {\"value\" \"80 140 200 260\"}}}",
        );
        let ab = b.get_table("lion_impale").unwrap();
        let nuke = nuke_from_kv("lion_impale", ab);
        assert!(nuke.value);
        assert_eq!(nuke.source, FactSource::Kv);
        let pins: AbilityModifierPins = [(
            "lion_impale".to_string(),
            vec!["modifier_lion_impale".to_string()],
        )]
        .into_iter()
        .collect();
        let sem = table(&[("modifier_lion_impale", &["Stunned"], &[])]);
        let links = ability_modifier_links("lion_impale", Some(ab), &pins, &known(&[]));
        let inf = roles_from_effects("lion_impale", &links, &sem);
        assert!(inf.roles[1].value);
        assert_eq!(inf.disables, vec!["Stunned".to_string()]);
    }

    #[test]
    fn lion_mana_drain_is_not_disable() {
        // QA: LionManaDrain → not Disable (drain has no CC state).
        let pins: AbilityModifierPins = [(
            "lion_mana_drain".to_string(),
            vec!["modifier_lion_mana_drain".to_string()],
        )]
        .into_iter()
        .collect();
        let sem = table(&[("modifier_lion_mana_drain", &[], &[])]);
        let links = ability_modifier_links("lion_mana_drain", None, &pins, &known(&[]));
        let inf = roles_from_effects("lion_mana_drain", &links, &sem);
        assert!(!inf.roles[1].value);
        assert!(inf.disables.is_empty());
    }

    #[test]
    fn sheepstick_is_disable_hex_silence_disarm() {
        // QA: Sheepstick → Disable(Hex, Silence, Disarm).
        let pins: AbilityModifierPins = [(
            "item_sheepstick".to_string(),
            vec!["modifier_sheepstick_debuff".to_string()],
        )]
        .into_iter()
        .collect();
        let sem = table(&[(
            "modifier_sheepstick_debuff",
            &["Hexed", "Silenced", "Disarmed"],
            &[],
        )]);
        let links = ability_modifier_links("item_sheepstick", None, &pins, &known(&[]));
        let inf = roles_from_effects("item_sheepstick", &links, &sem);
        assert!(inf.roles[1].value);
        assert_eq!(inf.disables, vec!["Disarmed", "Hexed", "Silenced"]);
    }

    #[test]
    fn bkb_is_magic_immune_on_self_not_disable() {
        // QA: BKB → MagicImmune on self (not Disable).
        let pins: AbilityModifierPins = [(
            "item_black_king_bar".to_string(),
            vec!["modifier_black_king_bar_immune".to_string()],
        )]
        .into_iter()
        .collect();
        let sem = table(&[(("modifier_black_king_bar_immune"), &["MagicImmune"], &[])]);
        let links = ability_modifier_links("item_black_king_bar", None, &pins, &known(&[]));
        let inf = roles_from_effects("item_black_king_bar", &links, &sem);
        assert!(!inf.roles[1].value);
        assert!(inf.disables.is_empty());
    }

    #[test]
    fn heuristic_link_needs_cue_pin_for_public_api() {
        // Naming-convention links are Heuristic: the Disable role they imply
        // is blocked from kIs* until a CUE pin exists.
        let sem = table(&[("modifier_lion_voodoo", &["Hexed"], &[])]);
        let links = ability_modifier_links(
            "lion_voodoo",
            None,
            &AbilityModifierPins::new(),
            &known(&["modifier_lion_voodoo"]),
        );
        assert_eq!(links.len(), 1);
        assert_eq!(links[0].source, FactSource::Heuristic);
        let inf = roles_from_effects("lion_voodoo", &links, &sem);
        assert!(inf.roles[1].value); // IR knows it…
        assert!(!inf.roles[1].source.is_trusted()); // …but kIs* must not take it
        assert!(!untrusted_blockers(&links, &inf.roles).is_empty());
    }

    #[test]
    fn nuke_needs_damage_and_type() {
        // Damage without a damage type (or type NONE) is not a Nuke.
        let no_type = block("\"a\" {\"AbilityDamage\" \"100\"}");
        let t = no_type.get_table("a").unwrap();
        assert!(!nuke_from_kv("a", t).value);
        let none = block(
            "\"a\" {\"AbilityDamage\" \"100\" \"AbilityUnitDamageType\" \"DAMAGE_TYPE_NONE\"}",
        );
        let t = none.get_table("a").unwrap();
        assert!(!nuke_from_kv("a", t).value);
        let no_damage = block(
            "\"a\" {\"AbilityDamage\" \"0\" \"AbilityUnitDamageType\" \"DAMAGE_TYPE_MAGICAL\"}",
        );
        let t = no_damage.get_table("a").unwrap();
        assert!(!nuke_from_kv("a", t).value);
    }

    #[test]
    fn kv_modifier_support_value_is_kv_link() {
        // AbilityModifierSupportValue naming a known modifier is a Kv link.
        let b = block("\"lion_voodoo\" {\"AbilityModifierSupportValue\" \"modifier_lion_voodoo\"}");
        let ab = b.get_table("lion_voodoo").unwrap();
        let links = kv_modifier_links("lion_voodoo", ab, &known(&["modifier_lion_voodoo"]));
        assert_eq!(links.len(), 1);
        assert_eq!(links[0].source, FactSource::Kv);
        // Unknown modifiers never become links (no guessing).
        let links = kv_modifier_links("lion_voodoo", ab, &known(&[]));
        assert!(links.is_empty());
    }

    #[test]
    fn shield_and_restores_come_from_cue_roles() {
        let pins: AbilityModifierPins = [
            (
                "abaddon_aphotic_shield".to_string(),
                vec!["modifier_abaddon_aphotic_shield".to_string()],
            ),
            (
                "item_bottle".to_string(),
                vec!["modifier_bottle_regeneration".to_string()],
            ),
        ]
        .into_iter()
        .collect();
        let sem = table(&[
            ("modifier_abaddon_aphotic_shield", &[], &["Shield"]),
            (
                "modifier_bottle_regeneration",
                &[],
                &["HealthRestore", "ManaRestore"],
            ),
        ]);
        let known_empty = known(&[]);
        let shield = roles_from_effects(
            "abaddon_aphotic_shield",
            &ability_modifier_links("abaddon_aphotic_shield", None, &pins, &known_empty),
            &sem,
        );
        assert!(shield.roles[2].value);
        assert_eq!(shield.roles[2].source, FactSource::Curated);
        assert!(!shield.roles[1].value);
        let bottle = roles_from_effects(
            "item_bottle",
            &ability_modifier_links("item_bottle", None, &pins, &known_empty),
            &sem,
        );
        assert!(bottle.roles[3].value);
        assert!(bottle.roles[4].value);
    }
}
