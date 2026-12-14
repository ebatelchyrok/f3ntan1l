//! SpecialKey value-type table (SAM-137/K3): the first matching rule wins.
//!
//! 1. CUE override (Curated);
//! 2. `var_type` from KV: `FIELD_INTEGER` -> `int32_t` (`bool` when every
//!    level value is 0/1 and the name looks like a flag), any other declared
//!    `var_type` -> `float` (Kv);
//! 3. `%` marker in the special's localization tooltip -> `Percent` (Loc);
//! 4. unit noun (`radius`/`range`/`distance` -> `Distance`,
//!    `duration`/`interval`/`delay` -> `Duration`, `damage` -> `Damage`,
//!    `speed`/`movespeed` -> `Speed`, `mana` -> `Mana`, `health`/`hp` ->
//!    `Health`) only together with confirmation from rule 2 (Kv), else the
//!    rule-2 type (or `float`) plus a report row;
//! 5. `float`.
//!
//! Only the `special_kinds.gen.hpp` bytes are ported. The discovery input
//! is the same SpecialKey list as `--emit special-keys` (canonical table,
//! wrapper TS, live VPK).

use std::collections::{HashMap, HashSet};

use crate::{discover, kv, vpk};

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
    #[serde(default)]
    pub speed_nouns: Vec<String>,
}

/// One special's game-data evidence for the rule engine (SAM-137/K3).
#[derive(Debug, Clone)]
pub struct VarInfo {
    /// Declared `var_type` (`FIELD_INTEGER`, `FIELD_FLOAT`, …), if any.
    pub var_type: Option<String>,
    /// Numeric per-level values seen in KV (`AbilityValues`, `AbilitySpecial`
    /// or a top-level numeric run like `AbilityCooldown`).
    pub numeric: bool,
    /// Every numeric value seen was 0 or 1 (only meaningful with `numeric`).
    /// Defaults to `true`: `record_var` ANDs each observed run, so a fresh
    /// entry must not poison the flag (SAM-137 round-1 review).
    pub all01: bool,
}

impl Default for VarInfo {
    fn default() -> Self {
        Self {
            var_type: None,
            numeric: false,
            all01: true,
        }
    }
}

/// Game-data inputs to the rule engine, collected from the VPK oracle.
#[derive(Debug, Clone, Default)]
pub struct GameFacts {
    /// Per-special KV evidence, keyed by raw special name.
    pub vars: HashMap<String, VarInfo>,
    /// Specials whose localization tooltip shows a `%` marker (`%key%%`).
    pub pct: HashSet<String>,
}

