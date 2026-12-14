#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/item_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

class RecipeHelmOfTheDominator : public ItemOf<RecipeHelmOfTheDominator, ItemId::RecipeHelmOfTheDominator, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHelmOfTheDominator;
    using Base = ItemOf<RecipeHelmOfTheDominator, ItemId::RecipeHelmOfTheDominator, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeHelmOfTheDominator) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHelmOfTheDominator), "RecipeHelmOfTheDominator must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHelmOfTheDominator2 : public ItemOf<RecipeHelmOfTheDominator2, ItemId::RecipeHelmOfTheDominator2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHelmOfTheDominator2;
    using Base = ItemOf<RecipeHelmOfTheDominator2, ItemId::RecipeHelmOfTheDominator2, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeHelmOfTheDominator2) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHelmOfTheDominator2), "RecipeHelmOfTheDominator2 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHelmOfTheOverlord : public ItemOf<RecipeHelmOfTheOverlord, ItemId::RecipeHelmOfTheOverlord, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHelmOfTheOverlord;
    using Base = ItemOf<RecipeHelmOfTheOverlord, ItemId::RecipeHelmOfTheOverlord, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeHelmOfTheOverlord) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHelmOfTheOverlord), "RecipeHelmOfTheOverlord must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHolyLocket : public ItemOf<RecipeHolyLocket, ItemId::RecipeHolyLocket, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHolyLocket;
    using Base = ItemOf<RecipeHolyLocket, ItemId::RecipeHolyLocket, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeHolyLocket) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHolyLocket), "RecipeHolyLocket must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHoodOfDefiance : public ItemOf<RecipeHoodOfDefiance, ItemId::RecipeHoodOfDefiance, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHoodOfDefiance;
    using Base = ItemOf<RecipeHoodOfDefiance, ItemId::RecipeHoodOfDefiance, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeHoodOfDefiance) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHoodOfDefiance), "RecipeHoodOfDefiance must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeInvisibilityEdge : public ItemOf<RecipeInvisibilityEdge, ItemId::RecipeInvisibilityEdge, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeInvisibilityEdge;
    using Base = ItemOf<RecipeInvisibilityEdge, ItemId::RecipeInvisibilityEdge, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeInvisibilityEdge) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeInvisibilityEdge), "RecipeInvisibilityEdge must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeIronwoodTree : public ItemOf<RecipeIronwoodTree, ItemId::RecipeIronwoodTree, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeIronwoodTree;
    using Base = ItemOf<RecipeIronwoodTree, ItemId::RecipeIronwoodTree, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeIronwoodTree) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeIronwoodTree), "RecipeIronwoodTree must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeKaya : public ItemOf<RecipeKaya, ItemId::RecipeKaya, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeKaya;
    using Base = ItemOf<RecipeKaya, ItemId::RecipeKaya, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeKaya) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeKaya), "RecipeKaya must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeLesserCritical : public ItemOf<RecipeLesserCritical, ItemId::RecipeLesserCritical, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeLesserCritical;
    using Base = ItemOf<RecipeLesserCritical, ItemId::RecipeLesserCritical, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeLesserCritical) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeLesserCritical), "RecipeLesserCritical must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMaelstrom : public ItemOf<RecipeMaelstrom, ItemId::RecipeMaelstrom, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMaelstrom;
    using Base = ItemOf<RecipeMaelstrom, ItemId::RecipeMaelstrom, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMaelstrom) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMaelstrom), "RecipeMaelstrom must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMageSlayer : public ItemOf<RecipeMageSlayer, ItemId::RecipeMageSlayer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMageSlayer;
    using Base = ItemOf<RecipeMageSlayer, ItemId::RecipeMageSlayer, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMageSlayer) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMageSlayer), "RecipeMageSlayer must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMagicWand : public ItemOf<RecipeMagicWand, ItemId::RecipeMagicWand, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMagicWand;
    using Base = ItemOf<RecipeMagicWand, ItemId::RecipeMagicWand, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMagicWand) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMagicWand), "RecipeMagicWand must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMantaStyle : public ItemOf<RecipeMantaStyle, ItemId::RecipeMantaStyle, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMantaStyle;
    using Base = ItemOf<RecipeMantaStyle, ItemId::RecipeMantaStyle, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMantaStyle) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMantaStyle), "RecipeMantaStyle must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMaskOfDispair : public ItemOf<RecipeMaskOfDispair, ItemId::RecipeMaskOfDispair, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMaskOfDispair;
    using Base = ItemOf<RecipeMaskOfDispair, ItemId::RecipeMaskOfDispair, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMaskOfDispair) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMaskOfDispair), "RecipeMaskOfDispair must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMaskOfMadness : public ItemOf<RecipeMaskOfMadness, ItemId::RecipeMaskOfMadness, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMaskOfMadness;
    using Base = ItemOf<RecipeMaskOfMadness, ItemId::RecipeMaskOfMadness, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMaskOfMadness) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMaskOfMadness), "RecipeMaskOfMadness must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMekansm : public ItemOf<RecipeMekansm, ItemId::RecipeMekansm, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMekansm;
    using Base = ItemOf<RecipeMekansm, ItemId::RecipeMekansm, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMekansm) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMekansm), "RecipeMekansm must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMindBreaker : public ItemOf<RecipeMindBreaker, ItemId::RecipeMindBreaker, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMindBreaker;
    using Base = ItemOf<RecipeMindBreaker, ItemId::RecipeMindBreaker, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMindBreaker) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMindBreaker), "RecipeMindBreaker must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMjollnir : public ItemOf<RecipeMjollnir, ItemId::RecipeMjollnir, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMjollnir;
    using Base = ItemOf<RecipeMjollnir, ItemId::RecipeMjollnir, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMjollnir) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMjollnir), "RecipeMjollnir must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMonkeyKingBar : public ItemOf<RecipeMonkeyKingBar, ItemId::RecipeMonkeyKingBar, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMonkeyKingBar;
    using Base = ItemOf<RecipeMonkeyKingBar, ItemId::RecipeMonkeyKingBar, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMonkeyKingBar) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMonkeyKingBar), "RecipeMonkeyKingBar must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMysteriousHat : public ItemOf<RecipeMysteriousHat, ItemId::RecipeMysteriousHat, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMysteriousHat;
    using Base = ItemOf<RecipeMysteriousHat, ItemId::RecipeMysteriousHat, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeMysteriousHat) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMysteriousHat), "RecipeMysteriousHat must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNaginata : public ItemOf<RecipeNaginata, ItemId::RecipeNaginata, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNaginata;
    using Base = ItemOf<RecipeNaginata, ItemId::RecipeNaginata, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeNaginata) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNaginata), "RecipeNaginata must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNecronomicon : public ItemOf<RecipeNecronomicon, ItemId::RecipeNecronomicon, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNecronomicon;
    using Base = ItemOf<RecipeNecronomicon, ItemId::RecipeNecronomicon, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeNecronomicon) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNecronomicon), "RecipeNecronomicon must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNecronomicon2 : public ItemOf<RecipeNecronomicon2, ItemId::RecipeNecronomicon2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNecronomicon2;
    using Base = ItemOf<RecipeNecronomicon2, ItemId::RecipeNecronomicon2, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeNecronomicon2) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNecronomicon2), "RecipeNecronomicon2 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNecronomicon3 : public ItemOf<RecipeNecronomicon3, ItemId::RecipeNecronomicon3, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNecronomicon3;
    using Base = ItemOf<RecipeNecronomicon3, ItemId::RecipeNecronomicon3, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeNecronomicon3) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNecronomicon3), "RecipeNecronomicon3 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNetherRaiment : public ItemOf<RecipeNetherRaiment, ItemId::RecipeNetherRaiment, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNetherRaiment;
    using Base = ItemOf<RecipeNetherRaiment, ItemId::RecipeNetherRaiment, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeNetherRaiment) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNetherRaiment), "RecipeNetherRaiment must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNullTalisman : public ItemOf<RecipeNullTalisman, ItemId::RecipeNullTalisman, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNullTalisman;
    using Base = ItemOf<RecipeNullTalisman, ItemId::RecipeNullTalisman, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeNullTalisman) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNullTalisman), "RecipeNullTalisman must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOblivionStaff : public ItemOf<RecipeOblivionStaff, ItemId::RecipeOblivionStaff, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOblivionStaff;
    using Base = ItemOf<RecipeOblivionStaff, ItemId::RecipeOblivionStaff, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeOblivionStaff) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOblivionStaff), "RecipeOblivionStaff must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOrbOfCorrosion : public ItemOf<RecipeOrbOfCorrosion, ItemId::RecipeOrbOfCorrosion, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOrbOfCorrosion;
    using Base = ItemOf<RecipeOrbOfCorrosion, ItemId::RecipeOrbOfCorrosion, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeOrbOfCorrosion) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOrbOfCorrosion), "RecipeOrbOfCorrosion must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOrbOfRevelations : public ItemOf<RecipeOrbOfRevelations, ItemId::RecipeOrbOfRevelations, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOrbOfRevelations;
    using Base = ItemOf<RecipeOrbOfRevelations, ItemId::RecipeOrbOfRevelations, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeOrbOfRevelations) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOrbOfRevelations), "RecipeOrbOfRevelations must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOrchidMalevolence : public ItemOf<RecipeOrchidMalevolence, ItemId::RecipeOrchidMalevolence, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOrchidMalevolence;
    using Base = ItemOf<RecipeOrchidMalevolence, ItemId::RecipeOrchidMalevolence, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeOrchidMalevolence) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOrchidMalevolence), "RecipeOrchidMalevolence must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePentaEdgedSword : public ItemOf<RecipePentaEdgedSword, ItemId::RecipePentaEdgedSword, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePentaEdgedSword;
    using Base = ItemOf<RecipePentaEdgedSword, ItemId::RecipePentaEdgedSword, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePentaEdgedSword) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePentaEdgedSword), "RecipePentaEdgedSword must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePerseverance : public ItemOf<RecipePerseverance, ItemId::RecipePerseverance, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePerseverance;
    using Base = ItemOf<RecipePerseverance, ItemId::RecipePerseverance, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePerseverance) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePerseverance), "RecipePerseverance must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePhaseBoots : public ItemOf<RecipePhaseBoots, ItemId::RecipePhaseBoots, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePhaseBoots;
    using Base = ItemOf<RecipePhaseBoots, ItemId::RecipePhaseBoots, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePhaseBoots) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePhaseBoots), "RecipePhaseBoots must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePhoenixAsh : public ItemOf<RecipePhoenixAsh, ItemId::RecipePhoenixAsh, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePhoenixAsh;
    using Base = ItemOf<RecipePhoenixAsh, ItemId::RecipePhoenixAsh, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePhoenixAsh) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePhoenixAsh), "RecipePhoenixAsh must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePhylactery : public ItemOf<RecipePhylactery, ItemId::RecipePhylactery, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePhylactery;
    using Base = ItemOf<RecipePhylactery, ItemId::RecipePhylactery, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePhylactery) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePhylactery), "RecipePhylactery must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePipe : public ItemOf<RecipePipe, ItemId::RecipePipe, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePipe;
    using Base = ItemOf<RecipePipe, ItemId::RecipePipe, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePipe) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePipe), "RecipePipe must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePoorMansShield : public ItemOf<RecipePoorMansShield, ItemId::RecipePoorMansShield, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePoorMansShield;
    using Base = ItemOf<RecipePoorMansShield, ItemId::RecipePoorMansShield, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePoorMansShield) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePoorMansShield), "RecipePoorMansShield must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePossessedMask : public ItemOf<RecipePossessedMask, ItemId::RecipePossessedMask, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePossessedMask;
    using Base = ItemOf<RecipePossessedMask, ItemId::RecipePossessedMask, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePossessedMask) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePossessedMask), "RecipePossessedMask must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePowerTreads : public ItemOf<RecipePowerTreads, ItemId::RecipePowerTreads, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePowerTreads;
    using Base = ItemOf<RecipePowerTreads, ItemId::RecipePowerTreads, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePowerTreads) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePowerTreads), "RecipePowerTreads must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePsychicHeadband : public ItemOf<RecipePsychicHeadband, ItemId::RecipePsychicHeadband, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePsychicHeadband;
    using Base = ItemOf<RecipePsychicHeadband, ItemId::RecipePsychicHeadband, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePsychicHeadband) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePsychicHeadband), "RecipePsychicHeadband must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePupilsGift : public ItemOf<RecipePupilsGift, ItemId::RecipePupilsGift, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePupilsGift;
    using Base = ItemOf<RecipePupilsGift, ItemId::RecipePupilsGift, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipePupilsGift) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePupilsGift), "RecipePupilsGift must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeRadiance : public ItemOf<RecipeRadiance, ItemId::RecipeRadiance, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeRadiance;
    using Base = ItemOf<RecipeRadiance, ItemId::RecipeRadiance, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeRadiance) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeRadiance), "RecipeRadiance must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeRefresherOrb : public ItemOf<RecipeRefresherOrb, ItemId::RecipeRefresherOrb, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeRefresherOrb;
    using Base = ItemOf<RecipeRefresherOrb, ItemId::RecipeRefresherOrb, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeRefresherOrb) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeRefresherOrb), "RecipeRefresherOrb must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeRingOfBasilius : public ItemOf<RecipeRingOfBasilius, ItemId::RecipeRingOfBasilius, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeRingOfBasilius;
    using Base = ItemOf<RecipeRingOfBasilius, ItemId::RecipeRingOfBasilius, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeRingOfBasilius) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeRingOfBasilius), "RecipeRingOfBasilius must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeRingOfAquila : public ItemOf<RecipeRingOfAquila, ItemId::RecipeRingOfAquila, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeRingOfAquila;
    using Base = ItemOf<RecipeRingOfAquila, ItemId::RecipeRingOfAquila, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeRingOfAquila) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeRingOfAquila), "RecipeRingOfAquila must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeRistulsDevotion : public ItemOf<RecipeRistulsDevotion, ItemId::RecipeRistulsDevotion, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeRistulsDevotion;
    using Base = ItemOf<RecipeRistulsDevotion, ItemId::RecipeRistulsDevotion, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeRistulsDevotion) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeRistulsDevotion), "RecipeRistulsDevotion must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeRodOfAtos : public ItemOf<RecipeRodOfAtos, ItemId::RecipeRodOfAtos, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeRodOfAtos;
    using Base = ItemOf<RecipeRodOfAtos, ItemId::RecipeRodOfAtos, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeRodOfAtos) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeRodOfAtos), "RecipeRodOfAtos must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSange : public ItemOf<RecipeSange, ItemId::RecipeSange, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSange;
    using Base = ItemOf<RecipeSange, ItemId::RecipeSange, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSange) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSange), "RecipeSange must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSangeAndYasha : public ItemOf<RecipeSangeAndYasha, ItemId::RecipeSangeAndYasha, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSangeAndYasha;
    using Base = ItemOf<RecipeSangeAndYasha, ItemId::RecipeSangeAndYasha, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSangeAndYasha) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSangeAndYasha), "RecipeSangeAndYasha must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSatanic : public ItemOf<RecipeSatanic, ItemId::RecipeSatanic, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSatanic;
    using Base = ItemOf<RecipeSatanic, ItemId::RecipeSatanic, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSatanic) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSatanic), "RecipeSatanic must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSheepStick : public ItemOf<RecipeSheepStick, ItemId::RecipeSheepStick, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSheepStick;
    using Base = ItemOf<RecipeSheepStick, ItemId::RecipeSheepStick, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSheepStick) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSheepStick), "RecipeSheepStick must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeShivasGuard : public ItemOf<RecipeShivasGuard, ItemId::RecipeShivasGuard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeShivasGuard;
    using Base = ItemOf<RecipeShivasGuard, ItemId::RecipeShivasGuard, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeShivasGuard) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeShivasGuard), "RecipeShivasGuard must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSkadi : public ItemOf<RecipeSkadi, ItemId::RecipeSkadi, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSkadi;
    using Base = ItemOf<RecipeSkadi, ItemId::RecipeSkadi, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSkadi) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSkadi), "RecipeSkadi must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSkypiercer : public ItemOf<RecipeSkypiercer, ItemId::RecipeSkypiercer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSkypiercer;
    using Base = ItemOf<RecipeSkypiercer, ItemId::RecipeSkypiercer, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSkypiercer) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSkypiercer), "RecipeSkypiercer must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSorcerersStaff : public ItemOf<RecipeSorcerersStaff, ItemId::RecipeSorcerersStaff, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSorcerersStaff;
    using Base = ItemOf<RecipeSorcerersStaff, ItemId::RecipeSorcerersStaff, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSorcerersStaff) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSorcerersStaff), "RecipeSorcerersStaff must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSoulBooster : public ItemOf<RecipeSoulBooster, ItemId::RecipeSoulBooster, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSoulBooster;
    using Base = ItemOf<RecipeSoulBooster, ItemId::RecipeSoulBooster, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSoulBooster) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSoulBooster), "RecipeSoulBooster must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSoulRing : public ItemOf<RecipeSoulRing, ItemId::RecipeSoulRing, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSoulRing;
    using Base = ItemOf<RecipeSoulRing, ItemId::RecipeSoulRing, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSoulRing) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSoulRing), "RecipeSoulRing must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSphere : public ItemOf<RecipeSphere, ItemId::RecipeSphere, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSphere;
    using Base = ItemOf<RecipeSphere, ItemId::RecipeSphere, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSphere) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSphere), "RecipeSphere must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSpiritVessel : public ItemOf<RecipeSpiritVessel, ItemId::RecipeSpiritVessel, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSpiritVessel;
    using Base = ItemOf<RecipeSpiritVessel, ItemId::RecipeSpiritVessel, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeSpiritVessel) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSpiritVessel), "RecipeSpiritVessel must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeStormcrafter : public ItemOf<RecipeStormcrafter, ItemId::RecipeStormcrafter, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeStormcrafter;
    using Base = ItemOf<RecipeStormcrafter, ItemId::RecipeStormcrafter, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeStormcrafter) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeStormcrafter), "RecipeStormcrafter must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeStygianDesolator : public ItemOf<RecipeStygianDesolator, ItemId::RecipeStygianDesolator, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeStygianDesolator;
    using Base = ItemOf<RecipeStygianDesolator, ItemId::RecipeStygianDesolator, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeStygianDesolator) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeStygianDesolator), "RecipeStygianDesolator must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTenderizer : public ItemOf<RecipeTenderizer, ItemId::RecipeTenderizer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTenderizer;
    using Base = ItemOf<RecipeTenderizer, ItemId::RecipeTenderizer, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeTenderizer) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTenderizer), "RecipeTenderizer must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTimelessRelic : public ItemOf<RecipeTimelessRelic, ItemId::RecipeTimelessRelic, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTimelessRelic;
    using Base = ItemOf<RecipeTimelessRelic, ItemId::RecipeTimelessRelic, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeTimelessRelic) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTimelessRelic), "RecipeTimelessRelic must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTitanSliver : public ItemOf<RecipeTitanSliver, ItemId::RecipeTitanSliver, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTitanSliver;
    using Base = ItemOf<RecipeTitanSliver, ItemId::RecipeTitanSliver, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeTitanSliver) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTitanSliver), "RecipeTitanSliver must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTranquilBoots : public ItemOf<RecipeTranquilBoots, ItemId::RecipeTranquilBoots, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTranquilBoots;
    using Base = ItemOf<RecipeTranquilBoots, ItemId::RecipeTranquilBoots, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeTranquilBoots) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTranquilBoots), "RecipeTranquilBoots must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTricksterCloak : public ItemOf<RecipeTricksterCloak, ItemId::RecipeTricksterCloak, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTricksterCloak;
    using Base = ItemOf<RecipeTricksterCloak, ItemId::RecipeTricksterCloak, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeTricksterCloak) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTricksterCloak), "RecipeTricksterCloak must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeUltimateScepter : public ItemOf<RecipeUltimateScepter, ItemId::RecipeUltimateScepter, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeUltimateScepter;
    using Base = ItemOf<RecipeUltimateScepter, ItemId::RecipeUltimateScepter, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeUltimateScepter) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeUltimateScepter), "RecipeUltimateScepter must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeUltimateScepter2 : public ItemOf<RecipeUltimateScepter2, ItemId::RecipeUltimateScepter2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeUltimateScepter2;
    using Base = ItemOf<RecipeUltimateScepter2, ItemId::RecipeUltimateScepter2, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeUltimateScepter2) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeUltimateScepter2), "RecipeUltimateScepter2 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeUrnOfShadows : public ItemOf<RecipeUrnOfShadows, ItemId::RecipeUrnOfShadows, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeUrnOfShadows;
    using Base = ItemOf<RecipeUrnOfShadows, ItemId::RecipeUrnOfShadows, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeUrnOfShadows) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeUrnOfShadows), "RecipeUrnOfShadows must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeVambrace : public ItemOf<RecipeVambrace, ItemId::RecipeVambrace, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeVambrace;
    using Base = ItemOf<RecipeVambrace, ItemId::RecipeVambrace, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeVambrace) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeVambrace), "RecipeVambrace must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeVanguard : public ItemOf<RecipeVanguard, ItemId::RecipeVanguard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeVanguard;
    using Base = ItemOf<RecipeVanguard, ItemId::RecipeVanguard, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeVanguard) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeVanguard), "RecipeVanguard must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeVeilOfDiscord : public ItemOf<RecipeVeilOfDiscord, ItemId::RecipeVeilOfDiscord, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeVeilOfDiscord;
    using Base = ItemOf<RecipeVeilOfDiscord, ItemId::RecipeVeilOfDiscord, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeVeilOfDiscord) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeVeilOfDiscord), "RecipeVeilOfDiscord must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeVladmir : public ItemOf<RecipeVladmir, ItemId::RecipeVladmir, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeVladmir;
    using Base = ItemOf<RecipeVladmir, ItemId::RecipeVladmir, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeVladmir) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeVladmir), "RecipeVladmir must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeVoidwalkerScythe : public ItemOf<RecipeVoidwalkerScythe, ItemId::RecipeVoidwalkerScythe, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeVoidwalkerScythe;
    using Base = ItemOf<RecipeVoidwalkerScythe, ItemId::RecipeVoidwalkerScythe, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeVoidwalkerScythe) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeVoidwalkerScythe), "RecipeVoidwalkerScythe must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeWindWaker : public ItemOf<RecipeWindWaker, ItemId::RecipeWindWaker, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeWindWaker;
    using Base = ItemOf<RecipeWindWaker, ItemId::RecipeWindWaker, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeWindWaker) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeWindWaker), "RecipeWindWaker must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeWitchBlade : public ItemOf<RecipeWitchBlade, ItemId::RecipeWitchBlade, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeWitchBlade;
    using Base = ItemOf<RecipeWitchBlade, ItemId::RecipeWitchBlade, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeWitchBlade) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeWitchBlade), "RecipeWitchBlade must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeWraithBand : public ItemOf<RecipeWraithBand, ItemId::RecipeWraithBand, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeWraithBand;
    using Base = ItemOf<RecipeWraithBand, ItemId::RecipeWraithBand, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeWraithBand) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeWraithBand), "RecipeWraithBand must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeWraithPact : public ItemOf<RecipeWraithPact, ItemId::RecipeWraithPact, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeWraithPact;
    using Base = ItemOf<RecipeWraithPact, ItemId::RecipeWraithPact, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeWraithPact) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeWraithPact), "RecipeWraithPact must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeYasha : public ItemOf<RecipeYasha, ItemId::RecipeYasha, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeYasha;
    using Base = ItemOf<RecipeYasha, ItemId::RecipeYasha, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeYasha) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeYasha), "RecipeYasha must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeYashaAndKaya : public ItemOf<RecipeYashaAndKaya, ItemId::RecipeYashaAndKaya, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeYashaAndKaya;
    using Base = ItemOf<RecipeYashaAndKaya, ItemId::RecipeYashaAndKaya, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RecipeYashaAndKaya) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeYashaAndKaya), "RecipeYashaAndKaya must stay a CPassiveItem-sized trivially copyable wrapper");

