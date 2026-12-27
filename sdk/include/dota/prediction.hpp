#pragma once

#include "dota/entities.hpp"
#include "dota/monitors.hpp"
#include "dota/query.hpp"  // UnitStream (UnitsTargetingStream)

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>

namespace dota {

namespace detail_pred {

struct Config {
  static constexpr float kDefaultMinSpeed = 1.0f;
  static constexpr float kDefaultRangedSpeed = 1100.0f;
  // Canonical fallback tower range (dota::map); live reads win.
  static constexpr float kDefaultTowerRange = ::dota::map::kTowerAttackRange;
  static constexpr float kPostHitEpsilonSec = 0.033f;
  static constexpr float kLookaheadWindowSec = 4.0f;
  static constexpr float kNoWindowSentinelSec = -1.0f;
};

constexpr float ClampF(float v, float lo, float hi) noexcept {
  return v < lo ? lo : (v > hi ? hi : v);
}

inline float NowGameTime() noexcept {
  return (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
             ? detail::g_Api->GameRules_GetGameTime()
             : 0.0f;
}

inline constexpr Hash32 kTowerAttackTargetField =
    schema::FieldTrait<schema::FieldId::m_hTowerAttackTarget>::kHash;

inline bool AreHostileOrUnknown(CEntity a, CEntity b) noexcept {
  if (!a || !b)
    return true;
  Enum::TeamNum ta = a.Team();
  Enum::TeamNum tb = b.Team();
  if (ta == Enum::TeamNum::None || tb == Enum::TeamNum::None)
    return true;
  return ta != tb;
}

inline bool AreAlliedOrUnknown(CEntity a, CEntity b) noexcept {
  if (!a || !b)
    return false;
  Enum::TeamNum ta = a.Team();
  Enum::TeamNum tb = b.Team();
  if (ta == Enum::TeamNum::None || tb == Enum::TeamNum::None)
    return true;
  return ta == tb;
}

inline bool IsAbilityDisableOrNuke(Handle ability_handle) noexcept {
  if (!ability_handle.IsValid() || !detail::g_Api)
    return false;
  if (detail::g_Api->Traits_ClassifyAbility) {
    TraitDescriptor desc{};
    if (detail::g_Api->Traits_ClassifyAbility(ability_handle, &desc)) {
      if (desc.is_disable || desc.is_nuke || desc.raw_damage > 0.0f)
        return true;
    }
  }
  if (detail::g_Api->Data_EvalAbilitySpecial) {
    if (detail::g_Api->Data_EvalAbilitySpecial(
            ability_handle, static_cast<Hash32>(SpecialKey::Damage), -1) >
        0.0f) {
      return true;
    }
    static constexpr Hash32 kAbilityDamageHash = Hash("abilitydamage");
    if (detail::g_Api->Data_EvalAbilitySpecial(ability_handle,
                                               kAbilityDamageHash, -1) > 0.0f) {
      return true;
    }
  }
  return false;
}

} // namespace detail_pred

class TrackingProjectile {
  TrackingProjectileAbi raw_{};

public:
  constexpr TrackingProjectile() noexcept = default;
  constexpr TrackingProjectile(const TrackingProjectileAbi &abi) noexcept
      : raw_(abi) {}

