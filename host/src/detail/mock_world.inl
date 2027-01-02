// Included directly inside namespace host / host_impl from schema_bridge.cpp

// ==================== Mock World Control Helpers ====================

void MockReset() {
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);

  g_Mock.enabled = true;
  g_Mock.in_game = false;
  g_Mock.game_time = 0.0f;
  g_Mock.dota_time = 0.0f;
  g_Mock.game_state = static_cast<int32_t>(dota::Enum::GameState::Init);
  g_Mock.is_daytime = true;
  g_Mock.is_nightstalker_night = false;
  g_Mock.time_of_day = 0.5f;
  g_Mock.glyph_cooldown_until.fill(0.0f);
  g_Mock.scan_cooldown_until.fill(0.0f);
  g_Mock.scan_charges.fill(0);
  g_Mock.next_handle_seq = 1;
  g_Mock.local_hero = {};
  g_Mock.local_player_id = 0;

  g_Mock.units.clear();
  g_Mock.unit_order.clear();
  g_Mock.actions.clear();
  g_Mock.buffs.clear();
  g_Mock.schema_fields.clear();
  g_Mock.schema_field_meta.clear();
  g_Mock.trees.clear();
  g_Mock.runes.clear();
  g_Mock.physical_items.clear();
  g_Mock.thinkers.clear();
  g_Mock.wards.clear();
  g_Mock.tracking_projectiles.clear();
  g_Mock.linear_projectiles.clear();
  g_Mock.attacks.clear();
  g_Mock.pending_tracking_events.clear();
  g_Mock.pending_attack_events.clear();
  g_Mock.economies.clear();
  g_Mock.player_identities.clear();
  g_Mock.player_resource_stats.clear();
  g_Mock.team_stats.clear();
  g_Mock.quick_buy.clear();
  g_Mock.item_costs.clear();
  g_Mock.item_stock.clear();
  g_Mock.input = {};
  g_Mock.camera = {};
  {
    // Keep the mock UserCmd cursor coherent with the reset (MockReset holds
    // g_Mock.mtx + g_Runtime.mtx here; g_Omni.mtx nests inside, same order
    // as the roshan block below).
    std::lock_guard<std::mutex> olock(g_Omni.mtx);
    g_Omni.current_cmd = {};
  }
  g_Mock.cvar_floats.clear();
  g_Mock.cvar_ints.clear();
  g_Mock.cvar_strings.clear();
  g_Mock.panorama_panels.clear();
  g_Mock.panorama_visible.clear();
  g_Mock.recorded_orders.clear();

  {
    std::lock_guard<std::mutex> olock(g_Omni.mtx);
    g_Omni.roshan = dota::RoshanStatusAbi{true,
                                          6000.0f,
                                          {-2200.0f, 1800.0f, 160.0f},
                                          dota::Enum::RoshanLocation::TopPit,
                                          0.0f,
                                          0.0f};
    g_Omni.active_tps.clear();
    g_Omni.neutral_camps.clear();
    g_Omni.next_sound_guid = 1;
  }

  g_Runtime.emitted_entities.clear();
  g_Runtime.emitted_buff_parents.clear();
  g_Runtime.unit_watch.clear();
  g_Runtime.buff_watch.clear();
  FeedReset();
  g_Runtime.emitted_game_state = dota::Enum::GameState::Init;
  g_Runtime.emitted_game_state_valid = false;
  g_Runtime.emitted_linear_ids.clear();
  g_Runtime.emitted_tps.clear();
  g_Runtime.emitted_roshan = {};
  g_Runtime.emitted_roshan_valid = false;
  g_Runtime.emitted_gameend_fired = false;
  g_Runtime.last_seen_heroes.clear();
  g_Runtime.last_known_hero_speed.clear();
  g_Runtime.ability_cd_end_time.clear();
  g_Runtime.tracked_particles.clear();
  g_Runtime.tracked_particle_order.clear();
  g_Runtime.next_particle_id = 1;
  g_Runtime.particle_should_draw.clear();
  g_Runtime.damage_history.clear();
  g_Runtime.unit_animations.clear();
  g_Runtime.last_manual_order_time.clear();
  g_Runtime.unit_leases.clear();
  g_Runtime.recent_tagged_orders.clear();
  g_Runtime.camp_boxes.clear();
  g_Runtime.focusfire_sigs.clear();
  g_Runtime.fow_camp_last_fire.clear();
  g_Runtime.selected_units.clear();
  g_Runtime.selection_cleared = false;
  g_Runtime.query_unit = {};
  g_Runtime.player_neutral_info.clear();
  g_Runtime.known_name_by_hash.clear();
  g_Runtime.orders_this_tick = 0;
  g_Runtime.orders_tick_id = 0;
  g_RenderTelemetry.Reset();
  SyncRuntimeFromMockLocked();
  // SAM-162: версии прошлой сцены недействительны — кольцо пустое.
  // Sync выше лишь перестроил staging (публикация — только на границе тика).
  // Порядок локов Mock->Runtime->Ind совпадает с тиком.
  {
    std::lock_guard<std::mutex> ilock(g_Ind.mtx);
    g_Ind.snap_ring.Reset();
    // SAM-173: per-cell/per-column часы привязаны к версиям кольца —
    // без сброса пережили бы сцену и разошлись бы с col_tick.
    g_Ind.col_cell_ticks.clear();
    g_Ind.col_prev_cell_ticks.clear();
    for (size_t c = 0; c < kSnapColumns; ++c)
      g_Ind.col_lane_ticks[c] = 0u;
  }
}

