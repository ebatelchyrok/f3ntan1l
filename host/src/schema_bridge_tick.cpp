#include "ability_specials_lookup.hpp"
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
// behavior change. // -> schema_bridge_tick.cpp
namespace host {
// ==================== SchemaBridge ====================

void SchemaBridge::Initialize() {
  std::lock_guard<std::mutex> lock(g_ServiceMtx);
  g_Services[dota::IOrderService::ID] = {&g_DefaultOrderService, 0};
  g_Services[dota::ITinkerBrainService::ID] = {&g_DefaultTinkerService, 0};
}

void SchemaBridge::Shutdown() {
  const bool in_detach = g_InDllDetach.load(std::memory_order_acquire);
  const bool terminating =
      g_HostProcessTerminating.load(std::memory_order_acquire);
  g_JobSystem.Shutdown(in_detach, terminating);
  // SAM-179: фоновый писарь останавливается после осушения очереди
  // (join без лоадер-лока: поток ждёт только condition_variable).
  host::IoShutdown();
  if (terminating) {
    return;
  }

  {
    std::lock_guard<std::recursive_mutex> lock(g_Runtime.mtx);
    g_Runtime.unit_cache.clear();
    g_Runtime.action_cache.clear();
    g_Runtime.buff_cache.clear();
    g_Runtime.all_heroes.clear();
    g_Runtime.all_creeps.clear();
    g_Runtime.all_towers.clear();
    g_Runtime.all_buildings.clear();
    g_Runtime.all_couriers.clear();
    g_Runtime.all_live_entities.clear();
    g_Runtime.controlled_units.clear();
    g_Runtime.trees.clear();
    g_Runtime.runes.clear();
    g_Runtime.physical_items.clear();
    g_Runtime.thinkers.clear();
    g_Runtime.wards.clear();
    g_Runtime.tracking_projectiles.clear();
    g_Runtime.linear_projectiles.clear();
    g_Runtime.attacks.clear();
    // M3: reset handle_id generations with the stores so no stale identity
    // state leaks across host sessions (game_time restarts at 0).
    g_Runtime.projectile_track = {};
    g_Runtime.economies.clear();
    g_Runtime.player_identity.clear();
    g_Runtime.player_resource_stats.clear();
    g_Runtime.team_stats.clear();
    g_Runtime.team_handles.fill({});
    g_Runtime.data_non_spectator_handle = {};
    g_Runtime.data_non_spectator_ptr = nullptr;
    g_Runtime.class_census.clear();
    g_Runtime.class_census_index.clear();
    g_Runtime.census = {};
    g_Runtime.econ_diag = {};
    g_Runtime.last_seen_heroes.clear();
    g_Runtime.last_known_hero_speed.clear();
    g_Runtime.ability_cd_end_time.clear();
    g_Runtime.focusfire_sigs.clear();
    g_Runtime.fow_camp_last_fire.clear();
  }
  {
    std::lock_guard<std::mutex> mlock(g_MenuMtx);
    g_MenuWidgets.clear();
    g_MenuSearch.clear();
    g_MenuPathIndex.clear();
    g_ConfigProfiles.clear();
  }
  g_RenderTelemetry.Reset();
  ClearAllHotState();
}

void SchemaBridge::BeginTick(uint32_t tick_count, float frame_dt) {
  // SAM-57: тик пула (бюджет тика для Jobs_TickRemainingNs, метка снапшотов).
  g_JobSystem.BeginTick(tick_count, frame_dt);
  // SAM-179 (K-13): прокачка ядерных колёс таймеров (игровой поток).
  host::KernelTimersPump(tick_count);
  // Lazy engine interface resolution: the only production trigger. Never in
  // DllMain, so a missing module / faulting CreateInterface cannot break
  // attach; failures are retried with a coarse tick backoff.
  host::engine::EngineInterfaces::Get().ResolveAllPending(tick_count);

  {
    std::lock_guard<std::mutex> mlock(g_MenuMtx);
    for (auto &[id, w] : g_MenuWidgets) {
      if (w.kind == 4 && w.vk > 0) {
        bool down =
            g_Mock.enabled
                ? (g_Mock.input.keys_down.count(static_cast<uint32_t>(w.vk)) &&
                   g_Mock.input.keys_down.at(static_cast<uint32_t>(w.vk)))
                : ((GetAsyncKeyState(w.vk) & 0x8000) != 0);
        if (w.key_mode == 0) {
          w.bval = down;
        } else {
          if (down && !w.prev_key_down)
            w.toggle_state = !w.toggle_state;
          w.bval = w.toggle_state;
        }
        w.prev_key_down = down;
      }
    }
  }

  std::vector<dota::Handle> ev_created_ents;
  std::vector<dota::Handle> ev_destroyed_ents;
  std::vector<dota::ModifierEventPayload> ev_created_mods;
  std::vector<dota::ModifierEventPayload> ev_destroyed_mods;
  std::vector<dota::GameStateChangeAbi> ev_state_changes;
  std::vector<dota::TrackingProjectileAbi> ev_tracking_projs;
  std::vector<dota::AttackEventAbi> ev_attacks;
  std::vector<dota::Handle> ev_spawned;
  std::vector<dota::Handle> ev_dying;
  std::vector<dota::DormantEvent> ev_dormant;
  std::vector<dota::Handle> ev_inventory;
  std::vector<dota::ModifierEventPayload> ev_mod_upd;
  float ev_dt = 0.0f;
  std::vector<dota::RoshanStatusAbi> ev_roshan;
  std::vector<dota::TeleportInfoAbi> ev_tp_started;
  std::vector<dota::TeleportInfoAbi> ev_tp_ended;
  std::vector<dota::LinearProjectileEventAbi> ev_lin_create;
  std::vector<uint32_t> ev_lin_destroy;
  std::vector<dota::EntityKilledEventAbi> ev_killed;
  std::vector<uint32_t> ev_keys;
  std::vector<dota::FocusFireAlertAbi> ev_focusfire;
  std::vector<dota::FoWCampActivityAbi> ev_fowcamp;
  bool ev_gameend = false;

  {
    std::unique_lock<std::mutex> mlock(g_Mock.mtx, std::defer_lock);
    if (g_Mock.enabled)
      mlock.lock();
    std::lock_guard<std::recursive_mutex> lock(g_Runtime.mtx);

    g_Runtime.tick_count = tick_count;
    if (frame_dt > 0.0f)
      g_Runtime.frame_dt = frame_dt;
    {
      std::lock_guard<std::mutex> ilock(g_Ind.mtx);
      EnsureClockInitLocked();
      LARGE_INTEGER now_qpc{};
      QueryPerformanceCounter(&now_qpc);
      if (g_Ind.last_tick_qpc != 0) {
        uint64_t delta =
            static_cast<uint64_t>(now_qpc.QuadPart) - g_Ind.last_tick_qpc;
        g_Ind.last_elapsed_us =
            static_cast<uint32_t>((delta * 1'000'000ULL) / g_Ind.qpc_freq);
      }
      g_Ind.last_tick_qpc = static_cast<uint64_t>(now_qpc.QuadPart);
      // SAM-118: arena flip moved to FrameTickArm (FentanylTick entry), so
      // plugin callbacks published after BeginTick stay inside the same half.
      if (g_Ind.planner_tick != tick_count) {
        g_Ind.planner_tick = tick_count;
        g_Ind.planner_claims.clear();
        g_Ind.preempted_scopes.clear();
      }
    }

    if (g_Mock.enabled) {
      // SAM-162: граница тика — единственное место публикации версии кольца.
      SyncRuntimeFromMockLocked(true);

      // Key transition accounting for Input_WasKeyPressed in Mock Mode
      g_Mock.input.pressed_this_tick.clear();
      for (const auto &[vk, down] : g_Mock.input.keys_down) {
        bool prev = false;
        if (auto pit = g_Mock.input.prev_keys_down.find(vk);
            pit != g_Mock.input.prev_keys_down.end()) {
          prev = pit->second;
        }
        if (down && !prev)
          g_Mock.input.pressed_this_tick[vk] = true;
      }
      g_Mock.input.prev_keys_down = g_Mock.input.keys_down;

      ev_tracking_projs.swap(g_Mock.pending_tracking_events);
      ev_attacks.swap(g_Mock.pending_attack_events);
      // M3 read-poll hardening: the per-tick vectors are the poll-vs-event
      // reconciliation point. Bound them to engine capacity (1024) so an
      // unbounded mock/test feed can never widen the serve-side window.
      // Keep newest: latest state wins at reconciliation.
      constexpr size_t kM3Cap = host::ProjectileTrackState::kStoreCap;
      if (ev_tracking_projs.size() > kM3Cap) {
        ev_tracking_projs.erase(
            ev_tracking_projs.begin(),
            ev_tracking_projs.begin() +
                static_cast<ptrdiff_t>(ev_tracking_projs.size() - kM3Cap));
      }
    } else {
      g_Runtime.all_heroes.clear();
      g_Runtime.all_creeps.clear();
      g_Runtime.all_towers.clear();
      g_Runtime.all_buildings.clear();
      g_Runtime.all_couriers.clear();
      g_Runtime.all_live_entities.clear();
      g_Runtime.controlled_units.clear();
      g_Runtime.live_class_infos.clear();
      g_Runtime.trees.clear();
      g_Runtime.runes.clear();
      g_Runtime.physical_items.clear();
      g_Runtime.thinkers.clear();
      g_Runtime.wards.clear();
      g_Runtime.economies.clear();
      g_Runtime.player_identity.clear();
      g_Runtime.player_resource_stats.clear();
      g_Runtime.team_stats.clear();
      g_Runtime.team_handles.fill({});
      g_Runtime.data_non_spectator_handle = {};
      g_Runtime.data_non_spectator_ptr = nullptr;
      g_Runtime.class_census.clear();
      g_Runtime.class_census_index.clear();
      g_Runtime.census = {};
      g_Runtime.econ_diag = {};
      g_Runtime.tempest_double = {};
      g_Runtime.local_hero = {};
      g_Runtime.gamerules_handle = {};
      g_Runtime.gamerules_ptr = nullptr;
      g_Runtime.player_resource_handle = {};
      g_Runtime.player_resource_ptr = nullptr;
      g_Runtime.local_controller_handle = {};

      // Poll Windows keyboard transitions in live mode
      g_Runtime.live_pressed_this_tick.clear();
      for (uint32_t vk = 1; vk < 256; ++vk) {
        bool down = (GetAsyncKeyState(static_cast<int>(vk)) & 0x8000) != 0;
        bool prev = g_Runtime.live_prev_keys_down[vk];
        g_Runtime.live_keys_down[vk] = down;
        if (down && !prev)
          g_Runtime.live_pressed_this_tick[vk] = true;
        g_Runtime.live_prev_keys_down[vk] = down;
      }

      uintptr_t client = GetClientBase();
      if (client) {
        ScanLiveEntityChunksLocked(client);
      }
      {
        std::lock_guard<std::mutex> ilock(g_Ind.mtx);
        RebuildSoACacheLocked();
        // SAM-162: граница тика — единственное место публикации версии кольца.
        PublishSnapshotLocked();
      }
    }

    UpdateFoWAwarenessLocked();

    // Refresh monitor snapshots (mock + live share unit_cache/buff_cache).
    // Runs before delta computation so events below observe fresh state.
    {
      auto ci_contains = [](std::string_view hay,
                            std::string_view needle) noexcept -> bool {
        if (needle.empty())
          return true;
        if (hay.size() < needle.size())
          return false;
        for (size_t i = 0; i + needle.size() <= hay.size(); ++i) {
          bool eq = true;
          for (size_t j = 0; j < needle.size(); ++j) {
            const auto ca = static_cast<unsigned char>(hay[i + j]);
            const auto cb = static_cast<unsigned char>(needle[j]);
            if (std::tolower(ca) != std::tolower(cb)) {
              eq = false;
              break;
            }
          }
          if (eq)
            return true;
        }
        return false;
      };

      // --- Roshan: EntityKind::Roshan or npc_dota_roshan class/unit name ---
      dota::RoshanStatusAbi new_rosh = g_Runtime.emitted_roshan;
      bool rosh_found = false;
      for (const auto &[raw, b] : g_Runtime.unit_cache) {
        const bool is_rosh = (b.info.kind == dota::EntityKind::Roshan) ||
                             ci_contains(b.unit_name, "roshan") ||
                             ci_contains(b.class_name, "roshan");
        if (!is_rosh)
          continue;
        rosh_found = true;
        new_rosh.is_alive = b.info.is_alive;
        new_rosh.estimated_hp = b.info.is_alive ? b.info.hp : 0.0f;
        new_rosh.current_pit_pos = b.info.pos;
        new_rosh.location = (b.info.pos.y >= 0.0f)
                                ? dota::Enum::RoshanLocation::TopPit
                                : dota::Enum::RoshanLocation::BotPit;
        // Best-effort: no verified GameRules respawn field, keep 0.
        new_rosh.min_respawn_time = 0.0f;
        new_rosh.max_respawn_time = 0.0f;
        break;
      }
      if (rosh_found) {
        const dota::RoshanStatusAbi &old_rosh = g_Runtime.emitted_roshan;
        const bool changed =
            !g_Runtime.emitted_roshan_valid ||
            new_rosh.is_alive != old_rosh.is_alive ||
            new_rosh.estimated_hp != old_rosh.estimated_hp ||
            new_rosh.current_pit_pos.x != old_rosh.current_pit_pos.x ||
            new_rosh.current_pit_pos.y != old_rosh.current_pit_pos.y ||
            new_rosh.current_pit_pos.z != old_rosh.current_pit_pos.z ||
            new_rosh.location != old_rosh.location ||
            new_rosh.min_respawn_time != old_rosh.min_respawn_time ||
            new_rosh.max_respawn_time != old_rosh.max_respawn_time;
        if (changed) {
          ev_roshan.push_back(new_rosh);
          g_Runtime.emitted_roshan = new_rosh;
          g_Runtime.emitted_roshan_valid = true;
        }
        std::lock_guard<std::mutex> olock(g_Omni.mtx);
        g_Omni.roshan = new_rosh;
      }

      // --- Teleports: units carrying modifier_teleporting ---
      const dota::Hash32 kTpHash = dota::Hash("modifier_teleporting");
      std::vector<dota::TeleportInfoAbi> new_tps;
      for (const auto &[braw, bi] : g_Runtime.buff_cache) {
        if (bi.name_hash != kTpHash)
          continue;
        auto uit = g_Runtime.unit_cache.find(bi.parent.raw);
        if (uit == g_Runtime.unit_cache.end())
          continue;
        dota::TeleportInfoAbi tp{};
        tp.hero = bi.parent;
        tp.start_pos = uit->second.info.pos;
        tp.end_pos = uit->second.info.pos; // best-effort: destination unknown
        tp.player_color = {};
        tp.end_game_time = bi.die_time;
        new_tps.push_back(tp);
      }
      for (const auto &tp : new_tps) {
        bool known = false;
        for (const auto &old : g_Runtime.emitted_tps) {
          if (old.hero == tp.hero) {
            known = true;
            break;
          }
        }
        if (!known)
          ev_tp_started.push_back(tp);
      }
      for (const auto &old : g_Runtime.emitted_tps) {
        bool gone = true;
        for (const auto &tp : new_tps) {
          if (tp.hero == old.hero) {
            gone = false;
            break;
          }
        }
        if (gone)
          ev_tp_ended.push_back(old);
      }
      g_Runtime.emitted_tps = new_tps;
      {
        std::lock_guard<std::mutex> olock(g_Omni.mtx);
        g_Omni.active_tps = new_tps;
      }

      // --- Neutral camps: discover boxes (parity with Camp_GetBoxes), then
      // count neutral creeps inside each box. is_stacked = count > 1. ---
      if (g_Runtime.camp_boxes.empty()) {
        std::vector<dota::CampBoxInfoAbi> boxes;
        uint32_t sid = 1;
        for (const auto &[hraw, b] : g_Runtime.unit_cache) {
          if (!ci_contains(b.class_name, "NeutralSpawner"))
            continue;
          dota::CampBoxInfoAbi box{};
          box.id = sid++;
          box.tier = 1;
          box.center = b.info.pos;
          box.box_min = {b.info.pos.x - 350.0f, b.info.pos.y - 350.0f,
                         b.info.pos.z - 128.0f};
          box.box_max = {b.info.pos.x + 350.0f, b.info.pos.y + 350.0f,
                         b.info.pos.z + 256.0f};
          boxes.push_back(box);
        }
        if (boxes.empty()) {
          // Fallback camp coordinates, same as Camp_GetBoxes.
          const dota::Vec3 kFallbacks[4] = {
              {3200.0f, -4500.0f, 128.0f},
              {4300.0f, -3600.0f, 128.0f},
              {-3200.0f, 4500.0f, 128.0f},
              {-4300.0f, 3600.0f, 128.0f},
          };
          const uint8_t kTiers[4] = {0, 2, 0, 2};
          for (size_t i = 0; i < 4; ++i) {
            dota::CampBoxInfoAbi box{};
            box.id = static_cast<uint32_t>(i + 1);
            box.tier = kTiers[i];
            box.center = kFallbacks[i];
            box.box_min = {kFallbacks[i].x - 350.0f, kFallbacks[i].y - 350.0f,
                           kFallbacks[i].z - 128.0f};
            box.box_max = {kFallbacks[i].x + 350.0f, kFallbacks[i].y + 350.0f,
                           kFallbacks[i].z + 256.0f};
            boxes.push_back(box);
          }
        }
        g_Runtime.camp_boxes = boxes;
      }
      {
        std::vector<dota::CampInfoAbi> new_camps;
        new_camps.reserve(g_Runtime.camp_boxes.size());
        for (const auto &box : g_Runtime.camp_boxes) {
          int32_t inside = 0;
          for (dota::Handle ch : g_Runtime.all_creeps) {
            auto cit = g_Runtime.unit_cache.find(ch.raw);
            if (cit == g_Runtime.unit_cache.end())
              continue;
            const CachedUnitBundle &cb = cit->second;
            if (!cb.info.is_alive)
              continue;
            const bool is_neutral = (cb.info.team == dota::Team::Neutral) ||
                                    (cb.info.kind == dota::EntityKind::Creep &&
                                     (ci_contains(cb.unit_name, "neutral") ||
                                      ci_contains(cb.class_name, "neutral")));
            if (!is_neutral)
              continue;
            const dota::Vec3 &p = cb.info.pos;
            if (p.x >= box.box_min.x && p.x <= box.box_max.x &&
                p.y >= box.box_min.y && p.y <= box.box_max.y) {
              ++inside;
            }
          }
          dota::CampInfoAbi camp{};
          camp.id = box.id;
          camp.tier = box.tier;
          camp.pos = box.center;
          camp.is_stacked = inside > 1;
          new_camps.push_back(camp);
        }
        std::lock_guard<std::mutex> olock(g_Omni.mtx);
        g_Omni.neutral_camps = std::move(new_camps);
      }

      // --- Linear projectile create/destroy deltas ---
      std::unordered_set<uint32_t> curr_lin;
      curr_lin.reserve(g_Runtime.linear_projectiles.size());
      for (const auto &lp : g_Runtime.linear_projectiles) {
        curr_lin.insert(lp.handle_id);
        if (g_Runtime.emitted_linear_ids.find(lp.handle_id) ==
            g_Runtime.emitted_linear_ids.end()) {
          ev_lin_create.push_back(lp);
        }
      }
      for (uint32_t prev : g_Runtime.emitted_linear_ids) {
        if (curr_lin.find(prev) == curr_lin.end())
          ev_lin_destroy.push_back(prev);
      }
      g_Runtime.emitted_linear_ids = std::move(curr_lin);

      // --- Key press transitions (mock + live share the shape) ---
      if (g_Mock.enabled) {
        for (const auto &[vk, on] : g_Mock.input.pressed_this_tick) {
          if (on)
            ev_keys.push_back(vk);
        }
      } else {
        for (const auto &[vk, on] : g_Runtime.live_pressed_this_tick) {
          if (on)
            ev_keys.push_back(vk);
        }
      }
    }

    // --- Focus-fire + FoW camp activity monitors (mock + live share caches).
    // Victims: local hero/allies with low HP; attackers: unique hostile
    // sources from active attacks, tracking projectiles and recent damage
    // (cap 16); incoming attack damage via ComputeMonitorIncomingLocked
    // (1s window; HealthPred itself cannot run here — it takes g_Mock.mtx).
    // Events fire on change/threshold only (per-victim signature dedupe).
    {
      dota::Enum::TeamNum local_team = dota::Enum::TeamNum::None;
      if (g_Runtime.local_hero.IsValid()) {
        if (auto lit = g_Runtime.unit_cache.find(g_Runtime.local_hero.raw);
            lit != g_Runtime.unit_cache.end()) {
          local_team = lit->second.info.team;
        }
      }
      if (local_team != dota::Enum::TeamNum::None) {
        const float now = g_Runtime.game_time;
        std::unordered_set<uint64_t> seen_victims;
        for (dota::Handle vh : g_Runtime.all_heroes) {
          auto vit = g_Runtime.unit_cache.find(vh.raw);
          if (vit == g_Runtime.unit_cache.end())
            continue;
          const CachedUnitBundle &vb = vit->second;
          if (vb.info.team != local_team)
            continue;
          if (!vb.info.is_alive || vb.info.is_dormant)
            continue;
          if (vb.info.max_hp <= 0.0f)
            continue;
          if (vb.info.hp / vb.info.max_hp > 0.65f)
            continue; // low-HP victims only
          const float incoming = ComputeMonitorIncomingLocked(vh, now);
          if (incoming <= 0.0f)
            continue;
          dota::Handle seen[16]{};
          uint32_t n = 0;
          auto push_unique = [&](dota::Handle src) {
            if (!src.IsValid() || src == vh || n >= 16)
              return;
            dota::Enum::TeamNum st = dota::Enum::TeamNum::None;
            if (auto sit = g_Runtime.unit_cache.find(src.raw);
                sit != g_Runtime.unit_cache.end()) {
              st = sit->second.info.team;
            }
            if (st != dota::Enum::TeamNum::None && st == local_team)
              return; // own-team sources are not focus fire
            for (uint32_t i = 0; i < n; ++i) {
              if (seen[i] == src)
                return;
            }
            seen[n++] = src;
          };
          for (const auto &atk : g_Runtime.attacks) {
            if (atk.target != vh)
              continue;
            const float rem = atk.impact_time - now;
            if (rem >= 0.0f && rem <= 1.0f)
              push_unique(atk.source);
          }
          for (const auto &proj : g_Runtime.tracking_projectiles) {
            if (proj.target != vh)
              continue;
            push_unique(proj.source);
          }
          for (const auto &dh : g_Runtime.damage_history) {
            if (dh.target != vh)
              continue;
            const float dt = now - dh.game_time;
            if (dt >= 0.0f && dt <= 1.0f)
              push_unique(dh.source);
          }
          if (n == 0)
            continue;
          dota::FocusFireAlertAbi alert{};
          alert.victim = vh;
          for (uint32_t i = 0; i < n; ++i)
            alert.attackers[i] = seen[i];
          alert.attacker_count = n;
          alert.incoming_lethal_damage_in_1s = incoming;
          uint64_t sig = 14695981039346656037ull;
          sig = (sig ^ vh.raw) * 1099511628211ull;
          for (uint32_t i = 0; i < n; ++i)
            sig = (sig ^ seen[i].raw) * 1099511628211ull;
          sig = (sig ^ static_cast<uint64_t>(incoming * 10.0f)) *
                1099511628211ull;
          seen_victims.insert(vh.raw);
          auto fit = g_Runtime.focusfire_sigs.find(vh.raw);
          if (fit == g_Runtime.focusfire_sigs.end() || fit->second != sig) {
            ev_focusfire.push_back(alert);
            g_Runtime.focusfire_sigs[vh.raw] = sig;
          }
        }
        for (auto it = g_Runtime.focusfire_sigs.begin();
             it != g_Runtime.focusfire_sigs.end();) {
          if (seen_victims.find(it->first) == seen_victims.end())
            it = g_Runtime.focusfire_sigs.erase(it);
          else
            ++it;
        }

        // FoW camp activity: an enemy hero inside the fog (dormant or last
        // seen in FoW) lurking near a neutral camp. Per-camp 5s debounce.
        std::vector<dota::CampInfoAbi> camps;
        {
          std::lock_guard<std::mutex> olock(g_Omni.mtx);
          camps = g_Omni.neutral_camps;
        }
        for (const auto &camp : camps) {
          auto cfit = g_Runtime.fow_camp_last_fire.find(camp.id);
          if (cfit != g_Runtime.fow_camp_last_fire.end() &&
              (now - cfit->second) < 5.0f)
            continue;
          dota::Handle suspect{};
          dota::Vec3 suspect_pos{};
          for (dota::Handle eh : g_Runtime.all_heroes) {
            auto eit = g_Runtime.unit_cache.find(eh.raw);
            if (eit == g_Runtime.unit_cache.end())
              continue;
            const CachedUnitBundle &eb = eit->second;
            if (eb.info.team == dota::Enum::TeamNum::None ||
                eb.info.team == local_team)
              continue;
            if (!eb.info.is_alive)
              continue;
            if (eb.info.pos.Dist2D(camp.pos) > 700.0f)
              continue;
            bool in_fow = eb.info.is_dormant;
            if (!in_fow) {
              if (auto lsit = g_Runtime.last_seen_heroes.find(eh.raw);
                  lsit != g_Runtime.last_seen_heroes.end() &&
                  lsit->second.is_valid && lsit->second.is_in_fow) {
                in_fow = true;
              }
            }
            if (!in_fow)
              continue;
            suspect = eh;
            suspect_pos = eb.info.pos;
            break;
          }
          if (!suspect.IsValid())
            continue;
          dota::FoWCampActivityAbi activity{};
          activity.camp = camp;
          activity.suspected_enemy = suspect;
          activity.last_particle_pos = suspect_pos;
          ev_fowcamp.push_back(activity);
          g_Runtime.fow_camp_last_fire[camp.id] = now;
        }
      }
    }

    // Compute Entity Create/Destroy Deltas
    std::unordered_set<uint64_t> curr_entities;
    curr_entities.reserve(g_Runtime.all_live_entities.size());
    for (dota::Handle h : g_Runtime.all_live_entities) {
      curr_entities.insert(h.raw);
      if (g_Runtime.emitted_entities.find(h.raw) ==
          g_Runtime.emitted_entities.end()) {
        ev_created_ents.push_back(h);
      }
    }
    for (uint64_t prev_raw : g_Runtime.emitted_entities) {
      if (curr_entities.find(prev_raw) == curr_entities.end()) {
        ev_destroyed_ents.push_back({prev_raw});
      }
    }
    g_Runtime.emitted_entities = std::move(curr_entities);

    std::unordered_set<uint64_t> seen_units;
    seen_units.reserve(g_Runtime.unit_cache.size());
    for (const auto &[raw, bundle] : g_Runtime.unit_cache) {
      seen_units.insert(raw);
      bool alive = bundle.info.is_alive;
      bool dormant = bundle.info.is_dormant;
      uint64_t sig = 14695981039346656037ull;
      for (dota::Handle item : bundle.items)
        sig = (sig ^ item.raw) * 1099511628211ull;
      auto watched = g_Runtime.unit_watch.find(raw);
      if (watched == g_Runtime.unit_watch.end()) {
        g_Runtime.unit_watch[raw] = {alive, dormant, sig};
        if (alive)
          ev_spawned.push_back(dota::Handle{raw});
      } else {
        if (watched->second.alive && !alive)
          ev_dying.push_back(dota::Handle{raw});
        else if (!watched->second.alive && alive)
          ev_spawned.push_back(dota::Handle{raw});
        if (watched->second.dormant != dormant)
          ev_dormant.push_back(dota::DormantEvent{dota::Handle{raw}, dormant});
        if (watched->second.items != sig)
          ev_inventory.push_back(dota::Handle{raw});
        watched->second.alive = alive;
        watched->second.dormant = dormant;
        watched->second.items = sig;
      }
    }
    for (auto it = g_Runtime.unit_watch.begin();
         it != g_Runtime.unit_watch.end();) {
      if (seen_units.find(it->first) == seen_units.end())
        it = g_Runtime.unit_watch.erase(it);
      else
        ++it;
    }

    std::unordered_set<uint64_t> seen_buffs;
    seen_buffs.reserve(g_Runtime.buff_cache.size());
    for (const auto &[braw, bi] : g_Runtime.buff_cache) {
      seen_buffs.insert(braw);
      auto watched = g_Runtime.buff_watch.find(braw);
      if (watched == g_Runtime.buff_watch.end()) {
        g_Runtime.buff_watch[braw] = {bi.stacks, bi.duration};
      } else if (watched->second.stacks != bi.stacks ||
                 std::fabs(watched->second.duration - bi.duration) > 0.05f) {
        ev_mod_upd.push_back({dota::CNPC(bi.parent), dota::CModifier(bi.id)});
        watched->second.stacks = bi.stacks;
        watched->second.duration = bi.duration;
      }
    }
    for (auto it = g_Runtime.buff_watch.begin();
         it != g_Runtime.buff_watch.end();) {
      if (seen_buffs.find(it->first) == seen_buffs.end())
        it = g_Runtime.buff_watch.erase(it);
      else
        ++it;
    }
    ev_dt = g_Runtime.frame_dt;

    // Compute Modifier Create/Destroy Deltas
    std::unordered_map<uint64_t, dota::Handle> curr_buffs;
    curr_buffs.reserve(g_Runtime.buff_cache.size());
    for (const auto &[braw, bi] : g_Runtime.buff_cache) {
      curr_buffs[braw] = bi.parent;
      if (g_Runtime.emitted_buff_parents.find(braw) ==
          g_Runtime.emitted_buff_parents.end()) {
        ev_created_mods.push_back(
            {dota::CNPC(bi.parent), dota::CModifier(bi.id)});
      }
    }
    for (const auto &[prev_braw, par] : g_Runtime.emitted_buff_parents) {
      if (curr_buffs.find(prev_braw) == curr_buffs.end()) {
        ev_destroyed_mods.push_back(
            {dota::CNPC(par), dota::CModifier(dota::Handle{prev_braw})});
      }
    }
    g_Runtime.emitted_buff_parents = std::move(curr_buffs);

    // Compute GameState Deltas
    if (g_Runtime.emitted_game_state_valid) {
      if (g_Runtime.emitted_game_state != g_Runtime.game_state) {
        ev_state_changes.push_back({g_Runtime.emitted_game_state,
                                    g_Runtime.game_state, g_Runtime.game_time});
        g_Runtime.emitted_game_state = g_Runtime.game_state;
      }
    } else {
      if (g_Runtime.game_state != dota::Enum::GameState::Init) {
        ev_state_changes.push_back({dota::Enum::GameState::Init,
                                    g_Runtime.game_state, g_Runtime.game_time});
      }
      g_Runtime.emitted_game_state = g_Runtime.game_state;
      g_Runtime.emitted_game_state_valid = true;
    }

    // Attribute kills: last damage record per dying target.
    for (dota::Handle h : ev_dying) {
      dota::EntityKilledEventAbi kill{};
      kill.target = h;
      kill.game_time = g_Runtime.game_time;
      for (auto it = g_Runtime.damage_history.rbegin();
           it != g_Runtime.damage_history.rend(); ++it) {
        if (it->target == h) {
          kill.source = it->source;
          kill.ability = it->ability;
          break;
        }
      }
      ev_killed.push_back(kill);
    }

    // GameEnd fires once per entry into PostGame.
    if (g_Runtime.game_state == dota::Enum::GameState::PostGame) {
      if (!g_Runtime.emitted_gameend_fired) {
        ev_gameend = true;
        g_Runtime.emitted_gameend_fired = true;
      }
    } else {
      g_Runtime.emitted_gameend_fired = false;
    }
  }

  // Publish all deltas without holding runtime/mock mutexes
  for (const auto &st : ev_state_changes) {
    g_EventBus.Publish(dota::Hash64Str("OnGameStateChange"), &st, sizeof(st));
  }
  for (dota::Handle h : ev_destroyed_ents) {
    g_EventBus.Publish(dota::Hash64Str("OnEntityDestroy"), &h, sizeof(h));
  }
  for (dota::Handle h : ev_created_ents) {
    g_EventBus.Publish(dota::Hash64Str("OnEntityCreate"), &h, sizeof(h));
  }
  for (const auto &mp : ev_destroyed_mods) {
    g_EventBus.Publish(dota::Hash64Str("OnModifierDestroy"), &mp, sizeof(mp));
  }
  for (const auto &mp : ev_created_mods) {
    g_EventBus.Publish(dota::Hash64Str("OnModifierCreate"), &mp, sizeof(mp));
  }
  for (const auto &tp : ev_tracking_projs) {
    g_EventBus.Publish(dota::Hash64Str("OnTrackingProjectile"), &tp,
                       sizeof(tp));
  }
  for (const auto &atk : ev_attacks) {
    g_EventBus.Publish(dota::Hash64Str("OnAttackStart"), &atk, sizeof(atk));
  }
  for (const auto &alert : ev_focusfire) {
    g_EventBus.Publish(dota::Hash64Str("OnFocusFire"), &alert, sizeof(alert));
  }
  for (const auto &activity : ev_fowcamp) {
    g_EventBus.Publish(dota::Hash64Str("OnFoWCampActivity"), &activity,
                       sizeof(activity));
  }
  g_EventBus.Publish(dota::Hash64Str("OnUpdateEx"), &ev_dt, sizeof(ev_dt));
  for (dota::Handle h : ev_spawned)
    FeedNoteSpawn(h);
  for (dota::Handle h : ev_dying)
    FeedNoteDying(h);
  for (const auto &ev : ev_dormant)
    g_EventBus.Publish(dota::Hash64Str("OnSetDormant"), &ev, sizeof(ev));
  for (dota::Handle h : ev_inventory)
    g_EventBus.Publish(dota::Hash64Str("OnUnitInventoryUpdated"), &h,
                       sizeof(h));
  for (const auto &ev : ev_mod_upd)
    g_EventBus.Publish(dota::Hash64Str("OnModifierUpdate"), &ev, sizeof(ev));
  for (const auto &r : ev_roshan) {
    g_EventBus.Publish(dota::Hash64Str("OnRoshanChanged"), &r, sizeof(r));
  }
  for (const auto &tp : ev_tp_started) {
    dota::TeleportChangedAbi ev{tp, true};
    g_EventBus.Publish(dota::Hash64Str("OnTeleportChanged"), &ev, sizeof(ev));
  }
  for (const auto &tp : ev_tp_ended) {
    dota::TeleportChangedAbi ev{tp, false};
    g_EventBus.Publish(dota::Hash64Str("OnTeleportChanged"), &ev, sizeof(ev));
  }
  for (const auto &lp : ev_lin_create) {
    g_EventBus.Publish(dota::Hash64Str("OnLinearProjectileCreate"), &lp,
                       sizeof(lp));
  }
  for (uint32_t id : ev_lin_destroy) {
    g_EventBus.Publish(dota::Hash64Str("OnLinearProjectileDestroy"), &id,
                       sizeof(id));
  }
  for (const auto &k : ev_killed) {
    g_EventBus.Publish(dota::Hash64Str("OnEntityKilled"), &k, sizeof(k));
  }
  if (ev_gameend) {
    g_EventBus.Publish(dota::Hash64Str("OnGameEnd"), nullptr, 0);
    // SAM-191: fresh match for the single ladder — per-match counters reset,
    // modules disabled till match end restart (MatchBoundary).
    GetModuleManager().NotifyMatchEnd();
  }
  for (uint32_t vk : ev_keys) {
    dota::KeyEventAbi kev{};
    kev.key = static_cast<dota::Enum::KeyCode>(vk);
    kev.event = dota::Enum::KeyEvent::KeyDown;
    g_EventBus.Publish(dota::Hash64Str("OnKeyEvent"), &kev, sizeof(kev));
  }

  // Drain queued main-tick jobs outside g_Runtime.mtx / g_Mock.mtx
  g_JobSystem.DrainMainTickJobs();
}

EventBus &GetEventBus() { return g_EventBus; }
ModuleManager &GetModuleManager() { return g_ModuleManager; }
SchemaBridge &GetSchemaBridge() { return g_SchemaBridge; }

// --- Controlled-environment quota dispatch (host side) ---
// Per-module quotas ride on top of the historical global aggregate:
// every module-attributed byte is charged to the module AND to the global
// counters, so Crt_GetQuotaUsedBytes() keeps its legacy meaning while
// FentanylCoffModuleStats() exposes the per-module split.

void *QuotaAllocForEnv(CoffEnvironment *env, size_t size,
                       size_t align) noexcept {
  // Untagged legacy entry: class Plugin, unknown allocation site.
  return QuotaAllocTaggedForEnv(env, size, align,
                                static_cast<uint8_t>(dota::MemClass::Plugin),
                                0, 0);
}

// SAM-174: class- and site-tagged module-heap alloc. Same quota path as
// QuotaAllocForEnv, plus the class/site record for the leak ledger and the
// per-class accounting read via Mem_ClassStats. An out-of-range class is a
// caller bug: fail loudly with nullptr (symmetric with the strict
// Mem_ClassStats read), never silently re-tag as Plugin.
void *QuotaAllocTaggedForEnv(CoffEnvironment *env, size_t size, size_t align,
                             uint8_t mem_class, uint32_t file_hash,
                             uint32_t line) noexcept {
  if (mem_class >= IndustrialState::kMemClassCount)
    return nullptr;
  size_t sz = size ? size : 1;
  size_t al = align > sizeof(void *) ? align : sizeof(void *);
  const uint8_t cls = mem_class;
  // Reserve module quota first (lock-free CAS; exact under contention).
  if (env) {
    size_t used = env->quota_used.load(std::memory_order_relaxed);
    for (;;) {
      size_t limit = env->quota_limit.load(std::memory_order_relaxed);
      if (used + sz > limit)
        return nullptr;
      if (env->quota_used.compare_exchange_weak(used, used + sz,
                                                std::memory_order_relaxed,
                                                std::memory_order_relaxed))
        break;
    }
  }
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    if (g_Ind.quota_used_bytes + sz > g_Ind.quota_limit_bytes) {
      if (env)
        env->quota_used.fetch_sub(sz, std::memory_order_relaxed);
      return nullptr;
    }
    g_Ind.quota_used_bytes += sz;
    if (g_Ind.quota_used_bytes > g_Ind.quota_peak_bytes)
      g_Ind.quota_peak_bytes = g_Ind.quota_used_bytes; // SAM-118: peak
  }
  void *ptr = _aligned_malloc(sz, al);
  if (!ptr) {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    g_Ind.quota_used_bytes -= sz;
    if (env)
      env->quota_used.fetch_sub(sz, std::memory_order_relaxed);
    return nullptr;
  }
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    IndustrialState::QuotaAllocRecord rec{};
    rec.size = sz;
    rec.env = env;
    rec.owner_module = env != nullptr ? env->module_id : 0;
    rec.mem_class = cls;
    rec.file_hash = file_hash;
    rec.line = line;
    g_Ind.quota_alloc_sizes[reinterpret_cast<uintptr_t>(ptr)] = rec;
    g_Ind.AddClassUsage(env, cls, sz);
  }
  // SAM-118: every heap byte committed during a tick bumps the counter.
  if (g_Ind.tick_alloc_armed.load(std::memory_order_relaxed))
    g_Ind.tick_alloc_count.fetch_add(1, std::memory_order_relaxed);
  return ptr;
}

