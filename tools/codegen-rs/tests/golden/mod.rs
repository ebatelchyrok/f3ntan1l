//! Hermetic K6 golden tests (SAM-143): the five QA abilities render the
//! new class form without game files. Fixtures mirror the committed CUE
//! pins (`semanticMethods`) and kind pins; `discover_abilities` feeds the
//! same `AbilityMeta` shape in production (fail-closed pin matching,
//! `Target` mapping, K4 roles/disables/applies).

use super::*;

fn tables() -> crate::classes::ClassTables {
    crate::classes::ClassTables {
        schema_types: vec![],
        field_prefixes: vec![],
        sdk_type_names: vec![],
        cpp_win_macros: vec![],
        ability_base_reserved: vec![],
        item_base_reserved: vec![],
        modifier_base_reserved: vec![],
        hero_base_reserved: vec![],
        blob_types: vec![],
        uniform_aliases: vec![],
        lua_behavior_flags: vec![],
    }
}

fn kinds() -> crate::kinds::KindTables {
    let pin = |key: &str, rtype: &str| crate::kinds::TypePin {
        key: key.to_string(),
        rtype: rtype.to_string(),
    };
    crate::kinds::KindTables {
        pins: vec![
            pin("damage", "Damage"),
            pin("duration", "Duration"),
            pin("area_of_effect", "Distance"),
            pin("length_buffer", "Distance"),
            pin("width", "Distance"),
            pin("damage_per_kill", "Damage"),
            pin("mana_per_second", "Mana"),
            pin("break_distance", "Distance"),
        ],
        force_float: vec![],
        bool_prefixes: vec![],
        qualifiers: vec![],
        duration_nouns: vec![],
        duration_pairs: vec![],
        generic_excludes: vec![],
        distance_nouns: vec![],
        speed_nouns: vec![],
    }
}

/// The committed `semanticMethods` CUE rows production feeds the render.
fn cue_pins() -> Vec<SemanticPin> {
    let row = |ability: &str, method: &str, special: &str| SemanticPin {
        ability: ability.to_string(),
        method: method.to_string(),
        special: special.to_string(),
        note: "golden fixture (mirrors canonical_semantic_methods.cue)".to_string(),
    };
    vec![
        row("lion_impale", "StunDuration", "duration"),
        row("lion_voodoo", "HexDuration", "duration"),
        row("invoker_sun_strike", "AoERadius", "area_of_effect"),
    ]
}

#[allow(clippy::too_many_arguments)]
fn meta(
    raw: &str,
    cls: &str,
    folder: &str,
    target: Target,
    specials: &[&str],
    roles: [bool; 5],
    disables: &[&str],
    applies: &[&str],
) -> AbilityMeta {
    let sp: Vec<String> = specials.iter().map(|s| s.to_string()).collect();
    let semantics =
        crate::classes::match_semantic_pins(raw, &sp, &cue_pins(), &HashSet::new()).unwrap();
    AbilityMeta {
        cpp_cls: cls.to_string(),
        enum_ident: cls.to_string(),
        raw_name: raw.to_string(),
        hero_folder: folder.to_string(),
        specials: sp,
        roles,
        fields: vec![],
        behaviors: HashSet::new(),
        behavior_facts: HashMap::new(),
        base_cls: "CAbilityBase".to_string(),
        role_facts: [None, None, None, None, None],
        target,
        doc: ability_doc_lines(raw, target, None, None),
        disables: disables.iter().map(|s| s.to_string()).collect(),
        applies: applies.iter().map(|s| s.to_string()).collect(),
        semantics,
    }
}

fn render(m: &AbilityMeta, upgrades: &HashMap<String, crate::upgrades::SpecialUpgrade>) -> String {
    let sp_map: HashMap<String, String> = [
        ("duration", "Duration"),
        ("damage", "Damage"),
        ("length_buffer", "LengthBuffer"),
        ("width", "Width"),
        ("damage_per_kill", "DamagePerKill"),
        ("area_of_effect", "AreaOfEffect"),
        ("mana_per_second", "ManaPerSecond"),
        ("break_distance", "BreakDistance"),
    ]
    .iter()
    .map(|(k, v)| (k.to_string(), v.to_string()))
    .collect();
    let (group, lines) = render_ability_class(
        m,
        &sp_map,
        &tables(),
        &kinds(),
        &crate::kinds::GameFacts::empty(),
        upgrades,
    );
    assert_eq!(group, m.hero_folder);
    lines.join("\n")
}

