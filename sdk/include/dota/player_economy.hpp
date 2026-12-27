#pragma once

#include "dota/entities.hpp"
#include "dota/player_resource_abi.hpp"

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
    Enum::TeamNum t = CEntity(lh).Team();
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
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept { return econ_.player_id >= 0; }
  constexpr explicit operator bool() const noexcept { return IsValid(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t PlayerID() const noexcept { return econ_.player_id; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Enum::TeamNum Team() const noexcept { return econ_.team; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CHero AssignedHero() const noexcept { return CHero(econ_.hero); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const PlayerEconomyAbi &Abi() const noexcept { return econ_; }

  // Identity record for this player (team, name hash, SteamID64, bot/HLTV).
  // A zeroed record with has_identity == false means the host only knows the
  // economy/team data: name_hash/xuid/userid are never synthesized.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  PlayerInfoAbi Info() const noexcept {
    PlayerInfoAbi out{};
    if (!IsValid() || !detail::g_Api || !detail::g_Api->Player_GetPlayerInfo)
      return out;
    detail::g_Api->Player_GetPlayerInfo(econ_.player_id, &out);
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  PlayerResourceStatsAbi ResourceStats() const noexcept {
    PlayerResourceStatsAbi out{};
    if (!IsValid() || !detail::g_Api || !detail::g_Api->Player_GetResourceStats)
      return out;
    detail::g_Api->Player_GetResourceStats(econ_.player_id, &out);
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsTeamPlayer() const noexcept {
    return IsValid() && Team() != Enum::TeamNum::None;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  std::string_view PlayerName() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Identity)
               ? stats.name
               : std::string_view{};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool FullyJoined() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Identity) &&
           stats.fully_joined;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsFakeClient() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Identity) &&
           stats.fake_client;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsBroadcaster() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Identity) &&
           stats.broadcaster;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint32_t BroadcasterChannel() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Identity)
               ? stats.broadcaster_channel
               : 0u;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint32_t BroadcasterChannelSlot() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Identity)
               ? stats.broadcaster_channel_slot
               : 0u;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t ConnectionState() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Identity)
               ? stats.connection_state
               : 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool CanRepick() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Draft) &&
           stats.can_repick;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool HasRandomed() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Draft) &&
           stats.has_randomed;
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold CustomBuybackCost() const noexcept {
    const auto stats = ResourceStats();
    return Gold{HasPlayerResourceStatValid(stats.valid_mask,
                                           PlayerResourceStatValid::Draft)
                    ? stats.custom_buyback_cost
                    : 0};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t SelectedHeroID() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Draft)
               ? stats.selected_hero_id
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t TeamSlot() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Draft)
               ? stats.team_slot
               : -1;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t LastHitStreak() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Scoreboard)
               ? stats.last_hit_streak
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t LastHitMultikill() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Scoreboard)
               ? stats.last_hit_multikill
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t NearbyCreepDeaths() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Scoreboard)
               ? stats.nearby_creep_deaths
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t ClaimedDenies() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Scoreboard)
               ? stats.claimed_denies
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t ClaimedMisses() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Scoreboard)
               ? stats.claimed_misses
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t Misses() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Scoreboard)
               ? stats.misses
               : 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Healing() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Utility)
               ? stats.healing
               : 0.0f;
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration Stuns() const noexcept {
    const auto stats = ResourceStats();
    return Duration{HasPlayerResourceStatValid(stats.valid_mask,
                                               PlayerResourceStatValid::Utility)
                        ? stats.stuns
                        : 0.0f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t TowerKills() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Utility)
               ? stats.tower_kills
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t RoshanKills() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Utility)
               ? stats.roshan_kills
               : 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t RunePickups() const noexcept {
    const auto stats = ResourceStats();
    return HasPlayerResourceStatValid(stats.valid_mask,
                                      PlayerResourceStatValid::Utility)
               ? stats.rune_pickups
               : 0;
  }

  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold GoldSpentOnSupport() const noexcept {
    const auto stats = ResourceStats();
    return Gold{HasPlayerResourceStatValid(stats.valid_mask,
                                           PlayerResourceStatValid::Spending)
                    ? stats.gold_spent_on_support
                    : 0};
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold GoldSpentOnConsumables() const noexcept {
    const auto stats = ResourceStats();
    return Gold{HasPlayerResourceStatValid(stats.valid_mask,
                                           PlayerResourceStatValid::Spending)
                    ? stats.gold_spent_on_consumables
                    : 0};
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold GoldSpentOnItems() const noexcept {
    const auto stats = ResourceStats();
    return Gold{HasPlayerResourceStatValid(stats.valid_mask,
                                           PlayerResourceStatValid::Spending)
                    ? stats.gold_spent_on_items
                    : 0};
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold GoldSpentOnBuybacks() const noexcept {
    const auto stats = ResourceStats();
    return Gold{HasPlayerResourceStatValid(stats.valid_mask,
                                           PlayerResourceStatValid::Spending)
                    ? stats.gold_spent_on_buybacks
                    : 0};
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold GoldLostToDeath() const noexcept {
    const auto stats = ResourceStats();
    return Gold{HasPlayerResourceStatValid(stats.valid_mask,
                                           PlayerResourceStatValid::Spending)
                    ? stats.gold_lost_to_death
                    : 0};
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Gold TotalGoldSpent() const noexcept {
    const auto stats = ResourceStats();
    if (!HasPlayerResourceStatValid(stats.valid_mask,
                                    PlayerResourceStatValid::Spending))
      return {};
    return Gold{stats.gold_spent_on_support + stats.gold_spent_on_consumables +
                stats.gold_spent_on_items + stats.gold_spent_on_buybacks};
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Duration CustomBuybackCooldown() const noexcept {
    const auto stats = ResourceStats();
    return Duration{HasPlayerResourceStatValid(
                        stats.valid_mask, PlayerResourceStatValid::Spending)
                        ? stats.custom_buyback_cooldown
                        : 0.0f};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  int32_t KillsDoneToHero(int32_t opposing_team_member) const noexcept {
    const auto stats = ResourceStats();
    if (!HasPlayerResourceStatValid(stats.valid_mask,
                                    PlayerResourceStatValid::KillMatrix) ||
        opposing_team_member < 0 || opposing_team_member >= 24)
      return 0;
    return stats.kills_per_opposing_team_member[opposing_team_member];
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nSoleControllingPlayer (server)
  // Since: —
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
      Handle owner_h = c.Owner().Id();
      if (econ_.hero.IsValid() && owner_h == econ_.hero) {
        return buf[i];
      }
      int32_t sole_ctrl = c.ReadField<int32_t>(
          schema::FieldId::m_nSoleControllingPlayer, -1);
      if (sole_ctrl == econ_.player_id) {
        return buf[i];
      }
      if (!team_fallback.IsValid() && !owner_h.IsValid() && sole_ctrl < 0 &&
          econ_.team != Enum::TeamNum::None && c.Team() == econ_.team) {
        team_fallback = buf[i];
      }
    }
    return team_fallback;
  }

  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Gold ReliableGold() const noexcept {
    return Gold{econ_.reliable_gold};
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Gold UnreliableGold() const noexcept {
    return Gold{econ_.unreliable_gold};
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Gold TotalGold() const noexcept { return Gold{econ_.total_gold}; }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Gold NetWorth() const noexcept { return Gold{econ_.net_worth}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t Kills() const noexcept { return econ_.kills; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t Deaths() const noexcept { return econ_.deaths; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t Assists() const noexcept { return econ_.assists; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t LastHits() const noexcept { return econ_.last_hits; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t Denies() const noexcept { return econ_.denies; }
  constexpr float GPM() const noexcept { return econ_.gpm; }
  constexpr float XPM() const noexcept { return econ_.xpm; }

  // Provenance: which of the fields above came from a resolved schema read on
  // the tick that produced this record. A value without its bit is unknown in
  // this build, not zero.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t ValidMask() const noexcept { return econ_.valid_mask; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool HasValid(EconomyValid bit) const noexcept {
    return HasEconomyValid(econ_.valid_mask, bit);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t Level() const noexcept { return econ_.level; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t Streak() const noexcept { return econ_.streak; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t RespawnSeconds() const noexcept {
    return econ_.respawn_seconds;
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Gold TotalEarnedGold() const noexcept {
    return Gold{econ_.total_earned_gold};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr int32_t TotalEarnedXP() const noexcept {
    return econ_.total_earned_xp;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float HeroDamage() const noexcept { return econ_.hero_damage; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float TowerDamage() const noexcept { return econ_.tower_damage; }

  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flRespawnTime (server)
  // Since: —
  Duration RespawnRemaining() const noexcept {
    if (!IsValid())
      return Duration{0.0f};
    CHero h = AssignedHero();
    if (!h || h.IsAlive())
      return Duration{0.0f};
    float respawn_at =
        h.ReadField<float>(schema::FieldId::m_flRespawnTime, 0.0f);
    if (respawn_at <= 0.0f)
      return Duration{0.0f};
    float now = (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
                    ? detail::g_Api->GameRules_GetGameTime()
                    : 0.0f;
    float rem = respawn_at - now;
    return Duration{rem > 0.0f ? rem : 0.0f};
  }

  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Gold BuybackCost() const noexcept {
    return Gold{econ_.buyback_cost};
  }
  // Unit: Duration (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Duration BuybackCooldown() const noexcept {
    return Duration{econ_.buyback_cooldown > 0.0f ? econ_.buyback_cooldown
                                                  : 0.0f};
  }
  // Unit: Gold (тип возврата)
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Gold BuybackSurplus() const noexcept {
    return Gold{econ_.total_gold - econ_.buyback_cost};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool CanBuyback() const noexcept { return econ_.can_buyback; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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

  // COFF-safe core: writes into caller-provided storage, returns count.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t QuickBuyItemsInto(std::span<ItemId> out) const noexcept {
    if (!IsValid() || !detail::g_Api || !detail::g_Api->Player_GetQuickBuy ||
        out.empty())
      return 0;
    Hash32 raw[16]{};
    size_t n = detail::g_Api->Player_GetQuickBuy(econ_.player_id, raw, 16);
    if (n > 16)
      n = 16;
    if (n > out.size())
      n = out.size();
    for (size_t i = 0; i < n; ++i) {
      out[i] = static_cast<ItemId>(raw[i]);
    }
    return n;
  }
  // Value variant: fully caller-owned, no aliasing across calls.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Vec<ItemId, 16> QuickBuyItemsValue() const noexcept {
    fn::Vec<ItemId, 16> s;
    ItemId buf[16]{};
    const size_t n = QuickBuyItemsInto(std::span<ItemId>(buf, 16));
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
  [[deprecated("Use QuickBuyItemsInto(out) or QuickBuyItemsValue(): shared "
               "static buffer is racy under fn::par")]]
  std::span<const ItemId> QuickBuyItems() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<ItemId, 16> s_qb{};
    const size_t n =
        QuickBuyItemsInto(std::span<ItemId>(s_qb.data(), s_qb.size()));
    return {s_qb.data(), n};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  PlayerNeutralInfoAbi NeutralInfo() const noexcept {
    PlayerNeutralInfoAbi out{};
    if (!IsValid() || !detail::g_Api || !detail::g_Api->Player_GetNeutralInfo)
      return out;
    detail::g_Api->Player_GetNeutralInfo(econ_.player_id, &out);
    return out;
  }

  // COFF-safe cores: write into caller-provided storage, return count.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t NeutralTrinketsInto(std::span<ItemId> out) const noexcept {
    static_assert(sizeof(ItemId) == sizeof(Hash32));
    static_assert(alignof(ItemId) == alignof(Hash32));
    if (out.empty())
      return 0;
    PlayerNeutralInfoAbi info = NeutralInfo();
    const ItemId *view =
        reinterpret_cast<const ItemId *>(info.selected_trinkets.data());
    size_t n = info.selected_trinkets.size();
    if (n > out.size())
      n = out.size();
    for (size_t i = 0; i < n; ++i)
      out[i] = view[i];
    return n;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t NeutralEnhancementsInto(std::span<ItemId> out) const noexcept {
    static_assert(sizeof(ItemId) == sizeof(Hash32));
    static_assert(alignof(ItemId) == alignof(Hash32));
    if (out.empty())
      return 0;
    PlayerNeutralInfoAbi info = NeutralInfo();
    const ItemId *view =
        reinterpret_cast<const ItemId *>(info.selected_enhancements.data());
    size_t n = info.selected_enhancements.size();
    if (n > out.size())
      n = out.size();
    for (size_t i = 0; i < n; ++i)
      out[i] = view[i];
    return n;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t NeutralTierChoicesInto(std::span<ItemId> out) const noexcept {
    static_assert(sizeof(ItemId) == sizeof(Hash32));
    static_assert(alignof(ItemId) == alignof(Hash32));
    if (out.empty())
      return 0;
    PlayerNeutralInfoAbi info = NeutralInfo();
    const ItemId *view =
        reinterpret_cast<const ItemId *>(info.current_tier_choices.data());
    size_t n = info.current_tier_choices.size();
    if (n > out.size())
      n = out.size();
    for (size_t i = 0; i < n; ++i)
      out[i] = view[i];
    return n;
  }
  // Value variants: fully caller-owned, no aliasing across calls.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::Vec<ItemId, 5> NeutralTrinketsValue() const noexcept {
    fn::Vec<ItemId, 5> s;
    ItemId buf[5]{};
    const size_t n = NeutralTrinketsInto(std::span<ItemId>(buf, 5));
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
  fn::Vec<ItemId, 5> NeutralEnhancementsValue() const noexcept {
    fn::Vec<ItemId, 5> s;
    ItemId buf[5]{};
    const size_t n = NeutralEnhancementsInto(std::span<ItemId>(buf, 5));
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
  fn::Vec<ItemId, 4> NeutralTierChoicesValue() const noexcept {
    fn::Vec<ItemId, 4> s;
    ItemId buf[4]{};
    const size_t n = NeutralTierChoicesInto(std::span<ItemId>(buf, 4));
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
  [[deprecated("Use NeutralTrinketsInto(out) or NeutralTrinketsValue(): "
               "shared static buffer is racy under fn::par")]]
  std::span<const ItemId> NeutralTrinkets() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<ItemId, 5> s_trinkets{};
    const size_t n =
        NeutralTrinketsInto(std::span<ItemId>(s_trinkets.data(), 5));
    return {s_trinkets.data(), n};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use NeutralEnhancementsInto(out) or "
               "NeutralEnhancementsValue(): shared static buffer is racy "
               "under fn::par")]]
  std::span<const ItemId> NeutralEnhancements() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<ItemId, 5> s_enhancements{};
    const size_t n =
        NeutralEnhancementsInto(std::span<ItemId>(s_enhancements.data(), 5));
    return {s_enhancements.data(), n};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use NeutralTierChoicesInto(out) or "
               "NeutralTierChoicesValue(): shared static buffer is racy "
               "under fn::par")]]
  std::span<const ItemId> NeutralTierChoices() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<ItemId, 4> s_choices{};
    const size_t n =
        NeutralTierChoicesInto(std::span<ItemId>(s_choices.data(), 4));
    return {s_choices.data(), n};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  uint8_t HighestNeutralTier() const noexcept {
    return NeutralInfo().highest_unlocked_tier;
  }

  // COFF-safe core: writes into caller-provided storage, returns count.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t SelectedUnitsInto(std::span<CNPC> out) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Player_GetSelectedUnits ||
        out.empty())
      return 0;
    Handle raw[64]{};
    size_t n = detail::g_Api->Player_GetSelectedUnits(raw, 64);
    if (n > 64)
      n = 64;
    if (n > out.size())
      n = out.size();
    for (size_t i = 0; i < n; ++i)
      out[i] = CNPC(raw[i]);
    return n;
  }
  // Value variant: fully caller-owned, no aliasing across calls.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  UnitStream<CNPC, 64> SelectedUnitsStream() const noexcept;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  [[deprecated("Use SelectedUnitsInto(out) or SelectedUnitsStream(): shared "
               "static buffer is racy under fn::par")]]
  std::span<const CNPC> SelectedUnits() const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<CNPC, 64> s_sel{};
    const size_t n =
        SelectedUnitsInto(std::span<CNPC>(s_sel.data(), s_sel.size()));
    return {s_sel.data(), n};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void AddSelectedUnit(const CNPC &unit) const noexcept {
    if (detail::g_Api && detail::g_Api->Player_AddSelectedUnit &&
        unit.IsValid()) {
      detail::g_Api->Player_AddSelectedUnit(unit.Id());
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void ClearSelectedUnits() const noexcept {
    if (detail::g_Api && detail::g_Api->Player_ClearSelectedUnits) {
      detail::g_Api->Player_ClearSelectedUnits();
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  CNPC QueryUnit() const noexcept {
    return (detail::g_Api && detail::g_Api->Player_GetQueryUnit)
               ? CNPC(detail::g_Api->Player_GetQueryUnit())
               : CNPC{};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetQueryUnit(const CNPC &unit) const noexcept {
    if (detail::g_Api && detail::g_Api->Player_SetQueryUnit) {
      detail::g_Api->Player_SetQueryUnit(unit.Id());
    }
  }
};

namespace Players {

// Per-tick provenance for the live economy/team readers. Zero counters mean
// the corresponding source was absent (no match, no entity, schema field
// missing), never that a value is zero.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline EconomyDiagnosticsAbi Diagnostics() noexcept {
  EconomyDiagnosticsAbi out{};
  if (!detail::g_Api || !detail::g_Api->Player_GetEconomyDiagnostics)
    return out;
  detail::g_Api->Player_GetEconomyDiagnostics(&out);
  return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CPlayer ById(int32_t player_id) noexcept {
  if (player_id < 0 || !detail::g_Api || !detail::g_Api->Player_GetEconomy)
    return CPlayer{};
  PlayerEconomyAbi abi{};
  if (detail::g_Api->Player_GetEconomy(player_id, &abi)) {
    return CPlayer(abi);
  }
  return CPlayer{};
}

// COFF-safe value query: never returns a dangling reference or shared buffer.
// `has_identity == false` with a valid team means only economy data exists.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline PlayerInfoAbi Info(int32_t player_id) noexcept {
  PlayerInfoAbi out{};
  if (player_id < 0 || !detail::g_Api || !detail::g_Api->Player_GetPlayerInfo)
    return out;
  detail::g_Api->Player_GetPlayerInfo(player_id, &out);
  return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CPlayer OfHero(CHero hero) noexcept {
  if (!hero.IsValid())
    return CPlayer{};
  return ById(hero.PlayerID());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CPlayer OfHero(CEntity hero) noexcept {
  return OfHero(CHero(hero.Id()));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
    fallback.team = CEntity(lh).Team();
  return CPlayer(fallback);
}

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t AllInto(std::span<CPlayer> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Player_GetAllEconomies || out.empty())
    return 0;
  PlayerEconomyAbi raw[24]{};
  size_t n = detail::g_Api->Player_GetAllEconomies(raw, 24);
  if (n > 24)
    n = 24;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i) {
    out[i] = CPlayer(raw[i]);
  }
  return n;
}

// Value variants: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<CPlayer, 24> AllStream() noexcept {
  fn::Vec<CPlayer, 24> s;
  CPlayer buf[24]{};
  const size_t n = AllInto(std::span<CPlayer>(buf, 24));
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
inline size_t AlliesInto(std::span<CPlayer> out) noexcept {
  Enum::TeamNum my_team = detail_econ::ResolveTeam(Enum::TeamNum::None);
  if (my_team == Enum::TeamNum::None || out.empty())
    return 0;
  CPlayer buf[24]{};
  const size_t n = AllInto(std::span<CPlayer>(buf, 24));
  size_t out_n = 0;
  for (size_t i = 0; i < n && out_n < out.size(); ++i) {
    if (buf[i].IsValid() && buf[i].Team() == my_team) {
      out[out_n++] = buf[i];
    }
  }
  return out_n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<CPlayer, 24> AlliesStream() noexcept {
  fn::Vec<CPlayer, 24> s;
  CPlayer buf[24]{};
  const size_t n = AlliesInto(std::span<CPlayer>(buf, 24));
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
inline size_t EnemiesInto(std::span<CPlayer> out) noexcept {
  Enum::TeamNum my_team = detail_econ::ResolveTeam(Enum::TeamNum::None);
  if (my_team == Enum::TeamNum::None || out.empty())
    return 0;
  CPlayer buf[24]{};
  const size_t n = AllInto(std::span<CPlayer>(buf, 24));
  size_t out_n = 0;
  for (size_t i = 0; i < n && out_n < out.size(); ++i) {
    if (buf[i].IsValid() && buf[i].Team() != Enum::TeamNum::None &&
        buf[i].Team() != my_team) {
      out[out_n++] = buf[i];
    }
  }
  return out_n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<CPlayer, 24> EnemiesStream() noexcept {
  fn::Vec<CPlayer, 24> s;
  CPlayer buf[24]{};
  const size_t n = EnemiesInto(std::span<CPlayer>(buf, 24));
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
[[deprecated("Use Players::AllInto(out) or Players::AllStream(): shared "
             "static buffer is racy under fn::par")]]
inline std::span<const CPlayer> All() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CPlayer, 24> s_players{};
  CPlayer buf[24]{};
  const size_t n = AllInto(std::span<CPlayer>(buf, 24));
  for (size_t i = 0; i < n; ++i)
    s_players[i] = buf[i];
  return {s_players.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use Players::AlliesInto(out) or Players::AlliesStream(): shared "
             "static buffer is racy under fn::par")]]
inline std::span<const CPlayer> Allies() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CPlayer, 24> s_allies{};
  const size_t n =
      AlliesInto(std::span<CPlayer>(s_allies.data(), s_allies.size()));
  return {s_allies.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use Players::EnemiesInto(out) or Players::EnemiesStream(): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const CPlayer> Enemies() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CPlayer, 24> s_enemies{};
  const size_t n =
      EnemiesInto(std::span<CPlayer>(s_enemies.data(), s_enemies.size()));
  return {s_enemies.data(), n};
}

} // namespace Players

// Канонический дом плоского фасада Player (SAM-63 §4.3): перенесено из
// umbrella_parity.hpp. Тонкие обёртки поверх CPlayer/Players, без нового ABI.
namespace Player {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CPlayer Local() noexcept { return Players::Local(); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CPlayer ById(int32_t id) noexcept { return Players::ById(id); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline PlayerNeutralInfoAbi GetNeutralInfo(const CPlayer &p) noexcept {
  return p.NeutralInfo();
}
// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t GetSelectedUnitsInto(std::span<CNPC> out) noexcept {
  return Players::Local().SelectedUnitsInto(out);
}
// Value variant: fully caller-owned, no aliasing across calls.
// Определение — в dota/query.hpp (там полны UnitStream и CPlayer).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UnitStream<CNPC, 64> GetSelectedUnitsStream() noexcept;
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use Player::GetSelectedUnitsInto(out) or "
             "Player::GetSelectedUnitsStream(): shared static buffer is racy "
             "under fn::par")]]
inline std::span<const CNPC> GetSelectedUnits() noexcept {
  return Players::Local().SelectedUnits();
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void AddSelectedUnit(const CNPC &unit) noexcept {
  Players::Local().AddSelectedUnit(unit);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ClearSelectedUnits() noexcept {
  Players::Local().ClearSelectedUnits();
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CNPC GetQueryUnit() noexcept { return Players::Local().QueryUnit(); }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetQueryUnit(const CNPC &unit) noexcept {
  Players::Local().SetQueryUnit(unit);
}
} // namespace Player

namespace Shop {

// Unit: Gold (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool PurchaseQuickBuy() noexcept {
  CPlayer local = Players::Local();
  if (!local.IsValid())
    return false;
  CNPC buyer = local.AssignedHero();
  if (!buyer)
    buyer = CNPC(detail_econ::ResolveLocalHeroHandle());
  ItemId qb_buf[16]{};
  const size_t qb_n = local.QuickBuyItemsInto(std::span<ItemId>(qb_buf, 16));
  for (size_t qb_i = 0; qb_i < qb_n; ++qb_i) {
    const ItemId id = qb_buf[qb_i];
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_nCourierState (server)
  // Since: —
  Enum::CourierState State() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return Enum::CourierState::Init;
    if (detail::g_Api->Courier_GetState) {
      return detail::g_Api->Courier_GetState(h_);
    }
    return static_cast<Enum::CourierState>(
        ReadField<int32_t>(schema::FieldId::m_nCourierState, -1));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_bFlyingCourier (server)
  // Since: —
  bool IsFlying() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return false;
    if (detail::g_Api->Courier_IsFlying) {
      return detail::g_Api->Courier_IsFlying(h_);
    }
    return ReadField<bool>(schema::FieldId::m_bFlyingCourier, false);
  }

  // Unit: Duration
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: offline FieldId::m_flRespawnTime (server)
  // Since: —
  Duration RespawnRemaining() const noexcept {
    if (!h_.IsValid() || !detail::g_Api)
      return Duration{0.0f};
    if (detail::g_Api->Courier_GetRespawnTime) {
      float rem = detail::g_Api->Courier_GetRespawnTime(h_);
      return Duration{rem > 0.0f ? rem : 0.0f};
    }
    float respawn_at =
        ReadField<float>(schema::FieldId::m_flRespawnTime, 0.0f);
    if (respawn_at <= 0.0f)
      return Duration{0.0f};
    float now = detail::g_Api->GameRules_GetGameTime
                    ? detail::g_Api->GameRules_GetGameTime()
                    : 0.0f;
    float rem = respawn_at - now;
    return Duration{rem > 0.0f ? rem : 0.0f};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void DeliverItems(bool queue = false) const noexcept {
    CastCourierAbility(AbilityId::CourierTransferItems, queue,
                       AbilityId::CourierTakeStashAndTransferItems);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void GoToSecretShop(bool queue = false) const noexcept {
    CastCourierAbility(AbilityId::CourierGoToSecretshop, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void ReturnToBase(bool queue = false) const noexcept {
    CastCourierAbility(AbilityId::CourierReturnToBase, queue);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Shield() const noexcept {
    CastCourierAbility(AbilityId::CourierShield, false);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Burst() const noexcept {
    CastCourierAbility(AbilityId::CourierBurst, false);
  }
};

namespace Couriers {

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t AllInto(std::span<CCourier> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->World_GetCouriers || out.empty())
    return 0;
  Handle buf[32]{};
  size_t n = detail::g_Api->World_GetCouriers(buf, 32);
  if (n > 32)
    n = 32;
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = CCourier(buf[i]);
  return n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<CCourier, 32> AllStream() noexcept {
  fn::Vec<CCourier, 32> s;
  CCourier buf[32]{};
  const size_t n = AllInto(std::span<CCourier>(buf, 32));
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
inline size_t AlliedInto(std::span<CCourier> out) noexcept {
  Enum::TeamNum my_team = detail_econ::ResolveTeam(Enum::TeamNum::None);
  if (my_team == Enum::TeamNum::None || out.empty())
    return 0;
  CCourier buf[32]{};
  const size_t n = AllInto(std::span<CCourier>(buf, 32));
  size_t out_n = 0;
  for (size_t i = 0; i < n && out_n < out.size(); ++i) {
    if (buf[i] && buf[i].Team() == my_team) {
      out[out_n++] = buf[i];
    }
  }
  return out_n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<CCourier, 32> AlliedStream() noexcept {
  fn::Vec<CCourier, 32> s;
  CCourier buf[32]{};
  const size_t n = AlliedInto(std::span<CCourier>(buf, 32));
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
[[deprecated("Use Couriers::AllInto(out) or Couriers::AllStream(): shared "
             "static buffer is racy under fn::par")]]
inline std::span<const CCourier> All() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CCourier, 32> s_all{};
  const size_t n = AllInto(std::span<CCourier>(s_all.data(), s_all.size()));
  return {s_all.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use Couriers::AlliedInto(out) or Couriers::AlliedStream(): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const CCourier> Allied() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<CCourier, 32> s_allied{};
  const size_t n =
      AlliedInto(std::span<CCourier>(s_allied.data(), s_allied.size()));
  return {s_allied.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CCourier Local() noexcept {
  CPlayer local = Players::Local();
  if (local.IsValid()) {
    Handle ch = local.CourierHandle();
    if (ch.IsValid())
      return CCourier(ch);
  }
  Handle lh = detail_econ::ResolveLocalHeroHandle();
  if (lh.IsValid()) {
    CCourier buf[32]{};
    const size_t n = AllInto(std::span<CCourier>(buf, 32));
    for (size_t i = 0; i < n; ++i) {
      if (buf[i] && buf[i].Owner().Id() == lh)
        return buf[i];
    }
    Enum::TeamNum my_team = CEntity(lh).Team();
    if (my_team != Enum::TeamNum::None) {
      for (size_t i = 0; i < n; ++i) {
        if (buf[i] && buf[i].Team() == my_team)
          return buf[i];
      }
    }
  }
  return CCourier{};
}

} // namespace Couriers

namespace TeamActions {

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Duration
GlyphCooldown(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetGlyphCooldown)
    return Duration{0.0f};
  float rem =
      detail::g_Api->GameRules_GetGlyphCooldown(detail_econ::ResolveTeam(team));
  return Duration{rem > 0.0f ? rem : 0.0f};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CanUseGlyph() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetGlyphCooldown)
    return false;
  return GlyphCooldown().seconds <= 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Duration
ScanCooldown(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetScanCooldown)
    return Duration{0.0f};
  float rem =
      detail::g_Api->GameRules_GetScanCooldown(detail_econ::ResolveTeam(team));
  return Duration{rem > 0.0f ? rem : 0.0f};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t ScanCharges(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetScanCharges)
    return 0;
  int32_t c =
      detail::g_Api->GameRules_GetScanCharges(detail_econ::ResolveTeam(team));
  return c > 0 ? c : 0;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CanUseScan() noexcept {
  if (!detail::g_Api || !detail::g_Api->GameRules_GetScanCooldown ||
      !detail::g_Api->GameRules_GetScanCharges) {
    return false;
  }
  return ScanCharges() > 0 && ScanCooldown().seconds <= 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
