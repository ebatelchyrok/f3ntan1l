// Included directly inside namespace host / host_impl from schema_bridge.cpp

// ==================== World Queries, Economy, Shop, Courier
// ====================

namespace {

template <typename T>
size_t CopyVecOut(const std::vector<T> &src, T *out_buf,
                  size_t max_count) noexcept {
  if (!out_buf || max_count == 0)
    return 0;
  size_t n = (std::min)(max_count, src.size());
  for (size_t i = 0; i < n; ++i)
    out_buf[i] = src[i];
  return n;
}

// M3 projectile read-poll hardening: every poll read goes through the
// existing SEH guard (host::SafeCopyBytesSEH, same pattern as
// schema_bridge_probe.cpp:71-111). Each ABI struct is copied atomically:
// any fault fails the whole read closed (returns 0, empty result), never a
// partially-copied struct. The hard cap mirrors the engine
// C_DOTA_ProjectileManager MAX_PROJECTILES array (1024); over-cap stores
// are truncated, never served. Named constexpr only (AGENTS.md: host .inl
// numeric caps are fine as named constexpr).
//
// M3 checklist item 1: the live manager identity gate must live in HOST
// only (never a literal in sdk/include; SDK sees only ABI structs). Per the
// actuation plan (docs/dota_internals/actuation_paths.md section 1.3) the
// owner is the GameSystem singleton reached through the UserMsg create chain,
// and the live filler is still UNRESOLVED (U-poll). The current serve path
// below reads only the mock/runtime store (no live manager dereference), so
// it stays gated by TTL/cap/SEH. When the live filler lands, its manager
// gate must resolve the vtable shape via PE-pattern + SEH probe (no baked
// VA), fail closed on unreadable memory, and add zero ABI surface.

template <typename T>
size_t CopyVecOutCappedSEH(const std::vector<T> &src, T *out_buf,
                           size_t max_count, size_t hard_cap) noexcept {
  if (!out_buf || max_count == 0)
    return 0;
  size_t n = (std::min)(max_count, src.size());
  if (n > hard_cap)
    n = hard_cap;
  for (size_t i = 0; i < n; ++i) {
    if (!host::SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(&src[i]),
                                &out_buf[i], sizeof(T)))
      return 0;
  }
  return n;
}

} // namespace

size_t World_GetCreeps(dota::Handle *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.all_creeps, out_buf, max_count);
}

size_t World_GetTowers(dota::Handle *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.all_towers, out_buf, max_count);
}

size_t World_GetBuildings(dota::Handle *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.all_buildings, out_buf, max_count);
}

size_t World_GetCouriers(dota::Handle *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.all_couriers, out_buf, max_count);
}

size_t World_GetTrees(dota::TreeInfoAbi *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.trees, out_buf, max_count);
}

size_t World_GetRunes(dota::RuneInfoAbi *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.runes, out_buf, max_count);
}

size_t World_GetPhysicalItems(dota::PhysicalItemInfoAbi *out_buf,
                              size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.physical_items, out_buf, max_count);
}

size_t World_GetThinkers(dota::ThinkerInfoAbi *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.thinkers, out_buf, max_count);
}

size_t World_GetWards(dota::WardInfoAbi *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.wards, out_buf, max_count);
}

size_t World_GetMapObjectives(dota::Hash32 kind_hash, dota::Handle *out_buf,
                              size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::vector<dota::Handle> candidates;
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    candidates = host::g_Runtime.all_live_entities;
  }
  size_t written = 0;
  for (dota::Handle h : candidates) {
    if (written >= max_count)
      break;
    if (kind_hash == 0 || Schema_IsA(h, dota::Hash("client"), kind_hash)) {
      out_buf[written++] = h;
    }
  }
  return written;
}

int32_t Player_GetLocalID() {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  if (host::g_Runtime.local_player_id >= 0)
    return host::g_Runtime.local_player_id;
  return Hero_GetPlayerID(host::g_Runtime.local_hero);
}

size_t Player_GetAllEconomies(dota::PlayerEconomyAbi *out_buf,
                              size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.economies, out_buf, max_count);
}

bool Player_GetEconomy(int32_t player_id, dota::PlayerEconomyAbi *out_econ) {
  if (player_id < 0 || !out_econ)
    return false;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  for (const auto &e : host::g_Runtime.economies) {
    if (e.player_id == player_id) {
      *out_econ = e;
      return true;
    }
  }
  return false;
}

