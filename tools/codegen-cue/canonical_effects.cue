package codegen

// K4: ability -> modifier links + modifier states/roles (SAM-138).
//
// Curated pins with justification (codegen_v4.md §1 п.1: ручные правки —
// CUE-оверрайды с обоснованием и тестом). Источник этих фактов — Curated;
// эвристика по имени (modifier_<ability>[_suffix]) без пина в kIs* не
// попадает. Каждая строка modifierStates обязана ссылаться на существующий
// модификатор (проверяет unit-тест effects против BuffId из domain_ids).

// Состояния из задачи К4 (все 13). Disable дают только CC-состояния:
// Stunned, Hexed, Rooted, Silenced, Muted, Disarmed, Sleep, Fear, Taunt,
// Break. Invulnerable, MagicImmune, Invisible — состояния себя (BKB:
// MagicImmune на себя — не Disable, см. QA задачи).
#ModifierState: "Stunned" | "Hexed" | "Rooted" | "Silenced" | "Muted" | "Disarmed" | "Sleep" | "Fear" | "Taunt" | "Break" | "Invulnerable" | "MagicImmune" | "Invisible"

// Роли, выводимые по модификатору (задача К4: Shield, HealthRestore,
// ManaRestore — по CUE-таблице модификаторов).
#ModifierRole: "Shield" | "HealthRestore" | "ManaRestore"

#AbilityModifierPin: {
    ability:   string & =~"^[a-z0-9_]+$"
    modifiers: [...string & =~"^modifier_[a-z0-9_]+$"]
}

#ModifierSemantics: {
    modifier: string & =~"^modifier_[a-z0-9_]+$"
    states: [...#ModifierState]
    roles: [...#ModifierRole]
}

// Пины связей (обоснование: KV игры модификатор не называет — его
// накладывает код способности; связь закреплена чтением тултипов и
// фактов wrapper-TS; неоднозначные — только через этот список).
abilityModifiers: [...#AbilityModifierPin] & [
    {ability: "lion_impale", modifiers: ["modifier_lion_impale"]},
    {ability: "lion_voodoo", modifiers: ["modifier_lion_voodoo"]},
    {ability: "lion_mana_drain", modifiers: ["modifier_lion_mana_drain"]},
    {ability: "item_sheepstick", modifiers: ["modifier_sheepstick_debuff"]},
    {ability: "item_black_king_bar", modifiers: ["modifier_black_king_bar_immune"]},
    {ability: "abaddon_aphotic_shield", modifiers: ["modifier_abaddon_aphotic_shield"]},
    {ability: "item_bottle", modifiers: ["modifier_bottle_regeneration"]},
]

// Состояния и роли модификаторов. Начать — с героев и предметов с активкой.
modifierStates: [...#ModifierSemantics] & [
    {modifier: "modifier_lion_impale", states: ["Stunned"], roles: []},
    {modifier: "modifier_lion_voodoo", states: ["Hexed"], roles: []},
    {modifier: "modifier_lion_mana_drain", states: [], roles: []},
    {modifier: "modifier_sheepstick_debuff", states: ["Hexed", "Silenced", "Disarmed"], roles: []},
    {modifier: "modifier_black_king_bar_immune", states: ["MagicImmune"], roles: []},
    {modifier: "modifier_abaddon_aphotic_shield", states: [], roles: ["Shield"]},
    {modifier: "modifier_bottle_regeneration", states: [], roles: ["HealthRestore", "ManaRestore"]},
]
