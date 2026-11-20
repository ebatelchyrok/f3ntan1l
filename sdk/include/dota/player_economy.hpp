#pragma once

#include "dota/entities.hpp"

namespace dota {

namespace detail_econ {

inline Handle ResolveLocalHeroHandle() noexcept {
  return (detail::g_Api && detail::g_Api->Heroes_GetLocal)
             ? detail::g_Api->Heroes_GetLocal()
             : Handle{};
}

inline Enum::TeamNum ResolveTeam(Enum::TeamNum team) noexcept {
  if (team != Enum::TeamNum::None)
    return team;
  if (Handle lh = ResolveLocalHeroHandle(); lh.IsValid()) {
    Enum::TeamNum t = CEntity(lh).GetTeamNum();
    if (t != Enum::TeamNum::None)
      return t;
  }
  if (detail::g_Api && detail::g_Api->Player_GetLocalID &&
      detail::g_Api->Player_GetEconomy) {
    int32_t id = detail::g_Api->Player_GetLocalID();
    PlayerEconomyAbi abi{};
    if (id >= 0 && detail::g_Api->Player_GetEconomy(id, &abi)) {
      return abi.team;
    }
  }
  return Enum::TeamNum::None;
}

inline Handle ResolveBuyerHandle(const CNPC &buyer) noexcept {
  if (buyer.Id().IsValid())
    return buyer.Id();
  return ResolveLocalHeroHandle();
}

} // namespace detail_econ

class CPlayer {
  PlayerEconomyAbi econ_{};

public:
  constexpr CPlayer() noexcept = default;
  constexpr explicit CPlayer(const PlayerEconomyAbi &abi) noexcept
      : econ_(abi) {}

  constexpr bool operator==(const CPlayer &o) const noexcept {
    return econ_.player_id == o.econ_.player_id && econ_.hero == o.econ_.hero;
  }
  constexpr bool IsValid() const noexcept { return econ_.player_id >= 0; }
  constexpr explicit operator bool() const noexcept { return IsValid(); }

  constexpr int32_t PlayerID() const noexcept { return econ_.player_id; }
  constexpr Enum::TeamNum Team() const noexcept { return econ_.team; }
  CHero AssignedHero() const noexcept { return CHero(econ_.hero); }
  constexpr const PlayerEconomyAbi &Abi() const noexcept { return econ_; }

  Handle CourierHandle() const noexcept {
    if (!IsValid() || !detail::g_Api || !detail::g_Api->World_GetCouriers)
      return {};
    Handle buf[32]{};
    size_t n = detail::g_Api->World_GetCouriers(buf, 32);
    if (n > 32)
      n = 32;
    Handle team_fallback{};
    for (size_t i = 0; i < n; ++i) {
      CEntity c(buf[i]);
      if (!c)
        continue;
      Handle owner_h = c.GetOwner().Id();
      if (econ_.hero.IsValid() && owner_h == econ_.hero) {
        return buf[i];
      }
      int32_t sole_ctrl = c.ReadSchemaField<int32_t>(
          schema::FieldTrait<schema::FieldId::m_nSoleControllingPlayer>::kHash,
          -1);
      if (sole_ctrl == econ_.player_id) {
        return buf[i];
      }
      if (!team_fallback.IsValid() && !owner_h.IsValid() && sole_ctrl < 0 &&
          econ_.team != Enum::TeamNum::None && c.GetTeamNum() == econ_.team) {
        team_fallback = buf[i];
      }
    }
    return team_fallback;
  }

