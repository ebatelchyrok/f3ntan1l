#pragma once

// SAM-181 (plan_v3 D-17/A-06): talent level and bonus from game data.
//
// A talent is a type (dota/generated/heroes/talents.gen.hpp) carrying kId.
// Its unlock level comes from the hero talent order (HeroOf::TalentTier);
// its bonus — which (ability, special) it boosts and by how much — comes
// from the generated ability_specials rows whose talent_hash equals the
// talent id (hashes are FNV-1a of internal names, so no string spells the
// talent name here). Header-only, constexpr-friendly, no CRT/STL, no verbs.

#include "dota/ability_values.hpp"
#include "dota/generated/ability_specials.gen.hpp"
#include "dota/generated/domain_ids.gen.hpp"
#include "fn/vec.hpp"

#include <cstddef>
#include <cstdint>

namespace dota {

// One (ability, special) pair a talent boosts, with the talent it comes
// from (so the caller can check learned state via HeroOf::Has<Talent> or
// CHero::TalentIsLearned without carrying the id separately).
struct TalentBonus {
    AbilityId talent{};
    AbilityId ability{};
    SpecialKey key{};
    // What: talent contribution at 1-based `level` (gains minus base).
    // Low-level: values::AtGains minus values::At (clamped to the last
    // table entry, same as the free functions).
    // Cost: two binary searches + O(1) samples; constant data.
    // Thread: any thread; static table data.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Costly — two binary searches + O(1) samples; constant data.
    // Source: kv SpecialKey (npc_abilities.txt / npc_items.txt AbilitySpecial)
    // Since: —
    float ValueAt(uint32_t level) const noexcept {
        return values::AtGains(ability, key, level, {.talent = true}) -
               values::At(ability, key, level);
    }
};

// What: every (ability, special) pair the talent boosts (empty when none).
// Low-level: one linear scan of the generated specials rows matching
// talent_hash; no verbs, no allocation beyond the inline SmallVec.
// Cost: O(rows) once per call; constant data, thread-safe.
// Thread: any thread; static table data.
// Capacity 8: the largest talent in the current KV links 7 rows, so the
// bound below cannot trigger today; it only keeps the inline storage
// bounded if a future KV links more.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(rows) once per call; constant data, thread-safe.
// Source: —
// Since: —
inline fn::SmallVec<TalentBonus, 8> TalentBonusesFor(AbilityId talent) noexcept {
    fn::SmallVec<TalentBonus, 8> out;
    const uint32_t want = static_cast<uint32_t>(talent);
    if (want == 0) return out;
    for (size_t i = 0; i < ability_specials::kAbilitySpecialRowCount; ++i) {
        const ability_specials::AbilitySpecialRow& row =
            ability_specials::kAbilitySpecialRows[i];
        if (row.talent_hash != want) continue;
        if (out.Size() >= 8) break;
        out.Push(TalentBonus{talent,
                             static_cast<AbilityId>(row.ability_hash),
                             static_cast<SpecialKey>(row.key_hash)});
    }
    return out;
}

} // namespace dota