class RedLedger : public ItemOf<RedLedger, ItemId::RedLedger, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::RedLedger;
    using Base = ItemOf<RedLedger, ItemId::RedLedger, Target::NoTarget>;
    using Base::Base;
    int32_t CurrentAdjective() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurrentAdjective); } // m_nCurrentAdjective
    int32_t BountiesRemaining() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nBountiesRemaining); } // m_nBountiesRemaining
    float BaseGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseGold, lvl); }
    float GoldPerLevelDifference(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldPerLevelDifference, lvl); }
    float AssistGoldPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AssistGoldPct, lvl); }
    float MinHitListSize(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHitListSize, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RedLedger) == sizeof(CNoTargetItem) && __is_trivially_copyable(RedLedger), "RedLedger must stay a CNoTargetItem-sized trivially copyable wrapper");

class RefresherOrb : public ItemOf<RefresherOrb, ItemId::RefresherOrb, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RefresherOrb;
    using Base = ItemOf<RefresherOrb, ItemId::RefresherOrb, Target::Passive>;
    using Base::Base;
    int32_t Uses() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nUses); } // m_nUses
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RefresherOrb) == sizeof(CPassiveItem) && __is_trivially_copyable(RefresherOrb), "RefresherOrb must stay a CPassiveItem-sized trivially copyable wrapper");

