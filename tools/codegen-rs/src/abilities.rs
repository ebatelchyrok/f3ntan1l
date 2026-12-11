//! AbilityId discovery + emission: exact port of the ability slice of
//! `discover_sources` (canonical table, class pins, wrapper abilities,
//! schema header filenames, VPK abilities + talents, lua anames) and the
//! AbilityId section of `write_domain_ids`.
//!
//! Only the section bytes are ported: `};`, blank, `enum AbilityId`,
//! `///` doc lines, `Ident = 0xHASHu,` rows, `};`. Talents carry no docs.

use crate::{discover, effects, ident, items, kv, vpk};
use std::collections::{HashMap, HashSet};

#[derive(Debug, serde::Deserialize)]
pub struct CanonicalAbility {
    #[serde(rename = "enumIdent")]
    pub enum_ident: String,
    pub name: String,
}

#[derive(Debug, serde::Deserialize)]
#[allow(dead_code)] // values feed future emitters; discovery needs the keys
pub struct AbilityClassPin {
    pub norm: String,
    pub cls: String,
}

pub struct AbilityDiscoveryInputs<'a> {
    pub canonical: &'a [CanonicalAbility],
    pub class_pins: &'a [AbilityClassPin],
    /// (enum, raw) SpecialKey pairs, seeded first like discover_sources.
    pub special_keys: &'a [(String, String)],
    pub wrapper_zip: Option<&'a str>,
    pub vpk_dir: Option<&'a str>,
    pub schema_roots: Vec<String>,
    pub lua_anames: Vec<String>,
    pub lua_behaviors: HashMap<String, Vec<String>>,
    pub class_tables: Option<&'a crate::classes::ClassTables>,
    /// K4 curated inputs (`cue export -e abilityModifiers` /
    /// `-e modifierStates`); `None` = facts unavailable, roles fall back
    /// to the wrapper ThirdParty source.
    pub ability_modifier_pins: Option<&'a effects::AbilityModifierPins>,
    pub modifier_semantics: Option<&'a effects::ModifierSemanticsTable>,
    /// K6 curated inputs (`cue export -e semanticMethods` /
    /// `-e specialKeyRenames`); empty = no semantic accessors, exact
    /// SpecialKey ties keep a legacy tail flagged in the report.
    pub semantic_pins: &'a [SemanticPin],
    pub special_renames: &'a [discover::SpecialRename],
    /// Localization table for class doc comments (`--loc`); `None` =
    /// docs render without the localized name line.
    pub loc: Option<&'a HashMap<u32, String>>,
}

/// Targeting kind (SAM-143/K6): mirrors `dota::Target` in
/// `sdk/include/dota/ability_base.hpp`; the class derives from
/// `AbilityOf<Self, Target::X>` unless an autocast/vector base applies.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Target {
    NoTarget,
    Unit,
    Point,
    PointOrUnit,
    Toggle,
    Passive,
    Channel,
}

impl Default for Target {
    fn default() -> Self {
        Target::Passive
    }
}

impl Target {
    pub fn as_target_path(&self) -> &'static str {
        match self {
            Target::NoTarget => "dota::Target::NoTarget",
            Target::Unit => "dota::Target::Unit",
            Target::Point => "dota::Target::Point",
            Target::PointOrUnit => "dota::Target::PointOrUnit",
            Target::Toggle => "dota::Target::Toggle",
            Target::Passive => "dota::Target::Passive",
            Target::Channel => "dota::Target::Channel",
        }
    }

    pub fn doc_word(&self) -> &'static str {
        match self {
            Target::NoTarget => "no target",
            Target::Unit => "unit",
            Target::Point => "point",
            Target::PointOrUnit => "point or unit",
            Target::Toggle => "toggle",
            Target::Passive => "passive",
            Target::Channel => "channel",
        }
    }
}

/// `AbilityBehavior` tokens to `Target` (SAM-143/K6): unit+point wins,
/// then each single kind, then toggle/no-target/channelled; autocast and
/// vector targeting never reach here (they keep their legacy C* base).
pub fn target_from_behaviors(behaviors: &HashSet<String>) -> Target {
    let has = |f: &str| behaviors.contains(f);
    let unit = has("DOTA_ABILITY_BEHAVIOR_UNIT_TARGET");
    let point = has("DOTA_ABILITY_BEHAVIOR_POINT");
    if unit && point {
        return Target::PointOrUnit;
    }
    if unit {
        return Target::Unit;
    }
    if point {
        return Target::Point;
    }
    if has("DOTA_ABILITY_BEHAVIOR_TOGGLE") {
        return Target::Toggle;
    }
    if has("DOTA_ABILITY_BEHAVIOR_NO_TARGET") {
        return Target::NoTarget;
    }
    if has("DOTA_ABILITY_BEHAVIOR_CHANNELLED") {
        return Target::Channel;
    }
    Target::Passive
}

/// One CUE `semanticMethods` row (SAM-143/K6): a curated semantic accessor
/// for one ability (`StunDuration()` from the `duration` special).
/// Full render in `render_ability_class` follows in the next pass.
#[derive(Debug, Clone, serde::Deserialize)]
pub struct SemanticPin {
    pub ability: String,
    pub method: String,
    pub special: String,
    pub note: String,
}

/// Full `AbilityMeta` state for the class headers (roles, behaviors,
/// fields, specials, folder, resolved enum).
#[derive(Debug, Clone, Default)]
pub struct AbilityMeta {
    pub cpp_cls: String,
    pub enum_ident: String,
    pub raw_name: String,
    pub hero_folder: String,
    pub specials: Vec<String>,
    pub roles: [bool; 5],
    pub fields: Vec<crate::classes::SchemaFieldDef>,
    pub behaviors: HashSet<String>,
    /// Provenance per behavior token (SAM-135/K1, first-wins, mirrors
    /// `behaviors`; headers render from `behaviors`, the report from this).
    pub behavior_facts: HashMap<String, crate::fact::Fact<String>>,
    pub base_cls: String,
    /// Winning per-role provenance (SAM-138/K4): the trusted fact that set
    /// the role, or the wrapper ThirdParty fallback. `None` = role false.
    pub role_facts: [Option<crate::fact::Fact<bool>>; 5],
    /// K6 class surface: `AbilityBehavior` mapping (falls back to the
    /// legacy `base_cls` for autocast/vector only), `///` doc lines,
    /// K4 disable states (e.g. `Stunned`), applied-modifier `BuffId`
    /// idents (e.g. `Modifier_LionImpale`) and matched CUE semantic pins.
    pub target: Target,
    pub doc: Vec<String>,
    pub disables: Vec<String>,
    pub applies: Vec<String>,
    pub semantics: Vec<crate::classes::MatchedSemantic>,
}

impl AbilityMeta {
    fn append_specials(&mut self, sps: &[String], special_set: &mut discover::SpecialSet) {
        for sp in sps {
            special_set.register(sp);
            if !self.specials.iter().any(|s| s == sp) {
                self.specials.push(sp.clone());
            }
        }
    }

    /// Merge behavior facts: token set feeds the headers, first-wins facts
    /// feed the provenance report.
    fn merge_behaviors(&mut self, facts: &[crate::fact::Fact<String>]) {
        for f in facts {
            self.behaviors.insert(f.value.clone());
            self.behavior_facts
                .entry(f.value.clone())
                .or_insert_with(|| f.clone());
        }
    }
}

/// ensure_ability state: known raws/enums, the maps that feed the VPK-phase
/// `ab_by_norm` lookup, plus the full per-class metas. `order` keeps
/// first-insertion order (Python dict semantics) for hit resolution.
pub struct AbilityState {
    pub known_names: HashSet<String>,
    pub known_enum_low: HashSet<String>,
    pub ability_map: HashMap<String, AbilityMeta>,
    pub order: Vec<String>,
    pub canon_meta: HashMap<String, AbilityMeta>,
    pub canon_order: Vec<String>,
    pub specials: discover::SpecialSet,
    /// VPK ability blocks for the K4 facts pass (Nuke + KV links).
    pub kv_abs: Option<kv::OrderedMap>,
}

impl AbilityState {}