bool Player_GetPlayerInfo(int32_t player_id, dota::PlayerInfoAbi *out_info) {
  if (player_id < 0 || !out_info)
    return false;

  // Mock records are owned by g_Mock and take precedence; live identity is
  // cached per tick by ScanLiveEntityChunksLocked. Lock order matches
  // MockReset/MockSetPlayerEconomy: g_Mock first, then g_Runtime.
  dota::PlayerInfoAbi identity{};
  bool has_identity_record = false;
  bool mock_mode = false;
  {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    mock_mode = host::g_Mock.enabled;
    if (mock_mode) {
      if (auto it = host::g_Mock.player_identities.find(player_id);
          it != host::g_Mock.player_identities.end()) {
        identity = it->second;
        has_identity_record = true;
      }
    }
  }

  std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
  dota::PlayerInfoAbi info{};
  info.player_id = player_id;
  if (has_identity_record) {
    info = identity;
    info.player_id = player_id;
  } else if (!mock_mode) {
    if (auto it = host::g_Runtime.player_identity.find(player_id);
        it != host::g_Runtime.player_identity.end()) {
      info = it->second;
      info.player_id = player_id;
      has_identity_record = info.has_identity || info.is_bot || info.is_hltv;
    }
  }

  // Economy is the fallback for the team (and the sole reason to answer true
  // when no identity record exists).
  dota::PlayerEconomyAbi econ{};
  const bool has_econ = Player_GetEconomy(player_id, &econ);
  if (has_econ && info.team == dota::Enum::TeamNum::None)
    info.team = econ.team;

  if (!has_identity_record && !has_econ)
    return false;

  // Derived, never synthesized: each flag below came from a real field.
  info.has_identity = info.has_identity || info.name_hash != 0u ||
                      info.xuid != 0u || info.is_bot || info.is_hltv;
  *out_info = info;
  return true;
}

bool Player_GetResourceStats(int32_t player_id,
                             dota::PlayerResourceStatsAbi *out_stats) {
  if (player_id < 0 || !out_stats)
    return false;
  {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    if (host::g_Mock.enabled) {
      const auto it = host::g_Mock.player_resource_stats.find(player_id);
      if (it == host::g_Mock.player_resource_stats.end())
        return false;
      *out_stats = it->second;
      return true;
    }
  }
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  const auto it = host::g_Runtime.player_resource_stats.find(player_id);
  if (it == host::g_Runtime.player_resource_stats.end())
    return false;
  *out_stats = it->second;
  return true;
}

bool Player_GetResourceSummary(dota::PlayerResourceSummaryAbi *out_summary) {
  if (!out_summary)
    return false;
  *out_summary = {};
  {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    if (host::g_Mock.enabled) {
      std::unordered_map<int32_t, bool> joined{};
      std::unordered_map<int32_t, dota::Enum::TeamNum> teams{};
      for (const auto &[pid, info] : host::g_Mock.player_identities) {
        joined[pid] = false;
        teams[pid] = info.team;
      }
      for (const auto &[pid, econ] : host::g_Mock.economies) {
        joined.try_emplace(pid, false);
        teams[pid] = econ.team;
      }
      for (const auto &[pid, stats] : host::g_Mock.player_resource_stats) {
        joined.try_emplace(pid, false);
        joined[pid] =
            dota::HasPlayerResourceStatValid(
                stats.valid_mask, dota::PlayerResourceStatValid::Identity) &&
            stats.fully_joined;
      }
      out_summary->valid = true;
      out_summary->total_players = static_cast<int32_t>(joined.size());
      out_summary->all_joined = !joined.empty();
      for (const auto &[pid, is_joined] : joined) {
        const auto team_it = teams.find(pid);
        if (team_it != teams.end() &&
            (team_it->second == dota::Enum::TeamNum::Radiant ||
             team_it->second == dota::Enum::TeamNum::Dire))
          ++out_summary->team_players;
        out_summary->all_joined = out_summary->all_joined && is_joined;
      }
      return true;
    }
  }

  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  std::unordered_map<int32_t, bool> joined{};
  std::unordered_map<int32_t, dota::Enum::TeamNum> teams{};
  for (const auto &[pid, info] : host::g_Runtime.player_identity) {
    joined[pid] = false;
    teams[pid] = info.team;
  }
  for (const auto &econ : host::g_Runtime.economies) {
    joined.try_emplace(econ.player_id, false);
    teams[econ.player_id] = econ.team;
  }
  for (const auto &[pid, stats] : host::g_Runtime.player_resource_stats) {
    joined.try_emplace(pid, false);
    joined[pid] =
        dota::HasPlayerResourceStatValid(
            stats.valid_mask, dota::PlayerResourceStatValid::Identity) &&
        stats.fully_joined;
  }
  out_summary->valid = host::g_Runtime.player_resource_ptr != nullptr;
  out_summary->total_players = static_cast<int32_t>(joined.size());
  out_summary->all_joined = !joined.empty();
  for (const auto &[pid, is_joined] : joined) {
    const auto team_it = teams.find(pid);
    if (team_it != teams.end() &&
        (team_it->second == dota::Enum::TeamNum::Radiant ||
         team_it->second == dota::Enum::TeamNum::Dire))
      ++out_summary->team_players;
    out_summary->all_joined = out_summary->all_joined && is_joined;
  }
  return out_summary->valid;
}

bool Player_GetEconomyDiagnostics(dota::EconomyDiagnosticsAbi *out_diag) {
  if (!out_diag)
    return false;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  *out_diag = host::g_Runtime.econ_diag;
  return true;
}