fn ups(entries: &[(&str, Vec<f64>)]) -> HashMap<String, crate::upgrades::SpecialUpgrade> {
    let mut out = HashMap::new();
    for (raw, base) in entries {
        out.insert(
            raw.to_string(),
            crate::upgrades::SpecialUpgrade {
                base: base.clone(),
                ..Default::default()
            },
        );
    }
    out
}

#[test]
fn golden_lion_impale() {
    // QA-позитив: stun по факту (StunDuration + Stun в kDisables).
    let m = meta(
        "lion_impale",
        "LionImpale",
        "lion",
        Target::PointOrUnit,
        &["duration", "damage", "length_buffer", "width"],
        [true, true, false, false, false],
        &["Stunned"],
        &["Modifier_LionImpale"],
    );
    let text = render(
        &m,
        &ups(&[
            ("duration", vec![1.2, 1.5, 1.8, 2.1]),
            ("damage", vec![80.0, 140.0, 200.0, 260.0]),
        ]),
    );
    assert!(text.contains(
        "class LionImpale : public dota::AbilityOf<LionImpale, dota::Target::PointOrUnit> {"
    ));
    assert!(text.contains(
        "using dota::AbilityOf<LionImpale, dota::Target::PointOrUnit>::AbilityOf;"
    ));
    assert!(text.contains(
        "static constexpr AbilityTraits kTraits = AbilityTrait::Nuke | AbilityTrait::Disable;"
    ));
    assert!(text.contains("static constexpr DisableSet kDisables = Disable::Stun;"));
    assert!(text.contains(
        "static constexpr BuffId kAppliesData[] = {BuffId::Modifier_LionImpale};"
    ));
    assert!(text.contains("static constexpr fn::Span<const BuffId> kApplies{kAppliesData};"));
    assert!(text.contains(
        "[[deprecated(\"use kTraits (K6 roles bitset)\")] static constexpr bool kIsNuke = true;"
    ));
    assert!(text.contains("Special<dota::Duration> StunDuration() const noexcept"));
    assert!(text.contains("Special<dota::Damage> Damage() const noexcept"));
    assert!(text.contains("Special<dota::Distance> LengthBuffer() const noexcept"));
    assert!(text.contains("/// game: lion_impale · target: point or unit"));
    assert!(!text.contains("Value("));
    assert!(!text.contains("Special_"));
    assert!(!text.contains("return 0"));
}

#[test]
fn golden_lion_voodoo() {
    // QA: hex по факту (HexDuration + Hex в kDisables), не нюк.
    let m = meta(
        "lion_voodoo",
        "LionVoodoo",
        "lion",
        Target::Unit,
        &["duration", "damage"],
        [false, true, false, false, false],
        &["Hexed"],
        &["Modifier_LionVoodoo"],
    );
    let text = render(&m, &ups(&[("duration", vec![2.5, 3.0, 3.5, 4.0])]));
    assert!(text.contains(
        "class LionVoodoo : public dota::AbilityOf<LionVoodoo, dota::Target::Unit> {"
    ));
    assert!(text.contains("static constexpr AbilityTraits kTraits = AbilityTrait::Disable;"));
    assert!(text.contains("static constexpr DisableSet kDisables = Disable::Hex;"));
    assert!(text.contains(
        "static constexpr BuffId kAppliesData[] = {BuffId::Modifier_LionVoodoo};"
    ));
    assert!(text.contains("Special<dota::Duration> HexDuration() const noexcept"));
    assert!(!text.contains("StunDuration"));
    assert!(!text.contains("Value("));
    assert!(!text.contains("Special_"));
    assert!(!text.contains("return 0"));
}

