// Canonical pin tables ported from tools/gen_domain_sdk.py.
//
// These lists are the reference generator's hand-curated CANONICAL_* data:
// the ids below are emitted first and are never renamed by data-derived
// discovery. tools/fenv-codegen/src/self-check in main.cpp asserts that
// every canonical row is present in the emitted enums.
#include "canonical_tables.hpp"

namespace fentanyl::codegen {
namespace {

constexpr CanonicalSpecialKey kSpecialKeys[] = {
    {"BlinkRange", "blink_range"},
    {"BlinkRangeClamp", "blink_range_clamp"},
    {"BlinkDamageCooldown", "blink_damage_cooldown"},
    {"SheepDuration", "sheep_duration"},
    {"SheepMovementSpeed", "sheep_movement_speed"},
    {"ManaRestore", "mana_restore"},
    {"HealthRestore", "health_restore"},
    {"LaserDamage", "laser_damage"},
    {"DurationHero", "duration_hero"},
    {"RadiusExplosion", "radius_explosion"},
    {"Radius", "radius"},
    {"SplashRadius", "splash_radius"},
    {"Damage", "damage"},
    {"Duration", "duration"},
    {"OutpostRadius", "outpost_radius"},
    {"FluxDuration", "duration"},
    {"FluxDamagePerSecond", "damage_per_second"},
    {"FluxSearchRadius", "search_radius_scepter"},
    {"SparkDamage", "spark_damage"},
    {"SparkRadius", "radius"},
    {"SparkActivationDelay", "activation_delay"},
    {"TempestDuration", "duration"},
    {"MagneticAttackSpeed", "attack_speed_bonus"},
    {"PushLength", "push_length"},
    {"DamageAbsorb", "damage_absorb"},
    {"ShieldDuration", "buff_duration"},
    {"AbilityCooldown", "AbilityCooldown"},
    {"BonusDamage", "bonus_damage"},
    {"BonusArmor", "bonus_armor"},
    {"BonusAttackSpeed", "bonus_attack_speed"},
    {"BonusHealth", "bonus_health"},
    {"Speed", "speed"},
    {"BonusIntellect", "bonus_intellect"},
    {"BonusStrength", "bonus_strength"},
    {"BonusManaRegen", "bonus_mana_regen"},
    {"SlowDuration", "slow_duration"},
    {"AbilityCastRange", "AbilityCastRange"},
    {"ProjectileSpeed", "projectile_speed"},
    {"BonusMana", "bonus_mana"},
    {"StunDuration", "stun_duration"},
    {"BonusAllStats", "bonus_all_stats"},
    {"BonusAgility", "bonus_agility"},
    {"AuraRadius", "aura_radius"},
    {"Slow", "slow"},
    {"BonusMovementSpeed", "bonus_movement_speed"},
    {"DebuffDuration", "debuff_duration"},
    {"MovementSlow", "movement_slow"},
    {"AbilityManaCost", "AbilityManaCost"},
    {"MovementSpeed", "movement_speed"},
    {"ManaRegen", "mana_regen"},
    {"VisionRadius", "vision_radius"},
    {"AttackSpeed", "attack_speed"},
    {"AbilityCharges", "AbilityCharges"},
    {"TickInterval", "tick_interval"},
    {"TickRate", "tick_rate"},
    {"KnockbackDuration", "knockback_duration"},
    {"Range", "range"},
    {"NeutralChanceToCast", "neutral_chance_to_cast"},
    {"NeutralCastAttemptCooldown", "neutral_cast_attempt_cooldown"},
    {"SpellAmp", "spell_amp"},
    {"HealthRegen", "health_regen"},
    {"AbilityChargeRestoreTime", "AbilityChargeRestoreTime"},
    {"StatusResistance", "status_resistance"},
    {"HpRegen", "hp_regen"},
    {"BaseDamage", "base_damage"},
    {"KnockbackDistance", "knockback_distance"},
    {"MaxStacks", "max_stacks"},
    {"CastRangeBonus", "cast_range_bonus"},
    {"ModelScale", "model_scale"},
    {"MagicResistance", "magic_resistance"},
    {"LingerDuration", "linger_duration"},
    {"MaxLevel", "max_level"},
    {"MaxCharges", "max_charges"},
    {"MagicResist", "magic_resist"},
    {"BonusAttackRange", "bonus_attack_range"},
    {"Armor", "armor"},
    {"VisionDuration", "vision_duration"},
    {"AttackRangeBonus", "attack_range_bonus"},
    {"MovespeedSlow", "movespeed_slow"},
    {"Delay", "delay"},
    {"DamagePct", "damage_pct"},
    {"IllusionDuration", "illusion_duration"},
    {"DamageInterval", "damage_interval"},
    {"Evasion", "evasion"},
    {"DamageReduction", "damage_reduction"},
    {"FadeTime", "fade_time"},
    {"DamageThreshold", "damage_threshold"},
    {"MaxDistance", "max_distance"},
    {"ImpactRadius", "impact_radius"},
    {"BurnDuration", "burn_duration"},
    {"MoveSpeed", "move_speed"},
    {"CastRange", "cast_range"},
    {"StackDuration", "stack_duration"},
    {"ImpactDamage", "impact_damage"},
    {"CastAnimation", "cast_animation"},
    {"SpellLifesteal", "spell_lifesteal"},
    {"AnimationRate", "animation_rate"},
    {"DamageDelay", "damage_delay"},
    {"MaxDuration", "max_duration"},
    {"ThinkInterval", "think_interval"},
    {"AuraHealthRegen", "aura_health_regen"},
    {"PaintDuration", "paint_duration"},
    {"BurnInterval", "burn_interval"},
    {"CritMultiplier", "crit_multiplier"},
    {"Value", "value"},
    {"BonusSpellAmp", "bonus_spell_amp"},
    {"ArmorReduction", "armor_reduction"},
    {"MaxDamage", "max_damage"},
    {"AreaOfEffect", "area_of_effect"},
    {"TurnRate", "turn_rate"},
    {"SilenceDuration", "silence_duration"},
    {"AttackDamage", "attack_damage"},
    {"DamageBonus", "damage_bonus"},
    {"Count", "count"},
    {"IllusionEffectiveness", "illusion_effectiveness"},
    {"AbilityDuration", "AbilityDuration"},
    {"AttackSlow", "attack_slow"},
    {"HpRegenAmp", "hp_regen_amp"},
    {"SlowPct", "slow_pct"},
    {"Health", "health"},
    {"SlowResistance", "slow_resistance"},
};

constexpr CanonicalSpecialType kSpecialTypes[] = {
    {"blink_range", "Distance"},
    {"blink_range_clamp", "Distance"},
    {"blink_damage_cooldown", "Duration"},
    {"sheep_duration", "Duration"},
    {"sheep_movement_speed", "float"},
    {"mana_restore", "Mana"},
    {"health_restore", "Health"},
    {"laser_damage", "Damage"},
    {"duration_hero", "Duration"},
    {"radius_explosion", "Distance"},
    {"radius", "Distance"},
    {"splash_radius", "Distance"},
    {"damage", "Damage"},
    {"duration", "Duration"},
    {"outpost_radius", "Distance"},
    {"damage_per_second", "Damage"},
    {"search_radius_scepter", "Distance"},
    {"spark_damage", "Damage"},
    {"activation_delay", "Duration"},
    {"buff_duration", "Duration"},
    {"attack_speed_bonus", "float"},
    {"push_length", "Distance"},
    {"damage_absorb", "Damage"},
    {"AbilityCooldown", "Duration"},
    {"bonus_damage", "Damage"},
    {"bonus_armor", "float"},
    {"bonus_attack_speed", "float"},
    {"bonus_health", "Health"},
    {"speed", "float"},
    {"bonus_intellect", "float"},
    {"bonus_strength", "float"},
    {"bonus_mana_regen", "float"},
    {"slow_duration", "Duration"},
    {"AbilityCastRange", "Distance"},
    {"projectile_speed", "Distance"},
    {"bonus_mana", "Mana"},
    {"stun_duration", "Duration"},
    {"bonus_all_stats", "float"},
    {"bonus_agility", "float"},
    {"aura_radius", "Distance"},
    {"slow", "float"},
    {"bonus_movement_speed", "float"},
    {"debuff_duration", "Duration"},
    {"movement_slow", "float"},
    {"AbilityManaCost", "Mana"},
    {"movement_speed", "float"},
    {"mana_regen", "float"},
    {"vision_radius", "Distance"},
    {"attack_speed", "float"},
    {"AbilityCharges", "float"},
    {"tick_interval", "Duration"},
    {"tick_rate", "float"},
    {"knockback_duration", "Duration"},
    {"range", "Distance"},
    {"neutral_chance_to_cast", "float"},
    {"neutral_cast_attempt_cooldown", "Duration"},
    {"spell_amp", "float"},
    {"health_regen", "float"},
    {"AbilityChargeRestoreTime", "Duration"},
    {"status_resistance", "float"},
    {"hp_regen", "float"},
    {"base_damage", "Damage"},
    {"knockback_distance", "Distance"},
    {"max_stacks", "float"},
    {"cast_range_bonus", "Distance"},
    {"model_scale", "float"},
    {"magic_resistance", "float"},
    {"linger_duration", "Duration"},
    {"max_level", "float"},
    {"max_charges", "float"},
    {"movespeed", "float"},
    {"magic_resist", "float"},
    {"bonus_attack_range", "Distance"},
    {"armor", "float"},
    {"vision_duration", "Duration"},
    {"attack_range_bonus", "Distance"},
    {"movespeed_slow", "float"},
    {"delay", "Duration"},
    {"damage_pct", "float"},
    {"illusion_duration", "Duration"},
    {"damage_interval", "Duration"},
    {"evasion", "float"},
    {"damage_reduction", "float"},
    {"fade_time", "Duration"},
    {"damage_threshold", "float"},
    {"max_distance", "Distance"},
    {"impact_radius", "Distance"},
    {"burn_duration", "Duration"},
    {"move_speed", "float"},
    {"cast_range", "Distance"},
    {"stack_duration", "Duration"},
    {"impact_damage", "Damage"},
    {"cast_animation", "float"},
    {"spell_lifesteal", "float"},
    {"animation_rate", "float"},
    {"damage_delay", "Duration"},
    {"max_duration", "Duration"},
    {"think_interval", "Duration"},
    {"aura_health_regen", "float"},
    {"paint_duration", "Duration"},
    {"burn_interval", "Duration"},
    {"crit_multiplier", "float"},
    {"value", "float"},
    {"bonus_spell_amp", "float"},
    {"armor_reduction", "float"},
    {"bonus_movespeed", "float"},
    {"max_damage", "Damage"},
    {"area_of_effect", "Distance"},
    {"turn_rate", "float"},
    {"silence_duration", "Duration"},
    {"attack_damage", "Damage"},
    {"damage_bonus", "Damage"},
    {"count", "float"},
    {"illusion_effectiveness", "float"},
    {"AbilityDuration", "Duration"},
    {"attack_slow", "float"},
    {"hp_regen_amp", "float"},
    {"slow_pct", "float"},
    {"health", "Health"},
    {"slow_resistance", "float"},
    {"heal", "Health"},
    {"mana", "Mana"},
};

constexpr CanonicalItemSpecial kItemSpecials0[] = {
    {"MaxBlinkRange", "Distance", "BlinkRange"},
    {"ClampRange", "Distance", "BlinkRangeClamp"},
    {"DamageCooldown", "Duration", "BlinkDamageCooldown"},
};
constexpr CanonicalItemSpecial kItemSpecials1[] = {
    {"HexDuration", "Duration", "SheepDuration"},
    {"TargetMoveSpeed", "float", "SheepMovementSpeed"},
};
constexpr CanonicalItemSpecial kItemSpecials2[] = {
    {"ManaPerCharge", "Mana", "ManaRestore"},
    {"HealthPerCharge", "Health", "HealthRestore"},
};
constexpr CanonicalItemSpecial kItemSpecials5[] = {
    {"ManaPerCast", "Mana", "ManaRestore"},
};
constexpr CanonicalItemSpecial kItemSpecials7[] = {
    {"AvatarDuration", "Duration", "Duration"},
};
constexpr CanonicalItemSpecial kItemSpecials8[] = {
    {"PushDistance", "Distance", "PushLength"},
};
constexpr CanonicalItemSpecial kItemSpecials9[] = {
    {"PushDistance", "Distance", "PushLength"},
};
constexpr CanonicalItemSpecial kItemSpecials10[] = {
    {"CycloneDuration", "Duration", "Duration"},
};
constexpr CanonicalItemSpecial kItemSpecials11[] = {
    {"CycloneDuration", "Duration", "Duration"},
};
constexpr CanonicalItemSpecial kItemSpecials12[] = {
    {"ShellDuration", "Duration", "Duration"},
};
constexpr CanonicalItemSpecial kItemSpecials13[] = {
    {"SilenceDuration", "Duration", "Duration"},
};
constexpr CanonicalItemSpecial kItemSpecials14[] = {
    {"SilenceDuration", "Duration", "Duration"},
};
constexpr CanonicalItemSpecial kItemSpecials16[] = {
    {"BlastRadius", "Distance", "Radius"},
};
constexpr CanonicalItemSpecial kItemSpecials17[] = {
    {"BurstDamage", "Damage", "Damage"},
};
constexpr CanonicalItemSpecial kItemSpecials18[] = {
    {"BurstDamage", "Damage", "Damage"},
};
constexpr CanonicalItemSpecial kItemSpecials19[] = {
    {"EtherDuration", "Duration", "Duration"},
};
constexpr CanonicalItemSpecial kItemSpecials20[] = {
    {"BarrierAmount", "Damage", "DamageAbsorb"},
};
constexpr CanonicalItemSpecial kItemSpecials30[] = {
    {"RootRadius", "Distance", "Radius"},
};

constexpr CanonicalItem kItems[] = {
    {"BlinkDagger", "Blink", "item_blink", "CTargetedPointItem", kItemSpecials0, 3},
    {"Sheepstick", "Sheepstick", "item_sheepstick", "CTargetedUnitItem", kItemSpecials1, 2},
    {"Bottle", "Bottle", "item_bottle", "CNoTargetItem", kItemSpecials2, 2},
    {"PowerTreads", "PowerTreads", "item_power_treads", "CNoTargetItem", nullptr, 0},
    {"SoulRing", "SoulRing", "item_soul_ring", "CNoTargetItem", nullptr, 0},
    {"ArcaneBoots", "ArcaneBoots", "item_arcane_boots", "CNoTargetItem", kItemSpecials5, 1},
    {"PhaseBoots", "PhaseBoots", "item_phase_boots", "CNoTargetItem", nullptr, 0},
    {"BlackKingBar", "BlackKingBar", "item_black_king_bar", "CNoTargetItem", kItemSpecials7, 1},
    {"ForceStaff", "ForceStaff", "item_force_staff", "CTargetedUnitItem", kItemSpecials8, 1},
    {"HurricanePike", "HurricanePike", "item_hurricane_pike", "CTargetedUnitItem", kItemSpecials9, 1},
    {"EulsScepter", "EulsScepter", "item_cyclone", "CTargetedUnitItem", kItemSpecials10, 1},
    {"WindWaker", "WindWaker", "item_wind_waker", "CTargetedUnitItem", kItemSpecials11, 1},
    {"LotusOrb", "LotusOrb", "item_lotus_orb", "CTargetedUnitItem", kItemSpecials12, 1},
    {"Orchid", "Orchid", "item_orchid", "CTargetedUnitItem", kItemSpecials13, 1},
    {"Bloodthorn", "Bloodthorn", "item_bloodthorn", "CTargetedUnitItem", kItemSpecials14, 1},
    {"AbyssalBlade", "AbyssalBlade", "item_abyssal_blade", "CTargetedUnitItem", nullptr, 0},
    {"ShivasGuard", "ShivasGuard", "item_shivas_guard", "CNoTargetItem", kItemSpecials16, 1},
    {"Dagon", "Dagon", "item_dagon", "CTargetedUnitItem", kItemSpecials17, 1},
    {"Dagon5", "Dagon5", "item_dagon_5", "CTargetedUnitItem", kItemSpecials18, 1},
    {"EtherealBlade", "EtherealBlade", "item_ethereal_blade", "CTargetedUnitItem", kItemSpecials19, 1},
    {"GlimmerCape", "GlimmerCape", "item_glimmer_cape", "CTargetedUnitItem", kItemSpecials20, 1},
    {"MantaStyle", "MantaStyle", "item_manta", "CNoTargetItem", nullptr, 0},
    {"LinkensSphere", "LinkensSphere", "item_sphere", "CTargetedUnitItem", nullptr, 0},
    {"MagicWand", "MagicWand", "item_magic_wand", "CNoTargetItem", nullptr, 0},
    {"MagicStick", "MagicStick", "item_magic_stick", "CNoTargetItem", nullptr, 0},
    {"Pipe", "Pipe", "item_pipe", "CNoTargetItem", nullptr, 0},
    {"CrimsonGuard", "CrimsonGuard", "item_crimson_guard", "CNoTargetItem", nullptr, 0},
    {"Mekansm", "Mekansm", "item_mekansm", "CNoTargetItem", nullptr, 0},
    {"GuardianGreaves", "GuardianGreaves", "item_guardian_greaves", "CNoTargetItem", nullptr, 0},
    {"RodOfAtos", "RodOfAtos", "item_rod_of_atos", "CTargetedUnitItem", nullptr, 0},
    {"Gleipnir", "Gleipnir", "item_gungir", "CTargetedPointItem", kItemSpecials30, 1},
    {"Nullifier", "Nullifier", "item_nullifier", "CTargetedUnitItem", nullptr, 0},
    {"ShadowBlade", "ShadowBlade", "item_invis_sword", "CNoTargetItem", nullptr, 0},
    {"SilverEdge", "SilverEdge", "item_silver_edge", "CNoTargetItem", nullptr, 0},
};

constexpr CanonicalBuff kBuffs[] = {
    {"FountainAura", "Modifier_FountainAuraBuff", "modifier_fountain_aura_buff"},
    {"BottleRegen", "Modifier_BottleRegeneration", "modifier_bottle_regeneration"},
    {"SheepstickHex", "Modifier_SheepstickDebuff", "modifier_sheepstick_debuff"},
    {"EulsCyclone", "Modifier_EulCyclone", "modifier_eul_cyclone"},
    {"BlackKingBarImmune", "Modifier_BlackKingBarImmune", "modifier_black_king_bar_immune"},
    {"LinkensSphere", "Modifier_ItemSphereTarget", "modifier_item_sphere_target"},
    {"LotusOrbActive", "Modifier_ItemLotusOrbActive", "modifier_item_lotus_orb_active"},
    {"GlimmerCape", "Modifier_ItemGlimmerCapeFade", "modifier_item_glimmer_cape_fade"},
    {"ShallowGrave", "Modifier_DazzleShallowGrave", "modifier_dazzle_shallow_grave"},
    {"FalsePromise", "Modifier_OracleFalsePromiseTimer", "modifier_oracle_false_promise_timer"},
    {"AphoticShield", "Modifier_AbaddonAphoticShield", "modifier_abaddon_aphotic_shield"},
    {"Teleporting", "Modifier_Teleporting", "modifier_teleporting"},
    {"ArcFluxAlone", "Modifier_ArcWarden_FluxAlone", "modifier_arc_warden_flux_alone"},
    {"TempestDouble", "Modifier_ArcWarden_TempestDouble", "modifier_arc_warden_tempest_double"},
    {"RuneDoubleDamage", "Modifier_RuneDoubleDamage", "modifier_rune_doubledamage"},
    {"RuneHaste", "Modifier_RuneHaste", "modifier_rune_haste"},
    {"RuneArcane", "Modifier_RuneArcane", "modifier_rune_arcane"},
};

constexpr CanonicalAbility kAbilities[] = {
    {"Tinker_Laser", "tinker_laser"},
    {"Tinker_MarchOfTheMachines", "tinker_march_of_the_machines"},
    {"Tinker_Rearm", "tinker_rearm"},
    {"Tinker_KeenTeleport", "tinker_keen_teleport"},
    {"Tinker_DefenseMatrix", "tinker_defense_matrix"},
    {"ArcWarden_Flux", "arc_warden_flux"},
    {"ArcWarden_MagneticField", "arc_warden_magnetic_field"},
    {"ArcWarden_SparkWraith", "arc_warden_spark_wraith"},
    {"ArcWarden_TempestDouble", "arc_warden_tempest_double"},
};

constexpr CanonicalAbilityClass kAbilityClasses[] = {
    {"tinkerlaser", "TinkerLaser"},
    {"tinkermarchofthemachines", "TinkerMarch"},
    {"tinkermarch", "TinkerMarch"},
    {"tinkerrearm", "TinkerRearm"},
    {"tinkerkeenteleport", "TinkerKeenTeleport"},
    {"arcwardenflux", "ArcWardenFlux"},
    {"arcwardenmagneticfield", "ArcWardenMagneticField"},
    {"arcwardensparkwraith", "ArcWardenSparkWraith"},
    {"arcwardentempestdouble", "ArcWardenTempestDouble"},
};

constexpr CanonicalHero kHeroes[] = {
    {"Tinker", "Tinker", "npc_dota_hero_tinker"},
    {"ArcWarden", "ArcWarden", "npc_dota_hero_arc_warden"},
};

constexpr const char *kFallbackItems[] = {
    "item_blink",
    "item_swift_blink",
    "item_arcane_blink",
    "item_overwhelming_blink",
    "item_force_staff",
    "item_hurricane_pike",
    "item_cyclone",
    "item_wind_waker",
    "item_sheepstick",
    "item_black_king_bar",
    "item_lotus_orb",
    "item_glimmer_cape",
    "item_solar_crest",
    "item_pipe",
    "item_crimson_guard",
    "item_blade_mail",
    "item_ghost",
    "item_satanic",
    "item_manta",
    "item_disperser",
    "item_diffusal_blade",
    "item_invis_sword",
    "item_silver_edge",
    "item_phase_boots",
    "item_aeon_disk",
    "item_rod_of_atos",
    "item_heavens_halberd",
    "item_ethereal_blade",
    "item_dagon",
    "item_dagon_5",
    "item_orchid",
    "item_bloodthorn",
    "item_nullifier",
    "item_abyssal_blade",
    "item_bottle",
    "item_power_treads",
    "item_arcane_boots",
    "item_soul_ring",
    "item_sphere",
    "item_shivas_guard",
    "item_gungir",
    "item_tpscroll",
    "item_boots",
    "item_branches",
    "item_magic_stick",
    "item_magic_wand",
    "item_mekansm",
    "item_guardian_greaves",
    "item_quelling_blade",
};

constexpr const char *kFallbackHeroes[] = {
    "npc_dota_hero_tinker",
    "npc_dota_hero_arc_warden",
    "npc_dota_hero_axe",
    "npc_dota_hero_bane",
    "npc_dota_hero_crystal_maiden",
    "npc_dota_hero_dark_willow",
    "npc_dota_hero_bristleback",
    "npc_dota_hero_lion",
    "npc_dota_hero_lina",
    "npc_dota_hero_pudge",
};

constexpr const char *kFallbackModifiers[] = {
    "modifier_axe_berserkers_call",
    "modifier_bane_fiends_grip",
    "modifier_bane_nightmare",
    "modifier_enigma_black_hole",
    "modifier_legion_commander_duel",
    "modifier_lina_laguna_blade",
    "modifier_lion_finger_of_death",
    "modifier_lion_mana_drain",
    "modifier_necrolyte_reapers_scythe",
    "modifier_pudge_dismember",
    "modifier_pudge_dismember_pull",
    "modifier_pugna_life_drain",
    "modifier_razor_static_link_debuff",
    "modifier_shadow_shaman_shackles",
    "modifier_skywrath_mage_mystic_flare",
    "modifier_sniper_assassinate",
    "modifier_witch_doctor_death_ward",
};

} // namespace

std::span<const CanonicalSpecialKey> CanonicalSpecialKeys() noexcept {
  return kSpecialKeys;
}

std::span<const CanonicalSpecialType> CanonicalSpecialTypes() noexcept {
  return kSpecialTypes;
}

std::span<const CanonicalItem> CanonicalItems() noexcept { return kItems; }

std::span<const CanonicalBuff> CanonicalBuffs() noexcept { return kBuffs; }

std::span<const CanonicalAbility> CanonicalAbilities() noexcept {
  return kAbilities;
}

std::span<const CanonicalAbilityClass> CanonicalAbilityClasses() noexcept {
  return kAbilityClasses;
}

std::span<const CanonicalHero> CanonicalHeroes() noexcept { return kHeroes; }

std::span<const char *const> FallbackLuaItems() noexcept {
  return kFallbackItems;
}

std::span<const char *const> FallbackLuaHeroes() noexcept {
  return kFallbackHeroes;
}

std::span<const char *const> FallbackLuaModifiers() noexcept {
  return kFallbackModifiers;
}

const char *CanonicalSpecialTypeFor(std::string_view raw) noexcept {
  for (const CanonicalSpecialType &row : kSpecialTypes) {
    if (raw == row.raw) {
      return row.type;
    }
  }
  return nullptr;
}

} // namespace fentanyl::codegen
