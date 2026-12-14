#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// Typed hero talents (SAM-144/K8): one struct per (hero, talent).
// kId selects the talent ability for hero.Talent<T>(); kAbility/kSpecial
// name the K5-linked special (generic stat talents carry kId only).

#include "dota/generated/domain_ids.gen.hpp"

namespace dota::talents {

struct AbaddonTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAbaddon5;
};

struct AbaddonTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAbaddon7;
};

struct AbaddonTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAbaddon6;
};

struct AbaddonTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAbaddonBorrowedTimeCd;
};

struct AbaddonTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAbaddon;
};

struct AbaddonTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAbaddon4;
};

struct AbaddonTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAbaddon3;
};

struct AbaddonTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAbaddon2;
};

struct AbyssalUnderlordTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUnderlord7;
};

struct AbyssalUnderlordTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUnderlord8;
};

struct AbyssalUnderlordTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUnderlord6;
};

struct AbyssalUnderlordTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUnderlord5;
};

struct AbyssalUnderlordTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUnderlord4;
};

struct AbyssalUnderlordTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUnderlord3;
};

struct AbyssalUnderlordTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUnderlord;
};

struct AbyssalUnderlordTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUnderlord9;
};

struct AlchemistTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAlchemistWeaponryPower;
};

struct AlchemistTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAlchemist;
};

struct AlchemistTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAlchemist5;
};

struct AlchemistTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAlchemist7;
};

struct AlchemistTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAlchemist8;
};

struct AlchemistTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAlchemist2;
};

struct AlchemistTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAlchemist6;
};

struct AlchemistTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAlchemist4;
};

struct AncientApparitionTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAncientApparition7;
};

struct AncientApparitionTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAncientApparitionColdFeetDistance;
};

struct AncientApparitionTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAncientApparitionBoneChill;
};

struct AncientApparitionTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAncientApparition2;
};

struct AncientApparitionTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAncientApparitionIceVortexDuration;
};

struct AncientApparitionTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAncientApparition3;
};

struct AncientApparitionTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAncientApparition1;
};

struct AncientApparitionTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAncientApparition5;
};

struct AntimageTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAntimageCounterspellReflectDuration;
};

struct AntimageTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAntimageManaBreakDamage;
};

struct AntimageTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAntimage5;
};

struct AntimageTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAntimage4;
};

struct AntimageTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAntimage3;
};

struct AntimageTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAntimage8;
};

struct AntimageTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAntimage;
};

struct AntimageTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAntimage2;
};

struct ArcWardenTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueArcWarden5;
};

struct ArcWardenTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP200;
};

struct ArcWardenTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueArcWarden4;
};

struct ArcWardenTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueArcWarden3;
};

struct ArcWardenTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueArcWarden7;
};

struct ArcWardenTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAllStats7;
};

struct ArcWardenTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueArcWarden9;
};

struct ArcWardenTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueArcWarden;
};

struct AxeTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAxeCullingBladeSpeedDuration;
};

struct AxeTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAxe8;
};

struct AxeTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAxe;
};

struct AxeTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAxe7;
};

struct AxeTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength15;
};

struct AxeTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAxe4;
};

struct AxeTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAxe2;
};

struct AxeTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueAxe5;
};

struct BaneTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBane8;
};

struct BaneTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBane11;
};

struct BaneTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBane10;
};

struct BaneTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBane9;
};

struct BaneTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBane5;
};

struct BaneTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMovementSpeed30;
};

struct BaneTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBane2;
};

struct BaneTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBane3;
};

struct BatriderTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBatrider3;
};

struct BatriderTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBatriderSmolderingResinTicks;
};

struct BatriderTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBatrider4;
};

struct BatriderTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBatrider7;
};

struct BatriderTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBatrider6;
};

struct BatriderTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBatrider5;
};

struct BatriderTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBatrider1;
};

struct BatriderTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBatrider2;
};

struct BeastmasterTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusArmor4;
};

struct BeastmasterTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBeastmaster9;
};

struct BeastmasterTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBeastmaster5;
};

struct BeastmasterTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBeastmaster4;
};

struct BeastmasterTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBeastmaster2;
};

struct BeastmasterTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBeastmaster6;
};

struct BeastmasterTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBeastmasterWildAxeCooldown;
};

struct BeastmasterTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBeastmaster7;
};

struct BloodseekerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP200;
};

struct BloodseekerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBloodseeker5;
};

struct BloodseekerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBloodseeker;
};

struct BloodseekerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBloodseeker2;
};

struct BloodseekerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBloodseeker3;
};

struct BloodseekerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAgility15;
};

struct BloodseekerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBloodseeker7;
};

struct BloodseekerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBloodseeker4;
};

struct BountyHunterTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBountyHunter5;
};

struct BountyHunterTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage30;
};

struct BountyHunterTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBountyHunter9;
};

struct BountyHunterTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBountyHunter3;
};

struct BountyHunterTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBountyHunter2;
};

struct BountyHunterTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBountyHunter;
};

struct BountyHunterTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBountyHunter8;
};

struct BountyHunterTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBountyHunterJinadaNoCooldown;
};

struct BrewmasterTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBrewmaster2;
};

struct BrewmasterTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBrewmasterBrewedUpDuration;
};

struct BrewmasterTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBrewmaster5;
};

struct BrewmasterTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBrewmaster;
};

struct BrewmasterTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBrewmasterPrimalSplitCooldown;
};

struct BrewmasterTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackSpeed110;
};

struct BrewmasterTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBrewmasterDrunkenBrawlerStanceBonus;
};

struct BrewmasterTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBrewmaster4;
};

struct BristlebackTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackSpeed25;
};

struct BristlebackTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen150;
};

struct BristlebackTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBristleback5;
};

struct BristlebackTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBristleback6;
};

struct BristlebackTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHPRegen25;
};

struct BristlebackTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBristleback2;
};

struct BristlebackTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBristleback;
};

struct BristlebackTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBristleback3;
};

struct BroodmotherTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBroodmother3;
};

struct BroodmotherTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBroodmother6;
};

struct BroodmotherTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBroodmother2;
};

struct BroodmotherTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBroodmother4;
};

struct BroodmotherTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBroodmother5;
};

struct BroodmotherTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBroodmother7;
};

struct BroodmotherTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBroodmother1;
};

struct BroodmotherTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBroodmotherWebSpeed;
};

struct CentaurTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHPRegen45;
};

struct CentaurTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMovementSpeed15;
};

struct CentaurTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength10;
};

struct CentaurTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCentaur4;
};

struct CentaurTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCentaur3;
};

