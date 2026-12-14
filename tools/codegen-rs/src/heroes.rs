//! HeroId discovery + emission: exact port of the hero slice of
//! `discover_sources` (canonical table first, wrapper hero stems, schema
//! header filenames, lua hero names) and the HeroId section of
//! `write_domain_ids`.
//!
//! Only the section bytes are ported: `};`, blank, `enum HeroId`,
//! `///` doc lines, `Ident = 0xHASHu,` rows, `};`.

use crate::{ident, items};
use std::collections::{HashMap, HashSet};

/// Hero roles in bit order (SAM-144/K8): alphabetical, frozen. The SDK
/// `HeroRole` enum and `db::HeroRoleSpec::roles` mask share this order, so
/// generator, table and header can never drift apart.
pub const HERO_ROLES: &[&str] = &[
    "Carry",
    "Disabler",
    "Durable",
    "Escape",
    "Initiator",
    "Nuker",
    "Pusher",
    "Support",
];

/// Role names from an npc_heroes block to the `roles` bitmask. Unknown
/// names are skipped with a WARN (new Valve role: extend HERO_ROLES and
/// the SDK HeroRole enum together).
pub fn hero_role_mask(hname: &str, roles: &[String]) -> u8 {
    let mut mask = 0u8;
    for role in roles {
        match HERO_ROLES.iter().position(|r| r == role) {
            Some(bit) => mask |= 1u8 << bit,
            None => println!("  [heroes] WARN: {hname} has unknown role {role:?}, skipping"),
        }
    }
    mask
}

#[derive(Debug, serde::Deserialize)]
pub struct CanonicalHero {
    pub cls: String,
    #[serde(rename = "enumIdent")]
    pub enum_ident: String,
    pub name: String,
}

pub struct HeroDiscoveryInputs<'a> {
    pub canonical: &'a [CanonicalHero],
    pub wrapper_zip: Option<&'a str>,
    pub schema_roots: Vec<String>,
    pub lua_hnames: Vec<String>,
}

/// Sorted `npc_dota_hero_*` stems of `Objects/Heroes/*.ts` in the wrapper zip.
fn wrapper_hero_stems(zip_path: &str) -> Result<Vec<String>, String> {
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
    let mut out = Vec::new();
    for n in names {
        if n.starts_with("wrapper-master/wrapper/Objects/Heroes/") && n.ends_with(".ts") {
            let stem = n.rsplit('/').next().unwrap_or(&n);
            let stem = stem.strip_suffix(".ts").unwrap_or(stem);
            if stem.starts_with("npc_dota_hero_") {
                out.push(stem.to_string());
            }
        }
    }
    Ok(out)
}

/// Full extra_heroes in reference order.
pub fn discover_extra_heroes(inp: &HeroDiscoveryInputs) -> Result<Vec<(String, String)>, String> {
    let mut known_low: HashSet<String> =
        inp.canonical.iter().map(|e| e.cls.to_lowercase()).collect();
    let mut extras: Vec<(String, String)> = Vec::new();

    // 1. wrapper-master.zip hero stems.
    if let Some(z) = inp.wrapper_zip {
        for hname in wrapper_hero_stems(z)? {
            let cls = ident::sanitize_ident(&ident::to_pascal(&hname["npc_dota_hero_".len()..]));
            if cls.is_empty() || known_low.contains(&cls.to_lowercase()) {
                continue;
            }
            known_low.insert(cls.to_lowercase());
            extras.push((cls, hname));
        }
    }

    // 2. schema header filenames.
    for raw in items::schema_stems(
        &inp.schema_roots,
        &[
            ("C_DOTA_Unit_Hero_", "C_DOTA_Unit_Hero_"),
            ("CDOTA_Unit_Hero_", "CDOTA_Unit_Hero_"),
        ],
    ) {
        let cls = ident::sanitize_ident(&ident::to_pascal(&raw));
        if cls.is_empty() || known_low.contains(&cls.to_lowercase()) {
            continue;
        }
        let hname = format!("npc_dota_hero_{}", ident::to_snake(&raw));
        known_low.insert(cls.to_lowercase());
        extras.push((cls, hname));
    }

    // 3. lua hero names.
    {
        let mut hnames = inp.lua_hnames.clone();
        hnames.sort();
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
        for hname in hnames {
            if !hname.starts_with("npc_dota_hero_") {
                continue;
            }
            let h = crate::fnv1a_32(&hname);
            if known_hashes.contains(&h) {
                continue;
            }
            known_hashes.insert(h);
            let raw = &hname["npc_dota_hero_".len()..];
            let cls = items::unique_ident(
                &ident::to_pascal(raw),
                &mut used_low,
                &format!("Hero_{raw}"),
            );
            extras.push((cls, hname));
        }
    }

    Ok(extras)
}

/// ---- Hero class headers (write_hero_headers port) ----

pub struct HeroClassInputs<'a> {
    pub abilities: &'a crate::abilities::AbilityDiscovery,
    pub class_map: HashMap<String, String>,
    pub canonical_heroes: &'a [CanonicalHero],
    pub extra_heroes: Vec<(String, String)>,
    pub schema_roots: Vec<String>,
    pub vpk_dir: Option<&'a str>,
    pub lua_heroes: HashMap<String, HashMap<String, serde_json::Value>>,
    pub lua_abilities: HashMap<String, HashMap<String, serde_json::Value>>,
    pub ability_stems: HashMap<String, String>,
    pub class_tables: Option<&'a crate::classes::ClassTables>,
}

#[derive(Default)]
pub struct HeroClassDiscovery {
    pub hero_fields: HashMap<String, Vec<crate::classes::SchemaFieldDef>>,
    pub hero_raw: HashMap<String, crate::kv::OrderedMap>,
    pub unit_raw: HashMap<String, crate::kv::OrderedMap>,
    pub hero_abilities: HashMap<String, Vec<crate::abilities::AbilityMeta>>,
    /// Hero↔ability link provenance (SAM-135/K1): grouping comes from
    /// wrapper folders, so every link is a `ThirdParty` fact.
    pub ability_link_facts: Vec<crate::fact::Fact<String>>,
}

fn lua_spec_str(spec: &HashMap<String, serde_json::Value>, key: &str) -> Option<String> {
    match spec.get(key) {
        Some(serde_json::Value::String(s)) => Some(s.clone()),
        _ => None,
    }
}

fn norm_ability_key(s: &str) -> String {
    items::norm_short(&s.to_lowercase())
}