// SAM-118: saturating credit of a module's arena footprint (caller holds
// g_Ind.mtx). CAS loop mirrors QuotaFreeForEnv so a concurrent heap-side
// charge cannot slip under the subtraction.
void CreditArenaEnvLocked(CoffEnvironment *env, size_t bytes) noexcept {
  if (!env || bytes == 0)
    return;
  size_t prev = env->quota_used.load(std::memory_order_relaxed);
  for (;;) {
    const size_t credit = prev < bytes ? prev : bytes;
    if (credit == 0)
      return;
    if (env->quota_used.compare_exchange_weak(prev, prev - credit,
                                              std::memory_order_relaxed,
                                              std::memory_order_relaxed))
      return;
  }
}

// SAM-118: flip the frame-arena halves (previous tick's data keeps its
// grace until the next flip recycles it), then reset + arm the per-tick
// allocation counter. Called at the top of FentanylTick, before BeginTick.
void FrameTickArm() noexcept {
  std::lock_guard<std::mutex> lock(g_Ind.mtx);
  const uint32_t incoming = g_Ind.arena_active ^ 1u;
  const size_t freed = g_Ind.arena_half_offset[incoming];
  g_Ind.quota_used_bytes = g_Ind.quota_used_bytes >= freed
                               ? g_Ind.quota_used_bytes - freed
                               : 0;
  for (size_t i = 0; i < g_Ind.arena_half_env_n[incoming]; ++i)
    CreditArenaEnvLocked(g_Ind.arena_half_env[incoming][i].env,
                         g_Ind.arena_half_env[incoming][i].bytes);
  g_Ind.arena_half_env_n[incoming] = 0;
  g_Ind.arena_half_offset[incoming] = 0;
  // SAM-174 round 2: the recycled half carries no live bump bytes anymore,
  // so its per-class counters reset on the flip (Arena_Reset already does
  // the same for the active half) — Mem_ClassStats stays exact.
  for (size_t c = 0; c < host::IndustrialState::kMemClassCount; ++c) {
    g_Ind.arena_half_class_bytes[incoming][c] = 0;
    g_Ind.arena_half_class_count[incoming][c] = 0;
  }
  // SAM-174 review round 1: the tag log names the same dead bytes.
  g_Ind.arena_half_taglog_n[incoming] = 0;
  g_Ind.arena_active = incoming;
  g_Ind.tick_alloc_count.store(0, std::memory_order_relaxed);
  g_Ind.tick_alloc_armed.store(true, std::memory_order_relaxed);
  g_Ind.tick_thread_hash.store(
      static_cast<uint64_t>(
          std::hash<std::thread::id>{}(std::this_thread::get_id())),
      std::memory_order_relaxed);
  g_Ind.tick_in_progress.store(true, std::memory_order_relaxed);
  // SAM-127: queued overlay plugin edits land between ticks, while no tick
  // owns entity memory (Inspector_QueuePluginEdit enqueues from the overlay;
  // the write verb re-checks the thread gate). No-op in release builds.
  host_impl::Inspector_FlushPendingEdits();
}