class RingOfRegeneration : public ItemOf<RingOfRegeneration, ItemId::RingOfRegeneration, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RingOfRegeneration;
    using Base = ItemOf<RingOfRegeneration, ItemId::RingOfRegeneration, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingOfRegeneration) == sizeof(CPassiveItem) && __is_trivially_copyable(RingOfRegeneration), "RingOfRegeneration must stay a CPassiveItem-sized trivially copyable wrapper");

class RistulsDevotion : public ItemOf<RistulsDevotion, ItemId::RistulsDevotion, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RistulsDevotion;
    using Base = ItemOf<RistulsDevotion, ItemId::RistulsDevotion, Target::Passive>;
    using Base::Base;
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float ArmorAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorAura, lvl); }
    float ManaRegenAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenAura, lvl); }
    float LifestealAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealAura, lvl); }
    float SpellLifestealAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifestealAura, lvl); }
    Damage DamageAura(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAura, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float LifestealCreepsTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealCreepsTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAura, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealAura, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RistulsDevotion) == sizeof(CPassiveItem) && __is_trivially_copyable(RistulsDevotion), "RistulsDevotion must stay a CPassiveItem-sized trivially copyable wrapper");

class RobeOfMagi : public ItemOf<RobeOfMagi, ItemId::RobeOfMagi, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RobeOfMagi;
    using Base = ItemOf<RobeOfMagi, ItemId::RobeOfMagi, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RobeOfMagi) == sizeof(CPassiveItem) && __is_trivially_copyable(RobeOfMagi), "RobeOfMagi must stay a CPassiveItem-sized trivially copyable wrapper");