impl AbilityState {
    fn new(
        canonical: &[CanonicalAbility],
        special_keys: &[(String, String)],
        renames: &[discover::SpecialRename],
    ) -> Self {
        let mut st = Self {
            known_names: HashSet::new(),
            known_enum_low: HashSet::new(),
            ability_map: HashMap::new(),
            order: Vec::new(),
            canon_meta: HashMap::new(),
            canon_order: Vec::new(),
            specials: discover::SpecialSet::new(),
            kv_abs: None,
        };
        st.specials.set_renames(renames);
        for (name, raw) in special_keys {
            st.specials.insert_canonical(name, raw);
        }
        for e in canonical {
            st.known_names.insert(e.name.clone());
            st.known_enum_low.insert(e.enum_ident.to_lowercase());
        }
        st
    }

    fn ab_enum(k_low: &str, enum_ident: &str, canonical: &[CanonicalAbility]) -> String {
        for e in canonical {
            if ident::to_pascal(&e.enum_ident).to_lowercase() == k_low
                || e.name.replace('_', "") == k_low
            {
                return e.enum_ident.clone();
            }
        }
        enum_ident.to_string()
    }

    /// Mirror of `ensure_ability`. Returns the (enum_ident, raw) pair when
    /// a new extra_abilities row is appended.
    #[allow(clippy::too_many_arguments)]
    fn ensure(
        &mut self,
        raw: &str,
        enum_ident: &str,
        hero_folder: &str,
        sps: &[String],
        roles: [bool; 5],
        fields: Vec<crate::classes::SchemaFieldDef>,
        beh: &[crate::fact::Fact<String>],
        class_map: &HashMap<&str, &str>,
        canonical: &[CanonicalAbility],
    ) -> Option<(String, String)> {
        let cpp = ident::sanitize_ident(&ident::to_pascal(raw));
        let k_low = cpp.to_lowercase();
        if let Some(canon_cls) = class_map.get(k_low.as_str()) {
            // Canonical path: pin the class (first raw wins) and merge into
            // the canonical meta. The class map is untouched: canonical
            // abilities never become ability_map entries. The enum ident is
            // resolved against the canonical roster (same as the map path):
            // a raw PascalCase ident must never leak into AbilityId::.
            let canon_enum = Self::ab_enum(&k_low, enum_ident, canonical);
            if !self.canon_meta.contains_key(*canon_cls) {
                self.canon_order.push((*canon_cls).to_string());
                self.canon_meta.insert(
                    canon_cls.to_string(),
                    AbilityMeta {
                        cpp_cls: (*canon_cls).to_string(),
                        enum_ident: canon_enum,
                        raw_name: raw.to_string(),
                        hero_folder: String::new(),
                        ..Default::default()
                    },
                );
            }
            let meta = self
                .canon_meta
                .get_mut(*canon_cls)
                .expect("canonical meta present");
            if !hero_folder.is_empty() && meta.hero_folder.is_empty() {
                meta.hero_folder = hero_folder.to_string();
            }
            meta.append_specials(sps, &mut self.specials);
            for i in 0..5 {
                meta.roles[i] = meta.roles[i] || roles[i];
            }
            crate::classes::merge_fields(&mut meta.fields, &fields);
            meta.merge_behaviors(beh);
            return None;
        }
        let appended = if !self.known_names.contains(raw)
            && !self.known_enum_low.contains(&enum_ident.to_lowercase())
        {
            self.known_names.insert(raw.to_string());
            self.known_enum_low.insert(enum_ident.to_lowercase());
            Some((enum_ident.to_string(), raw.to_string()))
        } else {
            None
        };
        let ab_enum = Self::ab_enum(&k_low, enum_ident, canonical);
        if !self.ability_map.contains_key(&k_low) {
            self.order.push(k_low.clone());
        }
        let entry = self
            .ability_map
            .entry(k_low)
            .or_insert_with(|| AbilityMeta {
                cpp_cls: cpp.clone(),
                enum_ident: ab_enum,
                raw_name: raw.to_string(),
                hero_folder: String::new(),
                ..Default::default()
            });
        if !hero_folder.is_empty() && entry.hero_folder.is_empty() {
            entry.hero_folder = hero_folder.to_string();
        }
        entry.append_specials(sps, &mut self.specials);
        for i in 0..5 {
            entry.roles[i] = entry.roles[i] || roles[i];
        }
        crate::classes::merge_fields(&mut entry.fields, &fields);
        entry.merge_behaviors(beh);
        appended
    }
}

fn is_word_byte(b: u8) -> bool {
    (b as char).is_ascii_alphanumeric() || b == b'_'
}

/// Whole-word search (Python `\b...\b`, ASCII files in practice).
fn has_word(text: &str, word: &str) -> bool {
    let b = text.as_bytes();
    let w = word.as_bytes();
    if w.is_empty() || w.len() > b.len() {
        return false;
    }
    let mut i = 0usize;
    while i + w.len() <= b.len() {
        if &b[i..i + w.len()] == w
            && (i == 0 || !is_word_byte(b[i - 1]))
            && (i + w.len() == b.len() || !is_word_byte(b[i + w.len()]))
        {
            return true;
        }
        i += 1;
    }
    false
}

/// All `DOTA_ABILITY_BEHAVIOR_[A-Z0-9_]+` tokens with word boundaries.
pub(crate) fn find_behaviors(text: &str) -> HashSet<String> {
    const PREFIX: &str = "DOTA_ABILITY_BEHAVIOR_";
    let b = text.as_bytes();
    let mut out = HashSet::new();
    let mut i = 0usize;
    while i + PREFIX.len() <= b.len() {
        if &b[i..i + PREFIX.len()] == PREFIX.as_bytes() && (i == 0 || !is_word_byte(b[i - 1])) {
            let mut j = i + PREFIX.len();
            while j < b.len()
                && ((b[j] as char).is_ascii_uppercase()
                    || (b[j] as char).is_ascii_digit()
                    || b[j] == b'_')
            {
                j += 1;
            }
            if j > i + PREFIX.len() && (j == b.len() || !is_word_byte(b[j])) {
                out.insert(text[i..j].to_string());
                i = j;
                continue;
            }
        }
        i += 1;
    }
    out
}

/// Mirror of `re.split(r"[|\s]+", beh_str)`: `|`/whitespace runs, stripped,
/// empties dropped.
fn split_beh(s: &str) -> HashSet<String> {
    s.split(|c: char| c == '|' || c.is_whitespace())
        .filter(|t| !t.trim().is_empty())
        .map(|t| t.trim().to_string())
        .collect()
}

/// Wrapper role interfaces in `roles` order (SAM-135/K1 provenance).
pub const WRAPPER_ROLE_IFACES: [&str; 5] = [
    "INuke",
    "IDisable",
    "IShield",
    "IHealthRestore",
    "IManaRestore",
];

/// Roles scraped from `wrapper-master.zip`: `ThirdParty` facts naming the
/// interface that fired (K4 will replace them with KV-derived facts).
pub fn wrapper_role_facts(w: &WrapperAbility) -> [crate::fact::Fact<bool>; 5] {
    let mut i = 0;
    [false, false, false, false, false].map(|_| {
        let f = crate::fact::Fact::third_party(
            w.roles[i],
            format!("wrapper:{}.{}", w.raw, WRAPPER_ROLE_IFACES[i]),
        );
        i += 1;
        f
    })
}

/// One behavior token with provenance (SAM-135/K1): KV `AbilityBehavior`
/// is `Kv`, `wrapper:`-prefixed origins are `ThirdParty` (wrapper-master
/// TS scraping, replaced by KV facts in K4), anything else (lua behavior
/// flags) is `Heuristic` with a description.
pub fn behavior_fact(token: &str, origin: &str) -> crate::fact::Fact<String> {
    if origin == "kv" {
        crate::fact::Fact::kv(token.to_string(), format!("AbilityBehavior:{token}"))
    } else if origin.starts_with("wrapper:") {
        crate::fact::Fact::third_party(token.to_string(), origin.to_string())
    } else {
        crate::fact::Fact::heuristic(token.to_string(), origin.to_string())
    }
}

/// Hero↔ability link with provenance: KV-backed links are `Kv`,
/// `wrapper:`-prefixed details are `ThirdParty` (hero folder grouping comes
/// from wrapper paths), anything else is `Heuristic` with a description.
pub fn link_fact(target: &str, detail: &str, from_kv: bool) -> crate::fact::Fact<String> {
    if from_kv {
        crate::fact::Fact::kv(target.to_string(), detail.to_string())
    } else if detail.starts_with("wrapper:") {
        crate::fact::Fact::third_party(target.to_string(), detail.to_string())
    } else {
        crate::fact::Fact::heuristic(target.to_string(), detail.to_string())
    }
}