// SAM-118: freeze the tick counter; QA reads it via
// FentanylTickAllocCountForTest. A missed disarm self-heals: the next
// FrameTickArm resets the count before re-arming.
void FrameTickDisarm() noexcept {
  g_Ind.tick_alloc_armed.store(false, std::memory_order_relaxed);
  g_Ind.tick_in_progress.store(false, std::memory_order_relaxed);
  g_Ind.tick_alloc_last.store(
      g_Ind.tick_alloc_count.load(std::memory_order_relaxed),
      std::memory_order_relaxed);
}

// SAM-174 round 2: single guarded-span drain shared by Mem_FreeGuarded,
// QuotaFreeForEnv (cross-guard) and Mem_Free. True when ptr was live.
bool FreeGuardedIfPresent(void *ptr) noexcept {
  if (ptr == nullptr)
    return false;
  void *base = nullptr;
  size_t user_bytes = 0;
  size_t charged = 0;
  CoffEnvironment *owner = nullptr;
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    auto it = g_Ind.guarded_allocs.find(reinterpret_cast<uintptr_t>(ptr));
    if (it == g_Ind.guarded_allocs.end())
      return false;
    base = it->second.base;
    user_bytes = it->second.user_bytes;
    charged = it->second.charged_bytes;
    owner = it->second.env;
    constexpr uint8_t kClass = static_cast<uint8_t>(dota::MemClass::Plugin);
    g_Ind.RemoveClassUsage(it->second.env, kClass, user_bytes);
    g_Ind.quota_used_bytes =
        g_Ind.quota_used_bytes >= charged
            ? g_Ind.quota_used_bytes - charged
            : 0;
    g_Ind.guarded_allocs.erase(it);
  }
  // Module-side credit mirrors QuotaFreeForEnv (saturating CAS: a racing
  // sweep may have zeroed the env already).
  if (owner != nullptr && charged > 0) {
    size_t prev = owner->quota_used.load(std::memory_order_relaxed);
    while (prev < charged && !owner->quota_used.compare_exchange_weak(
                                 prev, size_t{0}, std::memory_order_relaxed,
                                 std::memory_order_relaxed)) {
    }
    if (prev >= charged)
      owner->quota_used.fetch_sub(charged, std::memory_order_relaxed);
  }