struct CentaurTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCentaur5;
};

struct CentaurTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCentaur1;
};

struct CentaurTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCentaur2;
};

struct ChaosKnightTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChaosKnight6;
};

struct ChaosKnightTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChaosKnight2;
};

struct ChaosKnightTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChaosKnight8;
};

struct ChaosKnightTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength10;
};

struct ChaosKnightTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChaosKnight3;
};

struct ChaosKnightTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChaosKnight;
};

struct ChaosKnightTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChaosKnight5;
};

struct ChaosKnightTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChaosKnight7;
};

struct ChenTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChen11;
};

struct ChenTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChenZealot;
};

struct ChenTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChen5;
};

struct ChenTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChen8;
};

struct ChenTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChenDivineFavorHealing;
};

struct ChenTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChen4;
};

struct ChenTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChen12;
};

struct ChenTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueChen2;
};

struct ClinkzTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClinkz1;
};

struct ClinkzTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClinkz10;
};

struct ClinkzTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackRange50;
};

struct ClinkzTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClinkz8;
};

struct ClinkzTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClinkz7;
};

struct ClinkzTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClinkzSkeletons;
};

struct ClinkzTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClinkz4;
};

struct ClinkzTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClinkz3;
};

struct CrystalMaidenTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP200;
};

struct CrystalMaidenTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusIntelligence12;
};

struct CrystalMaidenTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCrystalMaidenFrostbiteCastrange;
};

struct CrystalMaidenTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCrystalMaiden5;
};

struct CrystalMaidenTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCrystalMaidenGlacialGuardManaMultiplier;
};

struct CrystalMaidenTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCrystalMaiden3;
};

struct CrystalMaidenTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCrystalMaiden1;
};

struct CrystalMaidenTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueCrystalMaiden2;
};

struct DarkSeerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkSeer7;
};

struct DarkSeerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusArmor4;
};

struct DarkSeerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkSeer2;
};

struct DarkSeerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkSeer6;
};

struct DarkSeerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkSeer13;
};

struct DarkSeerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkSeer;
};

struct DarkSeerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkSeer14;
};

struct DarkSeerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkSeer3;
};

struct DarkWillowTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkWillow6;
};

struct DarkWillowTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusIntelligence12;
};

struct DarkWillowTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkWillow4;
};

struct DarkWillowTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkWillow7;
};

struct DarkWillowTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkWillow1;
};

struct DarkWillowTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkWillow3;
};

struct DarkWillowTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkWillowBedlamTargets;
};

struct DarkWillowTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDarkWillow2;
};

struct DawnbreakerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDawnbreakerLuminosityCrit;
};

struct DawnbreakerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDawnbreakerCelestialHammerTargetsAllies;
};

struct DawnbreakerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDawnbreakerCelestialHammerDamage;
};

struct DawnbreakerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDawnbreakerSolarGuardianCooldown;
};

struct DawnbreakerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDawnbreakerSolarGuardianRadius;
};

struct DawnbreakerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDawnbreakerLuminosityAttackCount;
};

struct DawnbreakerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDawnbreakerFireWreathCooldown;
};

struct DawnbreakerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDawnbreakerCelestialHammerCastRange;
};

struct DazzleTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDazzle1;
};

struct DazzleTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDazzleShadowWaveCastRange;
};

struct DazzleTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDazzle3;
};

struct DazzleTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDazzle2;
};

struct DazzleTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDazzleShallowGraveCooldown;
};

struct DazzleTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDazzleNothlProjectionCooldown;
};

struct DazzleTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDazzlePoisonTouchUndispellable;
};

struct DazzleTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDazzleShallowGraveDuration;
};

struct DeathProphetTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage20;
};

struct DeathProphetTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP200;
};

struct DeathProphetTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDeathProphetSilenceAoe;
};

struct DeathProphetTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDeathProphet5;
};

struct DeathProphetTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDeathProphet;
};

struct DeathProphetTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDeathProphetCryptSwarmDamage;
};

struct DeathProphetTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDeathProphet4;
};

struct DeathProphetTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDeathProphet2;
};

struct DisruptorTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMovementSpeed20;
};

struct DisruptorTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDisruptorConsecutiveStrikeDamage;
};

struct DisruptorTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDisruptor9;
};

struct DisruptorTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDisruptor;
};

struct DisruptorTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDisruptor5;
};

struct DisruptorTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDisruptor8;
};

struct DisruptorTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDisruptor4;
};

struct DisruptorTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDisruptorThunderStrikeStrikes;
};

struct DoomBringerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMagicResistance10;
};

struct DoomBringerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDoom4;
};

struct DoomBringerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDoom6;
};

struct DoomBringerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDoom1;
};

struct DoomBringerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDoom9;
};

struct DoomBringerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage66;
};

struct DoomBringerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDoom10;
};

struct DoomBringerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDoom11;
};

struct DragonKnightTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage12;
};

struct DragonKnightTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDragonKnight3;
};

struct DragonKnightTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDragonKnight2;
};

struct DragonKnightTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP300;
};

struct DragonKnightTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDragonKnight7;
};

struct DragonKnightTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDragonKnight9;
};

struct DragonKnightTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDragonKnight;
};

struct DragonKnightTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDragonKnightWyrmsWrathDamage;
};

struct DrowRangerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDrowRanger7;
};

struct DrowRangerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDrowRanger2;
};

struct DrowRangerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackRange75;
};

struct DrowRangerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDrowRanger6;
};

struct DrowRangerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDrowRangerGustSelfmovespeed;
};

struct DrowRangerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDrowRanger1;
};

struct DrowRangerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDrowRanger3;
};

struct DrowRangerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueDrowRanger8;
};

struct EarthSpiritTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthSpirit7;
};

struct EarthSpiritTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthSpirit4;
};

struct EarthSpiritTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthSpiritRollingBoulderStun;
};

struct EarthSpiritTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthSpirit6;
};

struct EarthSpiritTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthSpirit8;
};

struct EarthSpiritTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthSpirit5;
};

struct EarthSpiritTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthSpirit2;
};

struct EarthSpiritTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthSpirit;
};

struct EarthshakerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackBaseDamage25;
};

struct EarthshakerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthshaker4;
};

struct EarthshakerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthshaker3;
};

struct EarthshakerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthshaker6;
};

struct EarthshakerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthshaker2;
};

struct EarthshakerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthshakerTotemDamage;
};

struct EarthshakerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthshakerEchoCd;
};

struct EarthshakerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEarthshaker;
};

struct ElderTitanTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusCleave40;
};