void MockSetTime(float game_time, float dota_time, int32_t game_state,
                 bool is_daytime) {
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  g_Mock.game_time = game_time;
  g_Mock.dota_time = dota_time;
  g_Mock.game_state = game_state;
  g_Mock.is_daytime = is_daytime;
  g_Mock.time_of_day = is_daytime ? 0.5f : 0.0f;
  if (game_state != 0 || game_time > 0.0f || dota_time != 0.0f ||
      g_Mock.local_hero.IsValid()) {
    g_Mock.in_game = true;
  }
  SyncRuntimeFromMockLocked();
}

uint64_t MockSpawnUnit(const dota::HeroInfo *info, const char *unit_name,
                       const char *class_name, bool is_local_hero) {
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;

  dota::HeroInfo hinfo{};
  if (info) {
    hinfo = *info;
  } else {
    hinfo.kind = dota::EntityKind::Hero;
    hinfo.team = dota::Team::Radiant;
    hinfo.is_alive = true;
    hinfo.is_dormant = false;
    hinfo.hp = 600.0f;
    hinfo.max_hp = 600.0f;
    hinfo.mana = 300.0f;
    hinfo.max_mana = 300.0f;
    hinfo.level = 1;
  }

  if (!hinfo.id.IsValid() || g_Mock.units.count(hinfo.id.raw) != 0) {
    hinfo.id = AllocateMockHandle();
  } else {
    uint64_t idx = hinfo.id.Index();
    if (idx >= g_Mock.next_handle_seq)
      g_Mock.next_handle_seq = idx + 1;
  }

  std::string uname = unit_name ? std::string(unit_name) : std::string();
  std::string cname = (class_name && class_name[0])
                          ? std::string(class_name)
                          : std::string(DefaultClassNameForKind(hinfo.kind));
  if (hinfo.name_hash == 0 && !uname.empty()) {
    hinfo.name_hash = dota::Hash(uname);
  }

  MockUnit mu{};
  mu.info = hinfo;
  mu.unit_name = std::move(uname);
  mu.class_name = std::move(cname);
  mu.class_hash = InferObjectiveHashFromUnitName(mu.unit_name, mu.class_name);
  mu.is_local_hero = is_local_hero;

  if (is_local_hero) {
    g_Mock.local_hero = hinfo.id;
    g_Mock.in_game = true;
  }
  g_Mock.units[hinfo.id.raw] = std::move(mu);
  g_Mock.unit_order.push_back(hinfo.id.raw);
  SyncRuntimeFromMockLocked();
  return hinfo.id.raw;
}