impl GameFacts {
    pub fn empty() -> Self {
        Self::default()
    }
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

/// Type for one special from the rule engine: pins, game data, noun,
/// float. Provenance lives in [`infer_special_type_fact`].
pub fn infer_special_type(
    key: &str,
    pins: &HashMap<&str, &str>,
    game: &GameFacts,
    t: &KindTables,
) -> String {
    infer_special_type_fact(key, pins, game, t).value
}

/// Same decision with provenance (SAM-135/K1, rule order SAM-137/K3).
/// Exact-key pins are `Curated`; `var_type` and confirmed nouns are `Kv`;
/// tooltip `%` is `Loc`; the float fallback (and nouns without confirmation)
/// are `Heuristic`.
pub fn infer_special_type_fact(
    key: &str,
    pins: &HashMap<&str, &str>,
    game: &GameFacts,
    t: &KindTables,
) -> crate::fact::Fact<String> {
    use crate::fact::Fact;
    // Rule 1: CUE override.
    if let Some(p) = pins.get(key) {
        return Fact::curated(p.to_string(), format!("pin:{key}"));
    }
    let toks = tokenize(key);
    if toks.is_empty() {
        return Fact::heuristic("float".to_string(), "empty-name:float-fallback");
    }
    let var = game.vars.get(key);
    // Rule 2: declared `var_type` from KV.
    if let Some(v) = var {
        if v.var_type.as_deref() == Some("FIELD_INTEGER") {
            if v.numeric && v.all01 && flag_like(&toks, t) {
                return Fact::kv("bool".to_string(), "var-type:field-integer-01");
            }
            return Fact::kv("int32_t".to_string(), "var-type:field-integer");
        }
    }
    // Rule 3: `%` marker in the localization tooltip.
    if game.pct.contains(key) {
        return Fact::loc("Percent".to_string(), "loc-tooltip-percent");
    }
    // Rule 4: unit noun only with rule-2 confirmation (numeric KV values).
    let confirmed = var.map(|v| v.numeric).unwrap_or(false);
    if let Some((rtype, rule)) = noun_kind(key, &toks, t) {
        if confirmed {
            return Fact::kv(rtype, format!("{rule}+kv-confirmed"));
        }
        match var.and_then(|v| v.var_type.as_deref()) {
            Some(vt) => {
                return Fact::kv(
                    "float".to_string(),
                    format!("var-type:{}+{rule}-unconfirmed", vt.to_lowercase()),
                )
            }
            None => {
                return Fact::heuristic(
                    "float".to_string(),
                    format!("{rule}-unconfirmed:float-fallback"),
                )
            }
        }
    }
    // Rule 2 (declared non-integer `var_type`) or rule 5.
    if let Some(vt) = var.and_then(|v| v.var_type.as_deref()) {
        return Fact::kv(
            "float".to_string(),
            format!("var-type:{}", vt.to_lowercase()),
        );
    }
    Fact::heuristic("float".to_string(), "float-fallback")
}

/// A `FIELD_INTEGER` 0/1 special is a flag unless its name carries a
/// quantity noun (a count, a unit or a rate is `int32_t`, not `bool`).
fn flag_like(toks: &[String], t: &KindTables) -> bool {
    let mut quantity: HashSet<&str> = HashSet::new();
    for n in &t.duration_nouns {
        quantity.insert(n.as_str());
    }
    for n in &t.distance_nouns {
        quantity.insert(n.as_str());
    }
    for n in &t.speed_nouns {
        quantity.insert(n.as_str());
    }
    for p in &t.duration_pairs {
        quantity.insert(p.first.as_str());
        quantity.insert(p.second.as_str());
    }
    for n in [
        "damage", "dmg", "mana", "manacost", "health", "hp", "heal", "count", "stack", "stacks",
        "charge", "charges", "level", "levels",
    ] {
        quantity.insert(n);
    }
    !toks.iter().any(|x| quantity.contains(x.as_str()))
}

/// Numeric per-level run: every comma/space-separated token parses as a
/// finite float. Returns `(numeric, all01)`, `None` when not a plain run.
fn num_run(raw: &str) -> Option<(bool, bool)> {
    let mut any = false;
    let mut all01 = true;
    for tok in raw.replace(',', " ").split_whitespace() {
        let v: f64 = tok.parse().ok()?;
        if !v.is_finite() {
            return None;
        }
        any = true;
        if v != 0.0 && v != 1.0 {
            all01 = false;
        }
    }
    any.then_some((true, all01))
}

fn record_var(
    vars: &mut HashMap<String, VarInfo>,
    key: &str,
    var_type: Option<String>,
    run: Option<(bool, bool)>,
) {
    let e = vars.entry(key.to_string()).or_default();
    if e.var_type.is_none() {
        e.var_type = var_type;
    }
    if let Some((numeric, all01)) = run {
        e.numeric |= numeric;
        e.all01 &= all01;
    }
}

fn collect_block_vars(block: &kv::OrderedMap, vars: &mut HashMap<String, VarInfo>) {
    // Top-level numeric runs (`AbilityCooldown`, `AbilityManaCost`, …).
    for (k, v) in block.iter() {
        if let kv::Kv::Str(s) = v {
            if let Some(run) = num_run(s) {
                record_var(vars, k, None, Some(run));
            }
        }
    }
    if let Some(kv::Kv::Table(av)) = block.get("AbilityValues") {
        for (k, node) in av.iter() {
            match node {
                kv::Kv::Str(s) => {
                    if let Some(run) = num_run(s) {
                        record_var(vars, k, None, Some(run));
                    }
                }
                kv::Kv::Table(m) => {
                    if let Some(kv::Kv::Str(s)) = m.get("value") {
                        if let Some(run) = num_run(s) {
                            record_var(vars, k, None, Some(run));
                        }
                    }
                }
            }
        }
    }
    if let Some(kv::Kv::Table(aspec)) = block.get("AbilitySpecial") {
        for (_, sub) in aspec.iter() {
            if let kv::Kv::Table(m) = sub {
                let vt = match m.get("var_type") {
                    Some(kv::Kv::Str(s)) => Some(s.clone()),
                    _ => None,
                };
                for (k, v) in m.iter() {
                    if discover::ABILITY_SPECIAL_META_KEYS.contains(&k) {
                        continue;
                    }
                    if let kv::Kv::Str(s) = v {
                        if let Some(run) = num_run(s) {
                            record_var(vars, k, vt.clone(), Some(run));
                        }
                    }
                }
            }
        }
    }
}

/// Every `%name%%` placeholder in one localization string: shown with a
/// literal `%` sign, i.e. the rule-3 evidence for `name`.
fn scan_pct_placeholders(text: &str, out: &mut HashSet<String>) {
    let b = text.as_bytes();
    let mut i = 0usize;
    while i < b.len() {
        if b[i] == b'%' {
            let mut j = i + 1;
            while j < b.len() && (b[j].is_ascii_alphanumeric() || b[j] == b'_') {
                j += 1;
            }
            if j > i + 1 && j + 1 < b.len() && b[j] == b'%' && b[j + 1] == b'%' {
                if let Ok(name) = std::str::from_utf8(&b[i + 1..j]) {
                    out.insert(name.to_string());
                }
            }
        }
        i += 1;
    }
}

fn walk_loc_pct(node: &kv::Kv, out: &mut HashSet<String>) {
    match node {
        kv::Kv::Str(s) => scan_pct_placeholders(s, out),
        kv::Kv::Table(m) => {
            for (_, v) in m.iter() {
                walk_loc_pct(v, out);
            }
        }
    }
}

/// Rule-2/3 oracle scan over one VPK checkout: KV specials plus `%`
/// placeholders in `resource/localization/*.txt`. `None` means hermetic
/// mode (no oracle): every noun stays unconfirmed.
pub fn collect_game_facts(vpk_dir: Option<&str>) -> Result<GameFacts, String> {
    let mut out = GameFacts::empty();
    let dir = match vpk_dir {
        Some(d) => d,
        None => return Ok(out),
    };
    let vpk = vpk::VpkDir::open(std::path::Path::new(dir))?;
    let mut items = kv::OrderedMap::new();
    if let Ok(t) = vpk.read_text("scripts/npc/items.txt") {
        discover::collect_ability_blocks(&kv::parse(&t), &mut items);
    }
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
    for (name, block) in items.iter().chain(abs.iter()) {
        // Talents carry no specials (same skip as the name discovery).
        if name.starts_with("special_bonus_") {
            continue;
        }
        if let kv::Kv::Table(b) = block {
            collect_block_vars(b, &mut out.vars);
        }
    }
    let mut loc_files = 0;
    for rel in vpk.list("resource/localization/") {
        if !rel.ends_with(".txt") {
            continue;
        }
        let text = match vpk.read_text(&rel) {
            Ok(t) => t,
            Err(_) => continue,
        };
        loc_files += 1;
        let parsed = kv::parse(&text);
        for (_, v) in parsed.iter() {
            walk_loc_pct(v, &mut out.pct);
        }
    }
    if loc_files == 0 {
        eprintln!("WARN: no resource/localization/*.txt for %-evidence, rule 3 is inert");
    }
    Ok(out)
}

/// Unit-noun outcome for rule 4 (no source attached): the caller pairs it
/// with rule-2 confirmation, else the key falls back to rule 2/`float`.
/// Detail strings keep the historical rule names for report continuity.
fn noun_kind(key: &str, toks: &[String], t: &KindTables) -> Option<(String, String)> {
    let tset: HashSet<&str> = toks.iter().map(|s| s.as_str()).collect();
    let qualifiers = set_of(&t.qualifiers);
    let duration_nouns = set_of(&t.duration_nouns);
    let distance_nouns = set_of(&t.distance_nouns);
    let speed_nouns = set_of(&t.speed_nouns);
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
            return Some(("Duration".to_string(), rule));
        }
    }
    let no_duration = [
        "damage", "dmg", "radius", "aoe", "range", "distance", "width", "length", "mana",
        "manacost", "health", "hp", "heal", "regen",
    ];
    if let Some(hit) = first_token(&toks, |t| duration_nouns.contains(t)) {
        if !toks.iter().any(|t| no_duration.contains(&t.as_str())) {
            return Some(("Duration".to_string(), format!("duration-anywhere:{hit}")));
        }
    }
    if distance_nouns.contains(qlast) || key.to_lowercase() == "area_of_effect" {
        return Some(("Distance".to_string(), format!("distance-noun:{qlast}")));
    }
    let no_distance = [
        "damage", "dmg", "duration", "cooldown", "delay", "time", "interval", "mana", "manacost",
        "health", "hp", "heal", "regen",
    ];
    if !toks.iter().any(|t| no_distance.contains(&t.as_str())) {
        if let Some(hit) = first_token(&toks, |t| distance_nouns.contains(t)) {
            return Some(("Distance".to_string(), format!("distance-anywhere:{hit}")));
        }
    }
    // SAM-137/K3: velocity noun. Fires only on the bare noun (head or alone
    // among units); a `*_slow` or attack-rate name stays `float`/`int32_t`
    // unless a CUE pin says otherwise.
    if speed_nouns.contains(qlast) {
        return Some(("Speed".to_string(), format!("speed-noun:{qlast}")));
    }
    let no_speed = [
        "damage", "dmg", "duration", "cooldown", "delay", "time", "interval", "radius", "aoe",
        "range", "distance", "width", "length", "mana", "manacost", "health", "hp", "heal",
        "regen",
    ];
    if !toks.iter().any(|t| no_speed.contains(&t.as_str())) {
        if let Some(hit) = first_token(&toks, |t| speed_nouns.contains(t)) {
            return Some(("Speed".to_string(), format!("speed-anywhere:{hit}")));
        }
    }
    let no_damage_head = ["health", "hp", "heal", "mana", "manacost", "regen", "block"];
    if (qlast == "damage" || qlast == "dmg" || key.to_lowercase().contains("damage_absorb"))
        && !toks.iter().any(|t| no_damage_head.contains(&t.as_str()))
    {
        return Some(("Damage".to_string(), "damage-head".to_string()));
    }
    let no_damage = [
        "duration", "cooldown", "delay", "time", "interval", "radius", "aoe", "range", "distance",
        "width", "length", "mana", "manacost", "health", "hp", "heal", "regen", "block",
    ];
    if (tset.contains("damage") || tset.contains("dmg"))
        && !toks.iter().any(|t| no_damage.contains(&t.as_str()))
    {
        return Some(("Damage".to_string(), "damage-anywhere".to_string()));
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
            return Some(("Mana".to_string(), format!("mana-gain:{hit}")));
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
            return Some(("Health".to_string(), format!("health-gain:{hit}")));
        }
    }
    None
}

