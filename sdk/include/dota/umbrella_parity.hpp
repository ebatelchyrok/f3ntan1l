#pragma once

#include "dota/engine_io.hpp"
#include "dota/entities.hpp"
#include "dota/player_economy.hpp"
#include "dota/query.hpp"
#include "dota/scene_gfx_gui.hpp"
#include "dota/services.hpp"
#include "fn/core_stl.hpp"

namespace dota {

// ==================== 1. Stateful Trackers (Particles, Recent Damage,
// Animations) ====================

namespace trackers {

// COFF-safe core: writes into caller-provided storage, returns count.
inline size_t ActiveParticlesInto(std::span<TrackedParticleAbi> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Trackers_GetParticles || out.empty())
    return 0;
  size_t n = detail::g_Api->Trackers_GetParticles(out.data(), out.size());
  if (n > out.size())
    n = out.size();
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<TrackedParticleAbi, 128> ActiveParticlesStream() noexcept {
  fn::Vec<TrackedParticleAbi, 128> s;
  s.Reserve(128);
  TrackedParticleAbi buf[128]{};
  const size_t n = ActiveParticlesInto(std::span<TrackedParticleAbi>(buf, 128));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

[[deprecated("Use ActiveParticlesInto(out) or ActiveParticlesStream(): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const TrackedParticleAbi> ActiveParticles() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<TrackedParticleAbi, 128> s_buf{};
  const size_t n = ActiveParticlesInto(
      std::span<TrackedParticleAbi>(s_buf.data(), s_buf.size()));
  return {s_buf.data(), n};
}

inline fn::Option<TrackedParticleAbi> FindParticle(int32_t index) noexcept {
  if (index <= 0 || !detail::g_Api ||
      !detail::g_Api->Trackers_GetParticleByIndex)
    return {};
  TrackedParticleAbi out{};
  if (detail::g_Api->Trackers_GetParticleByIndex(index, &out))
    return out;
  return {};
}

// COFF-safe core: writes into caller-provided storage, returns count.
inline size_t FindParticlesForInto(CEntity ent,
                                   std::span<TrackedParticleAbi> out) noexcept {
  if (!ent.IsValid() || out.empty())
    return 0;
  TrackedParticleAbi buf[128]{};
  const size_t n = ActiveParticlesInto(std::span<TrackedParticleAbi>(buf, 128));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].entity == ent.Id()) {
      out[count++] = buf[i];
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<TrackedParticleAbi, 64> FindParticlesForStream(CEntity ent) noexcept {
  fn::Vec<TrackedParticleAbi, 64> s;
  TrackedParticleAbi buf[64]{};
  const size_t n =
      FindParticlesForInto(ent, std::span<TrackedParticleAbi>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

[[deprecated("Use FindParticlesForInto(ent, out) or "
             "FindParticlesForStream(ent): shared static buffer is racy "
             "under fn::par")]]
inline std::span<const TrackedParticleAbi>
FindParticlesFor(CEntity ent) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<TrackedParticleAbi, 64> s_filtered{};
  const size_t n = FindParticlesForInto(
      ent, std::span<TrackedParticleAbi>(s_filtered.data(), 64));
  return {s_filtered.data(), n};
}

inline float RecentDamage(CEntity target, Duration window = Duration{2.0f},
                          CEntity attacker = {}) noexcept {
  if (!target.IsValid() || !detail::g_Api ||
      !detail::g_Api->Trackers_GetRecentDamage)
    return 0.0f;
  return detail::g_Api->Trackers_GetRecentDamage(target.Id(), window.seconds,
                                                 attacker.Id());
}

inline fn::Option<UnitAnimationStateAbi> UnitAnimation(CEntity unit) noexcept {
  if (!unit.IsValid() || !detail::g_Api ||
      !detail::g_Api->Trackers_GetUnitAnimation)
    return {};
  UnitAnimationStateAbi st{};
  if (detail::g_Api->Trackers_GetUnitAnimation(unit.Id(), &st))
    return st;
  return {};
}

inline bool IsAnimating(CEntity unit) noexcept {
  auto anim = UnitAnimation(unit);
  return anim.HasValue() && anim->is_active;
}

} // namespace trackers

// ==================== 2. Multi-Script Order Arbitration, Dedup & Manual
// Override ====================

namespace orders {

inline bool SubmitTagged(const TaggedOrderAbi &ord) noexcept {
  if (!detail::g_Api || !detail::g_Api->Orders_SubmitTagged)
    return false;
  return detail::g_Api->Orders_SubmitTagged(ord);
}

inline bool
IssueTagged(Enum::UnitOrder order, CEntity issuer, CEntity target = {},
            Vector pos = {}, CAbility ability = {}, Hash32 tag_hash = 0,
            Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
            float dedup_window_sec = 0.05f, bool queue = false,
            bool force_minimap = false) noexcept {
  TaggedOrderAbi req{};
  req.order.order = order;
  req.order.issuer = issuer.Id();
  req.order.target_unit = target.Id();
  req.order.target_pos = pos;
  req.order.ability = ability.Id();
  req.order.queue = queue;
  req.order.is_from_script = true;
  req.tag_hash = tag_hash;
  req.priority = static_cast<int32_t>(prio);
  req.ttl_ms = detail::kDefaultOrderTtlMs;
  req.dedup_window_sec = dedup_window_sec;
  req.force_minimap = force_minimap;
  return SubmitTagged(req);
}

inline bool MoveTo(CEntity issuer, Vector pos, Hash32 tag_hash = 0,
                   float dedup_window_sec = 0.05f) noexcept {
  return IssueTagged(Enum::UnitOrder::MoveToPosition, issuer, {}, pos, {},
                     tag_hash, Enum::OrderPriority::OrbwalkMove,
                     dedup_window_sec);
}

inline bool AttackTarget(CEntity issuer, CEntity target, Hash32 tag_hash = 0,
                         float dedup_window_sec = 0.05f) noexcept {
  return IssueTagged(Enum::UnitOrder::AttackTarget, issuer, target, {}, {},
                     tag_hash, Enum::OrderPriority::StandardCast,
                     dedup_window_sec);
}

inline bool
CastTarget(CAbility ab, CEntity issuer, CEntity target, Hash32 tag_hash = 0,
           Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
           float dedup_window_sec = 0.05f) noexcept {
  return IssueTagged(Enum::UnitOrder::CastTarget, issuer, target, {}, ab,
                     tag_hash, prio, dedup_window_sec);
}

inline bool
CastPos(CAbility ab, CEntity issuer, Vector pos, Hash32 tag_hash = 0,
        Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
        float dedup_window_sec = 0.05f) noexcept {
  return IssueTagged(Enum::UnitOrder::CastPosition, issuer, {}, pos, ab,
                     tag_hash, prio, dedup_window_sec);
}

inline bool
CastNoTarget(CAbility ab, CEntity issuer, Hash32 tag_hash = 0,
             Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
             float dedup_window_sec = 0.05f) noexcept {
  return IssueTagged(Enum::UnitOrder::CastNoTarget, issuer, {}, {}, ab,
                     tag_hash, prio, dedup_window_sec);
}

inline bool IsUnderManualOverride(CEntity unit,
                                  Duration window = Duration{0.35f}) noexcept {
  if (!unit.IsValid() || !detail::g_Api ||
      !detail::g_Api->Orders_IsUnderManualOverride)
    return false;
  return detail::g_Api->Orders_IsUnderManualOverride(unit.Id(), window.seconds);
}

inline bool ClaimUnit(CEntity unit, uint64_t owner_token, int32_t priority,
                      Duration duration = Duration{0.25f}) noexcept {
  if (!unit.IsValid() || !detail::g_Api || !detail::g_Api->Orders_ClaimUnit)
    return false;
  return detail::g_Api->Orders_ClaimUnit(unit.Id(), owner_token, priority,
                                         duration.seconds);
}

inline void ReleaseUnit(CEntity unit, uint64_t owner_token) noexcept {
  if (unit.IsValid() && detail::g_Api && detail::g_Api->Orders_ReleaseUnit) {
    detail::g_Api->Orders_ReleaseUnit(unit.Id(), owner_token);
  }
}

inline bool IsUnitClaimedByOther(CEntity unit, uint64_t owner_token) noexcept {
  if (!unit.IsValid() || !detail::g_Api ||
      !detail::g_Api->Orders_IsUnitClaimedByOther)
    return false;
  return detail::g_Api->Orders_IsUnitClaimedByOther(unit.Id(), owner_token);
}

class UnitLeaseGuard {
  CEntity unit_{};
  uint64_t owner_token_ = 0;
  bool acquired_ = false;

public:
  UnitLeaseGuard() noexcept = default;
  UnitLeaseGuard(CEntity unit, uint64_t owner_token, int32_t priority,
                 Duration duration = Duration{0.25f}) noexcept
      : unit_(unit), owner_token_(owner_token) {
    acquired_ = ClaimUnit(unit_, owner_token_, priority, duration);
  }
  UnitLeaseGuard(const UnitLeaseGuard &) = delete;
  UnitLeaseGuard &operator=(const UnitLeaseGuard &) = delete;
  UnitLeaseGuard(UnitLeaseGuard &&other) noexcept
      : unit_(other.unit_), owner_token_(other.owner_token_),
        acquired_(other.acquired_) {
    other.acquired_ = false;
  }
  UnitLeaseGuard &operator=(UnitLeaseGuard &&other) noexcept {
    if (this != &other) {
      Release();
      unit_ = other.unit_;
      owner_token_ = other.owner_token_;
      acquired_ = other.acquired_;
      other.acquired_ = false;
    }
    return *this;
  }
  ~UnitLeaseGuard() noexcept { Release(); }

  bool Acquired() const noexcept { return acquired_; }
  explicit operator bool() const noexcept { return acquired_; }

  void Release() noexcept {
    if (acquired_) {
      ReleaseUnit(unit_, owner_token_);
      acquired_ = false;
    }
  }
};

} // namespace orders

// ==================== 3. Humanizer Server-Side Bounds & Budget Queries
// ====================

namespace Humanizer {

inline bool IsInServerCameraBounds(Vector pos) noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_IsInServerCameraBounds)
             ? detail::g_Api->Humanizer_IsInServerCameraBounds(pos)
             : false;
}

inline Vector GetServerCameraPos() noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_GetServerCameraPos)
             ? detail::g_Api->Humanizer_GetServerCameraPos()
             : Vector{};
}

inline Vector GetServerCursorPos() noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_GetServerCursorPos)
             ? detail::g_Api->Humanizer_GetServerCursorPos()
             : Vector{};
}

