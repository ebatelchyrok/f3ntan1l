//! Game database port: `write_game_database_header`.
//!
//! Reads the emitted `domain_ids.gen.hpp` hash maps (like production reads
//! the just-written file), the full Lua game DB and the VPK-backed hero
//! blocks, and renders the data-driven `game_database.gen.hpp`.

use std::collections::{HashMap, HashSet};

#[derive(Debug, serde::Deserialize)]
pub struct PopperPriority {
    pub name: String,
    pub prio: i64,
}

#[derive(Debug, serde::Deserialize)]
#[serde(rename_all = "camelCase")]
pub struct GameTables {
    pub linkens_popper_excluded: Vec<String>,
    pub linkens_popper_priority: Vec<PopperPriority>,
    pub lua_behavior_to_enum: Vec<crate::classes::SchemaTypeMap>,
    pub save_kind_to_cpp: Vec<crate::classes::SchemaTypeMap>,
}

pub type LuaMap = HashMap<String, HashMap<String, serde_json::Value>>;

pub struct LuaGameDb {
    pub items: LuaMap,
    pub abilities: LuaMap,
    pub heroes: LuaMap,
    pub threat_profiles: LuaMap,
    pub tether_ranges: HashMap<String, f64>,
    pub threats_on_self: LuaMap,
    pub save_kinds: HashMap<String, Vec<String>>,
    pub save_geometry: LuaMap,
}

fn lua_num(v: Option<&serde_json::Value>, default: f64) -> f64 {
    match v {
        Some(serde_json::Value::Number(n)) => n.as_f64().unwrap_or(default),
        _ => default,
    }
}

fn lua_list_nums(v: Option<&serde_json::Value>) -> Vec<f64> {
    match v {
        Some(serde_json::Value::Array(items)) => items
            .iter()
            .filter_map(|x| match x {
                serde_json::Value::Number(n) => n.as_f64(),
                _ => None,
            })
            .collect(),
        _ => Vec::new(),
    }
}

fn lua_first(v: Option<&serde_json::Value>, default: f64) -> f64 {
    lua_list_nums(v)
        .into_iter()
        .next()
        .unwrap_or_else(|| lua_num(v, default))
}

fn lua_max(v: Option<&serde_json::Value>, default: f64) -> f64 {
    lua_list_nums(v)
        .into_iter()
        .fold(None, |acc: Option<f64>, x| {
            Some(acc.map_or(x, |a| a.max(x)))
        })
        .unwrap_or_else(|| lua_num(v, default))
}

fn lua_bool(v: Option<&serde_json::Value>) -> bool {
    match v {
        None | Some(serde_json::Value::Null) => false,
        Some(serde_json::Value::Bool(b)) => *b,
        Some(serde_json::Value::Number(n)) => n.as_f64().map(|x| x != 0.0).unwrap_or(true),
        Some(serde_json::Value::String(s)) => !s.is_empty(),
        Some(serde_json::Value::Array(a)) => !a.is_empty(),
        Some(serde_json::Value::Object(m)) => !m.is_empty(),
    }
}

fn lua_str<'a>(m: &'a HashMap<String, serde_json::Value>, key: &str) -> Option<&'a str> {
    m.get(key).and_then(|v| v.as_str())
}

fn lua_spec<'a>(m: &'a LuaMap, name: &str) -> HashMap<String, serde_json::Value> {
    m.get(name).cloned().unwrap_or_default()
}

fn format_bitmask(names: &[String], prefix: &str, zero_expr: &str) -> String {
    if names.is_empty() {
        return zero_expr.to_string();
    }
    names
        .iter()
        .map(|n| format!("{prefix}::{n}"))
        .collect::<Vec<_>>()
        .join(" | ")
}

/// `enum class {name} : uint32_t { ... };` member hash map (first wins).
pub fn read_enum_hash_map(text: &str, enum_name: &str) -> HashMap<u32, String> {
    let mut out = HashMap::new();
    let head = format!("enum class {enum_name}");
    let mut start = match text.find(&head) {
        Some(i) => i,
        None => return out,
    };
    start = match text[start..].find('{') {
        Some(i) => start + i + 1,
        None => return out,
    };
    let end = match text[start..].find("};") {
        Some(i) => start + i,
        None => return out,
    };
    for line in text[start..end].lines() {
        let line = line.trim().trim_end_matches(',').trim();
        if line.is_empty() || line.starts_with("//") {
            continue;
        }
        if let Some(eq) = line.find('=') {
            let name = line[..eq].trim().to_string();
            let val = line[eq + 1..].trim().trim_end_matches('u').trim();
            if !name.is_empty() && name.chars().all(|c| c.is_ascii_alphanumeric() || c == '_') {
                if let Some(hex) = val.strip_prefix("0x").or_else(|| val.strip_prefix("0X")) {
                    if let Ok(h) = u32::from_str_radix(hex, 16) {
                        out.entry(h).or_insert(name);
                    }
                }
            }
        }
    }
    out
}

fn behavior_expr(
    beh: Option<&serde_json::Value>,
    is_item: bool,
    beh_to_enum: &HashMap<&str, &str>,
) -> (String, bool, bool) {
    let mut flags: Vec<String> = Vec::new();
    if is_item {
        flags.push("Item".to_string());
    }
    let mut is_chan = false;
    let mut is_root_dis = false;
    if let Some(serde_json::Value::Array(list)) = beh {
        for b in list {
            if let Some(s) = b.as_str() {
                if s == "channelled" {
                    is_chan = true;
                } else if s == "root_disables" {
                    is_root_dis = true;
                }
                if let Some(en) = beh_to_enum.get(s) {
                    if !flags.iter().any(|f| f == *en) {
                        flags.push(en.to_string());
                    }
                }
            }
        }
    }
    (
        format_bitmask(
            &flags,
            "Enum::AbilityBehavior",
            "Enum::AbilityBehavior::None",
        ),
        is_chan,
        is_root_dis,
    )
}

fn dmg_type_expr(dt: Option<&str>) -> String {
    match dt {
        Some("physical") => "Enum::DamageType::Physical".to_string(),
        Some("magical") => "Enum::DamageType::Magical".to_string(),
        Some("pure") => "Enum::DamageType::Pure".to_string(),
        _ => "static_cast<Enum::DamageType>(0)".to_string(),
    }
}