bool Team_GetStats(dota::Enum::TeamNum team, dota::TeamStatsAbi *out_stats) {
  if (!out_stats)
    return false;
  *out_stats = {};
  out_stats->team = team;
  if (team == dota::Enum::TeamNum::None)
    return false;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  for (const auto &record : host::g_Runtime.team_stats) {
    if (record.team != team)
      continue;
    dota::TeamStatsAbi stats = record;
    if (!stats.valid) {
      // Never publish numbers from an unresolved/partial read: only the
      // provenance (entity + read_mask) survives.
      stats.score = 0;
      stats.hero_kills = 0;
      stats.tower_kills = 0;
      stats.barracks_kills = 0;
    }
    *out_stats = stats;
    return stats.valid;
  }
  const size_t tidx = static_cast<size_t>(team);
  if (tidx < host::g_Runtime.team_handles.size()) {
    out_stats->team_entity = host::g_Runtime.team_handles[tidx];
  }
  return false;
}

bool World_GetCensus(dota::WorldCensusAbi *out_census) {
  if (!out_census)
    return false;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  *out_census = host::g_Runtime.census;
  return true;
}

size_t World_GetClassCensus(dota::ClassCensusEntryAbi *out_buf,
                            size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  const auto &src = host::g_Runtime.class_census;
  const size_t n = (std::min)(max_count, src.size());
  for (size_t i = 0; i < n; ++i)
    out_buf[i] = src[i];
  return n;
}

size_t Player_GetQuickBuy(int32_t player_id, dota::Hash32 *out_item_ids,
                          size_t max_count) {
  if (!out_item_ids || max_count == 0)
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  if (auto it = host::g_Runtime.quick_buy.find(player_id);
      it != host::g_Runtime.quick_buy.end()) {
    return CopyVecOut(it->second, out_item_ids, max_count);
  }
  return 0;
}

int32_t Shop_GetItemCostById(dota::Hash32 item_id_hash) {
  if (item_id_hash == 0)
    return 0;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    if (auto it = host::g_Mock.item_costs.find(item_id_hash);
        it != host::g_Mock.item_costs.end()) {
      return it->second;
    }
    for (const auto &[_, act] : host::g_Mock.actions) {
      if (act.info.name_hash == item_id_hash && act.cost > 0)
        return act.cost;
    }
  }
  return host::LookupCanonicalItemCost(item_id_hash);
}

bool Shop_CanPurchase(dota::Hash32 item_id_hash, dota::Handle buyer) {
  if (item_id_hash == 0)
    return false;
  dota::Handle h = buyer.IsValid() ? buyer : Heroes_GetLocal();
  if (!h.IsValid())
    return false;

  int32_t cost = Shop_GetItemCostById(item_id_hash);
  int32_t pid = Hero_GetPlayerID(h);
  if (pid < 0 && h == host::g_Runtime.local_hero) {
    pid = Player_GetLocalID();
  }
  dota::PlayerEconomyAbi econ{};
  if (pid < 0 || !Player_GetEconomy(pid, &econ)) {
    return false;
  }
  if (econ.total_gold < cost)
    return false;

  dota::Enum::TeamNum team = Entity_GetTeamNum(h);
  if (team == dota::Enum::TeamNum::None)
    team = econ.team;
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    if (auto it = host::g_Runtime.item_stock.find(item_id_hash);
        it != host::g_Runtime.item_stock.end()) {
      size_t tidx = static_cast<size_t>(team);
      if (tidx < 15 && it->second[tidx] <= 0)
        return false;
    }
  }
  return true;
}

int32_t Shop_GetStockCount(dota::Hash32 item_id_hash,
                           dota::Enum::TeamNum team) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  if (auto it = host::g_Runtime.item_stock.find(item_id_hash);
      it != host::g_Runtime.item_stock.end()) {
    size_t tidx = static_cast<size_t>(team);
    if (tidx < 15)
      return it->second[tidx];
  }
  if (item_id_hash == dota::Hash("item_ward_observer") ||
      item_id_hash == dota::Hash("item_ward_sentry") ||
      item_id_hash == dota::Hash("item_smoke_of_deceit") ||
      item_id_hash == dota::Hash("item_gem")) {
    return 1;
  }
  return -1;
}

