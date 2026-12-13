//! Fact provenance (SAM-135/K1): every IR fact knows its source.
//!
//! Sources mirror `docs/codegen_v4.md` §2.1: game data (KV/loc/schema/
//! protobuf/game-events), curated CUE overrides, naming heuristics and
//! third-party code (`wrapper-master.zip`). A `Heuristic` fact carries the
//! rule that fired; an unknown source is never invented — it is `Heuristic`
//! with a description.

use std::fmt;

/// Where one IR fact comes from.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, PartialOrd, Ord)]
pub enum FactSource {
    /// `scripts/npc/*.txt` KeyValues (abilities, heroes, items, units).
    Kv,
    /// Localisation tokens (`%`-markers, display names).
    Loc,
    /// Schema dump (classes, fields, enums).
    Schema,
    /// Protobuf messages.
    Proto,
    /// `*.gameevents` files.
    GameEvents,
    /// Curated CUE overrides / pins with justification.
    Curated,
    /// Naming heuristic; `detail` names the rule that fired.
    Heuristic,
    /// `third_party/wrapper-master.zip` scraping.
    ThirdParty,
}

impl FactSource {
    /// Stable lowercase name for the report.
    pub fn as_str(self) -> &'static str {
        match self {
            FactSource::Kv => "kv",
            FactSource::Loc => "loc",
            FactSource::Schema => "schema",
            FactSource::Proto => "proto",
            FactSource::GameEvents => "gameevents",
            FactSource::Curated => "curated",
            FactSource::Heuristic => "heuristic",
            FactSource::ThirdParty => "thirdparty",
        }
    }

    /// Heuristic and third-party facts are untrusted: they must not enter
    /// the public API without a CUE pin (codegen_v4.md §1 п.3).
    pub fn is_trusted(self) -> bool {
        !matches!(self, FactSource::Heuristic | FactSource::ThirdParty)
    }
}

impl fmt::Display for FactSource {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(self.as_str())
    }
}

/// One IR fact plus its provenance. `detail` is the key or file the fact
/// came from; for `Heuristic` it names the rule that fired.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Fact<T> {
    pub value: T,
    pub source: FactSource,
    pub detail: String,
}

impl<T> Fact<T> {
    pub fn new(value: T, source: FactSource, detail: impl Into<String>) -> Self {
        Self {
            value,
            source,
            detail: detail.into(),
        }
    }

    /// KeyValues fact, e.g. `AbilityBehavior` for `lion_impale`.
    pub fn kv(value: T, key: impl Into<String>) -> Self {
        Self::new(value, FactSource::Kv, key)
    }

    /// Curated CUE pin/override.
    pub fn curated(value: T, detail: impl Into<String>) -> Self {
        Self::new(value, FactSource::Curated, detail)
    }

    /// Naming-heuristic fact; `rule` names the rule that fired.
    pub fn heuristic(value: T, rule: impl Into<String>) -> Self {
        Self::new(value, FactSource::Heuristic, rule)
    }

    /// Third-party (`wrapper-master.zip`) fact.
    pub fn third_party(value: T, detail: impl Into<String>) -> Self {
        Self::new(value, FactSource::ThirdParty, detail)
    }

    /// Localisation-token fact (display names, `%`-markers).
    pub fn loc(value: T, detail: impl Into<String>) -> Self {
        Self::new(value, FactSource::Loc, detail)
    }

    /// Schema-dump fact (classes, fields, enums).
    pub fn schema(value: T, detail: impl Into<String>) -> Self {
        Self::new(value, FactSource::Schema, detail)
    }

    /// Protobuf-message fact.
    pub fn proto(value: T, detail: impl Into<String>) -> Self {
        Self::new(value, FactSource::Proto, detail)
    }

    /// Game-events-file fact (`*.gameevents`).
    pub fn game_events(value: T, detail: impl Into<String>) -> Self {
        Self::new(value, FactSource::GameEvents, detail)
    }

    pub fn map<U>(self, f: impl FnOnce(T) -> U) -> Fact<U> {
        Fact {
            value: f(self.value),
            source: self.source,
            detail: self.detail,
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn kv_fact_carries_kv_source_and_key() {
        // A fact parsed from game KV (e.g. AbilityBehavior) is Kv.
        let block = crate::kv::parse(
            "\"lion_impale\" {\"AbilityBehavior\" \"DOTA_ABILITY_BEHAVIOR_POINT\"}",
        );
        let table = block.get_table("lion_impale").unwrap();
        let beh = table
            .get_str("AbilityBehavior")
            .unwrap_or_default()
            .to_string();
        let fact = Fact::kv(beh.clone(), "npc_abilities.txt:lion_impale.AbilityBehavior");
        assert_eq!(fact.source, FactSource::Kv);
        assert_eq!(fact.value, "DOTA_ABILITY_BEHAVIOR_POINT");
        assert!(fact.detail.contains("lion_impale"));
    }

    #[test]
    fn pin_fact_is_curated() {
        // A fact from a CUE pin (specialKindTables) is Curated.
        let fact = Fact::curated("Distance".to_string(), "pin:blink_range");
        assert_eq!(fact.source, FactSource::Curated);
        assert!(fact.source.is_trusted());
    }

    #[test]
    fn word_rule_fact_is_heuristic_with_rule_name() {
        // A fact inferred from words in the name is Heuristic + rule name.
        let fact = Fact::heuristic("Duration".to_string(), "duration-noun:duration");
        assert_eq!(fact.source, FactSource::Heuristic);
        assert_eq!(fact.detail, "duration-noun:duration");
        assert!(!fact.source.is_trusted());
        assert!(!FactSource::ThirdParty.is_trusted());
    }

    #[test]
    fn source_names_are_stable_and_sorted() {
        let mut names = vec![
            FactSource::ThirdParty,
            FactSource::Kv,
            FactSource::Curated,
            FactSource::Heuristic,
        ];
        names.sort_by_key(|s| s.as_str());
        let names: Vec<&str> = names.iter().map(|s| s.as_str()).collect();
        assert_eq!(names, vec!["curated", "heuristic", "kv", "thirdparty"]);
    }
}