class Rune : public ItemOf<Rune, ItemId::Rune, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Rune;
    using Base = ItemOf<Rune, ItemId::Rune, Target::Passive>;
    using Base::Base;
    int32_t RuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iRuneType); } // m_iRuneType
    float RuneTime() const noexcept { return ReadField<float>(schema::FieldId::m_flRuneTime); } // m_flRuneTime
    int32_t MapLocationTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nMapLocationTeam); } // m_nMapLocationTeam
    int32_t OldRuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iOldRuneType); } // m_iOldRuneType
    bool ShowingTooltip() const noexcept { return ReadField<bool>(schema::FieldId::m_bShowingTooltip); } // m_bShowingTooltip
    Handle RuneSpawner() const noexcept { return ReadField<Handle>(schema::FieldId::m_hRuneSpawner); } // m_hRuneSpawner
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Rune) == sizeof(CPassiveItem) && __is_trivially_copyable(Rune), "Rune must stay a CPassiveItem-sized trivially copyable wrapper");

class RuneSpawner : public ItemOf<RuneSpawner, ItemId::RuneSpawner, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RuneSpawner;
    using Base = ItemOf<RuneSpawner, ItemId::RuneSpawner, Target::Passive>;
    using Base::Base;
    int32_t RuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRuneType); } // m_nRuneType
    float LastSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastSpawnTime); } // m_flLastSpawnTime
    float NextSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flNextSpawnTime); } // m_flNextSpawnTime
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RuneSpawner) == sizeof(CPassiveItem) && __is_trivially_copyable(RuneSpawner), "RuneSpawner must stay a CPassiveItem-sized trivially copyable wrapper");

