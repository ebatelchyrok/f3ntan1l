#include "ability_specials_lookup.hpp"
#include "dota/generated/entity_scan_families.gen.hpp"
#include "dota/generated/game_database.gen.hpp"
#include "dota/generated/game_events.gen.hpp"
#if __has_include("generated/localization.gen.hpp")
#include "generated/localization.gen.hpp"
#define FENTANYL_HAS_LOCALIZATION_GEN 1
#else
#define FENTANYL_HAS_LOCALIZATION_GEN 0
#endif
#include "engine_bridge.hpp"
#include "host_core.hpp"
#include "internal-sdk/_globals.hpp"
#include "internal-sdk/_patterns.hpp"
#include "internal-sdk/client/structs/CBasePlayerController.hpp"
#include "internal-sdk/client/structs/CDOTA_Buff.hpp"
#include "internal-sdk/client/structs/CDOTA_ItemStockInfo.hpp"
#include "internal-sdk/client/structs/CDOTA_ModifierManager.hpp"
#include "internal-sdk/client/structs/CDOTA_NPC_Observer_Ward.hpp"
#include "internal-sdk/client/structs/CGameSceneNode.hpp"
#include "internal-sdk/client/structs/CPlayer_CameraServices.hpp"
#include "internal-sdk/client/structs/C_BaseEntity.hpp"
#include "internal-sdk/client/structs/C_BasePlayerPawn.hpp"
#include "internal-sdk/client/structs/C_DOTABaseAbility.hpp"
#include "internal-sdk/client/structs/C_DOTAGamerules.hpp"
#include "internal-sdk/client/structs/C_DOTAGamerulesProxy.hpp"
#include "internal-sdk/client/structs/C_DOTAPlayerController.hpp"
#include "internal-sdk/client/structs/C_DOTA_BaseNPC.hpp"
#include "internal-sdk/client/structs/C_DOTA_BaseNPC_Hero.hpp"
#include "internal-sdk/client/structs/C_DOTA_DataNonSpectator.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item_Physical.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item_Rune.hpp"
#include "internal-sdk/client/structs/C_DOTA_PlayerResource.hpp"
#include "internal-sdk/client/structs/C_DOTA_TempTree.hpp"
#include "internal-sdk/client/structs/C_DOTA_UnitInventory.hpp"
#include "internal-sdk/client/structs/C_DOTA_Unit_Courier.hpp"
#include "internal-sdk/client/structs/ClientQuickBuyItemState.hpp"
#include "internal-sdk/client/structs/DataTeamPlayer_t.hpp"
#include "internal-sdk/client/structs/PlayerResourcePlayerData_t.hpp"
#include "internal-sdk/client/structs/PlayerResourcePlayerTeamData_t.hpp"
#include "internal-sdk/schema_runtime.hpp"

#include "schema_bridge_internal.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cmath>
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <winhttp.h>