  constexpr Gold ReliableGold() const noexcept {
    return Gold{econ_.reliable_gold};
  }
  constexpr Gold UnreliableGold() const noexcept {
    return Gold{econ_.unreliable_gold};
  }
  constexpr Gold TotalGold() const noexcept { return Gold{econ_.total_gold}; }
  constexpr Gold NetWorth() const noexcept { return Gold{econ_.net_worth}; }
  constexpr int32_t Kills() const noexcept { return econ_.kills; }
  constexpr int32_t Deaths() const noexcept { return econ_.deaths; }
  constexpr int32_t Assists() const noexcept { return econ_.assists; }
  constexpr int32_t LastHits() const noexcept { return econ_.last_hits; }
  constexpr int32_t Denies() const noexcept { return econ_.denies; }
  constexpr float GPM() const noexcept { return econ_.gpm; }
  constexpr float XPM() const noexcept { return econ_.xpm; }

  Duration RespawnRemaining() const noexcept {
    if (!IsValid())
      return Duration{0.0f};
    CHero h = AssignedHero();
    if (!h || h.IsAlive())
      return Duration{0.0f};
    float respawn_at = h.ReadSchemaField<float>(
        schema::FieldTrait<schema::FieldId::m_flRespawnTime>::kHash, 0.0f);
    if (respawn_at <= 0.0f)
      return Duration{0.0f};
    float now = (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
                    ? detail::g_Api->GameRules_GetGameTime()
                    : 0.0f;
    float rem = respawn_at - now;
    return Duration{rem > 0.0f ? rem : 0.0f};
  }

  constexpr Gold BuybackCost() const noexcept {
    return Gold{econ_.buyback_cost};
  }
  constexpr Duration BuybackCooldown() const noexcept {
    return Duration{econ_.buyback_cooldown > 0.0f ? econ_.buyback_cooldown
                                                  : 0.0f};
  }
  constexpr Gold BuybackSurplus() const noexcept {
    return Gold{econ_.total_gold - econ_.buyback_cost};
  }
  constexpr bool CanBuyback() const noexcept { return econ_.can_buyback; }

  void Buyback() const noexcept {
    if (!IsValid() || !detail::g_Api || !detail::g_Api->Order_Submit)
      return;
    OrderEvent ev{};
    ev.order = OrderType::Buyback;
    ev.issuer = econ_.hero.IsValid() ? econ_.hero
                                     : detail_econ::ResolveLocalHeroHandle();
    ev.int_param = econ_.player_id;
    detail::g_Api->Order_Submit(
        ev, static_cast<int32_t>(Enum::OrderPriority::InstantPhase),
        detail::kDefaultOrderTtlMs);
  }

  std::span<const ItemId> QuickBuyItems() const noexcept {
    DOTA_SCRATCH_TLS std::array<ItemId, 16> s_qb{};
    if (!IsValid() || !detail::g_Api || !detail::g_Api->Player_GetQuickBuy)
      return {};
    Hash32 raw[16]{};
    size_t n =
        detail::g_Api->Player_GetQuickBuy(econ_.player_id, raw, s_qb.size());
    if (n > s_qb.size())
      n = s_qb.size();
    for (size_t i = 0; i < n; ++i) {
      s_qb[i] = static_cast<ItemId>(raw[i]);
    }
    return {s_qb.data(), n};
  }

  PlayerNeutralInfoAbi NeutralInfo() const noexcept {
    PlayerNeutralInfoAbi out{};
    if (!IsValid() || !detail::g_Api || !detail::g_Api->Player_GetNeutralInfo)
      return out;
    detail::g_Api->Player_GetNeutralInfo(econ_.player_id, &out);
    return out;
  }

  std::span<const ItemId> NeutralTrinkets() const noexcept {
    DOTA_SCRATCH_TLS std::array<ItemId, 5> s_trinkets{};
    static_assert(sizeof(ItemId) == sizeof(Hash32));
    static_assert(alignof(ItemId) == alignof(Hash32));
    PlayerNeutralInfoAbi info = NeutralInfo();
    const ItemId *view =
        reinterpret_cast<const ItemId *>(info.selected_trinkets.data());
    for (size_t i = 0; i < s_trinkets.size(); ++i)
      s_trinkets[i] = view[i];
    return {s_trinkets.data(), s_trinkets.size()};
  }

  std::span<const ItemId> NeutralEnhancements() const noexcept {
    DOTA_SCRATCH_TLS std::array<ItemId, 5> s_enhancements{};
    static_assert(sizeof(ItemId) == sizeof(Hash32));
    static_assert(alignof(ItemId) == alignof(Hash32));
    PlayerNeutralInfoAbi info = NeutralInfo();
    const ItemId *view =
        reinterpret_cast<const ItemId *>(info.selected_enhancements.data());
    for (size_t i = 0; i < s_enhancements.size(); ++i)
      s_enhancements[i] = view[i];
    return {s_enhancements.data(), s_enhancements.size()};
  }

  std::span<const ItemId> NeutralTierChoices() const noexcept {
    DOTA_SCRATCH_TLS std::array<ItemId, 4> s_choices{};
    static_assert(sizeof(ItemId) == sizeof(Hash32));
    static_assert(alignof(ItemId) == alignof(Hash32));
    PlayerNeutralInfoAbi info = NeutralInfo();
    const ItemId *view =
        reinterpret_cast<const ItemId *>(info.current_tier_choices.data());
    for (size_t i = 0; i < s_choices.size(); ++i)
      s_choices[i] = view[i];
    return {s_choices.data(), s_choices.size()};
  }

  uint8_t HighestNeutralTier() const noexcept {
    return NeutralInfo().highest_unlocked_tier;
  }

  std::span<const CNPC> SelectedUnits() const noexcept {
    DOTA_SCRATCH_TLS std::array<CNPC, 64> s_sel{};
    if (!detail::g_Api || !detail::g_Api->Player_GetSelectedUnits)
      return {};
    Handle raw[64]{};
    size_t n = detail::g_Api->Player_GetSelectedUnits(raw, s_sel.size());
    if (n > s_sel.size())
      n = s_sel.size();
    for (size_t i = 0; i < n; ++i)
      s_sel[i] = CNPC(raw[i]);
    return {s_sel.data(), n};
  }

  void AddSelectedUnit(const CNPC &unit) const noexcept {
    if (detail::g_Api && detail::g_Api->Player_AddSelectedUnit &&
        unit.IsValid()) {
      detail::g_Api->Player_AddSelectedUnit(unit.Id());
    }
  }

  void ClearSelectedUnits() const noexcept {
    if (detail::g_Api && detail::g_Api->Player_ClearSelectedUnits) {
      detail::g_Api->Player_ClearSelectedUnits();
    }
  }

  CNPC QueryUnit() const noexcept {
    return (detail::g_Api && detail::g_Api->Player_GetQueryUnit)
               ? CNPC(detail::g_Api->Player_GetQueryUnit())
               : CNPC{};
  }

  void SetQueryUnit(const CNPC &unit) const noexcept {
    if (detail::g_Api && detail::g_Api->Player_SetQueryUnit) {
      detail::g_Api->Player_SetQueryUnit(unit.Id());
    }
  }
};

namespace Players {

inline CPlayer ById(int32_t player_id) noexcept {
  if (player_id < 0 || !detail::g_Api || !detail::g_Api->Player_GetEconomy)
    return CPlayer{};
  PlayerEconomyAbi abi{};
  if (detail::g_Api->Player_GetEconomy(player_id, &abi)) {
    return CPlayer(abi);
  }
  return CPlayer{};
}

inline CPlayer OfHero(CHero hero) noexcept {
  if (!hero.IsValid())
    return CPlayer{};
  return ById(hero.PlayerID());
}

inline CPlayer OfHero(CEntity hero) noexcept {
  return OfHero(CHero(hero.Id()));
}

inline CPlayer Local() noexcept {
  if (!detail::g_Api)
    return CPlayer{};
  int32_t id = detail::g_Api->Player_GetLocalID
                   ? detail::g_Api->Player_GetLocalID()
                   : -1;
  Handle lh = detail_econ::ResolveLocalHeroHandle();
  if (id < 0 && lh.IsValid()) {
    id = CHero(lh).PlayerID();
  }
  if (id < 0)
    return CPlayer{};
  if (detail::g_Api->Player_GetEconomy) {
    PlayerEconomyAbi abi{};
    if (detail::g_Api->Player_GetEconomy(id, &abi)) {
      return CPlayer(abi);
    }
  }
  PlayerEconomyAbi fallback{};
  fallback.player_id = id;
  fallback.hero = lh;
  if (lh.IsValid())
    fallback.team = CEntity(lh).GetTeamNum();
  return CPlayer(fallback);
}

inline std::span<const CPlayer> All() noexcept {
  DOTA_SCRATCH_TLS std::array<CPlayer, 24> s_players{};
  if (!detail::g_Api || !detail::g_Api->Player_GetAllEconomies)
    return {};
  PlayerEconomyAbi raw[24]{};
  size_t n = detail::g_Api->Player_GetAllEconomies(raw, s_players.size());
  if (n > s_players.size())
    n = s_players.size();
  for (size_t i = 0; i < n; ++i) {
    s_players[i] = CPlayer(raw[i]);
  }
  return {s_players.data(), n};
}

inline std::span<const CPlayer> Allies() noexcept {
  DOTA_SCRATCH_TLS std::array<CPlayer, 24> s_allies{};
  Enum::TeamNum my_team = detail_econ::ResolveTeam(Enum::TeamNum::None);
  if (my_team == Enum::TeamNum::None)
    return {};
  size_t out_n = 0;
  for (const CPlayer &p : All()) {
    if (p.IsValid() && p.Team() == my_team && out_n < s_allies.size()) {
      s_allies[out_n++] = p;
    }
  }
  return {s_allies.data(), out_n};
}

inline std::span<const CPlayer> Enemies() noexcept {
  DOTA_SCRATCH_TLS std::array<CPlayer, 24> s_enemies{};
  Enum::TeamNum my_team = detail_econ::ResolveTeam(Enum::TeamNum::None);
  if (my_team == Enum::TeamNum::None)
    return {};
  size_t out_n = 0;
  for (const CPlayer &p : All()) {
    if (p.IsValid() && p.Team() != Enum::TeamNum::None && p.Team() != my_team &&
        out_n < s_enemies.size()) {
      s_enemies[out_n++] = p;
    }
  }
  return {s_enemies.data(), out_n};
}

} // namespace Players

namespace Shop {

inline Gold ItemCost(ItemId id) noexcept {
  if (!detail::g_Api || !detail::g_Api->Shop_GetItemCostById)
    return Gold{0};
  int32_t c = detail::g_Api->Shop_GetItemCostById(static_cast<Hash32>(id));
  return Gold{c > 0 ? c : 0};
}

inline bool CanPurchase(ItemId id, CNPC buyer = {}) noexcept {
  if (!detail::g_Api || !detail::g_Api->Shop_CanPurchase)
    return false;
  Handle buyer_h = detail_econ::ResolveBuyerHandle(buyer);
  if (!buyer_h.IsValid())
    return false;
  return detail::g_Api->Shop_CanPurchase(static_cast<Hash32>(id), buyer_h);
}

inline int32_t StockCount(ItemId id,
                          Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->Shop_GetStockCount)
    return 0;
  Enum::TeamNum resolved = detail_econ::ResolveTeam(team);
  return detail::g_Api->Shop_GetStockCount(static_cast<Hash32>(id), resolved);
}

inline bool Purchase(ItemId id, CNPC buyer = {}) noexcept {
  if (id == ItemId{} || !detail::g_Api || !detail::g_Api->Order_Submit)
    return false;
  Handle buyer_h = detail_econ::ResolveBuyerHandle(buyer);
  if (!buyer_h.IsValid())
    return false;
  OrderEvent ev{};
  ev.order = OrderType::PurchaseItem;
  ev.issuer = buyer_h;
  ev.int_param = static_cast<int32_t>(static_cast<uint32_t>(id));
  detail::g_Api->Order_Submit(
      ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast),
      detail::kDefaultOrderTtlMs);
  return true;
}

inline bool PurchaseQuickBuy() noexcept {
  CPlayer local = Players::Local();
  if (!local.IsValid())
    return false;
  CNPC buyer = local.AssignedHero();
  if (!buyer)
    buyer = CNPC(detail_econ::ResolveLocalHeroHandle());
  for (ItemId id : local.QuickBuyItems()) {
    if (id == ItemId{})
      continue;
    if (CanPurchase(id, buyer)) {
      return Purchase(id, buyer);
    }
  }
  return false;
}

} // namespace Shop

