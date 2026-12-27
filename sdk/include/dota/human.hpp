#pragma once

// Human-friendly DX facade: thin, noexcept wrappers over already-exposed
// dota:: surfaces. No new ABI, no new tables, no heap, no std, no macros.
//
// What this file settles (dolphin top-10, validated):
//   1. Health canon: use Health()/MaxHealth()/HealthPct(), not GetHealth().
//      This header only forwards to the canon.
//   2. Explicit caster: CAbility::CanCast(target) hides GetOwnerNPC().
//      Use ReadyOrWhy(spell, caster, target) / CanCastOn(spell, caster,
//      target) with an explicit caster everywhere.
//   3. fn::Option canon: UnitStream::BestBy and Draw::WorldToScreen return
//      std::optional. Use BestByOption() / ScreenPosOf() which return
//      fn::Option and stay COFF-safe.
//   4. Distance canon: all ranges here take Distance, never float.
//   5. Team score fail-closed: human::Team::Score() falls back to summed KDA.
//      Use ExactScoreOf() which returns fn::Option<int32_t> and never fakes.
//   6. Linken in one place: use BreakShield(me, target) instead of copying
//      BestLinkensPopper / TryPopLinkens / Commit logic per script.
//   7. Orbwalker is stateful: keep it as a member (like script::Every) and
//      tick it via OrbwalkTick(walker, hero, target, kite).
//   8. Menu canon: Tune<T> (= UI::Var<T>) for hot-reload tunes,
//      Menu::Group for panels. Menu::Create is for tab scaffolding only.
//   9. Orders canon: Direct* (CNPC::Attack / MoveTo) for the combo hero,
//      Arbitrated* (orders::IssueTagged + UnitLeaseGuard) when several
//      scripts share units.
//  10. Draw canon: Render.* for world, Draw::Text for text, MiniMap::* only
//      for the minimap. WorldCircle / WorldLine / ScreenText below follow it.
//
// All functions are noexcept, fn::-only, caller-buffer friendly (Into writes
// into caller storage, Value returns a caller-owned object, no shared
// statics). Every wrapper checks handles and detail::g_Api via the callee.

#include "dota/cast_types.hpp"
#include "dota/combat.hpp"
#include "dota/engine_io.hpp"
#include "dota/match_objects.hpp"
#include "dota/menu_and_callbacks.hpp"
#include "dota/play.hpp"
#include "dota/generated/orders_issue.gen.hpp"
#include "dota/orders.hpp"
#include "dota/query.hpp"
#include "dota/services.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"

#include <cstddef>
#include <span>
#include <string_view>
#include <type_traits>