#ifndef NDEBUG
  // Debug-only use-after-free trap over the user range (F-23); release pays
  // no memset here, the span is released right below.
  std::memset(ptr, 0xDD, user_bytes);
#endif
  VirtualFree(base, 0, MEM_RELEASE);
  return true;
}

void QuotaFreeForEnv(CoffEnvironment *env_hint, void *ptr, size_t size,
                     size_t /*align*/) noexcept {
  if (!ptr)
    return;
  // Cross-guard first: a guarded pointer never reaches _aligned_free (that
  // would corrupt the heap); the span drain above owns its accounting.
  if (FreeGuardedIfPresent(ptr))
    return;
  IndustrialState::QuotaAllocRecord rec{};
  bool found = false;
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    auto it = g_Ind.quota_alloc_sizes.find(reinterpret_cast<uintptr_t>(ptr));
    if (it != g_Ind.quota_alloc_sizes.end()) {
      rec = it->second;
      found = true;
      g_Ind.quota_used_bytes = (g_Ind.quota_used_bytes >= rec.size)
                                   ? (g_Ind.quota_used_bytes - rec.size)
                                   : 0;
      g_Ind.quota_alloc_sizes.erase(it);
      g_Ind.RemoveClassUsage(rec.env, rec.mem_class, rec.size);
    } else if (size > 0 && g_Ind.quota_used_bytes >= size) {
      g_Ind.quota_used_bytes -= size;
    }
  }
  if (!found && size == 0) {
    // Unknown pointer with no size proof (a double-freed guarded span, a
    // foreign block): never feed it to _aligned_free — a released
    // VirtualAlloc span is not heap memory. Silent no-op, symmetric with
    // Mem_FreeGuarded. The sized legacy path below is untouched: a caller
    // that vouches with a size keeps the old contract.
    return;
  }
  CoffEnvironment *owner = found ? rec.env : env_hint;
  size_t charged = found ? rec.size : size;
  if (owner && charged > 0) {
    size_t prev = owner->quota_used.load(std::memory_order_relaxed);
    while (prev < charged && !owner->quota_used.compare_exchange_weak(
                                 prev, size_t{0}, std::memory_order_relaxed,
                                 std::memory_order_relaxed)) {
    }
    if (prev >= charged)
      owner->quota_used.fetch_sub(charged, std::memory_order_relaxed);
  }