pub struct WrapperAbility {
    pub raw: String,
    pub folder: String,
    pub specials: Vec<String>,
    pub roles: [bool; 5],
    pub beh: HashSet<String>,
}

/// Mirror of the wrapper loop: raw name, hero folder, per-file specials,
/// role flags and behavior tokens. `Abilities/Base/` skipped.
pub(crate) fn wrapper_abilities(zip_path: &str) -> Result<Vec<WrapperAbility>, String> {
    let file = std::fs::File::open(zip_path)
        .map_err(|e| format!("cannot open wrapper zip {zip_path}: {e}"))?;
    let mut zip = zip::ZipArchive::new(file)
        .map_err(|e| format!("cannot open wrapper zip {zip_path}: {e}"))?;
    let mut names: Vec<String> = Vec::new();
    for s in zip.file_names() {
        names.push(
            s.map_err(|e| format!("bad zip name in {zip_path}: {e}"))?
                .into_owned(),
        );
    }
    names.sort();
    const BASE: &str = "wrapper-master/wrapper/Objects/Abilities/";
    let mut out = Vec::new();
    for n in names {
        if !n.starts_with(BASE) || !n.ends_with(".ts") {
            continue;
        }
        if n.starts_with("wrapper-master/wrapper/Objects/Abilities/Base/") {
            continue;
        }
        let stem = n.rsplit('/').next().unwrap_or(&n);
        let stem = stem.strip_suffix(".ts").unwrap_or(stem);
        let rel = &n[BASE.len()..];
        let hfolder = if rel.contains('/') {
            rel.split('/').next().unwrap_or("").to_string()
        } else {
            String::new()
        };
        let mut entry = zip
            .by_name(&n)
            .map_err(|e| format!("cannot read {n}: {e}"))?;
        let mut buf = Vec::new();
        use std::io::Read as _;
        entry
            .read_to_end(&mut buf)
            .map_err(|e| format!("cannot read {n}: {e}"))?;
        let text = vpk::decode_ignore(&buf);
        let ab_raw = match wrapper_class(&text) {
            Some(c) => c,
            None => stem.to_string(),
        };
        out.push(WrapperAbility {
            raw: ab_raw,
            folder: hfolder,
            specials: discover::find_get_special_value(&text),
            roles: [
                has_word(&text, "INuke"),
                has_word(&text, "IDisable"),
                has_word(&text, "IShield"),
                has_word(&text, "IHealthRestore"),
                has_word(&text, "IManaRestore"),
            ],
            beh: find_behaviors(&text),
        });
    }
    Ok(out)
}

/// First `@WrapperClass("...")` match (closing `")` required, like the
/// Python regex).
fn wrapper_class(text: &str) -> Option<String> {
    const PREFIX: &str = "@WrapperClass(\"";
    let mut i = 0usize;
    while let Some(p) = text[i..].find(PREFIX) {
        let s = i + p + PREFIX.len();
        if let Some(q) = text[s..].find('"') {
            if text[s + q + 1..].starts_with(')') {
                return Some(text[s..s + q].to_string());
            }
            i = s + q + 1;
        } else {
            return None;
        }
    }
    None
}

/// VPK `npc_abilities.txt` + heroes + mono blocks (same collect as SpecialKey).
fn vpk_abs_map(vpk_dir: &str) -> Result<kv::OrderedMap, String> {
    let vpk = vpk::VpkDir::open(std::path::Path::new(vpk_dir))?;
    let mut abs = kv::OrderedMap::new();
    if let Ok(t) = vpk.read_text("scripts/npc/npc_abilities.txt") {
        discover::collect_ability_blocks(&kv::parse(&t), &mut abs);
    }
    for rel in vpk.list("scripts/npc/heroes/") {
        if let Ok(t) = vpk.read_text(&rel) {
            discover::collect_ability_blocks(&kv::parse(&t), &mut abs);
        }
    }
    if vpk.contains("scripts/npc/npc_heroes.txt") {
        if let Ok(t) = vpk.read_text("scripts/npc/npc_heroes.txt") {
            discover::collect_ability_blocks(&kv::parse(&t), &mut abs);
        }
    }
    Ok(abs)
}

/// Flattened `npc_ability_ids.txt` keys (values are numeric ids).
fn vpk_ability_id_names(vpk_dir: &str) -> Vec<String> {
    let mut out = Vec::new();
    let vpk = match vpk::VpkDir::open(std::path::Path::new(vpk_dir)) {
        Ok(v) => v,
        Err(_) => return out,
    };
    if !vpk.contains("scripts/npc/npc_ability_ids.txt") {
        return out;
    }
    let text = match vpk.read_text("scripts/npc/npc_ability_ids.txt") {
        Ok(t) => t,
        Err(_) => return out,
    };
    let parsed = kv::parse(&text);
    let root = match parsed.get("DOTAAbilityIDs") {
        Some(kv::Kv::Table(t)) => t,
        _ => return out,
    };
    fn walk(node: &kv::OrderedMap, out: &mut Vec<String>) {
        for (k, v) in node.iter() {
            match v {
                kv::Kv::Table(t) => walk(t, out),
                kv::Kv::Str(_) => out.push(k.to_string()),
            }
        }
    }
    walk(root, &mut out);
    out
}

/// Full discovery: extras + talents in reference order, the whole
/// ability_map with roles/behaviors/fields/specials, and the raw->enum
/// map for the class headers.
///
/// `order` is ability_map insertion order (Python dict order) for
/// `build_rich_ability_index` setdefault wins; `metas` is the same set
/// sorted by key for the shard emitter. `canon_metas` is canonical
/// insertion order with resolved base classes (heroes need it).
pub struct AbilityDiscovery {
    pub extras: Vec<(String, String)>,
    pub talents: Vec<(String, String)>,
    /// Provenance for `talents` (SAM-135/K1): VPK-discovered talents are
    /// `Kv` facts keyed by the game file they came from.
    pub talent_facts: Vec<crate::fact::Fact<String>>,
    pub metas: Vec<(String, AbilityMeta)>,
    pub order: Vec<String>,
    pub canon_metas: Vec<(String, AbilityMeta)>,
    pub special_str_to_enum: HashMap<String, String>,
}

/// K4 facts pass for one ability meta: KV Nuke plus link/state-derived
/// roles. Trusted facts set roles; surviving wrapper trues keep their
/// ThirdParty provenance (fallback until the owner sanctions removal).
/// `BuffId` enumerator for an applied modifier (`modifier_lion_impale` →
/// `Modifier_LionImpale`, mirroring `buffs.rs`/`codegen-report`).
pub fn buff_enum_ident(modifier: &str) -> String {
    let stem = modifier.strip_prefix("modifier_").unwrap_or(modifier);
    format!("Modifier_{}", ident::to_pascal(stem))
}

fn apply_fact_roles(
    meta: &mut AbilityMeta,
    kv_abs: Option<&kv::OrderedMap>,
    pins: &effects::AbilityModifierPins,
    sem: &effects::ModifierSemanticsTable,
    known: &HashMap<String, String>,
) {
    let block = kv_abs.and_then(|abs| match abs.get(&meta.raw_name) {
        Some(kv::Kv::Table(b)) => Some(b),
        _ => None,
    });
    let links = effects::ability_modifier_links(&meta.raw_name, block, pins, known);
    let mut inf = effects::roles_from_effects(&meta.raw_name, &links, sem);
    if let Some(b) = block {
        inf.roles[0] = effects::nuke_from_kv(&meta.raw_name, b);
    }
    for (i, f) in inf.roles.iter().enumerate() {
        if f.value && f.source.is_trusted() {
            meta.roles[i] = true;
            meta.role_facts[i] = Some(f.clone());
        }
    }
    for (i, on) in meta.roles.iter().enumerate() {
        if *on && meta.role_facts[i].is_none() {
            meta.role_facts[i] = Some(crate::fact::Fact::third_party(
                true,
                format!("wrapper:{}.{}", meta.raw_name, WRAPPER_ROLE_IFACES[i]),
            ));
        }
    }
    // K6: exact disabling states and applied-modifier BuffIds ride with
    // the roles. Only trusted links feed `kApplies`: a heuristic guess
    // must never become a typed fact without a CUE pin or KV row.
    meta.disables = inf.disables;
    let mut applies: Vec<String> = links
        .iter()
        .filter(|f| f.source.is_trusted())
        .map(|f| buff_enum_ident(&f.value))
        .collect();
    applies.sort();
    applies.dedup();
    meta.applies = applies;
}