inline bool IsSafeTarget(CEntity ent) noexcept {
  return (ent.IsValid() && detail::g_Api &&
          detail::g_Api->Humanizer_IsSafeTarget)
             ? detail::g_Api->Humanizer_IsSafeTarget(ent.Id())
             : false;
}

inline bool IsSafeToCastOrder() noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_IsSafeToCastOrder)
             ? detail::g_Api->Humanizer_IsSafeToCastOrder()
             : false;
}

inline int32_t OrdersCanBeCastedThisTick() noexcept {
  return (detail::g_Api && detail::g_Api->Humanizer_OrdersCanBeCastedThisTick)
             ? detail::g_Api->Humanizer_OrdersCanBeCastedThisTick()
             : 0;
}

} // namespace Humanizer

// ==================== 4. Neutral Camp Boxes ====================

class CCampBox {
  CampBoxInfoAbi data_{};

public:
  constexpr CCampBox() noexcept = default;
  constexpr explicit CCampBox(const CampBoxInfoAbi &abi) noexcept
      : data_(abi) {}

  constexpr uint32_t Id() const noexcept { return data_.id; }
  constexpr Enum::CampTier Tier() const noexcept {
    return static_cast<Enum::CampTier>(data_.tier);
  }
  constexpr Vector Center() const noexcept { return data_.center; }
  constexpr Vector BoxMin() const noexcept { return data_.box_min; }
  constexpr Vector BoxMax() const noexcept { return data_.box_max; }
  constexpr int32_t KnownStacks() const noexcept { return data_.known_stacks; }
  constexpr bool IsKnownClear() const noexcept { return data_.is_known_clear; }
  constexpr bool IsEmpty() const noexcept {
    return data_.is_known_clear || data_.known_stacks == 0;
  }
  constexpr bool IsStacked() const noexcept { return data_.known_stacks > 1; }
  constexpr explicit operator bool() const noexcept { return data_.id != 0u; }

