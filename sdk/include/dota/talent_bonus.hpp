#pragma once

// SAM-181 (plan_v3 D-17/A-06): talent level and bonus from game data.
//
// A talent is a type (dota/generated/heroes/talents.gen.hpp) carrying kId.
// Its unlock level comes from the hero talent order (HeroOf::TalentTier);
// its bonus — which (ability, special) it boosts and by how much — comes
// from the generated ability_specials rows whose talent_hash equals the
// talent id (hashes are FNV-1a of internal names, so no string spells the
// talent name here). Header-only, constexpr-friendly, no CRT/STL, no verbs.

#include "dota/generated/ability_specials.gen.hpp"
#include "dota/generated/domain_ids.gen.hpp"
#include "fn/vec.hpp"

#include <cstdint>

namespace dota {

// One (ability, special) pair a talent boosts. The per-level delta lives in
// the specials table; resolve it with values::AtGains(ability, key, level,
// {.talent = true}) minus values::At(ability, key, level).
struct TalentBonus {
    AbilityId ability{};
    SpecialKey key{};
};

// What: every (ability, special) pair the talent boosts (empty when none).
// Low-level: one linear scan of the generated specials rows matching
// talent_hash; no verbs, no allocation beyond the inline SmallVec.
// Cost: O(rows) once per call; constant data, thread-safe.
// Thread: any thread; static table data.
inline fn::SmallVec<TalentBonus, 4> TalentBonusesFor(AbilityId talent) noexcept {
    fn::SmallVec<TalentBonus, 4> out;
    const uint32_t want = static_cast<uint32_t>(talent);
    if (want == 0) return out;
    for (size_t i = 0; i < ability_specials::kAbilitySpecialRowCount; ++i) {
        const ability_specials::AbilitySpecialRow& row =
            ability_specials::kAbilitySpecialRows[i];
        if (row.talent_hash != want) continue;
        if (out.Size() >= 4) break;
        out.Push(TalentBonus{static_cast<AbilityId>(row.ability_hash),
                             static_cast<SpecialKey>(row.key_hash)});
    }
    return out;
}

} // namespace dota