dota::Enum::CourierState Courier_GetState(dota::Handle courier) {
  if (!courier.IsValid())
    return dota::Enum::CourierState::Init;
  if (host::g_Mock.enabled) {
    int32_t st = static_cast<int32_t>(dota::Enum::CourierState::Idle);
    const dota::Hash32 chain[1] = {dota::Hash("m_nCourierState")};
    if (Schema_ReadField(courier, dota::Hash("client"), chain, &st,
                         sizeof(st))) {
      return static_cast<dota::Enum::CourierState>(st);
    }
    return Entity_IsAlive(courier) ? dota::Enum::CourierState::Idle
                                   : dota::Enum::CourierState::Dead;
  }
  void *raw = host::ResolveEntityFromHandleRaw(courier);
  if (!raw)
    return dota::Enum::CourierState::Init;
  int32_t st = static_cast<int32_t>(dota::Enum::CourierState::Init);
  __try {
    st = static_cast<sdk::C_DOTA_Unit_Courier *>(raw)->m_nCourierState();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return static_cast<dota::Enum::CourierState>(st);
}

bool Courier_IsFlying(dota::Handle courier) {
  if (!courier.IsValid())
    return false;
  if (host::g_Mock.enabled) {
    bool flying = false;
    const dota::Hash32 chain[1] = {dota::Hash("m_bFlyingCourier")};
    Schema_ReadField(courier, dota::Hash("client"), chain, &flying,
                     sizeof(flying));
    return flying;
  }
  void *raw = host::ResolveEntityFromHandleRaw(courier);
  if (!raw)
    return false;
  bool flying = false;
  __try {
    flying = static_cast<sdk::C_DOTA_Unit_Courier *>(raw)->m_bFlyingCourier();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return flying;
}

float Courier_GetRespawnTime(dota::Handle courier) {
  if (!courier.IsValid() || Entity_IsAlive(courier))
    return 0.0f;
  float respawn_at = 0.0f;
  if (host::g_Mock.enabled) {
    const dota::Hash32 chain[1] = {dota::Hash("m_flRespawnTime")};
    Schema_ReadField(courier, dota::Hash("client"), chain, &respawn_at,
                     sizeof(respawn_at));
  } else if (void *raw = host::ResolveEntityFromHandleRaw(courier)) {
    __try {
      respawn_at =
          static_cast<sdk::C_DOTA_Unit_Courier *>(raw)->m_flRespawnTime();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
  }
  return respawn_at > 0.0f
             ? (std::max)(0.0f, respawn_at - host::g_Runtime.game_time)
             : 0.0f;
}

// ==================== Projectiles, Attacks, Health Prediction
// ====================

size_t Projectiles_GetTracking(dota::TrackingProjectileAbi *out_buf,
                               size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  // M3 reconciliation point: expire stale/recycled handle_ids before serving.
  host::NoteProjectilesSeenLocked(host::g_Runtime.game_time);
  return CopyVecOutCappedSEH(host::g_Runtime.tracking_projectiles, out_buf,
                             max_count, host::ProjectileTrackState::kStoreCap);
}

size_t Projectiles_GetLinear(dota::LinearProjectileEventAbi *out_buf,
                             size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  // M3 reconciliation point: expire stale/recycled handle_ids before serving.
  host::NoteProjectilesSeenLocked(host::g_Runtime.game_time);
  return CopyVecOutCappedSEH(host::g_Runtime.linear_projectiles, out_buf,
                             max_count, host::ProjectileTrackState::kStoreCap);
}

size_t Attacks_GetActive(dota::AttackEventAbi *out_buf, size_t max_count) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return CopyVecOut(host::g_Runtime.attacks, out_buf, max_count);
}

float HealthPred_IncomingDamage(dota::Handle target, float ahead_sec) {
  if (!target.IsValid() || ahead_sec <= 0.0f)
    return 0.0f;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);

  auto *tb = host::GetOrBuildUnitBundle(target);
  if (!tb || !tb->info.is_alive)
    return 0.0f;

  float armor = tb->info.armor;
  float phys_mult =
      (std::max)(0.05f,
                 1.0f - (0.06f * armor) / (1.0f + 0.06f * std::fabs(armor)));
  float mr = (tb->info.magic_resist >= 0.0f && tb->info.magic_resist < 0.99f)
                 ? tb->info.magic_resist
                 : 0.25f;
  float magic_mult = (std::max)(0.0f, 1.0f - mr);

  float now = host::g_Runtime.game_time;
  float total_dmg = 0.0f;

  for (const auto &atk : host::g_Runtime.attacks) {
    if (atk.target != target)
      continue;
    float rem = atk.impact_time - now;
    if (rem >= 0.0f && rem <= ahead_sec) {
      float raw_dmg = atk.damage > 0.0f ? atk.damage : 50.0f;
      total_dmg += raw_dmg * phys_mult;
    }
  }

  for (const auto &proj : host::g_Runtime.tracking_projectiles) {
    if (proj.target != target)
      continue;
    float dist = proj.pos.Dist2D(tb->info.pos);
    float rem = (proj.speed > 1.0f) ? (dist / proj.speed) : 0.0f;
    if (rem <= ahead_sec) {
      if (proj.is_attack) {
        float atk_dmg = 55.0f;
        int32_t dmin = 0, dmax = 0;
        const dota::Hash32 cmin[1] = {dota::Hash("m_iDamageMin")};
        const dota::Hash32 cmax[1] = {dota::Hash("m_iDamageMax")};
        if (Schema_ReadField(proj.source, dota::Hash("client"), cmin, &dmin,
                             sizeof(dmin)) &&
            dmin > 0) {
          Schema_ReadField(proj.source, dota::Hash("client"), cmax, &dmax,
                           sizeof(dmax));
          atk_dmg = dmax >= dmin ? 0.5f * static_cast<float>(dmin + dmax)
                                 : static_cast<float>(dmin);
        }
        total_dmg += atk_dmg * phys_mult;
      } else if (proj.ability.IsValid()) {
        float sp_dmg =
            Data_EvalAbilitySpecial(proj.ability, dota::Hash("damage"), -1);
        if (sp_dmg <= 0.0f)
          sp_dmg = Data_EvalAbilitySpecial(proj.ability,
                                           dota::Hash("abilitydamage"), -1);
        total_dmg += sp_dmg * magic_mult;
      }
    }
  }

  return (std::max)(0.0f, total_dmg);
}

float HealthPred_PredictHP(dota::Handle target, float ahead_sec) {
  const auto *info = Entity_GetSnapshot(target);
  if (!info || !info->is_alive)
    return 0.0f;
  float dt = (std::max)(0.0f, ahead_sec);
  float incoming = HealthPred_IncomingDamage(target, dt);
  float pred = info->hp + info->hp_regen * dt - incoming;
  if (info->max_hp > 0.0f && pred > info->max_hp)
    pred = info->max_hp;
  return (std::max)(0.0f, pred);
}

// ==================== Input, Camera, ConVar, Panorama, Trace
// ====================

dota::Vec2 Input_GetCursorScreenPos() {
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    return host::g_Mock.input.cursor_screen;
  }
  if (host::g_Runtime.local_controller_handle.IsValid()) {
    if (void *raw = host::ResolveEntityFromHandleRaw(
            host::g_Runtime.local_controller_handle)) {
      int32_t cx = 0, cy = 0;
      if (seh::ReadControllerCursor(raw, &cx, &cy)) {
        return {static_cast<float>(cx), static_cast<float>(cy)};
      }
    }
  }
  POINT pt{};
  if (GetCursorPos(&pt)) {
    if (HWND fg = GetForegroundWindow())
      ScreenToClient(fg, &pt);
    return {static_cast<float>(pt.x), static_cast<float>(pt.y)};
  }
  return {};
}