#ifndef NDEBUG
  // SAM-174 round 1 (review, F-23): wipe only ledger-owned ranges. A second
  // free of the same pointer misses the ledger — memsetting the
  // caller-supplied size there would scribble a dead or already-reused chunk.
  if (found && rec.size > 0)
    std::memset(ptr, 0xDD, rec.size);
#endif
  _aligned_free(ptr);
}

size_t QuotaAllocSize(const void *ptr) noexcept {
  if (!ptr)
    return 0;
  std::lock_guard<std::mutex> lock(g_Ind.mtx);
  auto it = g_Ind.quota_alloc_sizes.find(reinterpret_cast<uintptr_t>(ptr));
  return it != g_Ind.quota_alloc_sizes.end() ? it->second.size : 0;
}

// Free every outstanding allocation owned by env (leak sweep on unload so
// one generation can never pollute the next or the global aggregate).
void SweepQuotaForModule(CoffEnvironment *env) noexcept {
  if (!env)
    return;
  struct DeadBlock {
    void *ptr = nullptr;  // heap pointer (_aligned_free) or span base
    void *user = nullptr; // debug-wipe range start (user block)
    size_t size = 0;      // debug-wipe range length
    bool guarded = false;
  };
  std::vector<DeadBlock> dead;
  struct LeakedInfo {
    void *ptr = nullptr;
    size_t size = 0;
    uint8_t mem_class = 0;
    uint32_t file_hash = 0;
    uint32_t line = 0;
    bool guarded = false;
  };
  std::vector<LeakedInfo> leaked;
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    for (const auto &[key, rec] : g_Ind.quota_alloc_sizes) {
      if (rec.env == env)
        dead.push_back({reinterpret_cast<void *>(key),
                        reinterpret_cast<void *>(key), rec.size, false});
    }
    for (const DeadBlock &d : dead) {
      auto it = g_Ind.quota_alloc_sizes.find(reinterpret_cast<uintptr_t>(d.ptr));
      if (it != g_Ind.quota_alloc_sizes.end()) {
        const auto &rec = it->second;
        leaked.push_back({d.ptr, rec.size, rec.mem_class, rec.file_hash,
                          rec.line, false});
        g_Ind.quota_used_bytes =
            (g_Ind.quota_used_bytes >= rec.size)
                ? (g_Ind.quota_used_bytes - rec.size)
                : 0;
        // SAM-174 round 2: the per-module split drains with the ledger
        // record (RemoveClassUsage drops global + per-module together).
        g_Ind.RemoveClassUsage(rec.env, rec.mem_class, rec.size);
        g_Ind.quota_alloc_sizes.erase(it);
      }
    }
    // SAM-174: same sweep for dev guard-page blocks (the unload must not
    // leave reserved address space behind either).
    for (const auto &[key, grec] : g_Ind.guarded_allocs) {
      if (grec.env != env)
        continue;
      dead.push_back({grec.base, reinterpret_cast<void *>(key),
                      grec.user_bytes, true});
      leaked.push_back({reinterpret_cast<void *>(key), grec.user_bytes,
                        static_cast<uint8_t>(dota::MemClass::Plugin),
                        grec.file_hash, grec.line, true});
      // SAM-174 round 2: guarded bytes live in the per-module ledger too
      // (AddClassUsage on alloc), so the sweep drains both sides here.
      g_Ind.RemoveClassUsage(
          grec.env, static_cast<uint8_t>(dota::MemClass::Plugin),
          grec.user_bytes);
      // SAM-174 review round 1: guarded blocks joined the quota on alloc,
      // so the sweep credits it back (the module side is zeroed below).
      g_Ind.quota_used_bytes =
          g_Ind.quota_used_bytes >= grec.charged_bytes
              ? g_Ind.quota_used_bytes - grec.charged_bytes
              : 0;
    }
    for (const auto &li : leaked) {
      if (li.guarded)
        g_Ind.guarded_allocs.erase(reinterpret_cast<uintptr_t>(li.ptr));
    }
    // SAM-118: drop the module's arena footprint records (its quota_used is
    // zeroed below; committed arena bytes stay in the global quota charge
    // until the next flip recycles the half — host-held, unattributed).
    // SAM-174 round 1 (review): the swept slot's class split drains from the
    // matching global arena_half_class_* counters too, otherwise
    // Mem_ClassStats would keep counting the dead module's Frame/Tick bytes
    // until the flip while Mem_ModuleClassStats already reads zero.
    for (uint32_t h = 0; h < 2; ++h) {
      auto &uses = g_Ind.arena_half_env[h];
      size_t &n = g_Ind.arena_half_env_n[h];
      for (size_t i = 0; i < n;) {
        if (uses[i].env == env) {
          for (size_t c = 0; c < host::IndustrialState::kMemClassCount; ++c) {
            size_t &gb = g_Ind.arena_half_class_bytes[h][c];
            const size_t sb = uses[i].class_bytes[c];
            gb = gb >= sb ? gb - sb : 0;
            size_t &gc = g_Ind.arena_half_class_count[h][c];
            const size_t sc = uses[i].class_count[c];
            gc = gc > sc ? gc - sc : 0;
          }
          uses[i] = uses[n - 1];
          --n;
        } else {
          ++i;
        }
      }
      // SAM-174 review round 1: drop the swept module's tag-log entries
      // (counter-neutral: the slot path above already drained the bytes).
      // Order-preserving compact — the log's LIFO order must survive.
      auto &taglog = g_Ind.arena_half_taglog[h];
      size_t &tag_n = g_Ind.arena_half_taglog_n[h];
      size_t w = 0;
      for (size_t r = 0; r < tag_n; ++r) {
        if (taglog[r].env == env)
          continue;
        if (w != r)
          taglog[w] = taglog[r];
        ++w;
      }
      tag_n = w;
    }
    env->quota_used.store(0, std::memory_order_relaxed);
  }
  for (const DeadBlock &d : dead) {
#ifndef NDEBUG
    // SAM-174 round 2 (F-23): swept ranges trap the next reader in debug;
    // release releases without the wipe.
    if (d.user != nullptr && d.size > 0)
      std::memset(d.user, 0xDD, d.size);
#endif
    if (d.guarded)
      VirtualFree(d.ptr, 0, MEM_RELEASE);
    else
      _aligned_free(d.ptr);
  }
  // SAM-174: dev leak report — every block the plugin never returned, with
  // its address, class and allocation site. Silent when nothing leaked.
  for (const auto &li : leaked) {
    char msg[256]{};
    std::snprintf(msg, sizeof(msg),
                  "[Fentanyl] MemLeak: module=%llu ptr=%p %llu bytes class=%u "
                  "file_hash=0x%08X line=%u%s\n",
                  static_cast<unsigned long long>(env->module_id), li.ptr,
                  static_cast<unsigned long long>(li.size), li.mem_class,
                  li.file_hash, li.line, li.guarded ? " guarded" : "");
    OutputDebugStringA(msg);
  }
}