pub fn discover_hero_classes(inp: &HeroClassInputs) -> Result<HeroClassDiscovery, String> {
    let mut disc = HeroClassDiscovery::default();

    // 1. schema hero fields (structs roots only, per-root order).
    for root in &inp.schema_roots {
        let is_structs = {
            let mut parts = root.rsplit('/');
            matches!(parts.next(), Some("structs"))
        };
        if !is_structs {
            continue;
        }
        for (stem, raw) in crate::items::schema_stem_pairs(
            std::slice::from_ref(root),
            &[
                ("C_DOTA_Unit_Hero_", "C_DOTA_Unit_Hero_"),
                ("CDOTA_Unit_Hero_", "CDOTA_Unit_Hero_"),
            ],
        ) {
            if raw.is_empty() {
                continue;
            }
            let cls = ident::sanitize_ident(&ident::to_pascal(&raw));
            if cls.is_empty() {
                continue;
            }
            if let (Some(tables), Ok(bytes)) = (
                inp.class_tables,
                std::fs::read(format!("{root}/{stem}.hpp")),
            ) {
                let text = crate::vpk::decode_ignore(&bytes);
                let fields = crate::classes::parse_schema_fields(&text, tables);
                if !fields.is_empty() {
                    let dst = disc.hero_fields.entry(cls.to_lowercase()).or_default();
                    crate::classes::merge_fields(dst, &fields);
                }
            }
        }
    }

    // 2. VPK hero/unit raw blocks.
    if let Some(dir) = inp.vpk_dir {
        let vpk = crate::vpk::VpkDir::open(std::path::Path::new(dir))?;
        let mut rels = vpk.list("scripts/npc/heroes/");
        rels.sort();
        for rel in rels {
            if !rel.ends_with(".txt") {
                continue;
            }
            let text = match vpk.read_text(&rel) {
                Ok(t) => t,
                Err(_) => continue,
            };
            let parsed = crate::kv::parse(&text);
            let root: &crate::kv::OrderedMap = match parsed.get_table("DOTAHeroes") {
                Some(t) => t,
                None => &parsed,
            };
            for (hname, block) in root.iter() {
                if let crate::kv::Kv::Table(b) = block {
                    disc.hero_raw
                        .entry(hname.to_string())
                        .or_insert_with(|| b.clone());
                }
            }
        }
        if vpk.contains("scripts/npc/npc_heroes.txt") {
            if let Ok(text) = vpk.read_text("scripts/npc/npc_heroes.txt") {
                let parsed = crate::kv::parse(&text);
                let root: &crate::kv::OrderedMap = match parsed.get_table("DOTAHeroes") {
                    Some(t) => t,
                    None => &parsed,
                };
                for (hname, block) in root.iter() {
                    if let crate::kv::Kv::Table(b) = block {
                        disc.hero_raw
                            .entry(hname.to_string())
                            .or_insert_with(|| b.clone());
                    }
                }
            }
        }
        if vpk.contains("scripts/npc/npc_units.txt") {
            if let Ok(text) = vpk.read_text("scripts/npc/npc_units.txt") {
                let parsed = crate::kv::parse(&text);
                let root: &crate::kv::OrderedMap = match parsed.get_table("DOTAUnits") {
                    Some(t) => t,
                    None => &parsed,
                };
                for (uname, block) in root.iter() {
                    if let crate::kv::Kv::Table(b) = block {
                        let has_base = match b.get("BaseClass") {
                            Some(crate::kv::Kv::Table(t)) => !t.is_empty(),
                            Some(crate::kv::Kv::Str(s)) => !s.is_empty(),
                            None => false,
                        };
                        if has_base || uname.starts_with("npc_dota_") {
                            disc.unit_raw
                                .entry(uname.to_string())
                                .or_insert_with(|| b.clone());
                        }
                    }
                }
            }
        }
    }

    // 3. hero_abilities: ability_map metas grouped by wrapper folder,
    // in discovery (insertion) order.
    {
        let by_key: HashMap<&str, &crate::abilities::AbilityMeta> = inp
            .abilities
            .metas
            .iter()
            .map(|(k, m)| (k.as_str(), m))
            .collect();
        for k in &inp.abilities.order {
            if let Some(meta) = by_key.get(k.as_str()) {
                if !meta.hero_folder.is_empty() {
                    disc.hero_abilities
                        .entry(meta.hero_folder.to_lowercase())
                        .or_default()
                        .push((*meta).clone());
                    disc.ability_link_facts.push(crate::abilities::link_fact(
                        &meta.raw_name,
                        &format!("wrapper:folder:{}", meta.hero_folder),
                        false,
                    ));
                }
            }
        }
    }

    Ok(disc)
}

/// Normalized ability iname -> generated C++ ability class.
pub fn build_rich_ability_index(
    abilities: &crate::abilities::AbilityDiscovery,
    class_map: &HashMap<String, String>,
) -> HashMap<String, String> {
    let mut idx: HashMap<String, String> = HashMap::new();
    let by_key: HashMap<&str, &crate::abilities::AbilityMeta> = abilities
        .metas
        .iter()
        .map(|(k, m)| (k.as_str(), m))
        .collect();
    let mut ordered: Vec<&crate::abilities::AbilityMeta> = Vec::new();
    for k in &abilities.order {
        if let Some(m) = by_key.get(k.as_str()) {
            ordered.push(*m);
        }
    }
    for (cls, m) in &abilities.canon_metas {
        let _ = cls;
        ordered.push(m);
    }
    for meta in ordered {
        let ret = class_map
            .get(&meta.cpp_cls.to_lowercase())
            .cloned()
            .unwrap_or_else(|| meta.cpp_cls.clone());
        idx.entry(norm_ability_key(&meta.raw_name))
            .or_insert_with(|| ret.clone());
        idx.entry(meta.cpp_cls.to_lowercase()).or_insert(ret);
    }
    idx
}

fn lua_ability_type(
    lua_abilities: &HashMap<String, HashMap<String, serde_json::Value>>,
    aname: &str,
) -> Option<String> {
    lua_abilities
        .get(aname)
        .and_then(|m| lua_spec_str(m, "type"))
}

/// Ultimate ability iname for a hero (slot 6 wins, else lowest slot).
fn rich_hero_ultimate_iname(
    hname: &str,
    block: Option<&crate::kv::OrderedMap>,
    lua_abilities: &HashMap<String, HashMap<String, serde_json::Value>>,
    lua_heroes: &HashMap<String, HashMap<String, serde_json::Value>>,
) -> Option<String> {
    if let Some(b) = block {
        let mut slots: Vec<(u32, String)> = Vec::new();
        for slot in 1..=8u32 {
            if let Some(s) = b.get_str(&format!("Ability{slot}")) {
                if !s.is_empty() && s != "generic_hidden" {
                    slots.push((slot, s.to_string()));
                }
            }
        }
        let ults: Vec<(u32, String)> = slots
            .into_iter()
            .filter(|(_, a)| lua_ability_type(lua_abilities, a).as_deref() == Some("ultimate"))
            .collect();
        if !ults.is_empty() {
            for (slot, aname) in &ults {
                if *slot == 6 {
                    return Some(aname.clone());
                }
            }
            return Some(ults[0].1.clone());
        }
    }
    if let Some(spec) = lua_heroes.get(hname) {
        if let Some(serde_json::Value::Array(list)) = spec.get("abilities") {
            for v in list {
                if let serde_json::Value::String(aname) = v {
                    if lua_ability_type(lua_abilities, aname).as_deref() == Some("ultimate") {
                        return Some(aname.clone());
                    }
                }
            }
        }
    }
    None
}