dota::Vec3 Input_GetCursorWorldPos() {
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    return host::g_Mock.input.cursor_world;
  }
  if (host::g_Runtime.local_controller_handle.IsValid()) {
    if (void *raw = host::ResolveEntityFromHandleRaw(
            host::g_Runtime.local_controller_handle)) {
      dota::Vec3 wp{};
      seh::ReadControllerDrawPos(raw, &wp);
      if (wp.length_sqr() > 1.0f)
        return wp;
    }
  }
  return host::g_Omni.current_cmd.cursor_world_pos;
}

dota::Handle Input_GetEntityUnderCursor() {
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    return host::g_Mock.input.under_cursor;
  }
  if (host::g_Runtime.local_controller_handle.IsValid()) {
    if (void *raw = host::ResolveEntityFromHandleRaw(
            host::g_Runtime.local_controller_handle)) {
      dota::Handle h = seh::ReadControllerQueryUnit(raw);
      if (h.IsValid())
        return h;
    }
  }
  dota::Vec3 wp = Input_GetCursorWorldPos();
  if (wp.length_sqr() <= 1.0f)
    return {};
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  dota::Handle best{};
  float best_d = 96.0f;
  for (dota::Handle h : host::g_Runtime.all_heroes) {
    float d = Entity_GetAbsOrigin(h).Dist2D(wp);
    if (d < best_d) {
      best_d = d;
      best = h;
    }
  }
  return best;
}

bool Input_IsKeyDown(uint32_t vk) {
  if (vk == 0)
    return false;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    auto it = host::g_Mock.input.keys_down.find(vk);
    return it != host::g_Mock.input.keys_down.end() ? it->second : false;
  }
  return (GetAsyncKeyState(static_cast<int>(vk)) & 0x8000) != 0;
}

bool Input_WasKeyPressed(uint32_t vk) {
  if (vk == 0)
    return false;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    auto it = host::g_Mock.input.pressed_this_tick.find(vk);
    return it != host::g_Mock.input.pressed_this_tick.end() ? it->second
                                                            : false;
  }
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.live_pressed_this_tick.find(vk);
  return it != host::g_Runtime.live_pressed_this_tick.end() ? it->second
                                                            : false;
}

dota::CameraStateAbi Camera_GetState() {
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    return host::g_Mock.camera;
  }
  dota::CameraStateAbi st{};
  if (host::g_Runtime.local_controller_handle.IsValid()) {
    if (void *raw = host::ResolveEntityFromHandleRaw(
            host::g_Runtime.local_controller_handle)) {
      float zoom = seh::ReadControllerCameraZoom(raw);
      if (zoom > 100.0f)
        st.distance = zoom;
    }
  }
  if (host::g_Runtime.local_hero.IsValid()) {
    st.pos = Entity_GetAbsOrigin(host::g_Runtime.local_hero);
  }
  return st;
}

void Camera_SetDistance(float dist) {
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    host::g_Mock.camera.distance = dist;
    host::g_Mock.cvar_floats[dota::Hash("dota_camera_distance")] = dist;
    return;
  }
  // Live zoom write touches the engine controller
  // (seh::WriteControllerCameraZoom performs a raw schema-field write on an
  // UNVERIFIED field contract): the Elevated tier is required (same trust root
  // as ConVar writes and Exec), and even an allowed call fails closed with loud
  // accounting instead of writing. Callers must not hold g_Omni.mtx
  // (NoteLiveDrop takes it internally).
  constexpr uint8_t kElevated =
      static_cast<uint8_t>(dota::Enum::PermissionTier::Elevated);
  if (Permission_GetTier() < kElevated) {
    OutputDebugStringA("[Fentanyl] Camera_SetDistance denied: tier < "
                       "Elevated (fail-closed)\n");
  }
  NoteLiveDrop(host::g_Omni.drop_camera_live, "Camera_SetDistance",
               static_cast<uint32_t>(dota::Hash("Camera_SetDistance")));
}