/// rtype -> enum member; unknown rtypes fail closed.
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
        "Speed" => Ok("Speed"),
        "int32_t" => Ok("Int"),
        other => Err(format!("unknown SpecialKey rtype: {other}")),
    }
}

/// Header template: the unified `just gen` banner first, then the rule
/// order (SAM-137/K3: CUE pin, KV `var_type`, loc `%`, confirmed noun,
/// float). No frozen prev table: regen with the VPK oracle re-derives every
/// row from game data.
fn header(banner: &str) -> String {
    format!(
        "#pragma once\n\n{banner}\n// SpecialKey value-type table. First matching rule wins: CUE pin,\n// KV `var_type` (FIELD_INTEGER -> int32_t, 0/1 flag -> bool), loc `%`\n// (-> Percent), confirmed unit noun, else float.\n\n#include \"dota/generated/domain_ids.gen.hpp\"\n#include \"dota/units.hpp\"\n#include <cstddef>\n#include <cstdint>\n\nnamespace dota {{\n\nenum class SpecialValueKind : uint8_t {{"
    )
}

const HEADER_TAIL: &str = "\n    Float = 0,\n    Bool,\n    Duration,\n    Distance,\n    Damage,\n    Mana,\n    Health,\n    Percent,\n    // SAM-137/K3: appended last so existing enumerator values are stable.\n    Int,\n    Speed,\n};\n\nstruct SpecialKindEntry {\n    uint32_t hash;\n    SpecialValueKind kind;\n};\n\ninline constexpr SpecialKindEntry kSpecialKinds[] = {";

