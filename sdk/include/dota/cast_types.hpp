#pragma once

// SAM-136: only the HeroAttr enum is needed here (spec shard); the tables
// live in the host image.
#include "dota/generated/game_database_spec.gen.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"

#include "fn/error_traits.hpp"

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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Ok() const noexcept { return fail == CastFail::Ready; }
  constexpr explicit operator bool() const noexcept { return Ok(); }
  constexpr bool operator==(const CastReport &) const noexcept = default;
};

// Human-facing cast-readiness verdict: a stable subset of CastFail used by
// CAbility::CheckCast/CanCast. Mapping is total — every CastFail has an
// image here (see ToCastError).
enum class CastError : uint8_t {
  Ready = 0,
  NotLearned,
  NotReady,
  OnCooldown,
  NoMana,
  NoHealth,
  Silenced,
  Muted,
  Stunned,
  OutOfRange,
  InvalidTarget,
  Immune,
  Blocked,
  EmptyOption, // an empty fn::Option was awaited inside a Result<_, CastError> coroutine
  Internal,    // coroutine frame allocation failure and other SDK-internal failures
};

// What: human-readable text for the error value (static string, never null).
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — no allocations, no locks, constexpr.
// Source: —
// Since: —
constexpr const char *Describe(CastError e) noexcept {
  switch (e) {
  case CastError::Ready: return "ready";
  case CastError::NotLearned: return "ability not learned";
  case CastError::NotReady: return "ability not ready";
  case CastError::OnCooldown: return "on cooldown";
  case CastError::NoMana: return "not enough mana";
  case CastError::NoHealth: return "not enough health";
  case CastError::Silenced: return "caster silenced";
  case CastError::Muted: return "caster muted";
  case CastError::Stunned: return "caster stunned";
  case CastError::OutOfRange: return "target out of range";
  case CastError::InvalidTarget: return "invalid target";
  case CastError::Immune: return "target immune";
  case CastError::Blocked: return "blocked by the target";
  case CastError::EmptyOption: return "empty Option awaited";
  case CastError::Internal: return "internal SDK failure";
  }
  return "unknown CastError";
}

} // namespace dota

namespace fn {
template <> struct ErrorTraits<::dota::CastError> {
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr ::dota::CastError EmptyOption() noexcept { return ::dota::CastError::EmptyOption; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr ::dota::CastError OutOfMemory() noexcept { return ::dota::CastError::Internal; }
};
} // namespace fn

namespace dota {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr CastError ToCastError(CastFail fail) noexcept {
  switch (fail) {
  case CastFail::Ready:
    return CastError::Ready;
  case CastFail::NotLearned:
    return CastError::NotLearned;
  case CastFail::Cooldown:
    return CastError::OnCooldown;
  case CastFail::NoMana:
    return CastError::NoMana;
  case CastFail::NoHealth:
    return CastError::NoHealth;
  case CastFail::Silenced:
    return CastError::Silenced;
  case CastFail::Muted:
    return CastError::Muted;
  case CastFail::Stunned:
    return CastError::Stunned;
  case CastFail::OutOfRange:
    return CastError::OutOfRange;
  case CastFail::NeedTarget:
  case CastFail::WaitingToSpawn:
    return CastError::InvalidTarget;
  case CastFail::Invulnerable:
  case CastFail::MagicImmune:
    return CastError::Immune;
  case CastFail::Linken:
  case CastFail::Lotus:
    return CastError::Blocked;
  case CastFail::NoAbility:
  case CastFail::Hidden:
  case CastFail::Passive:
  case CastFail::Channeling:
  default:
    return CastError::NotReady;
  }
};

// One-call ability verdict (plan_v3 A-06): single snapshot of why a spell
// cannot go off right now. Target-free (unlike CastFail): Linken, range and
// immunity need a target and are not represented here.
enum class AbilityState : uint8_t {
  Ready = 0,
  Cooldown,
  NoMana,
  NoCharges,
  Silenced,
  Muted,
  Hexed,
  Stunned,
  Channeling,
  NotLearned,
  Hidden,
  Broken,
  NoHealth,
};

// What: human-readable text for the verdict value (static string, never null).
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — no allocations, no locks, constexpr.
// Source: —
// Since: —
constexpr const char *Describe(AbilityState s) noexcept {
  switch (s) {
  case AbilityState::Ready: return "ready";
  case AbilityState::Cooldown: return "on cooldown";
  case AbilityState::NoMana: return "not enough mana";
  case AbilityState::NoCharges: return "no charges";
  case AbilityState::Silenced: return "caster silenced";
  case AbilityState::Muted: return "caster muted";
  case AbilityState::Hexed: return "caster hexed";
  case AbilityState::Stunned: return "caster stunned";
  case AbilityState::Channeling: return "caster channeling";
  case AbilityState::NotLearned: return "ability not learned";
  case AbilityState::Hidden: return "ability hidden";
  case AbilityState::Broken: return "ability unavailable";
  case AbilityState::NoHealth: return "not enough health";
  }
  return "unknown AbilityState";
}

struct SpellShield {
  bool linken = false;
  bool lotus = false;
  bool mirror = false;
  bool counterspell = false;
  bool blade_mail = false;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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