fn derive_threat_counters(p: &HashMap<String, serde_json::Value>) -> Vec<String> {
    let mut order: Vec<String> = Vec::new();
    let mut present: HashSet<String> = HashSet::new();
    let mut add = |kind: &str, order: &mut Vec<String>, present: &mut HashSet<String>| {
        if present.insert(kind.to_string()) {
            order.push(kind.to_string());
        }
    };
    let mut drop = |kind: &str, order: &mut Vec<String>, present: &mut HashSet<String>| {
        if present.remove(kind) {
            order.retain(|x| x != kind);
        }
    };
    let is_true = |k: &str| p.get(k) == Some(&serde_json::Value::Bool(true));
    let delivery = lua_str(p, "delivery").unwrap_or("");
    let school = lua_str(p, "school").unwrap_or("");
    let dmg_type = lua_str(p, "damage_type").unwrap_or("none");
    let primary_harm = lua_str(p, "primary_harm").unwrap_or("");
    let timing = lua_str(p, "timing").unwrap_or("");
    let positional = lua_bool(p.get("positional"));
    let targeted = lua_bool(p.get("targeted"));
    let forced_leash = lua_bool(p.get("forced_leash"));
    let severity = lua_str(p, "severity").unwrap_or("");
    let dispellable = lua_str(p, "dispellable").unwrap_or("none");

    let spell_set = [
        "spell",
        "channel",
        "projectile_line",
        "projectile_homing",
        "homing_charge",
        "leap",
        "line_charge",
    ];
    let latched = delivery == "projectile_homing" || delivery == "homing_charge";
    let zone_outlasts = positional && lua_bool(p.get("zone_outlasts_cyclone"));
    if timing == "pre_cast" || (timing == "at_impact" && !latched) {
        if !zone_outlasts && !forced_leash {
            add("invuln", &mut order, &mut present);
        }
    }
    if school == "magical" && spell_set.contains(&delivery) {
        if !is_true("pierces_spell_immunity") && timing != "mid_channel" {
            add("magic_immune", &mut order, &mut present);
        }
    }
    if dmg_type == "magical" && primary_harm == "damage" {
        add("magic_barrier", &mut order, &mut present);
        if severity == "survivable" {
            add("magic_resist", &mut order, &mut present);
        }
    }
    if school == "physical" && delivery == "attack" {
        add("physical_immune", &mut order, &mut present);
        add("damage_block", &mut order, &mut present);
        if !forced_leash && !lua_bool(p.get("already_locked_channel")) {
            add("invis", &mut order, &mut present);
        }
        if !forced_leash && !lua_bool(p.get("debuff_sticks_to_self")) {
            add("displacement_far", &mut order, &mut present);
            add("displacement_perp", &mut order, &mut present);
        }
    }
    let debuff_present = timing == "mid_channel" || timing == "reactive" || timing == "post_apply";
    let dispel_ok = !matches!(dispellable, "none" | "")
        && debuff_present
        && primary_harm != "displacement"
        && !lua_bool(p.get("enemy_self_buff"))
        && !lua_bool(p.get("attack_enabler"));
    if dispel_ok {
        if dispellable == "basic" {
            add("dispel_basic", &mut order, &mut present);
            add("dispel_strong", &mut order, &mut present);
        } else if dispellable == "strong" {
            add("dispel_strong", &mut order, &mut present);
        }
    }
    if targeted
        && p.get("lotus_reflectable")
            .map(|v| v != &serde_json::Value::Bool(false))
            .unwrap_or(true)
        && delivery == "spell"
        && (school == "magical" || school == "pure")
        && (primary_harm == "damage" || primary_harm == "disable")
        && timing == "pre_cast"
    {
        add("reflect_target", &mut order, &mut present);
    }
    if delivery == "projectile_line" || delivery == "line_charge" {
        add("displacement_perp", &mut order, &mut present);
        add("displacement_far", &mut order, &mut present);
        add("displacement_blink", &mut order, &mut present);
    } else if delivery == "projectile_homing" {
        add("displacement_blink", &mut order, &mut present);
    } else if delivery == "homing_charge" {
        add("displacement_at_source", &mut order, &mut present);
        add("displacement_perp", &mut order, &mut present);
    } else if delivery == "leap" {
        if !forced_leash {
            add("invuln", &mut order, &mut present);
        }
        add("displacement_perp", &mut order, &mut present);
        add("displacement_blink", &mut order, &mut present);
    }
    if delivery == "channel" {
        add("channel_break", &mut order, &mut present);
        add("displacement_at_source", &mut order, &mut present);
        if !positional {
            add("displacement_far", &mut order, &mut present);
            add("displacement_perp", &mut order, &mut present);
            add("displacement_blink", &mut order, &mut present);
        }
    }
    if (delivery == "spell" || delivery == "channel") && !targeted && positional {
        add("displacement_perp", &mut order, &mut present);
        add("displacement_far", &mut order, &mut present);
        if !lua_bool(p.get("blocks_forced_movement")) {
            add("displacement_blink", &mut order, &mut present);
        } else {
            add("displacement_perp", &mut order, &mut present);
        }
    }
    if let Some(serde_json::Value::Array(kinds)) = p.get("drop_kinds") {
        for k in kinds {
            if let Some(s) = k.as_str() {
                drop(s, &mut order, &mut present);
            }
        }
    }
    if let Some(serde_json::Value::Array(kinds)) = p.get("add_kinds") {
        for k in kinds {
            if let Some(s) = k.as_str() {
                add(s, &mut order, &mut present);
            }
        }
    }
    order
}

pub struct GameDbInputs<'a> {
    pub abilities: &'a crate::abilities::AbilityDiscovery,
    pub item_recipes: &'a [(String, Vec<(Vec<String>, i64)>, i32)],
    pub canonical_heroes: &'a [crate::heroes::CanonicalHero],
    pub extra_heroes: &'a [(String, String)],
    pub hero_raw: &'a HashMap<String, crate::kv::OrderedMap>,
    pub unit_raw: &'a HashMap<String, crate::kv::OrderedMap>,
    pub lua: &'a LuaGameDb,
    pub item_enum_map: &'a HashMap<u32, String>,
    pub ab_enum_map: &'a HashMap<u32, String>,
    pub hero_enum_map: &'a HashMap<u32, String>,
    pub buff_enum_map: &'a HashMap<u32, String>,
    pub tables: &'a GameTables,
}