class CCourier : public CNPC {
  void CastCourierAbility(AbilityId primary, bool queue,
                          AbilityId fallback = {}) const noexcept {
    if (!h_.IsValid() || !detail::g_Api || !detail::g_Api->Order_Submit)
      return;
    CAbility ab = GetAbilityById(static_cast<Hash32>(primary));
    if (!ab && fallback != AbilityId{}) {
      ab = GetAbilityById(static_cast<Hash32>(fallback));
    }
    OrderEvent ev{};
    ev.order = OrderType::CastNoTarget;
    ev.issuer = h_;
    ev.ability = ab.Id();
    ev.queue = queue;
    ev.show_effects = true;
    if (!ab) {
      ev.int_param = static_cast<int32_t>(static_cast<uint32_t>(primary));
    }
    detail::g_Api->Order_Submit(
        ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast),
        detail::kDefaultOrderTtlMs);
  }

public:
  using CNPC::CNPC;

  Enum::CourierState State() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return Enum::CourierState::Init;
    if (detail::g_Api->Courier_GetState) {
      return detail::g_Api->Courier_GetState(h_);
    }
    return static_cast<Enum::CourierState>(ReadSchemaField<int32_t>(
        schema::FieldTrait<schema::FieldId::m_nCourierState>::kHash, -1));
  }

  bool IsFlying() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return false;
    if (detail::g_Api->Courier_IsFlying) {
      return detail::g_Api->Courier_IsFlying(h_);
    }
    return ReadSchemaField<bool>(
        schema::FieldTrait<schema::FieldId::m_bFlyingCourier>::kHash, false);
  }

  Duration RespawnRemaining() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return Duration{0.0f};
    if (detail::g_Api->Courier_GetRespawnTime) {
      float rem = detail::g_Api->Courier_GetRespawnTime(h_);
      return Duration{rem > 0.0f ? rem : 0.0f};
    }
    float respawn_at = ReadSchemaField<float>(
        schema::FieldTrait<schema::FieldId::m_flRespawnTime>::kHash, 0.0f);
    if (respawn_at <= 0.0f)
      return Duration{0.0f};
    float now = detail::g_Api->GameRules_GetGameTime
                    ? detail::g_Api->GameRules_GetGameTime()
                    : 0.0f;
    float rem = respawn_at - now;
    return Duration{rem > 0.0f ? rem : 0.0f};
  }

  void DeliverItems(bool queue = false) const noexcept {
    CastCourierAbility(AbilityId::CourierTransferItems, queue,
                       AbilityId::CourierTakeStashAndTransferItems);
  }
  void GoToSecretShop(bool queue = false) const noexcept {
    CastCourierAbility(AbilityId::CourierGoToSecretshop, queue);
  }
  void ReturnToBase(bool queue = false) const noexcept {
    CastCourierAbility(AbilityId::CourierReturnToBase, queue);
  }
  void Shield() const noexcept {
    CastCourierAbility(AbilityId::CourierShield, false);
  }
  void Burst() const noexcept {
    CastCourierAbility(AbilityId::CourierBurst, false);
  }
};