class RuneSpawnerBounty : public ItemOf<RuneSpawnerBounty, ItemId::RuneSpawnerBounty, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RuneSpawnerBounty;
    using Base = ItemOf<RuneSpawnerBounty, ItemId::RuneSpawnerBounty, Target::Passive>;
    using Base::Base;
    int32_t RuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRuneType); } // m_nRuneType
    float LastSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastSpawnTime); } // m_flLastSpawnTime
    float NextSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flNextSpawnTime); } // m_flNextSpawnTime
    uintptr_t Position() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_szPosition); } // m_szPosition
    int32_t DotaTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDotaTeam); } // m_nDotaTeam
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RuneSpawnerBounty) == sizeof(CPassiveItem) && __is_trivially_copyable(RuneSpawnerBounty), "RuneSpawnerBounty must stay a CPassiveItem-sized trivially copyable wrapper");

class RuneSpawnerPowerup : public ItemOf<RuneSpawnerPowerup, ItemId::RuneSpawnerPowerup, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RuneSpawnerPowerup;
    using Base = ItemOf<RuneSpawnerPowerup, ItemId::RuneSpawnerPowerup, Target::Passive>;
    using Base::Base;
    int32_t RuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRuneType); } // m_nRuneType
    float LastSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastSpawnTime); } // m_flLastSpawnTime
    float NextSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flNextSpawnTime); } // m_flNextSpawnTime
    bool NextRuneIsWater() const noexcept { return ReadField<bool>(schema::FieldId::m_bNextRuneIsWater); } // m_bNextRuneIsWater
    uintptr_t Position() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_szPosition); } // m_szPosition
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RuneSpawnerPowerup) == sizeof(CPassiveItem) && __is_trivially_copyable(RuneSpawnerPowerup), "RuneSpawnerPowerup must stay a CPassiveItem-sized trivially copyable wrapper");

