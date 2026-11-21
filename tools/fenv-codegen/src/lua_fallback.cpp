// Offline ThreatData fallbacks. See lua_fallback.hpp for the contract and why
// only the threat tables are seeded.

#include "lua_fallback.hpp"

namespace fentanyl::codegen {

std::string_view FallbackThreatProfileLua() {
  // tools/gen_domain_sdk.py:5672-5868 (FALLBACK_THREATS), verbatim values.
  static constexpr std::string_view kSource =
      R"LUA(ThreatData.THREAT_PROFILE = {
    ["modifier_bane_nightmare"] = { school="magical", damage_type="none", pierces_spell_immunity=false, dispellable="basic", delivery="spell", targeted=true, primary_harm="disable", timing="pre_cast", severity="survivable" },
    ["modifier_bane_fiends_grip"] = { school="pure", damage_type="pure", pierces_spell_immunity=true, dispellable="strong", delivery="channel", targeted=true, primary_harm="disable", timing="mid_channel", severity="lethal" },
    ["modifier_pudge_dismember"] = { school="magical", damage_type="magical", pierces_spell_immunity=true, dispellable="strong", delivery="channel", targeted=true, primary_harm="disable", timing="mid_channel", severity="lethal" },
    ["modifier_pudge_dismember_pull"] = { school="magical", damage_type="magical", pierces_spell_immunity=true, dispellable="strong", delivery="channel", targeted=true, primary_harm="disable", timing="mid_channel", severity="lethal" },
    ["modifier_shadow_shaman_shackles"] = { school="magical", damage_type="magical", pierces_spell_immunity=false, dispellable="strong", delivery="channel", targeted=true, primary_harm="disable", timing="mid_channel", severity="lethal" },
    ["modifier_axe_berserkers_call"] = { school="physical", damage_type="none", pierces_spell_immunity=true, dispellable="none", delivery="attack", primary_harm="disable", timing="reactive", forced_leash=true, lotus_reflectable=false, severity="lethal", add_kinds={"dispel_strong"} },
    ["modifier_legion_commander_duel"] = { school="physical", damage_type="none", pierces_spell_immunity=true, dispellable="none", delivery="attack", targeted=true, primary_harm="disable", timing="reactive", forced_leash=true, lotus_reflectable=false, severity="lethal" },
    ["modifier_lion_finger_of_death"] = { school="magical", damage_type="magical", pierces_spell_immunity=false, dispellable="none", delivery="spell", targeted=true, primary_harm="damage", timing="pre_cast", severity="lethal" },
    ["modifier_lina_laguna_blade"] = { school="magical", damage_type="magical", pierces_spell_immunity=false, dispellable="none", delivery="spell", targeted=true, primary_harm="damage", timing="pre_cast", severity="lethal" },
    ["modifier_sniper_assassinate"] = { school="magical", damage_type="magical", pierces_spell_immunity=false, dispellable="none", delivery="projectile_homing", targeted=true, primary_harm="damage", timing="at_impact", severity="lethal", add_kinds={"invuln", "invis"} },
    ["modifier_necrolyte_reapers_scythe"] = { school="magical", damage_type="magical", pierces_spell_immunity=false, dispellable="none", delivery="spell", targeted=true, primary_harm="damage", timing="pre_cast", severity="lethal" },
    ["modifier_skywrath_mage_mystic_flare"] = { school="magical", damage_type="magical", pierces_spell_immunity=false, dispellable="none", delivery="spell", positional=true, primary_harm="damage", timing="post_apply", zone_outlasts_cyclone=true, severity="lethal" },
    ["modifier_enigma_black_hole"] = { school="pure", damage_type="pure", pierces_spell_immunity=true, dispellable="none", delivery="channel", positional=true, primary_harm="disable", timing="mid_channel", forced_leash=true, severity="lethal" },
    ["modifier_razor_static_link_debuff"] = { school="physical", damage_type="none", pierces_spell_immunity=true, dispellable="none", delivery="spell", targeted=true, primary_harm="damage", timing="post_apply", lotus_reflectable=false, severity="survivable", add_kinds={"displacement_far"} },
    ["modifier_pugna_life_drain"] = { school="magical", damage_type="magical", pierces_spell_immunity=false, dispellable="none", delivery="channel", targeted=true, primary_harm="damage", timing="mid_channel", severity="survivable" },
    ["modifier_lion_mana_drain"] = { school="magical", damage_type="none", pierces_spell_immunity=false, dispellable="none", delivery="channel", targeted=true, primary_harm="disable", timing="mid_channel", severity="survivable" },
    ["modifier_witch_doctor_death_ward"] = { school="physical", damage_type="physical", pierces_spell_immunity=true, dispellable="none", delivery="channel", primary_harm="damage", timing="mid_channel", severity="lethal" },
}
)LUA";
  return kSource;
}

std::string_view FallbackThreatTetherRangeLua() {
  // tools/gen_domain_sdk.py:5661-5670 (FALLBACK_TETHER_RANGES), verbatim.
  static constexpr std::string_view kSource =
      R"LUA(ThreatData.THREAT_TETHER_RANGE = {
    modifier_bane_fiends_grip = 875,
    modifier_pudge_dismember_pull = 200,
    modifier_pudge_dismember = 200,
    modifier_shadow_shaman_shackles = 800,
    modifier_razor_static_link_debuff = 800,
    modifier_lion_mana_drain = 1000,
    modifier_witch_doctor_death_ward = 650,
    modifier_pugna_life_drain = 1100,
}
)LUA";
  return kSource;
}

} // namespace fentanyl::codegen