  constexpr bool Contains(Vector pos) const noexcept {
    return pos.x >= data_.box_min.x && pos.x <= data_.box_max.x &&
           pos.y >= data_.box_min.y && pos.y <= data_.box_max.y;
  }

  float DistTo(Vector pos) const noexcept { return data_.center.Dist2D(pos); }
  float DistTo(CEntity ent) const noexcept {
    return ent.IsValid() ? data_.center.Dist2D(ent.GetAbsOrigin()) : 1e9f;
  }
};

namespace Camps {

// COFF-safe core: writes into caller-provided storage, returns count.
inline size_t AllInto(std::span<CCampBox> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Camp_GetBoxes || out.empty())
    return 0;
  CampBoxInfoAbi raw[32]{};
  size_t n = detail::g_Api->Camp_GetBoxes(raw, 32);
  if (n > 32)
    n = 32;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = CCampBox(raw[i]);
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<CCampBox, 32> AllStream() noexcept {
  fn::Vec<CCampBox, 32> s;
  CCampBox buf[32]{};
  const size_t n = AllInto(std::span<CCampBox>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

[[deprecated("Use Camps::AllInto(out) or Camps::AllStream(): shared static "
             "buffer is racy under fn::par")]]
inline std::span<const CCampBox> All() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CCampBox, 32> s_boxes{};
  const size_t n = AllInto(std::span<CCampBox>(s_boxes.data(), 32));
  return {s_boxes.data(), n};
}

// COFF-safe core: writes into caller-provided storage, returns count.
inline size_t InRadiusInto(Vector center, Distance radius,
                           std::span<CCampBox> out) noexcept {
  if (out.empty())
    return 0;
  CCampBox buf[32]{};
  const size_t n = AllInto(std::span<CCampBox>(buf, 32));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].DistTo(center) <= radius.units) {
      out[count++] = buf[i];
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<CCampBox, 32> InRadiusStream(Vector center,
                                            Distance radius) noexcept {
  fn::Vec<CCampBox, 32> s;
  CCampBox buf[32]{};
  const size_t n = InRadiusInto(center, radius, std::span<CCampBox>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

[[deprecated("Use Camps::InRadiusInto(center, radius, out) or "
             "Camps::InRadiusStream(center, radius): shared static buffer is "
             "racy under fn::par")]]
inline std::span<const CCampBox> InRadius(Vector center,
                                          Distance radius) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CCampBox, 32> s_filtered{};
  const size_t n = InRadiusInto(
      center, radius, std::span<CCampBox>(s_filtered.data(), 32));
  return {s_filtered.data(), n};
}

inline fn::Option<CCampBox> NearestUnclear(Vector from) noexcept {
  fn::Option<CCampBox> best{};
  float best_dist = 1e9f;
  CCampBox buf[32]{};
  const size_t n = AllInto(std::span<CCampBox>(buf, 32));
  for (size_t i = 0; i < n; ++i) {
    if (buf[i].IsKnownClear())
      continue;
    float d = buf[i].DistTo(from);
    if (d < best_dist) {
      best_dist = d;
      best = buf[i];
    }
  }
  return best;
}

} // namespace Camps

namespace Camp = Camps;

// ==================== 5. Extended CustomEntities (Bear, Tempest, Venge,
// Tether, Meepo) ====================

namespace CustomEntities {

inline CNPC GetSpiritBear(CEntity owner = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetSpiritBear)
             ? CNPC(detail::g_Api->CustomEntities_GetSpiritBear(owner.Id()))
             : CNPC{};
}

inline CHero GetTempestDouble(CEntity owner = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetTempestDouble)
             ? CHero(detail::g_Api->CustomEntities_GetTempestDouble(owner.Id()))
             : CHero{};
}

inline CHero GetVengeIllusion(CEntity owner = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetVengeIllusion)
             ? CHero(detail::g_Api->CustomEntities_GetVengeIllusion(owner.Id()))
             : CHero{};
}