namespace dota::human {

// ---- 2. Explicit-caster cast readiness (no hidden GetOwnerNPC) ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename SpellT>
inline CastError ReadyOrWhy(const SpellT &spell, const CNPC &caster,
                            const CNPC &target) noexcept {
  if (!static_cast<bool>(spell) || !caster || !target)
    return CastError::InvalidTarget;
  if constexpr (requires { spell.RawAbility(); }) {
    return spell.RawAbility().CheckCast(caster, target);
  } else {
    return spell.CheckCast(caster, target);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename SpellT>
inline fn::Result<bool, CastError>
CanCastOn(const SpellT &spell, const CNPC &caster,
          const CNPC &target) noexcept {
  const CastError err = ReadyOrWhy(spell, caster, target);
  if (err == CastError::Ready)
    return fn::Ok(true);
  return fn::Err(err);
}

// ---- 3. fn::Option selection (no std::optional in scripts) ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, size_t Cap, typename ScoreFn>
inline fn::Option<T> BestByOption(const UnitStream<T, Cap> &stream,
                                  ScoreFn &&score) noexcept {
  if (stream.Empty())
    return {};
  size_t best_i = 0;
  auto best_s = score(stream[0]);
  for (size_t i = 1; i < stream.Size(); ++i) {
    auto s = score(stream[i]);
    if constexpr (std::is_floating_point_v<std::remove_cvref_t<decltype(s)>>) {
      if (!(s == s))
        continue;
    }
    if (s > best_s) {
      best_s = s;
      best_i = i;
    }
  }
  return stream[best_i];
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, size_t Cap, typename ScoreFn>
inline fn::Option<T> BestByOption(const ObjectStream<T, Cap> &stream,
                                  ScoreFn &&score) noexcept {
  auto collected = stream.Collect();
  if (collected.empty())
    return {};
  size_t best_i = 0;
  auto best_s = score(collected[0]);
  for (size_t i = 1; i < collected.size(); ++i) {
    auto s = score(collected[i]);
    if constexpr (std::is_floating_point_v<std::remove_cvref_t<decltype(s)>>) {
      if (!(s == s))
        continue;
    }
    if (s > best_s) {
      best_s = s;
      best_i = i;
    }
  }
  return collected[best_i];
}

// Lowest-HP killable creep for `attacker` (last-hit). Fail-closed: empty
// when nobody is one-shot-able right now.
inline fn::Option<CNPC> KillableBy(CNPC attacker,
                                   Damage safety = Damage{0.0f}) noexcept {
  if (!attacker || !attacker.IsAlive())
    return {};
  auto creeps = ::dota::Entities::LaneCreeps();
  creeps.EnemiesOf(attacker).Alive().CanBeAttacked();
  fn::Option<CNPC> best{};
  int32_t best_hp = 0;
  for (const CNPC &creep : creeps) {
    if (!creep || creep.IsDormant() || creep.IsInvulnerable() ||
        creep.IsAttackImmune())
      continue;
    if (!attacker.CanOneShotByAttack(creep, safety))
      continue;
    const int32_t hp = creep.Hp().ValueOr(0);
    if (!best || hp < best_hp) {
      best = creep;
      best_hp = hp;
    }
  }
  return best;
}

// Lowest-HP denyable ally for `attacker`. Fail-closed like KillableBy.
inline fn::Option<CNPC> DenyableBy(CNPC attacker,
                                   Damage safety = Damage{0.0f}) noexcept {
  if (!attacker || !attacker.IsAlive())
    return {};
  auto creeps = ::dota::Entities::LaneCreeps();
  creeps.AlliesOf(attacker).Alive().CanBeAttacked();
  fn::Option<CNPC> best{};
  int32_t best_hp = 0;
  for (const CNPC &creep : creeps) {
    if (!creep || creep.IsDormant())
      continue;
    if (!creep.IsDenyable())
      continue;
    if (!attacker.CanOneShotByAttack(creep, safety))
      continue;
    const int32_t hp = creep.Hp().ValueOr(0);
    if (!best || hp < best_hp) {
      best = creep;
      best_hp = hp;
    }
  }
  return best;
}

// ---- 4. Distance canon helpers ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InRangeOf(const CNPC &me, Vector pos, Distance range) noexcept {
  if (!me || range.units < 0.0f)
    return false;
  return me.IsInRange(pos, range);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InRangeOf(const CNPC &me, const CEntity &other,
                      Distance range) noexcept {
  if (!me || !other || range.units < 0.0f)
    return false;
  return me.IsInRange(other, range);
}

// ---- 5. Fail-closed team score (never sums KDA, never fakes 0) ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<int32_t>
ExactScoreOf(Enum::TeamNum team) noexcept {
  Teams::TeamStats st = Teams::Stats(team);
  if (!st.IsValid())
    return {};
  return st.ScoreValue();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<int32_t> ExactScoreOf(const Team &team) noexcept {
  if (!team.IsValid())
    return {};
  return ExactScoreOf(team.Id());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<int32_t>
ExactHeroKillsOf(Enum::TeamNum team) noexcept {
  Teams::TeamStats st = Teams::Stats(team);
  if (!st.IsValid())
    return {};
  return st.HeroKillsValue();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<int32_t>
ExactTowerKillsOf(Enum::TeamNum team) noexcept {
  Teams::TeamStats st = Teams::Stats(team);
  if (!st.IsValid())
    return {};
  return st.TowerKillsValue();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<int32_t>
ExactBarracksKillsOf(Enum::TeamNum team) noexcept {
  Teams::TeamStats st = Teams::Stats(team);
  if (!st.IsValid())
    return {};
  return st.BarracksKillsValue();
}

// ---- 6. Single Linken entry point ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline play::CastStep
BreakShield(CHero me, const CNPC &target,
            Enum::OrderPriority prio =
                Enum::OrderPriority::ComboCast) noexcept {
  play::CastStep step{};
  if (!me || !target || !target.IsAlive())
    return step;
  if (!target.HasLinkensProtected()) {
    step.why = CastReport{CastFail::Ready};
    step.next = play::NextCast::Cannot;
    return step;
  }
  auto popper = me.BestLinkensPopper(target);
  if (!popper) {
    step.why = CastReport{CastFail::Linken};
    step.next = play::NextCast::Cannot;
    return step;
  }
  popper->Cast(target, prio);
  step.next = play::NextCast::BreakShield;
  step.why = CastReport{CastFail::Ready};
  step.issued = CAbility(popper->Id());
  return step;
}

// ---- 7. Orbwalker canon: member state + explicit tick ----

using OrbwalkerState = combat::Orbwalker;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline combat::Orbwalker::Action
OrbwalkTick(OrbwalkerState &walker, CHero hero, CNPC target,
            WorldPos kite_pos) noexcept {
  return walker.Step(hero, target, kite_pos);
}

// ---- 8. Menu canon: Tune<T> for hot-reload tunes ----

template <typename T> using Tune = UI::Var<T>;

// ---- 9. Orders canon: direct for the combo hero, arbitrated shared ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DirectAttack(CNPC me, const CNPC &target,
                         Enum::OrderPriority prio =
                             Enum::OrderPriority::StandardCast) noexcept {
  if (!me || !target)
    return;
  me.AttackTarget(target, prio, false, false);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DirectMove(CNPC me, Vector pos,
                       Enum::OrderPriority prio =
                           Enum::OrderPriority::Move) noexcept {
  if (!me)
    return;
  me.MoveTo(pos, prio);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool ArbitratedAttack(CEntity issuer, CEntity target,
                             Hash32 tag = 0) noexcept {
  if (!issuer.IsValid() || !target.IsValid())
    return false;
  return orders::AttackTarget(issuer, target, orders::OrderOpts{.tag_hash = tag});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool ArbitratedMove(CEntity issuer, Vector pos,
                           Hash32 tag = 0) noexcept {
  if (!issuer.IsValid())
    return false;
  return orders::MoveToPosition(issuer, pos, orders::OrderOpts{.tag_hash = tag});
}

// ---- 10. Draw canon: Render world, Draw text, MiniMap minimap ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void WorldCircle(Vector center, Distance radius, Color col,
                        float thickness = 1.5f) noexcept {
  Render::Circle3D(Vec3{center.x, center.y, center.z}, radius, col, thickness);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void WorldLine(Vector a, Vector b, Color col,
                      float thickness = 1.5f) noexcept {
  Render::Line3D(Vec3{a.x, a.y, a.z}, Vec3{b.x, b.y, b.z}, col, thickness);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ScreenText(Vec2 pos, std::string_view text, Color col,
                       float size = 14.0f) noexcept {
  Draw::Text(pos, text, col, size);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<Vec2> ScreenPosOf(Vector world) noexcept {
  ScreenPoint sp = Render::WorldToScreen(world);
  if (!sp.visible)
    return {};
  return sp.pos;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void MinimapLine(Vector from, Vector to, Color col,
                        float thickness = 2.0f) noexcept {
  MiniMap::Line(from, to, col, thickness);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void MinimapDot(Vector at, Color col, float size = 6.0f) noexcept {
  MiniMap::DrawCircle(at, col, size);
}

// ---- Caller-buffer list core (Into) + caller-owned Value ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t HeroesInto(std::span<CHero> out) noexcept {
  return Heroes::GetAllInto(out);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UnitStream<CHero, 32> HeroesValue() noexcept {
  return Heroes::All();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t EnemiesInto(CNPC me, std::span<CNPC> out,
                          Distance radius) noexcept {
  if (!me || out.empty() || radius.units < 0.0f)
    return 0;
  auto all = ::dota::Entities::Creeps();
  all.EnemiesOf(me).Alive().CanBeAttacked().InRadiusOf(me, radius);
  size_t n = all.Size() < out.size() ? all.Size() : out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = all[i];
  return n;
}

} // namespace dota::human

// Канонический дом Humanizer (SAM-63 §4.3): перенесено из umbrella_parity.hpp.
// Server-side bounds & budget поверх Humanizer_* верб.
namespace dota {
namespace Humanizer {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsInServerCameraBounds(Vector pos) noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_IsInServerCameraBounds)
             ? detail::g_Api->Humanizer_IsInServerCameraBounds(pos)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector GetServerCameraPos() noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_GetServerCameraPos)
             ? detail::g_Api->Humanizer_GetServerCameraPos()
             : Vector{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector GetServerCursorPos() noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_GetServerCursorPos)
             ? detail::g_Api->Humanizer_GetServerCursorPos()
             : Vector{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsSafeTarget(CEntity ent) noexcept {
  return (ent.IsValid() && detail::g_Api &&
          detail::g_Api->Humanizer_IsSafeTarget)
             ? detail::g_Api->Humanizer_IsSafeTarget(ent.Id())
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsSafeToCastOrder() noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_IsSafeToCastOrder)
             ? detail::g_Api->Humanizer_IsSafeToCastOrder()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t OrdersCanBeCastedThisTick() noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_OrdersCanBeCastedThisTick)
             ? detail::g_Api->Humanizer_OrdersCanBeCastedThisTick()
             : 0;
}

} // namespace Humanizer
} // namespace dota
