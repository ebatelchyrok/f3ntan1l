#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero KeeperOfTheLight (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/keeper_of_the_light.gen.hpp"

namespace dota::heroes {

class KeeperOfTheLight : public HeroOf<KeeperOfTheLight, HeroId::KeeperOfTheLight> {
public:
    using Base = HeroOf<KeeperOfTheLight, HeroId::KeeperOfTheLight>;
    using Base::Base;
    abilities::KeeperOfTheLightBlindingLight BlindingLight() const noexcept { return GetAbility<abilities::KeeperOfTheLightBlindingLight>(); }
    abilities::KeeperOfTheLightBrightSpeed BrightSpeed() const noexcept { return GetAbility<abilities::KeeperOfTheLightBrightSpeed>(); }
    abilities::KeeperOfTheLightChakraMagic ChakraMagic() const noexcept { return GetAbility<abilities::KeeperOfTheLightChakraMagic>(); }
    abilities::KeeperOfTheLightEmpty1 Empty1() const noexcept { return GetAbility<abilities::KeeperOfTheLightEmpty1>(); }
    abilities::KeeperOfTheLightEmpty2 Empty2() const noexcept { return GetAbility<abilities::KeeperOfTheLightEmpty2>(); }
    abilities::KeeperOfTheLightIlluminate Illuminate() const noexcept { return GetAbility<abilities::KeeperOfTheLightIlluminate>(); }
    abilities::KeeperOfTheLightIlluminateEnd IlluminateEnd() const noexcept { return GetAbility<abilities::KeeperOfTheLightIlluminateEnd>(); }
    abilities::KeeperOfTheLightManaLeak ManaLeak() const noexcept { return GetAbility<abilities::KeeperOfTheLightManaLeak>(); }
    abilities::KeeperOfTheLightManaMagnifier ManaMagnifier() const noexcept { return GetAbility<abilities::KeeperOfTheLightManaMagnifier>(); }
    abilities::KeeperOfTheLightRadiantBind RadiantBind() const noexcept { return GetAbility<abilities::KeeperOfTheLightRadiantBind>(); }
    abilities::KeeperOfTheLightRecall Recall() const noexcept { return GetAbility<abilities::KeeperOfTheLightRecall>(); }
    abilities::KeeperOfTheLightSpecialReserve SpecialReserve() const noexcept { return GetAbility<abilities::KeeperOfTheLightSpecialReserve>(); }
    abilities::KeeperOfTheLightSpiritForm SpiritForm() const noexcept { return GetAbility<abilities::KeeperOfTheLightSpiritForm>(); }
    abilities::KeeperOfTheLightSpiritFormIlluminate SpiritFormIlluminate() const noexcept { return GetAbility<abilities::KeeperOfTheLightSpiritFormIlluminate>(); }
    abilities::KeeperOfTheLightSpiritFormIlluminateEnd SpiritFormIlluminateEnd() const noexcept { return GetAbility<abilities::KeeperOfTheLightSpiritFormIlluminateEnd>(); }
    abilities::KeeperOfTheLightWillOWisp WillOWisp() const noexcept { return GetAbility<abilities::KeeperOfTheLightWillOWisp>(); }
};
static_assert(sizeof(KeeperOfTheLight) == sizeof(CHero) && __is_trivially_copyable(KeeperOfTheLight), "KeeperOfTheLight must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