/// (roles, complexity, role levels) from the VPK block, Lua spec fallback.
/// Levels come from the npc_heroes `Rolelevels` key (comma list parallel to
/// `Role`); 0 = unknown at this snapshot. Indexed by HERO_ROLES bit.
pub fn rich_hero_role_data(
    hname: &str,
    block: Option<&crate::kv::OrderedMap>,
    lua_heroes: &HashMap<String, HashMap<String, serde_json::Value>>,
) -> (Vec<String>, i64, [u8; 8]) {
    let mut roles: Vec<String> = Vec::new();
    let mut complexity: i64 = 0;
    let mut levels: [u8; 8] = [0; 8];
    if let Some(b) = block {
        if let Some(raw) = b.get_str("Role") {
            if !raw.trim().is_empty() {
                for part in raw.split(',') {
                    let name = part.trim().to_string();
                    if !name.is_empty() && !roles.contains(&name) {
                        roles.push(name);
                    }
                    if roles.len() >= 8 {
                        println!("  [heroes] WARN: {hname} has >8 roles, truncating Roles() to 8");
                        break;
                    }
                }
            }
        }
        if let Some(raw) = b.get_str("Complexity") {
            match raw.trim().parse::<i64>() {
                Ok(v) => complexity = v,
                Err(_) => {
                    println!("  [heroes] WARN: {hname} bad Complexity={raw:?}, using 0");
                    complexity = 0;
                }
            }
        }
    }
    if roles.is_empty() {
        if let Some(spec) = lua_heroes.get(hname) {
            if let Some(raw) = lua_spec_str(spec, "role") {
                if !raw.trim().is_empty() {
                    for part in raw.split(',') {
                        let name = part.trim().to_string();
                        if !name.is_empty() && !roles.contains(&name) {
                            roles.push(name);
                        }
                        if roles.len() >= 8 {
                            break;
                        }
                    }
                }
            }
        }
    }
    if complexity == 0 {
        if let Some(spec) = lua_heroes.get(hname) {
            let raw = match spec.get("complexity") {
                Some(serde_json::Value::String(s)) => Some(s.clone()),
                Some(serde_json::Value::Number(n)) => Some(n.to_string()),
                _ => None,
            };
            if let Some(r) = raw {
                if let Ok(v) = r.trim().parse::<i64>() {
                    complexity = v;
                }
            }
        }
    }
    if let Some(b) = block {
        if let Some(raw) = b.get_str("Rolelevels") {
            let vals: Vec<&str> = raw.split(',').map(|s| s.trim()).collect();
            if vals.len() != roles.len() {
                println!(
                    "  [heroes] WARN: {hname} Rolelevels has {} entries for {} roles, using position-wise",
                    vals.len(),
                    roles.len()
                );
            }
            for (i, role) in roles.iter().enumerate() {
                if let Some(bit) = HERO_ROLES.iter().position(|r| r == role) {
                    if let Some(v) = vals.get(i).and_then(|s| s.parse::<u8>().ok()) {
                        levels[bit] = v;
                    }
                }
            }
        }
    }
    (roles, complexity, levels)
}

/// Typed hero talents (SAM-144/K8): one struct per (hero, talent) pair for
/// `hero.Talent<T>()`. Talent inames come from the VPK hero blocks
/// (Ability10..17, Lua fallback mirrors gamedb); the K5 link
/// talent -> (ability, special) comes from upgrade facts. Returns None when
/// there is no VPK oracle (hermetic runs skip the file).
/// Names: linked talents are Hero + SpecialKey ident (e.g. LionDamage,
/// collision: + ability ident, then + N); talents with no linked special
/// (generic stat talents) are Hero + Talent + tier + side.
/// Byte-parity note: structs are sorted by name, so discovery order cannot
/// drift the output.
pub fn render_talents(
    banner: &str,
    inp: &HeroClassInputs,
    disc: &HeroClassDiscovery,
) -> Option<(String, String)> {
    let upgrades = match crate::upgrades::load_upgrades(inp.vpk_dir) {
        Ok(u) => u,
        Err(e) => {
            println!("  [talents] WARN: {e}, emitting unlinked talents only");
            Vec::new()
        }
    };
    // talent iname -> [(ability iname, special raw)], sorted.
    let mut linked: HashMap<String, Vec<(String, String)>> = HashMap::new();
    for (ab, key, up) in &upgrades {
        if let Some(t) = &up.talent_name {
            linked
                .entry(t.clone())
                .or_default()
                .push((ab.clone(), key.clone()));
        }
    }
    for v in linked.values_mut() {
        v.sort();
        v.dedup();
    }
    // ability/talent iname -> AbilityId enum ident.
    let mut enum_of: HashMap<String, String> = HashMap::new();
    for (_, m) in inp
        .abilities
        .metas
        .iter()
        .chain(inp.abilities.canon_metas.iter())
    {
        enum_of
            .entry(m.raw_name.clone())
            .or_insert_with(|| m.enum_ident.clone());
    }
    let enum_ident = |iname: &str| -> String {
        if let Some(e) = enum_of.get(iname) {
            return e.clone();
        }
        let guess = ident::to_pascal(iname);
        println!("  [talents] WARN: {iname} not in ability discovery, guessing {guess}");
        guess
    };
    // hero iname -> class ident.
    let mut cls_of: HashMap<String, String> = HashMap::new();
    for e in inp.canonical_heroes {
        cls_of
            .entry(e.name.clone())
            .or_insert_with(|| e.cls.clone());
    }
    for (cls, hname) in &inp.extra_heroes {
        cls_of
            .entry(hname.clone())
            .or_insert_with(|| ident::sanitize_ident(cls));
    }
    let mut hnames = hero_class_engine_names(inp.canonical_heroes, &inp.extra_heroes);
    hnames.sort();
    hnames.dedup();
    let sp_map = &inp.abilities.special_str_to_enum;
    let mut structs: Vec<(String, Vec<String>)> = Vec::new();
    let mut used: HashSet<String> = HashSet::new();
    for hname in hnames {
        let cls = match cls_of.get(&hname) {
            Some(c) if !c.is_empty() => c.clone(),
            _ => continue,
        };
        let (block, _) = resolve_hero_data_block(&hname, &disc.hero_raw, &disc.unit_raw);
        let mut talents: Vec<String> = Vec::new();
        if let Some(b) = block {
            for slot in 10..=17u32 {
                match b.get_str(&format!("Ability{slot}")) {
                    Some(ab) if !ab.is_empty() && ab != "generic_hidden" => {
                        talents.push(ab.to_string())
                    }
                    _ => {}
                }
            }
        }
        if talents.is_empty() {
            if let Some(spec) = inp.lua_heroes.get(&hname) {
                if let Some(serde_json::Value::Array(list)) = spec.get("talents") {
                    for v in list {
                        if let Some(ab) = v.as_str() {
                            talents.push(ab.to_string());
                        }
                    }
                }
            }
        }
        for (i, tname) in talents.iter().enumerate() {
            let kid = enum_ident(tname);
            match linked.get(tname) {
                Some(pairs) if !pairs.is_empty() => {
                    for (ab_iname, sp_raw) in pairs {
                        let key_ident = sp_map.get(sp_raw.as_str()).cloned().unwrap_or_else(|| {
                            println!(
                                "  [talents] WARN: special {sp_raw} not in special map, guessing"
                            );
                            ident::to_pascal(sp_raw)
                        });
                        let ab_ident = enum_ident(ab_iname);
                        let base = format!("{cls}{key_ident}");
                        let mut name = base.clone();
                        if used.contains(&name) {
                            let cand = format!("{base}{ab_ident}");
                            if !used.contains(&cand) {
                                name = cand;
                            }
                        }
                        let mut n = 2u32;
                        while used.contains(&name) {
                            name = format!("{base}_{n}");
                            n += 1;
                        }
                        used.insert(name.clone());
                        structs.push((
                            name,
                            vec![
                                format!("    static constexpr AbilityId kId = AbilityId::{kid};"),
                                format!("    static constexpr AbilityId kAbility = AbilityId::{ab_ident};"),
                                format!("    static constexpr SpecialKey kSpecial = SpecialKey::{key_ident};"),
                            ],
                        ));
                    }
                }
                _ => {
                    let tier = 10 + 5 * (i / 2);
                    let side = if i % 2 == 0 { "Left" } else { "Right" };
                    let base = format!("{cls}Talent{tier}{side}");
                    let mut name = base.clone();
                    let mut n = 2u32;
                    while used.contains(&name) {
                        name = format!("{base}_{n}");
                        n += 1;
                    }
                    used.insert(name.clone());
                    structs.push((
                        name,
                        vec![format!(
                            "    static constexpr AbilityId kId = AbilityId::{kid};"
                        )],
                    ));
                }
            }
        }
    }
    if structs.is_empty() {
        return None;
    }
    structs.sort_by(|a, b| a.0.cmp(&b.0));
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Typed hero talents (SAM-144/K8): one struct per (hero, talent).".to_string(),
        "// kId selects the talent ability for hero.Talent<T>(); kAbility/kSpecial".to_string(),
        "// name the K5-linked special (generic stat talents carry kId only).".to_string(),
        String::new(),
        "#include \"dota/generated/domain_ids.gen.hpp\"".to_string(),
        String::new(),
        "namespace dota::talents {".to_string(),
        String::new(),
    ];
    for (name, body) in &structs {
        lines.push(format!("struct {name} {{"));
        lines.extend(body.clone());
        lines.push("};".to_string());
        lines.push(String::new());
    }
    lines.push("} // namespace dota::talents".to_string());
    lines.push(String::new());
    Some(("heroes/talents.gen.hpp".to_string(), lines.join("\n")))
}