struct ElderTitanTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueElderTitan2;
};

struct ElderTitanTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueElderTitanBonusSpiritSpeed;
};

struct ElderTitanTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueElderTitan4;
};

struct ElderTitanTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueElderTitan;
};

struct ElderTitanTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueElderTitan5;
};

struct ElderTitanTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueElderTitan3;
};

struct ElderTitanTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueElderTitanMomentumAttackSpeed;
};

struct EmberSpiritTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage12;
};

struct EmberSpiritTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEmberSpirit1;
};

struct EmberSpiritTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEmberSpirit3;
};

struct EmberSpiritTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEmberSpirit2;
};

struct EmberSpiritTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEmberSpirit6;
};

struct EmberSpiritTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEmberSpiritChainsDps;
};

struct EmberSpiritTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEmberSpirit4;
};

struct EmberSpiritTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEmberSpirit5;
};

struct EnchantressTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnchantressEnchantArmor;
};

struct EnchantressTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnchantress6;
};

struct EnchantressTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnchantressEnchantAttackspeed;
};

struct EnchantressTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnchantress5;
};

struct EnchantressTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnchantress2;
};

struct EnchantressTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnchantressEnchantHealthDamage;
};

struct EnchantressTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnchantress4;
};

struct EnchantressTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnchantress3;
};

struct EnigmaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnigma4;
};

struct EnigmaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnigma6;
};

struct EnigmaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP250;
};

struct EnigmaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnigma5;
};

struct EnigmaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnigma9;
};

struct EnigmaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnigma3;
};

struct EnigmaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnigma2;
};

struct EnigmaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueEnigma;
};

struct FacelessVoidTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFacelessVoid6;
};

struct FacelessVoidTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFacelessVoid7;
};

struct FacelessVoidTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFacelessVoid3;
};

struct FacelessVoidTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFacelessVoid8;
};

struct FacelessVoidTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFacelessVoid;
};

struct FacelessVoidTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFacelessVoid5;
};

struct FacelessVoidTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFacelessVoid4;
};

struct FacelessVoidTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFacelessVoid2;
};

struct FurionTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFurion6;
};

struct FurionTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFurion5;
};

struct FurionTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFurion2;
};

struct FurionTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP300;
};

struct FurionTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFurion7;
};

struct FurionTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFurionForceOfNatureTreants;
};

struct FurionTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFurion3;
};

struct FurionTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueFurion;
};

struct GrimstrokeTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGrimstroke8;
};

struct GrimstrokeTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGrimstroke7;
};

struct GrimstrokeTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGrimstrokeSoulChainReflectDamage;
};

struct GrimstrokeTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGrimstroke6;
};

struct GrimstrokeTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGrimstroke2;
};

struct GrimstrokeTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGrimstroke4;
};

struct GrimstrokeTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGrimstroke1;
};

struct GrimstrokeTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGrimstroke3;
};

struct GyrocopterTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGyrocopterHomingMissileDamage;
};

struct GyrocopterTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP175;
};

struct GyrocopterTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGyrocopter6;
};

struct GyrocopterTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGyrocopter5;
};

struct GyrocopterTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGyrocopter2;
};

struct GyrocopterTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGyrocopter3;
};

struct GyrocopterTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGyrocopter1;
};

struct GyrocopterTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueGyrocopter4;
};

struct HoodwinkTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHoodwinkBushwhackDamage;
};

struct HoodwinkTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP200;
};

struct HoodwinkTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHoodwinkScurryCharges;
};

struct HoodwinkTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAgility15;
};

struct HoodwinkTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHoodwinkSharpshooterVision;
};

struct HoodwinkTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHoodwinkAcornShotBounces;
};

struct HoodwinkTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHoodwinkSharpshooterDamage;
};

struct HoodwinkTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHoodwinkAcornShotCharges;
};

struct HuskarTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHuskar3;
};

struct HuskarTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHuskar4;
};

struct HuskarTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHuskar2;
};

struct HuskarTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusLifesteal12;
};

struct HuskarTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHuskar6;
};

struct HuskarTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHuskar7;
};

struct HuskarTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHuskar5;
};

struct HuskarTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueHuskar;
};

struct InvokerTalent10Left {
    static constexpr AbilityId kId = AbilityId::InvokerEmp;
};

struct InvokerTalent10Right {
    static constexpr AbilityId kId = AbilityId::InvokerAlacrity;
};

struct InvokerTalent15Left {
    static constexpr AbilityId kId = AbilityId::InvokerChaosMeteor;
};

struct InvokerTalent15Right {
    static constexpr AbilityId kId = AbilityId::InvokerSunStrike;
};

struct InvokerTalent20Left {
    static constexpr AbilityId kId = AbilityId::InvokerForgeSpirit;
};

struct InvokerTalent20Right {
    static constexpr AbilityId kId = AbilityId::InvokerIceWall;
};

struct InvokerTalent25Left {
    static constexpr AbilityId kId = AbilityId::InvokerDeafeningBlast;
};

struct InvokerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueInvokerIceWallDps;
};

struct JakiroTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJakiro4;
};

struct JakiroTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJakiro6;
};

struct JakiroTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackRange175;
};

struct JakiroTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJakiroDualbreathCooldown;
};

struct JakiroTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJakiro;
};

struct JakiroTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJakiro7;
};

struct JakiroTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJakiro2;
};

struct JakiroTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJakiro3;
};

struct JuggernautTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJuggernaut5;
};

struct JuggernautTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJuggernaut3;
};

struct JuggernautTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJuggernautOmnislashCooldown;
};

struct JuggernautTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJuggernautBladeFuryMovespeed;
};

struct JuggernautTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJuggernaut4;
};

struct JuggernautTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJuggernautBladeFuryCooldown;
};

struct JuggernautTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJuggernautOmnislashDuration;
};

struct JuggernautTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueJuggernautBladeDanceLifesteal;
};

struct KeeperOfTheLightTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKeeperOfTheLight8;
};

struct KeeperOfTheLightTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKeeperOfTheLightIlluminateCooldown;
};

struct KeeperOfTheLightTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKeeperOfTheLight11;
};

struct KeeperOfTheLightTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKeeperOfTheLight5;
};

struct KeeperOfTheLightTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKeeperOfTheLight2;
};

struct KeeperOfTheLightTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKeeperOfTheLight3;
};

struct KeeperOfTheLightTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKeeperOfTheLight14;
};

struct KezTalent10Left {
    static constexpr AbilityId kId = AbilityId::KezRavensVeil;
};

struct KezTalent10Right {
    static constexpr AbilityId kId = AbilityId::KezShodoSaiParryCancel;
};