inline CNPC GetTetheredUnit(CEntity owner = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetTetheredUnit)
             ? CNPC(detail::g_Api->CustomEntities_GetTetheredUnit(owner.Id()))
             : CNPC{};
}

inline int32_t GetMeepoIndex(CEntity hero = {}) noexcept {
  return (detail::g_Api && detail::g_Api->CustomEntities_GetMeepoIndex)
             ? detail::g_Api->CustomEntities_GetMeepoIndex(hero.Id())
             : -1;
}

} // namespace CustomEntities

// ==================== 6. Lane Wave & Clash Intelligence ====================

namespace lane {

// COFF-safe core: writes into caller-provided storage, returns count.
inline size_t WavesInto(std::span<LaneWaveInfoAbi> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Lane_GetWaves || out.empty())
    return 0;
  size_t n = detail::g_Api->Lane_GetWaves(out.data(), out.size());
  if (n > out.size())
    n = out.size();
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<LaneWaveInfoAbi, 32> WavesStream() noexcept {
  fn::Vec<LaneWaveInfoAbi, 32> s;
  s.Reserve(32);
  LaneWaveInfoAbi buf[32]{};
  const size_t n = WavesInto(std::span<LaneWaveInfoAbi>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

[[deprecated("Use lane::WavesInto(out) or lane::WavesStream(): shared static "
             "buffer is racy under fn::par")]]
inline std::span<const LaneWaveInfoAbi> Waves() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<LaneWaveInfoAbi, 32> s_waves{};
  const size_t n =
      WavesInto(std::span<LaneWaveInfoAbi>(s_waves.data(), s_waves.size()));
  return {s_waves.data(), n};
}

// COFF-safe core: writes into caller-provided storage, returns count.
inline size_t WavesInto(Enum::LaneId lane_id,
                        std::span<LaneWaveInfoAbi> out) noexcept {
  if (out.empty())
    return 0;
  LaneWaveInfoAbi buf[32]{};
  const size_t n = WavesInto(std::span<LaneWaveInfoAbi>(buf, 32));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].lane == lane_id) {
      out[count++] = buf[i];
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<LaneWaveInfoAbi, 32>
WavesStream(Enum::LaneId lane_id) noexcept {
  fn::Vec<LaneWaveInfoAbi, 32> s;
  LaneWaveInfoAbi buf[32]{};
  const size_t n =
      WavesInto(lane_id, std::span<LaneWaveInfoAbi>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

[[deprecated("Use lane::WavesInto(lane, out) or lane::WavesStream(lane): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const LaneWaveInfoAbi> Waves(Enum::LaneId lane_id) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<LaneWaveInfoAbi, 32> s_filtered{};
  const size_t n = WavesInto(
      lane_id, std::span<LaneWaveInfoAbi>(s_filtered.data(), 32));
  return {s_filtered.data(), n};
}

inline LaneClashPredictionAbi PredictClash(Enum::LaneId lane_id) noexcept {
  if (!detail::g_Api || !detail::g_Api->Lane_PredictClash) {
    return LaneClashPredictionAbi{.lane = lane_id};
  }
  return detail::g_Api->Lane_PredictClash(lane_id);
}

constexpr Vector MirrorPos(Vector pos) noexcept {
  return {-pos.x, -pos.y, pos.z};
}

} // namespace lane

// ==================== 7. Specialized Entity Wrappers & Static Facades
// ====================

class CBottle : public CItem {
public:
  static constexpr ItemId kId = ItemId::Bottle;
  using CItem::CItem;

  Enum::RuneType RuneType() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Item_GetBottleRuneType)
               ? detail::g_Api->Item_GetBottleRuneType(h_)
               : Enum::RuneType::Invalid;
  }
  bool HasRune() const noexcept {
    return RuneType() != Enum::RuneType::Invalid;
  }
  bool IsEmpty() const noexcept {
    return GetCurrentCharges() <= 0 && !HasRune();
  }
};
static_assert(sizeof(CBottle) == sizeof(CItem) &&
              std::is_trivially_copyable_v<CBottle>);

class CPowerTreads : public CItem {
public:
  static constexpr ItemId kId = ItemId::PowerTreads;
  using CItem::CItem;

  Enum::Attribute Stat() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Item_GetPowerTreadsStat)
               ? detail::g_Api->Item_GetPowerTreadsStat(h_)
               : Enum::Attribute::Strength;
  }
};
static_assert(sizeof(CPowerTreads) == sizeof(CItem) &&
              std::is_trivially_copyable_v<CPowerTreads>);

class CVambrace : public CItem {
public:
  static constexpr ItemId kId = ItemId::Vambrace;
  using CItem::CItem;

  Enum::Attribute Stat() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Item_GetVambraceStat)
               ? detail::g_Api->Item_GetVambraceStat(h_)
               : Enum::Attribute::Strength;
  }
};
static_assert(sizeof(CVambrace) == sizeof(CItem) &&
              std::is_trivially_copyable_v<CVambrace>);

class CTierToken : public CItem {
public:
  static constexpr ItemId kId = ItemId::TierToken;
  using CItem::CItem;

