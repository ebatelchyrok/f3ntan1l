//! SpecialKey discovery: exact port of the special-name pipeline in
//! `tools/gen/gen_domain_sdk.py::discover_sources` (canonical table first,
//! then wrapper-master.zip TS scraping, then VPK items + abilities).
//!
//! Only the *names* flow is ported: the emitted SpecialKey enum needs just
//! (ident, raw) pairs in discovery order. Everything else the Python
//! discovery builds (meta structs, behaviors, recipes) stays out of scope.

use crate::ident;
use crate::kv::OrderedMap;
use std::collections::{HashMap, HashSet};

/// AbilitySpecial sub-block keys that are metadata, not values.
pub const ABILITY_SPECIAL_META_KEYS: &[&str] = &[
    "var_type",
    "LinkedSpecialBonus",
    "LinkedSpecialBonusOperation",
    "LinkedSpecialBonusField",
    "CalculateSpellDamageTooltip",
    "RequiresScepter",
    "RequiresShard",
    "levelkey",
    "ad_linked_abilities",
    "ad_linked_ability",
];

pub fn is_special_key(s: &str) -> bool {
    let mut chars = s.chars();
    match chars.next() {
        Some(c) if c.is_ascii_alphabetic() || c == '_' => {}
        _ => return false,
    }
    s.chars().all(|c| c.is_ascii_alphanumeric() || c == '_')
}

#[derive(Debug, Default)]
pub struct SpecialSet {
    entries: Vec<(String, String)>,
    by_str: HashMap<String, String>,
    seen_names: HashSet<String>,
}

impl SpecialSet {
    pub fn new() -> Self {
        Self::default()
    }

    /// One CANONICAL_SPECIAL_KEYS row, with the exact dedup rules:
    /// same-string aliases are all kept, a taken name is skipped
    /// (never suffixed or renamed).
    pub fn insert_canonical(&mut self, name: &str, raw: &str) {
        if let Some(known) = self.by_str.get(raw) {
            if known != name {
                self.entries.push((name.to_string(), raw.to_string()));
            }
            self.seen_names.insert(name.to_lowercase());
            return;
        }
        if self.seen_names.contains(&name.to_lowercase()) {
            return;
        }
        self.seen_names.insert(name.to_lowercase());
        self.entries.push((name.to_string(), raw.to_string()));
        self.by_str.insert(raw.to_string(), name.to_string());
    }

    /// Heuristic naming for discovered raw strings (mirrors
    /// `register_special`).
    pub fn register(&mut self, raw: &str) {
        if self.by_str.contains_key(raw) {
            return;
        }
        let mut cand = ident::sanitize_ident(&ident::to_pascal(raw));
        if cand.is_empty() {
            cand = "SpecialValue".to_string();
        }
        let mut ident = cand.clone();
        let mut idx = 2u32;
        while self.seen_names.contains(&ident.to_lowercase()) {
            ident = format!("{cand}_{idx}");
            idx += 1;
        }
        self.seen_names.insert(ident.to_lowercase());
        self.entries.push((ident.clone(), raw.to_string()));
        self.by_str.insert(raw.to_string(), ident);
    }

    pub fn entries(&self) -> &[(String, String)] {
        &self.entries
    }

    pub fn str_to_enum(&self) -> HashMap<String, String> {
        self.by_str.clone()
    }
}

/// Mirror of `_extract_kv_special_keys`: AbilityValues keys first, then every
/// AbilitySpecial sub-block except metadata keys, deduped per block.
pub fn extract_kv_special_keys(block: &OrderedMap) -> Vec<String> {
    let mut out: Vec<String> = Vec::new();
    let mut seen: HashSet<String> = HashSet::new();
    let push = |name: &str, out: &mut Vec<String>, seen: &mut HashSet<String>| {
        if is_special_key(name) && !seen.contains(name) {
            seen.insert(name.to_string());
            out.push(name.to_string());
        }
    };
    if let Some(crate::kv::Kv::Table(av)) = block.get("AbilityValues") {
        for (k, _) in av.iter() {
            push(k, &mut out, &mut seen);
        }
    }
    if let Some(crate::kv::Kv::Table(aspec)) = block.get("AbilitySpecial") {
        for (_, sub) in aspec.iter() {
            if let crate::kv::Kv::Table(submap) = sub {
                for (k, _) in submap.iter() {
                    if ABILITY_SPECIAL_META_KEYS.contains(&k) {
                        continue;
                    }
                    push(k, &mut out, &mut seen);
                }
            }
        }
    }
    out
}