struct KezTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKezSwitchWeaponsSwapBonus;
};

struct KezTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKezRaptorDanceRadius;
};

struct KezTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKezFalconRushDuration;
};

struct KezTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKezRaptorDanceStrikes;
};

struct KezTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKezKazuraKatanaBleedDamage;
};

struct KezTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKezFalconRushAttackSpeed;
};

struct KunkkaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKunkkaRumDuration;
};

struct KunkkaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKunkkaTidebringerSlow;
};

struct KunkkaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKunkka7;
};

struct KunkkaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKunkka2;
};

struct KunkkaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKunkkaTorrentCooldown;
};

struct KunkkaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKunkka4;
};

struct KunkkaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusSpellAoE75;
};

struct KunkkaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueKunkkaTidebringerArmorPierce;
};

struct LargoTalent10Left {
    static constexpr AbilityId kId = AbilityId::LargoSongGoodVibrations;
};

struct LargoTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLargo1;
};

struct LargoTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLargo2;
};

struct LargoTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLargo3;
};

struct LegionCommanderTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLegionCommanderOverwhelmingOddsAttackSpeed;
};

struct LegionCommanderTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLegionCommanderOutfightThemArmor;
};

struct LegionCommanderTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLegionCommander6;
};

struct LegionCommanderTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLegionCommander4;
};

struct LegionCommanderTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLegionCommanderDuelDuration;
};

struct LegionCommanderTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLegionCommander3;
};

struct LegionCommanderTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLegionCommanderMomentOfCourageCrit;
};

struct LegionCommanderTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLegionCommanderDuelRefreshOnVictory;
};

struct LeshracTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen150;
};

struct LeshracTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusArmor4;
};

struct LeshracTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLeshrac6;
};

struct LeshracTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLeshrac4;
};

struct LeshracTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLeshrac1;
};

struct LeshracTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLeshrac3;
};

struct LeshracTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLeshrac7;
};

struct LeshracTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLeshracPulseNovaLightning;
};

struct LichTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLich8;
};

struct LichTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLich6;
};

struct LichTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLich2;
};

struct LichTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLich3;
};

struct LichTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLich4;
};

struct LichTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLich7;
};

struct LichTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLich1;
};

struct LichTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLich5;
};

struct LifeStealerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAllStats4;
};

struct LifeStealerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMovementSpeed15;
};

struct LifeStealerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLifestealerInfestDamage;
};

struct LifeStealerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLifestealer4;
};

struct LifeStealerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLifestealerInfestTargetBonus;
};

struct LifeStealerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLifestealer6;
};

struct LifeStealerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLifestealer3;
};

struct LifeStealerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLifestealer;
};

struct LinaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLina4;
};

struct LinaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLina1;
};

struct LinaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage30;
};

struct LinaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLina3;
};

struct LinaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLina6;
};

struct LinaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLina2;
};

struct LinaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLina7;
};

struct LinaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLinaCritDebuff;
};

struct LionTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLion6;
};

struct LionTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMovementSpeed20;
};

struct LionTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLion5;
};

struct LionTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLion11;
};

struct LionTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLion8;
};

struct LionTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLion10;
};

struct LionTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLion4;
};

struct LionTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLion2;
};

struct LoneDruidTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLoneDruid2;
};

struct LoneDruidTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLoneDruid1;
};

struct LoneDruidTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLoneDruid4;
};

struct LoneDruidTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAgility12;
};

struct LoneDruidTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLoneDruidSavageRoarAoe;
};

struct LoneDruidTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackSpeed55;
};

struct LoneDruidTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLoneDruid8;
};

struct LoneDruidTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLoneDruidEntangleDuration;
};

struct LunaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLuna7;
};

struct LunaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLuna4;
};

struct LunaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLunaLunarOrbitGlaiveCount;
};

struct LunaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLuna1;
};

struct LunaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLuna6;
};

struct LunaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLunaLunarOrbitSpeedDamage;
};

struct LunaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLuna3;
};

struct LunaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLuna5;
};

struct LycanTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLycanHowlArmor;
};

struct LycanTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLycan3;
};

struct LycanTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLycan7;
};

struct LycanTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLycan8;
};

struct LycanTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLycan1;
};

struct LycanTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLycan4;
};

struct LycanTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLycan5;
};

struct LycanTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueLycan2;
};

struct MagnataurTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen150;
};

struct MagnataurTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMagnus6;
};

struct MagnataurTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMagnusReversePolarityStats;
};

struct MagnataurTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMagnus7;
};

struct MagnataurTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMagnus;
};

struct MagnataurTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMagnusSkewerDamageDistance;
};

struct MagnataurTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMagnus2;
};

struct MagnataurTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMagnus5;
};

struct MarciTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarciDisposeSlow;
};

struct MarciTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarciReboundRadius;
};

struct MarciTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarciGrappleDamage;
};

struct MarciTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarciGuardianDamage;
};

struct MarciTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarciGrappleStunDuration_2;
};

struct MarciTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarciUnleashSpeed;
};

struct MarciTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarciUnleashExtendDuration;
};

struct MarciTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarciGuardianStrongDispel;
};

struct MarsTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarsBulwarkDamageReduction;
};

struct MarsTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen150;
};

struct MarsTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarsRebukeCooldown;
};

struct MarsTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarsSpearBonusDamage;
};

struct MarsTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarsArenaOfBloodDamage;
};

struct MarsTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarsSpearStunDuration;
};

struct MarsTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarsGodsRebukeExtraCrit;
};

struct MarsTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMarsArenaOfBloodHpRegen;
};

struct MedusaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMedusaGorgonsGraspDuration;
};

struct MedusaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMedusa8;
};

struct MedusaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMedusaGorgonsGraspRadius;
};

struct MedusaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMedusa5;
};

struct MedusaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMedusaSnakeDamage;
};

struct MedusaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMedusa2;
};

struct MedusaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMedusa;
};

struct MedusaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusIntelligence40;
};

struct MeepoTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength6;
};

struct MeepoTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMeepo3;
};

struct MeepoTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusEvasion15;
};

struct MeepoTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMeepo2;
};

struct MeepoTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMeepo4;
};

struct MeepoTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMeepo6;
};

struct MeepoTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP400;
};

struct MeepoTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMeepoPoofCastPoint;
};

struct MiranaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMirana3;
};

struct MiranaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMirana6;
};

struct MiranaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMirana5;
};

struct MiranaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMirana1;
};

struct MiranaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMirana7;
};