  // COFF-safe core: writes into caller-provided storage, returns count.
  size_t ChoicesInto(std::span<ItemId> out) const noexcept {
    if (!h_.IsValid() || !detail::g_Api ||
        !detail::g_Api->Item_GetTierTokenChoices || out.empty())
      return 0;
    Hash32 raw[8]{};
    size_t n = detail::g_Api->Item_GetTierTokenChoices(h_, raw, 8);
    if (n > 8)
      n = 8;
    if (n > out.size())
      n = out.size();
    for (size_t i = 0; i < n; ++i)
      out[i] = static_cast<ItemId>(raw[i]);
    return n;
  }
  // Value variant: fully caller-owned, no aliasing across calls.
  fn::Vec<ItemId, 8> ChoicesValue() const noexcept {
    fn::Vec<ItemId, 8> s;
    ItemId buf[8]{};
    const size_t n = ChoicesInto(std::span<ItemId>(buf, 8));
    for (size_t i = 0; i < n; ++i)
      s.Push(buf[i]);
    return s;
  }
  [[deprecated("Use ChoicesInto(out) or ChoicesValue(): shared static buffer "
               "is racy under fn::par")]]
  std::span<const ItemId> Choices() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<ItemId, 8> s_choices{};
    const size_t n =
        ChoicesInto(std::span<ItemId>(s_choices.data(), s_choices.size()));
    return {s_choices.data(), n};
  }
};
static_assert(sizeof(CTierToken) == sizeof(CItem) &&
              std::is_trivially_copyable_v<CTierToken>);

class CDrunkenBrawler : public CAbility {
public:
  static constexpr AbilityId kId = AbilityId::BrewmasterDrunkenBrawler;
  using CAbility::CAbility;

  Enum::DrunkenBrawlerState State() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Ability_GetDrunkenBrawlerState)
               ? detail::g_Api->Ability_GetDrunkenBrawlerState(h_)
               : Enum::DrunkenBrawlerState::Earth;
  }
};
static_assert(sizeof(CDrunkenBrawler) == sizeof(CAbility) &&
              std::is_trivially_copyable_v<CDrunkenBrawler>);

class CTower : public CNPC {
public:
  static constexpr UnitClassId kClassId = UnitClassId::Tower;
  using CNPC::CNPC;

  CNPC AttackTarget() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Tower_GetAttackTarget)
               ? CNPC(detail::g_Api->Tower_GetAttackTarget(h_))
               : CNPC{};
  }
  // Backdoor state rides the tower's own modifiers (no new ABI): any of
  // the three `Modifier_BackdoorProtection*` buffs means damage is gated.
  // Example: `if (tower.HasBackdoorProtection()) skip_dive;`
  bool HasBackdoorProtection() const noexcept {
    return *this &&
           (HasModifierById(
                static_cast<Hash32>(BuffId::Modifier_BackdoorProtection)) ||
            HasModifierById(static_cast<Hash32>(
                BuffId::Modifier_BackdoorProtectionActive)) ||
            HasModifierById(static_cast<Hash32>(
                BuffId::Modifier_BackdoorProtectionInBase)));
  }
  // True when this tower is alive, hostile to `unit`, and `unit` stands
  // inside its attack range plus `buffer` (backdoor-checked when
  // `respect_backdoor` is set: a protected tower threatens nothing).
  // Example: `if (tower.Threatens(hero)) kite_out;`
  bool Threatens(const CNPC &unit, Distance buffer = Distance{0.0f},
                 bool respect_backdoor = true) const noexcept {
    if (!*this || !unit || !IsAlive() || !IsEnemy(unit))
      return false;
    if (respect_backdoor && HasBackdoorProtection())
      return false;
    const float rng = static_cast<float>(GetAttackRange());
    if (rng <= 0.0f)
      return false;
    return IsInRange(unit, Distance{rng} + buffer);
  }
};
static_assert(sizeof(CTower) == sizeof(CNPC) &&
              std::is_trivially_copyable_v<CTower>);

inline CDrunkenBrawler CAbility::AsDrunkenBrawler() const noexcept {
  return Is(AbilityId::BrewmasterDrunkenBrawler) ? CDrunkenBrawler(h_)
                                                 : CDrunkenBrawler{};
}
inline CBottle CItem::AsBottle() const noexcept {
  return (IsItem(ItemId::Bottle) || IsItem(ItemId::EmptyBottle)) ? CBottle(h_)
                                                                 : CBottle{};
}
inline CPowerTreads CItem::AsPowerTreads() const noexcept {
  return IsItem(ItemId::PowerTreads) ? CPowerTreads(h_) : CPowerTreads{};
}
inline CVambrace CItem::AsVambrace() const noexcept {
  return IsItem(ItemId::Vambrace) ? CVambrace(h_) : CVambrace{};
}
inline CTierToken CItem::AsTierToken() const noexcept {
  if (!h_.IsValid())
    return {};
  if (IsItem(ItemId::TierToken) || IsItem(ItemId::Tier1Token) ||
      IsItem(ItemId::Tier2Token) || IsItem(ItemId::Tier3Token) ||
      IsItem(ItemId::Tier4Token) || IsItem(ItemId::Tier5Token)) {
    return CTierToken(h_);
  }
  return {};
}
inline CTower CNPC::AsTower() const noexcept {
  return Enum::HasFlag(UnitTypeFlags(), Enum::UnitTypeFlags::Tower) ? CTower(h_)
                                                                    : CTower{};
}

namespace Bottle {
inline Enum::RuneType GetRuneType(const CItem &bottle) noexcept {
  return CBottle(bottle.Id()).RuneType();
}
} // namespace Bottle

namespace PowerTreads {
inline Enum::Attribute GetStat(const CItem &treads) noexcept {
  return CPowerTreads(treads.Id()).Stat();
}
} // namespace PowerTreads

namespace Vambrace {
inline Enum::Attribute GetStat(const CItem &vambrace) noexcept {
  return CVambrace(vambrace.Id()).Stat();
}
} // namespace Vambrace