/// SAM-136: spec shard body — row enums/structs shared by game_database.gen.hpp
/// (tables, host image) and thin TUs (row types only, no tables).
fn game_database_spec_body_lines(recipe_max_components: usize) -> Vec<String> {
    vec![
        "enum class HeroAttr : uint8_t {".to_string(),
        "    Unknown = 0,".to_string(),
        "    Strength = 1,".to_string(),
        "    Agility = 2,".to_string(),
        "    Intelligence = 3,".to_string(),
        "    Universal = 4,".to_string(),
        "};".to_string(),
        String::new(),
        "enum class ThreatTiming : uint8_t {".to_string(),
        "    Unknown = 0,".to_string(),
        "    PreCast = 1,".to_string(),
        "    AtImpact = 2,".to_string(),
        "    MidChannel = 3,".to_string(),
        "    Reactive = 4,".to_string(),
        "    PostApply = 5,".to_string(),
        "};".to_string(),
        String::new(),
        "enum class ThreatDelivery : uint8_t {".to_string(),
        "    Unknown = 0,".to_string(),
        "    Spell = 1,".to_string(),
        "    Channel = 2,".to_string(),
        "    ProjectileLine = 3,".to_string(),
        "    ProjectileHoming = 4,".to_string(),
        "    HomingCharge = 5,".to_string(),
        "    Leap = 6,".to_string(),
        "    LineCharge = 7,".to_string(),
        "    Attack = 8,".to_string(),
        "};".to_string(),
        String::new(),
        "struct ItemSpec {".to_string(),
        "    ItemId id{};".to_string(),
        "    uint16_t numeric_id = 0;".to_string(),
        "    uint16_t cost = 0;".to_string(),
        "    uint8_t neutral_tier = 0;".to_string(),
        "    bool purchasable = true;".to_string(),
        "    bool active = false;".to_string(),
        "    bool is_channel = false;".to_string(),
        "    bool is_root_disabled = false;".to_string(),
        "    Enum::SaveKind save_kinds = Enum::SaveKind::None;".to_string(),
        "    Enum::AbilityBehavior behavior = Enum::AbilityBehavior::None;".to_string(),
        "    float cast_range = 0.0f;".to_string(),
        "    float cast_point = 0.0f;".to_string(),
        "    float cooldown = 0.0f;".to_string(),
        "    float mana_cost = 0.0f;".to_string(),
        "    float push_distance = 0.0f;".to_string(),
        "    float self_push_distance = 0.0f;".to_string(),
        "};".to_string(),
        String::new(),
        "// One alternative ingredient set that combines into `result`.".to_string(),
        "struct RecipeSpec {".to_string(),
        "    ItemId result{};".to_string(),
        format!("    ItemId components[{recipe_max_components}]{{}};"),
        "    uint8_t component_count = 0;".to_string(),
        "    // Bit i set => components[i] carried '*' in ItemRequirements".to_string(),
        "    // (consumed on combine, e.g. the boots in Arcane Boots).".to_string(),
        "    uint16_t consumed_mask = 0;".to_string(),
        "    // ItemCost of the item_recipe_* item itself (gold paid upfront).".to_string(),
        "    uint16_t recipe_cost = 0;".to_string(),
        "};".to_string(),
        String::new(),
        "// Level 10..25 talent choices (Ability10..17) for a hero.".to_string(),
        "struct HeroTalentSpec {".to_string(),
        "    HeroId hero{};".to_string(),
        "    AbilityId talents[8]{};".to_string(),
        "    uint8_t talent_count = 0;".to_string(),
        "};".to_string(),
        String::new(),
        "// A selectable hero facet (name only; runtime id via CHero::GetFacetID).".to_string(),
        "struct HeroFacetSpec {".to_string(),
        "    HeroId hero{};".to_string(),
        "    uint32_t name_hash = 0;".to_string(),
        "    const char *name = nullptr;".to_string(),
        "};".to_string(),
        String::new(),
        "// Roles + complexity from the npc_heroes block (SAM-144/K8). `roles`".to_string(),
        "// is the HERO_ROLES bitmask (HeroRole bit = 1 << index); `role_levels`".to_string(),
        "// holds the npc_heroes Rolelevels value per bit, 0 when unknown.".to_string(),
        "struct HeroRoleSpec {".to_string(),
        "    HeroId hero{};".to_string(),
        "    uint8_t roles = 0;".to_string(),
        "    uint8_t complexity = 0;".to_string(),
        "    uint8_t role_levels[8] = {};".to_string(),
        "};".to_string(),
        String::new(),
        "struct AbilitySpec {".to_string(),
        "    AbilityId id{};".to_string(),
        "    uint16_t numeric_id = 0;".to_string(),
        "    Enum::AbilityBehavior behavior = Enum::AbilityBehavior::None;".to_string(),
        "    Enum::DamageType damage_type = static_cast<Enum::DamageType>(0);".to_string(),
        "    uint8_t max_level = 4;".to_string(),
        "    bool is_ultimate = false;".to_string(),
        "    bool is_active = false;".to_string(),
        "    bool is_channel = false;".to_string(),
        "    bool pierces_immunity = false;".to_string(),
        "    bool has_scepter = false;".to_string(),
        "    bool has_shard = false;".to_string(),
        "    bool is_innate = false;".to_string(),
        "    bool is_stun_or_disable = false;".to_string(),
        "    bool is_nuke = false;".to_string(),
        "    bool is_shield = false;".to_string(),
        "    bool is_heal = false;".to_string(),
        "    bool is_mana_restore = false;".to_string(),
        "    float cast_range = 0.0f;".to_string(),
        "    float cast_range_max = 0.0f;".to_string(),
        "    float cast_point = 0.0f;".to_string(),
        "    float cooldown = 0.0f;".to_string(),
        "    float cooldown_max = 0.0f;".to_string(),
        "    float mana_cost = 0.0f;".to_string(),
        "    float channel_time = 0.0f;".to_string(),
        "    float damage = 0.0f;".to_string(),
        "    float radius = 0.0f;".to_string(),
        "    float projectile_speed = 0.0f;".to_string(),
        "    float stun_duration = 0.0f;".to_string(),
        "};".to_string(),
        String::new(),
        "struct HeroSpec {".to_string(),
        "    HeroId id{};".to_string(),
        "    uint16_t numeric_id = 0;".to_string(),
        "    HeroAttr primary_attr = HeroAttr::Universal;".to_string(),
        "    bool is_melee = false;".to_string(),
        "    uint16_t attack_range = 150;".to_string(),
        "    uint16_t move_speed = 300;".to_string(),
        "    uint16_t attack_speed_base = 100;".to_string(),
        "    uint16_t projectile_speed = 0;".to_string(),
        "    uint16_t vision_day = 1800;".to_string(),
        "    uint16_t vision_night = 800;".to_string(),
        "    float attack_point = 0.4f;".to_string(),
        "    float attack_rate = 1.7f;".to_string(),
        "    float turn_rate = 0.6f;".to_string(),
        "    float armor_base = 0.0f;".to_string(),
        "    float attack_min = 25.0f;".to_string(),
        "    float attack_max = 35.0f;".to_string(),
        "    float str_base = 20.0f;".to_string(),
        "    float str_gain = 2.5f;".to_string(),
        "    float agi_base = 20.0f;".to_string(),
        "    float agi_gain = 2.5f;".to_string(),
        "    float int_base = 20.0f;".to_string(),
        "    float int_gain = 2.5f;".to_string(),
        "    constexpr bool operator==(const HeroSpec &) const noexcept = default;".to_string(),
        "};".to_string(),
        String::new(),
        "struct ThreatSpec {".to_string(),
        "    BuffId buff_id{};".to_string(),
        "    Enum::SaveKind counter_mask = Enum::SaveKind::None;".to_string(),
        "    ThreatTiming timing = ThreatTiming::Unknown;".to_string(),
        "    ThreatDelivery delivery = ThreatDelivery::Unknown;".to_string(),
        "    Enum::DamageType damage_type = static_cast<Enum::DamageType>(0);".to_string(),
        "    float tether_break_range = 0.0f;".to_string(),
        "    bool pierces_immunity = false;".to_string(),
        "    bool is_lethal = false;".to_string(),
        "    bool is_positional = false;".to_string(),
        "    bool is_targeted = false;".to_string(),
        "    bool lotus_reflectable = false;".to_string(),
        "    bool breaks_channel = false;".to_string(),
        "};".to_string(),
        String::new(),
    ]
}

/// SAM-136: renders game_database_spec.gen.hpp (spec shard, no tables).
/// Thin headers (dota/heroes/*, dota/items/*) include the shard instead of
/// the 0.9 MB tables header; the host links the tables.
pub fn render_game_database_spec(banner: &str, recipe_max_components: usize) -> String {
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Spec shard of game_database.gen.hpp: row structs/enums only, no tables.".to_string(),
        String::new(),
        "#include \"dota/types.hpp\"".to_string(),
        "#include \"dota/generated/domain_ids.gen.hpp\"".to_string(),
        "#include <cstdint>".to_string(),
        String::new(),
        "namespace dota::db {".to_string(),
        String::new(),
    ];
    lines.extend(game_database_spec_body_lines(recipe_max_components));
    lines.extend(
        ["} // namespace dota::db", ""]
            .iter()
            .map(|s| s.to_string()),
    );
    lines.join("\n")
}