/// One `///` class doc line per game fact (SAM-143/K6): localized name +
/// short description, game key, target, damage type, immunity piercing,
/// dispellability, mana/cooldown/range runs. Missing facts are skipped,
/// never stubbed.
pub fn ability_doc_lines(
    raw: &str,
    target: Target,
    block: Option<&kv::OrderedMap>,
    loc: Option<&HashMap<u32, String>>,
) -> Vec<String> {
    let mut out = Vec::new();
    if let Some(table) = loc {
        if let Some(doc) = crate::items::entity_doc(table, "ability", raw) {
            out.push(doc);
        }
    }
    let run = |key: &str| -> Option<String> {
        let b = block?;
        let v = b.get_str(key)?;
        let toks: Vec<&str> = v.split_whitespace().filter(|t| !t.is_empty()).collect();
        if toks.is_empty() {
            return None;
        }
        Some(toks.join("/"))
    };
    let mut facts: Vec<String> = vec![
        format!("game: {raw}"),
        format!("target: {}", target.doc_word()),
    ];
    if let Some(b) = block {
        let dtype = b.get_str("AbilityUnitDamageType").unwrap_or_default();
        let dtype = dtype.strip_prefix("DAMAGE_TYPE_").unwrap_or(dtype);
        if !dtype.is_empty() && dtype != "NONE" {
            facts.push(format!("damage: {}", dtype.to_lowercase()));
        }
        match b.get_str("SpellImmunityType").unwrap_or_default() {
            "SPELL_IMMUNITY_ENEMIES_YES" => facts.push("pierces immunity".to_string()),
            "SPELL_IMMUNITY_ENEMIES_NO" => facts.push("blocked by immunity".to_string()),
            _ => {}
        }
        match b.get_str("SpellDispellableType").unwrap_or_default() {
            s if s.contains("STRONG") => facts.push("dispel: strong".to_string()),
            s if s.contains("BASIC") => facts.push("dispel: basic".to_string()),
            _ => {}
        }
    }
    if let Some(m) = run("AbilityManaCost") {
        facts.push(format!("mana: {m}"));
    }
    if let Some(c) = run("AbilityCooldown") {
        facts.push(format!("cooldown: {c}"));
    }
    if let Some(r) = run("AbilityCastRange") {
        facts.push(format!("range: {r}"));
    }
    out.push(format!("/// {}", facts.join(" · ")));
    out
}

/// K6 class surface for one meta (SAM-143): behavior mapping, doc lines
/// and matched CUE semantic pins. Fail-closed: a pin naming an unknown
/// special, a reserved method name or a shadowed accessor aborts
/// generation with the ability name in the message.
fn apply_k6(
    meta: &mut AbilityMeta,
    kv_abs: Option<&kv::OrderedMap>,
    loc: Option<&HashMap<u32, String>>,
    sem_pins: &[SemanticPin],
    base_reserved: &HashSet<String>,
) -> Result<(), String> {
    meta.target = target_from_behaviors(&meta.behaviors);
    let block = kv_abs.and_then(|abs| match abs.get(&meta.raw_name) {
        Some(kv::Kv::Table(b)) => Some(b),
        _ => None,
    });
    meta.doc = ability_doc_lines(&meta.raw_name, meta.target, block, loc);
    meta.semantics = crate::classes::match_semantic_pins(
        &meta.raw_name,
        &meta.specials,
        sem_pins,
        base_reserved,
    )
    .map_err(|e| format!("{} (ability {})", e, meta.raw_name))?;
    Ok(())
}

fn vpk_beh(block: &kv::OrderedMap) -> HashSet<String> {
    match block.get("AbilityBehavior") {
        Some(kv::Kv::Str(s)) => split_beh(s),
        _ => HashSet::new(),
    }
}

