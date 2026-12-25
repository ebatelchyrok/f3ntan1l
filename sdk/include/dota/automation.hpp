#pragma once

// Queries a script composes itself. Nothing in this header submits an order.
// A hero script owns the key, the order of AbilityId / ItemId, and the cast.

#include "dota/data_host.hpp"
#include "dota/play.hpp"
#include "dota/prediction.hpp"

namespace dota::kit {

enum class UnitKind : uint8_t {
  None = 0,
  Heroes = 1u << 0,
  Creeps = 1u << 1,
  Ancients = 1u << 2,
  Illusions = 1u << 3,
  Neutrals = 1u << 4,
};

enum class TargetStyle : uint8_t {
  Locked = 0,
  Nearest,
  Cursor,
  LowestHp,
  FastestKill,
};

enum class MoveStyle : uint8_t { Away = 0, ToEnemy, ToCursor, Hold };

enum class SpawnAt : uint8_t { TowardEnemy = 0, Cursor, OnSelf };

struct SpellList {
  static constexpr uint8_t kCap = 12;
  Hash32 ids[kCap]{};
  uint8_t count = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr void Clear() noexcept { count = 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Empty() const noexcept { return count == 0; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Contains(Hash32 id) const noexcept {
    for (uint8_t i = 0; i < count; ++i) {
      if (ids[i] == id)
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
  constexpr bool Add(Hash32 id) noexcept {
    if (id == 0 || Contains(id) || count >= kCap)
      return false;
    ids[count++] = id;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename Id> constexpr bool Add(Id id) noexcept {
    return Add(static_cast<Hash32>(id));
  }
};

struct TargetQuery {
  TargetStyle style = TargetStyle::Nearest;
  Distance radius = Distance{800.0f};
  uint8_t kinds = static_cast<uint8_t>(UnitKind::Heroes);
  bool allow_magic_immune = false;
  bool allow_linken = true;
  bool allow_under_tower = false;
  bool allow_fog = false;
  Handle locked{};

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Allows(UnitKind kind) const noexcept {
    return (kinds & static_cast<uint8_t>(kind)) != 0;
  }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Accept(const CNPC &actor, const CNPC &unit, const TargetQuery &query,
                   UnitKind kind) noexcept {
  if (!actor || !unit || !unit.IsAlive() || unit.Id() == actor.Id())
    return false;
  if (!query.allow_fog && unit.IsDormant())
    return false;
  if (!actor.IsEnemy(unit))
    return false;
  if (unit.IsIllusion()) {
    if (!query.Allows(UnitKind::Illusions))
      return false;
  } else if (kind == UnitKind::Heroes) {
    if (!query.Allows(UnitKind::Heroes))
      return false;
  } else if (unit.IsNeutralCreep()) {
    if (!query.Allows(UnitKind::Neutrals) && !query.Allows(UnitKind::Creeps))
      return false;
  } else if (unit.IsAncient()) {
    if (!query.Allows(UnitKind::Ancients))
      return false;
  } else if (!query.Allows(UnitKind::Creeps)) {
    return false;
  }
  if (!query.allow_magic_immune && unit.IsMagicImmune())
    return false;
  if (!query.allow_linken && unit.IsLinkensProtected())
    return false;
  if (!query.allow_under_tower &&
      World::IsUnderEnemyTower(unit.Pos().ValueOr(Vector{}), actor))
    return false;
  if (!query.allow_fog &&
      !World::IsPointVisible(unit.Pos().ValueOr(Vector{}), actor.Team()))
    return false;
  return actor.DistanceTo(unit) <= query.radius;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Score(const CNPC &actor, const CNPC &unit, TargetStyle style) noexcept {
  switch (style) {
  case TargetStyle::Cursor: {
    WorldPos cursor = Input::CursorWorldPos();
    Vector at = unit.Pos().ValueOr(Vector{});
    float dx = cursor.x - at.x;
    float dy = cursor.y - at.y;
    return dx * dx + dy * dy;
  }
  case TargetStyle::LowestHp:
    return static_cast<float>(unit.Hp().ValueOr(0));
  case TargetStyle::FastestKill:
    return play::Fight(actor, unit).time_to_kill.seconds;
  case TargetStyle::Locked:
  case TargetStyle::Nearest:
    break;
  }
  return actor.DistanceTo(unit).units;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CNPC Pick(const CNPC &actor, TargetQuery &query) noexcept {
  if (!actor)
    return {};
  if (query.style == TargetStyle::Locked && query.locked.IsValid()) {
    CNPC held(query.locked);
    UnitKind kind = (held.IsCreep() || held.IsNeutralCreep()) ? UnitKind::Creeps
                                                              : UnitKind::Heroes;
    if (Accept(actor, held, query, kind))
      return held;
    query.locked = {};
  }
  CNPC best{};
  float best_score = 0.0f;
  bool have = false;
  auto consider = [&](const CNPC &unit, UnitKind kind) noexcept {
    if (!Accept(actor, unit, query, kind))
      return;
    float score = Score(actor, unit, query.style);
    if (!have || score < best_score) {
      best = unit;
      best_score = score;
      have = true;
    }
  };
  if (query.Allows(UnitKind::Heroes) || query.Allows(UnitKind::Illusions)) {
    auto heroes = ::dota::Entities::Heroes();
    heroes.EnemiesOf(actor).Alive();
    for (const CHero &hero : heroes)
      consider(hero, UnitKind::Heroes);
  }
  if (query.Allows(UnitKind::Creeps) || query.Allows(UnitKind::Neutrals) ||
      query.Allows(UnitKind::Ancients)) {
    auto creeps = ::dota::Entities::Creeps();
    creeps.EnemiesOf(actor).Alive();
    for (const CNPC &creep : creeps)
      consider(creep, UnitKind::Creeps);
  }
  if (have && query.style == TargetStyle::Locked)
    query.locked = best.Id();
  return best;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Listed(const SpellList &list, const CAbility &spell) noexcept {
  if (!spell || spell.IsPassive() || spell.IsHidden())
    return false;
  if (list.Contains(spell.NameHash()))
    return true;
  if (!list.Empty())
    return false;
  AbilityId id = static_cast<AbilityId>(spell.NameHash());
  return host_data::IsNuke(id) || host_data::IsDisable(id);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CAbility Owned(const CNPC &actor, Hash32 id) noexcept {
  CAbility spell = actor.GetAbilityById(id);
  if (spell)
    return spell;
  return actor.GetItemById(id, true);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CAbility FirstReady(const CNPC &actor, const CNPC &target,
                           const SpellList &list) noexcept {
  if (!actor || !target)
    return {};
  auto ready = [&](const CAbility &spell) noexcept -> CAbility {
    if (!Listed(list, spell) || !spell.JudgeOn(actor, target))
      return {};
    return spell;
  };
  if (!list.Empty()) {
    for (uint8_t i = 0; i < list.count; ++i) {
      CAbility spell = Owned(actor, list.ids[i]);
      if (spell && spell.JudgeOn(actor, target))
        return spell;
    }
    return {};
  }
  for (const CAbility &spell : actor.AbilitiesStream()) {
    if (CAbility found = ready(spell))
      return found;
  }
  return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector StandPoint(const CNPC &actor, const CNPC &enemy, MoveStyle style,
                         float keep) noexcept {
  Vector me = actor ? actor.Pos().ValueOr(Vector{}) : Vector{};
  switch (style) {
  case MoveStyle::ToEnemy:
    return enemy ? enemy.Pos().ValueOr(Vector{}) : me;
  case MoveStyle::ToCursor: {
    WorldPos cursor = Input::CursorWorldPos();
    return Vector{cursor.x, cursor.y, cursor.z};
  }
  case MoveStyle::Hold:
    return me;
  case MoveStyle::Away:
    break;
  }
  if (keep < 0.0f)
    keep = 0.0f;
  if (keep > 1.0f)
    keep = 1.0f;
  Vector them = enemy ? enemy.Pos().ValueOr(Vector{}) : me;
  Vector away = me - them;
  if (away.length_2d_sqr() < 1.0f)
    away = actor ? actor.Forward2D() : Vector{1.0f, 0.0f, 0.0f};
  away = away.Normalized();
  float reach = actor ? actor.AttackRange().units : 0.0f;
  return them + away * (reach * keep);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector SpawnPoint(const CNPC &caster, const CNPC &enemy, SpawnAt where) noexcept {
  switch (where) {
  case SpawnAt::Cursor: {
    WorldPos cursor = Input::CursorWorldPos();
    return Vector{cursor.x, cursor.y, cursor.z};
  }
  case SpawnAt::OnSelf:
    return caster ? caster.Pos().ValueOr(Vector{}) : Vector{};
  case SpawnAt::TowardEnemy:
    break;
  }
  if (!caster)
    return {};
  if (!enemy)
    return caster.PosInFront(Distance{200.0f});
  return enemy.PredictPos(Duration{0.3f}, true);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool BothInside(const CNPC &a, const CNPC &b, Vector point,
                       Distance radius) noexcept {
  return a && b && a.DistanceTo(point) <= radius && b.DistanceTo(point) <= radius;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CHero> AllyBelow(const CNPC &actor, float hp_pct) noexcept {
  auto heroes = ::dota::Entities::Heroes();
  heroes.AlliesOf(actor).Alive().NotDormant();
  for (const CHero &ally : heroes) {
    if (ally.Id() == actor.Id())
      continue;
    if (ally.HealthPct() <= hp_pct)
      return ally;
  }
  return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t EnemiesAround(const CNPC &actor, Distance radius) noexcept {
  auto heroes = ::dota::Entities::Heroes();
  heroes.EnemiesOf(actor).Alive().NotDormant().InRadiusOf(actor, radius);
  return static_cast<int32_t>(heroes.Size());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool ShotAt(const CNPC &actor) noexcept {
  return actor && !Projectiles::IncomingToStream(actor).Empty();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Saves(const CItem &item) noexcept {
  if (!item)
    return false;
  if (host_data::ItemSaveKinds(static_cast<ItemId>(item.NameHash())) != Enum::SaveKind::None)
    return true;
  return host_data::IsSave(static_cast<AbilityId>(item.NameHash()));
}

} // namespace dota::kit
