#pragma once

// Decisions on top of the typed handles: who dies first, which spell to press,
// where a projectile should be aimed, and whether this tick breaks a shield.

#include "dota/combat.hpp"
#include "dota/data_host.hpp"
#include "dota/query.hpp"

#include <cmath>

namespace dota::play {

enum class LaneId : uint8_t { Unknown = 0, Mid, Top, Bot };

enum class DispelRank : uint8_t { None = 0, Basic, Strong };

enum class SpellRole : uint8_t { Damage = 0, Disable, Save, AnyReady };

enum class NextCast : uint8_t { Cannot = 0, Cast, BreakShield };

struct Engagement {
  bool in_range = false;
  int32_t hits_to_kill = 0;
  int32_t hits_to_die = 0;
  Duration time_to_range{};
  Duration time_to_kill{};
  Duration time_to_die{};
  Distance gap{};

  constexpr bool operator==(const Engagement &) const noexcept = default;
};

struct Arrival {
  Duration cast_point{};
  Duration travel{};
  Duration turn{};
  Duration total{};
  Vector aim{};

  constexpr bool operator==(const Arrival &) const noexcept = default;
};

struct CastStep {
  NextCast next = NextCast::Cannot;
  CastReport why{};
  CAbility issued{};

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool DidIssue() const noexcept { return next != NextCast::Cannot; }
  constexpr explicit operator bool() const noexcept { return DidIssue(); }
  constexpr bool operator==(const CastStep &) const noexcept = default;
};

inline constexpr float kMidCorridor = 1800.0f;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline LaneId LaneOf(Vector pos) noexcept {
  if (std::fabs(pos.x - pos.y) <= kMidCorridor)
    return LaneId::Mid;
  return pos.y > pos.x ? LaneId::Top : LaneId::Bot;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InCone(const CNPC &from, Vector point, AngleDeg half,
                   Distance range) noexcept {
  if (!from || range.units < 0.0f)
    return false;
  if (from.DistanceTo(point).units > range.units)
    return false;
  Vector origin = from.Pos().ValueOr(Vector{});
  if (origin.DistanceSqr2D(point) <= 1.0f)
    return true;
  AngleDeg toward{origin.AngleTo2D(point)};
  return std::fabs(from.Yaw().DeltaTo(toward).degrees) <= half.degrees;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InConeOf(const CNPC &from, const CEntity &target, AngleDeg half,
                     Distance range) noexcept {
  if (!target)
    return false;
  if (from.DistanceTo(target).units > range.units)
    return false;
  return from.IsFacing(target, half);
}

inline bool IsBehind(const CNPC &unit, Vector point,
                     AngleDeg rear = AngleDeg{70.0f}) noexcept {
  if (!unit)
    return false;
  Vector origin = unit.Pos().ValueOr(Vector{});
  if (origin.DistanceSqr2D(point) <= 1.0f)
    return false;
  AngleDeg to_point{origin.AngleTo2D(point)};
  float delta = std::fabs(unit.Yaw().DeltaTo(to_point).degrees);
  return delta >= (180.0f - rear.degrees);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector Lead(const CNPC &target, Duration travel) noexcept {
  if (!target)
    return {};
  return target.PredictPos(travel, true);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: kv SpecialKey::BasicDispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::Dispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::HardDispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::StrongDispel (scripts/npc/npc_abilities.txt + npc_items.txt)
// Since: —
inline DispelRank RankOf(const CAbility &spell) noexcept {
  if (!spell)
    return DispelRank::None;
  if (spell.Special(SpecialKey::StrongDispel) > 0.0f ||
      spell.Special(SpecialKey::HardDispel) > 0.0f)
    return DispelRank::Strong;
  if (spell.Special(SpecialKey::BasicDispel) > 0.0f ||
      spell.Special(SpecialKey::Dispel) > 0.0f)
    return DispelRank::Basic;
  return DispelRank::None;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Arrival When(const CAbility &spell, const CNPC &caster,
                    const CNPC &target) noexcept {
  Arrival arrival{};
  if (!spell || !caster || !target)
    return arrival;
  arrival.cast_point = Duration{spell.CastPoint()};
  arrival.turn = caster.TimeToFace(target.Pos().ValueOr(Vector{}));
  float speed = 0.0f;
  if (const auto *spec =
          host_data::FindAbility(static_cast<AbilityId>(spell.NameHash())))
    speed = spec->projectile_speed;
  if (speed > 1.0f) {
    arrival.travel = Duration{caster.DistanceTo(target).units / speed};
  }
  arrival.total = arrival.cast_point + arrival.travel + arrival.turn;
  arrival.aim = Lead(target, arrival.cast_point + arrival.travel);
  return arrival;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Engagement Fight(const CNPC &self, const CNPC &target) noexcept {
  Engagement fight{};
  if (!self || !target || !target.IsAlive())
    return fight;
  float range = self.AttackRange().units;
  float gap = self.DistanceTo(target).units - range;
  if (gap < 0.0f)
    gap = 0.0f;
  fight.gap = Distance{gap};
  fight.in_range = gap <= 1.0f;
  float move = self.MoveSpeed();
  if (move < 100.0f)
    move = 100.0f;
  fight.time_to_range = Duration{gap / move};

  Damage hit = self.TrueDamage(target, false);
  float per_hit = hit.value > 1.0f ? hit.value : 1.0f;
  float pool = static_cast<float>(target.Hp().ValueOr(0)) +
               target.GetBarrier(Enum::DamageType::Physical);
  int32_t hits = static_cast<int32_t>((pool + per_hit - 0.01f) / per_hit);
  if (hits < 1)
    hits = 1;
  fight.hits_to_kill = hits;
  Duration interval = self.SecondsPerAttack();
  fight.time_to_kill =
      fight.time_to_range + self.AttackPoint() + interval * static_cast<float>(hits - 1);

  Damage back = target.TrueDamage(self, false);
  float per_back = back.value > 1.0f ? back.value : 1.0f;
  float my_pool = static_cast<float>(self.Hp().ValueOr(0)) +
                  self.GetBarrier(Enum::DamageType::Physical);
  int32_t back_hits =
      static_cast<int32_t>((my_pool + per_back - 0.01f) / per_back);
  if (back_hits < 1)
    back_hits = 1;
  fight.hits_to_die = back_hits;
  fight.time_to_die = target.AttackPoint() +
                      target.SecondsPerAttack() * static_cast<float>(back_hits - 1);
  return fight;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool MatchesRole(const CAbility &spell, SpellRole role) noexcept {
  if (!spell || spell.IsPassive() || spell.IsHidden())
    return false;
  if (role == SpellRole::AnyReady)
    return true;
  const auto *spec = host_data::FindAbility(static_cast<AbilityId>(spell.NameHash()));
  if (!spec) {
    return role == SpellRole::Damage && spell.RawSpellDamage().value > 0.0f;
  }
  switch (role) {
  case SpellRole::Damage:
    return spec->is_nuke || spec->damage > 0.0f ||
           spell.RawSpellDamage().value > 0.0f;
  case SpellRole::Disable:
    return spec->is_stun_or_disable;
  case SpellRole::Save:
    return spec->is_heal || spec->is_shield || spec->is_mana_restore;
  case SpellRole::AnyReady:
    return true;
  }
  return false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CAbility> BestSpell(const CNPC &caster, const CNPC &target,
                                      SpellRole role) noexcept {
  if (!caster || !target)
    return {};
  CAbility best{};
  float best_score = -1.0f;
  auto consider = [&](const CAbility &spell) noexcept {
    if (!MatchesRole(spell, role))
      return;
    if (!spell.JudgeOn(caster, target))
      return;
    float score = spell.DealtTo(caster, target).dealt.value;
    if (role == SpellRole::Disable)
      score += 1000.0f;
    if (role == SpellRole::Save)
      score = spell.RawSpellDamage().value + 1.0f;
    if (score > best_score) {
      best_score = score;
      best = spell;
    }
  };
  for (const CAbility &spell : caster.AbilitiesStream())
    consider(spell);
  for (const CItem &item : caster.ItemsStream())
    consider(item);
  if (!best)
    return {};
  return best;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CastStep Commit(const CAbility &spell, const CNPC &caster,
                       const CNPC &target,
                       Enum::OrderPriority prio =
                           Enum::OrderPriority::ComboCast) noexcept {
  CastStep step{};
  if (!spell || !caster || !target) {
    step.why = CastReport{CastFail::NoAbility};
    return step;
  }
  step.why = spell.JudgeOn(caster, target);
  if (step.why.fail == CastFail::Linken) {
    CHero hero(caster.Id());
    if (auto popper = hero.BestLinkensPopper(target)) {
      popper->Cast(target, prio);
      step.next = NextCast::BreakShield;
      step.issued = *popper;
      return step;
    }
  }
  if (!step.why)
    return step;
  if (spell.IsPointTarget() && !spell.IsUnitTarget()) {
    Arrival arrival = When(spell, caster, target);
    spell.Cast(arrival.aim, prio);
  } else {
    spell.Cast(target, prio);
  }
  step.next = NextCast::Cast;
  step.issued = spell;
  return step;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: kv SpecialKey::BasicDispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::Dispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::HardDispel (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::StrongDispel (scripts/npc/npc_abilities.txt + npc_items.txt)
// Since: —
template <typename Spell>
inline DispelRank RankOf(const Spell &spell) noexcept
  requires requires { spell.RawAbility(); }
{
  return RankOf(spell.RawAbility());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Spell>
inline Arrival When(const Spell &spell, const CNPC &caster,
                    const CNPC &target) noexcept
  requires requires { spell.RawAbility(); }
{
  return When(spell.RawAbility(), caster, target);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Spell>
inline CastStep Commit(const Spell &spell, const CNPC &caster, const CNPC &target,
                       Enum::OrderPriority prio =
                           Enum::OrderPriority::ComboCast) noexcept
  requires requires { spell.RawAbility(); }
{
  return Commit(spell.RawAbility(), caster, target, prio);
}

} // namespace dota::play
