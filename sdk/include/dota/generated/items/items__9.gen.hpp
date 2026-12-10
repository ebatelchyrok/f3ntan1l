#pragma once

// shard of the items.gen.hpp umbrella

#include "dota/ability_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

    /// TombstoneMutation — `item_tombstone_mutation`.
    /// Target: CPassiveItem
class TombstoneMutation : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TombstoneMutation;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// WardMaker — `item_ward_maker`.
    /// Target: CPassiveItem
class WardMaker : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WardMaker;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    float LastThinkTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastThinkTime); } // m_flLastThinkTime
    float TimeAccumulator() const noexcept { return ReadField<float>(schema::FieldId::m_flTimeAccumulator); } // m_flTimeAccumulator
};

    /// EnhancementCurious — `item_enhancement_curious`.
    /// Target: CPassiveItem
class EnhancementCurious : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementCurious;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// item_potency: 30.0
    Special<float> ItemPotency() const noexcept { return Special<float>{h_, &kItemPotencyData}; }
    // kData item_potency: 30.0f
    static constexpr float kItemPotencyLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kItemPotencyData = \
             {0x926F3C65u, 0x00000000u, { kItemPotencyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RecipeAssault — `item_recipe_assault`.
    /// Target: CPassiveItem
class RecipeAssault : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAssault;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBasher — `item_recipe_basher`.
    /// Target: CPassiveItem
class RecipeBasher : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBasher;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBfury — `item_recipe_bfury`.
    /// Target: CPassiveItem
class RecipeBfury : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBfury;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon2_2 — `recipe_dagon2_2`.
    /// Target: CPassiveItem
class RecipeDagon2_2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon2_2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon3_2 — `recipe_dagon3_2`.
    /// Target: CPassiveItem
class RecipeDagon3_2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon3_2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon4_2 — `recipe_dagon4_2`.
    /// Target: CPassiveItem
class RecipeDagon4_2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon4_2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon5_2 — `recipe_dagon5_2`.
    /// Target: CPassiveItem
class RecipeDagon5_2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon5_2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGreaterCrit — `item_recipe_greater_crit`.
    /// Target: CPassiveItem
class RecipeGreaterCrit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGreaterCrit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeInvisSword — `item_recipe_invis_sword`.
    /// Target: CPassiveItem
class RecipeInvisSword : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeInvisSword;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeLesserCrit — `item_recipe_lesser_crit`.
    /// Target: CPassiveItem
class RecipeLesserCrit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeLesserCrit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeManta — `item_recipe_manta`.
    /// Target: CPassiveItem
class RecipeManta : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeManta;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeMedallionOfCourage — `item_recipe_medallion_of_courage`.
    /// Target: CPassiveItem
class RecipeMedallionOfCourage : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeMedallionOfCourage;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeMoonShard_2 — `recipe_moon_shard_2`.
    /// Target: CPassiveItem
class RecipeMoonShard_2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeMoonShard_2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeOrchid — `item_recipe_orchid`.
    /// Target: CPassiveItem
class RecipeOrchid : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeOrchid;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipePers — `item_recipe_pers`.
    /// Target: CPassiveItem
class RecipePers : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipePers;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeRapier — `item_recipe_rapier`.
    /// Target: CPassiveItem
class RecipeRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeRapier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeRefresher — `item_recipe_refresher`.
    /// Target: CPassiveItem
class RecipeRefresher : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeRefresher;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeRevenantsBrooch — `item_recipe_revenants_brooch`.
    /// Target: CPassiveItem
class RecipeRevenantsBrooch : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeRevenantsBrooch;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeSheepstick_2 — `recipe_sheepstick_2`.
    /// Target: CPassiveItem
class RecipeSheepstick_2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeSheepstick_2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeTravelBoots — `item_recipe_travel_boots`.
    /// Target: CPassiveItem
class RecipeTravelBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeTravelBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeTravelBoots2 — `recipe_travel_boots2`.
    /// Target: CPassiveItem
class RecipeTravelBoots2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeTravelBoots2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};


} // namespace dota::items