namespace TierToken {
// COFF-safe core: writes into caller-provided storage, returns count.
inline size_t GetChoicesInto(const CItem &token,
                             std::span<ItemId> out) noexcept {
  return CTierToken(token.Id()).ChoicesInto(out);
}
// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<ItemId, 8> GetChoicesValue(const CItem &token) noexcept {
  return CTierToken(token.Id()).ChoicesValue();
}
[[deprecated("Use TierToken::GetChoicesInto(token, out) or "
             "TierToken::GetChoicesValue(token): shared static buffer is "
             "racy under fn::par")]]
inline std::span<const ItemId> GetChoices(const CItem &token) noexcept {
  return CTierToken(token.Id()).Choices();
}
} // namespace TierToken

namespace DrunkenBrawler {
inline Enum::DrunkenBrawlerState GetState(const CAbility &ability) noexcept {
  return CDrunkenBrawler(ability.Id()).State();
}
} // namespace DrunkenBrawler

namespace Tower {
inline CNPC GetAttackTarget(const CNPC &tower) noexcept {
  return CTower(tower.Id()).AttackTarget();
}
} // namespace Tower

namespace NPC {
inline Enum::UnitTypeFlags GetUnitTypeFlags(const CNPC &npc) noexcept {
  return npc.UnitTypeFlags();
}
inline float GetStateDuration(const CNPC &npc,
                              Enum::ModifierState st) noexcept {
  return npc.StateDuration(st).seconds;
}
inline Vector GetAttachmentPos(const CNPC &npc,
                               Enum::AttachmentId id) noexcept {
  return npc.AttachmentPos(id);
}
inline bool HasScepter(const CNPC &npc) noexcept { return npc.HasScepter(); }
inline bool HasShard(const CNPC &npc) noexcept { return npc.HasShard(); }
inline bool IsInRangeOfShop(const CNPC &npc,
                            Enum::ShopType shop = Enum::ShopType::None,
                            bool specific = false) noexcept {
  return npc.IsInRangeOfShop(shop, specific);
}
inline bool HasState(const CNPC &npc, Enum::ModifierState st) noexcept {
  return npc.HasState(st);
}
inline float GetMana(const CNPC &npc) noexcept { return npc.GetMana(); }
inline float GetMaxMana(const CNPC &npc) noexcept { return npc.GetMaxMana(); }
inline float GetMoveSpeed(const CNPC &npc) noexcept {
  return npc.GetMoveSpeed();
}
inline int32_t GetAttackRange(const CNPC &npc) noexcept {
  return npc.GetAttackRange();
}
inline float GetPhysicalArmor(const CNPC &npc) noexcept {
  return npc.GetPhysicalArmor();
}
inline float GetMagicalResistance(const CNPC &npc) noexcept {
  return npc.GetMagicalResistance();
}
inline CItem GetItemById(const CNPC &npc, ItemId id,
                         bool only_active = true) noexcept {
  return npc.GetItemById(static_cast<Hash32>(id), only_active);
}
inline CAbility GetAbilityById(const CNPC &npc, AbilityId id) noexcept {
  return npc.GetAbilityById(static_cast<Hash32>(id));
}
inline CModifier GetModifierById(const CNPC &npc, BuffId id) noexcept {
  return npc.GetModifierById(static_cast<Hash32>(id));
}
} // namespace NPC

namespace Hero {
inline bool TalentIsLearned(const CHero &hero, int32_t talent_idx) noexcept {
  return hero.TalentIsLearned(talent_idx);
}
inline int32_t GetPlayerID(const CHero &hero) noexcept {
  return hero.PlayerID();
}
inline int32_t GetCurrentLevel(const CHero &hero) noexcept {
  return hero.GetCurrentLevel();
}
} // namespace Hero

namespace Ability {
inline int32_t GetLevel(const CAbility &ab) noexcept { return ab.GetLevel(); }
inline bool IsReady(const CAbility &ab) noexcept { return ab.IsReady(); }
inline bool IsCastable(const CAbility &ab, float mana) noexcept {
  return ab.IsCastable(mana);
}
inline float GetCooldown(const CAbility &ab) noexcept {
  return ab.GetCooldown();
}
inline float GetManaCost(const CAbility &ab) noexcept {
  return ab.GetManaCost();
}
inline float GetCastRange(const CAbility &ab) noexcept {
  return ab.GetCastRange();
}
inline float GetCastPoint(const CAbility &ab) noexcept {
  return ab.GetCastPoint();
}
inline CNPC GetOwnerNPC(const CAbility &ab) noexcept {
  return ab.GetOwnerNPC();
}
} // namespace Ability

namespace Item {
inline int32_t GetCurrentCharges(const CItem &it) noexcept {
  return it.GetCurrentCharges();
}
inline int32_t GetCost(const CItem &it) noexcept { return it.GetCost(); }
inline int32_t Slot(const CItem &it) noexcept { return it.Slot(); }
inline bool IsCombineLocked(const CItem &it) noexcept {
  return it.IsCombineLocked();
}
inline bool IsDisassemblable(const CItem &it) noexcept {
  return it.IsDisassemblable();
}
inline bool IsItemEnabled(const CItem &it) noexcept {
  return it.IsItemEnabled();
}
} // namespace Item

