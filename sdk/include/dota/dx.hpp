#pragma once

// dota::dx — opt-in сахар поверх core/low (SAM-63, Russian-first DX).
//
// Goal: write Dota 2 scripts without knowing Source 2 reverse engineering.
// Каждая однострочная операция разложима в low 1:1 (low::GetField /
// low::EmitOrder, см. dota/low.hpp): сахар — никогда не единственный путь.
//
// This header is part of the typed API alongside core and low — not a
// "beginner track". Everything here composes the same strict dota::/fn::
// core (Handle value types, ItemId/AbilityId/BuffId, Option/Result) into
// one-liners with float-friendly overloads. No strings, no std, no
// exceptions, no macros, no new ABI functions: header-only inline + noexcept
// over the existing CoreApiTable. Low (dota/low.hpp: Hash32/schema fields,
// raw verbs) stays first-class: every dx one-liner decomposes into it.
//
//   #include <dota/script.hpp>   // dx comes with it via omni
//   using namespace dota;
//   using namespace dota::literals;
//
//   void OnUpdate() {
//     if (!dx::InGame()) return;
//     CHero me = dx::MyHero();
//     if (!dx::Ready(me)) return;
//     if (dx::TryLastHit(me)) return;
//     for (CHero e : dx::Enemies(me, 900.0f).Alive().NotDormant())
//       if (dx::TryNuke(me, e)) return;
//   }

#include "dota/core_entities.hpp"
#include "dota/engine_io.hpp"
#include "dota/entities.hpp"
#include "dota/farm.hpp"
#include "dota/map_data.hpp"
#include "dota/match_objects.hpp"
#include "dota/menu_and_callbacks.hpp"
#include "dota/player_economy.hpp"
#include "dota/q.hpp"
#include "dota/query.hpp"

namespace dota::dx {

// ---------- presence ----------

// Local hero, short alias for Heroes::GetLocal() / script::Me().
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CHero MyHero() noexcept { return ::dota::Heroes::GetLocal(); }

// Typed local hero: dx::LocalAs<heroes::Tinker>() -> Option<Tinker>.
// Empty when you are not on that hero (e.g. picked AM, asked Tinker).
// Native style: if (auto t = dx::LocalAs<heroes::Tinker>()) t->Laser()...
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename HeroT> inline fn::Option<HeroT> LocalAs() noexcept {
  CHero me = MyHero();
  if (!me)
    return {};
  return me.As<HeroT>();
}

// True inside a real match (not menu / picking). Wraps script rule.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InGame() noexcept { return Engine::IsInGame(); }

// Alive + valid + can act. The single gate most ticks need.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Ready(const CNPC &me) noexcept {
  return static_cast<bool>(me) && me.IsAlive() && me.CanAct();
}

// ---------- readings (no Schema in hands) ----------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int Hp(const CEntity &u) noexcept { return u.Hp().ValueOr(0); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int MaxHp(const CEntity &u) noexcept { return u.MaxHp().ValueOr(0); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float HpPct(const CEntity &u) noexcept { return u.HealthPct(); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Mp(const CNPC &u) noexcept { return u.Mana().ValueOr(0.0f); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float MaxMp(const CNPC &u) noexcept { return u.MaxMana().ValueOr(0.0f); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float MpPct(const CNPC &u) noexcept { return u.ManaPct(); }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Dist2D(const CEntity &a, const CEntity &b) noexcept {
  return a.Pos().ValueOr(Vector{}).Dist2D(b.Pos().ValueOr(Vector{}));
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Dist2D(const CEntity &a, Vector b) noexcept {
  return a.Pos().ValueOr(Vector{}).Dist2D(b);
}