namespace {

void *GetVEngineCvar() noexcept {
  static void *s_cvar = nullptr;
  if (s_cvar)
    return s_cvar;
  HMODULE hmod = GetModuleHandleA("tier0.dll");
  if (!hmod)
    return nullptr;
  using CreateInterfaceFn = void *(*)(const char *, int *);
  auto fn = reinterpret_cast<CreateInterfaceFn>(
      GetProcAddress(hmod, "CreateInterface"));
  if (!fn)
    return nullptr;
  __try {
    int ret = 0;
    s_cvar = fn("VEngineCvar007", &ret);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    s_cvar = nullptr;
  }
  return s_cvar;
}

} // namespace

float ConVar_GetFloat(dota::Hash32 name_hash, float fallback) {
  {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    if (auto it = host::g_Mock.cvar_floats.find(name_hash);
        it != host::g_Mock.cvar_floats.end()) {
      return it->second;
    }
  }
  (void)GetVEngineCvar();
  if (name_hash == dota::Hash("dota_camera_distance")) {
    float d = Camera_GetState().distance;
    return d > 0.0f ? d : fallback;
  }
  return fallback;
}

int32_t ConVar_GetInt(dota::Hash32 name_hash, int32_t fallback) {
  {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    if (auto it = host::g_Mock.cvar_ints.find(name_hash);
        it != host::g_Mock.cvar_ints.end()) {
      return it->second;
    }
    if (auto fit = host::g_Mock.cvar_floats.find(name_hash);
        fit != host::g_Mock.cvar_floats.end()) {
      return static_cast<int32_t>(fit->second);
    }
  }
  return fallback;
}

std::string_view ConVar_GetString(dota::Hash32 name_hash) {
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  if (auto it = host::g_Mock.cvar_strings.find(name_hash);
      it != host::g_Mock.cvar_strings.end()) {
    return host::InternString(it->second);
  }
  return {};
}

// ---------------------------------------------------------------------------
// Safe ConVar write layer + permission model ("sys_maxed" / sv_cheats).
// Names come from the compile-time dota::kConVarSpecs registry only; writes are
// overrides stored in the shared ConVar cache that ConVar_Get* reads back, so
// headless mock runs and live runs observe identical values.
// ---------------------------------------------------------------------------
namespace {

constexpr uint8_t kPermissionElevated =
    static_cast<uint8_t>(dota::Enum::PermissionTier::Elevated);
constexpr uint8_t kPermissionMaxed =
    static_cast<uint8_t>(dota::Enum::PermissionTier::Maxed);

std::atomic<uint8_t> g_PermissionTier{
    static_cast<uint8_t>(dota::Enum::PermissionTier::User)};

bool PermissionAllowsWrite(const dota::ConVarSpec *spec) noexcept {
  if (!spec)
    return false;
  const uint8_t tier = g_PermissionTier.load(std::memory_order_relaxed);
  if (tier < kPermissionElevated)
    return false;
  if (!spec->cheat_protected)
    return true;
  if (tier < kPermissionMaxed)
    return false;
  // Bootstrapping sv_cheats itself is allowed for Maxed; every other
  // cheat-protected ConVar additionally requires sv_cheats to be on.
  return static_cast<dota::Hash32>(spec->id) ==
             static_cast<dota::Hash32>(dota::Enum::ConVarId::SvCheats) ||
         ConVar_GetInt(
             static_cast<dota::Hash32>(dota::Enum::ConVarId::SvCheats), 0) != 0;
}

} // namespace

// Diagnostics for permission-gated writes: a denied write is a silent no-op
// from the caller's point of view, so surface it on the debug channel.
void ReportDeniedConVarWrite(const dota::ConVarSpec *spec,
                             std::string_view op) {
  if (!spec)
    return;
  std::string msg = "ConVar ";
  msg.append(op);
  msg.append(" denied: ");
  msg.append(dota::ConVarName(spec->id));
  msg.append(" (tier=");
  msg.push_back(static_cast<char>('0' + (g_PermissionTier.load() & 0x7)));
  msg.append(", sv_cheats=");
  msg.append(
      ConVar_GetInt(static_cast<dota::Hash32>(dota::Enum::ConVarId::SvCheats),
                    0) != 0
          ? "1"
          : "0");
  msg.append(")");
  OutputDebugStringA(msg.c_str());
}

bool ConVar_FindVar(dota::Hash32 name_hash) {
  if (dota::FindConVarSpec(name_hash))
    return true;
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  return host::g_Mock.cvar_floats.count(name_hash) != 0 ||
         host::g_Mock.cvar_ints.count(name_hash) != 0 ||
         host::g_Mock.cvar_strings.count(name_hash) != 0;
}

uint8_t Permission_GetTier() {
  return g_PermissionTier.load(std::memory_order_relaxed);
}

bool Permission_SetTier(uint8_t tier) {
  if (tier > kPermissionMaxed)
    return false;
  g_PermissionTier.store(tier, std::memory_order_relaxed);
  return true;
}

bool Permission_IsSvCheatsEnabled() {
  return ConVar_GetInt(
             static_cast<dota::Hash32>(dota::Enum::ConVarId::SvCheats), 0) != 0;
}

bool Permission_CanWriteConVars() {
  return g_PermissionTier.load(std::memory_order_relaxed) >=
         kPermissionElevated;
}