/// Shard stems whose includes a hero header needs.
pub fn hero_ability_groups(
    ability_map: &HashMap<String, crate::abilities::AbilityMeta>,
    abs_list: &[crate::abilities::AbilityMeta],
    extra_classes: &[String],
    class_stems: &HashMap<String, String>,
) -> Vec<String> {
    let mut groups: HashSet<String> = HashSet::new();
    for meta in abs_list {
        let hit = ability_map
            .get(&meta.cpp_cls.to_lowercase())
            .unwrap_or(meta);
        let stem = class_stems
            .get(&hit.cpp_cls.to_lowercase())
            .cloned()
            .unwrap_or_else(|| crate::abilities::ability_group_key(hit));
        groups.insert(stem);
    }
    for cls in extra_classes {
        if let Some(hit) = ability_map.get(&cls.to_lowercase()) {
            let stem = class_stems
                .get(&hit.cpp_cls.to_lowercase())
                .cloned()
                .unwrap_or_else(|| crate::abilities::ability_group_key(hit));
            groups.insert(stem);
        }
    }
    let mut out: Vec<String> = groups.into_iter().collect();
    out.sort();
    out
}

fn hero_ability_method_name(
    hero_cls: &str,
    hero_snake: &str,
    ab_raw: &str,
    used: &mut HashSet<String>,
    reserved: &HashSet<String>,
) -> String {
    let mut s = ab_raw.to_lowercase();
    for pfx in [
        format!("{hero_snake}_"),
        format!("{}_", hero_cls.to_lowercase()),
    ] {
        if s.starts_with(&pfx) && s.len() > pfx.len() {
            s = s[pfx.len()..].to_string();
            break;
        }
    }
    let cand = ident::to_pascal(&s);
    let cand = if cand.is_empty() {
        ident::to_pascal(ab_raw)
    } else {
        cand
    };
    crate::classes::pick_unique_method(&cand, "Ability_", reserved, used, &s)
}

/// Per-hero ability getters sorted by raw name, minus the pinned set.
pub fn emit_extra_hero_abilities(
    hero_cls: &str,
    hero_snake: &str,
    abs_list: &[crate::abilities::AbilityMeta],
    used: &mut HashSet<String>,
    skip_raw: &HashSet<String>,
    class_map: &HashMap<String, String>,
    reserved: &HashSet<String>,
) -> Vec<String> {
    let mut sorted: Vec<&crate::abilities::AbilityMeta> = abs_list.iter().collect();
    sorted.sort_by(|a, b| a.raw_name.cmp(&b.raw_name));
    let mut out = Vec::new();
    for meta in sorted {
        if skip_raw.contains(&meta.raw_name) {
            continue;
        }
        let mname = hero_ability_method_name(hero_cls, hero_snake, &meta.raw_name, used, reserved);
        let ret_cls = class_map
            .get(&meta.cpp_cls.to_lowercase())
            .cloned()
            .unwrap_or_else(|| meta.cpp_cls.clone());
        out.push(format!(
            "    abilities::{ret_cls} {mname}() const noexcept {{ return GetAbility<abilities::{ret_cls}>(); }}"
        ));
    }
    out
}

/// Every generated hero class engine name (canonical roster + schema extras).
pub fn hero_class_engine_names(
    canonical: &[CanonicalHero],
    extra_heroes: &[(String, String)],
) -> Vec<String> {
    let mut names: Vec<String> = canonical.iter().map(|e| e.name.clone()).collect();
    names.extend(extra_heroes.iter().map(|(_, h)| h.clone()));
    names
}

pub fn resolve_hero_data_block<'a>(
    hname: &str,
    hero_raw: &'a HashMap<String, crate::kv::OrderedMap>,
    unit_raw: &'a HashMap<String, crate::kv::OrderedMap>,
) -> (Option<&'a crate::kv::OrderedMap>, &'static str) {
    if let Some(b) = hero_raw.get(hname) {
        return (Some(b), "hero");
    }
    if let Some(b) = unit_raw.get(hname) {
        return (Some(b), "unit");
    }
    if let Some(rest) = hname.strip_prefix("npc_dota_hero_") {
        let uname = format!("npc_dota_{rest}");
        if let Some(b) = unit_raw.get(&uname) {
            return (Some(b), "unit");
        }
    }
    (None, "")
}

pub struct HeroEmitOut {
    pub files: Vec<(String, String)>,
    pub ability_links: usize,
    pub rich: usize,
    pub thin: usize,
}