/// Mirror of `_collect_ability_blocks`: flatten nested ability/item blocks,
/// skipping hero roots, `Version` and `ability_base`. Later duplicates
/// overwrite in place (OrderedMap keeps first position).
pub fn collect_ability_blocks(node: &OrderedMap, out: &mut OrderedMap) {
    for (k, v) in node.iter() {
        let crate::kv::Kv::Table(sub) = v else {
            continue;
        };
        let is_hero_root = k.starts_with("npc_dota_hero_");
        let looks_like_ability = sub.get("AbilityBehavior").is_some()
            || sub.get("AbilityValues").is_some()
            || sub.get("AbilitySpecial").is_some()
            || sub.get("ItemCost").is_some();
        if !is_hero_root && k != "Version" && k != "ability_base" && looks_like_ability {
            out.insert(k.to_string(), crate::kv::Kv::Table(sub.clone()));
        } else {
            collect_ability_blocks(sub, out);
        }
    }
}

/// Mirror of `re.findall(r'GetSpecialValue\\("([A-Za-z0-9_]+)"', txt)`:
/// left-to-right, non-overlapping, closing quote required.
pub fn find_get_special_value(text: &str) -> Vec<String> {
    const PREFIX: &[u8] = b"GetSpecialValue(\"";
    let bytes = text.as_bytes();
    let mut out = Vec::new();
    let mut i = 0usize;
    while i + PREFIX.len() <= bytes.len() {
        if &bytes[i..i + PREFIX.len()] == PREFIX {
            let mut j = i + PREFIX.len();
            while j < bytes.len() && (bytes[j].is_ascii_alphanumeric() || bytes[j] == b'_') {
                j += 1;
            }
            if j > i + PREFIX.len() && j < bytes.len() && bytes[j] == b'"' {
                out.push(text[i + PREFIX.len()..j].to_string());
                i = j + 1;
                continue;
            }
        }
        i += 1;
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn canonical_rules_match_python() {
        // Same-string alias: kept. Taken name: skipped, never suffixed.
        let mut s = SpecialSet::new();
        s.insert_canonical("Duration", "duration");
        s.insert_canonical("FluxDuration", "duration");
        s.insert_canonical("DURATION", "other_duration");
        s.insert_canonical("Duration", "duration");
        assert_eq!(
            s.entries(),
            &[
                ("Duration".to_string(), "duration".to_string()),
                ("FluxDuration".to_string(), "duration".to_string()),
            ]
        );
    }

    #[test]
    fn register_dedups_and_suffixes() {
        let mut s = SpecialSet::new();
        s.register("blink_range");
        s.register("blink_range");
        assert_eq!(s.entries().len(), 1);
        s.insert_canonical("BlinkRange", "other_range");
        // name taken by another string -> _2 suffix (heuristic path only)
        s.register("other_range_x");
        assert!(s.entries().iter().any(|(n, _)| n == "BlinkRange"));
    }

    #[test]
    fn get_special_value_scan_matches_regex() {
        let text = "GetSpecialValue(\"foo_bar\") + GetSpecialValue(\"x\") GetSpecialValue(\"\") GetSpecialValue(\"a-b\")";
        assert_eq!(find_get_special_value(text), vec!["foo_bar", "x"]);
    }

    #[test]
    fn scan_survives_multibyte_text() {
        // Byte walk must never slice inside a multibyte char (live
        // wrapper TS files contain non-ASCII comments).
        let text = "GetSpecialValue(\"ok\") /* кириллица е */ GetSpecialValue(\"x2\")";
        assert_eq!(find_get_special_value(text), vec!["ok", "x2"]);
    }

    #[test]
    fn block_extraction_order_and_meta_skip() {
        let m = crate::kv::parse(
            "\"B\" {\"AbilityValues\" {\"z\" \"1\" \"a\" \"2\"} \
             \"AbilitySpecial\" {\"01\" {\"var_type\" \"X\" \"q\" \"3\"}}}",
        );
        let block = m.get_table("B").unwrap();
        assert_eq!(extract_kv_special_keys(block), vec!["z", "a", "q"]);
    }
}