// Split from schema_bridge.cpp (feat/host-split): byte-verbatim move, zero
// behavior change. // -> schema_bridge_world.cpp
namespace host {
// ==================== Live Source 2 World Traversal Helpers
// ====================

bool ReadGameRulesStateLiveSEH(void *gr_ptr, dota::Enum::GameState *out_state,
                               bool *out_day, bool *out_ns_night,
                               float *out_tod, float *out_start_time,
                               float *out_pregame_start, float *out_glyph_cds,
                               float *out_scan_cds, int32_t *out_scan_charges,
                               size_t team_cap) noexcept {
  if (!gr_ptr)
    return false;
  __try {
    auto *gr = static_cast<sdk::C_DOTAGamerules *>(gr_ptr);
    if (out_state)
      *out_state = static_cast<dota::Enum::GameState>(gr->m_nGameState());
    float tod = gr->m_fTimeOfDay();
    if (out_tod)
      *out_tod = tod;
    bool ns_night = gr->m_bIsNightstalkerNight();
    bool temp_night = gr->m_bIsTemporaryNight();
    bool temp_day = gr->m_bIsTemporaryDay();
    if (out_ns_night)
      *out_ns_night = ns_night;
    if (out_day) {
      if (ns_night || temp_night)
        *out_day = false;
      else if (temp_day)
        *out_day = true;
      else
        *out_day = (tod >= 0.25f && tod <= 0.75f);
    }
    if (out_start_time)
      *out_start_time = gr->m_flGameStartTime();
    if (out_pregame_start)
      *out_pregame_start = gr->m_flPreGameStartTime();
    if (const float *gc = gr->m_flGlyphCooldowns(); gc && out_glyph_cds) {
      for (size_t i = 0; i < team_cap && i < 15; ++i)
        out_glyph_cds[i] = gc[i];
    }
    if (const float *rc = gr->m_flRadarCooldowns(); rc && out_scan_cds) {
      for (size_t i = 0; i < team_cap && i < 15; ++i)
        out_scan_cds[i] = rc[i];
    }
    if (const int32_t *charges = gr->m_iRadarCharges();
        charges && out_scan_charges) {
      for (size_t i = 0; i < team_cap && i < 15; ++i)
        out_scan_charges[i] = charges[i];
    }
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

void ReadRuneLiveSEH(void *raw, dota::Handle h,
                     dota::RuneInfoAbi &out) noexcept {
  out = {};
  out.id = h;
  __try {
    auto *r = static_cast<sdk::C_DOTA_Item_Rune *>(raw);
    out.type = static_cast<dota::Enum::RuneType>(r->m_iRuneType());
    out.spawn_time = r->m_flRuneTime();
    if (auto *sn = static_cast<sdk::CGameSceneNode *>(r->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void ReadPhysicalItemLiveSEH(void *raw, dota::Handle h,
                             dota::PhysicalItemInfoAbi &out) noexcept {
  out = {};
  out.id = h;
  __try {
    auto *pi = static_cast<sdk::C_DOTA_Item_Physical *>(raw);
    out.item_handle = pi->m_hItem().to_handle();
    out.spawn_time = pi->m_flCreateTime();
    if (auto *sn = static_cast<sdk::CGameSceneNode *>(pi->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void ReadTempTreeLiveSEH(void *raw, dota::Handle h,
                         dota::TreeInfoAbi &out) noexcept {
  out = {};
  out.id = h;
  out.tree_id = h.Index();
  out.is_alive = true;
  out.is_temp = true;
  __try {
    auto *t = static_cast<sdk::C_DOTA_TempTree *>(raw);
    if (auto *sn = static_cast<sdk::CGameSceneNode *>(t->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
    }
    if (out.pos.length_sqr() < 1e-3f) {
      out.pos = t->m_vecTreeCircleCenter();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void ReadWardLiveSEH(void *raw, dota::Handle h, bool is_sentry, float game_time,
                     dota::WardInfoAbi &out) noexcept {
  out = {};
  out.id = h;
  out.is_sentry = is_sentry;
  __try {
    auto *w = static_cast<sdk::CDOTA_NPC_Observer_Ward *>(raw);
    out.owner = w->m_hOwnerEntity().to_handle();
    out.team = static_cast<dota::Enum::TeamNum>(w->m_iTeamNum());
    out.spawn_time = w->m_flCreateTime();
    int32_t dur = w->m_iDuration();
    out.expire_time = (dur > 0 && out.spawn_time > 0.0f)
                          ? (out.spawn_time + static_cast<float>(dur))
                          : 0.0f;
    out.vision_range =
        is_sentry ? 150.0f : static_cast<float>(w->m_iDayTimeVisionRange());
    if (auto *sn = static_cast<sdk::CGameSceneNode *>(w->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
    }
    if (out.expire_time == 0.0f && out.spawn_time > 0.0f) {
      out.expire_time = out.spawn_time + (is_sentry ? 420.0f : 360.0f);
    }
    (void)game_time;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void *ReadGameRulesFromProxySEH(void *raw) noexcept {
  void *gp = nullptr;
  __try {
    gp = static_cast<sdk::C_DOTAGamerulesProxy *>(raw)->m_pGameRules();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    gp = nullptr;
  }
  return gp;
}

void ReadLocalControllerInfoSEH(void *raw, bool *out_is_local, int32_t *out_pid,
                                int32_t *out_tickbase,
                                dota::Handle *out_hero) noexcept {
  *out_is_local = false;
  *out_pid = -1;
  *out_tickbase = 0;
  *out_hero = {};
  __try {
    auto *ctrl = static_cast<sdk::C_DOTAPlayerController *>(raw);
    *out_is_local = ctrl->m_bIsLocalPlayerController();
    if (const void *pid_ptr = ctrl->m_nPlayerID()) {
      std::memcpy(out_pid, pid_ptr, sizeof(*out_pid));
    }
    if (*out_is_local) {
      *out_tickbase = ctrl->m_nTickBase();
      *out_hero = ctrl->m_hAssignedHero().to_handle();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_is_local = false;
  }
}

void ReadThinkerInfoSEH(void *raw, dota::Handle h,
                        dota::ThinkerInfoAbi *out) noexcept {
  *out = {};
  out->id = h;
  out->create_time = 0.0f;
  __try {
    auto *npc = static_cast<sdk::C_DOTA_BaseNPC *>(raw);
    out->caster = npc->m_hOwnerEntity().to_handle();
    out->create_time = npc->m_flCreateTime();
    if (auto *sn =
            static_cast<sdk::CGameSceneNode *>(npc->m_pGameSceneNode())) {
      out->pos = sn->m_vecAbsOrigin();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

float ReadSimTimeSEH(void *raw) noexcept {
  float st = 0.0f;
  __try {
    st = static_cast<sdk::C_BaseEntity *>(raw)->m_flSimulationTime();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    st = 0.0f;
  }
  return st;
}

void ReadHeroControllableSEH(void *raw, uint64_t *out_mask,
                             bool *out_is_clone) noexcept {
  *out_mask = 0;
  *out_is_clone = false;
  __try {
    auto *npc = static_cast<sdk::C_DOTA_BaseNPC *>(raw);
    *out_mask = npc->m_iIsControllableByPlayer64();
    *out_is_clone = npc->m_bIsClone();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_mask = 0;
    *out_is_clone = false;
  }
}

uint64_t ReadNpcControllableMaskSEH(void *raw) noexcept {
  uint64_t cmask = 0;
  __try {
    cmask =
        static_cast<sdk::C_DOTA_BaseNPC *>(raw)->m_iIsControllableByPlayer64();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    cmask = 0;
  }
  return cmask;
}

// ---------------------------------------------------------------------------
// Live economy/team schema layout.
//
// Every offset is resolved from SchemaSystem by declaring-class + field name
// (same path as sdk::schema::resolve_offset / GetSchemaClassSize); nothing is
// baked. The base class of each chain used here sits at offset 0 (the vendored
// internal-sdk headers and FillHeroInfoFromRawSEH already rely on that), so a
// field declared on C_BaseEntity/C_Team resolves correctly against a
// C_DOTATeam instance.
//
// `resolved` latches only once the PlayerResource vector resolves, i.e. the
// schema system answered. A negative offset means "field absent in this build"
// and every reader reports it instead of substituting a zero.
// ---------------------------------------------------------------------------

// Buyback cooldown is a fixed game rule with no replicated field; named here
// instead of an inline literal in the reader.
constexpr float kBuybackCooldownSec = 480.0f;

struct EconSchemaLayout {
  bool resolved = false;

  // Containers (embedded network vectors).
  int32_t pr_team_data = -1;   // C_DOTA_PlayerResource::m_vecPlayerTeamData
  int32_t pr_player_data = -1; // C_DOTA_PlayerResource::m_vecPlayerData
  int32_t dns_data_team = -1;  // C_DOTA_DataNonSpectator::m_vecDataTeam

  // Element sizes, from the declared schema class.
  int32_t ptd_size = 0; // PlayerResourcePlayerTeamData_t
  int32_t pd_size = 0;  // PlayerResourcePlayerData_t
  int32_t dtp_size = 0; // DataTeamPlayer_t

  // PlayerResourcePlayerTeamData_t
  int32_t ptd_selected_hero = -1;
  int32_t ptd_kills = -1;
  int32_t ptd_deaths = -1;
  int32_t ptd_assists = -1;
  int32_t ptd_level = -1;
  int32_t ptd_streak = -1;
  int32_t ptd_respawn_seconds = -1;
  int32_t ptd_custom_buyback = -1;
  int32_t ptd_last_buyback = -1;
  int32_t ptd_selected_hero_id = -1;
  int32_t ptd_can_repick = -1;
  int32_t ptd_has_randomed = -1;
  int32_t ptd_team_slot = -1;

  // PlayerResourcePlayerData_t
  int32_t pd_valid = -1;
  int32_t pd_steamid = -1;
  int32_t pd_team = -1;
  int32_t pd_is_bot = -1;

  // DataTeamPlayer_t
  int32_t dtp_steamid = -1;
  int32_t dtp_reliable_gold = -1;
  int32_t dtp_unreliable_gold = -1;
  int32_t dtp_net_worth = -1;
  int32_t dtp_last_hits = -1;
  int32_t dtp_denies = -1;
  int32_t dtp_earned_gold = -1;
  int32_t dtp_earned_xp = -1;
  int32_t dtp_hero_damage = -1;
  int32_t dtp_tower_damage = -1;
  int32_t dtp_last_hit_streak = -1;
  int32_t dtp_last_hit_multikill = -1;
  int32_t dtp_nearby_creep_deaths = -1;
  int32_t dtp_claimed_denies = -1;
  int32_t dtp_claimed_misses = -1;
  int32_t dtp_misses = -1;
  int32_t dtp_stuns = -1;
  int32_t dtp_healing = -1;
  int32_t dtp_tower_kills = -1;
  int32_t dtp_roshan_kills = -1;
  int32_t dtp_rune_pickups = -1;
  int32_t dtp_gold_spent_support = -1;
  int32_t dtp_gold_spent_consumables = -1;
  int32_t dtp_gold_spent_items = -1;
  int32_t dtp_gold_spent_buybacks = -1;
  int32_t dtp_gold_lost_death = -1;
  int32_t dtp_custom_buyback_cooldown = -1;
  int32_t dtp_kills_per_opposing = -1;

  // C_Team / C_DOTATeam / C_BaseEntity
  int32_t team_score = -1;          // C_Team::m_iScore
  int32_t team_hero_kills = -1;     // C_DOTATeam::m_iHeroKills
  int32_t team_tower_kills = -1;    // C_DOTATeam::m_iTowerKills
  int32_t team_barracks_kills = -1; // C_DOTATeam::m_iBarracksKills
  int32_t team_num = -1;            // C_BaseEntity::m_iTeamNum
  int32_t team_name = -1;           // C_Team::m_szTeamname (char[129])
};

EconSchemaLayout g_EconLayout;
std::atomic<bool> g_EconLayoutReady{false};
std::mutex g_EconLayoutMtx;

const EconSchemaLayout &EnsureEconSchemaLayout() {
  if (g_EconLayoutReady.load(std::memory_order_acquire))
    return g_EconLayout;
  std::lock_guard<std::mutex> lock(g_EconLayoutMtx);
  if (g_EconLayoutReady.load(std::memory_order_relaxed))
    return g_EconLayout;

  EconSchemaLayout L{};
  auto off = [](const char *cls, const char *field) {
    return sdk::schema::resolve_offset("client.dll", cls, field);
  };

  L.pr_team_data = off("C_DOTA_PlayerResource", "m_vecPlayerTeamData");
  L.pr_player_data = off("C_DOTA_PlayerResource", "m_vecPlayerData");
  L.dns_data_team = off("C_DOTA_DataNonSpectator", "m_vecDataTeam");

  L.ptd_size =
      GetSchemaClassSize("client.dll", "PlayerResourcePlayerTeamData_t");
  L.pd_size = GetSchemaClassSize("client.dll", "PlayerResourcePlayerData_t");
  L.dtp_size = GetSchemaClassSize("client.dll", "DataTeamPlayer_t");

  L.ptd_selected_hero =
      off("PlayerResourcePlayerTeamData_t", "m_hSelectedHero");
  L.ptd_kills = off("PlayerResourcePlayerTeamData_t", "m_iKills");
  L.ptd_deaths = off("PlayerResourcePlayerTeamData_t", "m_iDeaths");
  L.ptd_assists = off("PlayerResourcePlayerTeamData_t", "m_iAssists");
  L.ptd_level = off("PlayerResourcePlayerTeamData_t", "m_iLevel");
  L.ptd_streak = off("PlayerResourcePlayerTeamData_t", "m_iStreak");
  L.ptd_respawn_seconds =
      off("PlayerResourcePlayerTeamData_t", "m_iRespawnSeconds");
  L.ptd_custom_buyback =
      off("PlayerResourcePlayerTeamData_t", "m_iCustomBuybackCost");
  L.ptd_last_buyback =
      off("PlayerResourcePlayerTeamData_t", "m_flLastBuybackTime");
  L.ptd_selected_hero_id =
      off("PlayerResourcePlayerTeamData_t", "m_nSelectedHeroID");
  L.ptd_can_repick = off("PlayerResourcePlayerTeamData_t", "m_bCanRepick");
  L.ptd_has_randomed = off("PlayerResourcePlayerTeamData_t", "m_bHasRandomed");
  L.ptd_team_slot = off("PlayerResourcePlayerTeamData_t", "m_iTeamSlot");

  L.pd_valid = off("PlayerResourcePlayerData_t", "m_bIsValid");
  L.pd_steamid = off("PlayerResourcePlayerData_t", "m_iPlayerSteamID");
  L.pd_team = off("PlayerResourcePlayerData_t", "m_iPlayerTeam");
  L.pd_is_bot = off("PlayerResourcePlayerData_t", "m_bIsBot");

  L.dtp_steamid = off("DataTeamPlayer_t", "m_iPlayerSteamID");
  L.dtp_reliable_gold = off("DataTeamPlayer_t", "m_iReliableGold");
  L.dtp_unreliable_gold = off("DataTeamPlayer_t", "m_iUnreliableGold");
  L.dtp_net_worth = off("DataTeamPlayer_t", "m_iNetWorth");
  L.dtp_last_hits = off("DataTeamPlayer_t", "m_iLastHitCount");
  L.dtp_denies = off("DataTeamPlayer_t", "m_iDenyCount");
  L.dtp_earned_gold = off("DataTeamPlayer_t", "m_iTotalEarnedGold");
  L.dtp_earned_xp = off("DataTeamPlayer_t", "m_iTotalEarnedXP");
  L.dtp_hero_damage = off("DataTeamPlayer_t", "m_flHeroDamage");
  L.dtp_tower_damage = off("DataTeamPlayer_t", "m_flTowerDamage");
  L.dtp_last_hit_streak = off("DataTeamPlayer_t", "m_iLastHitStreak");
  L.dtp_last_hit_multikill = off("DataTeamPlayer_t", "m_iLastHitMultikill");
  L.dtp_nearby_creep_deaths =
      off("DataTeamPlayer_t", "m_iNearbyCreepDeathCount");
  L.dtp_claimed_denies = off("DataTeamPlayer_t", "m_iClaimedDenyCount");
  L.dtp_claimed_misses = off("DataTeamPlayer_t", "m_iClaimedMissCount");
  L.dtp_misses = off("DataTeamPlayer_t", "m_iMissCount");
  L.dtp_stuns = off("DataTeamPlayer_t", "m_fStuns");
  L.dtp_healing = off("DataTeamPlayer_t", "m_fHealing");
  L.dtp_tower_kills = off("DataTeamPlayer_t", "m_iTowerKills");
  L.dtp_roshan_kills = off("DataTeamPlayer_t", "m_iRoshanKills");
  L.dtp_rune_pickups = off("DataTeamPlayer_t", "m_iRunePickups");
  L.dtp_gold_spent_support = off("DataTeamPlayer_t", "m_iGoldSpentOnSupport");
  L.dtp_gold_spent_consumables =
      off("DataTeamPlayer_t", "m_iGoldSpentOnConsumables");
  L.dtp_gold_spent_items = off("DataTeamPlayer_t", "m_iGoldSpentOnItems");
  L.dtp_gold_spent_buybacks = off("DataTeamPlayer_t", "m_iGoldSpentOnBuybacks");
  L.dtp_gold_lost_death = off("DataTeamPlayer_t", "m_iGoldLostToDeath");
  L.dtp_custom_buyback_cooldown =
      off("DataTeamPlayer_t", "m_flCustomBuybackCooldown");
  L.dtp_kills_per_opposing =
      off("DataTeamPlayer_t", "m_nKillsPerOpposingTeamMember");

  L.team_score = off("C_Team", "m_iScore");
  L.team_hero_kills = off("C_DOTATeam", "m_iHeroKills");
  L.team_tower_kills = off("C_DOTATeam", "m_iTowerKills");
  L.team_barracks_kills = off("C_DOTATeam", "m_iBarracksKills");
  L.team_num = off("C_BaseEntity", "m_iTeamNum");
  L.team_name = off("C_Team", "m_szTeamname");

  L.resolved = L.pr_team_data > 0;
  g_EconLayout = L;
  if (L.resolved)
    g_EconLayoutReady.store(true, std::memory_order_release);
  return g_EconLayout;
}

// Reads a field at a resolved offset. Returns false (and leaves *out alone)
// when the offset never resolved in this build.
bool ReadI32At(uintptr_t base, int32_t off, int32_t *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (off < 0 || !out) {
    if (diag)
      ++diag->unresolved_schema_offsets;
    return false;
  }
  if (!sdk::schema::safe_read<int32_t>(base + static_cast<uintptr_t>(off),
                                       out)) {
    if (diag)
      ++diag->unverified_field_reads;
    return false;
  }
  return true;
}

bool ReadI32At(uintptr_t base, int32_t off, int32_t *out) noexcept {
  return ReadI32At(base, off, out, nullptr);
}

bool ReadBoolAt(uintptr_t base, int32_t off, bool *out,
                dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (off < 0 || !out) {
    if (diag)
      ++diag->unresolved_schema_offsets;
    return false;
  }
  if (!sdk::schema::safe_read<bool>(base + static_cast<uintptr_t>(off), out)) {
    if (diag)
      ++diag->unverified_field_reads;
    return false;
  }
  return true;
}

bool ReadF32At(uintptr_t base, int32_t off, float *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (off < 0 || !out) {
    if (diag)
      ++diag->unresolved_schema_offsets;
    return false;
  }
  if (!sdk::schema::safe_read<float>(base + static_cast<uintptr_t>(off), out)) {
    if (diag)
      ++diag->unverified_field_reads;
    return false;
  }
  return true;
}

bool ReadU64At(uintptr_t base, int32_t off, uint64_t *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (off < 0 || !out) {
    if (diag)
      ++diag->unresolved_schema_offsets;
    return false;
  }
  if (!sdk::schema::safe_read<uint64_t>(base + static_cast<uintptr_t>(off),
                                        out)) {
    if (diag)
      ++diag->unverified_field_reads;
    return false;
  }
  return true;
}

// One m_vecPlayerTeamData record: hero + KDA + level/streak/respawn/buyback.
// Gold, farm and net worth are NOT in this class
// (PlayerResourcePlayerTeamData_t has no such fields); they come from
// DataTeamPlayer_t below, so a record here never claims Gold/Farm/NetWorth
// validity.
bool ReadPlayerTeamDataElemSEH(uintptr_t elem, int32_t pid, float game_time,
                               const EconSchemaLayout &L,
                               dota::PlayerEconomyAbi *out,
                               dota::PlayerResourceStatsAbi *out_stats,
                               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (!out)
    return false;
  *out = {};
  out->player_id = pid;
  if (out_stats) {
    if (out_stats->player_id != pid)
      *out_stats = {};
    out_stats->player_id = pid;
  }

  uint32_t raw_hero = 0;
  bool hero_ok = false;
  if (L.ptd_selected_hero > 0) {
    hero_ok =
        sdk::schema::safe_read<uint32_t>(elem + L.ptd_selected_hero, &raw_hero);
    if (hero_ok) {
      out->hero = sdk::CHandle{raw_hero}.to_handle();
    } else if (diag) {
      ++diag->unverified_field_reads;
    }
  } else if (diag) {
    ++diag->unresolved_schema_offsets;
  }

  const bool kills_ok = ReadI32At(elem, L.ptd_kills, &out->kills, diag);
  const bool deaths_ok = ReadI32At(elem, L.ptd_deaths, &out->deaths, diag);
  const bool assists_ok = ReadI32At(elem, L.ptd_assists, &out->assists, diag);

  // Optional scoreboard extras: absence only clears their own field.
  ReadI32At(elem, L.ptd_level, &out->level, diag);
  ReadI32At(elem, L.ptd_streak, &out->streak, diag);
  ReadI32At(elem, L.ptd_respawn_seconds, &out->respawn_seconds, diag);

  // A non-zero custom buyback cost is the only replicated cost override; the
  // computed cost is not a schema field, so 0 means "unknown", not "free".
  int32_t custom_bb = 0;
  if (ReadI32At(elem, L.ptd_custom_buyback, &custom_bb, diag) &&
      custom_bb > 0) {
    out->buyback_cost = custom_bb;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::BuybackCost);
  }

  float last_bb = 0.0f;
  if (ReadF32At(elem, L.ptd_last_buyback, &last_bb, diag) && last_bb > 0.0f) {
    const float ready = last_bb + kBuybackCooldownSec;
    const float diff = ready - game_time;
    out->buyback_cooldown = diff > 0.0f ? diff : 0.0f;
  }

  if (out_stats) {
    int32_t selected_hero_id = 0;
    int32_t team_slot = -1;
    bool can_repick = false;
    bool has_randomed = false;
    const bool draft_ok =
        ReadI32At(elem, L.ptd_selected_hero_id, &selected_hero_id, diag) &&
        ReadI32At(elem, L.ptd_team_slot, &team_slot, diag) &&
        ReadI32At(elem, L.ptd_custom_buyback, &out_stats->custom_buyback_cost,
                  diag) &&
        ReadBoolAt(elem, L.ptd_can_repick, &can_repick, diag) &&
        ReadBoolAt(elem, L.ptd_has_randomed, &has_randomed, diag);
    if (draft_ok) {
      out_stats->selected_hero_id = selected_hero_id;
      out_stats->team_slot = team_slot;
      out_stats->can_repick = can_repick;
      out_stats->has_randomed = has_randomed;
      out_stats->valid_mask |=
          static_cast<uint32_t>(dota::PlayerResourceStatValid::Draft);
    }
  }

  const bool ok = kills_ok && deaths_ok && assists_ok;
  if (ok) {
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::TeamData);
  }
  (void)hero_ok;
  return ok;
}

// One m_vecDataTeam record from C_DOTA_DataNonSpectator. Overlays the gold /
// net worth / farm / earned / damage block onto `out` and sets only the valid
// bits whose reads succeeded.
bool ReadDataTeamPlayerElemSEH(uintptr_t elem, const EconSchemaLayout &L,
                               uint64_t *out_steamid,
                               dota::PlayerEconomyAbi *out,
                               dota::PlayerResourceStatsAbi *out_stats,
                               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (!out || !out_steamid)
    return false;

  int32_t reliable = 0, unreliable = 0, net_worth = 0, last_hits = 0,
          denies = 0, earned_gold = 0, earned_xp = 0;
  float hero_dmg = 0.0f, tower_dmg = 0.0f;

  const bool gold_ok =
      ReadI32At(elem, L.dtp_reliable_gold, &reliable, diag) &&
      ReadI32At(elem, L.dtp_unreliable_gold, &unreliable, diag);
  const bool nw_ok = ReadI32At(elem, L.dtp_net_worth, &net_worth, diag);
  const bool farm_ok = ReadI32At(elem, L.dtp_last_hits, &last_hits, diag) &&
                       ReadI32At(elem, L.dtp_denies, &denies, diag);
  const bool earned_ok =
      ReadI32At(elem, L.dtp_earned_gold, &earned_gold, diag) &&
      ReadI32At(elem, L.dtp_earned_xp, &earned_xp, diag);
  const bool dmg_ok = ReadF32At(elem, L.dtp_hero_damage, &hero_dmg, diag) &&
                      ReadF32At(elem, L.dtp_tower_damage, &tower_dmg, diag);

  if (gold_ok) {
    out->reliable_gold = reliable;
    out->unreliable_gold = unreliable;
    out->total_gold = reliable + unreliable;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::Gold);
  }
  if (nw_ok) {
    out->net_worth = net_worth;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::NetWorth);
  }
  if (farm_ok) {
    out->last_hits = last_hits;
    out->denies = denies;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::Farm);
  }
  if (earned_ok) {
    out->total_earned_gold = earned_gold;
    out->total_earned_xp = earned_xp;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::Earned);
  }
  if (dmg_ok) {
    out->hero_damage = hero_dmg;
    out->tower_damage = tower_dmg;
  }

  if (out_stats) {
    const bool scoreboard_ok =
        ReadI32At(elem, L.dtp_last_hit_streak, &out_stats->last_hit_streak,
                  diag) &&
        ReadI32At(elem, L.dtp_last_hit_multikill,
                  &out_stats->last_hit_multikill, diag) &&
        ReadI32At(elem, L.dtp_nearby_creep_deaths,
                  &out_stats->nearby_creep_deaths, diag) &&
        ReadI32At(elem, L.dtp_claimed_denies, &out_stats->claimed_denies,
                  diag) &&
        ReadI32At(elem, L.dtp_claimed_misses, &out_stats->claimed_misses,
                  diag) &&
        ReadI32At(elem, L.dtp_misses, &out_stats->misses, diag);
    if (scoreboard_ok)
      out_stats->valid_mask |=
          static_cast<uint32_t>(dota::PlayerResourceStatValid::Scoreboard);

    const bool utility_ok =
        ReadF32At(elem, L.dtp_healing, &out_stats->healing, diag) &&
        ReadF32At(elem, L.dtp_stuns, &out_stats->stuns, diag) &&
        ReadI32At(elem, L.dtp_tower_kills, &out_stats->tower_kills, diag) &&
        ReadI32At(elem, L.dtp_roshan_kills, &out_stats->roshan_kills, diag) &&
        ReadI32At(elem, L.dtp_rune_pickups, &out_stats->rune_pickups, diag);
    if (utility_ok)
      out_stats->valid_mask |=
          static_cast<uint32_t>(dota::PlayerResourceStatValid::Utility);

    const bool spending_ok =
        ReadI32At(elem, L.dtp_gold_spent_support,
                  &out_stats->gold_spent_on_support, diag) &&
        ReadI32At(elem, L.dtp_gold_spent_consumables,
                  &out_stats->gold_spent_on_consumables, diag) &&
        ReadI32At(elem, L.dtp_gold_spent_items, &out_stats->gold_spent_on_items,
                  diag) &&
        ReadI32At(elem, L.dtp_gold_spent_buybacks,
                  &out_stats->gold_spent_on_buybacks, diag) &&
        ReadI32At(elem, L.dtp_gold_lost_death, &out_stats->gold_lost_to_death,
                  diag) &&
        ReadF32At(elem, L.dtp_custom_buyback_cooldown,
                  &out_stats->custom_buyback_cooldown, diag);
    if (spending_ok)
      out_stats->valid_mask |=
          static_cast<uint32_t>(dota::PlayerResourceStatValid::Spending);

    bool kill_matrix_ok = L.dtp_kills_per_opposing >= 0;
    for (size_t i = 0; i < 24; ++i) {
      const int32_t field_offset =
          L.dtp_kills_per_opposing >= 0
              ? L.dtp_kills_per_opposing +
                    static_cast<int32_t>(i * sizeof(int32_t))
              : -1;
      kill_matrix_ok =
          kill_matrix_ok &&
          ReadI32At(elem, field_offset,
                    &out_stats->kills_per_opposing_team_member[i], diag);
    }
    if (kill_matrix_ok)
      out_stats->valid_mask |=
          static_cast<uint32_t>(dota::PlayerResourceStatValid::KillMatrix);
  }

  return ReadU64At(elem, L.dtp_steamid, out_steamid, diag);
}

void MergePlayerResourceStatsLocked(dota::PlayerResourceStatsAbi &dst,
                                    const dota::PlayerResourceStatsAbi &src) {
  if (dst.player_id != src.player_id)
    dst = {};
  dst.player_id = src.player_id;
  const uint32_t bits = src.valid_mask;
  if (dota::HasPlayerResourceStatValid(
          bits, dota::PlayerResourceStatValid::Identity)) {
    if (!src.name.empty())
      dst.name = src.name;
    dst.fully_joined = src.fully_joined;
    dst.fake_client = src.fake_client;
    dst.broadcaster = src.broadcaster;
    dst.broadcaster_channel = src.broadcaster_channel;
    dst.broadcaster_channel_slot = src.broadcaster_channel_slot;
    dst.connection_state = src.connection_state;
  }
  if (dota::HasPlayerResourceStatValid(bits,
                                       dota::PlayerResourceStatValid::Draft)) {
    dst.can_repick = src.can_repick;
    dst.has_randomed = src.has_randomed;
    dst.selected_hero_id = src.selected_hero_id;
    dst.team_slot = src.team_slot;
    dst.custom_buyback_cost = src.custom_buyback_cost;
  }
  if (dota::HasPlayerResourceStatValid(
          bits, dota::PlayerResourceStatValid::Scoreboard)) {
    dst.last_hit_streak = src.last_hit_streak;
    dst.last_hit_multikill = src.last_hit_multikill;
    dst.nearby_creep_deaths = src.nearby_creep_deaths;
    dst.claimed_denies = src.claimed_denies;
    dst.claimed_misses = src.claimed_misses;
    dst.misses = src.misses;
  }
  if (dota::HasPlayerResourceStatValid(
          bits, dota::PlayerResourceStatValid::Utility)) {
    dst.healing = src.healing;
    dst.stuns = src.stuns;
    dst.tower_kills = src.tower_kills;
    dst.roshan_kills = src.roshan_kills;
    dst.rune_pickups = src.rune_pickups;
  }
  if (dota::HasPlayerResourceStatValid(
          bits, dota::PlayerResourceStatValid::Spending)) {
    dst.gold_spent_on_support = src.gold_spent_on_support;
    dst.gold_spent_on_consumables = src.gold_spent_on_consumables;
    dst.gold_spent_on_items = src.gold_spent_on_items;
    dst.gold_spent_on_buybacks = src.gold_spent_on_buybacks;
    dst.gold_lost_to_death = src.gold_lost_to_death;
    dst.custom_buyback_cooldown = src.custom_buyback_cooldown;
  }
  if (dota::HasPlayerResourceStatValid(
          bits, dota::PlayerResourceStatValid::KillMatrix)) {
    for (size_t i = 0; i < 24; ++i)
      dst.kills_per_opposing_team_member[i] =
          src.kills_per_opposing_team_member[i];
  }
  dst.valid_mask |= bits;
}

// C_DOTATeam / C_Team scoreboard. `valid` requires every numeric field to have
// resolved and been read; otherwise the numbers are cleared so a caller can
// never mistake a partial read for real data.
void ReadTeamStatsFromRawSEH(void *raw, dota::Handle h,
                             const EconSchemaLayout &L, dota::TeamStatsAbi *out,
                             dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (!out)
    return;
  *out = {};
  out->team_entity = h;
  if (!raw)
    return;

  const auto base = reinterpret_cast<uintptr_t>(raw);
  int32_t score = 0, hero_kills = 0, tower_kills = 0, barracks_kills = 0;
  const bool score_ok = ReadI32At(base, L.team_score, &score, diag);
  const bool hero_ok = ReadI32At(base, L.team_hero_kills, &hero_kills, diag);
  const bool tower_ok = ReadI32At(base, L.team_tower_kills, &tower_kills, diag);
  const bool racks_ok =
      ReadI32At(base, L.team_barracks_kills, &barracks_kills, diag);

  uint8_t read_mask = 0;
  if (score_ok)
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::Score);
  if (hero_ok)
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::HeroKills);
  if (tower_ok)
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::TowerKills);
  if (racks_ok)
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::BarracksKills);

  // Team attribution: m_iTeamNum is authoritative when it names Radiant/Dire.
  // m_szTeamname is the fallback; anything else stays unattributed.
  dota::Enum::TeamNum team = dota::Enum::TeamNum::None;
  uint8_t raw_team = 0;
  if (L.team_num > 0 &&
      sdk::schema::safe_read<uint8_t>(base + L.team_num, &raw_team)) {
    switch (raw_team) {
    case static_cast<uint8_t>(dota::Enum::TeamNum::Radiant):
      team = dota::Enum::TeamNum::Radiant;
      break;
    case static_cast<uint8_t>(dota::Enum::TeamNum::Dire):
      team = dota::Enum::TeamNum::Dire;
      break;
    default:
      break;
    }
  }

  char name_buf[129]{};
  bool name_ok = false;
  if (L.team_name > 0) {
    name_ok =
        SafeCopyCStringSEH(reinterpret_cast<const char *>(base + L.team_name),
                           name_buf, sizeof(name_buf));
  }
  if (name_ok && name_buf[0] != '\0') {
    out->name_hash = dota::Hash(std::string_view(name_buf));
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::Name);
    if (team == dota::Enum::TeamNum::None) {
      auto ieq = [](const char *a, const char *b) noexcept {
        for (;; ++a, ++b) {
          const unsigned char ca = static_cast<unsigned char>(*a);
          const unsigned char cb = static_cast<unsigned char>(*b);
          const unsigned char la = (ca >= 'A' && ca <= 'Z')
                                       ? static_cast<unsigned char>(ca + 32)
                                       : ca;
          const unsigned char lb = (cb >= 'A' && cb <= 'Z')
                                       ? static_cast<unsigned char>(cb + 32)
                                       : cb;
          if (la != lb)
            return false;
          if (la == '\0')
            return true;
        }
      };
      if (ieq(name_buf, "radiant"))
        team = dota::Enum::TeamNum::Radiant;
      else if (ieq(name_buf, "dire"))
        team = dota::Enum::TeamNum::Dire;
    }
  }

  out->read_mask = read_mask;
  out->team = team;
  if (team == dota::Enum::TeamNum::None)
    return; // unattributed: leave valid=false with zeroed numbers

  const bool all = score_ok && hero_ok && tower_ok && racks_ok;
  if (!all)
    return; // partial read stays invalid so the numbers are never trusted

  out->score = score;
  out->hero_kills = hero_kills;
  out->tower_kills = tower_kills;
  out->barracks_kills = barracks_kills;
  out->valid = true;
}

// Identity from a player controller. m_iszPlayerName is an inline char[128]
// (CBasePlayerController.hpp), so no symbol-table lookup or pointer chase is
// involved; m_steamID is the SteamID64 and m_bIsHLTV the spectator flag.
void ReadPlayerControllerIdentitySEH(
    void *raw, int32_t pid, dota::PlayerInfoAbi *out,
    dota::PlayerResourceStatsAbi *out_stats) noexcept {
  *out = {};
  out->player_id = pid;
  if (out_stats) {
    if (out_stats->player_id != pid)
      *out_stats = {};
    out_stats->player_id = pid;
  }
  char name[128]{};
  bool got_name = false;
  __try {
    auto *ctrl = static_cast<sdk::CBasePlayerController *>(raw);
    if (const char *pname = ctrl->m_iszPlayerName()) {
      std::memcpy(name, pname, sizeof(name) - 1);
      got_name = name[0] != '\0';
    }
    out->xuid = ctrl->m_steamID();
    out->is_hltv = ctrl->m_bIsHLTV();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    got_name = false;
    out->xuid = 0;
    out->is_hltv = false;
  }
  if (got_name) {
    out->name_hash = dota::Hash(name);
    if (out_stats) {
      out_stats->name = host::InternString(name);
      out_stats->valid_mask |=
          static_cast<uint32_t>(dota::PlayerResourceStatValid::Identity);
    }
  }
  out->has_identity = out->name_hash != 0u || out->xuid != 0u || out->is_hltv;
}

// Identity from C_DOTA_PlayerResource::m_vecPlayerData
// (PlayerResourcePlayerData_t.hpp: m_bIsValid, m_iPlayerSteamID,
// m_iPlayerTeam, m_bIsBot).
bool ReadPlayerDataIdentitySEH(
    uintptr_t elem, int32_t pid, dota::PlayerInfoAbi *out,
    dota::PlayerResourceStatsAbi *out_stats) noexcept {
  *out = {};
  out->player_id = pid;
  bool valid = false;
  bool fully_joined = false;
  bool fake_client = false;
  bool broadcaster = false;
  uint32_t broadcaster_channel = 0;
  uint32_t broadcaster_channel_slot = 0;
  int32_t connection_state = 0;
  __try {
    auto *pd = reinterpret_cast<sdk::PlayerResourcePlayerData_t *>(elem);
    valid = pd->m_bIsValid();
    out->xuid = pd->m_iPlayerSteamID();
    out->is_bot = pd->m_bIsBot();
    fully_joined = pd->m_bFullyJoinedServer();
    fake_client = pd->m_bFakeClient();
    broadcaster = pd->m_bIsBroadcaster();
    broadcaster_channel = pd->m_iBroadcasterChannel();
    broadcaster_channel_slot = pd->m_iBroadcasterChannelSlot();
    connection_state = pd->m_iConnectionState();
    switch (pd->m_iPlayerTeam()) {
    case static_cast<int32_t>(dota::Enum::TeamNum::Radiant):
      out->team = dota::Enum::TeamNum::Radiant;
      break;
    case static_cast<int32_t>(dota::Enum::TeamNum::Dire):
      out->team = dota::Enum::TeamNum::Dire;
      break;
    case static_cast<int32_t>(dota::Enum::TeamNum::Neutral):
      out->team = dota::Enum::TeamNum::Neutral;
      break;
    default:
      break;
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    valid = false;
  }
  if (out_stats) {
    if (out_stats->player_id != pid)
      *out_stats = {};
    out_stats->player_id = pid;
    if (valid) {
      out_stats->fully_joined = fully_joined;
      out_stats->fake_client = fake_client;
      out_stats->broadcaster = broadcaster;
      out_stats->broadcaster_channel = broadcaster_channel;
      out_stats->broadcaster_channel_slot = broadcaster_channel_slot;
      out_stats->connection_state = connection_state;
      out_stats->valid_mask |=
          static_cast<uint32_t>(dota::PlayerResourceStatValid::Identity);
    }
  }
  out->has_identity = valid && (out->xuid != 0u || out->is_bot);
  return valid;
}

// Merges two identity sources (controller + PlayerResource) without ever
// overwriting a real value with a zero/absent one.
void MergePlayerIdentityLocked(int32_t pid,
                               const dota::PlayerInfoAbi &incoming) noexcept {
  if (pid < 0)
    return;
  dota::PlayerInfoAbi &slot = g_Runtime.player_identity[pid];
  if (slot.player_id < 0) {
    slot.player_id = pid;
    slot.userid = -1;
  }
  if (incoming.name_hash != 0u)
    slot.name_hash = incoming.name_hash;
  if (incoming.xuid != 0u)
    slot.xuid = incoming.xuid;
  if (incoming.is_bot)
    slot.is_bot = true;
  if (incoming.is_hltv)
    slot.is_hltv = true;
  if (incoming.team != dota::Enum::TeamNum::None)
    slot.team = incoming.team;
  slot.has_identity = slot.has_identity || incoming.has_identity ||
                      slot.name_hash != 0u || slot.xuid != 0u || slot.is_bot ||
                      slot.is_hltv;
}

// Bounded live class census. The identity walk already resolves a schema
// class info per live entity; the census only reuses that result, so there is
// no per-frame string-table sweep and no extra 100 MB scan. Class-name
// hashing happens once per class because EnsureDynamicClassMetaLocked caches
// by CSchemaClassInfo*.
constexpr size_t kCensusMaxClasses = 1024;
constexpr uint8_t kCensusSamplesPerClass = 4;
constexpr uint32_t kCensusDropped = 0xFFFFFFFFu;

void RecordCensusClassLocked(dota::Hash32 class_hash, dota::Handle h) {
  if (class_hash == 0)
    return;
  auto &census = g_Runtime.class_census;
  auto &index = g_Runtime.class_census_index;
  auto it = index.find(class_hash);
  if (it != index.end()) {
    const uint32_t idx = it->second;
    if (idx == kCensusDropped)
      return;
    dota::ClassCensusEntryAbi &row = census[idx];
    ++row.count;
    if (row.sample_count < kCensusSamplesPerClass)
      row.samples[row.sample_count++] = h;
    return;
  }
  ++g_Runtime.census.distinct_classes;
  if (census.size() >= kCensusMaxClasses) {
    index.emplace(class_hash, kCensusDropped);
    ++g_Runtime.census.dropped_classes;
    return;
  }
  dota::ClassCensusEntryAbi row{};
  row.class_hash = class_hash;
  row.count = 1;
  row.sample_count = 1;
  row.samples[0] = h;
  census.push_back(row);
  index.emplace(class_hash, static_cast<uint32_t>(census.size() - 1));
}

void ScanLiveEntityChunksLocked(uintptr_t client_base) {
  uintptr_t ges_addr = globals::client::resolve_dwGameEntitySystem();
  uintptr_t ent_sys = 0;
  uint32_t chunk_disp = patterns::client::resolve_entity_chunk_disp();
  uint32_t stride = patterns::client::resolve_entity_identity_stride();
  uint32_t hdisp = patterns::client::resolve_entity_handle_disp();

  // Scan families: class names live only in tools/codegen/entity_families.json;
  // the hashes below come from the dump-derived census via
  // dota/generated/entity_scan_families.gen.hpp (just gen-routing).
  dota::Hash32 hHero = dota::scan::kScanHero;
  dota::Hash32 hCreep = dota::scan::kScanCreep;
  dota::Hash32 hTower = dota::scan::kScanTower;
  dota::Hash32 hBuilding = dota::scan::kScanBuilding;
  dota::Hash32 hCourier = dota::scan::kScanCourier;
  dota::Hash32 hObsWard = dota::scan::kScanObsWard;
  dota::Hash32 hSentryWard = dota::scan::kScanSentryWard;
  dota::Hash32 hRune = dota::scan::kScanRune;
  dota::Hash32 hPhysItem = dota::scan::kScanPhysItem;
  dota::Hash32 hTempTree = dota::scan::kScanTempTree;
  dota::Hash32 hGameRulesPrx = dota::scan::kScanGameRulesPrx;
  dota::Hash32 hPlayerRes = dota::scan::kScanPlayerRes;
  dota::Hash32 hPlayerCtrl = dota::scan::kScanPlayerCtrl;
  dota::Hash32 hNpcAdditive = dota::scan::kScanNpcAdditive;
  dota::Hash32 hDotaTeam = dota::scan::kScanDotaTeam;
  dota::Hash32 hDataNonSpectator = dota::scan::kScanDataNonSpectator;

  if (chunk_disp == 0 || stride == 0 || hdisp == 0)
    WarnEntityPatternsUnresolvedOnce();

  if (ges_addr && sdk::schema::safe_read<uintptr_t>(ges_addr, &ent_sys) &&
      ent_sys && chunk_disp != 0 && stride != 0 && hdisp != 0) {
    for (uint32_t chunk = 0; chunk < 64u; ++chunk) {
      uintptr_t chunk_ptr = 0;
      if (!sdk::schema::safe_read<uintptr_t>(
              ent_sys + chunk_disp + sizeof(uintptr_t) * chunk, &chunk_ptr) ||
          !chunk_ptr) {
        continue;
      }
      for (uint32_t slot = 0; slot < 512u; ++slot) {
        uintptr_t identity = chunk_ptr + static_cast<uintptr_t>(stride) * slot;
        uintptr_t ent_ptr = 0;
        if (!sdk::schema::safe_read<uintptr_t>(identity, &ent_ptr) || !ent_ptr)
          continue;

        uint32_t raw_ehandle = 0xFFFFFFFFu;
        if (!sdk::schema::safe_read<uint32_t>(identity + hdisp, &raw_ehandle))
          continue;
        sdk::CHandle ch{raw_ehandle};
        if (!ch.is_valid())
          continue;

        dota::Handle h = ch.to_handle();
        void *raw = reinterpret_cast<void *>(ent_ptr);
        g_Runtime.all_live_entities.push_back(h);

        const void *ci = GetEntityClassInfoSEH(raw);
        if (!ci) {
          ++g_Runtime.census.unclassified_entities;
          continue;
        }
        g_Runtime.live_class_infos[h.raw] = ci;

        const DynamicClassMeta *cm = nullptr;
        {
          std::lock_guard<std::mutex> slock(g_DynSchemaMtx);
          if (g_DynClassCache.find(ci) != g_DynClassCache.end())
            ++g_Runtime.census.class_cache_hits;
          else
            ++g_Runtime.census.class_cache_misses;
          cm = EnsureDynamicClassMetaLocked(ci);
        }
        if (!cm) {
          ++g_Runtime.census.unclassified_entities;
          continue;
        }

        RecordCensusClassLocked(cm->name_hash, h);

        if (cm->ancestor_hashes.count(hGameRulesPrx)) {
          g_Runtime.gamerules_handle = h;
          void *gp = ReadGameRulesFromProxySEH(raw);
          if (gp)
            g_Runtime.gamerules_ptr = gp;
        } else if (cm->ancestor_hashes.count(hPlayerRes)) {
          g_Runtime.player_resource_handle = h;
          g_Runtime.player_resource_ptr = raw;
        } else if (cm->ancestor_hashes.count(hDataNonSpectator)) {
          g_Runtime.data_non_spectator_handle = h;
          g_Runtime.data_non_spectator_ptr = raw;
        } else if (cm->ancestor_hashes.count(hDotaTeam)) {
          const EconSchemaLayout &L = EnsureEconSchemaLayout();
          dota::TeamStatsAbi ts{};
          ReadTeamStatsFromRawSEH(raw, h, L, &ts, &g_Runtime.econ_diag);
          ++g_Runtime.econ_diag.team_entities;
          if (ts.team == dota::Enum::TeamNum::None) {
            // Unattributed team entity (no Radiant/Dire m_iTeamNum and no
            // recognisable m_szTeamname): counted, never published.
            ++g_Runtime.econ_diag.team_entities_unverified;
          } else {
            const size_t tidx = static_cast<size_t>(ts.team);
            if (tidx < g_Runtime.team_handles.size())
              g_Runtime.team_handles[tidx] = h;
            ++g_Runtime.econ_diag.team_entities_attributed;
            g_Runtime.team_stats.push_back(ts);
          }
        } else if (cm->ancestor_hashes.count(hPlayerCtrl)) {
          bool is_local = false;
          int32_t pid = -1;
          int32_t tb = 0;
          dota::Handle assigned_hero{};
          ReadLocalControllerInfoSEH(raw, &is_local, &pid, &tb, &assigned_hero);
          if (pid >= 0) {
            dota::PlayerInfoAbi ident{};
            auto &stats = g_Runtime.player_resource_stats[pid];
            ReadPlayerControllerIdentitySEH(raw, pid, &ident, &stats);
            if (ident.has_identity)
              MergePlayerIdentityLocked(pid, ident);
          }
          if (is_local) {
            if (tb > 0)
              g_Runtime.game_time = static_cast<float>(tb) / 30.0f;
            if (!g_Runtime.local_hero.IsValid() && assigned_hero.IsValid()) {
              g_Runtime.local_hero = assigned_hero;
            }
            g_Runtime.local_controller_handle = h;
            if (pid >= 0)
              g_Runtime.local_player_id = pid;
          }
        } else if (cm->ancestor_hashes.count(hHero)) {
          g_Runtime.all_heroes.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hCourier)) {
          g_Runtime.all_couriers.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hObsWard)) {
          dota::WardInfoAbi w{};
          ReadWardLiveSEH(raw, h, cm->ancestor_hashes.count(hSentryWard) != 0,
                          g_Runtime.game_time, w);
          g_Runtime.wards.push_back(w);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hTower)) {
          g_Runtime.all_towers.push_back(h);
          g_Runtime.all_buildings.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hBuilding)) {
          g_Runtime.all_buildings.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hCreep)) {
          g_Runtime.all_creeps.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hRune)) {
          dota::RuneInfoAbi r{};
          ReadRuneLiveSEH(raw, h, r);
          g_Runtime.runes.push_back(r);
        } else if (cm->ancestor_hashes.count(hPhysItem)) {
          dota::PhysicalItemInfoAbi pi{};
          ReadPhysicalItemLiveSEH(raw, h, pi);
          if (pi.item_handle.IsValid()) {
            if (void *iraw = ResolveEntityFromHandleRaw(pi.item_handle)) {
              std::string iname =
                  ReadEntityDesignerNameLive(iraw, stride, hdisp);
              if (!iname.empty())
                pi.item_id_hash = dota::Hash(iname);
            }
          }
          g_Runtime.physical_items.push_back(pi);
        } else if (cm->ancestor_hashes.count(hTempTree)) {
          dota::TreeInfoAbi t{};
          ReadTempTreeLiveSEH(raw, h, t);
          g_Runtime.trees.push_back(t);
        } else if (cm->ancestor_hashes.count(hNpcAdditive)) {
          std::string dname = ReadEntityDesignerNameLive(raw, stride, hdisp);
          if (dname == "npc_dota_thinker") {
            dota::ThinkerInfoAbi th{};
            ReadThinkerInfoSEH(raw, h, &th);
            g_Runtime.thinkers.push_back(th);
          }
        }
      }
    }
  }

  // Fallback dwLocalPlayerPawn
  uintptr_t local_pawn_ptr = globals::client::resolve_dwLocalPlayerPawn();
  uintptr_t local_pawn = 0;
  if (local_pawn_ptr &&
      sdk::schema::safe_read<uintptr_t>(local_pawn_ptr, &local_pawn) &&
      local_pawn) {
    dota::Handle lh =
        HandleFromRawPtrInternal(reinterpret_cast<const void *>(local_pawn));
    if (lh.IsValid())
      g_Runtime.local_hero = lh;
  }

  // Fallback dwGameRules
  if (!g_Runtime.gamerules_ptr) {
    if (uintptr_t gr_addr = globals::client::resolve_dwGameRules()) {
      uintptr_t gr = 0;
      if (sdk::schema::safe_read<uintptr_t>(gr_addr, &gr) && gr) {
        g_Runtime.gamerules_ptr = reinterpret_cast<void *>(gr);
      }
    }
  }

  if (g_Runtime.local_hero.IsValid()) {
    GetOrBuildUnitBundle(g_Runtime.local_hero);
    if (g_Runtime.game_time <= 0.0f) {
      if (void *lraw = ResolveEntityFromHandleRaw(g_Runtime.local_hero)) {
        float st = ReadSimTimeSEH(lraw);
        if (st > 0.0f)
          g_Runtime.game_time = st;
      }
    }
    g_Runtime.controlled_units.push_back(g_Runtime.local_hero);
    if (g_Runtime.local_player_id < 0) {
      if (auto it = g_Runtime.unit_cache.find(g_Runtime.local_hero.raw);
          it != g_Runtime.unit_cache.end()) {
        g_Runtime.local_player_id = it->second.player_id;
      }
    }
  }

  // Controllable hero clones/couriers
  if (g_Runtime.local_player_id >= 0) {
    uint64_t pmask = 1ULL << static_cast<uint32_t>(g_Runtime.local_player_id);
    for (dota::Handle h : g_Runtime.all_heroes) {
      if (h == g_Runtime.local_hero)
        continue;
      if (void *raw = ResolveEntityFromHandleRaw(h)) {
        uint64_t cmask = 0;
        bool is_clone = false;
        ReadHeroControllableSEH(raw, &cmask, &is_clone);
        if ((cmask & pmask) != 0) {
          g_Runtime.controlled_units.push_back(h);
          if (is_clone && !g_Runtime.tempest_double.IsValid()) {
            g_Runtime.tempest_double = h;
          }
        }
      }
    }
    for (dota::Handle h : g_Runtime.all_couriers) {
      if (void *raw = ResolveEntityFromHandleRaw(h)) {
        uint64_t cmask = ReadNpcControllableMaskSEH(raw);
        if ((cmask & pmask) != 0) {
          g_Runtime.controlled_units.push_back(h);
        }
      }
    }
  }

  // GameRules sync
  if (g_Runtime.gamerules_ptr) {
    float gstart = 0.0f, pstart = 0.0f;
    ReadGameRulesStateLiveSEH(
        g_Runtime.gamerules_ptr, &g_Runtime.game_state, &g_Runtime.is_daytime,
        &g_Runtime.is_nightstalker_night, &g_Runtime.time_of_day, &gstart,
        &pstart, g_Runtime.glyph_cd.data(), g_Runtime.scan_cd.data(),
        g_Runtime.scan_charges.data(), 15);
    if (gstart > 0.0f && g_Runtime.game_time >= gstart) {
      g_Runtime.dota_time = g_Runtime.game_time - gstart;
    }
  }

  // PlayerResource economy sync (schema names only; the layout was resolved
  // once from SchemaSystem). Records come from m_vecPlayerTeamData; gold, net
  // worth, farm and earned totals come from C_DOTA_DataNonSpectator's
  // m_vecDataTeam joined by SteamID64, because PlayerResourcePlayerTeamData_t
  // has no gold fields at all.
  g_Runtime.census.live_entities =
      static_cast<uint32_t>(g_Runtime.all_live_entities.size());

  const EconSchemaLayout &econ_layout = EnsureEconSchemaLayout();
  if (g_Runtime.player_resource_ptr) {
    // Player identity sync first: m_vecPlayerData carries the SteamID64 used
    // to join DataTeamPlayer_t to a player slot.
    if (econ_layout.pr_player_data > 0 && econ_layout.pd_size > 0) {
      int32_t sz = 0;
      uintptr_t data = 0;
      uintptr_t blob =
          reinterpret_cast<uintptr_t>(g_Runtime.player_resource_ptr) +
          static_cast<uintptr_t>(econ_layout.pr_player_data);
      if (ReadEmbeddedNetworkVarVectorSEH(blob, client_base, &sz, &data) &&
          data && sz > 0 && sz <= 64) {
        for (int32_t pid = 0; pid < sz; ++pid) {
          uintptr_t elem = data + static_cast<size_t>(pid) *
                                      static_cast<size_t>(econ_layout.pd_size);
          dota::PlayerInfoAbi ident{};
          auto &stats = g_Runtime.player_resource_stats[pid];
          if (ReadPlayerDataIdentitySEH(elem, pid, &ident, &stats))
            MergePlayerIdentityLocked(pid, ident);
          ++g_Runtime.econ_diag.player_data_records;
        }
      }
    }

    if (econ_layout.pr_team_data > 0 && econ_layout.ptd_size > 0) {
      int32_t sz = 0;
      uintptr_t data = 0;
      uintptr_t blob =
          reinterpret_cast<uintptr_t>(g_Runtime.player_resource_ptr) +
          static_cast<uintptr_t>(econ_layout.pr_team_data);
      if (ReadEmbeddedNetworkVarVectorSEH(blob, client_base, &sz, &data) &&
          data && sz > 0 && sz <= 64) {
        for (int32_t pid = 0; pid < sz; ++pid) {
          uintptr_t elem = data + static_cast<size_t>(pid) *
                                      static_cast<size_t>(econ_layout.ptd_size);
          dota::PlayerEconomyAbi econ{};
          auto &stats = g_Runtime.player_resource_stats[pid];
          if (!ReadPlayerTeamDataElemSEH(elem, pid, g_Runtime.game_time,
                                         econ_layout, &econ, &stats,
                                         &g_Runtime.econ_diag))
            continue;
          ++g_Runtime.econ_diag.player_team_data_records;
          if (auto uit = g_Runtime.unit_cache.find(econ.hero.raw);
              uit != g_Runtime.unit_cache.end()) {
            econ.team = uit->second.info.team;
          }
          if (econ.team == dota::Enum::TeamNum::None) {
            if (auto iit = g_Runtime.player_identity.find(pid);
                iit != g_Runtime.player_identity.end()) {
              econ.team = iit->second.team;
            }
          }
          g_Runtime.economies.push_back(econ);
        }
      }
    }
  }

  // Gold/farm block from C_DOTA_DataNonSpectator::m_vecDataTeam. The element ->
  // player mapping is NOT documented for this build; the only data-driven join
  // available is DataTeamPlayer_t::m_iPlayerSteamID against
  // PlayerResourcePlayerData_t::m_iPlayerSteamID. Elements that cannot be
  // joined are counted and dropped, never assigned to a guessed slot.
  if (g_Runtime.data_non_spectator_ptr && econ_layout.dns_data_team > 0 &&
      econ_layout.dtp_size > 0 && !g_Runtime.economies.empty()) {
    std::unordered_map<uint64_t, int32_t> steamid_to_pid;
    for (const auto &[pid, ident] : g_Runtime.player_identity) {
      if (ident.xuid != 0u)
        steamid_to_pid.emplace(ident.xuid, pid);
    }

    int32_t sz = 0;
    uintptr_t data = 0;
    uintptr_t blob =
        reinterpret_cast<uintptr_t>(g_Runtime.data_non_spectator_ptr) +
        static_cast<uintptr_t>(econ_layout.dns_data_team);
    if (!steamid_to_pid.empty() &&
        ReadEmbeddedNetworkVarVectorSEH(blob, client_base, &sz, &data) &&
        data && sz > 0 && sz <= 64) {
      for (int32_t i = 0; i < sz; ++i) {
        uintptr_t elem = data + static_cast<size_t>(i) *
                                    static_cast<size_t>(econ_layout.dtp_size);
        ++g_Runtime.econ_diag.data_team_records;

        uint64_t steamid = 0;
        dota::PlayerEconomyAbi overlay{};
        dota::PlayerResourceStatsAbi stats_overlay{};
        const bool steamid_ok =
            ReadDataTeamPlayerElemSEH(elem, econ_layout, &steamid, &overlay,
                                      &stats_overlay, &g_Runtime.econ_diag);
        auto sit =
            steamid_ok ? steamid_to_pid.find(steamid) : steamid_to_pid.end();
        if (sit == steamid_to_pid.end()) {
          if (!steamid_ok || steamid == 0u)
            ++g_Runtime.econ_diag.data_team_steamid_missing;
          else
            ++g_Runtime.econ_diag.data_team_unjoined;
          continue;
        }
        ++g_Runtime.econ_diag.data_team_joined;
        stats_overlay.player_id = sit->second;
        MergePlayerResourceStatsLocked(
            g_Runtime.player_resource_stats[sit->second], stats_overlay);

        // Overlay onto the matching PlayerResource record. Only bits the
        // reader set are copied, so a partially resolved source can never
        // clear a value that did resolve.
        for (auto &econ : g_Runtime.economies) {
          if (econ.player_id != sit->second)
            continue;
          const uint32_t bits = overlay.valid_mask;
          if (dota::HasEconomyValid(bits, dota::EconomyValid::Gold)) {
            econ.reliable_gold = overlay.reliable_gold;
            econ.unreliable_gold = overlay.unreliable_gold;
            econ.total_gold = overlay.total_gold;
          }
          if (dota::HasEconomyValid(bits, dota::EconomyValid::NetWorth))
            econ.net_worth = overlay.net_worth;
          if (dota::HasEconomyValid(bits, dota::EconomyValid::Farm)) {
            econ.last_hits = overlay.last_hits;
            econ.denies = overlay.denies;
          }
          if (dota::HasEconomyValid(bits, dota::EconomyValid::Earned)) {
            econ.total_earned_gold = overlay.total_earned_gold;
            econ.total_earned_xp = overlay.total_earned_xp;
          }
          econ.hero_damage = overlay.hero_damage;
          econ.tower_damage = overlay.tower_damage;
          econ.valid_mask |= bits;
          break;
        }
      }
    }
  }

  // Derived values run last, once per economy record: GPM/XPM need DOTATime,
  // buyback readiness needs both the cost and the elapsed cooldown.
  for (auto &econ : g_Runtime.economies) {
    if (dota::HasEconomyValid(econ.valid_mask, dota::EconomyValid::Earned) &&
        g_Runtime.dota_time > 0.0f) {
      const float minutes = g_Runtime.dota_time / 60.0f;
      if (minutes > 0.0f) {
        econ.gpm = static_cast<float>(econ.total_earned_gold) / minutes;
        econ.xpm = static_cast<float>(econ.total_earned_xp) / minutes;
        econ.valid_mask |= static_cast<uint32_t>(dota::EconomyValid::GpmXpm);
      }
    }
    if (dota::HasEconomyValid(econ.valid_mask,
                              dota::EconomyValid::BuybackCost) &&
        dota::HasEconomyValid(econ.valid_mask, dota::EconomyValid::Gold) &&
        econ.buyback_cooldown <= 0.0f && econ.total_gold >= econ.buyback_cost) {
      econ.can_buyback = true;
      econ.valid_mask |=
          static_cast<uint32_t>(dota::EconomyValid::BuybackReady);
    }
  }

  std::sort(
      g_Runtime.economies.begin(), g_Runtime.economies.end(),
      [](const dota::PlayerEconomyAbi &a, const dota::PlayerEconomyAbi &b) {
        return a.player_id < b.player_id;
      });
  g_Runtime.econ_diag.economy_records =
      static_cast<uint32_t>(g_Runtime.economies.size());
}

void UpdateFoWAwarenessLocked() {
  const float now_t = g_Runtime.game_time;
  for (dota::Handle h : g_Runtime.all_heroes) {
    auto uit = g_Runtime.unit_cache.find(h.raw);
    if (uit == g_Runtime.unit_cache.end())
      continue;
    const CachedUnitBundle &b = uit->second;
    const dota::HeroInfo &info = b.info;

    if (!info.is_dormant) {
      auto &ls = g_Runtime.last_seen_heroes[h.raw];
      dota::Vec3 vel{};
      if (ls.is_valid && !ls.is_in_fow) {
        float dt = now_t - ls.last_seen_game_time;
        if (dt > 1e-4f) {
          vel = (info.pos - ls.last_pos) * (1.0f / dt);
        } else {
          vel = ls.last_velocity;
        }
      }
      ls.hero = h;
      ls.last_pos = info.pos;
      ls.last_velocity = vel;
      ls.last_seen_game_time = now_t;
      ls.fow_duration = 0.0f;
      ls.max_reach_radius = 0.0f;
      ls.last_hp = info.hp;
      ls.last_mana = info.mana;
      ls.is_in_fow = false;
      ls.is_valid = true;
      if (info.move_speed > 0.0f) {
        g_Runtime.last_known_hero_speed[h.raw] = info.move_speed;
      }

      for (const auto &act : b.actions) {
        if (act.cd_rem > 0.0f) {
          g_Runtime.ability_cd_end_time[act.id.raw] = now_t + act.cd_rem;
        } else {
          g_Runtime.ability_cd_end_time.erase(act.id.raw);
        }
      }
    } else {
      auto ls_it = g_Runtime.last_seen_heroes.find(h.raw);
      if (ls_it != g_Runtime.last_seen_heroes.end() && ls_it->second.is_valid) {
        auto &ls = ls_it->second;
        ls.is_in_fow = true;
        ls.fow_duration = (std::max)(0.0f, now_t - ls.last_seen_game_time);
        float spd = info.move_speed;
        if (spd <= 0.0f) {
          if (auto sit = g_Runtime.last_known_hero_speed.find(h.raw);
              sit != g_Runtime.last_known_hero_speed.end()) {
            spd = sit->second;
          }
        }
        spd = (std::max)(spd, 300.0f);
        ls.max_reach_radius = ls.fow_duration * spd;
      }
    }
  }
}

// Lock-free replica of host_impl::HealthPred_IncomingDamage scoped for
// BeginTick, where g_Runtime.mtx (+ g_Mock.mtx in mock mode) is already held:
// reads only g_Runtime (caller must hold g_Runtime.mtx) and never touches
// Schema/Data/mock maps, so it cannot double-lock the non-recursive
// g_Mock.mtx (that double-lock threw across the ABI boundary). Scope is
// deliberately attack-only (right-click focus fire): attack-projectile damage
// uses the 55.0 fallback (no m_iDamageMin schema read) and ability
// projectiles contribute 0 (no Data_EvalAbilitySpecial, which locks
// g_Mock.mtx). Live-engine parity for ability nukes is UNVERIFIED.
float ComputeMonitorIncomingLocked(dota::Handle target, float now) {
  if (!target.IsValid())
    return 0.0f;
  auto tit = g_Runtime.unit_cache.find(target.raw);
  if (tit == g_Runtime.unit_cache.end() || !tit->second.info.is_alive)
    return 0.0f;
  const float armor = tit->second.info.armor;
  const float phys_mult =
      (std::max)(0.05f,
                 1.0f - (0.06f * armor) / (1.0f + 0.06f * std::fabs(armor)));
  float total = 0.0f;
  for (const auto &atk : g_Runtime.attacks) {
    if (atk.target != target)
      continue;
    const float rem = atk.impact_time - now;
    if (rem >= 0.0f && rem <= 1.0f) {
      const float raw_dmg = atk.damage > 0.0f ? atk.damage : 50.0f;
      total += raw_dmg * phys_mult;
    }
  }
  for (const auto &proj : g_Runtime.tracking_projectiles) {
    if (proj.target != target || !proj.is_attack)
      continue;
    const float dist = proj.pos.Dist2D(tit->second.info.pos);
    const float rem = (proj.speed > 1.0f) ? (dist / proj.speed) : 0.0f;
    if (rem <= 1.0f)
      total += 55.0f * phys_mult;
  }
  return (std::max)(0.0f, total);
}
} // namespace host