class RuneSpawnerXP : public ItemOf<RuneSpawnerXP, ItemId::RuneSpawnerXP, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RuneSpawnerXP;
    using Base = ItemOf<RuneSpawnerXP, ItemId::RuneSpawnerXP, Target::Passive>;
    using Base::Base;
    int32_t RuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRuneType); } // m_nRuneType
    float LastSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastSpawnTime); } // m_flLastSpawnTime
    float NextSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flNextSpawnTime); } // m_flNextSpawnTime
    uintptr_t Position() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_szPosition); } // m_szPosition
    int32_t DotaTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDotaTeam); } // m_nDotaTeam
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RuneSpawnerXP) == sizeof(CPassiveItem) && __is_trivially_copyable(RuneSpawnerXP), "RuneSpawnerXP must stay a CPassiveItem-sized trivially copyable wrapper");

class SacredRelic : public ItemOf<SacredRelic, ItemId::SacredRelic, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SacredRelic;
    using Base = ItemOf<SacredRelic, ItemId::SacredRelic, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SacredRelic) == sizeof(CPassiveItem) && __is_trivially_copyable(SacredRelic), "SacredRelic must stay a CPassiveItem-sized trivially copyable wrapper");

class Skypiercer : public ItemOf<Skypiercer, ItemId::Skypiercer, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Skypiercer;
    using Base = ItemOf<Skypiercer, ItemId::Skypiercer, Target::Unit>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float SlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float HpRegenAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    float BonusEvasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusEvasion, lvl); }
    Duration DisarmDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisarmDuration, lvl); }
    Distance CloseRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CloseRadius, lvl); }
    Duration BuffCooldownAccelerationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BuffCooldownAccelerationPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CloseRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisarmDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Skypiercer) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Skypiercer), "Skypiercer must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class SorcerersStaff : public ItemOf<SorcerersStaff, ItemId::SorcerersStaff, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SorcerersStaff;
    using Base = ItemOf<SorcerersStaff, ItemId::SorcerersStaff, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SorcerersStaff) == sizeof(CPassiveItem) && __is_trivially_copyable(SorcerersStaff), "SorcerersStaff must stay a CPassiveItem-sized trivially copyable wrapper");