namespace Couriers {

inline std::span<const CCourier> All() noexcept {
  DOTA_SCRATCH_TLS std::array<CCourier, 32> s_all{};
  if (!detail::g_Api || !detail::g_Api->World_GetCouriers)
    return {};
  Handle buf[32]{};
  size_t n = detail::g_Api->World_GetCouriers(buf, s_all.size());
  if (n > s_all.size())
    n = s_all.size();
  for (size_t i = 0; i < n; ++i)
    s_all[i] = CCourier(buf[i]);
  return {s_all.data(), n};
}

inline std::span<const CCourier> Allied() noexcept {
  DOTA_SCRATCH_TLS std::array<CCourier, 32> s_allied{};
  Enum::TeamNum my_team = detail_econ::ResolveTeam(Enum::TeamNum::None);
  if (my_team == Enum::TeamNum::None)
    return {};
  size_t out_n = 0;
  for (const CCourier &c : All()) {
    if (c && c.GetTeamNum() == my_team && out_n < s_allied.size()) {
      s_allied[out_n++] = c;
    }
  }
  return {s_allied.data(), out_n};
}

inline CCourier Local() noexcept {
  CPlayer local = Players::Local();
  if (local.IsValid()) {
    Handle ch = local.CourierHandle();
    if (ch.IsValid())
      return CCourier(ch);
  }
  Handle lh = detail_econ::ResolveLocalHeroHandle();
  if (lh.IsValid()) {
    for (const CCourier &c : All()) {
      if (c && c.GetOwner().Id() == lh)
        return c;
    }
    Enum::TeamNum my_team = CEntity(lh).GetTeamNum();
    if (my_team != Enum::TeamNum::None) {
      for (const CCourier &c : All()) {
        if (c && c.GetTeamNum() == my_team)
          return c;
      }
    }
  }
  return CCourier{};
}

} // namespace Couriers

