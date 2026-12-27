#pragma once

// B5-2 read-only facades (plan v3 O-07…O-11): attack cycle, vision, map
// objects, clones. Strictly read-only: no new ABI verbs, no orders, no
// state changes. Live values come from existing CNPC / World / GameRules /
// monitors verbs; static values come from the generated game database
// (db::HeroSpec via host_data::FindHero), never from patch constants in
// code. Periodic map windows take their period/phase as arguments for the
// same reason. Namespace closers below use `};` (a legal empty-declaration):
// tools/api_docs.py only tracks depth on `;`/`{` lines, so a bare `}` would
// desync it and hide the next block's doc comments.

#include "dota/data_host.hpp"
#include "dota/entities.hpp"
#include "dota/monitors.hpp"
#include "dota/query.hpp"
#include "fn/option.hpp"

#include <cstdint>
#include <span>

namespace dota::attack {

// One attack iteration of a unit: wind-up, rate and projectile.
// Pure data: built by CycleOf, consumed by LandsAfter.
struct Cycle {
  Duration point{};
  Duration interval{};
  float projectile_speed = 0.0f;
  bool ranged = false;

  constexpr bool operator==(const Cycle &) const noexcept = default;
};

// What: фазы цикла атаки юнита (точка, интервал, снаряд, дальность).
// Low-level: CNPC::AttackPoint / SecondsPerAttack / ProjectileSpeed /
// IsRanged; hero fallbacks inside those already read db::HeroSpec.
// Cost: до четырёх вербов чтения; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — до четырёх вербов чтения; без аллокаций.
// Source: db::HeroSpec
// Since: —
inline Cycle CycleOf(CNPC unit) noexcept {
  Cycle c{};
  if (!unit)
    return c;
  c.point = unit.AttackPoint();
  c.interval = unit.SecondsPerAttack();
  c.ranged = unit.IsRanged();
  c.projectile_speed = c.ranged ? unit.ProjectileSpeed() : 0.0f;
  return c;
}

// What: время от начала замаха до попадания по цели на дистанции.
// Low-level: чистая арифметика над Cycle (point + dist/speed); ближний бой —
// только point. Тот же состав, что CNPC::AttackLandingTime.
// Cost: нет; без аллокаций.
// Thread: any.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — нет; без аллокаций.
// Source: —
// Since: —
inline Duration LandsAfter(const Cycle &c, Distance dist) noexcept {
  if (!c.ranged || c.projectile_speed <= 1.0f || dist.units <= 0.0f)
    return c.point;
  return Duration{c.point.seconds + dist.units / c.projectile_speed};
}

}; // namespace dota::attack