pub fn discover_abilities(inp: &AbilityDiscoveryInputs) -> Result<AbilityDiscovery, String> {
    let class_map: HashMap<&str, &str> = inp
        .class_pins
        .iter()
        .map(|p| (p.norm.as_str(), p.cls.as_str()))
        .collect();
    let mut st = AbilityState::new(inp.canonical, inp.special_keys, inp.special_renames);
    let mut extras: Vec<(String, String)> = Vec::new();

    // 1. wrapper-master.zip abilities (behaviors are ThirdParty facts).
    if let Some(z) = inp.wrapper_zip {
        for w in wrapper_abilities(z)? {
            let enum_ident = ident::sanitize_ident(&ident::to_pascal(&w.raw));
            let beh: Vec<crate::fact::Fact<String>> = w
                .beh
                .iter()
                .map(|t| behavior_fact(t, &format!("wrapper:{}", w.raw)))
                .collect();
            if let Some(row) = st.ensure(
                &w.raw,
                &enum_ident,
                &w.folder,
                &w.specials,
                w.roles,
                Vec::new(),
                &beh,
                &class_map,
                inp.canonical,
            ) {
                extras.push(row);
            }
        }
    }

    // 2. schema header filenames (per root: same sort scope as Python).
    const AB_PATS: &[(&str, &str)] = &[
        ("C_DOTA_Ability_", "C_DOTA_Ability_"),
        ("CDOTA_Ability_", "CDOTA_Ability_"),
    ];
    for root in &inp.schema_roots {
        let is_structs = {
            let mut parts = root.rsplit('/');
            match parts.next() {
                Some("structs") => true,
                _ => false,
            }
        };
        for (stem, raw) in items::schema_stem_pairs(std::slice::from_ref(root), AB_PATS) {
            let aname = raw.to_lowercase();
            let enum_ident = ident::sanitize_ident(&ident::to_pascal(&raw));
            if enum_ident.is_empty() {
                continue;
            }
            let fields = if is_structs {
                match (
                    std::fs::read(format!("{root}/{stem}.hpp")),
                    inp.class_tables,
                ) {
                    (Ok(bytes), Some(tables)) => {
                        let text = vpk::decode_ignore(&bytes);
                        crate::classes::parse_schema_fields(&text, tables)
                    }
                    _ => Vec::new(),
                }
            } else {
                Vec::new()
            };
            if let Some(row) = st.ensure(
                &aname,
                &enum_ident,
                "",
                &[],
                [false; 5],
                fields,
                &[],
                &class_map,
                inp.canonical,
            ) {
                extras.push(row);
            }
        }
    }

    // ab_by_norm for the VPK phase: norm(raw)/cls.lower -> meta location,
    // first-wins (ability_map insertion order, then canonical metas),
    // plus shell canonical metas for the CANONICAL_ABILITIES backfill.
    enum MetaLoc {
        Map(String),
        Canon(String),
    }
    let mut ab_by_norm: HashMap<String, MetaLoc> = HashMap::new();
    for k in &st.order {
        if let Some(m) = st.ability_map.get(k) {
            ab_by_norm
                .entry(items::norm_short(&m.raw_name))
                .or_insert(MetaLoc::Map(k.clone()));
            ab_by_norm
                .entry(m.cpp_cls.to_lowercase())
                .or_insert(MetaLoc::Map(k.clone()));
        }
    }
    for c in &st.canon_order.clone() {
        if let Some(m) = st.canon_meta.get(c) {
            ab_by_norm
                .entry(items::norm_short(&m.raw_name))
                .or_insert(MetaLoc::Canon(c.clone()));
            ab_by_norm
                .entry(c.to_lowercase())
                .or_insert(MetaLoc::Canon(c.clone()));
        }
    }
    for e in inp.canonical {
        // Mirror of the CANONICAL_ABILITIES backfill loop.
        if let Some(c_cls) = class_map.get(items::norm_short(&e.name).as_str()) {
            if !st.canon_meta.contains_key(*c_cls) {
                let c_enum = inp
                    .canonical
                    .iter()
                    .find(|x| x.name == e.name)
                    .map(|x| x.enum_ident.clone())
                    .unwrap_or_else(|| ident::sanitize_ident(&ident::to_pascal(&e.name)));
                st.canon_order.push((*c_cls).to_string());
                st.canon_meta.insert(
                    (*c_cls).to_string(),
                    AbilityMeta {
                        cpp_cls: (*c_cls).to_string(),
                        enum_ident: c_enum,
                        raw_name: e.name.clone(),
                        ..Default::default()
                    },
                );
                ab_by_norm
                    .entry(items::norm_short(&e.name))
                    .or_insert(MetaLoc::Canon((*c_cls).to_string()));
                ab_by_norm
                    .entry(c_cls.to_lowercase())
                    .or_insert(MetaLoc::Canon((*c_cls).to_string()));
            }
        }
    }

    // 3. VPK abilities + talents.
    let mut talents: Vec<(String, String)> = Vec::new();
    let mut talent_facts: Vec<crate::fact::Fact<String>> = Vec::new();
    if let Some(dir) = inp.vpk_dir {
        let abs = vpk_abs_map(dir)?;
        st.kv_abs = Some(abs.clone());
        let mut names: Vec<String> = abs
            .iter()
            .filter_map(|(k, _)| {
                if k == "Version" || k == "ability_base" {
                    None
                } else {
                    Some(k.to_string())
                }
            })
            .collect();
        names.sort();
        for aname in names {
            if aname.starts_with("special_bonus_") {
                let ident = ident::sanitize_ident(&ident::to_pascal(&aname));
                if !ident.is_empty() {
                    talent_facts.push(crate::fact::Fact::kv(
                        aname.clone(),
                        format!("npc_abilities.txt:{aname}"),
                    ));
                    talents.push((ident, aname));
                }
                continue;
            }
            let block = match abs.get(&aname) {
                Some(kv::Kv::Table(b)) => b.clone(),
                _ => continue,
            };
            // Specials register on every block, hit or miss.
            let sps = discover::extract_kv_special_keys(&block);
            for sp in &sps {
                st.specials.register(sp);
            }
            // KV `AbilityBehavior` tokens are Kv facts.
            let beh: Vec<crate::fact::Fact<String>> = vpk_beh(&block)
                .iter()
                .map(|t| behavior_fact(t, "kv"))
                .collect();
            let nk = items::norm_short(&aname);
            if let Some(loc) = ab_by_norm.get(&nk) {
                // Meta hit: merge behaviors + new specials into the meta
                // Python's ab_by_norm returns (map first, then canonical).
                match loc {
                    MetaLoc::Map(k) => {
                        let k = k.clone();
                        if let Some(meta) = st.ability_map.get_mut(&k) {
                            meta.merge_behaviors(&beh);
                            meta.append_specials(&sps, &mut st.specials);
                        }
                    }
                    MetaLoc::Canon(c) => {
                        let c = c.clone();
                        if let Some(meta) = st.canon_meta.get_mut(&c) {
                            meta.merge_behaviors(&beh);
                            meta.append_specials(&sps, &mut st.specials);
                        }
                    }
                }
                continue;
            }
            let enum_ident = ident::sanitize_ident(&ident::to_pascal(&aname));
            if enum_ident.is_empty() {
                continue;
            }
            if let Some(row) = st.ensure(
                &aname,
                &enum_ident,
                "",
                &sps,
                [false; 5],
                Vec::new(),
                &beh,
                &class_map,
                inp.canonical,
            ) {
                extras.push(row);
            }
            // Python overwrites both keys with the new meta (no setdefault).
            let cpp = ident::sanitize_ident(&ident::to_pascal(&aname));
            let k_low = cpp.to_lowercase();
            let loc = match class_map.get(k_low.as_str()) {
                Some(c_cls) => MetaLoc::Canon((*c_cls).to_string()),
                None => MetaLoc::Map(k_low),
            };
            ab_by_norm.insert(
                items::norm_short(&aname),
                match &loc {
                    MetaLoc::Map(k) => MetaLoc::Map(k.clone()),
                    MetaLoc::Canon(c) => MetaLoc::Canon(c.clone()),
                },
            );
            ab_by_norm.insert(cpp.to_lowercase(), loc);
        }
        // 3b. talent completion from numeric ids.
        let mut known_talent: HashSet<u32> =
            talents.iter().map(|(_, a)| crate::fnv1a_32(a)).collect();
        let mut id_names = vpk_ability_id_names(dir);
        id_names.sort();
        for ab_name in id_names {
            if !ab_name.starts_with("special_bonus_") {
                continue;
            }
            let h = crate::fnv1a_32(&ab_name);
            if known_talent.contains(&h) {
                continue;
            }
            let ident = ident::sanitize_ident(&ident::to_pascal(&ab_name));
            if ident.is_empty() {
                continue;
            }
            known_talent.insert(h);
            talent_facts.push(crate::fact::Fact::kv(
                ab_name.clone(),
                format!("npc_ability_ids.txt:{ab_name}"),
            ));
            talents.push((ident, ab_name));
        }
    }

    // 4. lua abilities: behavior backfill for known metas, extras for new
    // hashes, brand-new class metas for lua-only abilities (unique_ident
    // cpp names, hence the `_2` classes).
    {
        let mut anames: Vec<String> = if inp.lua_behaviors.is_empty() {
            let mut v = inp.lua_anames.clone();
            v.sort();
            v
        } else {
            let mut v: Vec<String> = inp.lua_behaviors.keys().cloned().collect();
            v.sort();
            v
        };
        let beh_map: HashMap<&str, &str> = inp
            .class_tables
            .map(|t| {
                t.lua_behavior_flags
                    .iter()
                    .map(|e| (e.from.as_str(), e.to.as_str()))
                    .collect()
            })
            .unwrap_or_default();
        let mut known_hashes: HashSet<u32> = inp
            .canonical
            .iter()
            .map(|e| crate::fnv1a_32(&e.name))
            .chain(extras.iter().map(|(_, n)| crate::fnv1a_32(n)))
            .collect();
        let mut used_low: HashSet<String> = inp
            .canonical
            .iter()
            .map(|e| e.enum_ident.to_lowercase())
            .chain(
                extras
                    .iter()
                    .map(|(c, _)| ident::sanitize_ident(c).to_lowercase()),
            )
            .collect();
        let mut used_cls: HashSet<String> = st
            .ability_map
            .values()
            .map(|m| m.cpp_cls.to_lowercase())
            .chain(class_map.values().map(|c| c.to_lowercase()))
            .collect();
        for aname in anames {
            let beh_list: &[String] = inp
                .lua_behaviors
                .get(&aname)
                .map(|v| v.as_slice())
                .unwrap_or(&[]);
            let flags: HashSet<String> = beh_list
                .iter()
                .filter_map(|b| beh_map.get(b.as_str()).map(|f| f.to_string()))
                .collect();
            // Behavior backfill for known metas (flags replaced wholesale).
            // Lua-mapped flags have no KV row: they are Heuristic facts.
            let k_low = aname.to_lowercase();
            let lua_facts: Vec<crate::fact::Fact<String>> = flags
                .iter()
                .map(|t| behavior_fact(t, &format!("lua-behavior:{aname}")))
                .collect();
            if let Some(meta) = st.ability_map.get_mut(&k_low) {
                if meta.behaviors.is_empty() && !flags.is_empty() {
                    meta.merge_behaviors(&lua_facts);
                    meta.base_cls =
                        crate::classes::classify_ability_base(&flags, false).to_string();
                }
            }
            let h = crate::fnv1a_32(&aname);
            if known_hashes.contains(&h) {
                continue;
            }
            known_hashes.insert(h);
            let enum_ident = items::unique_ident(
                &ident::to_pascal(&aname),
                &mut used_low,
                &format!("Ab_{aname}"),
            );
            extras.push((enum_ident.clone(), aname.clone()));
            if !st.ability_map.contains_key(&k_low)
                && aname != "generic_hidden"
                && aname != "ability_base"
            {
                let cpp =
                    items::unique_ident(&enum_ident, &mut used_cls, &format!("{enum_ident}_Cls"));
                let base_cls = crate::classes::classify_ability_base(&flags, false).to_string();
                let mut meta = AbilityMeta {
                    cpp_cls: cpp,
                    enum_ident,
                    raw_name: aname,
                    base_cls,
                    ..Default::default()
                };
                meta.merge_behaviors(&lua_facts);
                st.order.push(k_low.clone());
                st.ability_map.insert(k_low, meta);
            }
        }
    }

    // 5. K4 fact roles: KV damage/type (Nuke), ability->modifier links +
    // curated states/roles (Disable/Shield/Restore). Trusted facts set
    // roles; wrapper trues survive as ThirdParty fallback, so role coverage
    // never drops (the zip stays until the owner sanctions removal).
    {
        let pins = inp.ability_modifier_pins.cloned().unwrap_or_default();
        let sem = inp.modifier_semantics.cloned().unwrap_or_default();
        let mut known_names: Vec<String> = pins
            .values()
            .flatten()
            .cloned()
            .chain(sem.keys().cloned())
            .collect();
        for raw in items::schema_stems(&inp.schema_roots, &[("CDOTA_Modifier_", "CDOTA_Modifier_")])
        {
            known_names.push(format!("modifier_{}", ident::to_snake(&raw)));
        }
        known_names.sort();
        known_names.dedup();
        let known = effects::known_modifier_map(known_names);
        for meta in st.ability_map.values_mut() {
            apply_fact_roles(meta, st.kv_abs.as_ref(), &pins, &sem, &known);
        }
        for meta in st.canon_meta.values_mut() {
            apply_fact_roles(meta, st.kv_abs.as_ref(), &pins, &sem, &known);
        }
        // 5b. K6 class surface (SAM-143): behavior mapping, doc lines and
        // matched semantic pins, fail-closed on a bad pin.
        let base_reserved: HashSet<String> = inp
            .class_tables
            .map(|t| t.ability_base_reserved.iter().cloned().collect())
            .unwrap_or_default();
        for meta in st
            .ability_map
            .values_mut()
            .chain(st.canon_meta.values_mut())
        {
            apply_k6(
                meta,
                st.kv_abs.as_ref(),
                inp.loc,
                inp.semantic_pins,
                &base_reserved,
            )?;
        }
    }

    // Base classes resolve after all behavior flags are merged (map and
    // canonical metas alike; TinkerKeenTeleport is pinned explicitly).
    for meta in st.ability_map.values_mut() {
        meta.base_cls = crate::classes::classify_ability_base(&meta.behaviors, false).to_string();
    }
    for meta in st.canon_meta.values_mut() {
        meta.base_cls = crate::classes::classify_ability_base(&meta.behaviors, false).to_string();
    }
    if let Some(meta) = st.canon_meta.get_mut("TinkerKeenTeleport") {
        meta.base_cls = "CTargetedPointOrUnitAbility".to_string();
    }
    let mut metas: Vec<(String, AbilityMeta)> = st
        .order
        .iter()
        .filter_map(|k| st.ability_map.get(k).map(|m| (k.clone(), m.clone())))
        .collect();
    metas.sort_by(|a, b| a.0.cmp(&b.0));
    let canon_metas: Vec<(String, AbilityMeta)> = st
        .canon_order
        .iter()
        .filter_map(|k| st.canon_meta.get(k).map(|m| (k.clone(), m.clone())))
        .collect();
    Ok(AbilityDiscovery {
        extras,
        talents,
        talent_facts,
        metas,
        order: st.order.clone(),
        canon_metas,
        special_str_to_enum: st.specials.str_to_enum(),
    })
}