// Float-friendly range check: dx::InRange(me, target, 1200.0f).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InRange(const CEntity &a, const CEntity &b,
                    float radius_units) noexcept {
  if (!a || !b || radius_units < 0.0f)
    return false;
  return Dist2D(a, b) <= radius_units;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InRange(const CEntity &a, const CEntity &b, Distance r) noexcept {
  return InRange(a, b, r.units);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InRange(const CEntity &a, Vector pos, float radius_units) noexcept {
  if (!a || radius_units < 0.0f)
    return false;
  return a.Pos().ValueOr(Vector{}).Dist2D(pos) <= radius_units;
}

// ---------- world one-liners ----------

// Enemies of me within radius. Float overload keeps 1200 == 1200_u.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UnitStream<CHero, 32> Enemies(const CEntity &me,
                                     float radius_units = 1200.0f) noexcept {
  UnitStream<CHero, 32> s = ::dota::Entities::Heroes();
  s.EnemiesOf(me).Alive().NotDormant().ExcludeIllusions();
  if (radius_units >= 0.0f && me)
    s.InRadius(me.Pos().ValueOr(Vector{}), radius_units);
  return s;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UnitStream<CHero, 32> Enemies(const CEntity &me, Distance r) noexcept {
  return Enemies(me, r.units);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UnitStream<CHero, 32> Allies(const CEntity &me,
                                    float radius_units = 1200.0f) noexcept {
  UnitStream<CHero, 32> s = ::dota::Entities::Heroes();
  s.AlliesOf(me).Alive().NotDormant();
  if (radius_units >= 0.0f && me)
    s.InRadius(me.Pos().ValueOr(Vector{}), radius_units);
  return s;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t EnemiesNear(const CEntity &me,
                          float radius_units = 1200.0f) noexcept {
  if (!me)
    return 0;
  return World::EnemyHeroesNearCount(me.Pos().ValueOr(Vector{}), me,
                                     Distance{radius_units});
}

// Arbitrary-predicate find (Lua FindUnitsInRadius equivalent, typed):
// same fixed filters as Enemies/Allies, then one extra Where(pred).
// pred must be noexcept and take (const CHero &) -> bool.
// Note: like Enemies/Allies, a negative radius means unbounded (inherited
// behavior; UnitStream::InRadius alone would empty on negative).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Pred>
inline UnitStream<CHero, 32> EnemiesIf(const CEntity &me, float radius_units,
                                       Pred &&pred) noexcept {
  UnitStream<CHero, 32> s = Enemies(me, radius_units);
  s.Where(static_cast<Pred &&>(pred));
  return s;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Pred>
inline UnitStream<CHero, 32> EnemiesIf(const CEntity &me, Distance r,
                                       Pred &&pred) noexcept {
  return EnemiesIf(me, r.units, static_cast<Pred &&>(pred));
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Pred>
inline UnitStream<CHero, 32> AlliesIf(const CEntity &me, float radius_units,
                                      Pred &&pred) noexcept {
  UnitStream<CHero, 32> s = Allies(me, radius_units);
  s.Where(static_cast<Pred &&>(pred));
  return s;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Pred>
inline UnitStream<CHero, 32> AlliesIf(const CEntity &me, Distance r,
                                      Pred &&pred) noexcept {
  return AlliesIf(me, r.units, static_cast<Pred &&>(pred));
}

// Best creep to last-hit right now (tower-aware inside farm::).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CNPC> BestLastHit(const CNPC &me) noexcept {
  if (auto plan = farm::BestLastHit(me); plan.HasValue())
    return plan->creep;
  return {};
}

// ---------- orders without OrderPriority ----------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryAttack(const CNPC &me, const CNPC &target,
                      bool queue = false) noexcept {
  if (!Ready(me) || !target || !target.IsAlive())
    return false;
  if (!me.CanAttack())
    return false;
  me.Attack(target, queue);
  return true;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryMoveTo(const CNPC &me, Vector pos, bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  me.MoveTo(pos, queue);
  return true;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryHold(const CNPC &me, bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  me.HoldPosition(queue);
  return true;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryStop(const CNPC &me, bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  me.Stop(queue);
  return true;
}

// Attack the best last-hit creep once. Returns false when nothing to hit.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryLastHit(const CNPC &me, bool queue = false) noexcept {
  if (!Ready(me) || !me.CanAttack())
    return false;
  if (auto creep = BestLastHit(me); creep.HasValue())
    return TryAttack(me, *creep, queue);
  return false;
}

// ---------- casts without Result/Option in hands ----------

// Supports both typed spells (CanCastOn/CastOn) and generic CAbility/CItem
// (CanCast/Cast). Queue flag kept last so one-liners stay readable.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class Spell, class Target>
inline bool TryCastOn(const Spell &spell, const Target &target,
                      bool queue = false) noexcept {
  if (!static_cast<bool>(spell))
    return false;
  if constexpr (requires { spell.CanCastOn(target); }) {
    if (!spell.CanCastOn(target))
      return false;
    if constexpr (requires { spell.CastOn(target, queue); })
      spell.CastOn(target, queue);
    else
      spell.CastOn(target);
    return true;
  } else {
    auto ok = spell.CanCast(target);
    bool ready = false;
    if constexpr (requires { ok.HasValue(); }) {
      ready = ok.HasValue() && static_cast<bool>(*ok);
    } else {
      ready = static_cast<bool>(ok);
    }
    if (!ready)
      return false;
    spell.Cast(target, queue);
    return true;
  }
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class Spell>
inline bool TryCastAt(const Spell &spell, WorldPos pos,
                      bool queue = false) noexcept {
  if (!static_cast<bool>(spell))
    return false;
  if constexpr (requires { spell.CanCastAt(pos); }) {
    if (!spell.CanCastAt(pos))
      return false;
    if constexpr (requires { spell.CastAt(pos, queue); })
      spell.CastAt(pos, queue);
    else
      spell.CastAt(pos);
    return true;
  } else {
    if (!spell.Ready())
      return false;
    spell.Cast(Vector{pos.x, pos.y, pos.z}, queue);
    return true;
  }
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class Spell>
inline bool TryCastNoTarget(const Spell &spell, bool queue = false) noexcept {
  if (!static_cast<bool>(spell))
    return false;
  if constexpr (requires { spell.CanTrigger(); }) {
    if (!spell.CanTrigger())
      return false;
    spell.Trigger(queue);
    return true;
  } else {
    if (!spell.Ready())
      return false;
    spell.Cast(queue);
    return true;
  }
}

// By ID for newcomers who know Blink/Laser by name, not by class:
//   dx::TryCastOn(me, AbilityId::TinkerLaser, target)
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryCastOn(const CNPC &me, AbilityId id, const CNPC &target,
                      bool queue = false) noexcept {
  if (!Ready(me) || !target)
    return false;
  CAbility ab = me.GetAbilityById(static_cast<Hash32>(id));
  if (!ab)
    return false;
  return TryCastOn(ab, target, queue);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryCastAt(const CNPC &me, AbilityId id, Vector pos,
                      bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  CAbility ab = me.GetAbilityById(static_cast<Hash32>(id));
  if (!ab || !ab.Ready() || !ab.IsCastable(me.Mana().ValueOr(0.0f)))
    return false;
  ab.Cast(pos, queue);
  return true;
}
// The most common newcomer combo step: first ready nuke on target.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryNuke(const CNPC &me, const CNPC &target,
                    bool queue = false) noexcept {
  if (!Ready(me) || !target || !target.IsAlive())
    return false;
  if (auto nuke = me.FindAbility(
          [](const CAbility &a) noexcept { return a.Ready(); });
      nuke.HasValue())
    return TryCastOn(*nuke, target, queue);
  return false;
}

// No-target cast by ID (Mek, Greaves, Blade Mail): resolves the spell/item
// from generated FNV-1a IDs only — no strings, patch-resilient.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryCastNoTarget(const CNPC &me, AbilityId id,
                            bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  CAbility ab = me.GetAbilityById(static_cast<Hash32>(id));
  if (!ab)
    return false;
  return TryCastNoTarget(ab, queue);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryItemNoTarget(const CNPC &me, ItemId id,
                            bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  CItem it = me.GetItemById(static_cast<Hash32>(id), true);
  if (!it)
    return false;
  return TryCastNoTarget(it, queue);
}
// ---------- items without slots ----------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class Item, class Target>
inline bool TryItemOn(const Item &item, const Target &target,
                      bool queue = false) noexcept {
  return TryCastOn(item, target, queue);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryItemOn(const CNPC &me, ItemId id, const CNPC &target,
                      bool queue = false) noexcept {
  if (!Ready(me) || !target)
    return false;
  CItem it = me.GetItemById(static_cast<Hash32>(id), true);
  if (!it)
    return false;
  return TryCastOn(it, target, queue);
}

// ---------- shop / chat / ping ----------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryBuy(ItemId id) noexcept {
  CHero me = MyHero();
  if (!me)
    return false;
  if (!Shop::CanPurchase(id, me))
    return false;
  return Shop::Purchase(id, me);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Say(std::string_view text) noexcept {
  Chat::Say(Enum::ChatChannel::All, text);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Say(Enum::ChatChannel channel, std::string_view text) noexcept {
  Chat::Say(channel, text);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Ping(Vector pos) noexcept {
  MiniMap::Ping(pos, Enum::PingType::Normal);
}

// ---------- entities: level, items, states, surroundings ----------

// Item in any slot by ID (no templates needed):
//   if (auto hex = dx::Item(me, ItemId::Sheepstick)) dx::TryCastOn(*hex,
//   target);
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CItem Item(const CNPC &me, ItemId id,
                  bool include_backpack = false) noexcept {
  if (!me)
    return {};
  return me.GetItemById(static_cast<Hash32>(id), !include_backpack);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasItem(const CNPC &me, ItemId id,
                    bool include_backpack = false) noexcept {
  if (!me)
    return false;
  return me.HasItemById(static_cast<Hash32>(id), !include_backpack);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int Level(const CHero &me) noexcept {
  if (!me)
    return 0;
  return me.GetCurrentLevel();
}
// Hard-disable check (stun/hex/silence) + full fight readiness.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Disabled(const CNPC &me) noexcept {
  if (!me)
    return true;
  return me.IsDisabled();
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CanFight(const CNPC &me) noexcept {
  if (!Ready(me) || me.IsDisabled())
    return false;
  return me.CanCastSpells() || me.CanAttack();
}
// Nearest living enemy hero in radius (0 == none found).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CHero> NearestEnemy(const CEntity &me,
                                      float radius_units = 1200.0f) noexcept {
  auto list = Enemies(me, radius_units);
  fn::Option<CHero> best{};
  float best_d = radius_units;
  for (CHero e : list) {
    const float d = Dist2D(me, e);
    if (!best.HasValue() || d < best_d) {
      best = e;
      best_d = d;
    }
  }
  return best;
}
// Nearest rune to a position (bounty/water/wisdom — whatever is up).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CRune> NearestRune(Vector pos) noexcept {
  auto runes = ::dota::q::RuneValues();
  fn::Option<CRune> best{};
  float best_d = 1e9f;
  for (const CRune &r : runes) {
    if (!r)
      continue;
    const float d = pos.Dist2D(r.Pos());
    if (!best.HasValue() || d < best_d) {
      best = r;
      best_d = d;
    }
  }
  return best;
}
// Sell / drop without slot juggling.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TrySellItem(const CNPC &me, ItemId id) noexcept {
  CItem it = Item(me, id, true);
  if (!it || !it.IsSellable())
    return false;
  it.Sell();
  return true;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryDropItem(const CNPC &me, ItemId id, Vector at) noexcept {
  CItem it = Item(me, id, true);
  if (!it)
    return false;
  it.DropAt(WorldPos{at.x, at.y, at.z});
  return true;
}
// ---------- predict + geometry (no more hand-rolled Delay/Math) ----------

// Where the target will be when the cast lands: now + cast point + extra.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 LeadTarget(const CNPC &target, float delay_sec,
                       float extra_sec = 0.0f) noexcept {
  if (!target)
    return {};
  const float ahead = delay_sec > 0.0f ? delay_sec + extra_sec : extra_sec;
  return target.PredictPos(Duration{ahead}, true);
}
// Aim a spell with its own cast point already accounted for.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 AimWithCastPoint(const CAbility &spell, const CNPC &target,
                             float extra_sec = 0.12f) noexcept {
  if (!spell || !target)
    return target ? Vec3{target.Pos().ValueOr(Vector{})} : Vec3{};
  return LeadTarget(target, spell.CastPoint(), extra_sec);
}
// Closest point on segment AB to P (2D). For hook/dodge geometry.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 ClosestPointOnSegment(Vector a, Vector b, Vector p) noexcept {
  const float dx = b.x - a.x;
  const float dy = b.y - a.y;
  const float len2 = dx * dx + dy * dy;
  float t = 0.0f;
  if (len2 > 1e-6f) {
    t = ((p.x - a.x) * dx + (p.y - a.y) * dy) / len2;
    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
  }
  return Vec3{a.x + dx * t, a.y + dy * t, a.z};
}
// Pull a far point back into cast range (dodge/clamp pattern).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 ClampToRange(Vector from, Vector to, float max_range) noexcept {
  if (!(max_range > 0.0f))
    return Vec3{from.x, from.y, from.z};
  const float d = from.Dist2D(to);
  if (d <= max_range || d < 1e-3f)
    return Vec3{to.x, to.y, to.z};
  const float k = max_range / d;
  return Vec3{from.x + (to.x - from.x) * k, from.y + (to.y - from.y) * k, to.z};
}

// ---------- order flood gate (Umbrella pain #6, solved once) ----------

// Drop duplicate move orders: same intent within min_dist/min_dt is skipped.
// Keep one per script (member), never global — HotState-compatible POD.
struct OrderGate {
  Vec3 last_pos{};
  float last_t = -1e9f;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Gate(Vector pos, float min_dist = 10.0f, float min_dt = 0.1f) noexcept {
    const float now = detail::g_Api && detail::g_Api->GameRules_GetGameTime
                          ? detail::g_Api->GameRules_GetGameTime()
                          : 0.0f;
    const float dx = pos.x - last_pos.x;
    const float dy = pos.y - last_pos.y;
    if ((dx * dx + dy * dy) < min_dist * min_dist && (now - last_t) < min_dt)
      return false;
    last_pos = Vec3{pos.x, pos.y, pos.z};
    last_t = now;
    return true;
  }
};
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryMoveToGated(const CNPC &me, OrderGate &gate, Vector pos,
                           bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  if (!gate.Gate(pos))
    return false;
  return TryMoveTo(me, pos, queue);
}

// Quick-buy the preset list + send the courier, no shop micro.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryQuickBuy() noexcept { return Shop::PurchaseQuickBuy(); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryCourierDeliver(bool queue = false) noexcept {
  auto couriers = ::dota::Entities::Couriers();
  for (CCourier c : couriers) {
    if (!c || !c.IsAlive())
      continue;
    c.DeliverItems(queue);
    return true;
  }
  return false;
}

// ---------- wards & runes: static spots + live ground ----------

// Any item cast at a point (wards, mines, traps). Mirrors TryItemOn.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Item>
inline bool TryItemAt(const Item &item, WorldPos pos,
                      bool queue = false) noexcept {
  return TryCastAt(item, pos, queue);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryItemAt(const CNPC &me, ItemId id, Vector pos,
                      bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  CItem it = me.GetItemById(static_cast<Hash32>(id), true);
  if (!it)
    return false;
  return TryCastAt(it, WorldPos{pos.x, pos.y, pos.z}, queue);
}

// Placeable ward spot near a point: static VPK spot + live GroundZ
// (ward_locations.txt carries x/y only, so z resolves at use time).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 WardSpotToPlace(Vector around) noexcept {
  Vec3 p{around.x, around.y, around.z};
  if (const auto *s = World::NearestWardSpot(p)) {
    Vec3 spot = s->pos;
    spot.z = World::GroundZ(spot);
    return spot;
  }
  p.z = World::GroundZ(p);
  return p;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasWard(const CNPC &me, bool sentry = false) noexcept {
  if (!me)
    return false;
  if (sentry)
    return HasItem(me, ItemId::WardSentry, true);
  return HasItem(me, ItemId::WardObserver, true) ||
         HasItem(me, ItemId::WardDispenser, true);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryWard(const CNPC &me, Vector at, bool sentry = false,
                    bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  const Vector p = WardSpotToPlace(at);
  if (!sentry) {
    if (HasItem(me, ItemId::WardObserver, true))
      return TryItemAt(me, ItemId::WardObserver, p, queue);
    if (HasItem(me, ItemId::WardDispenser, true))
      return TryItemAt(me, ItemId::WardDispenser, p, queue);
    return false;
  }
  if (HasItem(me, ItemId::WardSentry, true))
    return TryItemAt(me, ItemId::WardSentry, p, queue);
  return false;
}
// Seconds until the next rune is up (0 = visible now, <0 = unknown).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float SecondsToRune() noexcept {
  if (auto t = human::Match::NextRune(); t.HasValue())
    return t->in.seconds;
  return -1.0f;
}

// ---------- bilingual labels: ru/en picked from the client language ----------
//   auto label = dx::Tr("Farm enabled", "placeholder");
// Labels resolve at call time; re-query after a language change.
// Engine codes look like "russian"/"english" (or "ru"/"en" in tests).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsRussian() noexcept {
  const std::string_view lang = Localize::Language();
  if (lang.size() >= 2u) {
    const unsigned a = static_cast<unsigned char>(lang[0]) | 0x20u;
    const unsigned b = static_cast<unsigned char>(lang[1]) | 0x20u;
    if (a == 114u && b == 117u)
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
inline std::string_view Tr(std::string_view ru, std::string_view en) noexcept {
  return IsRussian() ? ru : en;
}
// Buyback without reaching into human::/Players.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CanBuyback() noexcept { return Players::Local().CanBuyback(); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryBuyback() noexcept {
  if (!CanBuyback())
    return false;
  Players::Local().Buyback();
  return true;
}

// ---------- menu in two lines ----------

//   dx::Toggle toggle{"farm/enabled", true};
//   dx::Slider radius{"farm/radius", 900.0f, 100.0f, 1200.0f};
using Toggle = UI::Var<bool>;
using Slider = UI::Var<float>;
using Key = UI::KeyBind;

} // namespace dota::dx