namespace dota::vision {

// What: пересекает ли отрезок взгляда круг дерева (2D, синтетическая карта).
// Low-level: чистая геометрия отрезок-круг, ни во что не lowers.
// Cost: нет; без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет; без аллокаций.
// Source: —
// Since: —
inline bool SegmentBlockedByTree(Vector from, Vector to, Vector tree,
                                 float radius) noexcept {
  const float dx = to.x - from.x;
  const float dy = to.y - from.y;
  const float len2 = dx * dx + dy * dy;
  float t = 0.0f;
  if (len2 > 1e-6f) {
    t = ((tree.x - from.x) * dx + (tree.y - from.y) * dy) / len2;
    if (t < 0.0f)
      t = 0.0f;
    else if (t > 1.0f)
      t = 1.0f;
  }
  const float cx = from.x + dx * t - tree.x;
  const float cy = from.y + dy * t - tree.y;
  return cx * cx + cy * cy <= radius * radius;
}

// What: покрывает ли вард точку своим радиусом (2D, синтетическая карта).
// Low-level: чистая проверка дистанции, ни во что не lowers.
// Cost: нет; без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет; без аллокаций.
// Source: —
// Since: —
inline bool CoveredByWard(Vector pos, Vector ward_pos,
                          Distance ward_range) noexcept {
  if (!(ward_range.units > 0.0f))
    return false;
  return ward_pos.Dist2D(pos) <= ward_range.units;
}

// What: максимальный радиус истинного зрения сентри своей команды над точкой.
// Low-level: World_GetWards в стековый буфер + CWard::TrueSightRadius; 0 без
// верба или вне покрытия.
// Cost: один верб + скан до 64 вардов; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: Distance (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — один верб + скан до 64 вардов; без аллокаций.
// Source: —
// Since: —
inline Distance TrueSightAt(Vector pos, Enum::TeamNum team) noexcept {
  float best = 0.0f;
  if (detail::g_Api && detail::g_Api->World_GetWards) {
    WardInfoAbi raw[64]{};
    size_t n = detail::g_Api->World_GetWards(raw, 64);
    if (n > 64)
      n = 64;
    for (size_t i = 0; i < n; ++i) {
      const CWard w(raw[i]);
      if (!w.IsSentry() || w.Team() != team)
        continue;
      if (w.Pos().Dist2D(pos) <= w.TrueSightRadius().units &&
          w.TrueSightRadius().units > best)
        best = w.TrueSightRadius().units;
    }
  }
  return Distance{best};
}

// What: видна ли точка команде: герои (обзор + линия) или свой observer-вард.
// Low-level: World::IsPointVisible + скан World_GetWards на observer-покрытие.
// Cost: как IsPointVisible плюс один верб и скан до 64 вардов; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — как IsPointVisible плюс один верб и скан до 64 вардов; без аллокаций.
// Source: —
// Since: —
inline bool ObservedAt(Vector pos, Enum::TeamNum team) noexcept {
  if (World::IsPointVisible(pos, team))
    return true;
  if (detail::g_Api && detail::g_Api->World_GetWards) {
    WardInfoAbi raw[64]{};
    size_t n = detail::g_Api->World_GetWards(raw, 64);
    if (n > 64)
      n = 64;
    for (size_t i = 0; i < n; ++i) {
      const CWard w(raw[i]);
      if (w.IsSentry() || w.Team() != team)
        continue;
      if (CoveredByWard(pos, w.Pos(), w.VisionRadius()))
        return true;
    }
  }
  return false;
}

}; // namespace dota::vision

namespace dota::mapobj {

// What: секунд с начала текущего периода (чистая математика окна).
// Low-level: fmod-подобная арифметика, ни во что не lowers; период <= 0 — 0.
// Cost: нет; без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет; без аллокаций.
// Source: —
// Since: —
inline float SecondsIntoPeriod(float now_sec, float period_sec) noexcept {
  if (!(period_sec > 0.0f))
    return 0.0f;
  float v = now_sec - static_cast<float>(static_cast<int64_t>(now_sec / period_sec)) * period_sec;
  if (v < 0.0f)
    v += period_sec;
  return v;
}

// What: секунд до ближайшей границы окна с фазой (0 — граница сейчас).
// Low-level: чистая арифметика над SecondsIntoPeriod, ни во что не lowers.
// Cost: нет; без аллокаций.
// Thread: any.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — нет; без аллокаций.
// Source: —
// Since: —
inline Duration NextWindowIn(float now_sec, float period_sec,
                             float phase_sec) noexcept {
  if (!(period_sec > 0.0f))
    return Duration{0.0f};
  float phase = phase_sec - static_cast<float>(static_cast<int64_t>(phase_sec / period_sec)) * period_sec;
  if (phase < 0.0f)
    phase += period_sec;
  const float elapsed = SecondsIntoPeriod(now_sec, period_sec);
  float wait = phase - elapsed;
  if (wait < 0.0f)
    wait += period_sec;
  return Duration{wait};
}

// What: открыто ли окно [phase, phase + width) сейчас (стак/пулл по фазе).
// Low-level: чистая арифметика периодов, ни во что не lowers.
// Cost: нет; без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет; без аллокаций.
// Source: —
// Since: —
inline bool WindowOpen(float now_sec, float period_sec, float phase_sec,
                       float width_sec) noexcept {
  if (!(period_sec > 0.0f) || !(width_sec > 0.0f))
    return false;
  const float wait = NextWindowIn(now_sec, period_sec, phase_sec).seconds;
  const float since = wait <= 0.0f ? 0.0f : period_sec - wait;
  return since <= width_sec;
}

// What: ближайший нейтральный лагерь к точке (пусто — лагеря неизвестны).
// Low-level: monitors::GetNeutralCampsInto в стековый буфер, выбор минимума.
// Cost: один верб + скан до 32 лагерей; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — один верб + скан до 32 лагерей; без аллокаций.
// Source: —
// Since: —
inline fn::Option<monitors::CCamp> NearestCamp(Vector pos) noexcept {
  monitors::CCamp buf[32]{};
  const size_t n =
      monitors::GetNeutralCampsInto(std::span<monitors::CCamp>(buf, 32));
  const monitors::CCamp *best = nullptr;
  float best_d = 0.0f;
  for (size_t i = 0; i < n; ++i) {
    const float d = buf[i].pos.Dist2D(pos);
    if (!best || d < best_d) {
      best = &buf[i];
      best_d = d;
    }
  }
  if (!best)
    return {};
  return fn::Option<monitors::CCamp>{*best};
}

}; // namespace dota::mapobj