void MockDestroyEntity(uint64_t handle_raw) {
  if (!handle_raw)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);

  if (auto uit = g_Mock.units.find(handle_raw); uit != g_Mock.units.end()) {
    for (dota::Handle ah : uit->second.abilities) {
      g_Mock.actions.erase(ah.raw);
      g_Mock.schema_fields.erase(ah.raw);
      g_Mock.schema_field_meta.erase(ah.raw);
      g_Runtime.ability_cd_end_time.erase(ah.raw);
    }
    for (dota::Handle ih : uit->second.items) {
      g_Mock.actions.erase(ih.raw);
      g_Mock.schema_fields.erase(ih.raw);
      g_Mock.schema_field_meta.erase(ih.raw);
      g_Runtime.ability_cd_end_time.erase(ih.raw);
    }
    for (dota::Handle bh : uit->second.buffs) {
      g_Mock.buffs.erase(bh.raw);
      g_Mock.schema_fields.erase(bh.raw);
      g_Mock.schema_field_meta.erase(bh.raw);
    }
    g_Mock.units.erase(uit);
    g_Mock.unit_order.erase(std::remove(g_Mock.unit_order.begin(),
                                        g_Mock.unit_order.end(), handle_raw),
                            g_Mock.unit_order.end());
  }
  g_Runtime.last_seen_heroes.erase(handle_raw);
  g_Runtime.last_known_hero_speed.erase(handle_raw);
  g_Runtime.ability_cd_end_time.erase(handle_raw);
  if (g_Mock.local_hero.raw == handle_raw) {
    g_Mock.local_hero = {};
  }
  if (auto ait = g_Mock.actions.find(handle_raw); ait != g_Mock.actions.end()) {
    uint64_t own = ait->second.info.owner.raw;
    if (auto uit = g_Mock.units.find(own); uit != g_Mock.units.end()) {
      auto &vec =
          ait->second.is_item ? uit->second.items : uit->second.abilities;
      vec.erase(std::remove_if(vec.begin(), vec.end(),
                               [handle_raw](dota::Handle x) {
                                 return x.raw == handle_raw;
                               }),
                vec.end());
    }
    g_Mock.actions.erase(ait);
  }
  if (auto bit = g_Mock.buffs.find(handle_raw); bit != g_Mock.buffs.end()) {
    uint64_t par = bit->second.parent.raw;
    if (auto uit = g_Mock.units.find(par); uit != g_Mock.units.end()) {
      auto &bvec = uit->second.buffs;
      bvec.erase(std::remove_if(bvec.begin(), bvec.end(),
                                [handle_raw](dota::Handle x) {
                                  return x.raw == handle_raw;
                                }),
                 bvec.end());
    }
    g_Mock.buffs.erase(bit);
  }
  g_Mock.schema_fields.erase(handle_raw);
  g_Mock.schema_field_meta.erase(handle_raw);

  auto erase_by_id = [handle_raw](auto &vec) {
    vec.erase(std::remove_if(vec.begin(), vec.end(),
                             [handle_raw](const auto &e) {
                               return e.id.raw == handle_raw;
                             }),
              vec.end());
  };
  erase_by_id(g_Mock.trees);
  erase_by_id(g_Mock.runes);
  erase_by_id(g_Mock.physical_items);
  erase_by_id(g_Mock.thinkers);
  erase_by_id(g_Mock.wards);

  SyncRuntimeFromMockLocked();
}