fn tf(b: bool) -> &'static str {
    if b {
        "true"
    } else {
        "false"
    }
}

/// Mirror of `ability_group_key`: hero folder or `_shared`.
pub fn ability_group_key(meta: &AbilityMeta) -> String {
    let folder = meta.hero_folder.trim();
    if folder.is_empty() {
        return "_shared".to_string();
    }
    let g = crate::ident::sanitize_ident(&crate::ident::to_snake(folder)).to_lowercase();
    if g.is_empty() {
        "_shared".to_string()
    } else {
        g
    }
}

/// Per-ability `kData` tables (SAM-140/K5, K6 form): constexpr per-level
/// values plus talent/scepter/shard delta runs backing the SDK
/// `Special<T>` accessors. Every special renders its table, even without
/// an `AbilityValues` run (empty spans; the live value stays with the
/// host verb), because each accessor holds a `SpecialData` pointer.
/// Facet variants are IR/report facts only — the chosen facet is hero
/// state, not a single run. Member names derive from the SpecialKey enum
/// ident (`Damage` -> `kDamageData`); first wins on collision.
pub fn render_kdata_tables(
    sp_str_to_enum: &HashMap<String, String>,
    specials: &[String],
    upgrades: &HashMap<String, crate::upgrades::SpecialUpgrade>,
) -> Vec<String> {
    use crate::specials::cpp_f32_literal;
    let run = |vals: &[f64]| {
        vals.iter()
            .map(|v| cpp_f32_literal(*v))
            .collect::<Vec<_>>()
            .join(", ")
    };
    let mut used: HashSet<String> = HashSet::new();
    let mut lines: Vec<String> = Vec::new();
    let empty = crate::upgrades::SpecialUpgrade::default();
    for raw in specials {
        let up = upgrades.get(raw).unwrap_or(&empty);
        let stem = match sp_str_to_enum.get(raw) {
            Some(s) => s.clone(),
            None => continue,
        };
        if !used.insert(stem.clone()) {
            continue;
        }
        let mut comment = if up.base.is_empty() {
            format!("{raw}: live host value (no per-level table)")
        } else {
            format!("{raw}: {}", run(&up.base).replace(", ", "/"))
        };
        if let Some(t) = &up.talent_name {
            comment += &format!(" · talent {t} ({})", up.talent_op);
        }
        if !up.scepter.is_empty() {
            comment += " · scepter";
        }
        if !up.shard.is_empty() {
            comment += " · shard";
        }
        if up.requires_scepter {
            comment += " · requires-scepter";
        }
        if up.requires_shard {
            comment += " · requires-shard";
        }
        lines.push(format!("    // kData {comment}"));
        let mut spans = Vec::new();
        for (suffix, vals) in [
            ("Levels", up.base.as_slice()),
            ("Talent", up.talent.as_slice()),
            ("Scepter", up.scepter.as_slice()),
            ("Shard", up.shard.as_slice()),
        ] {
            if vals.is_empty() {
                spans.push("{nullptr, 0}".to_string());
                continue;
            }
            let arr = format!("k{stem}{suffix}");
            lines.push(format!(
                "    static constexpr float {arr}[] = {{{}}};",
                run(vals)
            ));
            spans.push(format!("{{ {arr}, {} }}", vals.len()));
        }
        let key_hash = crate::fnv1a_32(raw);
        let talent_hash = up
            .talent_name
            .as_ref()
            .map(|t| crate::fnv1a_32(t))
            .unwrap_or(0);
        lines.push(format!(
            "    static constexpr ::dota::SpecialData k{stem}Data = \
             {{0x{key_hash:08X}u, 0x{talent_hash:08X}u, {}}} ;",
            spans.join(", "),
        ));
    }
    lines
}

/// K6 role bits in declaration order (Nuke, Disable, Shield,
/// HealthRestore, ManaRestore), matching `AbilityMeta.roles`.
const ROLE_TRAIT_IDENTS: [&str; 5] = ["Nuke", "Disable", "Shield", "HealthRestore", "ManaRestore"];

/// K6 disable states in canonical order with their `Disable` variant.
const DISABLE_STATE_IDENTS: &[(&str, &str)] = &[
    ("Stunned", "Stun"),
    ("Hexed", "Hex"),
    ("Rooted", "Root"),
    ("Silenced", "Silence"),
    ("Muted", "Mute"),
    ("Disarmed", "Disarm"),
    ("Sleep", "Sleep"),
    ("Fear", "Fear"),
    ("Taunt", "Taunt"),
    ("Break", "Break"),
];