struct MiranaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMiranaQuiverDamage;
};

struct MiranaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMirana2;
};

struct MiranaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMirana4;
};

struct MonkeyKingTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMonkeyKing7;
};

struct MonkeyKingTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMonkeyKing9;
};

struct MonkeyKingTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMonkeyKing8;
};

struct MonkeyKingTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMonkeyKing2;
};

struct MonkeyKingTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMonkeyKing3;
};

struct MonkeyKingTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMonkeyKing10;
};

struct MonkeyKingTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMonkeyKing11;
};

struct MonkeyKingTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMonkeyKing6;
};

struct MorphlingTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMagicResistance15;
};

struct MorphlingTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMorphling8;
};

struct MorphlingTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMorphling1;
};

struct MuertaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMuertaDeadShotRange;
};

struct MuertaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackSpeed20;
};

struct MuertaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMuertaTheCallingNumRevenants;
};

struct MuertaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusIntelligence15;
};

struct MuertaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMuertaPierceTheVeilDuration;
};

struct MuertaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMuertaTheCallingSlow;
};

struct MuertaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMuertaGunslingerDoubleShotChance;
};

struct MuertaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueMuertaDeadShotCharges;
};

struct NagaSirenTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNagaSirenReelInSpeed;
};

struct NagaSirenTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNagaSiren2;
};

struct NagaSirenTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNagaSiren4;
};

struct NagaSirenTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNagaSirenEelskinEvasion;
};

struct NagaSirenTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNagaSiren5;
};

struct NagaSirenTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNagaSiren6;
};

struct NagaSirenTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNagaSiren;
};

struct NagaSirenTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAgility25;
};

struct NecrolyteTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNecrophos6;
};

struct NecrolyteTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNecrophosHeartstopperRegenDuration;
};

struct NecrolyteTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNecrophos3;
};

struct NecrolyteTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNecrophos4;
};

struct NecrolyteTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusSpellAoE50;
};

struct NecrolyteTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNecrophos5;
};

struct NecrolyteTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNecrophosReaperScytheDamagePerHealth;
};

struct NecrolyteTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNecrophos;
};

struct NevermoreTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNevermore7;
};

struct NevermoreTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNevermoreFrenzyMaxCollectionCount;
};

struct NevermoreTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNevermore3;
};

struct NevermoreTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNevermoreFrenzyHealPerSoul;
};

struct NevermoreTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNevermore1;
};

struct NevermoreTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNevermore6;
};

struct NevermoreTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNevermoreFrenzyCastspeed;
};

struct NevermoreTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNevermoreRazeProcsattacks;
};

struct NightStalkerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNightStalker4;
};

struct NightStalkerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNightStalkerCripplingFearDamage;
};

struct NightStalkerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNightStalker3;
};

struct NightStalkerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNightStalkerHunterStatusResist;
};

struct NightStalkerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNightStalkerCripplingFearRadius;
};

struct NightStalkerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength15;
};

struct NightStalkerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNightStalker2;
};

struct NightStalkerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNightStalker;
};

struct NyxAssassinTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNyx4;
};

struct NyxAssassinTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNyx3;
};

struct NyxAssassinTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNyxVendettaDamage;
};

struct NyxAssassinTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNyxJoltCooldown;
};

struct NyxAssassinTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNyx6;
};

struct NyxAssassinTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNyx2;
};

struct NyxAssassinTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueNyxAssassinScarabMetabolism;
};

struct NyxAssassinTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAgility80;
};

struct ObsidianDestroyerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOutworldDevourerAstralCastrange;
};

struct ObsidianDestroyerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMP200;
};

struct ObsidianDestroyerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOutworldDevourerFluxRestore;
};

struct ObsidianDestroyerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOutworldDevourer3;
};

struct ObsidianDestroyerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOutworldDevourerBarrier;
};

struct ObsidianDestroyerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOutworldDevourer4;
};

struct ObsidianDestroyerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOutworldDevourer;
};

struct ObsidianDestroyerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOutworldDevourer5;
};

struct OgreMagiTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOgreMagi4;
};

struct OgreMagiTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOgreMagiDumbLuckMana;
};

struct OgreMagiTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage80;
};

struct OgreMagiTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOgreMagi;
};

struct OgreMagiTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength25;
};

struct OgreMagiTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOgreMagi2;
};

struct OgreMagiTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOgreMagi3;
};

struct OgreMagiTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOgreMagiMulticastChance;
};

struct OmniknightTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOmniknight2;
};

struct OmniknightTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackBaseDamage30;
};

struct OmniknightTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOmniknight3;
};

struct OmniknightTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOmniknight7;
};

struct OmniknightTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOmniknightDegenAuraRadius;
};

struct OmniknightTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOmniknight6;
};

struct OmniknightTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOmniknight1;
};

struct OmniknightTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOmniknight4;
};

struct OracleTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOracle2;
};

struct OracleTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOracle9;
};

struct OracleTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOracle3;
};

struct OracleTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOracle8;
};

struct OracleTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOracle6;
};

struct OracleTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOracle5;
};

struct OracleTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOracle7;
};

struct OracleTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueOracle;
};

struct PangolierTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePangolierLuckyshotArmor;
};

struct PangolierTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePangolier;
};

struct PangolierTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePangolier4;
};

struct PangolierTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePangolierShieldCrashHerostacks;
};

struct PangolierTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePangolier6;
};

struct PangolierTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePangolierShieldCrashCooldown;
};

struct PangolierTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePangolier3;
};

struct PangolierTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePangolier5;
};

struct PhantomAssassinTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomAssassin4;
};

struct PhantomAssassinTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomAssassin7;
};

struct PhantomAssassinTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomAssassin3;
};

struct PhantomAssassinTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomAssassin5;
};

struct PhantomAssassinTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomAssassin6;
};

struct PhantomAssassinTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomAssassinStrikeAspd;
};

struct PhantomAssassinTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomAssassin2;
};

struct PhantomAssassinTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomAssassin;
};

struct PhantomLancerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomLancerLanceSlowDuration;
};

struct PhantomLancerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomLancerDoppelwalkCastRange;
};

struct PhantomLancerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomLancerLanceDamage;
};

struct PhantomLancerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomLancerJuxtaposeIllusioProcChance;
};

struct PhantomLancerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomLancerIllusionLances;
};

struct PhantomLancerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomLancerJuxtaposeDamageIn;
};

struct PhantomLancerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomLancer4;
};

struct PhantomLancerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhantomLancerIllusoryArmamentsDuration;
};

struct PhoenixTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhoenix6;
};