#[test]
fn golden_lion_mana_drain() {
    // QA-негатив: стан отсутствует и как метод, и как факт.
    let m = meta(
        "lion_mana_drain",
        "LionManaDrain",
        "lion",
        Target::Unit,
        &["mana_per_second", "break_distance", "duration"],
        [false, false, false, false, false],
        &[],
        &["Modifier_LionManaDrain"],
    );
    let text = render(&m, &ups(&[("mana_per_second", vec![20.0, 40.0, 60.0, 80.0])]));
    assert!(text.contains(
        "class LionManaDrain : public dota::AbilityOf<LionManaDrain, dota::Target::Unit> {"
    ));
    assert!(text.contains("static constexpr AbilityTraits kTraits = AbilityTraits{};"));
    assert!(text.contains("static constexpr DisableSet kDisables = DisableSet{};"));
    assert!(text.contains(
        "static constexpr BuffId kAppliesData[] = {BuffId::Modifier_LionManaDrain};"
    ));
    assert!(text.contains("Special<dota::Mana> ManaPerSecond() const noexcept"));
    assert!(!text.contains("StunDuration"));
    assert!(!text.contains("Value("));
    assert!(!text.contains("Special_"));
    assert!(!text.contains("return 0"));
}

#[test]
fn golden_lion_finger_of_death() {
    // QA: нюк с талантом и аганимом в kData, прочий спешл — живой строкой.
    let m = meta(
        "lion_finger_of_death",
        "LionFingerOfDeath",
        "lion",
        Target::Unit,
        &["damage", "damage_per_kill"],
        [true, false, false, false, false],
        &[],
        &["Modifier_LionFingerOfDeath"],
    );
    let mut upgrades = ups(&[("damage", vec![570.0, 685.0, 800.0])]);
    upgrades.insert(
        "damage".to_string(),
        crate::upgrades::SpecialUpgrade {
            base: vec![570.0, 685.0, 800.0],
            scepter: vec![100.0],
            ..Default::default()
        },
    );
    upgrades.insert(
        "damage_per_kill".to_string(),
        crate::upgrades::SpecialUpgrade {
            base: vec![20.0],
            talent_name: Some("special_bonus_unique_lion_8".to_string()),
            talent: vec![20.0],
            talent_op: '+',
            ..Default::default()
        },
    );
    let text = render(&m, &upgrades);
    assert!(text.contains(
        "class LionFingerOfDeath : public dota::AbilityOf<LionFingerOfDeath, dota::Target::Unit> {"
    ));
    assert!(text.contains("static constexpr AbilityTraits kTraits = AbilityTrait::Nuke;"));
    assert!(text.contains("static constexpr DisableSet kDisables = DisableSet{};"));
    assert!(text.contains(
        "static constexpr BuffId kAppliesData[] = {BuffId::Modifier_LionFingerOfDeath};"
    ));
    assert!(text.contains("Special<dota::Damage> Damage() const noexcept"));
    assert!(text.contains("Special<dota::Damage> DamagePerKill() const noexcept"));
    assert!(text.contains("static constexpr float kDamageLevels[] = {570.0f, 685.0f, 800.0f};"));
    assert!(text.contains("special_bonus_unique_lion_8 (+)"));
    assert!(!text.contains("Value("));
    assert!(!text.contains("Special_"));
    assert!(!text.contains("return 0"));
}

#[test]
fn golden_invoker_sun_strike() {
    // QA: точечный нюк, радиус — семантический метод из area_of_effect.
    let m = meta(
        "invoker_sun_strike",
        "InvokerSunStrike",
        "invoker",
        Target::Point,
        &["area_of_effect", "damage"],
        [true, false, false, false, false],
        &[],
        &["Modifier_SunStrike"],
    );
    let text = render(&m, &ups(&[("damage", vec![100.0, 150.0, 200.0, 250.0])]));
    assert!(text.contains(
        "class InvokerSunStrike : public dota::AbilityOf<InvokerSunStrike, dota::Target::Point> {"
    ));
    assert!(text.contains(
        "using dota::AbilityOf<InvokerSunStrike, dota::Target::Point>::AbilityOf;"
    ));
    assert!(text.contains("static constexpr AbilityTraits kTraits = AbilityTrait::Nuke;"));
    assert!(text.contains(
        "static constexpr BuffId kAppliesData[] = {BuffId::Modifier_SunStrike};"
    ));
    assert!(text.contains("Special<dota::Distance> AoERadius() const noexcept"));
    assert!(text.contains("Special<dota::Damage> Damage() const noexcept"));
    assert!(!text.contains("AreaOfEffect()"));
    assert!(!text.contains("Value("));
    assert!(!text.contains("Special_"));
    assert!(!text.contains("return 0"));
}