bool ConVar_FindChildCommand(dota::Hash32 parent_hash,
                             dota::Hash32 child_hash) {
  if (!dota::FindConVarSpec(parent_hash))
    return false;
  const dota::ConVarSpec *child = dota::FindConVarSpec(child_hash);
  if (!child)
    return false;
  return dota::IsConVarChildOf(static_cast<dota::Enum::ConVarId>(parent_hash),
                               static_cast<dota::Enum::ConVarId>(child_hash)) &&
         PermissionAllowsWrite(child);
}

// ---------------------------------------------------------------------------
// Read-only ConVar enumeration (host-only, no Permission gate, no writes).
// Entries come from the compile-time dota::kConVarSpecs registry; hashes that
// exist only in the session override maps (mock / MockSetConVarFloat /
// SetVar* writes) are appended so tests observe session-local cvars.
// Live engine values stay best-effort fallbacks (see ConVar_Get*): traversing
// the engine ICvar interface is UNVERIFIED — no pattern in
// source2-dump/patterns.json and no dumped ICvar vtable layout — so no
// engine-backed enumeration is attempted here.
// ---------------------------------------------------------------------------

namespace {

size_t CollectConVarInfosLocked(dota::ConVarInfoAbi *out_buf,
                                size_t max_count) {
  size_t total = 0;
  size_t written = 0;
  auto emit = [&](dota::Hash32 hash, bool cheat, bool override) {
    ++total;
    if (out_buf && written < max_count) {
      dota::ConVarInfoAbi info{};
      info.name_hash = hash;
      info.cheat_protected = cheat;
      info.has_override = override;
      out_buf[written++] = info;
    }
  };
  auto has_override = [](dota::Hash32 h) {
    return host::g_Mock.cvar_floats.count(h) != 0 ||
           host::g_Mock.cvar_ints.count(h) != 0 ||
           host::g_Mock.cvar_strings.count(h) != 0;
  };
  for (const auto &spec : dota::kConVarSpecs) {
    emit(static_cast<dota::Hash32>(spec.id), spec.cheat_protected,
         has_override(static_cast<dota::Hash32>(spec.id)));
  }
  // Session-local extras not present in the registry (each hash once).
  auto emit_extra = [&](dota::Hash32 h) {
    if (dota::FindConVarSpec(h))
      return;
    emit(h, false, true);
  };
  for (const auto &[h, v] : host::g_Mock.cvar_floats) {
    (void)v;
    emit_extra(h);
  }
  for (const auto &[h, v] : host::g_Mock.cvar_ints) {
    (void)v;
    if (host::g_Mock.cvar_floats.count(h) == 0)
      emit_extra(h);
  }
  for (const auto &[h, v] : host::g_Mock.cvar_strings) {
    (void)v;
    if (host::g_Mock.cvar_floats.count(h) == 0 &&
        host::g_Mock.cvar_ints.count(h) == 0)
      emit_extra(h);
  }
  return total;
}

} // namespace

size_t ConVar_Count() {
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  return CollectConVarInfosLocked(nullptr, 0);
}

size_t ConVar_Enumerate(dota::ConVarInfoAbi *out_buf, size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  // Sibling-query convention (Monitors_*/Camp_GetBoxes): return the number of
  // entries written; the full registry size is available via ConVar_Count().
  const size_t total = CollectConVarInfosLocked(out_buf, max_count);
  return (std::min)(total, max_count);
}

bool ConVar_SetVarFloat(dota::Hash32 name_hash, float value) {
  const dota::ConVarSpec *spec = dota::FindConVarSpec(name_hash);
  if (!PermissionAllowsWrite(spec)) {
    ReportDeniedConVarWrite(spec, "SetVarFloat");
    return false;
  }
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  host::g_Mock.cvar_floats[name_hash] = value;
  host::g_Mock.cvar_ints[name_hash] = static_cast<int32_t>(value);
  return true;
}

bool ConVar_SetVarInt(dota::Hash32 name_hash, int32_t value) {
  const dota::ConVarSpec *spec = dota::FindConVarSpec(name_hash);
  if (!PermissionAllowsWrite(spec)) {
    ReportDeniedConVarWrite(spec, "SetVarInt");
    return false;
  }
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  host::g_Mock.cvar_ints[name_hash] = value;
  host::g_Mock.cvar_floats[name_hash] = static_cast<float>(value);
  return true;
}

bool ConVar_SetVarString(dota::Hash32 name_hash, std::string_view value) {
  const dota::ConVarSpec *spec = dota::FindConVarSpec(name_hash);
  if (!PermissionAllowsWrite(spec)) {
    ReportDeniedConVarWrite(spec, "SetVarString");
    return false;
  }
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  host::g_Mock.cvar_strings[name_hash] = std::string(value);
  return true;
}

bool Panorama_IsPanelVisible(dota::Hash32 panel_hash) {
  {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    if (auto it = host::g_Mock.panorama_visible.find(panel_hash);
        it != host::g_Mock.panorama_visible.end()) {
      return it->second;
    }
  }
  return Engine_IsInGame() && panel_hash == dota::Hash("DotaHud");
}