struct PhoenixTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhoenixDyingLightDamage;
};

struct PhoenixTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhoenix3;
};

struct PhoenixTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHPRegen25;
};

struct PhoenixTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhoenix5;
};

struct PhoenixTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhoenix2;
};

struct PhoenixTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhoenix1;
};

struct PhoenixTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePhoenix4;
};

struct PrimalBeastTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage25;
};

struct PrimalBeastTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePrimalBeastTrampleMagicResist;
};

struct PrimalBeastTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePrimalBeastTrampleCooldown;
};

struct PrimalBeastTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePrimalBeastUproarArmor;
};

struct PrimalBeastTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePrimalBeastTrampleAttackDamage;
};

struct PrimalBeastTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePrimalBeastRoarDispells;
};

struct PrimalBeastTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePrimalBeastColossalTrample;
};

struct PrimalBeastTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePrimalBeastPulverizeDuration;
};

struct PuckTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePuckOrbDamage;
};

struct PuckTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePuck7;
};

struct PuckTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePuck5;
};

struct PuckTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePuck6;
};

struct PuckTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePuck2;
};

struct PuckTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePuckCoilDamage;
};

struct PuckTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePuck;
};

struct PuckTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePuckRiftRadius;
};

struct PudgeTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusArmor5;
};

struct PudgeTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePudge4;
};

struct PudgeTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusSpellLifesteal8;
};

struct PudgeTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePudge7;
};

struct PudgeTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePudge6;
};

struct PudgeTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePudge5;
};

struct PudgeTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePudge3;
};

struct PudgeTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePudge1;
};

struct PugnaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePugna4;
};

struct PugnaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP200;
};

struct PugnaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePugnaDecrepifyAllyMovespeed;
};

struct PugnaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePugna6;
};

struct PugnaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePugna1;
};

struct PugnaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePugna5;
};

struct PugnaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePugna2;
};

struct PugnaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniquePugna3;
};

struct QueenofpainTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueQueenOfPain1;
};

struct QueenofpainTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength7;
};

struct QueenofpainTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueQueenOfPain4;
};

struct QueenofpainTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage35;
};

struct QueenofpainTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueQueenOfPain2;
};

struct QueenofpainTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueQueenOfPain3;
};

struct QueenofpainTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueQueenOfPain6;
};

struct QueenofpainTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueQueenOfPain7;
};

struct RattletrapTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClockwerkBatteryAssaultDuration;
};

struct RattletrapTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClockwerkHookshotDamage;
};

struct RattletrapTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClockwerk5;
};

struct RattletrapTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClockwerk3;
};

struct RattletrapTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClockwerk4;
};

struct RattletrapTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClockwerk2;
};

struct RattletrapTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClockwerkRocketFlareCharges;
};

struct RattletrapTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueClockwerk;
};

struct RazorTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRazor4;
};

struct RazorTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusArmor4;
};

struct RazorTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRazor;
};

struct RazorTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength12;
};

struct RazorTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRazorStormSurgeDamageAndSlow;
};

struct RazorTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRazor2;
};

struct RazorTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRazorPlasmafieldSecondRing;
};

struct RazorTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRazorStaticLinkAspd;
};

struct RikiTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRiki7;
};

struct RikiTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRiki8;
};

struct RikiTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRikiTricksDmg;
};

struct RikiTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRiki3;
};

struct RikiTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRiki1;
};

struct RikiTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRiki5;
};

struct RikiTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRiki6;
};

struct RikiTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRiki9;
};

struct RingmasterTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRingmasterDaggerCharge;
};

struct RingmasterTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRingmasterWhipRadius;
};

struct RingmasterTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRingmasterDaggerPenetrates;
};

struct RingmasterTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRingmasterWhipDebuffImmunity;
};

struct RingmasterTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRingmasterDaggerBleedAndSlowDuration;
};

struct RingmasterTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRingmasterWhipDamage;
};

struct RingmasterTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRingmasterWheelRadius;
};

struct RingmasterTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRingmasterTheBoxStrongDispelAndFlying;
};

struct RubickTalent10Left {
    static constexpr AbilityId kId = AbilityId::RubickCuriosity;
};

struct RubickTalent10Right {
    static constexpr AbilityId kId = AbilityId::RubickTelekinesisLandSelf;
};

struct RubickTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRubick4;
};

struct RubickTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP200;
};

struct RubickTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRubick6;
};

struct RubickTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRubick3;
};

struct RubickTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRubickFadeBoltSpellReduction;
};

struct RubickTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueRubick8;
};

struct SandKingTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSandKing3;
};

struct SandKingTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSandKingCausticFinaleRadius;
};

struct SandKingTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSandKing2;
};

struct SandKingTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSandKing8;
};

struct SandKingTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSandKing7;
};

struct SandKingTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSandKing;
};

struct SandKingTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSandKingScorpionStrikeDamage;
};

struct SandKingTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSandKing4;
};

struct ShadowDemonTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowDemon4;
};

struct ShadowDemonTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength8;
};

struct ShadowDemonTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMovementSpeed20;
};

struct ShadowDemonTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowDemon3;
};

struct ShadowDemonTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowDemonDisseminateDamage;
};

struct ShadowDemonTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowDemon9;
};

struct ShadowDemonTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowDemonPurgePoison;
};

struct ShadowDemonTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowDemon7;
};

struct ShadowShamanTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowShaman6;
};

struct ShadowShamanTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen175;
};

struct ShadowShamanTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowShaman8;
};

struct ShadowShamanTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowShaman7;
};

struct ShadowShamanTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowShaman2;
};

struct ShadowShamanTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowShaman1;
};

struct ShadowShamanTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowShaman3;
};

struct ShadowShamanTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueShadowShaman4;
};

struct ShredderTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTimbersawReactiveArmorRegenPerStack;
};

struct ShredderTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen150;
};

struct ShredderTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTimbersaw5;
};

struct ShredderTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTimbersaw2;
};

struct ShredderTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTimbersawExposureTherapyHealth;
};

struct ShredderTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTimbersaw4;
};

struct ShredderTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTimbersaw;
};

struct ShredderTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTimbersaw3;
};

struct SilencerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackSpeed25;
};

struct SilencerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSilencerBrainDrainDamage;
};

struct SilencerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSilencer7;
};

struct SilencerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSilencerArcaneCurseDuration;
};

struct SilencerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSilencer5;
};

struct SilencerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSilencer4;
};

struct SilencerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSilencer3;
};

struct SilencerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSilencerGlobalDuration;
};

