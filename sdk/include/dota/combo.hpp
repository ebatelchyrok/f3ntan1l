#pragma once

// Greedy spell-combo planning over existing ABI data.
//
// Uses only already-exposed surfaces: CAbility::{JudgeOn, DealtTo,
// GetCastPoint, GetCastRange, GetManaCost, IsReady, CastSmart / CastTarget /
// CastPosition / CastNoTarget}, CNPC::PredictPos, CHero::BestLinkensPopper. No
// new ABI. Hard cap of 8 steps, fixed-size stack array, no allocations.

#include "dota/combat.hpp"
#include "dota/entities.hpp"

#include <span>

namespace dota::combo {

struct ComboStep {
  CAbility spell{};
  CNPC target{};
  Vector aim{};
  Duration t_land{};

  constexpr bool operator==(const ComboStep &) const noexcept = default;
};

struct ComboPlan {
  ComboStep steps[8]{};
  uint8_t n = 0;
  Duration total{};
  Mana cost{};
  Damage total_dealt{};
  bool kills = false;

  constexpr bool operator==(const ComboPlan &) const noexcept = default;
};

// Greedy plan: walk `pool` in caller-priority order, keep every spell that is
// currently castable on `target` while the remaining mana budget lasts.
// t_land accumulates cast points (travel is folded into the aim prediction).
inline fn::Option<ComboPlan>
PlanCombo(CHero me, CNPC target, std::span<const CAbility> pool) noexcept {
  if (!me || !me.IsAlive() || !target || !target.IsAlive()) {
    return {};
  }
  ComboPlan plan{};
  float mana = me.GetMana();
  float t = 0.0f;

  for (const CAbility &spell : pool) {
    if (plan.n >= 8 || !spell) {
      continue;
    }
    const float cost = spell.GetManaCost();
    if (cost > mana + 0.01f) {
      continue;
    }
    const CastReport ok = spell.JudgeOn(me, target);
    if (!ok) {
      continue;
    }
    const Damage dealt = spell.DealtTo(me, target).dealt;
    if (!(dealt.value > 0.0f)) {
      continue;
    }
    Vector aim = target.GetAbsOrigin();
    if (spell.IsPointTarget() && !spell.IsUnitTarget()) {
      aim = target.PredictPos(spell.GetCastPoint(), true);
    }
    t += spell.GetCastPoint();
    plan.steps[plan.n++] = ComboStep{spell, target, aim, Duration{t}};
    plan.cost += Mana{cost};
    plan.total_dealt += dealt;
    mana -= cost;
  }
  if (plan.n == 0) {
    return {};
  }
  plan.total = Duration{t};
  const float pool_hp = static_cast<float>(target.GetHealth()) +
                        target.GetBarrier(Enum::DamageType::Magical) +
                        target.GetBarrier(Enum::DamageType::Physical);
  plan.kills = plan.total_dealt.value + 0.5f >= pool_hp;
  return plan;
}

// Issue every step of a plan built by PlanCombo. Pops Linken's first when a
// unit-target step is shielded and a popper is available; aborts (false) on
// the first step that is no longer castable.
inline bool CommitCombo(CHero me, const ComboPlan &plan) noexcept {
  if (!me || plan.n == 0 || plan.n > 8) {
    return false;
  }
  for (uint8_t i = 0; i < plan.n; ++i) {
    const ComboStep &step = plan.steps[i];
    const CNPC tgt = step.target;
    if (!step.spell || !tgt || !tgt.IsAlive()) {
      return false;
    }
    CastReport ok = step.spell.JudgeOn(me, tgt);
    if (!ok && ok.fail == CastFail::Linken) {
      if (!combat::TryPopLinkens(me, tgt)) {
        return false;
      }
      ok = step.spell.JudgeOn(me, tgt);
    }
    if (!ok) {
      return false;
    }
    constexpr auto kPrio = Enum::OrderPriority::ComboCast;
    if (step.spell.IsUnitTarget()) {
      step.spell.CastTarget(tgt, kPrio);
    } else if (step.spell.IsPointTarget()) {
      step.spell.CastPosition(step.aim, kPrio);
    } else {
      step.spell.CastNoTarget(kPrio);
    }
  }
  return true;
}

} // namespace dota::combo