pub fn render_game_database(banner: &str, inp: &GameDbInputs) -> (String, String, String) {
    let excluded: HashSet<&str> = inp
        .tables
        .linkens_popper_excluded
        .iter()
        .map(|s| s.as_str())
        .collect();
    let prio: HashMap<&str, i64> = inp
        .tables
        .linkens_popper_priority
        .iter()
        .map(|e| (e.name.as_str(), e.prio))
        .collect();
    let beh_to_enum: HashMap<&str, &str> = inp
        .tables
        .lua_behavior_to_enum
        .iter()
        .map(|e| (e.from.as_str(), e.to.as_str()))
        .collect();
    let save_to_cpp: HashMap<&str, &str> = inp
        .tables
        .save_kind_to_cpp
        .iter()
        .map(|e| (e.from.as_str(), e.to.as_str()))
        .collect();
    let ability_roles: HashMap<String, &[bool; 5]> = inp
        .abilities
        .metas
        .iter()
        .map(|(k, m)| (k.clone(), &m.roles))
        .collect();

    // 1. Items table.
    let mut item_rows: Vec<(u32, String, &HashMap<String, serde_json::Value>)> = Vec::new();
    {
        let mut names: Vec<&String> = inp.lua.items.keys().collect();
        names.sort();
        for iname in names {
            if !iname.starts_with("item_") {
                continue;
            }
            let h = crate::fnv1a_32(iname);
            if inp.item_enum_map.contains_key(&h) {
                item_rows.push((h, iname.clone(), &inp.lua.items[iname]));
            }
        }
        item_rows.sort_by_key(|(h, _, _)| *h);
    }

    // Linken's poppers.
    let mut poppers: Vec<(i64, i64, String)> = Vec::new();
    for (h, iname, spec) in &item_rows {
        let _ = h;
        if excluded.contains(iname.as_str()) || iname.starts_with("item_recipe_") {
            continue;
        }
        let beh = spec.get("behavior");
        let is_list = matches!(beh, Some(serde_json::Value::Array(_)));
        let has_unit_target = match beh {
            Some(serde_json::Value::Array(list)) => {
                list.iter().any(|v| v.as_str() == Some("unit_target"))
            }
            _ => false,
        };
        if !lua_bool(spec.get("active")) || !is_list || !has_unit_target {
            continue;
        }
        let tt = spec.get("target_team");
        let is_enemy = match tt {
            Some(serde_json::Value::Array(list)) => list
                .iter()
                .any(|v| v.as_str() == Some("enemy") || v.as_str() == Some("both")),
            _ => false,
        };
        if !(is_enemy || prio.contains_key(iname.as_str())) {
            continue;
        }
        let cost = lua_first(spec.get("cost"), 0.0) as i64;
        let p = prio.get(iname.as_str()).cloned().unwrap_or(1000 + cost);
        let enum_m = inp.item_enum_map[&crate::fnv1a_32(iname)].clone();
        poppers.push((p, cost, enum_m));
    }
    poppers.sort();

    // 2. Abilities table.
    let mut ab_rows: Vec<(u32, String, &HashMap<String, serde_json::Value>)> = Vec::new();
    {
        let mut names: Vec<&String> = inp.lua.abilities.keys().collect();
        names.sort();
        for aname in names {
            let h = crate::fnv1a_32(aname);
            if inp.ab_enum_map.contains_key(&h) {
                ab_rows.push((h, aname.clone(), &inp.lua.abilities[aname]));
            }
        }
        ab_rows.sort_by_key(|(h, _, _)| *h);
    }
    let mut disable_hints: HashSet<String> = HashSet::new();
    for (mname, prof) in &inp.lua.threat_profiles {
        if lua_str(prof, "primary_harm") == Some("disable") {
            disable_hints.insert(mname.strip_prefix("modifier_").unwrap_or(mname).to_string());
        }
    }
    for (mname, entry) in &inp.lua.threats_on_self {
        if lua_bool(entry.get("breaks_channel")) {
            disable_hints.insert(mname.strip_prefix("modifier_").unwrap_or(mname).to_string());
        }
    }

    // 3. Heroes table.
    let mut hero_rows: Vec<(u32, String, &HashMap<String, serde_json::Value>)> = Vec::new();
    {
        let mut names: Vec<&String> = inp.lua.heroes.keys().collect();
        names.sort();
        for hname in names {
            let h = crate::fnv1a_32(hname);
            if inp.hero_enum_map.contains_key(&h) {
                hero_rows.push((h, hname.clone(), &inp.lua.heroes[hname]));
            }
        }
        hero_rows.sort_by_key(|(h, _, _)| *h);
    }

    // 4. Threats table.
    let mut threat_rows: Vec<(u32, String)> = Vec::new();
    {
        let mut all_mods: Vec<&String> = inp
            .lua
            .threat_profiles
            .keys()
            .chain(inp.lua.tether_ranges.keys())
            .chain(inp.lua.threats_on_self.keys())
            .collect();
        all_mods.sort();
        all_mods.dedup();
        for mname in all_mods {
            let h = crate::fnv1a_32(mname);
            if inp.buff_enum_map.contains_key(&h) {
                threat_rows.push((h, mname.clone()));
            }
        }
        threat_rows.sort_by_key(|(h, _)| *h);
    }

    // Recipe rows.
    let mut recipe_rows: Vec<(u32, Vec<String>, String, i64, i32)> = Vec::new();
    let mut recipe_max_components: usize = 4;
    for (result_iname, alts, recipe_cost) in inp.item_recipes {
        let rh = crate::fnv1a_32(result_iname);
        let result_enum = match inp.item_enum_map.get(&rh) {
            Some(e) => e.clone(),
            None => continue,
        };
        for (comps, mask) in alts {
            let mut names: Vec<String> = Vec::new();
            let mut valid = true;
            for comp in comps {
                match inp.item_enum_map.get(&crate::fnv1a_32(comp)) {
                    Some(cn) => names.push(cn.clone()),
                    None => {
                        valid = false;
                        break;
                    }
                }
            }
            if !valid || names.is_empty() {
                continue;
            }
            let mut m = *mask;
            if m >= 1 << 16 {
                m &= 0xFFFF;
            }
            recipe_max_components = recipe_max_components.max(names.len());
            recipe_rows.push((rh, names, result_enum.clone(), m, *recipe_cost));
        }
    }
    recipe_rows.sort_by(|a, b| (a.0, &a.1).cmp(&(b.0, &b.1)));

    // Talents + facets + roles from VPK hero blocks, Lua fills gaps.
    let mut talent_rows: Vec<(u32, Vec<String>)> = Vec::new();
    let mut facet_rows: Vec<(u32, String)> = Vec::new();
    let mut role_rows: Vec<(u32, String, u8, i64, [u8; 8])> = Vec::new();
    {
        let mut hnames =
            crate::heroes::hero_class_engine_names(inp.canonical_heroes, inp.extra_heroes);
        let mut seen: HashSet<String> = HashSet::new();
        hnames.retain(|h| seen.insert(h.clone()));
        for hname in hnames {
            let (block, _source) =
                crate::heroes::resolve_hero_data_block(&hname, inp.hero_raw, inp.unit_raw);
            let block = match block {
                Some(b) => b,
                None => continue,
            };
            let hh = crate::fnv1a_32(&hname);
            if !inp.hero_enum_map.contains_key(&hh) {
                continue;
            }
            let mut talents_found: Vec<String> = Vec::new();
            for slot in 10..=17u32 {
                match block.get_str(&format!("Ability{slot}")) {
                    Some(ab) if !ab.is_empty() && ab != "generic_hidden" => {
                        if let Some(en) = inp.ab_enum_map.get(&crate::fnv1a_32(ab)) {
                            talents_found.push(en.clone());
                        }
                    }
                    _ => {}
                }
            }
            let mut facets_found: Vec<String> = Vec::new();
            if let Some(crate::kv::Kv::Table(fb)) = block.get("Facets") {
                for (fname, _) in fb.iter() {
                    if !fname.is_empty() {
                        facets_found.push(fname.to_string());
                    }
                }
            }
            let spec = lua_spec(&inp.lua.heroes, &hname);
            if talents_found.is_empty() {
                if let Some(serde_json::Value::Array(list)) = spec.get("talents") {
                    for v in list {
                        if let Some(ab) = v.as_str() {
                            if let Some(en) = inp.ab_enum_map.get(&crate::fnv1a_32(ab)) {
                                talents_found.push(en.clone());
                            }
                        }
                    }
                }
            }
            if facets_found.is_empty() {
                if let Some(serde_json::Value::Array(list)) = spec.get("facets") {
                    for v in list {
                        if let Some(f) = v.as_str() {
                            if !f.is_empty() {
                                facets_found.push(f.to_string());
                            }
                        }
                    }
                }
            }
            if !talents_found.is_empty() {
                talent_rows.push((hh, talents_found));
            }
            for f in facets_found {
                facet_rows.push((hh, f));
            }
            let (roles, complexity, levels) =
                crate::heroes::rich_hero_role_data(&hname, Some(block), &inp.lua.heroes);
            if !roles.is_empty() || complexity != 0 {
                if let Some(en) = inp.hero_enum_map.get(&hh) {
                    let mask = crate::heroes::hero_role_mask(&hname, &roles);
                    role_rows.push((hh, en.clone(), mask, complexity, levels));
                }
            }
        }
        talent_rows.sort_by_key(|(hh, _)| *hh);
        facet_rows.sort_by(|a, b| (a.0, crate::fnv1a_32(&a.1)).cmp(&(b.0, crate::fnv1a_32(&b.1))));
        role_rows.sort_by_key(|(hh, _, _, _, _)| *hh);
    }

    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// Data-driven game DB (zero CRT / zero heap).".to_string(),
        String::new(),
        "#include \"dota/generated/game_database_spec.gen.hpp\"".to_string(),
        "#include \"dota/generated/game_database_heroes.gen.hpp\"".to_string(),
        "#include \"dota/types.hpp\"".to_string(),
        "#include \"dota/units.hpp\"".to_string(),
        "#include \"dota/generated/domain_ids.gen.hpp\"".to_string(),
        "#include <array>".to_string(),
        "#include <cstdint>".to_string(),
        "#include <span>".to_string(),
        String::new(),
        "namespace dota::db {".to_string(),
        String::new(),
    ];
    // SAM-136: heroes-domain shard for thin hero TUs (kSpec + per-hero
    // lookups without the 0.9 MB tables). The row strings below are the
    // same ones the umbrella used to carry; the umbrella includes this
    // shard back, so tables and lookups stay single-sourced.
    let mut hero_lines = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// SAM-136: heroes-domain shard (thin hero TUs: kSpec + per-hero lookups,".to_string(),
        "// ~93 KB instead of the 0.9 MB tables header). The umbrella includes this".to_string(),
        "// shard back, so tables and lookups stay single-sourced.".to_string(),
        String::new(),
        "#include \"dota/generated/game_database_spec.gen.hpp\"".to_string(),
        "#include \"dota/generated/domain_ids.gen.hpp\"".to_string(),
        "#include <array>".to_string(),
        "#include <cstdint>".to_string(),
        "#include <span>".to_string(),
        String::new(),
        "namespace dota::db {".to_string(),
        String::new(),
    ];
    let tf = |b: bool| if b { "true" } else { "false" };

    // kItems.
    lines.push(format!(
        "inline constexpr std::array<ItemSpec, {}> kItems = {{{{",
        item_rows.len()
    ));
    for (h, iname, spec) in &item_rows {
        let _ = h;
        let enum_m = &inp.item_enum_map[&crate::fnv1a_32(iname)];
        let (beh_expr, is_chan, is_root_dis) =
            behavior_expr(spec.get("behavior"), true, &beh_to_enum);
        let sk_list: Vec<String> = inp
            .lua
            .save_kinds
            .get(iname)
            .map(|v| {
                v.iter()
                    .filter_map(|k| save_to_cpp.get(k.as_str()).map(|s| s.to_string()))
                    .collect()
            })
            .unwrap_or_default();
        let sk_expr = format_bitmask(&sk_list, "Enum::SaveKind", "Enum::SaveKind::None");
        let sg = lua_spec(&inp.lua.save_geometry, iname);
        let mut push_dist = lua_num(sg.get("enemy_push").or_else(|| sg.get("range")), 0.0);
        let mut self_push = lua_num(sg.get("self_push").or_else(|| sg.get("range")), 0.0);
        if iname.ends_with("_blink") && push_dist <= 0.0 {
            push_dist = if iname == "item_arcane_blink" {
                1400.0
            } else {
                1200.0
            };
            self_push = push_dist;
        }
        let nid = lua_first(spec.get("id"), 0.0) as i64;
        let cost = lua_first(spec.get("cost"), 0.0) as i64;
        let ntier = lua_first(spec.get("neutral_tier"), 0.0) as i64;
        let purch = tf(spec
            .get("purchasable")
            .map(|v| v != &serde_json::Value::Bool(false))
            .unwrap_or(true));
        let active = tf(lua_bool(spec.get("active")));
        let cr = lua_max(spec.get("cast_range"), 0.0);
        let cp = lua_first(spec.get("cast_point"), 0.0);
        let cd = lua_max(spec.get("cooldown"), 0.0);
        let mc = lua_max(spec.get("mana"), 0.0);
        lines.push(format!(
            "    {{ItemId::{enum_m}, {nid}u, {cost}u, {ntier}u, {purch}, {active}, {}, {}, {sk_expr}, {beh_expr}, {cr:.3}f, {cp:.3}f, {cd:.3}f, {mc:.3}f, {push_dist:.3}f, {self_push:.3}f}},",
            tf(is_chan),
            tf(is_root_dis)
        ));
    }
    lines.extend(["}};".to_string(), String::new()]);

    // kLinkensPoppers.
    lines.push(format!(
        "inline constexpr std::array<ItemId, {}> kLinkensPoppers = {{",
        poppers.len()
    ));
    for (_, _, enum_m) in &poppers {
        lines.push(format!("    ItemId::{enum_m},"));
    }
    lines.extend(["};".to_string(), String::new()]);

    // kRecipes.
    lines.push(format!(
        "inline constexpr std::array<RecipeSpec, {}> kRecipes = {{{{",
        recipe_rows.len()
    ));
    for (_, names, result_enum, mask, cost) in &recipe_rows {
        let mut padded: Vec<String> = names.iter().map(|n| format!("ItemId::{n}")).collect();
        while padded.len() < recipe_max_components {
            padded.push("ItemId{}".to_string());
        }
        lines.push(format!(
            "    {{ItemId::{result_enum}, {{{}}}, {}, 0x{:04X}u, {cost}u}},",
            padded.join(", "),
            names.len(),
            (*mask & 0xFFFF) as u32
        ));
    }
    lines.extend(["}};".to_string(), String::new()]);

    // kHeroTalents.
    hero_lines.push(format!(
        "inline constexpr std::array<HeroTalentSpec, {}> kHeroTalents = {{{{",
        talent_rows.len()
    ));
    for (hh, talents) in &talent_rows {
        let enum_name = &inp.hero_enum_map[hh];
        let mut padded: Vec<String> = talents.iter().map(|t| format!("AbilityId::{t}")).collect();
        while padded.len() < 8 {
            padded.push("AbilityId{}".to_string());
        }
        hero_lines.push(format!(
            "    {{HeroId::{enum_name}, {{{}}}, {}}},",
            padded.join(", "),
            talents.len()
        ));
    }
    hero_lines.extend(["}};".to_string(), String::new()]);

    // kHeroFacets.
    hero_lines.push(format!(
        "inline constexpr std::array<HeroFacetSpec, {}> kHeroFacets = {{{{",
        facet_rows.len()
    ));
    for (hh, facet_name) in &facet_rows {
        let enum_name = &inp.hero_enum_map[hh];
        hero_lines.push(format!(
            "    {{HeroId::{enum_name}, 0x{:08X}u, \"{facet_name}\"}},",
            crate::fnv1a_32(facet_name)
        ));
    }
    hero_lines.extend(["}};".to_string(), String::new()]);

    // kHeroRoles (SAM-144/K8): sorted by hero hash for BinaryFind.
    hero_lines.push(format!(
        "inline constexpr std::array<HeroRoleSpec, {}> kHeroRoles = {{{{",
        role_rows.len()
    ));
    for (_hh, enum_name, mask, complexity, levels) in &role_rows {
        let lv: Vec<String> = levels.iter().map(|v| format!("{v}")).collect();
        hero_lines.push(format!(
            "    {{HeroId::{enum_name}, 0x{mask:02X}u, {complexity}u, {{{}}}}},",
            lv.join(", ")
        ));
    }
    hero_lines.extend(["}};".to_string(), String::new()]);

    // kAbilities.
    lines.push(format!(
        "inline constexpr std::array<AbilitySpec, {}> kAbilities = {{{{",
        ab_rows.len()
    ));
    for (h, aname, spec) in &ab_rows {
        let _ = h;
        let enum_m = &inp.ab_enum_map[&crate::fnv1a_32(aname)];
        let (beh_expr, is_chan, _) = behavior_expr(spec.get("behavior"), false, &beh_to_enum);
        let dt_expr = dmg_type_expr(spec.get("damage_type").and_then(|v| v.as_str()));
        let vals: HashMap<&str, &serde_json::Value> = match spec.get("values") {
            Some(serde_json::Value::Object(m)) => m.iter().map(|(k, v)| (k.as_str(), v)).collect(),
            _ => HashMap::new(),
        };
        let roles = ability_roles.get(&aname.to_lowercase()).cloned().cloned();
        let is_ult = spec.get("type").and_then(|v| v.as_str()) == Some("ultimate");
        let is_act = lua_bool(spec.get("active"));
        let pierce = spec.get("spell_immunity").and_then(|v| v.as_str()) == Some("enemies_yes");
        let scep = lua_bool(spec.get("has_scepter"));
        let shard = lua_bool(spec.get("has_shard"));
        let inn = lua_bool(spec.get("innate"));
        let max_lvl = lua_first(spec.get("max_level"), if is_ult { 3.0 } else { 4.0 }) as i64;
        let mut stun_dur = 0.0f64;
        for sk in ["stun_duration", "max_stun", "ministun_duration"] {
            stun_dur = stun_dur.max(lua_max(vals.get(sk).cloned(), 0.0));
        }
        let has_disable_val = stun_dur > 0.0
            || [
                "hex_duration",
                "root_duration",
                "ensnare_duration",
                "cyclone_duration",
                "silence_duration",
                "sleep_duration",
                "shackle_duration",
            ]
            .iter()
            .any(|sk| lua_max(vals.get(*sk).cloned(), 0.0) > 0.0);
        let is_dis = has_disable_val
            || roles.map(|r| r[1]).unwrap_or(false)
            || disable_hints.contains(aname);
        let mut dmg = lua_max(spec.get("damage"), 0.0);
        if dmg <= 0.0 {
            for dk in [
                "damage",
                "ability_damage",
                "laser_damage",
                "spark_damage_base",
                "brain_sap_damage",
                "wave_damage",
                "max_damage",
            ] {
                dmg = dmg.max(lua_max(vals.get(dk).cloned(), 0.0));
            }
        }
        let is_nk = dmg > 0.0 || roles.map(|r| r[0]).unwrap_or(false);
        let is_sh = roles.map(|r| r[2]).unwrap_or(false)
            || ["damage_absorb", "shield_absorb", "barrier_amount"]
                .iter()
                .any(|k| vals.contains_key(*k));
        let is_hl = roles.map(|r| r[3]).unwrap_or(false)
            || ["heal", "heal_amount", "health_restore"]
                .iter()
                .any(|k| vals.contains_key(*k));
        let is_mn = roles.map(|r| r[4]).unwrap_or(false)
            || ["mana_restore", "mana_gain"]
                .iter()
                .any(|k| vals.contains_key(*k));
        let cr_min = lua_first(spec.get("cast_range"), 0.0);
        let cr_max = lua_max(spec.get("cast_range"), 0.0);
        let cp = lua_first(spec.get("cast_point"), 0.0);
        let cd_min = lua_first(spec.get("cooldown"), 0.0);
        let cd_max = lua_max(spec.get("cooldown"), 0.0);
        let mc = lua_max(spec.get("mana"), 0.0);
        let ct = lua_max(spec.get("channel_time"), 0.0);
        let rad = lua_max(vals.get("radius").cloned(), 0.0)
            .max(lua_max(vals.get("area_of_effect").cloned(), 0.0))
            .max(lua_max(vals.get("aoe_radius").cloned(), 0.0));
        let pspd = lua_max(vals.get("projectile_speed").cloned(), 0.0)
            .max(lua_max(vals.get("speed").cloned(), 0.0))
            .max(lua_max(vals.get("missile_speed").cloned(), 0.0));
        let nid = lua_first(spec.get("id"), 0.0) as i64;
        lines.push(format!(
            "    {{AbilityId::{enum_m}, {nid}u, {beh_expr}, {dt_expr}, {max_lvl}u, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {cr_min:.3}f, {cr_max:.3}f, {cp:.3}f, {cd_min:.3}f, {cd_max:.3}f, {mc:.3}f, {ct:.3}f, {dmg:.3}f, {rad:.3}f, {pspd:.3}f, {stun_dur:.3}f}},",
            tf(is_ult),
            tf(is_act),
            tf(is_chan),
            tf(pierce),
            tf(scep),
            tf(shard),
            tf(inn),
            tf(is_dis),
            tf(is_nk),
            tf(is_sh),
            tf(is_hl),
            tf(is_mn)
        ));
    }
    lines.extend(["}};".to_string(), String::new()]);

    // kHeroes.
    hero_lines.push(format!(
        "inline constexpr std::array<HeroSpec, {}> kHeroes = {{{{",
        hero_rows.len()
    ));
    let attr_of = |s: &str| match s {
        "str" => "HeroAttr::Strength",
        "agi" => "HeroAttr::Agility",
        "int" => "HeroAttr::Intelligence",
        "all" => "HeroAttr::Universal",
        _ => "HeroAttr::Universal",
    };
    for (h, hname, spec) in &hero_rows {
        let _ = (h, hname);
        let enum_m = &inp.hero_enum_map[&crate::fnv1a_32(hname)];
        let nid = lua_first(spec.get("id"), 0.0) as i64;
        let attr = attr_of(
            spec.get("primary_attribute")
                .and_then(|v| v.as_str())
                .unwrap_or("all"),
        );
        let melee = tf(spec.get("attack_type").and_then(|v| v.as_str()) == Some("melee"));
        let ar = lua_first(spec.get("attack_range"), 150.0) as i64;
        let ms = lua_first(spec.get("move_speed"), 300.0) as i64;
        let as_base = lua_first(spec.get("attack_speed"), 100.0) as i64;
        let ps = lua_first(spec.get("projectile_speed"), 0.0) as i64;
        let vd = lua_first(spec.get("vision_day"), 1800.0) as i64;
        let vn = lua_first(spec.get("vision_night"), 800.0) as i64;
        let ap = lua_first(spec.get("attack_point"), 0.4);
        let arate = lua_first(spec.get("attack_rate"), 1.7);
        let trate = lua_first(spec.get("turn_rate"), 0.6);
        let arm = lua_first(spec.get("armor"), 0.0);
        let amin = lua_first(spec.get("attack_min"), 25.0);
        let amax = lua_first(spec.get("attack_max"), 35.0);
        let sb = lua_first(spec.get("str_base"), 20.0);
        let sgain = lua_first(spec.get("str_gain"), 2.5);
        let ab = lua_first(spec.get("agi_base"), 20.0);
        let again = lua_first(spec.get("agi_gain"), 2.5);
        let ib = lua_first(spec.get("int_base"), 20.0);
        let igain = lua_first(spec.get("int_gain"), 2.5);
        hero_lines.push(format!(
            "    {{HeroId::{enum_m}, {nid}u, {attr}, {melee}, {ar}u, {ms}u, {as_base}u, {ps}u, {vd}u, {vn}u, {ap:.3}f, {arate:.3}f, {trate:.3}f, {arm:.2}f, {amin:.1}f, {amax:.1}f, {sb:.1}f, {sgain:.2}f, {ab:.1}f, {again:.2}f, {ib:.1}f, {igain:.2}f}},"
        ));
    }
    hero_lines.extend(["}};".to_string(), String::new()]);

    // kThreats.
    lines.push(format!(
        "inline constexpr std::array<ThreatSpec, {}> kThreats = {{{{",
        threat_rows.len()
    ));
    for (h, mname) in &threat_rows {
        let _ = h;
        let enum_m = &inp.buff_enum_map[&crate::fnv1a_32(mname)];
        let prof = lua_spec(&inp.lua.threat_profiles, mname);
        let counters = if prof.is_empty() {
            Vec::new()
        } else {
            derive_threat_counters(&prof)
        };
        let sk_names: Vec<String> = counters
            .iter()
            .filter_map(|c| save_to_cpp.get(c.as_str()).map(|s| s.to_string()))
            .collect();
        let mask_expr = format_bitmask(&sk_names, "Enum::SaveKind", "Enum::SaveKind::None");
        let tim_expr = match lua_str(&prof, "timing") {
            Some("pre_cast") => "ThreatTiming::PreCast",
            Some("at_impact") => "ThreatTiming::AtImpact",
            Some("mid_channel") => "ThreatTiming::MidChannel",
            Some("reactive") => "ThreatTiming::Reactive",
            Some("post_apply") => "ThreatTiming::PostApply",
            _ => "ThreatTiming::Unknown",
        };
        let del_expr = match lua_str(&prof, "delivery") {
            Some("spell") => "ThreatDelivery::Spell",
            Some("channel") => "ThreatDelivery::Channel",
            Some("projectile_line") => "ThreatDelivery::ProjectileLine",
            Some("projectile_homing") => "ThreatDelivery::ProjectileHoming",
            Some("homing_charge") => "ThreatDelivery::HomingCharge",
            Some("leap") => "ThreatDelivery::Leap",
            Some("line_charge") => "ThreatDelivery::LineCharge",
            Some("attack") => "ThreatDelivery::Attack",
            _ => "ThreatDelivery::Unknown",
        };
        let dt_expr = dmg_type_expr(prof.get("damage_type").and_then(|v| v.as_str()));
        let pierce = tf(prof.get("pierces_spell_immunity") == Some(&serde_json::Value::Bool(true)));
        let lethal = tf(lua_str(&prof, "severity") == Some("lethal"));
        let pos = tf(lua_bool(prof.get("positional")));
        let tgt = tf(lua_bool(prof.get("targeted")));
        let lotus = tf(!prof.is_empty()
            && prof
                .get("lotus_reflectable")
                .map(|v| v != &serde_json::Value::Bool(false))
                .unwrap_or(true));
        let tether = inp.lua.tether_ranges.get(mname).cloned().unwrap_or(0.0);
        let tether = if tether <= 0.0 && mname == "modifier_pudge_dismember" {
            inp.lua
                .tether_ranges
                .get("modifier_pudge_dismember_pull")
                .cloned()
                .unwrap_or(0.0)
        } else {
            tether
        };
        let breaks_chan = tf(lua_bool(
            inp.lua
                .threats_on_self
                .get(mname)
                .and_then(|e| e.get("breaks_channel")),
        ));
        lines.push(format!(
            "    {{BuffId::{enum_m}, {mask_expr}, {tim_expr}, {del_expr}, {dt_expr}, {tether:.1}f, {pierce}, {lethal}, {pos}, {tgt}, {lotus}, {breaks_chan}}},"
        ));
    }
    lines.extend(["}};".to_string(), String::new()]);

    hero_lines.extend(
        [
            "namespace detail {",
            "",
            "template <typename EntryT, size_t N, typename KeyFn>",
            "constexpr const EntryT* BinaryFind(const std::array<EntryT, N>& arr, uint32_t key, KeyFn&& key_fn) noexcept {",
            "    size_t lo = 0;",
            "    size_t hi = N;",
            "    while (lo < hi) {",
            "        size_t mid = lo + ((hi - lo) >> 1);",
            "        uint32_t k = static_cast<uint32_t>(key_fn(arr[mid]));",
            "        if (k < key) lo = mid + 1;",
            "        else if (k > key) hi = mid;",
            "        else return &arr[mid];",
            "    }",
            "    return nullptr;",
            "}",
            "",
            "} // namespace detail",
            "",
        ]
        .iter()
        .map(|s| s.to_string())
    );

    lines.extend(
        [
            "constexpr const ItemSpec* FindItem(ItemId id) noexcept {",
            "    return detail::BinaryFind(kItems, static_cast<uint32_t>(id), [](const ItemSpec& s) noexcept { return s.id; });",
            "}",
            "",
            "// All alternative ingredient sets that combine into `result`.",
            "constexpr std::span<const RecipeSpec> RecipesFor(ItemId result) noexcept {",
            "    size_t first = 0;",
            "    while (first < kRecipes.size() && kRecipes[first].result < result)",
            "        ++first;",
            "    size_t last = first;",
            "    while (last < kRecipes.size() && kRecipes[last].result == result)",
            "        ++last;",
            "    return {kRecipes.data() + first, last - first};",
            "}",
            "",
            "constexpr bool HasRecipe(ItemId result) noexcept {",
            "    return !RecipesFor(result).empty();",
            "}",
            "",
        ]
        .iter()
        .map(|s| s.to_string())
    );

    hero_lines.extend(
        [
            "// Level 10..25 talent choices for a hero (may be empty).",
            "constexpr std::span<const AbilityId> TalentsFor(HeroId hero) noexcept {",
            "    for (const HeroTalentSpec& t : kHeroTalents) {",
            "        if (t.hero == hero)",
            "            return {t.talents, t.talent_count};",
            "    }",
            "    return {};",
            "}",
            "",
            "constexpr bool HasTalent(HeroId hero, AbilityId talent) noexcept {",
            "    for (AbilityId id : TalentsFor(hero))",
            "        if (id == talent) return true;",
            "    return false;",
            "}",
            "",
            "// Selectable facets declared for a hero (name only).",
            "constexpr std::span<const HeroFacetSpec> FacetsFor(HeroId hero) noexcept {",
            "    size_t first = 0;",
            "    while (first < kHeroFacets.size() && kHeroFacets[first].hero < hero)",
            "        ++first;",
            "    size_t last = first;",
            "    while (last < kHeroFacets.size() && kHeroFacets[last].hero == hero)",
            "        ++last;",
            "    return {kHeroFacets.data() + first, last - first};",
            "}",
            "",
            "constexpr const HeroFacetSpec* FindFacet(HeroId hero, uint32_t name_hash) noexcept {",
            "    for (const HeroFacetSpec& f : FacetsFor(hero))",
            "        if (f.name_hash == name_hash) return &f;",
            "    return nullptr;",
            "}",
            "",
        ]
        .iter()
        .map(|s| s.to_string()),
    );

    lines.extend(
        [
            "constexpr const AbilitySpec* FindAbility(AbilityId id) noexcept {",
            "    return detail::BinaryFind(kAbilities, static_cast<uint32_t>(id), [](const AbilitySpec& s) noexcept { return s.id; });",
            "}",
            "",
        ]
        .iter()
        .map(|s| s.to_string())
    );

    hero_lines.extend(
        [
            "constexpr const HeroSpec* FindHero(HeroId id) noexcept {",
            "    return detail::BinaryFind(kHeroes, static_cast<uint32_t>(id), [](const HeroSpec& s) noexcept { return s.id; });",
            "}",
            "",
            "constexpr const HeroRoleSpec* FindHeroRoles(HeroId id) noexcept {",
            "    return detail::BinaryFind(kHeroRoles, static_cast<uint32_t>(id), [](const HeroRoleSpec& s) noexcept { return s.hero; });",
            "}",
            "",
            "} // namespace dota::db",
            "",
        ]
        .iter()
        .map(|s| s.to_string())
    );

    lines.extend(
        [
            "constexpr const ThreatSpec* FindThreat(BuffId id) noexcept {",
            "    return detail::BinaryFind(kThreats, static_cast<uint32_t>(id), [](const ThreatSpec& s) noexcept { return s.buff_id; });",
            "}",
            "",
            "constexpr int32_t ItemCost(ItemId id) noexcept {",
            "    const ItemSpec* s = FindItem(id);",
            "    return s ? static_cast<int32_t>(s->cost) : 0;",
            "}",
            "",
            "// Recipe gold paid upfront (ItemCost of the item_recipe_* item).",
            "constexpr uint16_t RecipeCost(ItemId result) noexcept {",
            "    for (const RecipeSpec& r : kRecipes)",
            "        if (r.result == result) return r.recipe_cost;",
            "    return 0;",
            "}",
            "",
            "// Components of the first recipe alternative (lexicographically",
            "// smallest); use RecipesFor() to enumerate all alternatives.",
            "constexpr std::span<const ItemId> ComponentsOf(ItemId result) noexcept {",
            "    for (const RecipeSpec& r : kRecipes)",
            "        if (r.result == result) return {r.components, r.component_count};",
            "    return {};",
            "}",
            "",
            "// Cheapest full build price: recipe gold + cheapest alternative.",
            "constexpr int32_t BuildCost(ItemId result) noexcept {",
            "    int32_t best = -1;",
            "    for (const RecipeSpec& r : kRecipes) {",
            "        if (r.result != result) continue;",
            "        int32_t total = static_cast<int32_t>(r.recipe_cost);",
            "        for (uint8_t i = 0; i < r.component_count; ++i)",
            "            total += ItemCost(r.components[i]);",
            "        if (best < 0 || total < best) best = total;",
            "    }",
            "    return best < 0 ? 0 : best;",
            "}",
            "",
            "constexpr Enum::SaveKind ItemSaveKinds(ItemId id) noexcept {",
            "    const ItemSpec* s = FindItem(id);",
            "    return s ? s->save_kinds : Enum::SaveKind::None;",
            "}",
            "",
            "constexpr Distance ItemPushDistance(ItemId id) noexcept {",
            "    const ItemSpec* s = FindItem(id);",
            "    return Distance{s ? s->push_distance : 0.0f};",
            "}",
            "",
            "constexpr Distance ItemSelfPushDistance(ItemId id) noexcept {",
            "    const ItemSpec* s = FindItem(id);",
            "    return Distance{s ? s->self_push_distance : 0.0f};",
            "}",
            "",
            "constexpr Enum::SaveKind ThreatCounterMask(BuffId id) noexcept {",
            "    const ThreatSpec* t = FindThreat(id);",
            "    return t ? t->counter_mask : Enum::SaveKind::None;",
            "}",
            "",
            "constexpr Distance TetherBreakRange(BuffId id) noexcept {",
            "    const ThreatSpec* t = FindThreat(id);",
            "    return Distance{t ? t->tether_break_range : 0.0f};",
            "}",
            "",
            "constexpr std::span<const ItemId> LinkensPoppers() noexcept {",
            "    return {kLinkensPoppers.data(), kLinkensPoppers.size()};",
            "}",
            "",
            "constexpr bool IsNuke(const AbilitySpec& spec) noexcept {",
            "    return spec.is_nuke || spec.damage > 0.0f;",
            "}",
            "constexpr bool IsDisable(const AbilitySpec& spec) noexcept {",
            "    return spec.is_stun_or_disable;",
            "}",
            "constexpr bool IsSave(const AbilitySpec& spec) noexcept {",
            "    return spec.is_heal || spec.is_shield || spec.is_mana_restore;",
            "}",
            "constexpr bool IsNuke(AbilityId id) noexcept {",
            "    const AbilitySpec* spec = FindAbility(id);",
            "    return spec && IsNuke(*spec);",
            "}",
            "constexpr bool IsDisable(AbilityId id) noexcept {",
            "    const AbilitySpec* spec = FindAbility(id);",
            "    return spec && IsDisable(*spec);",
            "}",
            "constexpr bool IsSave(AbilityId id) noexcept {",
            "    const AbilitySpec* spec = FindAbility(id);",
            "    return spec && IsSave(*spec);",
            "}",
            "constexpr bool IsNeutralItem(ItemId id) noexcept {",
            "    const ItemSpec* spec = FindItem(id);",
            "    return spec && spec->neutral_tier > 0;",
            "}",
            "constexpr uint8_t NeutralTier(ItemId id) noexcept {",
            "    const ItemSpec* spec = FindItem(id);",
            "    return spec ? spec->neutral_tier : 0u;",
            "}",
            "",
            "} // namespace dota::db",
            "",
        ]
        .iter()
        .map(|s| s.to_string())
    );

    let spec_text = render_game_database_spec(banner, recipe_max_components);
    (lines.join("\n"), spec_text, hero_lines.join("\n"))
}