/// One ability class body (without the shard wrapper, K6 form): doc from
/// game data, `AbilityOf<Self, Target::X>` base (autocast/vector keep the
/// legacy C* base: `Target` has no spelling for them), `kTraits` /
/// `kDisables` / `kApplies` with one-release deprecated `kIs*` aliases,
/// one `Special<T>` accessor per special (semantic pins in place of their
/// consumed specials, no `Value` tails, no `Special_*`, no stubs).
pub fn render_ability_class(
    meta: &AbilityMeta,
    sp_str_to_enum: &HashMap<String, String>,
    tables: &crate::classes::ClassTables,
    kinds: &crate::kinds::KindTables,
    game: &crate::kinds::GameFacts,
    upgrades: &HashMap<String, crate::upgrades::SpecialUpgrade>,
) -> (String, Vec<String>) {
    let mut used: HashSet<String> = HashSet::new();
    used.insert(meta.cpp_cls.clone());
    // Autocast/vector keep their direct bases (no Target spelling for them).
    let legacy = matches!(
        meta.base_cls.as_str(),
        "CAutoCastAbility" | "CVectorTargetAbility"
    );
    let (base_decl, ctor_name): (String, &str) = if legacy {
        let b = if meta.base_cls.is_empty() {
            "CAbilityBase"
        } else {
            meta.base_cls.as_str()
        };
        (b.to_string(), b)
    } else {
        (
            format!(
                "dota::AbilityOf<{}, {}>",
                meta.cpp_cls,
                meta.target.as_target_path()
            ),
            "AbilityOf",
        )
    };
    let mut lines: Vec<String> = meta.doc.clone();
    lines.extend([
        format!("class {} : public {} {{", meta.cpp_cls, base_decl),
        "public:".to_string(),
        format!(
            "    static constexpr AbilityId kId = AbilityId::{};",
            meta.enum_ident
        ),
        format!(
            "    static constexpr AbilityTraits kTraits = {};",
            traits_expr(meta)
        ),
        format!(
            "    static constexpr DisableSet kDisables = {};",
            disables_expr(meta)
        ),
    ]);
    if meta.applies.is_empty() {
        lines.push("    static constexpr fn::Span<const BuffId> kApplies{};".to_string());
    } else {
        let ids: Vec<String> = meta
            .applies
            .iter()
            .map(|a| format!("BuffId::{a}"))
            .collect();
        lines.push(format!(
            "    static constexpr BuffId kAppliesData[] = {{{}}};",
            ids.join(", ")
        ));
        lines.push(
            "    static constexpr fn::Span<const BuffId> kApplies{kAppliesData};".to_string(),
        );
    }
    for (i, name) in [
        "kIsNuke",
        "kIsDisable",
        "kIsShield",
        "kIsHealthRestore",
        "kIsManaRestore",
    ]
    .iter()
    .enumerate()
    {
        lines.push(format!(
            "    [[deprecated(\"use kTraits (K6 roles bitset)\")]] static constexpr bool {name} = {};",
            tf(meta.roles[i])
        ));
    }
    lines.push(format!("    using {base_decl}::{ctor_name};"));
    if !meta.fields.is_empty() {
        let reserved: HashSet<String> = tables.ability_base_reserved.iter().cloned().collect();
        let win: HashSet<String> = tables.cpp_win_macros.iter().cloned().collect();
        lines.extend(crate::classes::emit_schema_methods(
            &meta.fields,
            &reserved,
            &mut used,
            &win,
            &tables.field_prefixes,
            "    ",
        ));
    }
    let pins: HashMap<&str, &str> = kinds
        .pins
        .iter()
        .map(|p| (p.key.as_str(), p.rtype.as_str()))
        .collect();
    let infer = |sp: &str| crate::kinds::infer_special_type(sp, &pins, game, kinds);
    let reserved: HashSet<String> = tables.ability_base_reserved.iter().cloned().collect();
    let mut doc_lines: HashMap<String, String> = HashMap::new();
    for sp in &meta.specials {
        let d = match upgrades.get(sp) {
            Some(up) => crate::upgrades::doc_line(sp, up),
            None => format!("{sp}: live host value (no per-level table)"),
        };
        doc_lines.insert(sp.clone(), d);
    }
    lines.extend(crate::classes::emit_ability_specials(
        &meta.specials,
        sp_str_to_enum,
        &mut used,
        &reserved,
        &infer,
        &meta.semantics,
        &doc_lines,
        "    ",
    ));
    lines.extend(render_kdata_tables(
        sp_str_to_enum,
        &meta.specials,
        upgrades,
    ));
    lines.push("};".to_string());
    (ability_group_key(meta), lines)
}

fn traits_expr(meta: &AbilityMeta) -> String {
    let on: Vec<String> = ROLE_TRAIT_IDENTS
        .iter()
        .enumerate()
        .filter(|(i, _)| meta.roles[*i])
        .map(|(_, t)| format!("AbilityTrait::{t}"))
        .collect();
    if on.is_empty() {
        "AbilityTraits{}".to_string()
    } else {
        on.join(" | ")
    }
}

fn disables_expr(meta: &AbilityMeta) -> String {
    let on: Vec<String> = DISABLE_STATE_IDENTS
        .iter()
        .filter(|(state, _)| meta.disables.iter().any(|d| d == state))
        .map(|(_, v)| format!("Disable::{v}"))
        .collect();
    if on.is_empty() {
        "DisableSet{}".to_string()
    } else {
        on.join(" | ")
    }
}

/// Byte-exact AbilityId section: `};`, blank, enum, doc/member rows, `};`.
/// Talents carry no doc lines.
pub fn emit_ability_ids(
    canonical: &[CanonicalAbility],
    disc: &AbilityDiscovery,
    loc: &HashMap<u32, String>,
) -> (String, usize) {
    let mut out = String::from("};\n\nenum class AbilityId : uint32_t {");
    let mut seen: HashSet<String> = HashSet::new();
    let mut count = 0usize;
    for e in canonical {
        seen.insert(e.enum_ident.to_lowercase());
        if let Some(doc) = items::entity_doc(loc, "ability", &e.name) {
            out.push_str("\n    ");
            out.push_str(&doc);
        }
        out.push_str(&format!(
            "\n    {} = 0x{:08X}u,",
            e.enum_ident,
            crate::fnv1a_32(&e.name)
        ));
        count += 1;
    }
    for (enum_ident, aname) in &disc.extras {
        let ident_ = ident::sanitize_ident(enum_ident);
        if seen.contains(&ident_.to_lowercase()) {
            continue;
        }
        seen.insert(ident_.to_lowercase());
        if let Some(doc) = items::entity_doc(loc, "ability", aname) {
            out.push_str("\n    ");
            out.push_str(&doc);
        }
        out.push_str(&format!(
            "\n    {ident_} = 0x{:08X}u,",
            crate::fnv1a_32(aname)
        ));
        count += 1;
    }
    let mut seen_hashes: HashSet<u32> = canonical
        .iter()
        .map(|e| crate::fnv1a_32(&e.name))
        .chain(disc.extras.iter().map(|(_, a)| crate::fnv1a_32(a)))
        .collect();
    for (enum_ident, aname) in &disc.talents {
        let ident_ = ident::sanitize_ident(enum_ident);
        if ident_.is_empty() || seen.contains(&ident_.to_lowercase()) {
            continue;
        }
        let h = crate::fnv1a_32(aname);
        if seen_hashes.contains(&h) {
            continue;
        }
        seen_hashes.insert(h);
        seen.insert(ident_.to_lowercase());
        out.push_str(&format!("\n    {ident_} = 0x{h:08X}u,"));
        count += 1;
    }
    out.push_str("\n};");
    (out, count)
}

#[cfg(test)]
mod tests {
    use super::*;

    mod golden;

    #[test]
    fn canon_enum_ident_resolves_pinned_wrapper_names() {
        // Pinned (canon_meta path) abilities must resolve to the canonical
        // AbilityId enumerator, never to the raw PascalCase class ident
        // (SAM-51: TinkerLaser -> AbilityId::Tinker_Laser, not TinkerLaser).
        let canon = vec![
            CanonicalAbility {
                enum_ident: "Tinker_Laser".to_string(),
                name: "tinker_laser".to_string(),
            },
            CanonicalAbility {
                enum_ident: "Tinker_MarchOfTheMachines".to_string(),
                name: "tinker_march_of_the_machines".to_string(),
            },
        ];
        assert_eq!(
            AbilityState::ab_enum("tinkerlaser", "TinkerLaser", &canon),
            "Tinker_Laser"
        );
        assert_eq!(
            AbilityState::ab_enum("tinkermarchofthemachines", "TinkerMarch", &canon),
            "Tinker_MarchOfTheMachines"
        );
        // Unknown names fall back to the raw PascalCase ident.
        assert_eq!(
            AbilityState::ab_enum("some_new_ability", "SomeNewAbility", &canon),
            "SomeNewAbility"
        );
    }

    #[test]
    fn kv_behavior_tokens_are_kv_facts_through_pipeline() {
        // SAM-135/K1 + R1: the KV pipeline path (parse -> vpk_beh ->
        // behavior_fact) carries Kv, not a hand-built Fact.
        let block = crate::kv::parse(
            "\"lion_impale\" {\"AbilityBehavior\" \"DOTA_ABILITY_BEHAVIOR_POINT\"}",
        );
        let table = block.get_table("lion_impale").unwrap();
        let beh = vpk_beh(table);
        assert!(beh.contains("DOTA_ABILITY_BEHAVIOR_POINT"));
        let facts: Vec<_> = beh.iter().map(|t| behavior_fact(t, "kv")).collect();
        assert_eq!(facts.len(), 1);
        assert_eq!(facts[0].source, crate::fact::FactSource::Kv);
        assert!(facts[0].source.is_trusted());
        assert!(facts[0].detail.contains("DOTA_ABILITY_BEHAVIOR_POINT"));
    }