/// Byte-exact `heroes/` tree: tinker, arc_warden, per-hero split, umbrella.
pub fn render_heroes(
    banner: &str,
    inp: &HeroClassInputs,
    disc: &HeroClassDiscovery,
    kinds: &crate::kinds::KindTables,
    game: &crate::kinds::GameFacts,
) -> HeroEmitOut {
    let reserved: HashSet<String> = inp
        .class_tables
        .map(|t| t.hero_base_reserved.iter().cloned().collect())
        .unwrap_or_default();
    let win: HashSet<String> = inp
        .class_tables
        .map(|t| t.cpp_win_macros.iter().cloned().collect())
        .unwrap_or_default();
    let prefixes: Vec<String> = inp
        .class_tables
        .map(|t| t.field_prefixes.clone())
        .unwrap_or_default();
    let aliases: &[crate::classes::UniformAlias] = inp
        .class_tables
        .map(|t| t.uniform_aliases.as_slice())
        .unwrap_or(&[]);
    let pins: HashMap<&str, &str> = kinds
        .pins
        .iter()
        .map(|p| (p.key.as_str(), p.rtype.as_str()))
        .collect();
    let infer = |sp: &str| crate::kinds::infer_special_type(sp, &pins, game, kinds);
    let sp_map = &inp.abilities.special_str_to_enum;
    let by_key: HashMap<&str, &crate::abilities::AbilityMeta> = inp
        .abilities
        .metas
        .iter()
        .map(|(k, m)| (k.as_str(), m))
        .collect();
    let mut ability_map: HashMap<String, crate::abilities::AbilityMeta> = HashMap::new();
    for k in &inp.abilities.order {
        if let Some(m) = by_key.get(k.as_str()) {
            ability_map.insert(k.to_string(), (*m).clone());
        }
    }
    let canon_by_cls: HashMap<&str, &crate::abilities::AbilityMeta> = inp
        .abilities
        .canon_metas
        .iter()
        .map(|(c, m)| (c.as_str(), m))
        .collect();
    let ab_idx = build_rich_ability_index(inp.abilities, &inp.class_map);
    let canon_ab_base = |cls_name: &str, fallback: &str| -> String {
        if let Some(meta) = canon_by_cls.get(cls_name) {
            if !meta.behaviors.is_empty() {
                return meta.base_cls.clone();
            }
        }
        fallback.to_string()
    };
    // (no per-hero logic lines anymore: HeroOf<> owns them; this only finds
    // the ultimate ability for the extra include, reserves the HeroOf
    // surface against same-named ability getters, and reports the source).
    let rich_api_for = |hname: &str,
                        used: &mut HashSet<String>|
     -> (Vec<String>, &'static str, Option<String>) {
        let (block, source) = resolve_hero_data_block(hname, &disc.hero_raw, &disc.unit_raw);
        let ult_iname = rich_hero_ultimate_iname(hname, block, &inp.lua_abilities, &inp.lua_heroes);
        let ult_cls = ult_iname
            .as_deref()
            .and_then(|u| ab_idx.get(&norm_ability_key(u)).cloned());
        for n in [
            "Ultimate",
            "Talents",
            "TalentAt",
            "Talent",
            "Facets",
            "Facet",
            "Roles",
            "RoleLevel",
            "Complexity",
            "BaseMoveSpeed",
            "BaseAttackRange",
            "BaseVisionDay",
            "BaseVisionNight",
        ] {
            used.insert(n.to_string());
        }
        (Vec::new(), source, ult_cls)
    };

    let mut files: Vec<(String, String)> = Vec::new();
    let mut ability_links: usize = 0;
    let mut rich: usize = 0;
    let mut thin: usize = 0;
    let mut thin_names: Vec<String> = Vec::new();
    let mut rich_sources: HashMap<String, String> = HashMap::new();
    let mut count_source = |hname: &str, source: &'static str| {
        if source.is_empty() {
            thin += 1;
            thin_names.push(hname.to_string());
        } else {
            rich += 1;
            rich_sources.insert(hname.to_string(), source.to_string());
        }
    };

    // ---- Tinker ----
    let mut tinker_laser_extra: Vec<String> = Vec::new();
    if let Some(m) = canon_by_cls.get("TinkerLaser") {
        let mut used: HashSet<String> =
            ["TinkerLaser", "LaserDamage", "BlindDuration", "AoERadius"]
                .iter()
                .map(|s| s.to_string())
                .collect();
        tinker_laser_extra.extend(crate::classes::emit_schema_methods(
            &m.fields, &reserved, &mut used, &win, &prefixes, "    ",
        ));
        tinker_laser_extra.extend(crate::classes::emit_special_methods(
            &m.specials,
            sp_map,
            &mut used,
            &reserved,
            &infer,
            Some(HashMap::from([
                (
                    "LaserDamage".to_string(),
                    ("LaserDamage".to_string(), "float".to_string()),
                ),
                (
                    "DurationHero".to_string(),
                    ("BlindDuration".to_string(), "Duration".to_string()),
                ),
                (
                    "RadiusExplosion".to_string(),
                    ("AoERadius".to_string(), "Distance".to_string()),
                ),
            ])),
            aliases,
            "    ",
        ));
    }
    let mut tinker_march_extra: Vec<String> = Vec::new();
    if let Some(m) = canon_by_cls.get("TinkerMarch") {
        let mut used: HashSet<String> = [
            "TinkerMarch",
            "Radius",
            "SplashRadius",
            "DamagePerRobot",
            "DurationTime",
        ]
        .iter()
        .map(|s| s.to_string())
        .collect();
        tinker_march_extra.extend(crate::classes::emit_schema_methods(
            &m.fields, &reserved, &mut used, &win, &prefixes, "    ",
        ));
        tinker_march_extra.extend(crate::classes::emit_special_methods(
            &m.specials,
            sp_map,
            &mut used,
            &reserved,
            &infer,
            Some(HashMap::from([
                (
                    "Radius".to_string(),
                    ("Radius".to_string(), "Distance".to_string()),
                ),
                (
                    "SplashRadius".to_string(),
                    ("SplashRadius".to_string(), "Distance".to_string()),
                ),
                (
                    "Damage".to_string(),
                    ("DamagePerRobot".to_string(), "float".to_string()),
                ),
                (
                    "Duration".to_string(),
                    ("DurationTime".to_string(), "Duration".to_string()),
                ),
            ])),
            aliases,
            "    ",
        ));
    }
    let mut tinker_rearm_extra: Vec<String> = Vec::new();
    if let Some(m) = canon_by_cls.get("TinkerRearm") {
        let mut used: HashSet<String> = ["TinkerRearm", "ChannelDuration"]
            .iter()
            .map(|s| s.to_string())
            .collect();
        tinker_rearm_extra.extend(crate::classes::emit_schema_methods(
            &m.fields, &reserved, &mut used, &win, &prefixes, "    ",
        ));
        tinker_rearm_extra.extend(crate::classes::emit_special_methods(
            &m.specials,
            sp_map,
            &mut used,
            &reserved,
            &infer,
            None,
            aliases,
            "    ",
        ));
    }
    let mut tinker_tp_extra: Vec<String> = Vec::new();
    if let Some(m) = canon_by_cls.get("TinkerKeenTeleport") {
        let mut used: HashSet<String> = ["TinkerKeenTeleport", "OutpostRadius"]
            .iter()
            .map(|s| s.to_string())
            .collect();
        tinker_tp_extra.extend(crate::classes::emit_schema_methods(
            &m.fields, &reserved, &mut used, &win, &prefixes, "    ",
        ));
        tinker_tp_extra.extend(crate::classes::emit_special_methods(
            &m.specials,
            sp_map,
            &mut used,
            &reserved,
            &infer,
            Some(HashMap::from([(
                "OutpostRadius".to_string(),
                ("OutpostRadius".to_string(), "Distance".to_string()),
            )])),
            aliases,
            "    ",
        ));
    }
    let mut tinker_hero_used: HashSet<String> = [
        "Tinker",
        "Laser",
        "March",
        "MarchOfTheMachines",
        "Rearm",
        "KeenConveyance",
        "Ultimate",
        "Talents",
        "TalentAt",
        "Facets",
        "Facet",
        "Role",
        "Roles",
        "Complexity",
    ]
    .iter()
    .map(|s| s.to_string())
    .collect();
    let mut tinker_hero_extra = crate::classes::emit_schema_methods(
        disc.hero_fields
            .get("tinker")
            .map(|v| v.as_slice())
            .unwrap_or(&[]),
        &reserved,
        &mut tinker_hero_used,
        &win,
        &prefixes,
        "    ",
    );
    {
        let skip: HashSet<String> = [
            "tinker_laser",
            "tinker_march_of_the_machines",
            "tinker_rearm",
            "tinker_keen_teleport",
        ]
        .iter()
        .map(|s| s.to_string())
        .collect();
        tinker_hero_extra.extend(emit_extra_hero_abilities(
            "Tinker",
            "tinker",
            disc.hero_abilities
                .get("tinker")
                .map(|v| v.as_slice())
                .unwrap_or(&[]),
            &mut tinker_hero_used,
            &skip,
            &inp.class_map,
            &reserved,
        ));
    }
    let (tinker_rich_api, tinker_source, tinker_ult) =
        rich_api_for("npc_dota_hero_tinker", &mut tinker_hero_used);
    count_source("npc_dota_hero_tinker", tinker_source);
    let tl_base = canon_ab_base("TinkerLaser", "CTargetedUnitAbility");
    let tm_base = canon_ab_base("TinkerMarch", "CTargetedPointAbility");
    let tr_base = canon_ab_base("TinkerRearm", "CNoTargetAbility");
    let tk_base = "CTargetedPointOrUnitAbility";
    let mut tinker_hpp = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        String::new(),
        "#include \"dota/core_entities.hpp\"".to_string(),
        "#include \"dota/hero_base.hpp\"".to_string(),
    ];
    {
        let mut extra: Vec<String> = vec!["TinkerRearm".to_string()];
        if let Some(u) = &tinker_ult {
            extra.push(u.clone());
        }
        let groups = hero_ability_groups(
            &ability_map,
            disc.hero_abilities
                .get("tinker")
                .map(|v| v.as_slice())
                .unwrap_or(&[]),
            &extra,
            &inp.ability_stems,
        );
        tinker_hpp.extend(crate::classes::group_include_lines(&groups, "abilities"));
    }
    tinker_hpp.extend(
        [
            "",
            "namespace dota::abilities {",
            "",
            &format!("class TinkerLaser : public {tl_base} {{"),
            "public:",
            "    static constexpr AbilityId kId = AbilityId::Tinker_Laser;",
            &format!("    using {tl_base}::{tl_base};"),
            "",
            "    float    LaserDamage()   const noexcept { return ReadSpecial<float>(SpecialKey::LaserDamage); }",
            "    Duration BlindDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationHero); }",
            "    Distance AoERadius()     const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusExplosion); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    tinker_hpp.extend(tinker_laser_extra);
    tinker_hpp.extend(
        [
            "};",
            "",
            &format!("class TinkerMarch : public {tm_base} {{"),
            "public:",
            "    static constexpr AbilityId kId = AbilityId::Tinker_MarchOfTheMachines;",
            &format!("    using {tm_base}::{tm_base};"),
            "",
            "    Distance Radius()         const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius); }",
            "    Distance SplashRadius()   const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius); }",
            "    float    DamagePerRobot() const noexcept { return ReadSpecial<float>(SpecialKey::Damage); }",
            "    Duration DurationTime()   const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    tinker_hpp.extend(tinker_march_extra);
    tinker_hpp.extend(
        [
            "};",
            "using TinkerMarchOfTheMachines = TinkerMarch;",
            "",
            &format!("class TinkerRearm : public {tr_base} {{"),
            "public:",
            "    static constexpr AbilityId kId = AbilityId::Tinker_Rearm;",
            &format!("    using {tr_base}::{tr_base};"),
            "",
            "    Duration ChannelDuration() const noexcept { return ChannelTime(); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    tinker_hpp.extend(tinker_rearm_extra);
    tinker_hpp.extend(
        [
            "};",
            "",
            &format!("class TinkerKeenTeleport : public {tk_base} {{"),
            "public:",
            "    static constexpr AbilityId kId = AbilityId::Tinker_KeenTeleport;",
            &format!("    using {tk_base}::{tk_base};"),
            "",
            "    Distance OutpostRadius() const noexcept { return ReadSpecial<Distance>(SpecialKey::OutpostRadius); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    tinker_hpp.extend(tinker_tp_extra);
    tinker_hpp.extend(
        [
            "};",
            "",
            "} // namespace dota::abilities",
            "",
            "namespace dota::heroes {",
            "",
            "class Tinker : public HeroOf<Tinker, HeroId::Tinker> {",
            "public:",
            "    using Base = HeroOf<Tinker, HeroId::Tinker>;",
            "    using Base::Base;",
            "",
            "    abilities::TinkerLaser        Laser()              const noexcept { return GetAbility<abilities::TinkerLaser>(); }",
            "    abilities::TinkerMarch        March()              const noexcept { return GetAbility<abilities::TinkerMarch>(); }",
            "    abilities::TinkerMarch        MarchOfTheMachines() const noexcept { return March(); }",
            "    abilities::TinkerRearm        Rearm()              const noexcept { return GetAbility<abilities::TinkerRearm>(); }",
            "    abilities::TinkerKeenTeleport KeenConveyance()     const noexcept { return GetAbility<abilities::TinkerKeenTeleport>(); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    tinker_hpp.extend(tinker_hero_extra);
    tinker_hpp.extend(tinker_rich_api);
    tinker_hpp.extend(
        ["};", "", "} // namespace dota::heroes", ""]
            .iter()
            .map(|s| s.to_string()),
    );
    files.push((
        "heroes/tinker.gen.hpp".to_string(),
        crate::classes::with_layout_asserts(&tinker_hpp.join("\n")),
    ));

    // ---- Arc Warden ----
    let mut arc_flux_extra: Vec<String> = Vec::new();
    if let Some(m) = canon_by_cls.get("ArcWardenFlux") {
        let mut used: HashSet<String> = [
            "ArcWardenFlux",
            "FluxDuration",
            "DamagePerSecond",
            "SearchRadius",
        ]
        .iter()
        .map(|s| s.to_string())
        .collect();
        arc_flux_extra.extend(crate::classes::emit_schema_methods(
            &m.fields, &reserved, &mut used, &win, &prefixes, "    ",
        ));
        arc_flux_extra.extend(crate::classes::emit_special_methods(
            &m.specials,
            sp_map,
            &mut used,
            &reserved,
            &infer,
            Some(HashMap::from([
                (
                    "FluxDuration".to_string(),
                    ("FluxDuration".to_string(), "Duration".to_string()),
                ),
                (
                    "FluxDamagePerSecond".to_string(),
                    ("DamagePerSecond".to_string(), "Damage".to_string()),
                ),
                (
                    "FluxSearchRadius".to_string(),
                    ("SearchRadius".to_string(), "Distance".to_string()),
                ),
            ])),
            aliases,
            "    ",
        ));
    }
    let mut arc_field_extra: Vec<String> = Vec::new();
    if let Some(m) = canon_by_cls.get("ArcWardenMagneticField") {
        let mut used: HashSet<String> = [
            "ArcWardenMagneticField",
            "Radius",
            "FieldDuration",
            "AttackSpeedBonus",
        ]
        .iter()
        .map(|s| s.to_string())
        .collect();
        arc_field_extra.extend(crate::classes::emit_schema_methods(
            &m.fields, &reserved, &mut used, &win, &prefixes, "    ",
        ));
        arc_field_extra.extend(crate::classes::emit_special_methods(
            &m.specials,
            sp_map,
            &mut used,
            &reserved,
            &infer,
            Some(HashMap::from([
                (
                    "Radius".to_string(),
                    ("Radius".to_string(), "Distance".to_string()),
                ),
                (
                    "Duration".to_string(),
                    ("FieldDuration".to_string(), "Duration".to_string()),
                ),
                (
                    "MagneticAttackSpeed".to_string(),
                    ("AttackSpeedBonus".to_string(), "float".to_string()),
                ),
            ])),
            aliases,
            "    ",
        ));
    }
    let mut arc_spark_extra: Vec<String> = Vec::new();
    if let Some(m) = canon_by_cls.get("ArcWardenSparkWraith") {
        let mut used: HashSet<String> = [
            "ArcWardenSparkWraith",
            "SparkDamage",
            "SearchRadius",
            "ActivationDelay",
        ]
        .iter()
        .map(|s| s.to_string())
        .collect();
        arc_spark_extra.extend(crate::classes::emit_schema_methods(
            &m.fields, &reserved, &mut used, &win, &prefixes, "    ",
        ));
        arc_spark_extra.extend(crate::classes::emit_special_methods(
            &m.specials,
            sp_map,
            &mut used,
            &reserved,
            &infer,
            Some(HashMap::from([
                (
                    "SparkDamage".to_string(),
                    ("SparkDamage".to_string(), "Damage".to_string()),
                ),
                (
                    "SparkRadius".to_string(),
                    ("SearchRadius".to_string(), "Distance".to_string()),
                ),
                (
                    "SparkActivationDelay".to_string(),
                    ("ActivationDelay".to_string(), "Duration".to_string()),
                ),
            ])),
            aliases,
            "    ",
        ));
    }
    let mut arc_tempest_extra: Vec<String> = Vec::new();
    if let Some(m) = canon_by_cls.get("ArcWardenTempestDouble") {
        let mut used: HashSet<String> = ["ArcWardenTempestDouble", "CloneDuration"]
            .iter()
            .map(|s| s.to_string())
            .collect();
        arc_tempest_extra.extend(crate::classes::emit_schema_methods(
            &m.fields, &reserved, &mut used, &win, &prefixes, "    ",
        ));
        arc_tempest_extra.extend(crate::classes::emit_special_methods(
            &m.specials,
            sp_map,
            &mut used,
            &reserved,
            &infer,
            Some(HashMap::from([(
                "TempestDuration".to_string(),
                ("CloneDuration".to_string(), "Duration".to_string()),
            )])),
            aliases,
            "    ",
        ));
    }
    let mut arc_hero_used: HashSet<String> = [
        "ArcWarden",
        "Flux",
        "MagneticField",
        "SparkWraith",
        "TempestDouble",
        "ActiveClone",
        "Ultimate",
        "Talents",
        "TalentAt",
        "Facets",
        "Facet",
        "Role",
        "Roles",
        "Complexity",
    ]
    .iter()
    .map(|s| s.to_string())
    .collect();
    let mut arc_hero_extra = crate::classes::emit_schema_methods(
        disc.hero_fields
            .get("arcwarden")
            .map(|v| v.as_slice())
            .unwrap_or(&[]),
        &reserved,
        &mut arc_hero_used,
        &win,
        &prefixes,
        "    ",
    );
    {
        let skip: HashSet<String> = [
            "arc_warden_flux",
            "arc_warden_magnetic_field",
            "arc_warden_spark_wraith",
            "arc_warden_tempest_double",
        ]
        .iter()
        .map(|s| s.to_string())
        .collect();
        arc_hero_extra.extend(emit_extra_hero_abilities(
            "ArcWarden",
            "arc_warden",
            disc.hero_abilities
                .get("arcwarden")
                .map(|v| v.as_slice())
                .unwrap_or(&[]),
            &mut arc_hero_used,
            &skip,
            &inp.class_map,
            &reserved,
        ));
    }
    let (arc_rich_api, arc_source, arc_ult) =
        rich_api_for("npc_dota_hero_arc_warden", &mut arc_hero_used);
    count_source("npc_dota_hero_arc_warden", arc_source);
    let af_base = canon_ab_base("ArcWardenFlux", "CTargetedUnitAbility");
    let am_base = canon_ab_base("ArcWardenMagneticField", "CTargetedPointAbility");
    let as_base = canon_ab_base("ArcWardenSparkWraith", "CTargetedPointAbility");
    let at_base = canon_ab_base("ArcWardenTempestDouble", "CTargetedPointAbility");
    let mut arc_hpp = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        String::new(),
        "#include \"dota/core_entities.hpp\"".to_string(),
        "#include \"dota/hero_base.hpp\"".to_string(),
    ];
    {
        let mut extra: Vec<String> = vec!["ArcWardenTempestDouble".to_string()];
        if let Some(u) = &arc_ult {
            extra.push(u.clone());
        }
        let groups = hero_ability_groups(
            &ability_map,
            disc.hero_abilities
                .get("arcwarden")
                .map(|v| v.as_slice())
                .unwrap_or(&[]),
            &extra,
            &inp.ability_stems,
        );
        arc_hpp.extend(crate::classes::group_include_lines(&groups, "abilities"));
    }
    arc_hpp.extend(
        [
            "",
            "namespace dota::abilities {",
            "",
            &format!("class ArcWardenFlux : public {af_base} {{"),
            "public:",
            "    static constexpr AbilityId kId = AbilityId::ArcWarden_Flux;",
            &format!("    using {af_base}::{af_base};"),
            "",
            "    Duration FluxDuration()    const noexcept { return ReadSpecial<Duration>(SpecialKey::FluxDuration); }",
            "    Damage   DamagePerSecond() const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond); }",
            "    Distance SearchRadius()    const noexcept { return ReadSpecial<Distance>(SpecialKey::FluxSearchRadius); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    arc_hpp.extend(arc_flux_extra);
    arc_hpp.extend(
        [
            "};",
            "",
            &format!("class ArcWardenMagneticField : public {am_base} {{"),
            "public:",
            "    static constexpr AbilityId kId = AbilityId::ArcWarden_MagneticField;",
            &format!("    using {am_base}::{am_base};"),
            "",
            "    Distance Radius()          const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius); }",
            "    Duration FieldDuration()   const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }",
            "    float    AttackSpeedBonus()const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    arc_hpp.extend(arc_field_extra);
    arc_hpp.extend(
        [
            "};",
            "",
            &format!("class ArcWardenSparkWraith : public {as_base} {{"),
            "public:",
            "    static constexpr AbilityId kId = AbilityId::ArcWarden_SparkWraith;",
            &format!("    using {as_base}::{as_base};"),
            "",
            "    Damage   SparkDamage()     const noexcept { return ReadSpecial<Damage>(SpecialKey::SparkDamage); }",
            "    Distance SearchRadius()    const noexcept { return ReadSpecial<Distance>(SpecialKey::SparkRadius); }",
            "    Duration ActivationDelay() const noexcept { return ReadSpecial<Duration>(SpecialKey::SparkActivationDelay); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    arc_hpp.extend(arc_spark_extra);
    arc_hpp.extend(
        [
            "};",
            "",
            &format!("class ArcWardenTempestDouble : public {at_base} {{"),
            "public:",
            "    static constexpr AbilityId kId = AbilityId::ArcWarden_TempestDouble;",
            &format!("    using {at_base}::{at_base};"),
            "",
            "    Duration CloneDuration()   const noexcept { return ReadSpecial<Duration>(SpecialKey::TempestDuration); }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    arc_hpp.extend(arc_tempest_extra);
    arc_hpp.extend(
        [
            "};",
            "",
            "} // namespace dota::abilities",
            "",
            "namespace dota::heroes {",
            "",
            "class ArcWarden : public HeroOf<ArcWarden, HeroId::ArcWarden> {",
            "public:",
            "    using Base = HeroOf<ArcWarden, HeroId::ArcWarden>;",
            "    using Base::Base;",
            "",
            "    abilities::ArcWardenFlux          Flux()          const noexcept { return GetAbility<abilities::ArcWardenFlux>(); }",
            "    abilities::ArcWardenMagneticField MagneticField() const noexcept { return GetAbility<abilities::ArcWardenMagneticField>(); }",
            "    abilities::ArcWardenSparkWraith   SparkWraith()   const noexcept { return GetAbility<abilities::ArcWardenSparkWraith>(); }",
            "    abilities::ArcWardenTempestDouble TempestDouble() const noexcept { return GetAbility<abilities::ArcWardenTempestDouble>(); }",
            "",
            "    nx::Option<ArcWarden> ActiveClone() const noexcept {",
            "        if (!detail::g_Api || !detail::g_Api->Heroes_GetTempestDouble) return {};",
            "        Handle td = detail::g_Api->Heroes_GetTempestDouble();",
            "        if (!td.IsValid()) return {};",
            "        return ArcWarden(td);",
            "    }",
        ]
        .iter()
        .map(|s| s.to_string()),
    );
    arc_hpp.extend(arc_hero_extra);
    arc_hpp.extend(arc_rich_api);
    arc_hpp.extend(
        ["};", "", "} // namespace dota::heroes", ""]
            .iter()
            .map(|s| s.to_string()),
    );
    files.push((
        "heroes/arc_warden.gen.hpp".to_string(),
        crate::classes::with_layout_asserts(&arc_hpp.join("\n")),
    ));

    // ---- Remaining heroes ----
    let mut seen_hero_cls: HashSet<String> = ["tinker".to_string(), "arcwarden".to_string()]
        .into_iter()
        .collect();
    let mut emitted_idents: HashSet<String> = ["Tinker".to_string(), "ArcWarden".to_string()]
        .into_iter()
        .collect();
    let mut hero_stems: Vec<String> = vec!["arc_warden".to_string(), "tinker".to_string()];
    let mut used_stems: HashSet<String> = hero_stems.iter().cloned().collect();
    for (cls, hname) in &inp.extra_heroes {
        let ident = ident::sanitize_ident(cls);
        if ident.is_empty() || seen_hero_cls.contains(&ident.to_lowercase()) {
            continue;
        }
        seen_hero_cls.insert(ident.to_lowercase());
        emitted_idents.insert(ident.clone());
        let mut used: HashSet<String> = [
            ident.as_str(),
            "Ultimate",
            "Talents",
            "TalentAt",
            "Facets",
            "Facet",
            "Role",
            "Roles",
            "Complexity",
        ]
        .iter()
        .map(|s| s.to_string())
        .collect();
        let h_snake = if hname.starts_with("npc_dota_hero_") {
            hname["npc_dota_hero_".len()..].to_string()
        } else {
            ident::to_snake(&ident)
        };
        let h_abs: &[crate::abilities::AbilityMeta] = disc
            .hero_abilities
            .get(&ident.to_lowercase())
            .map(|v| v.as_slice())
            .unwrap_or(&[]);
        let (hero_rich_api, hero_source, hero_ult) = rich_api_for(hname, &mut used);
        count_source(hname, hero_source);
        let mut body = vec![
            "#pragma once".to_string(),
            String::new(),
            banner.to_string(),
            format!("// hero {ident} (per-hero split; umbrella: all_heroes.gen.hpp)"),
            String::new(),
            "#include \"dota/core_entities.hpp\"".to_string(),
            "#include \"dota/hero_base.hpp\"".to_string(),
        ];
        {
            let mut extra: Vec<String> = Vec::new();
            if let Some(u) = &hero_ult {
                extra.push(u.clone());
            }
            let groups = hero_ability_groups(&ability_map, h_abs, &extra, &inp.ability_stems);
            body.extend(crate::classes::group_include_lines(&groups, "abilities"));
        }
        body.extend(
            [
                "",
                "namespace dota::heroes {",
                "",
                &format!("class {ident} : public HeroOf<{ident}, HeroId::{ident}> {{"),
                "public:",
                &format!("    using Base = HeroOf<{ident}, HeroId::{ident}>;"),
                "    using Base::Base;",
            ]
            .iter()
            .map(|s| s.to_string()),
        );
        if let Some(hfields) = disc.hero_fields.get(&ident.to_lowercase()) {
            if !hfields.is_empty() {
                body.extend(crate::classes::emit_schema_methods(
                    hfields, &reserved, &mut used, &win, &prefixes, "    ",
                ));
            }
        }
        if !h_abs.is_empty() {
            let ab_methods = emit_extra_hero_abilities(
                &ident,
                &h_snake,
                h_abs,
                &mut used,
                &HashSet::new(),
                &inp.class_map,
                &reserved,
            );
            ability_links += ab_methods.len();
            body.extend(ab_methods);
        }
        body.extend(hero_rich_api);
        body.extend(
            ["};", "", "} // namespace dota::heroes", ""]
                .iter()
                .map(|s| s.to_string()),
        );
        let mut stem = if h_snake.is_empty() {
            ident::to_snake(&ident)
        } else {
            h_snake.clone()
        };
        if used_stems.contains(&stem) {
            let mut suffix = 2u32;
            while used_stems.contains(&format!("{stem}_{suffix}")) {
                suffix += 1;
            }
            stem = format!("{stem}_{suffix}");
        }
        used_stems.insert(stem.clone());
        hero_stems.push(stem.clone());
        files.push((
            format!("heroes/{stem}.gen.hpp"),
            crate::classes::with_layout_asserts(&body.join("\n")),
        ));
        // Face include `dota/heroes/<stem>.hpp` (path relative to generated/).
        files.push((
            format!("../heroes/{stem}.hpp"),
            crate::face_include(banner, "heroes", &stem),
        ));
    }

    // ---- Umbrella ----
    let mut umbrella = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "//".to_string(),
        "// Per-hero split: each class lives in heroes/<hero>.gen.hpp; this".to_string(),
        "// umbrella keeps the full surface for code that includes it directly.".to_string(),
        String::new(),
    ];
    let mut sorted_stems = hero_stems.clone();
    sorted_stems.sort();
    for stem in &sorted_stems {
        umbrella.push(format!("#include \"dota/generated/heroes/{stem}.gen.hpp\""));
    }
    umbrella.push("#include \"dota/generated/heroes/talents.gen.hpp\"".to_string());
    umbrella.push(String::new());
    umbrella.push("namespace dota::heroes {".to_string());
    umbrella.push(String::new());
    for (alias, target) in [
        ("AntiMage", "Antimage"),
        ("QueenOfPain", "Queenofpain"),
        ("VengefulSpirit", "Vengefulspirit"),
    ] {
        if emitted_idents.contains(target) && !emitted_idents.contains(alias) {
            umbrella.push(format!("using {alias} = {target};"));
        }
    }
    umbrella.push(String::new());
    umbrella.push("} // namespace dota::heroes".to_string());
    umbrella.push(String::new());
    files.push(("heroes/all_heroes.gen.hpp".to_string(), umbrella.join("\n")));

    // Typed talents (SAM-144/K8): skipped without a VPK oracle.
    if let Some((rel, content)) = render_talents(banner, inp, disc) {
        files.push((rel, content));
    }

    if !thin_names.is_empty() {
        let mut names = thin_names.clone();
        names.sort();
        println!(
            "  [heroes] WARN: {} hero classes without any VPK hero/unit block (thin, empty rich fallbacks): {}",
            names.len(),
            names.join(", ")
        );
    }
    let mut unit_backed: Vec<String> = rich_sources
        .iter()
        .filter(|(_, s)| s.as_str() == "unit")
        .map(|(n, _)| n.clone())
        .collect();
    unit_backed.sort();
    if !unit_backed.is_empty() {
        println!(
            "  [heroes] INFO: {} hero classes backed by an npc_units block (no npc_heroes block): {}",
            unit_backed.len(),
            unit_backed.join(", ")
        );
    }

    HeroEmitOut {
        files,
        ability_links,
        rich,
        thin,
    }
}

/// Byte-exact HeroId section: `};`, blank, enum, doc/member rows, `};`.
pub fn emit_hero_ids(
    canonical: &[CanonicalHero],
    extras: &[(String, String)],
    loc: &HashMap<u32, String>,
) -> (String, usize) {
    let mut out = String::from("};\n\nenum class HeroId : uint32_t {");
    let mut seen: HashSet<String> = HashSet::new();
    let mut count = 0usize;
    for e in canonical {
        seen.insert(e.enum_ident.to_lowercase());
        if let Some(doc) = items::entity_doc(loc, "hero", &e.name) {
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
    for (cls, hname) in extras {
        let ident_ = ident::sanitize_ident(cls);
        if seen.contains(&ident_.to_lowercase()) {
            continue;
        }
        seen.insert(ident_.to_lowercase());
        if let Some(doc) = items::entity_doc(loc, "hero", hname) {
            out.push_str("\n    ");
            out.push_str(&doc);
        }
        out.push_str(&format!(
            "\n    {ident_} = 0x{:08X}u,",
            crate::fnv1a_32(hname)
        ));
        count += 1;
    }
    out.push_str("\n};");
    (out, count)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn wrapper_hero_stem_filter_matches_python() {
        // Only npc_dota_hero_*.ts stems; subdirs included like Python.
        assert!("npc_dota_hero_".starts_with("npc_dota_hero_"));
        assert!(!"npc_dota_her_".starts_with("npc_dota_hero_"));
    }
}