dota::Rect Panorama_GetPanelRect(dota::Hash32 panel_hash) {
  {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    if (auto it = host::g_Mock.panorama_panels.find(panel_hash);
        it != host::g_Mock.panorama_panels.end()) {
      return it->second;
    }
  }
  if (panel_hash == dota::Hash("Minimap"))
    return Gui_MinimapBounds();
  if (panel_hash == dota::Hash("DotaHud")) {
    dota::Vec2 scr = Render_ScreenSize();
    return {0.0f, 0.0f, scr.x, scr.y};
  }
  return {};
}

// M3 ground-height failure sentinel (actuation plan section 4 item 5;
// U1/U7 unresolved: no DotaMapUtils001 slot-15 call yet).
// Trace_GroundHeight stays a nearest-entity-Z stub until the true MapUtils
// global/table slot and exact slot-15 prototype resolve. This constant is
// returned when no sample exists near xy. It means "no terrain data", NOT
// terrain at 128.0f: never cache it as ground, never feed it to pathing or
// aim as valid height. Live MapUtils failure is -MaxCoord; the stub mirrors
// failure with this named default so callers keep one explicit branch.
constexpr float kTraceGroundHeightFailureZ = 128.0f;

bool Trace_IsGroundHeightFailure(float z) noexcept {
  return z == kTraceGroundHeightFailureZ;
}

float Trace_GroundHeight(dota::Vec2 xy) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  float best_d2 = 1e18f;
  float best_z = kTraceGroundHeightFailureZ;
  bool found = false;

  auto consider = [&](dota::Vec3 p) {
    float dx = p.x - xy.x, dy = p.y - xy.y;
    float d2 = dx * dx + dy * dy;
    if (!found || d2 < best_d2) {
      best_d2 = d2;
      best_z = p.z;
      found = true;
    }
  };

  for (const auto &[_, b] : host::g_Runtime.unit_cache)
    consider(b.info.pos);
  for (const auto &t : host::g_Runtime.trees)
    consider(t.pos);
  for (const auto &r : host::g_Runtime.runes)
    consider(r.pos);
  return best_z;
}

bool Trace_HasLineOfSight(dota::Vec3 from, dota::Vec3 to, bool ignore_trees) {
  {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    for (const auto &obs : host::g_Omni.obstacles) {
      if (obs.kind == 0 &&
          host::PointToSegmentDist2D(obs.p1, from, to) < obs.radius)
        return false;
      if (obs.kind == 1 &&
          host::PointToSegmentDist2D(obs.p1, from, to) < obs.radius)
        return false;
    }
  }
  if (!ignore_trees) {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    for (const auto &t : host::g_Runtime.trees) {
      if (!t.is_alive)
        continue;
      if (t.pos.Dist2D(from) <= 24.0f || t.pos.Dist2D(to) <= 24.0f)
        continue;
      if (host::PointToSegmentDist2D(t.pos, from, to) < 64.0f)
        return false;
    }
  }
  return true;
}

dota::RayCastResultAbi Trace_RayCastWorld(dota::Vec3 start, dota::Vec3 end,
                                          float max_dist) {
  dota::RayCastResultAbi res{};
  dota::Vec3 dir = end - start;
  float total_len = std::sqrt(dir.length_sqr());
  dota::Vec3 eff_end = end;
  if (max_dist > 0.0f && total_len > max_dist && total_len > 1e-4f) {
    eff_end = start + dir * (max_dist / total_len);
    total_len = max_dist;
  }
  res.end_pos = eff_end;
  res.fraction = 1.0f;

  float best_t = 1.0f;

  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    for (const auto &t : host::g_Runtime.trees) {
      if (!t.is_alive)
        continue;
      dota::Vec3 closest{};
      if (host::PointToSegmentDist2D(t.pos, start, eff_end, &closest) < 64.0f) {
        float seg = start.Dist2D(eff_end);
        float tfrac =
            seg > 1e-3f ? (std::clamp)(start.Dist2D(closest) / seg, 0.0f, 1.0f)
                        : 0.0f;
        if (tfrac < best_t) {
          best_t = tfrac;
          res.hit = true;
          res.fraction = tfrac;
          res.end_pos = closest;
          res.entity = t.id;
          dota::Vec3 n = (closest - t.pos);
          float nlen = std::sqrt(n.length_2d_sqr());
          res.normal = nlen > 1e-4f ? dota::Vec3{n.x / nlen, n.y / nlen, 0.0f}
                                    : dota::Vec3{0.0f, 0.0f, 1.0f};
        }
      }
    }
  }

  // Sentinel means "no terrain data" (see kTraceGroundHeightFailureZ):
  // skip the branch instead of inventing a ground hit at the stub default.
  float gz = Trace_GroundHeight({eff_end.x, eff_end.y});
  if (!Trace_IsGroundHeightFailure(gz) && start.z > gz && eff_end.z <= gz &&
      (start.z - eff_end.z) > 1e-3f) {
    float tfrac =
        (std::clamp)((start.z - gz) / (start.z - eff_end.z), 0.0f, 1.0f);
    if (tfrac < best_t) {
      res.hit = true;
      res.fraction = tfrac;
      res.end_pos = start + (eff_end - start) * tfrac;
      res.normal = {0.0f, 0.0f, 1.0f};
      res.entity = {};
    }
  }
  return res;
}