namespace dota::clones {

// Классификация юнита по данным игры (O-11): чем герой отличается от копии.
// Клоны (Мипо, двойник Arc Warden) — отдельный вид: не иллюзии, со своим
// оригиналом (NPC_GetOriginalHero).
enum class Kind : uint8_t {
  Unknown = 0,
  RealHero = 1,
  Illusion = 2,
  Summoned = 3,
  Clone = 4,
  Other = 5,
};

// What: кто перед нами по данным игры: герой, иллюзия, призванный, клон.
// Low-level: NPC_IsIllusion / m_bIsSummoned / NPC_IsClone / m_bIsRealHero,
// без новых вербов.
// Cost: до четырёх чтений; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — до четырёх чтений; без аллокаций.
// Source: —
// Since: —
inline Kind KindOf(CNPC unit) noexcept {
  if (!unit)
    return Kind::Unknown;
  if (unit.IsIllusion())
    return Kind::Illusion;
  if (unit.IsSummoned())
    return Kind::Summoned;
  if (unit.IsClone())
    return Kind::Clone;
  if (unit.IsRealHero())
    return Kind::RealHero;
  return Kind::Other;
}

// What: множитель исходящего урона юнита (иллюзии бьют слабее).
// Low-level: NPC_GetModifierProperty ILLUSION/TOTAL/OUTGOING; нет свойств —
// 1.0. Знак и масштаб — конвенция модификаторов (проценты, 100 = норма).
// Cost: до трёх вербов; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — до трёх вербов; без аллокаций.
// Source: —
// Since: —
inline float OutgoingFactor(CNPC unit) noexcept {
  if (!unit)
    return 1.0f;
  const float pct =
      unit.GetModifierProperty(Enum::ModifierFunction::
                                   MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE_ILLUSION) +
      unit.GetModifierProperty(Enum::ModifierFunction::
                                   MODIFIER_PROPERTY_TOTALDAMAGEOUTGOING_PERCENTAGE) +
      unit.GetModifierProperty(Enum::ModifierFunction::
                                   MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE);
  return 1.0f + pct * 0.01f;
}

// What: множитель входящего урона юнита (иллюзии получают больше).
// Low-level: NPC_GetModifierProperty INCOMING_ILLUSION/INCOMING; нет — 1.0.
// Cost: до двух вербов; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — до двух вербов; без аллокаций.
// Source: —
// Since: —
inline float IncomingFactor(CNPC unit) noexcept {
  if (!unit)
    return 1.0f;
  const float pct =
      unit.GetModifierProperty(
          Enum::ModifierFunction::MODIFIER_PROPERTY_INCOMING_DAMAGE_ILLUSION) +
      unit.GetModifierProperty(
          Enum::ModifierFunction::IncomingDamagePercentage);
  return 1.0f + pct * 0.01f;
}

}; // namespace dota::clones