const TRAILER: &str = "};\n\nconstexpr SpecialValueKind FindSpecialKind(uint32_t h) noexcept {\n    size_t lo = 0;\n    size_t hi = sizeof(kSpecialKinds) / sizeof(kSpecialKinds[0]);\n    while (lo < hi) {\n        size_t mid = lo + ((hi - lo) >> 1);\n        uint32_t k = kSpecialKinds[mid].hash;\n        if (k < h) lo = mid + 1;\n        else if (k > h) hi = mid;\n        else return kSpecialKinds[mid].kind;\n    }\n    return SpecialValueKind::Float;\n}\n\ntemplate <SpecialValueKind K>\nstruct SpecialKindType {};\ntemplate <> struct SpecialKindType<SpecialValueKind::Float> { using Type = float; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Bool> { using Type = bool; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Duration> { using Type = Duration; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Distance> { using Type = Distance; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Damage> { using Type = Damage; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Mana> { using Type = Mana; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Health> { using Type = Health; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Percent> { using Type = Percent; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Int> { using Type = int32_t; };\ntemplate <> struct SpecialKindType<SpecialValueKind::Speed> { using Type = Speed; };\n\ntemplate <SpecialKey Key>\nusing SpecialType = typename SpecialKindType<FindSpecialKind(static_cast<uint32_t>(Key))>::Type;\n\n} // namespace dota\n";