class Starforge : public ItemOf<Starforge, ItemId::Starforge, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Starforge;
    using Base = ItemOf<Starforge, ItemId::Starforge, Target::Point>;
    using Base::Base;
    WorldPos CastPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecCastPosition); } // m_vecCastPosition
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexB); } // m_nFXIndexB
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float ManaRegenMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenMultiplier, lvl); }
    float BurnDpsUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDpsUnits, lvl); }
    float BurnSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnSlow, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Duration LandTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LandTime, lvl); }
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration MaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    Damage ImpactDamageUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamageUnits, lvl); }
    float ImpactDamageUnitsPctHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamageUnitsPctHealth, lvl); }
    float BuildingDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuildingDamagePct, lvl); }
    float EnemyParticlesVisible(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemyParticlesVisible, lvl); }
    Duration PassiveDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassiveDebuffDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    float BurnPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnPerSecond, lvl); }
    Duration PassiveBurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassiveBurnInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamageUnits, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamageUnitsPctHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Starforge) == sizeof(CTargetedPointItem) && __is_trivially_copyable(Starforge), "Starforge must stay a CTargetedPointItem-sized trivially copyable wrapper");

class StoneOfRecall : public ItemOf<StoneOfRecall, ItemId::StoneOfRecall, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::StoneOfRecall;
    using Base = ItemOf<StoneOfRecall, ItemId::StoneOfRecall, Target::Point>;
    using Base::Base;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float HitsToKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsToKill, lvl); }
    float RadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RadiusTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusTooltip, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(StoneOfRecall) == sizeof(CTargetedPointItem) && __is_trivially_copyable(StoneOfRecall), "StoneOfRecall must stay a CTargetedPointItem-sized trivially copyable wrapper");

class StygianDesolator : public ItemOf<StygianDesolator, ItemId::StygianDesolator, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::StygianDesolator;
    using Base = ItemOf<StygianDesolator, ItemId::StygianDesolator, Target::Passive>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float CorruptionArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CorruptionArmor, lvl); }
    Duration CorruptionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CorruptionDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CorruptionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(StygianDesolator) == sizeof(CPassiveItem) && __is_trivially_copyable(StygianDesolator), "StygianDesolator must stay a CPassiveItem-sized trivially copyable wrapper");

