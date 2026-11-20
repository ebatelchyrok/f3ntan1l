#pragma once

#include "dota/generated/game_database.gen.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"

#include <cstdint>

namespace dota {

enum class CastFail : uint8_t {
  Ready = 0,
  NoAbility,
  Hidden,
  Passive,
  NotLearned,
  NeedTarget,
  Cooldown,
  NoMana,
  NoHealth,
  Silenced,
  Stunned,
  Muted,
  Invulnerable,
  MagicImmune,
  OutOfRange,
  Linken,
  Lotus,
  WaitingToSpawn,
  Channeling,
};

struct CastReport {
  CastFail fail = CastFail::NoAbility;

  constexpr bool Ok() const noexcept { return fail == CastFail::Ready; }
  constexpr explicit operator bool() const noexcept { return Ok(); }
  constexpr bool operator==(const CastReport &) const noexcept = default;
};

struct SpellShield {
  bool linken = false;
  bool lotus = false;
  bool mirror = false;
  bool counterspell = false;
  bool blade_mail = false;

  constexpr bool BlocksSingleTarget() const noexcept {
    return linken || lotus || mirror || counterspell;
  }
  constexpr bool operator==(const SpellShield &) const noexcept = default;
};

struct AttackClock {
  Duration base_attack_time{};
  Duration seconds_per_attack{};
  Duration point{};
  Duration turn{};
  Duration projectile{};
  Duration landing{};
  float projectile_speed = 0.0f;
  Damage min_damage{};
  Damage max_damage{};
  Damage true_min{};
  Damage true_max{};

  constexpr bool operator==(const AttackClock &) const noexcept = default;
};

struct DamagePacket {
  Damage raw{};
  Damage amplified{};
  Damage dealt{};
  float resist_multiplier = 1.0f;
  Enum::DamageType type = Enum::DamageType::Magical;

  constexpr bool operator==(const DamagePacket &) const noexcept = default;
};

struct HeroSheet {
  int32_t level = 0;
  int32_t xp = 0;
  int32_t ability_points = 0;
  db::HeroAttr primary = db::HeroAttr::Unknown;
  float strength_base = 0.0f;
  float agility_base = 0.0f;
  float intellect_base = 0.0f;
  float strength_total = 0.0f;
  float agility_total = 0.0f;
  float intellect_total = 0.0f;
  Duration respawn_remaining{};

  constexpr bool operator==(const HeroSheet &) const noexcept = default;
};

enum class HttpMethod : uint32_t { Get = 0, Post = 1 };

} // namespace dota