/// `special_kinds.gen.hpp`: header, sorted `(hash, kind)` rows,
/// binary-search + trait tail.
pub fn emit_kinds(
    banner: &str,
    raws: &[(String, String)],
    tables: &KindTables,
    game: &GameFacts,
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
        let rtype = infer_special_type(kstr, &pins, game, tables);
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
            bool_prefixes: vec![],
            qualifiers: vec!["scepter".to_string(), "bonus".to_string()],
            duration_nouns: vec!["duration".to_string(), "cooldown".to_string()],
            duration_pairs: vec![],
            generic_excludes: vec![],
            distance_nouns: vec!["radius".to_string(), "range".to_string()],
            speed_nouns: vec!["speed".to_string(), "movespeed".to_string()],
        }
    }

    fn pins_of(t: &KindTables) -> HashMap<&str, &str> {
        t.pins
            .iter()
            .map(|p| (p.key.as_str(), p.rtype.as_str()))
            .collect()
    }

    fn vars_of(pairs: &[(&str, Option<&str>, bool, bool)]) -> HashMap<String, VarInfo> {
        pairs
            .iter()
            .map(|(k, vt, n, a)| {
                (
                    k.to_string(),
                    VarInfo {
                        var_type: vt.map(str::to_string),
                        numeric: *n,
                        all01: *a,
                    },
                )
            })
            .collect()
    }

    fn game_with(vars: HashMap<String, VarInfo>, pct: &[&str]) -> GameFacts {
        GameFacts {
            vars,
            pct: pct.iter().map(|s| s.to_string()).collect(),
        }
    }

    #[test]
    fn tokenize_mirrors_python_split() {
        assert_eq!(tokenize("AbilityCooldown"), vec!["ability", "cooldown"]);
        assert_eq!(tokenize("radius"), vec!["radius"]);
        assert!(tokenize("!!!").is_empty());
    }

    #[test]
    fn pct_marker_maps_keys_to_percent() {
        // Rule 3 (SAM-137/K3): only a tooltip `%` marker makes Percent; the
        // bare `*_pct` suffix alone stays float (name-guessing is gone).
        let t = tables();
        let pins = pins_of(&t);
        let g = game_with(HashMap::new(), &["movespeed_bonus_when_empty_pct"]);
        assert_eq!(
            infer_special_type("movespeed_bonus_when_empty_pct", &pins, &g, &t),
            "Percent"
        );
        let f = infer_special_type_fact("movespeed_bonus_when_empty_pct", &pins, &g, &t);
        assert_eq!(f.source, crate::fact::FactSource::Loc);
        assert_eq!(
            infer_special_type(
                "movespeed_bonus_when_empty_pct",
                &pins,
                &GameFacts::empty(),
                &t
            ),
            "float"
        );
    }

    #[test]
    fn pins_beat_game_data() {
        // An explicit pin wins over every game-data rule.
        let t = tables();
        let mut pins: HashMap<&str, &str> = HashMap::new();
        pins.insert("custom_pct", "float");
        let g = game_with(HashMap::new(), &["custom_pct"]);
        let f = infer_special_type_fact("custom_pct", &pins, &g, &t);
        assert_eq!(f.value, "float");
        assert_eq!(f.source, crate::fact::FactSource::Curated);
    }

    #[test]
    fn integer_01_flag_names_are_bool() {
        // QA (SAM-137): `pierces_immunity` / `cone_shaped` with FIELD_INTEGER
        // 0/1 values are flags, not floats.
        let t = tables();
        let pins = HashMap::new();
        let g = game_with(
            vars_of(&[
                ("pierces_immunity", Some("FIELD_INTEGER"), true, true),
                ("cone_shaped", Some("FIELD_INTEGER"), true, true),
            ]),
            &[],
        );
        for key in ["pierces_immunity", "cone_shaped"] {
            let f = infer_special_type_fact(key, &pins, &g, &t);
            assert_eq!(f.value, "bool", "{key}");
            assert_eq!(f.source, crate::fact::FactSource::Kv, "{key}");
        }
    }

    #[test]
    fn integer_nonflag_is_int32() {
        // FIELD_INTEGER with non-0/1 values, or a quantity name, is int32_t.
        let t = tables();
        let pins = HashMap::new();
        let g = game_with(
            vars_of(&[
                ("max_stacks", Some("FIELD_INTEGER"), true, false),
                ("charge_count", Some("FIELD_INTEGER"), true, true),
            ]),
            &[],
        );
        for key in ["max_stacks", "charge_count"] {
            let f = infer_special_type_fact(key, &pins, &g, &t);
            assert_eq!(f.value, "int32_t", "{key}");
            assert_eq!(f.source, crate::fact::FactSource::Kv, "{key}");
        }
    }

    #[test]
    fn member_round_trip_with_int_and_speed() {
        assert_eq!(member_for("Percent"), Ok("Percent"));
        assert_eq!(member_for("Speed"), Ok("Speed"));
        assert_eq!(member_for("int32_t"), Ok("Int"));
        assert!(member_for("bogus").is_err());
    }

    #[test]
    fn emit_kinds_renders_game_types() {
        // End-to-end: pins plus game data (var_type, %, confirmed nouns)
        // render Bool/Int/Percent/Speed/Distance rows through emit_kinds.
        let t = KindTables {
            pins: vec![TypePin {
                key: "blink_range".to_string(),
                rtype: "Distance".to_string(),
            }],
            force_float: vec![],
            bool_prefixes: vec![],
            qualifiers: vec!["bonus".to_string()],
            duration_nouns: vec![],
            duration_pairs: vec![],
            generic_excludes: vec![],
            distance_nouns: vec!["radius".to_string()],
            speed_nouns: vec!["speed".to_string()],
        };
        let raws = vec![
            ("BlinkRange".to_string(), "blink_range".to_string()),
            (
                "PiercesImmunity".to_string(),
                "pierces_immunity".to_string(),
            ),
            ("MaxStacks".to_string(), "max_stacks".to_string()),
            ("DamagePct".to_string(), "damage_pct".to_string()),
            ("Speed".to_string(), "speed".to_string()),
            ("Radius".to_string(), "radius".to_string()),
        ];
        let g = game_with(
            vars_of(&[
                ("pierces_immunity", Some("FIELD_INTEGER"), true, true),
                ("max_stacks", Some("FIELD_INTEGER"), true, false),
                ("speed", None, true, false),
                ("radius", None, true, false),
            ]),
            &["damage_pct"],
        );
        let (out, n) = emit_kinds(TEST_BANNER, &raws, &t, &g).unwrap();
        assert_eq!(n, raws.len());
        for (raw, member) in [
            ("blink_range", "Distance"),
            ("pierces_immunity", "Bool"),
            ("max_stacks", "Int"),
            ("damage_pct", "Percent"),
            ("speed", "Speed"),
            ("radius", "Distance"),
        ] {
            let h = crate::fnv1a_32(raw);
            assert!(
                out.contains(&format!("{{0x{h:08X}u, SpecialValueKind::{member}}}")),
                "key {raw} must render as {member}"
            );
        }
    }

    #[test]
    fn unconfirmed_noun_falls_back_to_float() {
        // QA (SAM-137): `radius` without var_type and without `%` is float,
        // with the noun named in the detail for the codegen report.
        let t = tables();
        let pins = HashMap::new();
        let f = infer_special_type_fact("radius", &pins, &GameFacts::empty(), &t);
        assert_eq!(f.value, "float");
        assert_eq!(f.source, crate::fact::FactSource::Heuristic);
        assert!(
            f.detail.contains("distance-noun:radius"),
            "detail: {}",
            f.detail
        );
        assert!(f.detail.contains("unconfirmed"), "detail: {}", f.detail);
    }

    #[test]
    fn header_and_trailer_carry_int_and_speed() {
        assert!(header(TEST_BANNER).contains("enum class SpecialValueKind"));
        assert!(HEADER_TAIL.contains("Int,"));
        assert!(HEADER_TAIL.contains("Speed,"));
        assert!(TRAILER.contains("SpecialKindType<SpecialValueKind::Int>"));
        assert!(TRAILER.contains("SpecialKindType<SpecialValueKind::Speed>"));
    }

    #[test]
    fn fact_source_pin_is_curated_kv_noun_is_kv() {
        // SAM-137/K3: a pin fact is Curated; a confirmed noun is Kv.
        let t = tables();
        let pins = pins_of(&t);
        let f = infer_special_type_fact("blink_range", &pins, &GameFacts::empty(), &t);
        assert_eq!(f.value, "Distance");
        assert_eq!(f.source, crate::fact::FactSource::Curated);
        assert_eq!(f.detail, "pin:blink_range");
        let g = game_with(vars_of(&[("radius", None, true, false)]), &[]);
        let f = infer_special_type_fact("radius", &pins_of(&t), &g, &t);
        assert_eq!(f.value, "Distance");
        assert_eq!(f.source, crate::fact::FactSource::Kv);
    }

    #[test]
    fn inference_follows_rule_order() {
        // SAM-137/K3 rule order: pin, var_type, loc %, confirmed noun, float.
        let t = tables();
        let pins = pins_of(&t);
        let empty = GameFacts::empty();
        assert_eq!(
            infer_special_type("blink_range", &pins, &empty, &t),
            "Distance"
        );
        let g_int = game_with(
            vars_of(&[("max_stacks", Some("FIELD_INTEGER"), true, false)]),
            &[],
        );
        assert_eq!(
            infer_special_type("max_stacks", &pins, &g_int, &t),
            "int32_t"
        );
        let g_pct = game_with(HashMap::new(), &["movespeed_bonus_when_empty_pct"]);
        assert_eq!(
            infer_special_type("movespeed_bonus_when_empty_pct", &pins, &g_pct, &t),
            "Percent"
        );
        let g_speed = game_with(vars_of(&[("speed", None, true, false)]), &[]);
        assert_eq!(infer_special_type("speed", &pins, &g_speed, &t), "Speed");
        assert_eq!(
            infer_special_type("crit_chance", &pins, &empty, &t),
            "float"
        );
        assert_eq!(
            infer_special_type("mystery_xyz", &pins, &empty, &t),
            "float"
        );
    }

    #[test]
    fn lion_impale_speed_is_speed() {
        // QA (SAM-137): the `speed` special (lion_impale) with numeric KV
        // values is a velocity, not a plain float.
        let t = tables();
        let g = game_with(vars_of(&[("speed", Some("FIELD_FLOAT"), true, false)]), &[]);
        let f = infer_special_type_fact("speed", &pins_of(&t), &g, &t);
        assert_eq!(f.value, "Speed");
        assert_eq!(f.source, crate::fact::FactSource::Kv);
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
                TypePin {
                    key: "movespeed_bonus_when_empty_pct".to_string(),
                    rtype: "Percent".to_string(),
                },
                TypePin {
                    key: "blink_range".to_string(),
                    rtype: "Distance".to_string(),
                },
            ],
            force_float: vec![],
            bool_prefixes: vec![],
            qualifiers: vec!["bonus".to_string()],
            duration_nouns: vec!["cooldown".to_string()],
            duration_pairs: vec![],
            generic_excludes: vec![],
            distance_nouns: vec!["radius".to_string()],
            speed_nouns: vec!["speed".to_string()],
        };
        let raws = vec![
            (
                "MovespeedBonusWhenEmptyPct".to_string(),
                "movespeed_bonus_when_empty_pct".to_string(),
            ),
            ("BlinkRange".to_string(), "blink_range".to_string()),
            ("StunCooldown".to_string(), "stun_cooldown".to_string()),
            (
                "PiercesImmunity".to_string(),
                "pierces_immunity".to_string(),
            ),
            ("Speed".to_string(), "speed".to_string()),
        ];
        let g = game_with(
            vars_of(&[
                ("stun_cooldown", None, true, false),
                ("pierces_immunity", Some("FIELD_INTEGER"), true, true),
                ("speed", None, true, false),
            ]),
            &["movespeed_bonus_when_empty_pct"],
        );
        let (out, n) = emit_kinds(TEST_BANNER, &raws, &t, &g).unwrap();
        assert_eq!(n, raws.len());
        let (out2, n2) = emit_kinds(TEST_BANNER, &raws, &t, &g).unwrap();
        assert_eq!((out.clone(), n), (out2, n2));
        // Template wiring: enum member and trait come from HEADER/TRAILER.
        // Rows sit between HEADER_TAIL and TRAILER (header() alone would
        // leave the enum tail inside the sliced body).
        let head = format!("{}{HEADER_TAIL}", header(TEST_BANNER));
        assert!(out.starts_with(&head));
        assert!(out.ends_with(TRAILER));
        assert!(out.contains("    Percent,\n"));
        assert!(
            out.contains("SpecialKindType<SpecialValueKind::Percent> { using Type = Percent; }")
        );
        // Row contract: `{0xHASHu, SpecialValueKind::Kind},` lines, strictly
        // ascending by hash between head (header() + HEADER_TAIL: enum + table open)
        // and TRAILER: the body starts after header() + HEADER_TAIL,
        // not after header() alone (SAM-132/K0 split HEADER in two).
        let body = &out[head.len()..out.len() - TRAILER.len()];
        let mut hashes: Vec<u32> = Vec::new();
        for line in body.lines() {
            let line = line.trim();
            if line.is_empty() {
                continue;
            }
            assert!(
                line.starts_with("{0x") && line.ends_with("},"),
                "row shape: {line}"
            );
            hashes.push(u32::from_str_radix(&line[3..11], 16).unwrap());
        }
        assert_eq!(hashes.len(), raws.len());
        let mut sorted = hashes.clone();
        sorted.sort_unstable();
        assert_eq!(hashes, sorted, "rows must be sorted by hash");
        // Kind mapping for this corpus: pin (%), pin, confirmed duration
        // noun, 0/1 integer flag, confirmed speed noun.
        for (raw, member) in [
            ("movespeed_bonus_when_empty_pct", "Percent"),
            ("blink_range", "Distance"),
            ("stun_cooldown", "Duration"),
            ("pierces_immunity", "Bool"),
            ("speed", "Speed"),
        ] {
            let h = crate::fnv1a_32(raw);
            assert!(
                out.contains(&format!("{{0x{h:08X}u, SpecialValueKind::{member}}}")),
                "key {raw} must render as {member}"
            );
        }
    }

    #[test]
    fn confirmed_noun_returns_kv_fact() {
        // SAM-137/K3: a unit noun with KV confirmation is Kv, not a guess.
        let t = tables();
        let g = game_with(vars_of(&[("bonus_radius_value", None, true, false)]), &[]);
        let f = infer_special_type_fact("bonus_radius_value", &HashMap::new(), &g, &t);
        assert_eq!(f.value, "Distance");
        assert_eq!(f.source, crate::fact::FactSource::Kv);
        assert_eq!(f.detail, "distance-anywhere:radius+kv-confirmed");
    }

    #[test]
    fn noun_detail_is_deterministic_in_token_order() {
        // Several distance nouns in one key: the reported rule is the first
        // token in source order, never HashSet iteration order.
        let t = tables();
        let g = game_with(vars_of(&[("radius_range_value", None, true, false)]), &[]);
        let first = infer_special_type_fact("radius_range_value", &HashMap::new(), &g, &t);
        assert_eq!(first.value, "Distance");
        assert_eq!(first.detail, "distance-anywhere:radius+kv-confirmed");
        for _ in 0..50 {
            let again = infer_special_type_fact("radius_range_value", &HashMap::new(), &g, &t);
            assert_eq!(again.detail, first.detail);
        }
    }
}