namespace Player {
inline CPlayer Local() noexcept { return Players::Local(); }
inline CPlayer ById(int32_t id) noexcept { return Players::ById(id); }
inline PlayerNeutralInfoAbi GetNeutralInfo(const CPlayer &p) noexcept {
  return p.NeutralInfo();
}
// COFF-safe core: writes into caller-provided storage, returns count.
inline size_t GetSelectedUnitsInto(std::span<CNPC> out) noexcept {
  return Players::Local().SelectedUnitsInto(out);
}
// Value variant: fully caller-owned, no aliasing across calls.
inline UnitStream<CNPC, 64> GetSelectedUnitsStream() noexcept {
  UnitStream<CNPC, 64> s;
  CNPC buf[64]{};
  const size_t n = GetSelectedUnitsInto(std::span<CNPC>(buf, 64));
  for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
  return s;
}
[[deprecated("Use Player::GetSelectedUnitsInto(out) or "
             "Player::GetSelectedUnitsStream(): shared static buffer is racy "
             "under fn::par")]]
inline std::span<const CNPC> GetSelectedUnits() noexcept {
  return Players::Local().SelectedUnits();
}
inline void AddSelectedUnit(const CNPC &unit) noexcept {
  Players::Local().AddSelectedUnit(unit);
}
inline void ClearSelectedUnits() noexcept {
  Players::Local().ClearSelectedUnits();
}
inline CNPC GetQueryUnit() noexcept { return Players::Local().QueryUnit(); }
inline void SetQueryUnit(const CNPC &unit) noexcept {
  Players::Local().SetQueryUnit(unit);
}
} // namespace Player

namespace Engine {
inline void SetQuickBuy(ItemId id, bool reset = true) noexcept {
  if (detail::g_Api && detail::g_Api->Engine_SetQuickBuy) {
    detail::g_Api->Engine_SetQuickBuy(static_cast<Hash32>(id), reset);
  }
}
} // namespace Engine

// ConVar facade lives in dota/engine_io.hpp (single definition point):
// dota::ConVar::{Get*,Set*,Exists,HasChildCommand} accept both Hash32 and
// Enum::ConVarId.

namespace Panorama {
inline bool IsPanelVisible(Enum::PanelId id) noexcept {
  return IsPanelVisible(static_cast<Hash32>(id));
}
inline Rect GetPanelRect(Enum::PanelId id) noexcept {
  return GetPanelRect(static_cast<Hash32>(id));
}
} // namespace Panorama

// ==================== 8. Extended Render v2, MiniMap, Particle, Localizer,
// Chat ====================

namespace Render {

inline void RoundedProgressRect(Vec2 start, Vec2 end, Color col, float pct,
                                float rounding = 4.0f,
                                float thickness = 2.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Render_RoundedProgressRect) {
    detail::g_Api->Render_RoundedProgressRect(start, end, col, pct, rounding,
                                              thickness);
  }
}

inline void ShadowRect(Vec2 start, Vec2 end, Color col, float thickness = 8.0f,
                       float rounding = 4.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Render_ShadowRect) {
    detail::g_Api->Render_ShadowRect(start, end, col, thickness, rounding);
  }
}

inline void ShadowCircle(Vec2 center, float radius, Color col,
                         float thickness = 8.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Render_ShadowCircle) {
    detail::g_Api->Render_ShadowCircle(center, radius, col, thickness);
  }
}

inline void PushClip(Vec2 start, Vec2 end, bool intersect = true) noexcept {
  if (detail::g_Api && detail::g_Api->Render_PushClip) {
    detail::g_Api->Render_PushClip(start, end, intersect);
  }
}

inline void PopClip() noexcept {
  if (detail::g_Api && detail::g_Api->Render_PopClip) {
    detail::g_Api->Render_PopClip();
  }
}

inline void SetGlobalAlpha(float alpha) noexcept {
  if (detail::g_Api && detail::g_Api->Render_SetGlobalAlpha) {
    detail::g_Api->Render_SetGlobalAlpha(alpha);
  }
}

inline void ResetGlobalAlpha() noexcept {
  if (detail::g_Api && detail::g_Api->Render_ResetGlobalAlpha) {
    detail::g_Api->Render_ResetGlobalAlpha();
  }
}

inline void CenteredNotification(std::string_view text,
                                 float duration_sec = 2.5f) noexcept {
  if (detail::g_Api && detail::g_Api->Render_CenteredNotification) {
    detail::g_Api->Render_CenteredNotification(text, duration_sec);
  }
}

inline void CenteredNotification(std::string_view text, Duration dur) noexcept {
  CenteredNotification(text, dur.seconds);
}

class ClipGuard {
  bool active_ = false;

public:
  explicit ClipGuard(Vec2 start, Vec2 end, bool intersect = true) noexcept
      : active_(true) {
    PushClip(start, end, intersect);
  }
  ClipGuard(const ClipGuard &) = delete;
  ClipGuard &operator=(const ClipGuard &) = delete;
  ClipGuard(ClipGuard &&other) noexcept : active_(other.active_) {
    other.active_ = false;
  }
  ~ClipGuard() noexcept {
    if (active_)
      PopClip();
  }
};

class AlphaGuard {
  bool active_ = false;

public:
  explicit AlphaGuard(float alpha) noexcept : active_(true) {
    SetGlobalAlpha(alpha);
  }
  AlphaGuard(const AlphaGuard &) = delete;
  AlphaGuard &operator=(const AlphaGuard &) = delete;
  AlphaGuard(AlphaGuard &&other) noexcept : active_(other.active_) {
    other.active_ = false;
  }
  ~AlphaGuard() noexcept {
    if (active_)
      ResetGlobalAlpha();
  }
};

} // namespace Render

using RenderClipGuard = Render::ClipGuard;
using RenderAlphaGuard = Render::AlphaGuard;