    #[test]
    fn behavior_fact_origins_map_to_sources() {
        assert_eq!(
            behavior_fact("DOTA_ABILITY_BEHAVIOR_POINT", "kv").source,
            crate::fact::FactSource::Kv
        );
        let w = behavior_fact("DOTA_ABILITY_BEHAVIOR_POINT", "wrapper:lion_impale");
        assert_eq!(w.source, crate::fact::FactSource::ThirdParty);
        assert!(!w.source.is_trusted());
        let l = behavior_fact("DOTA_ABILITY_BEHAVIOR_POINT", "lua-behavior:lion_impale");
        assert_eq!(l.source, crate::fact::FactSource::Heuristic);
        assert_eq!(l.detail, "lua-behavior:lion_impale");
    }

    #[test]
    fn link_fact_sources_follow_origin() {
        assert_eq!(
            link_fact("lion_impale", "npc_heroes.txt:Ability1", true).source,
            crate::fact::FactSource::Kv
        );
        let w = link_fact("lion_impale", "wrapper:folder:lion", false);
        assert_eq!(w.source, crate::fact::FactSource::ThirdParty);
        let h = link_fact("lion_impale", "talent-guess:lion_impale", false);
        assert_eq!(h.source, crate::fact::FactSource::Heuristic);
    }

    #[test]
    fn behavior_merge_keeps_first_wins_provenance() {
        // KV (trusted) merged before wrapper (untrusted) keeps Kv.
        let mut meta = AbilityMeta::default();
        meta.merge_behaviors(&[behavior_fact("DOTA_ABILITY_BEHAVIOR_POINT", "kv")]);
        meta.merge_behaviors(&[behavior_fact(
            "DOTA_ABILITY_BEHAVIOR_POINT",
            "wrapper:lion_impale",
        )]);
        assert!(meta.behaviors.contains("DOTA_ABILITY_BEHAVIOR_POINT"));
        assert_eq!(
            meta.behavior_facts["DOTA_ABILITY_BEHAVIOR_POINT"].source,
            crate::fact::FactSource::Kv
        );
    }

    #[test]
    fn kdata_renders_finger_damage_with_talent_and_scepter() {
        // SAM-140/K5: per-ability kData for the Special<T> offline view.
        // Same numbers as the checked-in ability_specials.gen.hpp rows for
        // lion_finger_of_death (damage 570/685/800 +100 scepter).
        let sp_map: HashMap<String, String> = HashMap::from([
            ("damage".to_string(), "Damage".to_string()),
            ("damage_per_kill".to_string(), "DamagePerKill".to_string()),
        ]);
        let mut ups: HashMap<String, crate::upgrades::SpecialUpgrade> = HashMap::new();
        ups.insert(
            "damage".to_string(),
            crate::upgrades::SpecialUpgrade {
                base: vec![570.0, 685.0, 800.0],
                scepter: vec![100.0],
                ..Default::default()
            },
        );
        ups.insert(
            "damage_per_kill".to_string(),
            crate::upgrades::SpecialUpgrade {
                base: vec![20.0],
                talent_name: Some("special_bonus_unique_lion_8".to_string()),
                talent: vec![20.0],
                talent_op: '+',
                ..Default::default()
            },
        );
        let lines = render_kdata_tables(
            &sp_map,
            &["damage".to_string(), "damage_per_kill".to_string()],
            &ups,
        );
        let text = lines.join("\n");
        assert!(text.contains("static constexpr float kDamageLevels[] = {570.0f, 685.0f, 800.0f};"));
        assert!(text.contains("static constexpr float kDamageScepter[] = {100.0f};"));
        assert!(text.contains("::dota::SpecialData kDamageData"));
        assert!(text.contains("talent special_bonus_unique_lion_8 (+)"));
        assert!(text.contains("static constexpr float kDamagePerKillTalent[] = {20.0f};"));
        // Unknown specials render nothing; K6 always emits a table per
        // known special (empty spans = live host value only), because
        // every accessor holds a SpecialData pointer.
        let unknown = render_kdata_tables(&sp_map, &["unknown_key".to_string()], &ups);
        assert!(unknown.is_empty());
        let no_run =
            render_kdata_tables(&sp_map, &["damage_per_kill".to_string()], &HashMap::new());
        let no_run_text = no_run.join("\n");
        assert!(
            no_run_text.contains("// kData damage_per_kill: live host value (no per-level table)")
        );
        assert!(no_run_text.contains("::dota::SpecialData kDamagePerKillData"));
        assert!(!no_run_text.contains("kDamagePerKillLevels"));
    }

    #[test]
    fn target_maps_from_behavior_tokens() {
        // SAM-143/K6: AbilityBehavior tokens decide the AbilityOf Target.
        let toks = |v: &[&str]| v.iter().map(|s| s.to_string()).collect::<HashSet<String>>();
        assert_eq!(
            target_from_behaviors(&toks(&[
                "DOTA_ABILITY_BEHAVIOR_UNIT_TARGET",
                "DOTA_ABILITY_BEHAVIOR_POINT"
            ])),
            Target::PointOrUnit
        );
        assert_eq!(
            target_from_behaviors(&toks(&["DOTA_ABILITY_BEHAVIOR_UNIT_TARGET"])),
            Target::Unit
        );
        assert_eq!(
            target_from_behaviors(&toks(&["DOTA_ABILITY_BEHAVIOR_POINT"])),
            Target::Point
        );
        assert_eq!(
            target_from_behaviors(&toks(&["DOTA_ABILITY_BEHAVIOR_TOGGLE"])),
            Target::Toggle
        );
        assert_eq!(
            target_from_behaviors(&toks(&["DOTA_ABILITY_BEHAVIOR_NO_TARGET"])),
            Target::NoTarget
        );
        assert_eq!(
            target_from_behaviors(&toks(&["DOTA_ABILITY_BEHAVIOR_CHANNELLED"])),
            Target::Channel
        );
        assert_eq!(target_from_behaviors(&toks(&[])), Target::Passive);
    }

    #[test]
    fn doc_lines_cover_game_facts() {
        // SAM-143/K6: class doc from KV facts; missing facts are skipped.
        let block = crate::kv::parse(
            "\"lion_impale\" {\"AbilityBehavior\" \"DOTA_ABILITY_BEHAVIOR_POINT\" \
             \"AbilityUnitDamageType\" \"DAMAGE_TYPE_MAGICAL\" \
             \"SpellImmunityType\" \"SPELL_IMMUNITY_ENEMIES_YES\" \
             \"AbilityManaCost\" \"100 110 120 130\" \
             \"AbilityCooldown\" \"15 14 13 12\" \
             \"AbilityCastRange\" \"1200\"}",
        );
        let table = block.get_table("lion_impale").unwrap();
        let lines = ability_doc_lines("lion_impale", Target::Point, Some(table), None);
        assert_eq!(lines.len(), 1);
        assert!(lines[0].starts_with("/// game: lion_impale · target: point"));
        assert!(lines[0].contains("damage: magical"));
        assert!(lines[0].contains("pierces immunity"));
        assert!(lines[0].contains("mana: 100/110/120/130"));
        assert!(lines[0].contains("cooldown: 15/14/13/12"));
        assert!(lines[0].contains("range: 1200"));
        // No block: key + target only, never a stub value.
        let bare = ability_doc_lines("foo", Target::Passive, None, None);
        assert_eq!(bare, vec!["/// game: foo · target: passive".to_string()]);
    }

    #[test]
    fn buff_enum_ident_prefixes_modifier() {
        assert_eq!(
            buff_enum_ident("modifier_lion_impale"),
            "Modifier_LionImpale"
        );
        assert_eq!(buff_enum_ident("modifier_sun_strike"), "Modifier_SunStrike");
    }

    #[test]
    fn wrapper_class_parses_or_falls_back_to_stem() {
        assert_eq!(
            wrapper_class("x = @WrapperClass(\"blink\") as Y;"),
            Some("blink".to_string())
        );
        // Closing paren required, like the Python regex.
        assert_eq!(wrapper_class("@WrapperClass(\"blink\" as Y;"), None);
        assert_eq!(wrapper_class("no marker here"), None);
    }
}