  constexpr const TrackingProjectileAbi &Raw() const noexcept { return raw_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept {
    return raw_.handle_id != 0u || raw_.source.IsValid() ||
           raw_.target.IsValid();
  }
  constexpr explicit operator bool() const noexcept { return IsValid(); }
  constexpr bool
  operator==(const TrackingProjectile &) const noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t Id() const noexcept { return raw_.handle_id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC Source() const noexcept { return CNPC(raw_.source); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC Target() const noexcept { return CNPC(raw_.target); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility Ability() const noexcept { return CAbility(raw_.ability); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Pos() const noexcept { return raw_.pos; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector TargetPos() const noexcept { return raw_.target_pos; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float Speed() const noexcept { return raw_.speed; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsAttack() const noexcept { return raw_.is_attack; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsDodgeable() const noexcept { return raw_.dodgeable; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsEvaded() const noexcept {
    if (!IsValid() || !raw_.dodgeable)
      return false;
    if (!raw_.target.IsValid())
      return true;
    CNPC tgt = Target();
    return !tgt.IsAlive() || tgt.IsInvulnerable();
  }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(CEntity ent) const noexcept {
    return ent ? Distance{raw_.pos.Dist2D(ent.Pos().ValueOr(Vector{}))}
               : Distance{0.0f};
  }

  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance DistanceTo(Vector pos) const noexcept {
    return Distance{raw_.pos.Dist2D(pos)};
  }

  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration RemainingTime() const noexcept {
    if (raw_.speed <= detail_pred::Config::kDefaultMinSpeed)
      return Duration{0.0f};
    CNPC tgt = Target();
    Vector dst = tgt ? tgt.Pos().ValueOr(Vector{}) : raw_.target_pos;
    return Duration{raw_.pos.Dist2D(dst) / raw_.speed};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float LaunchTime() const noexcept {
    if (!IsValid())
      return 0.0f;
    float now = detail_pred::NowGameTime();
    if (raw_.speed > detail_pred::Config::kDefaultMinSpeed &&
        raw_.source.IsValid()) {
      float elapsed =
          Source().Pos().ValueOr(Vector{}).Dist2D(raw_.pos) / raw_.speed;
      float est = now - elapsed;
      return est > 0.0f ? est : 0.0f;
    }
    return now;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float ImpactTime() const noexcept {
    if (!IsValid())
      return 0.0f;
    return detail_pred::NowGameTime() + RemainingTime().seconds;
  }

  // Unit: Damage
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: kv SpecialKey::Damage (scripts/npc/npc_abilities.txt + npc_items.txt)
  // Since: —
  Damage EstimatedDamage() const noexcept {
    if (raw_.is_attack) {
      CNPC src = Source();
      CNPC tgt = Target();
      if (!src)
        return Damage{0.0f};
      return tgt ? src.EstimatedAttackDamageTo(tgt, true)
                 : src.AttackDamageAvg();
    }
    if (raw_.ability.IsValid() && detail::g_Api) {
      if (raw_.target.IsValid() && detail::g_Api->Traits_CalcEffectiveDamage) {
        float eff = detail::g_Api->Traits_CalcEffectiveDamage(raw_.ability,
                                                              raw_.target);
        if (eff > 0.0f)
          return Damage{eff};
      }
      if (detail::g_Api->Traits_ClassifyAbility) {
        TraitDescriptor desc{};
        if (detail::g_Api->Traits_ClassifyAbility(raw_.ability, &desc) &&
            desc.raw_damage > 0.0f) {
          return Damage{desc.raw_damage};
        }
      }
      if (detail::g_Api->Data_EvalAbilitySpecial) {
        float d = detail::g_Api->Data_EvalAbilitySpecial(
            raw_.ability, static_cast<Hash32>(SpecialKey::Damage), -1);
        if (d <= 0.0f) {
          static constexpr Hash32 kAbilityDamageHash = Hash("abilitydamage");
          d = detail::g_Api->Data_EvalAbilitySpecial(raw_.ability,
                                                     kAbilityDamageHash, -1);
        }
        if (d > 0.0f)
          return Damage{d};
      }
    }
    return Damage{0.0f};
  }
};

class LinearProjectile {
  LinearProjectileEventAbi raw_{};

public:
  constexpr LinearProjectile() noexcept = default;
  constexpr LinearProjectile(const LinearProjectileEventAbi &abi) noexcept
      : raw_(abi) {}
  constexpr LinearProjectile(const LinearProjectileEvent &ev) noexcept
      : raw_{ev.source.Id(), ev.ability.Id(), ev.origin,     ev.velocity,
             ev.max_dist,    ev.max_speed,    ev.fow_radius, ev.handle_id} {}

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const LinearProjectileEventAbi &Raw() const noexcept {
    return raw_;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept {
    return raw_.handle_id != 0u || raw_.max_dist > 0.0f ||
           raw_.source.IsValid();
  }
  constexpr explicit operator bool() const noexcept { return IsValid(); }
  constexpr bool operator==(const LinearProjectile &) const noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t HandleId() const noexcept { return raw_.handle_id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC Source() const noexcept { return CNPC(raw_.source); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility Ability() const noexcept { return CAbility(raw_.ability); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Origin() const noexcept { return raw_.origin; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vector Velocity() const noexcept { return raw_.velocity; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Speed() const noexcept {
    return raw_.max_speed > 0.0f ? raw_.max_speed : raw_.velocity.Length2D();
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Distance MaxDist() const noexcept {
    return Distance{raw_.max_dist};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Distance FoWRadius() const noexcept {
    return Distance{raw_.fow_radius};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vector EndPos() const noexcept {
    return raw_.origin.Extend2D(raw_.origin + raw_.velocity, raw_.max_dist);
  }

  bool WillHit(const CNPC &unit,
               Distance extra_pad = Distance{32.0f}) const noexcept {
    if (!unit || raw_.max_dist <= 0.0f)
      return false;
    const Vector a = raw_.origin;
    const Vector b = EndPos();
    const float vx = b.x - a.x;
    const float vy = b.y - a.y;
    const float len_sq = vx * vx + vy * vy;

    const Vector p = unit.Pos().ValueOr(Vector{});
    float t = 0.0f;
    if (len_sq > 1e-5f) {
      t = ((p.x - a.x) * vx + (p.y - a.y) * vy) / len_sq;
      t = detail_pred::ClampF(t, 0.0f, 1.0f);
    }

    const float cx = a.x + vx * t;
    const float cy = a.y + vy * t;
    const float dx = p.x - cx;
    const float dy = p.y - cy;
    float hit_r = raw_.fow_radius + extra_pad.units;
    if (hit_r < 0.0f)
      hit_r = 0.0f;
    return (dx * dx + dy * dy) <= (hit_r * hit_r);
  }
};

namespace Projectiles {

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t TrackingInto(std::span<TrackingProjectile> out) noexcept {
  static constexpr size_t kCap = 128;
  if (!detail::g_Api || !detail::g_Api->Projectiles_GetTracking || out.empty())
    return 0;
  TrackingProjectileAbi raw[kCap]{};
  size_t n = detail::g_Api->Projectiles_GetTracking(raw, kCap);
  if (n > kCap)
    n = kCap;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = TrackingProjectile(raw[i]);
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<TrackingProjectile, 128> TrackingStream() noexcept {
  fn::Vec<TrackingProjectile, 128> s;
  TrackingProjectile buf[128]{};
  const size_t n = TrackingInto(std::span<TrackingProjectile>(buf, 128));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use TrackingInto(out) or TrackingStream(): shared static "
             "buffer is racy under fn::par")]]
inline std::span<const TrackingProjectile> Tracking() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  static constexpr size_t kCap = 128;
  DOTA_SCRATCH_TLS std::array<TrackingProjectile, kCap> s_out{};
  const size_t n =
      TrackingInto(std::span<TrackingProjectile>(s_out.data(), kCap));
  return {s_out.data(), n};
}

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t LinearInto(std::span<LinearProjectile> out) noexcept {
  static constexpr size_t kCap = 128;
  if (!detail::g_Api || !detail::g_Api->Projectiles_GetLinear || out.empty())
    return 0;
  LinearProjectileEventAbi raw[kCap]{};
  size_t n = detail::g_Api->Projectiles_GetLinear(raw, kCap);
  if (n > kCap)
    n = kCap;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = LinearProjectile(raw[i]);
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<LinearProjectile, 128> LinearStream() noexcept {
  fn::Vec<LinearProjectile, 128> s;
  LinearProjectile buf[128]{};
  const size_t n = LinearInto(std::span<LinearProjectile>(buf, 128));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use LinearInto(out) or LinearStream(): shared static buffer is "
             "racy under fn::par")]]
inline std::span<const LinearProjectile> Linear() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  static constexpr size_t kCap = 128;
  DOTA_SCRATCH_TLS std::array<LinearProjectile, kCap> s_out{};
  const size_t n =
      LinearInto(std::span<LinearProjectile>(s_out.data(), kCap));
  return {s_out.data(), n};
}

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t IncomingToInto(CEntity target,
                             std::span<TrackingProjectile> out) noexcept {
  static constexpr size_t kCap = 128;
  if (!target || out.empty())
    return 0;
  TrackingProjectile buf[kCap]{};
  const size_t n = TrackingInto(std::span<TrackingProjectile>(buf, kCap));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].Target().Id() == target.Id()) {
      out[count++] = buf[i];
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<TrackingProjectile, 64> IncomingToStream(CEntity target) noexcept {
  fn::Vec<TrackingProjectile, 64> s;
  TrackingProjectile buf[64]{};
  const size_t n =
      IncomingToInto(target, std::span<TrackingProjectile>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use IncomingToInto(target, out) or IncomingToStream(target): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const TrackingProjectile> IncomingTo(CEntity target) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  static constexpr size_t kCap = 64;
  DOTA_SCRATCH_TLS std::array<TrackingProjectile, kCap> s_in{};
  const size_t n =
      IncomingToInto(target, std::span<TrackingProjectile>(s_in.data(), kCap));
  return {s_in.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasIncomingDisableOrNuke(CEntity target) noexcept {
  if (!target)
    return false;
  TrackingProjectile in_buf[64]{};
  const size_t in_n =
      IncomingToInto(target, std::span<TrackingProjectile>(in_buf, 64));
  for (size_t in_i = 0; in_i < in_n; ++in_i) {
    const auto &proj = in_buf[in_i];
    if (proj.IsEvaded() || proj.IsAttack())
      continue;
    if (!detail_pred::AreHostileOrUnknown(proj.Source(), target))
      continue;
    if (detail_pred::IsAbilityDisableOrNuke(proj.Ability().Id()) ||
        proj.EstimatedDamage().value > 0.0f) {
      return true;
    }
  }
  const CNPC unit(target.Id());
  if (unit) {
    LinearProjectile lin_buf[128]{};
    const size_t lin_n =
        LinearInto(std::span<LinearProjectile>(lin_buf, 128));
    for (size_t lin_i = 0; lin_i < lin_n; ++lin_i) {
      const auto &lp = lin_buf[lin_i];
      if (!detail_pred::AreHostileOrUnknown(lp.Source(), target))
        continue;
      if (!lp.WillHit(unit))
        continue;
      if (detail_pred::IsAbilityDisableOrNuke(lp.Ability().Id())) {
        return true;
      }
    }
  }
  return false;
}

} // namespace Projectiles

// SAM-183: handle-ручка снаряда для Live<T>/Now<T> (план v3 B1-14).
// raw хранит host handle_id (uint32 без сериала в Handle: движок бампает id
// при переиспользровании и чистит протухшие записи по TTL — см. host
// NoteProjectilesSeenLocked). Сериального host-верба на снаряд нет:
// точная поколенческая проверка — волна 3.
class CProjectile {
  Handle h_{};

// What: оборачивает host handle_id снаряда в ручку для Live<T>/Now<T>.
// Low-level: хранит Handle как есть; живость проверяется IsLive.
// Cost: нет вербов при конструировании; тривиальное копирование.
// Thread: любой; IsLive вызывать в игровом потоке в фазе чтения тика.
// Unit: —
// Thread level: Game
// Phase: любой; IsLive вызывать в игровом потоке в фазе чтения тика.
// Price: нет вербов при конструировании; тривиальное копирование.
// Source: —
public:
  constexpr explicit CProjectile(Handle h) noexcept : h_(h) {}
  // What: ручка из видимой записи трекинг-стора (производить — только так
  // или из LinearProjectile: запись уже в окне IsLive, вид не пуст сразу).
  // Low-level: копия handle_id записи; вербов нет.
  // Cost: нет; тривиальное копирование.
  // Thread: любой.
  constexpr explicit CProjectile(const TrackingProjectile &p) noexcept
      : h_{static_cast<uint64_t>(p.Id())} {}
  // What: ручка из видимой записи линеек-стора (окно то же, что у IsLive).
  // Low-level: копия handle_id записи; вербов нет.
  // Cost: нет; тривиальное копирование.
  // Thread: любой.
  constexpr explicit CProjectile(const LinearProjectile &p) noexcept
      : h_{static_cast<uint64_t>(p.HandleId())} {}
  constexpr Handle Id() const noexcept { return h_; }
  // What: сырой host handle_id, лежащий в основе ручки.
  // Low-level: реинтерпретация бит stored Handle; совпадает с TrackingProjectile::Id.
  // Cost: нет; чистое чтение поля.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет; чистое чтение поля.
  // Source: —
  // Since: —
  constexpr uint32_t HandleId() const noexcept {
    return static_cast<uint32_t>(h_.raw);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept { return h_.IsValid(); }
  constexpr explicit operator bool() const noexcept { return IsValid(); }
  constexpr bool operator==(const CProjectile &) const noexcept = default;

  // What: жив ли снаряд прямо сейчас (есть в живом сторе трекинга/линеек).
  // Low-level: presence-скан Projectiles::TrackingInto/LinearInto по
  // handle_id, окно 128/стор — то же, что видят TrackingStream/LinearStream.
  // Cost: до 256 чтений Abi без аллокаций; холодный путь (проверка при Now).
  // Thread: игровой поток в фазе чтения тика.
  // shortcut: стор шире окна (host держит до 1024) не виден — точная проверка
  // по ручке требует host-верба, это волна 3. Производить CProjectile —
  // только из видимых записей (конструкторы выше, ctx::IncomingProjectiles):
  // такая ручка в окне IsLive уже при рождении.
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: Cheap — до 256 чтений Abi без аллокаций; холодный путь (проверка при Now).
  // Source: —
  // Since: —
  bool IsLive() const noexcept {
    if (!h_.IsValid())
      return false;
    const uint32_t hid = HandleId();
    TrackingProjectile tb[128]{};
    const size_t tn =
        Projectiles::TrackingInto(std::span<TrackingProjectile>(tb, 128));
    for (size_t i = 0; i < tn; ++i) {
      if (tb[i].Id() == hid)
        return true;
    }
    LinearProjectile lb[128]{};
    const size_t ln =
        Projectiles::LinearInto(std::span<LinearProjectile>(lb, 128));
    for (size_t i = 0; i < ln; ++i) {
      if (lb[i].HandleId() == hid)
        return true;
    }
    return false;
  }
};

struct AttackRecord {
  AttackEventAbi raw_{};

  constexpr AttackRecord() noexcept = default;
  constexpr AttackRecord(const AttackEventAbi &abi) noexcept : raw_(abi) {}

  constexpr const AttackEventAbi &Raw() const noexcept { return raw_; }
  // What: есть ли у записи реальный атакующий или цель.
  // Low-level: Handle::IsValid по raw_.source/raw_.target.
  // Cost: нет; чистое чтение полей.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет; чистое чтение полей.
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept {
    return raw_.source.IsValid() || raw_.target.IsValid();
  }
  constexpr explicit operator bool() const noexcept { return IsValid(); }
  constexpr bool operator==(const AttackRecord &) const noexcept = default;

  // What: атакующий юнит как ручка CNPC.
  // Low-level: обёртка над stored Handle; вербов нет.
  // Cost: нет; чистое чтение поля.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет; чистое чтение поля.
  // Source: —
  // Since: —
  CNPC Source() const noexcept { return CNPC(raw_.source); }
  // What: цель атаки как ручка CNPC.
  // Low-level: обёртка над stored Handle; вербов нет.
  // Cost: нет; чистое чтение поля.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет; чистое чтение поля.
  // Source: —
  // Since: —
  CNPC Target() const noexcept { return CNPC(raw_.target); }
  // What: игровое время начала замаха.
  // Low-level: поле raw_.start_time из AttackEventAbi.
  // Cost: нет; чистое чтение поля.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет; чистое чтение поля.
  // Source: —
  // Since: —
  constexpr float StartTime() const noexcept { return raw_.start_time; }
  // What: длительность точки атаки до урона/вылета снаряда.
  // Low-level: поле raw_.attack_point из AttackEventAbi.
  // Cost: нет; чистое чтение поля.
  // Thread: любой.
  // Unit: Duration (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: нет; чистое чтение поля.
  // Source: —
  // Since: —
  constexpr Duration AttackPoint() const noexcept {
    return Duration{raw_.attack_point};
  }
  // What: дальняя ли это атака (есть летящий снаряд).
  // Low-level: флаг raw_.is_ranged из AttackEventAbi.
  // Cost: нет; чистое чтение поля.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет; чистое чтение поля.
  // Source: —
  // Since: —
  constexpr bool IsRanged() const noexcept { return raw_.is_ranged; }
  // What: крит ли этот удар (для оценки урона).
  // Low-level: флаг raw_.is_crit из AttackEventAbi.
  // Cost: нет; чистое чтение поля.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет; чистое чтение поля.
  // Source: —
  // Since: —
  constexpr bool IsCrit() const noexcept { return raw_.is_crit; }

  // What: скорость снаряда атаки; 0 для ближнего боя.
  // Low-level: dist/flight по позициям Abi либо ProjectileSpeed источника, иначе kDefaultRangedSpeed.
  // Cost: до одного чтения CNPC-полей; без вербов.
  // Thread: игровой поток в фазе чтения тика.
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: до одного чтения CNPC-полей; без вербов.
  // Source: —
  // Since: —
  float ProjectileSpeed() const noexcept {
    if (!raw_.is_ranged)
      return 0.0f;
    float flight = raw_.impact_time - (raw_.start_time + raw_.attack_point);
    float dist = raw_.source_pos.Dist2D(raw_.target_pos);
    if (dist <= 1.0f && raw_.source.IsValid() && raw_.target.IsValid()) {
      dist = Source().DistanceTo(Target()).units;
    }
    if (flight > 1e-4f && dist > 1.0f)
      return dist / flight;
    if (raw_.source.IsValid())
      return Source().ProjectileSpeed();
    return detail_pred::Config::kDefaultRangedSpeed;
  }

  // What: оценка урона этого удара с учётом крита.
  // Low-level: поле raw_.damage либо EstimatedAttackDamageTo источника по цели.
  // Cost: чтение CNPC-полей/трейтов; без вербов.
  // Thread: игровой поток в фазе чтения тика.
  // Unit: Damage (тип возврата)
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: чтение CNPC-полей/трейтов; без вербов.
  // Source: —
  // Since: —
  Damage EstimatedDamage() const noexcept {
    if (raw_.damage > 0.0f)
      return Damage{raw_.damage};
    CNPC src = Source();
    CNPC tgt = Target();
    if (src && tgt)
      return src.EstimatedAttackDamageTo(tgt, true);
    return Damage{0.0f};
  }

  // What: игровое время попадания удара/прилёта снаряда.
  // Low-level: raw_.impact_time либо start + point + dist/speed.
  // Cost: чтение CNPC-полей при фолбэке дистанции; без вербов.
  // Thread: игровой поток в фазе чтения тика.
  // Unit: —
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: чтение CNPC-полей при фолбэке дистанции; без вербов.
  // Source: —
  // Since: —
  float LandingTime() const noexcept {
    if (raw_.impact_time > 0.0f)
      return raw_.impact_time;
    float t = raw_.start_time + raw_.attack_point;
    if (raw_.is_ranged) {
      float spd = ProjectileSpeed();
      if (spd > detail_pred::Config::kDefaultMinSpeed) {
        float dist = raw_.source_pos.Dist2D(raw_.target_pos);
        if (dist <= 1.0f && raw_.source.IsValid() && raw_.target.IsValid()) {
          dist = Source().DistanceTo(Target()).units;
        }
        t += dist / spd;
      }
    }
    return t;
  }

  // What: остаток времени до попадания; 0 если уже прилетело.
  // Low-level: LandingTime минус NowGameTime, кламп снизу нулём.
  // Cost: один верб GameRules_GetGameTime; без аллокаций.
  // Thread: игровой поток в фазе чтения тика.
  // Unit: Duration (тип возврата)
  // Thread level: Game
  // Phase: игровой поток в фазе чтения тика.
  // Price: Cheap — один верб GameRules_GetGameTime; без аллокаций.
  // Source: —
  // Since: —
  Duration RemainingTime() const noexcept {
    float rem = LandingTime() - detail_pred::NowGameTime();
    return Duration{rem > 0.0f ? rem : 0.0f};
  }
};

namespace AttackTracker {

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t ActiveAttacksInto(std::span<AttackRecord> out) noexcept {
  static constexpr size_t kCap = 128;
  if (!detail::g_Api || !detail::g_Api->Attacks_GetActive || out.empty())
    return 0;
  AttackEventAbi raw[kCap]{};
  size_t n = detail::g_Api->Attacks_GetActive(raw, kCap);
  if (n > kCap)
    n = kCap;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = AttackRecord(raw[i]);
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<AttackRecord, 128> ActiveAttacksStream() noexcept {
  fn::Vec<AttackRecord, 128> s;
  AttackRecord buf[128]{};
  const size_t n = ActiveAttacksInto(std::span<AttackRecord>(buf, 128));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use ActiveAttacksInto(out) or ActiveAttacksStream(): shared "
             "static buffer is racy under fn::par")]]
inline std::span<const AttackRecord> ActiveAttacks() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  static constexpr size_t kCap = 128;
  DOTA_SCRATCH_TLS std::array<AttackRecord, kCap> s_out{};
  const size_t n =
      ActiveAttacksInto(std::span<AttackRecord>(s_out.data(), kCap));
  return {s_out.data(), n};
}

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t IncomingAttacksOnInto(CEntity target,
                                    std::span<AttackRecord> out) noexcept {
  static constexpr size_t kCap = 128;
  if (!target || out.empty())
    return 0;
  AttackRecord buf[kCap]{};
  const size_t n = ActiveAttacksInto(std::span<AttackRecord>(buf, kCap));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].Target().Id() == target.Id()) {
      out[count++] = buf[i];
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<AttackRecord, 64> IncomingAttacksOnStream(CEntity target) noexcept {
  fn::Vec<AttackRecord, 64> s;
  AttackRecord buf[64]{};
  const size_t n =
      IncomingAttacksOnInto(target, std::span<AttackRecord>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use IncomingAttacksOnInto(target, out) or "
             "IncomingAttacksOnStream(target): shared static buffer is racy "
             "under fn::par")]]
inline std::span<const AttackRecord>
IncomingAttacksOn(CEntity target) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  static constexpr size_t kCap = 64;
  DOTA_SCRATCH_TLS std::array<AttackRecord, kCap> s_in{};
  const size_t n = IncomingAttacksOnInto(
      target, std::span<AttackRecord>(s_in.data(), kCap));
  return {s_in.data(), n};
}

} // namespace AttackTracker

namespace HealthPrediction {

// Unit: Damage (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Damage IncomingDamage(const CNPC &target, Duration ahead) noexcept {
  if (!target || ahead.seconds <= 0.0f)
    return Damage{0.0f};
  if (detail::g_Api && detail::g_Api->HealthPred_IncomingDamage) {
    return Damage{
        detail::g_Api->HealthPred_IncomingDamage(target.Id(), ahead.seconds)};
  }
  float total = 0.0f;
  const float now = detail_pred::NowGameTime();
  TrackingProjectile proj_buf[64]{};
  const size_t proj_n = Projectiles::IncomingToInto(
      target, std::span<TrackingProjectile>(proj_buf, 64));
  for (size_t i = 0; i < proj_n; ++i) {
    if (proj_buf[i].IsEvaded())
      continue;
    if (proj_buf[i].RemainingTime() <= ahead) {
      total += proj_buf[i].EstimatedDamage().value;
    }
  }
  AttackRecord atk_buf[64]{};
  const size_t atk_n = AttackTracker::IncomingAttacksOnInto(
      target, std::span<AttackRecord>(atk_buf, 64));
  for (size_t i = 0; i < atk_n; ++i) {
    float rem = atk_buf[i].LandingTime() - now;
    if (rem >= 0.0f && rem <= ahead.seconds) {
      total += atk_buf[i].EstimatedDamage().value;
    }
  }
  return Damage{total};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float PredictHP(const CNPC &target, Duration ahead) noexcept {
  if (!target)
    return 0.0f;
  if (detail::g_Api && detail::g_Api->HealthPred_PredictHP) {
    return detail::g_Api->HealthPred_PredictHP(target.Id(), ahead.seconds);
  }
  float dt = ahead.seconds > 0.0f ? ahead.seconds : 0.0f;
  float hp = static_cast<float>(target.Hp().ValueOr(0)) +
             target.GetHealthRegen() * dt - IncomingDamage(target, ahead).value;
  return hp > 0.0f ? hp : 0.0f;
}

inline bool CanKillWithAttack(const CNPC &attacker, const CNPC &target,
                              Damage safety_margin = Damage{2.0f}) noexcept {
  if (!attacker || !target || !target.IsAlive() || target.IsDormant() ||
      target.IsInvulnerable() || target.IsAttackImmune()) {
    return false;
  }
  const float eff_dmg =
      (attacker.EstimatedAttackDamageTo(target, true) - safety_margin).value;
  if (eff_dmg <= 0.0f)
    return false;
  const float pred_hp = PredictHP(target, attacker.AttackLandingTime(target));
  return pred_hp > 0.0f && pred_hp <= eff_dmg;
}

inline Duration OptimalAttackWaitTime(const CNPC &attacker, const CNPC &target,
                                      Damage safety_margin = Damage{
                                          2.0f}) noexcept {
  if (!attacker || !target || !target.IsAlive() || target.IsDormant() ||
      target.IsInvulnerable() || target.IsAttackImmune()) {
    return Duration{detail_pred::Config::kNoWindowSentinelSec};
  }

  const float eff_dmg =
      (attacker.EstimatedAttackDamageTo(target, true) - safety_margin).value;
  if (eff_dmg <= 0.0f)
    return Duration{detail_pred::Config::kNoWindowSentinelSec};

  const Duration my_land = attacker.AttackLandingTime(target);
  const float hp_at_land = PredictHP(target, my_land);
  if (hp_at_land > 0.0f && hp_at_land <= eff_dmg) {
    return Duration{0.0f};
  }
  if (hp_at_land <= 0.0f) {
    return Duration{detail_pred::Config::kNoWindowSentinelSec};
  }

  std::array<float, 32> hit_times{};
  size_t hit_count = 0;
  const float now = detail_pred::NowGameTime();

  auto push_time = [&](float dt) noexcept {
    if (dt <= 0.0f || dt > detail_pred::Config::kLookaheadWindowSec ||
        hit_count >= hit_times.size())
      return;
    hit_times[hit_count++] = dt;
  };
  TrackingProjectile wait_proj_buf[64]{};
  const size_t wait_proj_n = Projectiles::IncomingToInto(
      target, std::span<TrackingProjectile>(wait_proj_buf, 64));
  for (size_t i = 0; i < wait_proj_n; ++i) {
    if (!wait_proj_buf[i].IsEvaded())
      push_time(wait_proj_buf[i].RemainingTime().seconds);
  }
  AttackRecord wait_atk_buf[64]{};
  const size_t wait_atk_n = AttackTracker::IncomingAttacksOnInto(
      target, std::span<AttackRecord>(wait_atk_buf, 64));
  for (size_t i = 0; i < wait_atk_n; ++i) {
    push_time(wait_atk_buf[i].LandingTime() - now);
  }

  for (size_t i = 1; i < hit_count; ++i) {
    float key = hit_times[i];
    size_t j = i;
    while (j > 0 && hit_times[j - 1] > key) {
      hit_times[j] = hit_times[j - 1];
      --j;
    }
    hit_times[j] = key;
  }

  for (size_t i = 0; i < hit_count; ++i) {
    float check_dt = hit_times[i] + detail_pred::Config::kPostHitEpsilonSec;
    if (check_dt < my_land.seconds)
      continue;
    float hp_after = PredictHP(target, Duration{check_dt});
    if (hp_after > 0.0f && hp_after <= eff_dmg) {
      float wait = check_dt - my_land.seconds;
      return Duration{wait > 0.0f ? wait : 0.0f};
    }
    if (hp_after <= 0.0f)
      break;
  }

  return Duration{detail_pred::Config::kNoWindowSentinelSec};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_hTowerAttackTarget (server)
// Since: —
inline bool CanLastHitAfterTowerHit(const CNPC &attacker,
                                    const CNPC &creep) noexcept {
  if (!attacker || !creep || !creep.IsAlive() || creep.IsDormant() ||
      creep.IsInvulnerable() || creep.IsAttackImmune()) {
    return false;
  }

  float tower_dmg = 0.0f;

  TrackingProjectile lh_proj_buf[64]{};
  const size_t lh_proj_n = Projectiles::IncomingToInto(
      creep, std::span<TrackingProjectile>(lh_proj_buf, 64));
  for (size_t i = 0; i < lh_proj_n; ++i) {
    CNPC src = lh_proj_buf[i].Source();
    if (lh_proj_buf[i].IsAttack() && src && src.IsTower()) {
      tower_dmg = lh_proj_buf[i].EstimatedDamage().value;
      if (tower_dmg <= 0.0f)
        tower_dmg = src.EstimatedAttackDamageTo(creep, false).value;
      break;
    }
  }

  if (tower_dmg <= 0.0f) {
    AttackRecord lh_atk_buf[64]{};
    const size_t lh_atk_n = AttackTracker::IncomingAttacksOnInto(
        creep, std::span<AttackRecord>(lh_atk_buf, 64));
    for (size_t i = 0; i < lh_atk_n; ++i) {
      CNPC src = lh_atk_buf[i].Source();
      if (src && src.IsTower()) {
        tower_dmg = lh_atk_buf[i].EstimatedDamage().value;
        if (tower_dmg <= 0.0f)
          tower_dmg = src.EstimatedAttackDamageTo(creep, false).value;
        break;
      }
    }
  }

  if (tower_dmg <= 0.0f && detail::g_Api && detail::g_Api->World_GetTowers) {
    Handle tower_buf[32]{};
    size_t n = detail::g_Api->World_GetTowers(tower_buf, 32);
    if (n > 32)
      n = 32;

    CNPC best_tower{};
    float best_dist_sq = 1e18f;
    for (size_t i = 0; i < n; ++i) {
      CNPC tw(tower_buf[i]);
      if (!tw || !tw.IsAlive())
        continue;
      if (!detail_pred::AreHostileOrUnknown(tw, creep))
        continue;
      if (tw.ReadField<Handle>(schema::FieldId::m_hTowerAttackTarget,
                                 Handle{}) == creep.Id()) {
        best_tower = tw;
        break;
      }
      float rng = tw.AttackRange().units;
      if (rng <= 0.0f)
        rng = detail_pred::Config::kDefaultTowerRange;
      float d2 = tw.Pos().ValueOr(Vector{}).DistanceSqr2D(
          creep.Pos().ValueOr(Vector{}));
      if (d2 <= rng * rng && d2 < best_dist_sq) {
        best_dist_sq = d2;
        best_tower = tw;
      }
    }
    if (best_tower) {
      tower_dmg = best_tower.EstimatedAttackDamageTo(creep, false).value;
    }
  }

  if (tower_dmg <= 0.0f)
    return false;
  const float hp_after_tower =
      static_cast<float>(creep.Hp().ValueOr(0)) - tower_dmg;
  const float my_dmg = attacker.EstimatedAttackDamageTo(creep, true).value;
  return hp_after_tower > 0.0f && hp_after_tower <= my_dmg;
}

} // namespace HealthPrediction

namespace Aggro {

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_hTowerAttackTarget (server)
// Since: —
inline size_t UnitsTargetingInto(const CNPC &unit,
                                 std::span<CNPC> out) noexcept {
  static constexpr size_t kActiveCap = 128;
  static constexpr size_t kProjCap = 128;
  if (!unit || out.empty())
    return 0;

  size_t count = 0;
  auto push_unique = [&](const CNPC &src) noexcept {
    if (!src || count >= out.size())
      return;
    for (size_t i = 0; i < count; ++i) {
      if (out[i].Id() == src.Id())
        return;
    }
    out[count++] = src;
  };

  AttackRecord atk_buf[kActiveCap]{};
  const size_t atk_n =
      AttackTracker::ActiveAttacksInto(std::span<AttackRecord>(atk_buf, kActiveCap));
  for (size_t i = 0; i < atk_n; ++i) {
    if (atk_buf[i].Target().Id() == unit.Id()) {
      push_unique(atk_buf[i].Source());
    }
  }
  TrackingProjectile proj_buf[kProjCap]{};
  const size_t proj_n = Projectiles::IncomingToInto(
      unit, std::span<TrackingProjectile>(proj_buf, kProjCap));
  for (size_t i = 0; i < proj_n; ++i) {
    if (proj_buf[i].IsAttack() && !proj_buf[i].IsEvaded()) {
      push_unique(proj_buf[i].Source());
    }
  }
  if (detail::g_Api && detail::g_Api->World_GetTowers) {
    Handle towers[32]{};
    size_t n = detail::g_Api->World_GetTowers(towers, 32);
    if (n > 32)
      n = 32;
    for (size_t i = 0; i < n; ++i) {
      CNPC tw(towers[i]);
      if (tw && tw.IsAlive() &&
          tw.ReadField<Handle>(schema::FieldId::m_hTowerAttackTarget,
                                 Handle{}) == unit.Id()) {
        push_unique(tw);
      }
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UnitStream<CNPC, 64> UnitsTargetingStream(const CNPC &unit) noexcept {
  UnitStream<CNPC, 64> s;
  CNPC buf[64]{};
  const size_t n = UnitsTargetingInto(unit, std::span<CNPC>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use Aggro::UnitsTargetingInto(unit, out) or "
             "Aggro::UnitsTargetingStream(unit): shared static buffer is "
             "racy under fn::par")]]
inline std::span<const CNPC> UnitsTargeting(const CNPC &unit) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  static constexpr size_t kCap = 64;
  DOTA_SCRATCH_TLS std::array<CNPC, kCap> s_attackers{};
  const size_t n =
      UnitsTargetingInto(unit, std::span<CNPC>(s_attackers.data(), kCap));
  return {s_attackers.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsTargetedByTower(const CNPC &unit) noexcept {
  if (!unit)
    return false;
  for (const auto &src : UnitsTargetingStream(unit)) {
    if (src.IsTower())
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
inline bool TriggerCreepAggro(const CNPC &me, const CNPC &enemy_hero) noexcept {
  if (!me || !enemy_hero || !me.IsAlive())
    return false;
  if (!detail_pred::AreHostileOrUnknown(me, enemy_hero))
    return false;
  if (!detail::g_Api || !detail::g_Api->Order_Submit)
    return false;

  OrderEvent ev{};
  ev.order = Enum::UnitOrder::AttackTarget;
  ev.issuer = me.Id();
  ev.target_unit = enemy_hero.Id();
  ev.target_pos = enemy_hero.Pos().ValueOr(Vector{});
  ev.execute_fast = true;
  detail::g_Api->Order_Submit(
      ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast),
      detail::kDefaultOrderTtlMs);
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool DropTowerAggro(const CNPC &me, const CNPC &allied_unit) noexcept {
  if (!me || !allied_unit || !me.IsAlive() || !allied_unit.IsAlive())
    return false;
  if (allied_unit.Id() == me.Id() ||
      !detail_pred::AreAlliedOrUnknown(me, allied_unit))
    return false;
  if (!detail::g_Api || !detail::g_Api->Order_Submit)
    return false;

  OrderEvent ev{};
  ev.order = Enum::UnitOrder::AttackTarget;
  ev.issuer = me.Id();
  ev.target_unit = allied_unit.Id();
  ev.target_pos = allied_unit.Pos().ValueOr(Vector{});
  ev.execute_fast = true;
  detail::g_Api->Order_Submit(
      ev, static_cast<int32_t>(Enum::OrderPriority::EscapeMove),
      detail::kDefaultOrderTtlMs);
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool DropCreepAggro(const CNPC &me, const CNPC &allied_creep) noexcept {
  return DropTowerAggro(me, allied_creep);
}

} // namespace Aggro

} // namespace dota