namespace MiniMap {

inline void Ping(Vector world_pos,
                 Enum::PingType type = Enum::PingType::Normal) noexcept {
  if (detail::g_Api && detail::g_Api->MiniMap_Ping) {
    detail::g_Api->MiniMap_Ping(world_pos, type);
  }
}

inline void DrawCircle(Vector world_pos, Color col,
                       float size = 6.0f) noexcept {
  if (detail::g_Api && detail::g_Api->MiniMap_DrawCircle) {
    detail::g_Api->MiniMap_DrawCircle(world_pos, col, size);
  }
}

inline void Line(Vector from, Vector to, Color col,
                 float thickness = 2.0f) noexcept {
  if (detail::g_Api && detail::g_Api->MiniMap_DrawLine) {
    detail::g_Api->MiniMap_DrawLine(from, to, col, thickness);
    return;
  }
  DrawCircle(from, col, thickness);
  DrawCircle(to, col, thickness);
}

inline void DrawHeroIcon(HeroId hero_id, Vector world_pos,
                         Color col = Color::White(),
                         float size = 24.0f) noexcept {
  if (detail::g_Api && detail::g_Api->MiniMap_DrawHeroIcon) {
    detail::g_Api->MiniMap_DrawHeroIcon(static_cast<Hash32>(hero_id), world_pos,
                                        col, size);
  }
}

inline bool IsCursorOnMinimap() noexcept {
  return (detail::g_Api && detail::g_Api->MiniMap_IsCursorOnMinimap)
             ? detail::g_Api->MiniMap_IsCursorOnMinimap()
             : false;
}

inline Vec2 WorldToMinimap(Vector world_pos) noexcept {
  return gui::WorldToMinimap(world_pos);
}
inline Vector MinimapToWorld(Vec2 screen_pt) noexcept {
  return gui::MinimapToWorld(screen_pt);
}

} // namespace MiniMap

namespace Particle {

inline CParticle Create(std::string_view vpcf, Enum::ParticleAttachment attach,
                        CEntity owner = {}) noexcept {
  return CParticle::Create(vpcf, attach, owner);
}

inline void SetControlPoint(int32_t index, int32_t cp, Vector val) noexcept {
  if (index > 0 && detail::g_Api && detail::g_Api->Particle_SetControlPoint) {
    detail::g_Api->Particle_SetControlPoint(index, cp, val);
  }
}

inline void
SetControlPointEnt(int32_t index, int32_t cp, CEntity ent,
                   Enum::ParticleAttachment attach,
                   Enum::AttachmentId attach_id = Enum::AttachmentId::Origin,
                   Vector offset = {}, bool lock_orient = false) noexcept {
  if (index > 0 && detail::g_Api &&
      detail::g_Api->Particle_SetControlPointEnt) {
    detail::g_Api->Particle_SetControlPointEnt(index, cp, ent.Id(), attach,
                                               static_cast<Hash32>(attach_id),
                                               offset, lock_orient);
  }
}

inline void SetShouldDraw(int32_t index, bool should_draw) noexcept {
  if (index > 0 && detail::g_Api && detail::g_Api->Particle_SetShouldDraw) {
    detail::g_Api->Particle_SetShouldDraw(index, should_draw);
  }
}

inline void Destroy(int32_t index) noexcept {
  if (index > 0 && detail::g_Api && detail::g_Api->Particle_Destroy) {
    detail::g_Api->Particle_Destroy(index);
  }
}

} // namespace Particle

namespace GameLocalizer {

inline std::string_view FindToken(Hash32 token_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindToken)
             ? detail::g_Api->Localizer_FindToken(token_hash)
             : std::string_view{};
}

inline std::string_view FindAbilityName(AbilityId id) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindAbilityName)
             ? detail::g_Api->Localizer_FindAbilityName(static_cast<Hash32>(id))
             : std::string_view{};
}

inline std::string_view FindItemName(ItemId id) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindItemName)
             ? detail::g_Api->Localizer_FindItemName(static_cast<Hash32>(id))
             : std::string_view{};
}

inline std::string_view FindNpcName(HeroId id) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindNpcName)
             ? detail::g_Api->Localizer_FindNpcName(static_cast<Hash32>(id))
             : std::string_view{};
}

inline std::string_view FindNpcName(UnitClassId id) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindNpcName)
             ? detail::g_Api->Localizer_FindNpcName(static_cast<Hash32>(id))
             : std::string_view{};
}

} // namespace GameLocalizer

namespace Localizer = GameLocalizer;

namespace Chat {

inline void PrintClient(std::string_view channel,
                        std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Chat_PrintClient) {
    detail::g_Api->Chat_PrintClient(channel, text);
  }
}

inline void Say(std::string_view channel, std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Chat_Say) {
    detail::g_Api->Chat_Say(channel, text);
  }
}

inline void PrintClient(Enum::ChatChannel channel,
                        std::string_view text) noexcept {
  PrintClient(Enum::ChatChannelName(channel), text);
}

inline void Say(Enum::ChatChannel channel, std::string_view text) noexcept {
  Say(Enum::ChatChannelName(channel), text);
}

inline void Roll(int32_t min_val, int32_t max_val) noexcept {
  if (detail::g_Api && detail::g_Api->Chat_Roll) {
    detail::g_Api->Chat_Roll(min_val, max_val);
  }
}

inline void Flip() noexcept {
  if (detail::g_Api && detail::g_Api->Chat_Flip) {
    detail::g_Api->Chat_Flip();
  }
}

} // namespace Chat

} // namespace dota