// true = owner дренирован, модуль можно выгружать; false = карантин
// (§6.4 Р7): задачи живы, память плагина и образ трогать нельзя.
bool CancelJobsByOwner(uint64_t owner_token) noexcept {
  if (owner_token != 0)
    return g_JobSystem.CancelByOwner(owner_token);
  return true;
}

// Erase every widget created by module_id in ids (callbacks cleared first
// so no dangling host->freed-image call can fire afterwards).
void ClearMenuWidgetsForModule(uint64_t module_id,
                               const std::vector<uint64_t> &ids) noexcept {
  if (module_id == 0 || ids.empty())
    return;
  // Menu widgets are shared by path-hash dedup across modules (DLLs, the
  // test harness and successive hot-reload generations resolve the same
  // paths). Erase a widget only when no other LOADED module still tracks
  // it; otherwise just detach callbacks that point into the unloading
  // image so no dangling host->plugin call can fire afterwards.
  std::lock_guard<std::mutex> lock(g_MenuMtx);
  for (uint64_t id : ids) {
    auto it = g_MenuWidgets.find(id);
    if (it == g_MenuWidgets.end())
      continue;
    const bool shared =
        GetModuleManager().IsMenuWidgetTrackedElsewhere(module_id, id);
    if (!shared) {
      // Clear first, then erase: any concurrent Menu_Set* finds nothing.
      it->second.cb = nullptr;
      it->second.cb_ctx = nullptr;
      g_MenuWidgets.erase(it);
      for (auto pit = g_MenuPathIndex.begin(); pit != g_MenuPathIndex.end();) {
        if (pit->second == id)
          pit = g_MenuPathIndex.erase(pit);
        else
          ++pit;
      }
      g_MenuSearch.erase(id);
    } else {
      auto *cb_env =
          CoffEnvForAddress(reinterpret_cast<const void *>(it->second.cb));
      auto *ctx_env = CoffEnvForAddress(it->second.cb_ctx);
      if ((it->second.cb && cb_env && cb_env->module_id == module_id) ||
          (it->second.cb_ctx && ctx_env && ctx_env->module_id == module_id)) {
        it->second.cb = nullptr;
        it->second.cb_ctx = nullptr;
      }
    }
  }
}

void UninterceptNetForModule(const std::vector<uint64_t> &ids) noexcept {
  if (ids.empty())
    return;
  std::lock_guard<std::mutex> lock(g_Omni.mtx);
  auto &v = g_Omni.net_interceptors;
  v.erase(std::remove_if(v.begin(), v.end(),
                         [&ids](const PacketInterceptEntry &e) {
                           return std::find(ids.begin(), ids.end(), e.id) !=
                                  ids.end();
                         }),
          v.end());
}
} // namespace host