class TeleportScroll : public ItemOf<TeleportScroll, ItemId::TeleportScroll, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TeleportScroll;
    using Base = ItemOf<TeleportScroll, ItemId::TeleportScroll, Target::Passive>;
    using Base::Base;
    Handle TeleportTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTeleportTarget); } // m_hTeleportTarget
    WorldPos Destination() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDestination); } // m_vDestination
    int32_t MinDistance() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iMinDistance); } // m_iMinDistance
    float BaseTeleportTime() const noexcept { return ReadField<float>(schema::FieldId::m_flBaseTeleportTime); } // m_flBaseTeleportTime
    float ExtraTeleportTime() const noexcept { return ReadField<float>(schema::FieldId::m_flExtraTeleportTime); } // m_flExtraTeleportTime
    int32_t FXCaster() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXCaster); } // m_nFXCaster
    int32_t FXOrigin() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXOrigin); } // m_nFXOrigin
    int32_t FXDestination() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDestination); } // m_nFXDestination
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TeleportScroll) == sizeof(CPassiveItem) && __is_trivially_copyable(TeleportScroll), "TeleportScroll must stay a CPassiveItem-sized trivially copyable wrapper");

class Tenderizer : public ItemOf<Tenderizer, ItemId::Tenderizer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Tenderizer;
    using Base = ItemOf<Tenderizer, ItemId::Tenderizer, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Tenderizer) == sizeof(CPassiveItem) && __is_trivially_copyable(Tenderizer), "Tenderizer must stay a CPassiveItem-sized trivially copyable wrapper");

class TerrorMask : public ItemOf<TerrorMask, ItemId::TerrorMask, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TerrorMask;
    using Base = ItemOf<TerrorMask, ItemId::TerrorMask, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TerrorMask) == sizeof(CPassiveItem) && __is_trivially_copyable(TerrorMask), "TerrorMask must stay a CPassiveItem-sized trivially copyable wrapper");

class TierToken : public ItemOf<TierToken, ItemId::TierToken, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TierToken;
    using Base = ItemOf<TierToken, ItemId::TierToken, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TierToken) == sizeof(CPassiveItem) && __is_trivially_copyable(TierToken), "TierToken must stay a CPassiveItem-sized trivially copyable wrapper");

class Tombstone : public ItemOf<Tombstone, ItemId::Tombstone, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Tombstone;
    using Base = ItemOf<Tombstone, ItemId::Tombstone, Target::Passive>;
    using Base::Base;
    float Timer() const noexcept { return ReadField<float>(schema::FieldId::m_flTimer); } // m_flTimer
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndex2() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex2); } // m_nFXIndex2
    Handle Parent() const noexcept { return ReadField<Handle>(schema::FieldId::m_hParent); } // m_hParent
    Handle NextChild() const noexcept { return ReadField<Handle>(schema::FieldId::m_hNextChild); } // m_hNextChild
    WorldPos ContainerPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vContainerPosition); } // m_vContainerPosition
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Tombstone) == sizeof(CPassiveItem) && __is_trivially_copyable(Tombstone), "Tombstone must stay a CPassiveItem-sized trivially copyable wrapper");

class TranquilBoots2 : public ItemOf<TranquilBoots2, ItemId::TranquilBoots2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TranquilBoots2;
    using Base = ItemOf<TranquilBoots2, ItemId::TranquilBoots2, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TranquilBoots2) == sizeof(CPassiveItem) && __is_trivially_copyable(TranquilBoots2), "TranquilBoots2 must stay a CPassiveItem-sized trivially copyable wrapper");

class TreeProcessor : public ItemOf<TreeProcessor, ItemId::TreeProcessor, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TreeProcessor;
    using Base = ItemOf<TreeProcessor, ItemId::TreeProcessor, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TreeProcessor) == sizeof(CPassiveItem) && __is_trivially_copyable(TreeProcessor), "TreeProcessor must stay a CPassiveItem-sized trivially copyable wrapper");

class UpgradedBarricade : public ItemOf<UpgradedBarricade, ItemId::UpgradedBarricade, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::UpgradedBarricade;
    using Base = ItemOf<UpgradedBarricade, ItemId::UpgradedBarricade, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UpgradedBarricade) == sizeof(CPassiveItem) && __is_trivially_copyable(UpgradedBarricade), "UpgradedBarricade must stay a CPassiveItem-sized trivially copyable wrapper");

class UpgradedMortar : public ItemOf<UpgradedMortar, ItemId::UpgradedMortar, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::UpgradedMortar;
    using Base = ItemOf<UpgradedMortar, ItemId::UpgradedMortar, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UpgradedMortar) == sizeof(CPassiveItem) && __is_trivially_copyable(UpgradedMortar), "UpgradedMortar must stay a CPassiveItem-sized trivially copyable wrapper");

class VermillionRobe : public ItemOf<VermillionRobe, ItemId::VermillionRobe, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VermillionRobe;
    using Base = ItemOf<VermillionRobe, ItemId::VermillionRobe, Target::Passive>;
    using Base::Base;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VermillionRobe) == sizeof(CPassiveItem) && __is_trivially_copyable(VermillionRobe), "VermillionRobe must stay a CPassiveItem-sized trivially copyable wrapper");


} // namespace dota::items