void MockUpdateUnit(uint64_t handle_raw, const dota::HeroInfo *info) {
  if (!handle_raw || !info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  auto it = g_Mock.units.find(handle_raw);
  if (it == g_Mock.units.end())
    return;
  dota::HeroInfo updated = *info;
  updated.id = dota::Handle{handle_raw};
  it->second.info = updated;
  SyncRuntimeFromMockLocked();
}

void MockSetActionCooldown(uint64_t action_raw, float cd_rem, float cd_max) {
  if (!action_raw)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  auto it = g_Mock.actions.find(action_raw);
  if (it == g_Mock.actions.end())
    return;
  it->second.info.cd_rem = (std::max)(0.0f, cd_rem);
  if (cd_max >= 0.0f) {
    it->second.info.cd_max = cd_max;
  }
  it->second.info.is_ready = it->second.info.is_learned &&
                             !it->second.info.is_hidden &&
                             (it->second.info.cd_rem <= 0.0f);
  SyncRuntimeFromMockLocked();
}

uint64_t GetRenderCallCount() noexcept {
  return g_RenderTelemetry.total_calls.load(std::memory_order_relaxed);
}

void ResetRenderTelemetry() noexcept { g_RenderTelemetry.Reset(); }

uint64_t GetMainTickJobDrainCount() noexcept {
  return g_JobSystem.MainTickDrainCount();
}

void SetDllDetachState(bool in_detach, bool process_terminating) noexcept {
  g_InDllDetach.store(in_detach, std::memory_order_release);
  if (process_terminating) {
    g_HostProcessTerminating.store(true, std::memory_order_release);
  }
}

uint64_t MockAddAction(uint64_t owner_raw, const dota::ActionInfo *info,
                       const char *ability_name, int32_t charges,
                       int32_t cost) {
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;

  dota::ActionInfo ainfo{};
  if (info)
    ainfo = *info;
  ainfo.owner = {owner_raw};
  if (!ainfo.id.IsValid() || g_Mock.actions.count(ainfo.id.raw) != 0) {
    ainfo.id = AllocateMockHandle();
  }
  std::string aname = ability_name ? std::string(ability_name) : std::string();
  if (ainfo.name_hash == 0 && !aname.empty()) {
    ainfo.name_hash = dota::Hash(aname);
  }
  bool is_item = dota::HasFlag(ainfo.behavior, dota::AbilityBehavior::Item) ||
                 aname.rfind("item_", 0) == 0;
  if (is_item) {
    ainfo.behavior = ainfo.behavior | dota::AbilityBehavior::Item;
    if (!info || ainfo.level == 0)
      ainfo.level = 1;
    ainfo.is_learned = true;
  }

  MockAction ma{};
  ma.info = ainfo;
  ma.name = aname;
  ma.class_name = is_item ? "C_DOTA_Item" : "C_DOTABaseAbility";
  ma.charges = charges;
  ma.cost = cost > 0 ? cost
                     : (is_item && ainfo.name_hash
                            ? LookupCanonicalItemCost(ainfo.name_hash)
                            : 0);
  ma.is_item = is_item;
  if (is_item && ma.cost > 0 && ainfo.name_hash != 0 &&
      g_Mock.item_costs.find(ainfo.name_hash) == g_Mock.item_costs.end()) {
    g_Mock.item_costs[ainfo.name_hash] = ma.cost;
  }

  if (auto uit = g_Mock.units.find(owner_raw); uit != g_Mock.units.end()) {
    if (is_item)
      uit->second.items.push_back(ainfo.id);
    else
      uit->second.abilities.push_back(ainfo.id);
  }
  g_Mock.actions[ainfo.id.raw] = std::move(ma);
  SyncRuntimeFromMockLocked();
  return ainfo.id.raw;
}

void MockSetSpecialValue(uint64_t action_raw, uint32_t key_hash, float value) {
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  g_Mock.enabled = true;
  if (auto it = g_Mock.actions.find(action_raw); it != g_Mock.actions.end()) {
    it->second.special_values[key_hash] = value;
  }
}

void MockSetSchemaField(uint64_t target_raw, uint32_t field_hash,
                        const void *bytes, size_t size) {
  if (!target_raw || !bytes || size == 0)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  auto &buf = g_Mock.schema_fields[target_raw][field_hash];
  buf.resize(size);
  std::memcpy(buf.data(), bytes, size);
  SyncRuntimeFromMockLocked();
}

void MockDefineSchemaFieldMeta(uint64_t target_raw, uint32_t field_hash,
                               const char *name, const char *type) {
  if (!target_raw)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  g_Mock.enabled = true;
  auto &meta = g_Mock.schema_field_meta[target_raw][field_hash];
  meta.name = name ? name : "";
  meta.type = type ? type : "";
}

uint64_t MockAddBuff(uint64_t parent_raw, const char *buff_name, float duration,
                     float die_time, int32_t stacks, bool is_debuff,
                     uint64_t caster_raw, uint64_t ability_raw) {
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;

  dota::Handle bh = AllocateMockHandle();
  MockBuff mb{};
  mb.id = bh;
  mb.parent = {parent_raw};
  mb.name = buff_name ? std::string(buff_name) : std::string();
  mb.name_hash = mb.name.empty() ? 0u : dota::Hash(mb.name);
  mb.duration = duration;
  mb.die_time = die_time;
  mb.stacks = stacks;
  mb.is_debuff = is_debuff;
  mb.caster = {caster_raw};
  mb.ability = {ability_raw};

  if (auto uit = g_Mock.units.find(parent_raw); uit != g_Mock.units.end()) {
    uit->second.buffs.push_back(bh);
  }
  g_Mock.buffs[bh.raw] = std::move(mb);
  SyncRuntimeFromMockLocked();
  return bh.raw;
}

void MockAddTree(const dota::TreeInfoAbi *info) {
  if (!info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  dota::TreeInfoAbi cp = *info;
  if (!cp.id.IsValid())
    cp.id = AllocateMockHandle();
  g_Mock.trees.push_back(cp);
  SyncRuntimeFromMockLocked();
}

void MockAddRune(const dota::RuneInfoAbi *info) {
  if (!info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  dota::RuneInfoAbi cp = *info;
  if (!cp.id.IsValid())
    cp.id = AllocateMockHandle();
  g_Mock.runes.push_back(cp);
  SyncRuntimeFromMockLocked();
}

void MockAddPhysicalItem(const dota::PhysicalItemInfoAbi *info) {
  if (!info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  dota::PhysicalItemInfoAbi cp = *info;
  if (!cp.id.IsValid())
    cp.id = AllocateMockHandle();
  g_Mock.physical_items.push_back(cp);
  SyncRuntimeFromMockLocked();
}

void MockAddThinker(const dota::ThinkerInfoAbi *info) {
  if (!info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  dota::ThinkerInfoAbi cp = *info;
  if (!cp.id.IsValid())
    cp.id = AllocateMockHandle();
  g_Mock.thinkers.push_back(cp);
  SyncRuntimeFromMockLocked();
}

void MockAddWard(const dota::WardInfoAbi *info) {
  if (!info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  dota::WardInfoAbi cp = *info;
  if (!cp.id.IsValid())
    cp.id = AllocateMockHandle();
  g_Mock.wards.push_back(cp);
  SyncRuntimeFromMockLocked();
}

void MockAddTrackingProjectile(const dota::TrackingProjectileAbi *info) {
  if (!info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  g_Mock.tracking_projectiles.push_back(*info);
  g_Mock.pending_tracking_events.push_back(*info);
  // M3: mirror the engine "list is full" bound at the injector so the mock
  // feed can never widen the serve-side poll window past MAX_PROJECTILES.
  // Keep newest; oldest entries drop first.
  constexpr size_t kM3Cap = host::ProjectileTrackState::kStoreCap;
  if (g_Mock.tracking_projectiles.size() > kM3Cap) {
    g_Mock.tracking_projectiles.erase(
        g_Mock.tracking_projectiles.begin(),
        g_Mock.tracking_projectiles.begin() +
            static_cast<ptrdiff_t>(g_Mock.tracking_projectiles.size() -
                                   kM3Cap));
  }
  if (g_Mock.pending_tracking_events.size() > kM3Cap) {
    g_Mock.pending_tracking_events.erase(
        g_Mock.pending_tracking_events.begin(),
        g_Mock.pending_tracking_events.begin() +
            static_cast<ptrdiff_t>(g_Mock.pending_tracking_events.size() -
                                   kM3Cap));
  }
  SyncRuntimeFromMockLocked();
}

void MockAddAttack(const dota::AttackEventAbi *info) {
  if (!info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  g_Mock.attacks.push_back(*info);
  g_Mock.pending_attack_events.push_back(*info);
  SyncRuntimeFromMockLocked();
}

void MockSetPlayerEconomy(const dota::PlayerEconomyAbi *info) {
  if (!info)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  g_Mock.economies[info->player_id] = *info;
  if (info->hero.IsValid() && info->hero == g_Mock.local_hero) {
    g_Mock.local_player_id = info->player_id;
  }
  SyncRuntimeFromMockLocked();
}

void MockSetPlayerIdentity(const dota::PlayerInfoAbi *info) {
  if (!info || info->player_id < 0)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  dota::PlayerInfoAbi record = *info;
  // Identity flags are only derived from fields the caller actually supplied;
  // a missing xuid/name is reported as absent, never synthesized.
  record.has_identity = record.has_identity || record.name_hash != 0u ||
                        record.xuid != 0u || record.is_bot || record.is_hltv;
  g_Mock.player_identities[record.player_id] = record;
}

void MockSetPlayerResourceStats(const dota::PlayerResourceStatsAbi *info) {
  if (!info || info->player_id < 0)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  g_Mock.player_resource_stats[info->player_id] = *info;
}

void MockSetTeamStats(const dota::TeamStatsAbi *info) {
  if (!info)
    return;
  const uint8_t key = static_cast<uint8_t>(info->team);
  if (info->team == dota::Enum::TeamNum::None)
    return;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  g_Mock.enabled = true;
  g_Mock.team_stats[key] = *info;
  SyncRuntimeFromMockLocked();
}

void MockSetInput(dota::Vec2 screen_pos, dota::Vec3 world_pos,
                  uint64_t under_cursor_raw, uint32_t down_vk) {
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  g_Mock.enabled = true;
  g_Mock.input.cursor_screen = screen_pos;
  g_Mock.input.cursor_world = world_pos;
  g_Mock.input.under_cursor = {under_cursor_raw};
  {
    // Keep the mock UserCmd cursor coherent with mock input (lock order
    // g_Mock.mtx -> g_Omni.mtx matches MockReset).
    std::lock_guard<std::mutex> olock(g_Omni.mtx);
    g_Omni.current_cmd.cursor_world_pos = world_pos;
  }
  if (down_vk == 0u) {
    g_Mock.input.keys_down.clear();
  } else {
    bool was_down = g_Mock.input.keys_down[down_vk];
    g_Mock.input.keys_down[down_vk] = true;
    if (!was_down) {
      g_Mock.input.pressed_this_tick[down_vk] = true;
    }
  }
}

void MockSetConVarFloat(uint32_t cvar_hash, float val) {
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  g_Mock.enabled = true;
  g_Mock.cvar_floats[cvar_hash] = val;
  g_Mock.cvar_ints[cvar_hash] = static_cast<int32_t>(val);
}

size_t MockPopOrders(dota::OrderEvent *out_orders, size_t max_count) {
  if (!out_orders || max_count == 0)
    return 0;
  std::lock_guard<std::mutex> mlock(g_Mock.mtx);
  size_t n = (std::min)(max_count, g_Mock.recorded_orders.size());
  for (size_t i = 0; i < n; ++i) {
    out_orders[i] = g_Mock.recorded_orders[i];
  }
  g_Mock.recorded_orders.erase(g_Mock.recorded_orders.begin(),
                               g_Mock.recorded_orders.begin() +
                                   static_cast<ptrdiff_t>(n));
  return n;
}
