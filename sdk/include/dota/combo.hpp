#pragma once

// Greedy spell-combo planning over existing ABI data.
//
// Uses only already-exposed surfaces: CAbility::{JudgeOn, DealtTo,
// CastPoint, CastRange, ManaCost, IsReady, CastSmart / CastTarget /
// CastPosition / CastNoTarget}, CNPC::PredictPos, CHero::BestLinkensPopper. No
// new ABI. Hard cap of 8 steps, fixed-size stack array, no allocations.
//
// Opt-in сахар (SAM-63): разложим в low 1:1 — чтение полей через
// low::GetField, оценка теми же вербами, выдача через low::EmitOrder
// (см. dota/low.hpp). Core-методы ниже — обозримые обёртки без скрытого
// состояния: спуститься слоем ниже можно в той же строке логики.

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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<ComboPlan>
PlanCombo(CHero me, CNPC target, std::span<const CAbility> pool) noexcept {
  if (!me || !me.IsAlive() || !target || !target.IsAlive()) {
    return {};
  }
  ComboPlan plan{};
  float mana = me.Mana().ValueOr(0.0f);
  float t = 0.0f;

  for (const CAbility &spell : pool) {
    if (plan.n >= 8 || !spell) {
      continue;
    }
    const float cost = spell.ManaCost();
    if (cost > mana + 0.01f) {
      continue;
    }
    const CastReport ok = spell.JudgeOn(me, target);
    if (!ok) {
      continue;
    }
    // Zero-damage spells stay: disables (hex, silence) are combo steps too.
    const Damage dealt = spell.DealtTo(me, target).dealt;
    Vector aim = target.Pos().ValueOr(Vector{});
    if (spell.IsPointTarget() && !spell.IsUnitTarget()) {
      aim = target.PredictPos(spell.CastPoint(), true);
    }
    t += spell.CastPoint();
    plan.steps[plan.n++] = ComboStep{spell, target, aim, Duration{t}};
    plan.cost += Mana{cost};
    plan.total_dealt += dealt;
    mana -= cost;
  }
  if (plan.n == 0) {
    return {};
  }
  plan.total = Duration{t};
  const float pool_hp = static_cast<float>(target.Hp().ValueOr(0)) +
                        target.GetBarrier(Enum::DamageType::Magical) +
                        target.GetBarrier(Enum::DamageType::Physical);
  plan.kills = plan.total_dealt.value + 0.5f >= pool_hp;
  return plan;
}

// What: сколько заклинаний пула готово без учёта цели (§24.12).
// Low-level: CAbility::Ready (State() уже включает проверку маны),
// без новых вербов. Цель, дистанцию и суммарную ману пула считает
// PlanCombo через JudgeOn — ReadyCount лишь быстрая оценка.
// Cost: чтения состояния; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — чтения состояния; без аллокаций.
// Source: —
// Since: —
inline size_t ReadyCount(CHero me, std::span<const CAbility> pool) noexcept {
  if (!me || !me.IsAlive())
    return 0;
  size_t n = 0;
  for (const CAbility &spell : pool) {
    if (spell && spell.Ready())
      ++n;
  }
  return n;
}

// Issue every step of a plan built by PlanCombo. Pops Linken's first when a
// unit-target step is shielded and a popper is available; aborts (false) on
// the first step that is no longer castable.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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


// ---- tick-by-tick execution: Sequencer ----
// CommitCombo fires everything in one tick. Sequencer paces the same
// plan across ticks: at most one step per tick, each step re-validated
// and re-aimed at fire time, paced by cast point + settle delay.
// POD, HotState-compatible: keep as a member, never a temporary.
//   combo::Sequencer seq;
//   seq.Start(me, target, pool);          // plans once, arms
//   if (seq.Tick(me) != combo::SeqState::Idle) return;  // owns this tick

enum class SeqState : uint8_t { Idle = 0, Waiting = 1, Fired = 2, Done = 3, Aborted = 4 };

struct Sequencer {
  ComboPlan plan{};
  uint8_t next = 0;
  float ready_at = 0.0f;
  bool armed = false;

  static constexpr Duration kSettleDelay{0.1f};

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static float Now() noexcept {
    return (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
               ? detail::g_Api->GameRules_GetGameTime()
               : 0.0f;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Start(CHero me, CNPC target, std::span<const CAbility> pool) noexcept {
    Cancel();
    if (auto p = PlanCombo(me, target, pool); p.HasValue()) {
      plan = *p;
      next = 0;
      armed = true;
      ready_at = Now();
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  SeqState Tick(CHero me) noexcept {
    if (!armed) return SeqState::Idle;
    if (!me || !me.IsAlive()) { armed = false; return SeqState::Aborted; }
    const float now = Now();
    if (now < ready_at) return SeqState::Waiting;
    if (next >= plan.n) { armed = false; return SeqState::Done; }
    const ComboStep step = plan.steps[next];
    const CNPC tgt = step.target;
    if (!step.spell || !tgt || !tgt.IsAlive()) { armed = false; return SeqState::Aborted; }
    CastReport ok = step.spell.JudgeOn(me, tgt);
    if (!ok && ok.fail == CastFail::Linken) {
      if (!combat::TryPopLinkens(me, tgt)) { armed = false; return SeqState::Aborted; }
      ok = step.spell.JudgeOn(me, tgt);
    }
    if (!ok) { armed = false; return SeqState::Aborted; }
    constexpr auto kPrio = Enum::OrderPriority::ComboCast;
    if (step.spell.IsUnitTarget()) {
      step.spell.CastTarget(tgt, kPrio);
    } else if (step.spell.IsPointTarget()) {
      const Vector aim = tgt.PredictPos(step.spell.CastPoint(), true);
      step.spell.CastPosition(aim, kPrio);
    } else {
      step.spell.CastNoTarget(kPrio);
    }
    ready_at = now + step.spell.CastPoint() + kSettleDelay.seconds;
    ++next;
    if (next >= plan.n) { armed = false; return SeqState::Done; }
    return SeqState::Fired;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cancel() noexcept { armed = false; plan = ComboPlan{}; next = 0; ready_at = 0.0f; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Active() const noexcept { return armed; }
};
} // namespace dota::combo
