#pragma once

#include "dota/data_host.hpp"
#include "dota/entities.hpp"
#include "dota/generated/domain_ids.gen.hpp"
#include "dota/generated/special_kinds.gen.hpp"
#include "dota/special.hpp"
#include "dota/units.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace dota {

// Strongly-typed ability & item base keeping pure 8-byte Handle footprint (0
// vtables, 0 heap allocs)
class CAbilityBase {
protected:
  Handle h_{};

  void SubmitOrder(
      OrderType ord, Handle target_unit, Vec3 target_pos, bool queue,
      int32_t prio = static_cast<int32_t>(Enum::OrderPriority::StandardCast),
      Vec3 vector_dir = {}) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Order_Submit || !h_.IsValid())
      return;
    OrderEvent ev{};
    ev.order = ord;
    ev.issuer = detail::g_Api->Ability_GetOwnerNPC
                    ? detail::g_Api->Ability_GetOwnerNPC(h_)
                    : Handle{};
    ev.ability = h_;
    ev.target_unit = target_unit;
    if constexpr (requires { ev.vector_direction = vector_dir; }) {
      ev.target_pos = target_pos;
      ev.vector_direction = vector_dir;
    } else {
      ev.target_pos = target_pos + vector_dir;
    }
    ev.queue = queue;
    ev.show_effects = true;
    detail::g_Api->Order_Submit(ev, prio, detail::kDefaultOrderTtlMs);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCastAtPos(WorldPos pos, Distance buffer) const noexcept {
    if (!IsCastable())
      return false;
    Distance rng = CastRange();
    if (rng.units > 0.0f) {
      CNPC own = Owner();
      if (own && own.Pos().ValueOr(Vector{}).Dist2D(pos) >
                     rng.units + buffer.units)
        return false;
    }
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCastOnUnit(const CNPC &target, Distance buffer) const noexcept {
    if (!target || !target.IsAlive())
      return false;
    return CanCastAtPos(target.Pos().ValueOr(Vector{}), buffer);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CastAtPredictedImpl(const CNPC &target, Enum::OrderPriority prio,
                           bool queue) const noexcept {
    if (!target || !target.IsAlive() || !IsCastable())
      return false;
    float lead_sec = CastPoint().seconds;
    if (const auto *snap = RawAbility().Snapshot()) {
      float snap_lead = snap->cast_point + snap->delay;
      if (snap_lead > 0.0f)
        lead_sec = snap_lead;
    }
    WorldPos pred_pos = target.PredictPos(Duration{lead_sec}, true);
    if (!CanCastAtPos(pred_pos, kDefaultCastBuffer))
      return false;
    SubmitOrder(OrderType::CastPosition, {},
                Vec3{pred_pos.x, pred_pos.y, pred_pos.z}, queue,
                static_cast<int32_t>(prio));
    return true;
  }

public:
  static constexpr Distance kDefaultCastBuffer{250.0f};

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr explicit CAbilityBase(Handle h = {}) noexcept : h_(h) {}

  constexpr Handle Id() const noexcept { return h_; }
  constexpr explicit operator bool() const noexcept { return h_.IsValid(); }
  constexpr bool operator==(const CAbilityBase &) const noexcept = default;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CAbility RawAbility() const noexcept { return CAbility(h_); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Enum::AbilityBehavior Behavior() const noexcept {
    return RawAbility().Behavior();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasBehavior(Enum::AbilityBehavior flag) const noexcept {
    return HasFlag(Behavior(), flag);
  }
  // What: identity check for generated ability wrappers
  // (abilities::LionFingerOfDeath etc. derive CAbilityBase, not CAbility,
  // so they need the same spelling).
  // Low-level: same NameHash verb as CAbility::Is; no extra cost.
  // Cost: no allocation, no locks.
  // Thread: any tick phase that may read entities.
  // Unit: —
  // Thread level: Any
  // Phase: any tick phase that may read entities.
  // Price: Cheap — no allocation, no locks.
  // Source: —
  // Since: —
  bool Is(AbilityId id) const noexcept { return RawAbility().Is(id); }
  // What: identity check for generated item wrappers (items::Blink etc.
  // derive CAbilityBase through the C*Item bases, not CAbility).
  // Low-level: same NameHash verb as CAbility::IsItem; no extra cost.
  // Cost: no allocation, no locks.
  // Thread: any tick phase that may read entities.
  // Unit: —
  // Thread level: Any
  // Phase: any tick phase that may read entities.
  // Price: Cheap — no allocation, no locks.
  // Source: —
  // Since: —
  bool IsItem(ItemId id) const noexcept { return RawAbility().IsItem(id); }

  // Unit: Damage (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Damage EffectiveDamage(const CNPC &target) const noexcept {
    if (!h_.IsValid() || !target.Id().IsValid() || !detail::g_Api ||
        !detail::g_Api->Traits_CalcEffectiveDamage) {
      return Damage{0.0f};
    }
    return Damage{detail::g_Api->Traits_CalcEffectiveDamage(h_, target.Id())};
  }

  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration EffectiveDisable(const CNPC &target) const noexcept {
    if (!h_.IsValid() || !target.Id().IsValid() || !detail::g_Api ||
        !detail::g_Api->Traits_CalcEffectiveDuration) {
      return Duration{0.0f};
    }
    return Duration{
        detail::g_Api->Traits_CalcEffectiveDuration(h_, target.Id())};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t Level() const noexcept {
    return (detail::g_Api && detail::g_Api->Ability_GetLevel)
               ? detail::g_Api->Ability_GetLevel(h_)
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsLearned() const noexcept { return Level() > 0; }
  // What: канон готовности (A-25: одно имя — Ready; V3-24: IsReady удалён).
  // Low-level: same verdict as CAbility::Ready() (State() == Ready).
  // Cost: same verbs as State(), no allocation, no locks.
  // Thread: game thread, tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, tick phase that may read entities.
  // Price: Costly — same verbs as State(), no allocation, no locks.
  // Source: —
  // Since: —
  bool Ready() const noexcept { return RawAbility().Ready(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsCastable(float owner_mana = -1.0f) const noexcept {
    return (detail::g_Api && detail::g_Api->Ability_IsCastable)
               ? detail::g_Api->Ability_IsCastable(h_, owner_mana)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsChannelling() const noexcept {
    return (detail::g_Api && detail::g_Api->Ability_IsChannelling)
               ? detail::g_Api->Ability_IsChannelling(h_)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsInAbilityPhase() const noexcept {
    return (detail::g_Api && detail::g_Api->Ability_IsInAbilityPhase)
               ? detail::g_Api->Ability_IsInAbilityPhase(h_)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsHidden() const noexcept {
    return (detail::g_Api && detail::g_Api->Ability_IsHidden)
               ? detail::g_Api->Ability_IsHidden(h_)
               : false;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::ToggleState (server)
  // Since: —
  bool IsToggled() const noexcept {
    if (const auto *snap = RawAbility().Snapshot())
      return snap->is_toggled;
#if defined(DOTA_BACKEND_DIRECT)
    // Host-only fast path — канонический detail::raw::ResolveRaw
    // (dota/detail/direct_resolve.hpp; подтянут через entities.hpp только под
    // DOTA_BACKEND_DIRECT, в COFF-сборке его здесь нет).
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTABaseAbility>(
            RawAbility().Id()))
      return p->m_bToggleState();
#endif
    return ReadField<bool>(fields::ToggleState, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline fields::AutoCastState (server)
  // Since: —
  bool IsAutoCastEnabled() const noexcept {
    if (const auto *snap = RawAbility().Snapshot())
      return snap->is_autocast;
#if defined(DOTA_BACKEND_DIRECT)
    // Host-only fast path — канонический detail::raw::ResolveRaw
    // (см. IsToggled выше).
    if (auto *p = detail::raw::ResolveRaw<::sdk::C_DOTABaseAbility>(
            RawAbility().Id()))
      return p->m_bAutoCastState();
#endif
    return ReadField<bool>(fields::AutoCastState, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanUpgrade() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return false;
    if (!detail::g_Api->Hero_GetCurrentLevel ||
        !detail::g_Api->Hero_GetAbilityPoints)
      return false;
    CNPC own = Owner();
    if (!own)
      return false;
    CHero hero(own.Id());
    return hero.GetCurrentLevel() > 0 && hero.GetAbilityPoints() > 0 &&
           Level() < 4;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Upgrade(bool queue = false) const noexcept {
    SubmitOrder(OrderType::TrainAbility, {}, {}, queue);
  }

  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration Cooldown() const noexcept {
    return Duration{(detail::g_Api && detail::g_Api->Ability_GetCooldown)
                        ? detail::g_Api->Ability_GetCooldown(h_)
                        : 0.0f};
  }
  // Instance-level Aghanim's upgrade view (SAM-181, plan_v3 D-17): the same
  // table math as values::AtGains, chained off this handle, e.g.
  // FingerOfDeath().WithScepter().Special(SpecialKey::Damage, 3).
  // What: upgrade view with the scepter gain applied to this ability handle.
  // Low-level: constructs UpgradedAbility from NameHash; no verbs.
  // Cost: no allocation; constant data.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation; constant data.
  // Source: SpecialKey::Damage
  // Since: —
  UpgradedAbility WithScepter() const noexcept {
    return UpgradedAbility(h_, static_cast<AbilityId>(RawAbility().NameHash()),
                           true, false);
  }
  // What: upgrade view with the shard gain applied to this ability handle.
  // Low-level: constructs UpgradedAbility from NameHash; no verbs.
  // Cost: no allocation; constant data.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation; constant data.
  // Source: —
  // Since: —
  UpgradedAbility WithShard() const noexcept {
    return UpgradedAbility(h_, static_cast<AbilityId>(RawAbility().NameHash()),
                           false, true);
  }
  // Live: the owner currently carries this ability's scepter/shard upgrade
  // (no handle or no table delta reads as false).
  // What: whether the owner currently carries this ability's scepter/shard upgrade.
  // Low-level: UpgradedAbility::Upgraded over Ability_GetOwnerNPC and NPC_HasScepter/Shard verbs.
  // Cost: up to three verbs, no allocation.
  // Thread: any tick phase that may read entities.
  // Unit: —
  // Thread level: Any
  // Phase: any tick phase that may read entities.
  // Price: Costly — up to three verbs, no allocation.
  // Source: —
  // Since: —
  bool Upgraded() const noexcept {
    return UpgradedAbility(h_, static_cast<AbilityId>(RawAbility().NameHash()),
                           true, true)
        .Upgraded();
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration CooldownTotal() const noexcept {
    return Duration{(detail::g_Api && detail::g_Api->Ability_GetCooldownTotal)
                        ? detail::g_Api->Ability_GetCooldownTotal(h_)
                        : 0.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t Charges() const noexcept {
    return (detail::g_Api && detail::g_Api->Ability_GetCurrentCharges)
               ? detail::g_Api->Ability_GetCurrentCharges(h_)
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t MaxCharges() const noexcept {
    return (detail::g_Api && detail::g_Api->Ability_GetMaxCharges)
               ? detail::g_Api->Ability_GetMaxCharges(h_)
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasCharge() const noexcept {
    const int32_t max_c = MaxCharges();
    return max_c <= 0 || Charges() > 0;
  }
  // Unit: Mana (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Mana ManaCost() const noexcept {
    return Mana{(detail::g_Api && detail::g_Api->Ability_GetManaCost)
                    ? detail::g_Api->Ability_GetManaCost(h_)
                    : 0.0f};
  }
  // Unit: Distance (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Distance CastRange() const noexcept {
    return Distance{(detail::g_Api && detail::g_Api->Ability_GetCastRange)
                        ? detail::g_Api->Ability_GetCastRange(h_)
                        : 0.0f};
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration CastPoint() const noexcept {
    return Duration{(detail::g_Api && detail::g_Api->Ability_GetCastPoint)
                        ? detail::g_Api->Ability_GetCastPoint(h_)
                        : 0.0f};
  }
  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: kv SpecialKey::AbilityChannelTime (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::Duration (scripts/npc/npc_abilities.txt + npc_items.txt)
  // Since: —
  Duration ChannelTime() const noexcept {
    float t = ReadSpecial<float>(SpecialKey::AbilityChannelTime);
    if (t <= 0.0f)
      t = ReadSpecial<float>(SpecialKey::Duration);
    if (t <= 0.0f) {
      if (const auto *spec =
              host_data::FindAbility(static_cast<AbilityId>(RawAbility().NameHash())))
        t = spec->channel_time;
    }
    return Duration{t > 0.0f ? t : 0.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC Owner() const noexcept {
    return (detail::g_Api && detail::g_Api->Ability_GetOwnerNPC)
               ? CNPC(detail::g_Api->Ability_GetOwnerNPC(h_))
               : CNPC{};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastNoTarget, {}, {}, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(Enum::OrderPriority prio, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastNoTarget, {}, {}, queue,
                static_cast<int32_t>(prio));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(WorldPos pos, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastPosition, {}, Vec3{pos.x, pos.y, pos.z}, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(WorldPos pos, Enum::OrderPriority prio,
            bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastPosition, {}, Vec3{pos.x, pos.y, pos.z}, queue,
                static_cast<int32_t>(prio));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(const CNPC &target, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastTarget, target.Id(),
                Vec3{target.Pos().ValueOr(Vector{})}, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Cast(const CNPC &target, Enum::OrderPriority prio,
            bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastTarget, target.Id(),
                Vec3{target.Pos().ValueOr(Vector{})}, queue,
                static_cast<int32_t>(prio));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CastSmart(const CNPC &target,
                 Enum::OrderPriority prio =
                     Enum::OrderPriority::StandardCast) const noexcept {
    return RawAbility().CastSmart(target, prio);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CastReport Judge(const CNPC &caster) const noexcept {
    return RawAbility().Judge(caster);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CastReport JudgeOn(const CNPC &caster, const CNPC &target,
                     Distance buffer = kDefaultCastBuffer) const noexcept {
    return RawAbility().JudgeOn(caster, target, buffer);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  DamagePacket DealtTo(const CNPC &caster, const CNPC &target) const noexcept {
    return RawAbility().DealtTo(caster, target);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool WillKill(const CNPC &caster, const CNPC &target) const noexcept {
    return RawAbility().WillKill(caster, target);
  }
  // Unit: Distance
  // Thread level: Game
  // Phase: —
  // Price: —
  // Source: kv SpecialKey::Radius
  // Since: —
  float AoeRadius() const noexcept { return RawAbility().AoeRadius(); }
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: —
  // Source: offline fields::DamageType
  // Since: —
  Enum::DamageType DamageTypeOf() const noexcept {
    return RawAbility().DamageTypeOf();
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Enum::TargetTeam TargetTeamOf() const noexcept {
    return RawAbility().TargetTeamOf();
  }
  // Unit: Damage
  // Thread level: Game
  // Phase: —
  // Price: —
  // Source: kv SpecialKey::Damage
  // Since: —
  Damage RawSpellDamage() const noexcept {
    return RawAbility().RawSpellDamage();
  }

  // Типизированное чтение поля (§4.1): только schema::FieldId; hash-каст
  // — один, внутри detail::. Untyped-путь — low::GetField /
  // detail::raw::Get, не метод этого класса.
  template <typename T>
  T ReadField(schema::FieldId id, T fallback = T{}) const noexcept {
    return detail::ReadSchemaFieldByHash<T>(h_, Hash("client"),
                                            static_cast<Hash32>(id), fallback);
  }

  // Typed special read: the C++ type comes from the IR kind table
  // (SpecialType<Key>), same conversion as ReadSpecial<T> below.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <SpecialKey Key>
  SpecialType<Key> Special(int32_t lvl = -1) const noexcept {
    return ReadSpecial<SpecialType<Key>>(Key, lvl);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename T>
  T ReadSpecial(SpecialKey key, int32_t lvl = -1) const noexcept {
    // SAM-84: спешлы сущностей — только из игрового потока.
    ::dota::jobs::ll::assert_main_thread("entity special read off the game thread");
    float raw = detail::g_Api ? detail::g_Api->Data_EvalAbilitySpecial(
                                    h_, static_cast<Hash32>(key), lvl)
                              : 0.0f;
    // Same conversion as Special<T> table sampling (dota/special.hpp).
    return detail::SpecialFromFloat<T>(raw);
  }
};

// Key-generic typed special-value read: exactly one canonical typed accessor
// per SpecialKey is generated into every ability/item class, and this helper
// reaches the same value without naming the class. The C++ type comes from
// SpecialType<Key> (generated/special_kinds.gen.hpp), so a stale dump fails at
// compile time instead of silently returning float.
namespace special {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <SpecialKey Key, typename ObjT>
inline SpecialType<Key> get(const ObjT &obj,
                                           int32_t lvl = -1) noexcept {
  return obj.template ReadSpecial<SpecialType<Key>>(Key, lvl);
}
} // namespace special

// ==================== Compile-time Safe Ability Cast Mixins
// ====================

class CNoTargetAbility : public CAbilityBase {
public:
  using CAbilityBase::CAbilityBase;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanTrigger() const noexcept { return IsCastable(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Trigger(bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastNoTarget, {}, {}, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Trigger(Enum::OrderPriority prio, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastNoTarget, {}, {}, queue,
                static_cast<int32_t>(prio));
  }
};

class CTargetedUnitAbility : public CAbilityBase {
public:
  using CAbilityBase::CAbilityBase;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCastOn(const CNPC &target,
                 Distance buffer = kDefaultCastBuffer) const noexcept {
    return CanCastOnUnit(target, buffer);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastOn(const CNPC &target, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastTarget, target.Id(),
                Vec3{target.Pos().ValueOr(Vector{})}, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastOn(const CNPC &target, Enum::OrderPriority prio,
              bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastTarget, target.Id(),
                Vec3{target.Pos().ValueOr(Vector{})}, queue,
                static_cast<int32_t>(prio));
  }
};

class CTargetedPointAbility : public CAbilityBase {
public:
  using CAbilityBase::CAbilityBase;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCast() const noexcept { return IsCastable(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCastAt(WorldPos pos,
                 Distance buffer = kDefaultCastBuffer) const noexcept {
    return CanCastAtPos(pos, buffer);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastAt(WorldPos pos, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastPosition, {}, Vec3{pos.x, pos.y, pos.z}, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastAt(WorldPos pos, Enum::OrderPriority prio,
              bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastPosition, {}, Vec3{pos.x, pos.y, pos.z}, queue,
                static_cast<int32_t>(prio));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool
  CastAtPredicted(const CNPC &target,
                  Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
                  bool queue = false) const noexcept {
    return CastAtPredictedImpl(target, prio, queue);
  }
};

class CTargetedPointOrUnitAbility : public CAbilityBase {
public:
  using CAbilityBase::CAbilityBase;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCast() const noexcept { return IsCastable(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCastAt(WorldPos pos,
                 Distance buffer = kDefaultCastBuffer) const noexcept {
    return CanCastAtPos(pos, buffer);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCastOn(const CNPC &target,
                 Distance buffer = kDefaultCastBuffer) const noexcept {
    return CanCastOnUnit(target, buffer);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastAt(WorldPos pos, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastPosition, {}, Vec3{pos.x, pos.y, pos.z}, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastAt(WorldPos pos, Enum::OrderPriority prio,
              bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastPosition, {}, Vec3{pos.x, pos.y, pos.z}, queue,
                static_cast<int32_t>(prio));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool
  CastAtPredicted(const CNPC &target,
                  Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
                  bool queue = false) const noexcept {
    return CastAtPredictedImpl(target, prio, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastOn(const CNPC &target, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastTarget, target.Id(),
                Vec3{target.Pos().ValueOr(Vector{})}, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastOn(const CNPC &target, Enum::OrderPriority prio,
              bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastTarget, target.Id(),
                Vec3{target.Pos().ValueOr(Vector{})}, queue,
                static_cast<int32_t>(prio));
  }
};

class CToggleAbility : public CAbilityBase {
public:
  using CAbilityBase::CAbilityBase;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanToggle() const noexcept { return IsCastable(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Toggle(bool queue = false) const noexcept {
    Toggle(Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Toggle(Enum::OrderPriority prio, bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastToggle, {}, {}, queue,
                static_cast<int32_t>(prio));
  }
};

class CVectorTargetAbility : public CAbilityBase {
public:
  using CAbilityBase::CAbilityBase;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanCastVector(WorldPos start,
                     Distance buffer = kDefaultCastBuffer) const noexcept {
    return CanCastAtPos(start, buffer);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastVector(WorldPos start, Vec3 direction,
                  bool queue = false) const noexcept {
    CastVector(start, direction, Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void CastVector(WorldPos start, Vec3 direction, Enum::OrderPriority prio,
                  bool queue = false) const noexcept {
    // Canon: endpoint (start + direction) goes into target_pos, matching
    // CAbility::CastVector; direction is preserved via vector_direction.
    const Vec3 end{start.x + direction.x, start.y + direction.y,
                   start.z + direction.z};
    SubmitOrder(OrderType::VectorTargetPosition, {}, end, queue,
                static_cast<int32_t>(prio), direction);
  }
};

class CAutoCastAbility : public CTargetedUnitAbility {
public:
  using CTargetedUnitAbility::CTargetedUnitAbility;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void ToggleAutoCast(bool queue = false) const noexcept {
    ToggleAutoCast(Enum::OrderPriority::StandardCast, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void ToggleAutoCast(Enum::OrderPriority prio,
                      bool queue = false) const noexcept {
    SubmitOrder(OrderType::CastToggleAuto, {}, {}, queue,
                static_cast<int32_t>(prio));
  }
};

// ==================== Compile-time Safe Item Bases (zero extra size)
// ====================

#define DOTA_ITEM_COMMON_METHODS()                                             \
  int32_t Charges() const noexcept {                                           \
    return (detail::g_Api && detail::g_Api->Item_GetCurrentCharges)            \
               ? detail::g_Api->Item_GetCurrentCharges(h_)                     \
               : 0;                                                            \
  }                                                                            \
  int32_t SecondaryCharges() const noexcept {                                  \
    return (detail::g_Api && detail::g_Api->Item_GetSecondaryCharges)          \
               ? detail::g_Api->Item_GetSecondaryCharges(h_)                   \
               : 0;                                                            \
  }                                                                            \
  int32_t Slot() const noexcept {                                              \
    return (detail::g_Api && detail::g_Api->Item_GetSlot)                      \
               ? detail::g_Api->Item_GetSlot(h_)                               \
               : -1;                                                           \
  }                                                                            \
  bool InActiveSlot() const noexcept { return CItem(h_).InActiveSlot(); }      \
  bool InBackpack() const noexcept { return CItem(h_).InBackpack(); }          \
  bool InStash() const noexcept { return CItem(h_).InStash(); }                \
  bool IsTPScrollSlot() const noexcept { return CItem(h_).IsTPScrollSlot(); }  \
  bool IsNeutralSlot() const noexcept { return CItem(h_).IsNeutralSlot(); }    \
  bool IsItemEnabled() const noexcept {                                        \
    return (detail::g_Api && detail::g_Api->Item_IsItemEnabled)                \
               ? detail::g_Api->Item_IsItemEnabled(h_)                         \
               : false;                                                        \
  }

class CNoTargetItem : public CNoTargetAbility {
public:
  using CNoTargetAbility::CNoTargetAbility;
  DOTA_ITEM_COMMON_METHODS()
};

class CTargetedUnitItem : public CTargetedUnitAbility {
public:
  using CTargetedUnitAbility::CTargetedUnitAbility;
  DOTA_ITEM_COMMON_METHODS()

  bool CanCast() const noexcept { return IsCastable(); }
};

class CTargetedPointItem : public CTargetedPointAbility {
public:
  using CTargetedPointAbility::CTargetedPointAbility;
  DOTA_ITEM_COMMON_METHODS()
};

class CTargetedPointOrUnitItem : public CTargetedPointOrUnitAbility {
public:
  using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
  DOTA_ITEM_COMMON_METHODS()
};

class CToggleItem : public CToggleAbility {
public:
  using CToggleAbility::CToggleAbility;
  DOTA_ITEM_COMMON_METHODS()
};

class CVectorTargetItem : public CVectorTargetAbility {
public:
  using CVectorTargetAbility::CVectorTargetAbility;
  DOTA_ITEM_COMMON_METHODS()
};

class CPassiveItem : public CAbilityBase {
public:
  using CAbilityBase::CAbilityBase;
  DOTA_ITEM_COMMON_METHODS()
};

#undef DOTA_ITEM_COMMON_METHODS

// SAM-90 (ST-11/12): every Handle-only wrapper above stays an 8-byte
// trivially copyable value type without vtable (CObject-derived facades
// keep their 16-byte Handle + module scope and are asserted at their sites).
static_assert(sizeof(CAbilityBase) == sizeof(Handle) &&
              sizeof(CNoTargetAbility) == sizeof(Handle) &&
              sizeof(CTargetedUnitAbility) == sizeof(Handle) &&
              sizeof(CTargetedPointAbility) == sizeof(Handle) &&
              sizeof(CTargetedPointOrUnitAbility) == sizeof(Handle) &&
              sizeof(CToggleAbility) == sizeof(Handle) &&
              sizeof(CVectorTargetAbility) == sizeof(Handle) &&
              sizeof(CAutoCastAbility) == sizeof(Handle) &&
              sizeof(CNoTargetItem) == sizeof(Handle) &&
              sizeof(CTargetedUnitItem) == sizeof(Handle) &&
              sizeof(CTargetedPointItem) == sizeof(Handle) &&
              sizeof(CTargetedPointOrUnitItem) == sizeof(Handle) &&
              sizeof(CToggleItem) == sizeof(Handle) &&
              sizeof(CVectorTargetItem) == sizeof(Handle) &&
              sizeof(CPassiveItem) == sizeof(Handle),
              "Handle-only wrappers must stay 8 bytes");
static_assert(std::is_trivially_copyable_v<CAbilityBase> &&
              std::is_trivially_copyable_v<CNoTargetAbility> &&
              std::is_trivially_copyable_v<CTargetedUnitAbility> &&
              std::is_trivially_copyable_v<CTargetedPointAbility> &&
              std::is_trivially_copyable_v<CTargetedPointOrUnitAbility> &&
              std::is_trivially_copyable_v<CToggleAbility> &&
              std::is_trivially_copyable_v<CVectorTargetAbility> &&
              std::is_trivially_copyable_v<CAutoCastAbility> &&
              std::is_trivially_copyable_v<CNoTargetItem> &&
              std::is_trivially_copyable_v<CTargetedUnitItem> &&
              std::is_trivially_copyable_v<CTargetedPointItem> &&
              std::is_trivially_copyable_v<CTargetedPointOrUnitItem> &&
              std::is_trivially_copyable_v<CToggleItem> &&
              std::is_trivially_copyable_v<CVectorTargetItem> &&
              std::is_trivially_copyable_v<CPassiveItem>,
              "Handle-only wrappers must be trivially copyable (COFF-safe)");
static_assert(!std::is_polymorphic_v<CAbilityBase> &&
              !std::is_polymorphic_v<CNoTargetAbility> &&
              !std::is_polymorphic_v<CTargetedUnitAbility> &&
              !std::is_polymorphic_v<CTargetedPointAbility> &&
              !std::is_polymorphic_v<CTargetedPointOrUnitAbility> &&
              !std::is_polymorphic_v<CToggleAbility> &&
              !std::is_polymorphic_v<CVectorTargetAbility> &&
              !std::is_polymorphic_v<CAutoCastAbility> &&
              !std::is_polymorphic_v<CNoTargetItem> &&
              !std::is_polymorphic_v<CTargetedUnitItem> &&
              !std::is_polymorphic_v<CTargetedPointItem> &&
              !std::is_polymorphic_v<CTargetedPointOrUnitItem> &&
              !std::is_polymorphic_v<CToggleItem> &&
              !std::is_polymorphic_v<CVectorTargetItem> &&
              !std::is_polymorphic_v<CPassiveItem>,
              "Handle-only wrappers must have no vtable");

// Канонический дом особых обёрток (SAM-63 §4.3): перенесено из
// umbrella_parity.hpp. CBottle/CPowerTreads/CVambrace/CTierToken/
// CDrunkenBrawler/CTower + As* + тонкие алиасы (не фасады: каждый метод —
// обозримая обёртка над вербом, без скрытого состояния) — без нового ABI.

class CBottle : public CItem {
public:
  static constexpr ItemId kId = ItemId::Bottle;
  using CItem::CItem;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Enum::RuneType RuneType() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Item_GetBottleRuneType)
               ? detail::g_Api->Item_GetBottleRuneType(h_)
               : Enum::RuneType::Invalid;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasRune() const noexcept {
    return RuneType() != Enum::RuneType::Invalid;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsEmpty() const noexcept {
    return Charges() <= 0 && !HasRune();
  }
};
static_assert(sizeof(CBottle) == sizeof(CItem) &&
              std::is_trivially_copyable_v<CBottle>);

class CPowerTreads : public CItem {
public:
  static constexpr ItemId kId = ItemId::PowerTreads;
  using CItem::CItem;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Vec<ItemId, 8> ChoicesValue() const noexcept {
    fn::Vec<ItemId, 8> s;
    ItemId buf[8]{};
    const size_t n = ChoicesInto(std::span<ItemId>(buf, 8));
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC AttackTarget() const noexcept {
    return (h_.IsValid() && detail::g_Api &&
            detail::g_Api->Tower_GetAttackTarget)
               ? CNPC(detail::g_Api->Tower_GetAttackTarget(h_))
               : CNPC{};
  }
  // Backdoor state rides the tower's own modifiers (no new ABI): any of
  // the three `Modifier_BackdoorProtection*` buffs means damage is gated.
  // Example: `if (tower.HasBackdoorProtection()) skip_dive;`
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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
    const float rng = AttackRange().units;
    if (rng <= 0.0f)
      return false;
    return IsInRange(unit, Distance{rng} + buffer);
  }
};
static_assert(sizeof(CTower) == sizeof(CNPC) &&
              std::is_trivially_copyable_v<CTower>);

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CDrunkenBrawler CAbility::AsDrunkenBrawler() const noexcept {
  return Is(AbilityId::BrewmasterDrunkenBrawler) ? CDrunkenBrawler(h_)
                                                 : CDrunkenBrawler{};
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CBottle CItem::AsBottle() const noexcept {
  return (IsItem(ItemId::Bottle) || IsItem(ItemId::EmptyBottle)) ? CBottle(h_)
                                                                 : CBottle{};
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CPowerTreads CItem::AsPowerTreads() const noexcept {
  return IsItem(ItemId::PowerTreads) ? CPowerTreads(h_) : CPowerTreads{};
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CVambrace CItem::AsVambrace() const noexcept {
  return IsItem(ItemId::Vambrace) ? CVambrace(h_) : CVambrace{};
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CTower CNPC::AsTower() const noexcept {
  return Enum::HasFlag(UnitTypeFlags(), Enum::UnitTypeFlags::Tower) ? CTower(h_)
                                                                    : CTower{};
}

} // namespace dota