struct SkeletonKingTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWraithKing2;
};

struct SkeletonKingTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWraithKingFacet1;
};

struct SkeletonKingTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWraithKing11;
};

struct SkeletonKingTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP300;
};

struct SkeletonKingTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackSpeed40;
};

struct SkeletonKingTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWraithKingFacet3;
};

struct SkeletonKingTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWraithKing10;
};

struct SkeletonKingTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWraithKing4;
};

struct SkywrathMageTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSkywrathScionShieldBarrier;
};

struct SkywrathMageTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSkywrath6;
};

struct SkywrathMageTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSkywrath;
};

struct SkywrathMageTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSkywrathConcussiveShotSlow;
};

struct SkywrathMageTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSkywrath4;
};

struct SkywrathMageTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSkywrath3;
};

struct SkywrathMageTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSkywrath2;
};

struct SkywrathMageTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSkywrath5;
};

struct SlardarTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlardar7;
};

struct SlardarTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP175;
};

struct SlardarTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlardar4;
};

struct SlardarTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlardar5;
};

struct SlardarTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlardar;
};

struct SlardarTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlardar6;
};

struct SlardarTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlardar2;
};

struct SlardarTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlardar3;
};

struct SlarkTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlark6;
};

struct SlarkTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlark;
};

struct SlarkTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlark2;
};

struct SlarkTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlark8;
};

struct SlarkTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlark4;
};

struct SlarkTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlark7;
};

struct SlarkTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlark3;
};

struct SlarkTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSlark5;
};

struct SnapfireTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSnapfire7;
};

struct SnapfireTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSnapfire5;
};

struct SnapfireTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSnapfire2;
};

struct SnapfireTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusCastRange125;
};

struct SnapfireTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSnapfire8;
};

struct SnapfireTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSnapfireScatterblastKnockback;
};

struct SnapfireTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSnapfire6;
};

struct SnapfireTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSnapfire1;
};

struct SniperTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSniper5;
};

struct SniperTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSniperHeadshotDamage;
};

struct SniperTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSniper6;
};

struct SniperTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSniper1;
};

struct SniperTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSniper4;
};

struct SniperTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSniperShrapnelDamage;
};

struct SniperTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSniper2;
};

struct SniperTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSniper3;
};

struct SpectreTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpectre;
};

struct SpectreTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpectre2;
};

struct SpectreTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpectreShadowStepDuration;
};

struct SpectreTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpectre6;
};

struct SpectreTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP300;
};

struct SpectreTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpectre3;
};

struct SpectreTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpectre4;
};

struct SpectreTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpectre5;
};

struct SpiritBreakerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusNightVision500;
};

struct SpiritBreakerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusArmor4;
};

struct SpiritBreakerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpiritBreaker2;
};

struct SpiritBreakerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpiritBreakerIncreasedChargeSpeed;
};

struct SpiritBreakerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueBullRushMovementIncrease;
};

struct SpiritBreakerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpiritBreakerShield;
};

struct SpiritBreakerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpiritBreaker3;
};

struct SpiritBreakerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSpiritBreaker4;
};

struct StormSpiritTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP175;
};

struct StormSpiritTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen150;
};

struct StormSpiritTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueStormSpiritOverloadAspd;
};

struct StormSpiritTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueStormSpirit5;
};

struct StormSpiritTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueStormSpirit;
};

struct StormSpiritTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueStormSpirit8;
};

struct StormSpiritTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueStormSpirit7;
};

struct StormSpiritTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueStormSpirit4;
};

struct SvenTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSven5;
};

struct SvenTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSvenGodsStrengthSlowResist;
};

struct SvenTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSven3;
};

struct SvenTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSven8;
};

struct SvenTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSvenStormhammerCooldown;
};

struct SvenTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSven7;
};

struct SvenTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSven2;
};

struct SvenTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueSven4;
};

struct TechiesTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTechies6;
};

struct TechiesTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMP150;
};

struct TechiesTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTechies;
};

struct TechiesTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTechiesTazerDuration;
};

struct TechiesTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTechies2;
};

struct TechiesTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTechies5;
};

struct TechiesTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage253;
};

struct TechiesTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTechies4;
};

struct TemplarAssassinTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTemplarAssassinMeldDuration;
};

struct TemplarAssassinTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTemplarAssassin3;
};

struct TemplarAssassinTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTemplarAssassinMeldAttackRangeBonus;
};

struct TemplarAssassinTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTemplarAssassin6;
};

struct TemplarAssassinTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTemplarAssassin4;
};

struct TemplarAssassinTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTemplarAssassin8;
};

struct TemplarAssassinTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTemplarAssassin7;
};

struct TemplarAssassinTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTemplarAssassin;
};

struct TerrorbladeTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTerrorblade2;
};

struct TerrorbladeTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTerrorblade4;
};

struct TerrorbladeTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTerrorbladeMetamorphosisCooldown;
};

struct TerrorbladeTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTerrorbladeSunderHpThreshold;
};

struct TerrorbladeTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAllStats10;
};

struct TerrorbladeTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTerrorblade5;
};

struct TerrorbladeTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTerrorblade;
};

struct TerrorbladeTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTerrorblade3;
};

struct TidehunterTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTidehunter3;
};

struct TidehunterTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTidehunter5;
};

struct TidehunterTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTidehunter2;
};

struct TidehunterTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTidehunterRavageCooldown;
};

struct TidehunterTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTidehunterSmashOnBlubber;
};

struct TidehunterTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTidehunter;
};

struct TidehunterTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTidehunter7;
};

struct TidehunterTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTidehunter10;
};

struct TinkerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTinkerMarchDuration;
};

struct TinkerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusManaReduction10;
};

struct TinkerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTinkerDeployTurretsKnockback;
};

struct TinkerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTinker;
};

struct TinkerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTinkerDeployTurretsMissileDamage;
};

struct TinkerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTinker5;
};

struct TinkerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTinker4;
};

struct TinkerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTinkerRearmChannelTime;
};

struct TinyTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTiny4;
};

struct TinyTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTiny6;
};

struct TinyTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength10;
};

struct TinyTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTiny;
};

struct TinyTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTiny7;
};

struct TinyTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTiny5;
};

struct TinyTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTiny3;
};

struct TinyTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTiny2;
};

struct TreantTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTreant8;
};

struct TreantTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackBaseDamage50;
};

struct TreantTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTreant3;
};

struct TreantTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTreant9;
};

struct TreantTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTreant13;
};

struct TreantTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTreant2;
};

struct TreantTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTreant14;
};

struct TreantTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTreant7;
};