namespace TeamActions {

inline Duration
GlyphCooldown(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetGlyphCooldown)
    return Duration{0.0f};
  float rem =
      detail::g_Api->GameRules_GetGlyphCooldown(detail_econ::ResolveTeam(team));
  return Duration{rem > 0.0f ? rem : 0.0f};
}

inline bool CanUseGlyph() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetGlyphCooldown)
    return false;
  return GlyphCooldown().seconds <= 0.0f;
}

inline void UseGlyph() noexcept {
  if (!detail::g_Api || !detail::g_Api->Order_Submit)
    return;
  OrderEvent ev{};
  ev.order = OrderType::Glyph;
  ev.issuer = detail_econ::ResolveLocalHeroHandle();
  detail::g_Api->Order_Submit(
      ev, static_cast<int32_t>(Enum::OrderPriority::InstantPhase),
      detail::kDefaultOrderTtlMs);
}

inline Duration
ScanCooldown(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetScanCooldown)
    return Duration{0.0f};
  float rem =
      detail::g_Api->GameRules_GetScanCooldown(detail_econ::ResolveTeam(team));
  return Duration{rem > 0.0f ? rem : 0.0f};
}

inline int32_t ScanCharges(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetScanCharges)
    return 0;
  int32_t c =
      detail::g_Api->GameRules_GetScanCharges(detail_econ::ResolveTeam(team));
  return c > 0 ? c : 0;
}

inline bool CanUseScan() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetScanCooldown ||
      !detail::g_Api->GameRules_GetScanCharges) {
    return false;
  }
  return ScanCharges() > 0 && ScanCooldown().seconds <= 0.0f;
}

inline void UseScan(WorldPos pos) noexcept {
  if (!detail::g_Api || !detail::g_Api->Order_Submit)
    return;
  OrderEvent ev{};
  ev.order = OrderType::Radar;
  ev.issuer = detail_econ::ResolveLocalHeroHandle();
  ev.target_pos = Vec3{pos.x, pos.y, pos.z};
  detail::g_Api->Order_Submit(
      ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast),
      detail::kDefaultOrderTtlMs);
}

} // namespace TeamActions

} // namespace dota