struct TrollWarlordTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTrollWarlordWhirlingAxesDebuffDuration;
};

struct TrollWarlordTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTrollWarlord2;
};

struct TrollWarlordTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTrollWarlord5;
};

struct TrollWarlordTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTrollWarlord;
};

struct TrollWarlordTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTrollWarlordBattleTranceMovespeed;
};

struct TrollWarlordTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTrollWarlord3;
};

struct TrollWarlordTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTrollWarlord6;
};

struct TrollWarlordTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTrollWarlord4;
};

struct TuskTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTusk3;
};

struct TuskTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTusk7;
};

struct TuskTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP325;
};

struct TuskTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTusk2;
};

struct TuskTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTusk6;
};

struct TuskTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTusk;
};

struct TuskTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTuskShardDps;
};

struct TuskTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueTusk4;
};

struct UndyingTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUndying8;
};

struct UndyingTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUndying7;
};

struct UndyingTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUndying6;
};

struct UndyingTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUndying;
};

struct UndyingTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUndying2;
};

struct UndyingTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUndying5;
};

struct UndyingTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUndying4;
};

struct UndyingTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUndying3;
};

struct UrsaTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUrsa4;
};

struct UrsaTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen175;
};

struct UrsaTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUrsaMaulHealth;
};

struct UrsaTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUrsa8;
};

struct UrsaTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUrsa2;
};

struct UrsaTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUrsa;
};

struct UrsaTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUrsa3;
};

struct UrsaTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueUrsa7;
};

struct VengefulspiritTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVengefulSpiritSwapDamage;
};

struct VengefulspiritTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVengefulSpiritMissileCastrange;
};

struct VengefulspiritTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVengefulSpirit4;
};

struct VengefulspiritTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVengefulSpirit1;
};

struct VengefulspiritTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVengefulSpiritWaveOfTerrorSteal;
};

struct VengefulspiritTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVengefulSpirit5;
};

struct VengefulspiritTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVengefulSpirit2;
};

struct VengefulspiritTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVengefulSpirit9;
};

struct VenomancerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVenomancer3;
};

struct VenomancerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVenomancerPoisonstingRegenReduction;
};

struct VenomancerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVenomancerPlagueSpread;
};

struct VenomancerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVenomancer2;
};

struct VenomancerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVenomancer5;
};

struct VenomancerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVenomancer8;
};

struct VenomancerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVenomancerPlagueDamage;
};

struct VenomancerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVenomancer;
};

struct ViperTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueViper4;
};

struct ViperTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueViper1;
};

struct ViperTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueViper3;
};

struct ViperTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueViper7;
};

struct ViperTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueViper2;
};

struct ViperTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueViperPredatorDamage;
};

struct ViperTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueViperNethertoxinRadius;
};

struct ViperTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueViper8;
};

struct VisageTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVisageSoulAssumptionCooldown;
};

struct VisageTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVisage7;
};

struct VisageTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVisageGraveChillDuration;
};

struct VisageTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVisage3;
};

struct VisageTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVisage4;
};

struct VisageTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVisage1;
};

struct VisageTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVisageCloakRecoveryTime;
};

struct VisageTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVisage6;
};

struct VoidSpiritTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusMPRegen150;
};

struct VoidSpiritTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVoidSpirit4;
};

struct VoidSpiritTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVoidSpiritResonantPulseBarrier;
};

struct VoidSpiritTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVoidSpirit2;
};

struct VoidSpiritTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVoidSpiritDissimilateOuterring;
};

struct VoidSpiritTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVoidSpirit1;
};

struct VoidSpiritTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVoidSpirit8;
};

struct VoidSpiritTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueVoidSpirit3;
};

struct WarlockTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWarlock5;
};

struct WarlockTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWarlock7;
};

struct WarlockTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWarlock10;
};

struct WarlockTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWarlockShadowWordDamage;
};

struct WarlockTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWarlock1;
};

struct WarlockTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWarlock3;
};

struct WarlockTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWarlock4;
};

struct WarlockTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWarlockFatalBondsCount;
};

struct WeaverTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWeaverShukuchiMovespeed;
};

struct WeaverTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWeaverThreadsOfFateDamage;
};

struct WeaverTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWeaver1;
};

struct WeaverTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWeaver4;
};

struct WeaverTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWeaver2;
};

struct WeaverTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWeaver3;
};

struct WeaverTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWeaver6;
};

struct WeaverTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWeaver5;
};

struct WindrunnerTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWindrangerPowershotSlow;
};

struct WindrunnerTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWindranger4;
};

struct WindrunnerTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWindranger5;
};

struct WindrunnerTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWindranger3;
};

struct WindrunnerTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWindranger6;
};

struct WindrunnerTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWindranger8;
};

struct WindrunnerTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWindranger7;
};

struct WindrunnerTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWindranger2;
};

struct WinterWyvernTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWinterWyvern5;
};

struct WinterWyvernTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusAttackDamage30;
};

struct WinterWyvernTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWinterWyvern6;
};

struct WinterWyvernTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWinterWyvern2;
};

struct WinterWyvernTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWinterWyvern1;
};

struct WinterWyvernTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWinterWyvern7;
};

struct WinterWyvernTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWinterWyvern3;
};

struct WinterWyvernTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWinterWyvern4;
};

struct WispTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWispOverchargeDuration;
};

struct WispTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusStrength8;
};

struct WispTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWisp3;
};

struct WispTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWisp;
};

struct WispTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWisp10;
};

struct WispTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWisp6;
};

struct WispTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWispRelocateDelay;
};

struct WispTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWisp4;
};

struct WitchDoctorTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWitchDoctor4;
};

struct WitchDoctorTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP175;
};

struct WitchDoctorTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWitchDoctor6;
};

struct WitchDoctorTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWitchDoctor7;
};

struct WitchDoctorTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWitchDoctorMaledictSpread;
};

struct WitchDoctorTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWitchDoctor2;
};

struct WitchDoctorTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWitchDoctor3;
};

struct WitchDoctorTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueWitchDoctor5;
};

struct ZuusTalent10Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueZeus;
};

struct ZuusTalent10Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusHP200;
};

struct ZuusTalent15Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueZeus4;
};

struct ZuusTalent15Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueZeus6;
};

struct ZuusTalent20Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueZeus2;
};

struct ZuusTalent20Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueZeus3;
};

struct ZuusTalent25Left {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueZeus5;
};

struct ZuusTalent25Right {
    static constexpr AbilityId kId = AbilityId::SpecialBonusUniqueZeusJumpCharges;
};

} // namespace dota::talents
