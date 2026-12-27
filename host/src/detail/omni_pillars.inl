// Included directly inside namespace host / host_impl from schema_bridge.cpp

// ==================== Omni-SDK Pillar 1-7 ABI Implementations ====================

int32_t Hero_GetPlayerID(dota::Handle hero) {
    {
        std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
        if (auto it = host::g_Runtime.unit_cache.find(hero.raw); it != host::g_Runtime.unit_cache.end()) {
            if (it->second.player_id >= 0) return it->second.player_id;
        }
        for (const auto& ec : host::g_Runtime.economies) {
            if (ec.hero == hero) return ec.player_id;
        }
    }
    if (host::g_Mock.enabled) return -1;
    void* raw = host::ResolveEntityFromHandleRaw(hero);
    return raw ? seh::ReadNpcPlayerOwnerId(raw) : -1;
}

float NPC_GetPhysicalArmor(dota::Handle npc) {
    const auto* info = Entity_GetSnapshot(npc);
    return info ? info->armor : 0.0f;
}

float NPC_GetMagicalResistance(dota::Handle npc) {
    const auto* info = Entity_GetSnapshot(npc);
    return info ? info->magic_resist : 0.25f;
}

float NPC_GetModifierProperty(dota::Handle npc, dota::Enum::ModifierFunction fn) {
    if (!npc.IsValid()) return 0.0f;
    if (fn == dota::Enum::ModifierFunction::PhysicalArmorBonus) return NPC_GetPhysicalArmor(npc);
    if (fn == dota::Enum::ModifierFunction::MagicalResistanceBonus) return NPC_GetMagicalResistance(npc) * 100.0f;
    if (fn == dota::Enum::ModifierFunction::MovespeedBonusConstant) return NPC_GetMoveSpeed(npc);
    return 0.0f;
}

float NPC_GetModifierPropertyHighest(dota::Handle npc, dota::Enum::ModifierFunction fn) {
    return NPC_GetModifierProperty(npc, fn);
}

float NPC_GetStatusResistance(dota::Handle npc) {
    return NPC_GetModifierProperty(npc, dota::Enum::ModifierFunction::StatusResistanceStacking) * 0.01f;
}

float NPC_GetBarrier(dota::Handle npc, dota::Enum::DamageType dmg_type) {
    if (dmg_type == dota::Enum::DamageType::Physical) {
        return NPC_GetModifierProperty(npc, dota::Enum::ModifierFunction::PhysicalConstantBlock);
    }
    if (dmg_type == dota::Enum::DamageType::Magical) {
        return NPC_GetModifierProperty(npc, dota::Enum::ModifierFunction::MagicalConstantBlock);
    }
    // SAM-205: снятие здоровья игнорирует барьеры всех типов.
    if (dmg_type == dota::Enum::DamageType::HPRemoval) {
        return 0.0f;
    }
    return NPC_GetModifierProperty(npc, dota::Enum::ModifierFunction::TotalConstantBlock);
}

bool Traits_ClassifyAbility(dota::Handle ability, dota::TraitDescriptor* out_desc) {
    if (!ability.IsValid() || !out_desc) return false;
    *out_desc = {};

    const auto* snap = Ability_GetSnapshot(ability);
    dota::Hash32 nh = snap ? snap->name_hash : Data_GetRuntimeNameHash(ability);
    const auto* ab_spec = dota::db::FindAbility(static_cast<dota::AbilityId>(nh));
    const auto* it_spec = dota::db::FindItem(static_cast<dota::ItemId>(nh));

    float dmg = Data_EvalAbilitySpecial(ability, dota::Hash("damage"), -1);
    if (dmg <= 0.0f) dmg = Data_EvalAbilitySpecial(ability, dota::Hash("abilitydamage"), -1);
    if (dmg <= 0.0f && ab_spec && ab_spec->damage > 0.0f) dmg = ab_spec->damage;

    float cast_pt = snap ? snap->cast_point : Ability_GetCastPoint(ability);
    if (cast_pt <= 0.0f) {
        if (ab_spec) cast_pt = ab_spec->cast_point;
        else if (it_spec) cast_pt = it_spec->cast_point;
    }

    out_desc->cast_delay = cast_pt;
    out_desc->raw_damage = dmg;
    out_desc->damage_type = ab_spec ? ab_spec->damage_type : dota::Enum::DamageType::Magical;

    if (ab_spec) {
        if (ab_spec->is_shield) out_desc->is_shield_or_save = true;
        if (ab_spec->is_heal) {
            out_desc->is_heal = true;
            out_desc->heal_amount = 300.0f;
        }
        if (ab_spec->is_mana_restore) {
            out_desc->is_mana_restore = true;
            out_desc->mana_restore_amount = 175.0f;
        }
        if (ab_spec->is_nuke) out_desc->is_nuke = true;
        if (ab_spec->is_stun_or_disable) {
            out_desc->is_disable = true;
            out_desc->disable_duration = ab_spec->stun_duration > 0.0f ? ab_spec->stun_duration : 2.5f;
            out_desc->pierces_debuff_immunity = ab_spec->pierces_immunity;
            out_desc->breaks_channel = true;
        }
    }
    if (it_spec) {
        if (it_spec->save_kinds != dota::Enum::SaveKind::None) {
            out_desc->is_shield_or_save = true;
            out_desc->grants_invulnerability = dota::Enum::HasFlag(it_spec->save_kinds, dota::Enum::SaveKind::Invuln);
            out_desc->dispels_basic = dota::Enum::HasFlag(it_spec->save_kinds, dota::Enum::SaveKind::DispelBasic);
            out_desc->dispels_strong = dota::Enum::HasFlag(it_spec->save_kinds, dota::Enum::SaveKind::DispelStrong);
            if (it_spec->self_push_distance > 0.0f) {
                out_desc->is_displacement = true;
                out_desc->max_reach = it_spec->self_push_distance;
            }
        }
    }

    auto match_any = [nh](std::initializer_list<dota::Hash32> list) {
        for (dota::Hash32 h : list) {
            if (h == nh) return true;
        }
        return false;
    };

    using dota::Hash;
    if (match_any({Hash("item_glimmer_cape"), Hash("item_cyclone"), Hash("item_wind_waker"),
                   Hash("item_lotus_orb"), Hash("item_crimson_guard"), Hash("item_pipe"),
                   Hash("item_solar_crest"), Hash("item_pavise"), Hash("item_black_king_bar"),
                   Hash("abaddon_aphotic_shield"), Hash("dazzle_shallow_grave"),
                   Hash("oracle_false_promise"), Hash("oracle_fates_edict"),
                   Hash("obsidian_destroyer_astral_imprisonment"), Hash("shadow_demon_disruption"),
                   Hash("omniknight_repel")})) {
        out_desc->is_shield_or_save = true;
        out_desc->grants_invulnerability = out_desc->grants_invulnerability || match_any({
            Hash("item_cyclone"), Hash("item_wind_waker"),
            Hash("obsidian_destroyer_astral_imprisonment"), Hash("shadow_demon_disruption"),
            Hash("dazzle_shallow_grave"), Hash("oracle_false_promise")});
        out_desc->dispels_basic = out_desc->dispels_basic || match_any({Hash("item_cyclone"), Hash("item_wind_waker"), Hash("item_lotus_orb")});
        out_desc->dispels_strong = out_desc->dispels_strong || match_any({Hash("abaddon_aphotic_shield"), Hash("oracle_false_promise")});
        out_desc->absorb_capacity = match_any({Hash("item_glimmer_cape"), Hash("item_pipe"), Hash("item_pavise")})
                                        ? 300.0f
                                        : (match_any({Hash("abaddon_aphotic_shield"), Hash("item_solar_crest")}) ? 250.0f : 0.0f);
    }

    if (match_any({Hash("item_blink"), Hash("item_overwhelming_blink"), Hash("item_swift_blink"),
                   Hash("item_arcane_blink"), Hash("item_force_staff"), Hash("item_hurricane_pike"),
                   Hash("antimage_blink"), Hash("queenofpain_blink"), Hash("morphling_waveform"),
                   Hash("shredder_timber_chain"), Hash("faceless_void_time_walk"),
                   Hash("puck_phase_shift"), Hash("marci_grapple"), Hash("void_spirit_astral_step")})) {
        out_desc->is_displacement = true;
        if (out_desc->max_reach <= 0.0f) {
            out_desc->max_reach = match_any({Hash("item_force_staff"), Hash("item_hurricane_pike")}) ? 600.0f : 1200.0f;
        }
        out_desc->dodges_projectiles = match_any({
            Hash("item_blink"), Hash("item_swift_blink"), Hash("item_arcane_blink"),
            Hash("antimage_blink"), Hash("queenofpain_blink"), Hash("morphling_waveform"),
            Hash("puck_phase_shift")});
    }

    float stun_dur = snap ? snap->stun_duration : Data_EvalAbilitySpecial(ability, Hash("stun_duration"), -1);
    if (stun_dur <= 0.0f && ab_spec) stun_dur = ab_spec->stun_duration;
    if (stun_dur > 0.0f || out_desc->is_disable ||
        match_any({Hash("item_sheepstick"), Hash("item_orchid"), Hash("item_bloodthorn"),
                   Hash("item_abyssal_blade"), Hash("item_rod_of_atos"), Hash("item_gungir"),
                   Hash("lion_impale"), Hash("lion_voodoo"), Hash("shadow_shaman_voodoo"),
                   Hash("shadow_shaman_shackles"), Hash("rubick_telekinesis"), Hash("bane_fiends_grip")})) {
        out_desc->is_disable = true;
        out_desc->disable_duration = stun_dur > 0.0f ? stun_dur : 2.5f;
        out_desc->is_instant_hex_or_silence = match_any({
            Hash("item_sheepstick"), Hash("item_orchid"), Hash("item_bloodthorn"),
            Hash("lion_voodoo"), Hash("shadow_shaman_voodoo"), Hash("rubick_telekinesis")});
        out_desc->breaks_channel = !match_any({Hash("item_rod_of_atos"), Hash("item_gungir")});
        out_desc->pierces_debuff_immunity = out_desc->pierces_debuff_immunity || match_any({Hash("item_abyssal_blade"), Hash("bane_fiends_grip")});
    }

    if (match_any({Hash("item_mekansm"), Hash("item_guardian_greaves"), Hash("item_faerie_fire"),
                   Hash("item_cheese"), Hash("dazzle_shadow_wave"), Hash("omniknight_purification"),
                   Hash("chen_hand_of_god"), Hash("oracle_purifying_flames")})) {
        out_desc->is_heal = true;
        out_desc->heal_amount = 300.0f;
    }
    if (match_any({Hash("item_arcane_boots"), Hash("item_guardian_greaves"), Hash("item_soul_ring"),
                   Hash("keeper_of_the_light_chakra_magic")})) {
        out_desc->is_mana_restore = true;
        out_desc->mana_restore_amount = 175.0f;
    }

    if (dmg > 0.0f || out_desc->is_nuke || match_any({Hash("item_dagon"), Hash("item_dagon_5"), Hash("item_ethereal_blade"),
                                 Hash("item_shivas_guard"), Hash("tinker_laser"), Hash("lion_finger_of_death"),
                                 Hash("lina_laguna_blade")})) {
        out_desc->is_nuke = true;
        if (out_desc->raw_damage <= 0.0f) out_desc->raw_damage = 400.0f;
    }

    return true;
}

float Traits_CalcEffectiveDamage(dota::Handle ability, dota::Handle target) {
    dota::TraitDescriptor desc{};
    if (!Traits_ClassifyAbility(ability, &desc) || desc.raw_damage <= 0.0f) return 0.0f;

    float dmg = desc.raw_damage;
    if (desc.damage_type == dota::Enum::DamageType::Physical) {
        float armor = NPC_GetPhysicalArmor(target);
        float mult = 1.0f - (0.06f * armor) / (1.0f + 0.06f * std::fabs(armor));
        dmg *= (std::max)(0.05f, mult);
    } else if (desc.damage_type == dota::Enum::DamageType::Magical) {
        float mr = NPC_GetMagicalResistance(target);
        if (mr < 0.0f || mr > 0.99f) mr = 0.25f;
        dmg *= (1.0f - mr);
    }
    float barrier = NPC_GetBarrier(target, desc.damage_type);
    return (std::max)(0.0f, dmg - barrier);
}

float Traits_CalcEffectiveDuration(dota::Handle ability, dota::Handle target) {
    dota::TraitDescriptor desc{};
    if (!Traits_ClassifyAbility(ability, &desc)) return 0.0f;
    float sr = NPC_GetStatusResistance(target);
    if (sr < 0.0f) sr = 0.0f;
    if (sr > 0.95f) sr = 0.95f;
    return desc.disable_duration * (1.0f - sr);
}

bool Monitors_GetRoshanStatus(dota::RoshanStatusAbi* out_status) {
    if (!out_status) return false;
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    *out_status = host::g_Omni.roshan;
    return true;
}

size_t Monitors_GetActiveTeleports(dota::TeleportInfoAbi* out_buf, size_t max_count) {
    if (!out_buf || max_count == 0) return 0;
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    size_t n = (std::min)(max_count, host::g_Omni.active_tps.size());
    for (size_t i = 0; i < n; ++i) out_buf[i] = host::g_Omni.active_tps[i];
    return n;
}

size_t Monitors_GetNeutralCamps(dota::CampInfoAbi* out_buf, size_t max_count) {
    if (!out_buf || max_count == 0) return 0;
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    size_t n = (std::min)(max_count, host::g_Omni.neutral_camps.size());
    for (size_t i = 0; i < n; ++i) out_buf[i] = host::g_Omni.neutral_camps[i];
    return n;
}

dota::Vec3 Spatial_FindSafestPointInDisc(dota::Vec3 center, float radius) {
    std::vector<dota::Vec3> enemies;
    {
        std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
        auto my_team = Entity_GetTeamNum(host::g_Runtime.local_hero);
        for (dota::Handle h : host::g_Runtime.all_heroes) {
            auto* b = host::GetOrBuildUnitBundle(h);
            if (b && b->info.is_alive && !b->info.is_dormant && b->info.team != my_team) {
                enemies.push_back(b->info.pos);
            }
        }
    }

    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    host::PruneExpiredObstaclesLocked();

    dota::Vec3 best = center;
    float best_score = -1e9f;
    constexpr float kTwoPi = 6.283185307179586f;

    for (float ring_frac : {0.4f, 0.75f, 1.0f}) {
        float r = radius * ring_frac;
        for (int a = 0; a < 16; ++a) {
            float ang = kTwoPi * static_cast<float>(a) / 16.0f;
            dota::Vec3 cand{center.x + std::cos(ang) * r, center.y + std::sin(ang) * r, center.z};
            if (!GridNav_IsTraversable(cand)) continue;

            float min_enemy_dist = 5000.0f;
            for (const auto& ep : enemies) {
                min_enemy_dist = (std::min)(min_enemy_dist, cand.Dist2D(ep));
            }
            float score = min_enemy_dist - host::ObstaclePenaltyAt(cand);
            if (score > best_score) {
                best_score = score;
                best = cand;
            }
        }
    }
    return best;
}

// Mock-backend loopback: run registered interceptors (priority order) over a
// caller-owned buffer. An interceptor absorbs the packet by returning
// dota::net::PacketAction::Drop == 2 (Pass == 0, Mutated == 1). Snapshot
// under g_Omni.mtx, invoke with no locks held: callbacks may re-enter
// Net_UninterceptPacket / NoteLiveDrop (both take g_Omni.mtx).
// SEH-only inner helper (no destructible locals: no lock, no std:: types —
// MSVC C2712 forbids __try next to objects that need unwinding under /EHsc).
// Mirrors InvokeSubscriberSEH: true = ran (action in out_action),
// false = crashed. The unregister lock stays in UnregisterNetInterceptorById.
bool InvokeNetInterceptorInner(uint8_t (*cb)(void*, void*, size_t), void* ctx,
                               void* payload, size_t size,
                               uint8_t* out_action) noexcept {
    __try {
        *out_action = cb(ctx, payload, size);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        *out_action = 0;
        return false;
    }
}

// Lock-only cleanup (no __try): drop the crashing interceptor by id.
void UnregisterNetInterceptorById(uint64_t id) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    auto& v = host::g_Omni.net_interceptors;
    v.erase(std::remove_if(v.begin(), v.end(),
                           [id](const host::PacketInterceptEntry& e) {
                               return e.id == id;
                           }),
            v.end());
}

void DispatchMockNetInterceptors(bool is_recv, uint32_t msg_id, void* payload, size_t size) {
    struct Snap { uint64_t id; uint8_t (*cb)(void*, void*, size_t); void* ctx; };
    Snap buf[32]{};
    size_t n = 0;
    {
        std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
        for (const auto& e : host::g_Omni.net_interceptors) {
            if (e.is_recv != is_recv || e.msg_id != msg_id || !e.cb) continue;
            if (n >= 32) break;
            buf[n++] = {e.id, e.cb, e.ctx};
        }
    }
    for (size_t i = 0; i < n; ++i) {
        // Unload liveness (dev) + SEH crash containment (SAM-79): skip
        // interceptors whose code is gone (unloaded plugin image; the unload
        // sweep removes tracked ids, this covers the rest — mirrors the
        // EventBus::Publish liveness guard), then run survivors under SEH
        // like EventBus subscribers so a crashing interceptor cannot take
        // the host down. The crasher is unregistered so it fires only once.
        // SAM-191: every entry registers in the watchdog flight registry
        // (kernel_process.hpp), like menu callbacks and pool tasks: the
        // 250 ms mark lands on HostWatchdogExit, a 3 s overrun faults the
        // module, and code that never returns is caught by PollWatchdog
        // on the next tick with fault_addr = the interceptor.
        if (!host::GetModuleManager().IsLiveCodeAddress(
                reinterpret_cast<const void*>(buf[i].cb)))
            continue;
        const void* cb_addr = reinterpret_cast<const void*>(buf[i].cb);
        const uint32_t tag =
            static_cast<uint32_t>(msg_id ^ (is_recv ? 0x9E3779B9u : 0u));
        const int flight = host::WatchdogFlights().EnterAt(
            cb_addr, tag, host::HostQpcUs(),
            host::WatchdogPolicy::EntryLevel::Hook);
        uint8_t action = 0;
        const bool ran = InvokeNetInterceptorInner(buf[i].cb, buf[i].ctx,
                                                   payload, size, &action);
        uint64_t elapsed_us = 0;
        if (flight >= 0)
            host::WatchdogFlights().ExitAt(flight, host::HostQpcUs(),
                                           &elapsed_us);
        const bool hang =
            (host::HostWatchdogExit(cb_addr, tag, elapsed_us) ==
             host::WatchdogPolicy::Verdict::Hang);
        if (!ran || hang) {
            if (hang)
                OutputDebugStringA("[Fentanyl] hang (3 s) in Net interceptor; "
                                   "unregistering it, plugin stopped with "
                                   "error\n");
            else
                OutputDebugStringA("[Fentanyl] SEH exception in Net "
                                   "interceptor; unregistering the crashing "
                                   "interceptor\n");
            UnregisterNetInterceptorById(buf[i].id);
            // K-09: перехватчик входит с уровнем Hook (pinned) — зависание
            // держит модуль выключенным до обновления/включения, как в
            // PollWatchdog (без само-перезапуска по лестнице).
            if (hang)
                host::HostOnPluginFault(
                    host::CoffEnvForAddress(cb_addr),
                    host::WatchdogPolicy::kHangFaultCode, cb_addr,
                    true /* hold_till_update */);
            continue;
        }
        if (action == 2u) return; // Drop: absorbed
    }
}

void Net_SendPacket(uint32_t msg_id, const void* payload, size_t size, bool reliable) {
    (void)reliable;
    if (host::g_Mock.enabled) {
        // MockWorld loopback: interceptors observe/mutate the send; there is
        // no engine netchan to touch, so no live-drop is counted here.
        DispatchMockNetInterceptors(false, msg_id, const_cast<void*>(payload), size);
        return;
    }
    (void)msg_id; (void)payload; (void)size;
    // Live EMsg send contract UNVERIFIED (no committed netchan/send slot).
    // Fail closed: count + diagnose instead of silently dropping.
    NoteLiveDrop(host::g_Omni.drop_net_send, "Net_SendPacket",
                 static_cast<uint32_t>(dota::Hash("Net_SendPacket")));
}

void Net_SpoofRecvPacket(uint32_t msg_id, const void* payload, size_t size) {
    if (host::g_Mock.enabled) {
        // MockWorld loopback: feed the fake server packet through recv
        // interceptors (see DispatchMockNetInterceptors).
        DispatchMockNetInterceptors(true, msg_id, const_cast<void*>(payload), size);
        return;
    }
    (void)msg_id; (void)payload; (void)size;
    // Live recv-spoof contract UNVERIFIED. Fail closed (see Net_SendPacket).
    NoteLiveDrop(host::g_Omni.drop_net_spoof, "Net_SpoofRecvPacket",
                 static_cast<uint32_t>(dota::Hash("Net_SpoofRecvPacket")));
}

uint64_t Net_InterceptPacket(bool is_recv, uint32_t msg_id, uint8_t (*cb)(void* ctx, void* payload, size_t size),
                             void* ctx, int32_t priority) {
    if (!cb) return 0;
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    uint64_t id = host::g_Omni.next_id++;
    uint64_t owner = 0;
    if (auto* env = host::ResolveCallerCoffEnv()) {
        owner = env->module_id;
        host::TrackNetIntercept(env, id);
    }
    host::g_Omni.net_interceptors.push_back({id, is_recv, msg_id, cb, ctx, priority, owner});
    std::stable_sort(host::g_Omni.net_interceptors.begin(), host::g_Omni.net_interceptors.end(),
                     [](const host::PacketInterceptEntry& a, const host::PacketInterceptEntry& b) {
                         return a.priority > b.priority;
                     });
    return id;
}

void Net_UninterceptPacket(uint64_t intercept_id) {
    if (intercept_id == 0) return;
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    auto& v = host::g_Omni.net_interceptors;
    v.erase(std::remove_if(v.begin(), v.end(),
                           [intercept_id](const host::PacketInterceptEntry& e) { return e.id == intercept_id; }),
            v.end());
    // SAM-159: single-unintercept drops the kernel handle too (K-06).
    host::KernelObjects().ReleaseByPayload(host::KernelObjectType::NetIntercept,
                                           intercept_id);
}

bool Net_GetChannelStats(dota::NetChannelStatsAbi* out_stats) {
    if (!out_stats) return false;
    *out_stats = {};
    std::lock_guard<std::mutex> lock(host::g_Mock.mtx);
    if (!host::g_Mock.enabled) {
        // No callable netchannel source exists in this build; report absence
        // instead of inventing latency/loss values.
        out_stats->valid = false;
        return false;
    }
    // Deterministic synthetic channel for headless runs (MockWorld only).
    // Connected time follows mock game time; the rest are fixed constants.
    out_stats->avg_latency_ms    = 33.0f;
    out_stats->stddev_latency_ms = 1.5f;
    out_stats->avg_loss          = 0.0f;
    out_stats->time_connected_s  = (std::max)(0.0f, host::g_Mock.game_time);
    out_stats->overflowed        = false;
    out_stats->timing_out        = false;
    out_stats->valid             = true;
    return true;
}

bool Net_RequestGC(uint32_t emsg_id, const void* req, size_t req_size, void* resp, size_t* resp_size) {
    if (resp_size) *resp_size = 0;
    if (host::g_Mock.enabled) {
        // MockWorld: let recv interceptors observe the GC attempt; no mock
        // GC corpus exists, so the round-trip still reports failure without
        // counting a live-drop.
        if (resp) DispatchMockNetInterceptors(true, emsg_id, resp, 0);
        (void)req; (void)req_size;
        return false;
    }
    (void)emsg_id; (void)req; (void)req_size; (void)resp;
    // Live GC round-trip contract UNVERIFIED (no committed EGCMsg slot
    // table). Fail closed: count + diagnose instead of silently dropping.
    NoteLiveDrop(host::g_Omni.drop_gc, "Net_RequestGC",
                 static_cast<uint32_t>(dota::Hash("Net_RequestGC")));
    return false;
}

void Net_IssueStructuredOrder(const dota::StructuredOrderAbi& ord, int32_t priority) {
    // SAM-220 (plan_v3 K-15): void-вербы дропаются в Demo/Spectate/Menu/Lobby
    // целиком — до OnPrepareStructuredOrder, иначе prepare-подписчики
    // сработают и замутят ордер, который Order_Submit ниже всё равно дропнет.
    if (!dota::coff::ModeAllowsOrders(host::GetModuleManager().GetHostMode())) {
        return;
    }
    dota::StructuredOrderAbi mutable_ord = ord;
    if (host::GetEventBus().Publish(dota::Hash64Str("OnPrepareStructuredOrder"), &mutable_ord, sizeof(mutable_ord)) ==
        dota::Enum::Flow::Consume) {
        return;
    }

    uint32_t count = mutable_ord.issuer_count <= 16 ? mutable_ord.issuer_count : 16;
    for (uint32_t i = 0; i < count; ++i) {
        dota::OrderEvent ev{};
        ev.order        = mutable_ord.order;
        ev.issuer       = mutable_ord.issuers[i];
        ev.target_unit  = mutable_ord.target;
        ev.target_pos   = mutable_ord.position;
        ev.ability      = mutable_ord.ability;
        ev.queue        = mutable_ord.queue;
        ev.execute_fast = mutable_ord.bypass_humanizer;
        Order_Submit(ev, priority, 250);
    }
}

dota::CUserCmd* Net_GetCurrentUserCmd() {
    return &host::g_Omni.current_cmd;
}

void Scene_SetWorldLighting(dota::Color /*ambient*/, dota::Color /*shadow*/, float /*specular_power*/) {}
void Scene_SetWeatherMode(int32_t /*weather_id*/) {}
void Scene_SetRiverPaint(int32_t /*river_type*/) {}
void Scene_ReplaceTreeModels(std::string_view /*vmdl_path*/, float /*scale*/) {}
void Scene_SetFogClip(bool /*disable_white_fog*/, bool /*render_particles_in_fow*/, float /*far_z*/) {}

void Scene_SetEntityModel(dota::Handle /*ent*/, std::string_view /*vmdl_path*/) {}
void Scene_SetMeshGroupMask(dota::Handle /*ent*/, uint64_t /*mask*/) {}
void Scene_SetArcanaColorGem(dota::Handle /*ent*/, dota::Color /*gem_color*/) {}

void Scene_SetEntityGlow(dota::Handle ent, bool enable, dota::Color glow_color) {
    void* raw = host::ResolveEntityFromHandleRaw(ent);
    if (!raw) return;
    __try {
        auto* npc = static_cast<sdk::C_DOTA_BaseNPC*>(raw);
        npc->m_bSuppressGlow() = !enable;
        npc->m_colorHeroGlow() = glow_color;
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

uint64_t Gfx_CompileShader(uint8_t /*stage*/, std::string_view hlsl_code) {
    if (hlsl_code.empty()) return 0;
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    return host::g_Omni.next_id++;
}

void Gfx_SetShaderUniform(uint64_t /*shader_id*/, std::string_view /*name*/, const void* /*data*/, size_t /*bytes*/) {}

uint64_t Gfx_CreateBakedSurface(std::string_view id, dota::Vec2 size) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    dota::Hash64 kh = dota::Hash64Str(id);
    if (auto it = host::g_Omni.baked_key_index.find(kh); it != host::g_Omni.baked_key_index.end()) {
        return it->second;
    }
    uint64_t sid = host::g_Omni.next_id++;
    host::g_Omni.baked_surfaces[sid] = {sid, std::string(id), size, true};
    host::g_Omni.baked_key_index[kh] = sid;
    return sid;
}

void Gfx_InvalidateBakedSurface(uint64_t surf_id) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    if (auto it = host::g_Omni.baked_surfaces.find(surf_id); it != host::g_Omni.baked_surfaces.end()) {
        it->second.dirty = true;
    }
}

// SEH-only inner helper (no destructible locals — MSVC C2712 under /EHsc).
// Mirrors InvokeSubscriberSEH: true = ran (result in out_keep), false = crashed.
bool InvokeBakeInner(bool (*bake_cb)(void*), void* ctx, bool* out_keep) noexcept {
    __try {
        *out_keep = bake_cb(ctx);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        *out_keep = false;
        return false;
    }
}

void Gfx_RenderBakedSurface(uint64_t surf_id, dota::Vec2 /*pos*/, bool (*bake_cb)(void* ctx), void* ctx,
                            float /*opacity*/) {
    bool should_bake = false;
    {
        std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
        auto it = host::g_Omni.baked_surfaces.find(surf_id);
        if (it == host::g_Omni.baked_surfaces.end()) return;
        should_bake = it->second.dirty;
    }
    if (should_bake && bake_cb) {
        // SEH: a crashing bake callback must not take the host down. On a
        // crash the surface is marked clean so the crasher is not re-invoked
        // on every frame. SAM-191: the bake registers in the watchdog
        // flight registry like menu callbacks — the 250 ms mark lands on
        // HostWatchdogExit, a 3 s overrun faults the module, and a bake
        // that never returns is caught by PollWatchdog with fault_addr =
        // the bake callback.
        const void* bake_addr = reinterpret_cast<const void*>(bake_cb);
        const uint32_t bake_tag =
            static_cast<uint32_t>(surf_id ^ (surf_id >> 32));
        const int bake_flight = host::WatchdogFlights().EnterAt(
            bake_addr, bake_tag, host::HostQpcUs());
        bool keep_dirty = false;
        const bool bake_ok = InvokeBakeInner(bake_cb, ctx, &keep_dirty);
        uint64_t bake_elapsed_us = 0;
        if (bake_flight >= 0)
            host::WatchdogFlights().ExitAt(bake_flight, host::HostQpcUs(),
                                           &bake_elapsed_us);
        const bool bake_hang =
            (host::HostWatchdogExit(bake_addr, bake_tag, bake_elapsed_us) ==
             host::WatchdogPolicy::Verdict::Hang);
        if (!bake_ok) {
            OutputDebugStringA("[Fentanyl] SEH exception in bake callback; "
                               "surface left clean\n");
            keep_dirty = false;
        } else if (bake_hang) {
            OutputDebugStringA("[Fentanyl] hang (3 s) in bake callback; "
                               "surface left clean, plugin stopped with "
                               "error\n");
            // K-09: bake входит с уровнем Game (pinned) — зависание держит
            // модуль выключенным до обновления/включения, как в PollWatchdog.
            host::HostOnPluginFault(
                host::CoffEnvForAddress(bake_addr),
                host::WatchdogPolicy::kHangFaultCode, bake_addr,
                true /* hold_till_update */);
            keep_dirty = false;
        }
        std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
        if (auto it = host::g_Omni.baked_surfaces.find(surf_id); it != host::g_Omni.baked_surfaces.end()) {
            it->second.dirty = keep_dirty;
        }
    }
}

void Gfx_BlurBakedSurface(uint64_t /*surf_id*/, float /*radius*/) {}
void Gfx_BlurScreenRect(dota::Vec2 /*min_pt*/, dota::Vec2 /*max_pt*/, float /*strength*/) {}

void Gfx_DrawPolygon3D(std::span<const dota::Vec3> pts, dota::Color border, dota::Color /*fill*/, float thickness) {
    if (pts.size() < 2) return;
    for (size_t i = 0; i < pts.size(); ++i) {
        size_t next = (i + 1) % pts.size();
        Render_Line3D(pts[i], pts[next], border, thickness);
    }
}

namespace {
float ScaleHud(float ref_px, float scr_h) noexcept { return ref_px * (scr_h / 1080.0f); }
}

dota::Rect Gui_TopBarHeroPortrait(int32_t player_id) {
    dota::Vec2 scr = Render_ScreenSize();
    float h = scr.y > 0.0f ? scr.y : 1080.0f;
    float w = scr.x > 0.0f ? scr.x : 1920.0f;

    float slot_w = ScaleHud(62.0f, h);
    float slot_h = ScaleHud(36.0f, h);
    float top_y  = ScaleHud(4.0f, h);
    float center_gap = ScaleHud(150.0f, h);
    float half_w = w * 0.5f;

    int32_t idx = (player_id >= 0 && player_id < 10) ? player_id : 0;
    float x = 0.0f;
    if (idx < 5) {
        x = half_w - center_gap * 0.5f - static_cast<float>(5 - idx) * slot_w;
    } else {
        x = half_w + center_gap * 0.5f + static_cast<float>(idx - 5) * slot_w;
    }
    return {x, top_y, slot_w - 2.0f, slot_h};
}

dota::Rect Gui_TopBarUltimateIndicator(int32_t player_id) {
    dota::Rect p = Gui_TopBarHeroPortrait(player_id);
    dota::Vec2 scr = Render_ScreenSize();
    float sz = ScaleHud(12.0f, scr.y > 0.0f ? scr.y : 1080.0f);
    return {p.Center().x - sz * 0.5f, p.BottomLeft().y + 2.0f, sz, sz};
}

dota::Rect Gui_LowerHudAbilitySlot(uint32_t slot_idx) {
    dota::Vec2 scr = Render_ScreenSize();
    float h = scr.y > 0.0f ? scr.y : 1080.0f;
    float w = scr.x > 0.0f ? scr.x : 1920.0f;
    float box = ScaleHud(58.0f, h);
    float start_x = w * 0.5f - ScaleHud(180.0f, h) + static_cast<float>(slot_idx) * (box + ScaleHud(4.0f, h));
    float start_y = h - ScaleHud(96.0f, h);
    return {start_x, start_y, box, box};
}

dota::Rect Gui_LowerHudInventorySlot(uint32_t slot_idx) {
    dota::Vec2 scr = Render_ScreenSize();
    float h = scr.y > 0.0f ? scr.y : 1080.0f;
    float w = scr.x > 0.0f ? scr.x : 1920.0f;
    uint32_t col = slot_idx % 3u;
    uint32_t row = slot_idx / 3u;
    float bw = ScaleHud(56.0f, h);
    float bh = ScaleHud(42.0f, h);
    float start_x = w * 0.5f + ScaleHud(210.0f, h) + static_cast<float>(col) * (bw + ScaleHud(4.0f, h));
    float start_y = h - ScaleHud(110.0f, h) + static_cast<float>(row) * (bh + ScaleHud(4.0f, h));
    return {start_x, start_y, bw, bh};
}

dota::Rect Gui_MinimapBounds() {
    dota::Vec2 scr = Render_ScreenSize();
    float h = scr.y > 0.0f ? scr.y : 1080.0f;
    float size = ScaleHud(244.0f, h);
    return {0.0f, h - size, size, size};
}

dota::Vec3 Gui_MinimapToWorld(dota::Vec2 screen_pt) {
    dota::Rect mm = Gui_MinimapBounds();
    constexpr float kWorldHalf = 8200.0f;
    float nx = mm.Width() > 0.0f ? (screen_pt.x - mm.min.x) / mm.Width() : 0.5f;
    float ny = mm.Height() > 0.0f ? 1.0f - (screen_pt.y - mm.min.y) / mm.Height() : 0.5f;
    return {(nx * 2.0f - 1.0f) * kWorldHalf, (ny * 2.0f - 1.0f) * kWorldHalf, 128.0f};
}

dota::Vec2 Gui_WorldToMinimap(dota::Vec3 world_pt) {
    dota::Rect mm = Gui_MinimapBounds();
    constexpr float kWorldHalf = 8200.0f;
    float nx = (world_pt.x / kWorldHalf + 1.0f) * 0.5f;
    float ny = 1.0f - (world_pt.y / kWorldHalf + 1.0f) * 0.5f;
    return {mm.min.x + nx * mm.Width(), mm.min.y + ny * mm.Height()};
}

uint64_t Nav_AddCircleBlocker(dota::Vec3 center, float radius, float duration_sec) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    uint64_t id = host::g_Omni.next_id++;
    uint64_t exp = duration_sec > 0.0f ? GetTickCount64() + static_cast<uint64_t>(duration_sec * 1000.0f) : 0ULL;
    host::g_Omni.obstacles.push_back({id, 0, center, {}, radius, 10.0f, {}, exp});
    return id;
}

uint64_t Nav_AddSegmentBlocker(dota::Vec3 p1, dota::Vec3 p2, float thickness, float duration_sec) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    uint64_t id = host::g_Omni.next_id++;
    uint64_t exp = duration_sec > 0.0f ? GetTickCount64() + static_cast<uint64_t>(duration_sec * 1000.0f) : 0ULL;
    host::g_Omni.obstacles.push_back({id, 1, p1, p2, thickness, 10.0f, {}, exp});
    return id;
}

uint64_t Nav_AddDangerPolygon(std::span<const dota::Vec3> pts, float traversal_cost_multiplier, float duration_sec) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    uint64_t id = host::g_Omni.next_id++;
    uint64_t exp = duration_sec > 0.0f ? GetTickCount64() + static_cast<uint64_t>(duration_sec * 1000.0f) : 0ULL;
    host::NavObstacleEntry e{id, 2, {}, {}, 0.0f, traversal_cost_multiplier, {pts.begin(), pts.end()}, exp};
    host::g_Omni.obstacles.push_back(std::move(e));
    return id;
}

void Nav_RemoveObstacle(uint64_t obstacle_id) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    host::g_Omni.obstacles.erase(
        std::remove_if(host::g_Omni.obstacles.begin(), host::g_Omni.obstacles.end(),
                       [obstacle_id](const host::NavObstacleEntry& o) { return o.id == obstacle_id; }),
        host::g_Omni.obstacles.end());
}

// ---- O-15 shared navigation model (host-owned, double-buffered). ----
// The single NavHostModel lives here on the host, refreshed lazily from the
// obstacle registry while the caller holds g_Omni.mtx. Nav_FindSafePath is
// served from its Pin(), so the common plugin path needs no per-plugin
// model and never hand-rolls cells. Worker-side custom solves keep using
// header snapshots over the GridNav verbs. No new ABI: the host snapshot
// itself stays host-side.
namespace nav_host_detail {

struct SharedModel {
  dota::nav::NavHostModel model{};
  std::vector<dota::nav::Cell> front{};
  std::vector<dota::nav::Cell> back{};
  bool ready = false;
};

inline SharedModel &State() {
  static SharedModel s;
  return s;
}

// Canonical host grid geometry (Dota map approximation; host-side tuning,
// not an SDK gameplay constant): 256x256 cells at 64u cover +/-8192u.
inline constexpr uint32_t kNavW = 256;
inline constexpr uint32_t kNavH = 256;
inline constexpr float kNavCell = 64.0f;
inline constexpr float kNavHalf = 8192.0f;
inline constexpr size_t kNavN =
    static_cast<size_t>(kNavW) * static_cast<size_t>(kNavH);
// Full A* path budget for the verb answer (thread-local, never the stack).
inline constexpr uint32_t kNavPathCap = 2048;

inline void EnsureLocked(SharedModel &st) {
  if (st.ready && st.front.size() == kNavN && st.back.size() == kNavN) {
    return;
  }
  st.front.assign(kNavN, dota::nav::Cell{});
  st.back.assign(kNavN, dota::nav::Cell{});
  st.model.AttachDouble(st.front.data(), st.back.data(), kNavW, kNavH,
                        dota::Vec3{-kNavHalf, -kNavHalf, 0.0f}, kNavCell);
  st.ready = true;
}

inline int32_t CellAxis(float world, float origin) {
  const float f = (world - origin) / kNavCell;
  if (!(f > -1000000.0f && f < 1000000.0f)) {
    return f < 0.0f ? -1000000 : 1000000;
  }
  return static_cast<int32_t>(f);  // truncation; callers add a 1-cell margin
}

inline int32_t ClampAxis(int32_t v, int32_t hi) {
  if (v < 0) {
    return 0;
  }
  if (v > hi) {
    return hi;
  }
  return v;
}

// Caller holds host::g_Omni.mtx. Rasterizes circle/segment blockers and
// danger polygons into the back buffer, then publishes via Flip.
inline void RefreshLocked(SharedModel &st) {
  host::PruneExpiredObstaclesLocked();
  EnsureLocked(st);
  // Address the buffers through the model pointers, not the vector names:
  // Flip() swaps which vector is front, so st.back is not always the tick
  // buffer. The vectors only own the memory; sizes match after EnsureLocked.
  dota::nav::Cell *dst = st.model.back;
  const dota::nav::Cell *src = st.model.view.cells;
  for (size_t i = 0; i < kNavN; ++i) {
    dst[i] = src[i];
  }
  for (size_t i = 0; i < kNavN; ++i) {
    dst[i].flags = static_cast<uint8_t>(dst[i].flags &
                                        ~dota::nav::kCellBlockedDyn);
    dst[i].danger = 0.0f;
  }
  const dota::Vec3 org = st.model.view.origin;
  const int32_t w1 = static_cast<int32_t>(kNavW) - 1;
  const int32_t h1 = static_cast<int32_t>(kNavH) - 1;
  for (const host::NavObstacleEntry &obs : host::g_Omni.obstacles) {
    if (obs.kind == 0) {
      const float r = obs.radius > 0.0f ? obs.radius : 0.0f;
      const int32_t x0 = ClampAxis(CellAxis(obs.p1.x - r, org.x) - 1, w1);
      const int32_t x1 = ClampAxis(CellAxis(obs.p1.x + r, org.x) + 1, w1);
      const int32_t y0 = ClampAxis(CellAxis(obs.p1.y - r, org.y) - 1, h1);
      const int32_t y1 = ClampAxis(CellAxis(obs.p1.y + r, org.y) + 1, h1);
      for (int32_t y = y0; y <= y1; ++y) {
        for (int32_t x = x0; x <= x1; ++x) {
          const float wx =
              org.x + (static_cast<float>(x) + 0.5f) * kNavCell;
          const float wy =
              org.y + (static_cast<float>(y) + 0.5f) * kNavCell;
          const float dx = wx - obs.p1.x;
          const float dy = wy - obs.p1.y;
          if (dx * dx + dy * dy <= r * r) {
            const size_t idx =
                static_cast<size_t>(y) * kNavW + static_cast<size_t>(x);
            dst[idx].flags = static_cast<uint8_t>(
                dst[idx].flags | dota::nav::kCellBlockedDyn);
          }
        }
      }
    } else if (obs.kind == 1) {
      const float r = obs.radius > 0.0f ? obs.radius : 0.0f;
      const float minx = obs.p1.x < obs.p2.x ? obs.p1.x : obs.p2.x;
      const float maxx = obs.p1.x < obs.p2.x ? obs.p2.x : obs.p1.x;
      const float miny = obs.p1.y < obs.p2.y ? obs.p1.y : obs.p2.y;
      const float maxy = obs.p1.y < obs.p2.y ? obs.p2.y : obs.p1.y;
      const int32_t x0 = ClampAxis(CellAxis(minx - r, org.x) - 1, w1);
      const int32_t x1 = ClampAxis(CellAxis(maxx + r, org.x) + 1, w1);
      const int32_t y0 = ClampAxis(CellAxis(miny - r, org.y) - 1, h1);
      const int32_t y1 = ClampAxis(CellAxis(maxy + r, org.y) + 1, h1);
      for (int32_t y = y0; y <= y1; ++y) {
        for (int32_t x = x0; x <= x1; ++x) {
          const dota::Vec3 c{org.x + (static_cast<float>(x) + 0.5f) * kNavCell,
                             org.y + (static_cast<float>(y) + 0.5f) * kNavCell,
                             0.0f};
          if (host::PointToSegmentDist2D(c, obs.p1, obs.p2) <= r) {
            const size_t idx =
                static_cast<size_t>(y) * kNavW + static_cast<size_t>(x);
            dst[idx].flags = static_cast<uint8_t>(
                dst[idx].flags | dota::nav::kCellBlockedDyn);
          }
        }
      }
    } else if (obs.kind == 2 && !obs.poly.empty()) {
      // Danger polygons never block (GridNav_IsTraversable parity): they add
      // danger so the solver steers around them. The multiplier maps to the
      // solver weight as (multiplier - 1): x10 costs ten times the base step.
      const float add = obs.cost_multiplier - 1.0f;
      if (!(add > 0.0f)) {
        continue;
      }
      float minx = obs.poly[0].x;
      float maxx = obs.poly[0].x;
      float miny = obs.poly[0].y;
      float maxy = obs.poly[0].y;
      for (size_t i = 1; i < obs.poly.size(); ++i) {
        if (obs.poly[i].x < minx) {
          minx = obs.poly[i].x;
        }
        if (obs.poly[i].x > maxx) {
          maxx = obs.poly[i].x;
        }
        if (obs.poly[i].y < miny) {
          miny = obs.poly[i].y;
        }
        if (obs.poly[i].y > maxy) {
          maxy = obs.poly[i].y;
        }
      }
      const int32_t x0 = ClampAxis(CellAxis(minx, org.x) - 1, w1);
      const int32_t x1 = ClampAxis(CellAxis(maxx, org.x) + 1, w1);
      const int32_t y0 = ClampAxis(CellAxis(miny, org.y) - 1, h1);
      const int32_t y1 = ClampAxis(CellAxis(maxy, org.y) + 1, h1);
      for (int32_t y = y0; y <= y1; ++y) {
        for (int32_t x = x0; x <= x1; ++x) {
          const dota::Vec3 c{org.x + (static_cast<float>(x) + 0.5f) * kNavCell,
                             org.y + (static_cast<float>(y) + 0.5f) * kNavCell,
                             0.0f};
          if (host::PointInPoly2D(c, obs.poly)) {
            const size_t idx =
                static_cast<size_t>(y) * kNavW + static_cast<size_t>(x);
            if (add > dst[idx].danger) {
              dst[idx].danger = add;
            }
          }
        }
      }
    }
  }
  st.model.Flip();
}

}  // namespace nav_host_detail

std::span<const dota::Vec3> Nav_FindSafePath(dota::Handle mover, dota::Vec3 goal, bool ignore_trees) {
    const dota::Vec3 start = Entity_GetAbsOrigin(mover);

    // Solve over a private copy of the host front buffer: the refresh above
    // runs under g_Omni.mtx, the A* itself off-lock so obstacle registration
    // never stalls on a solve and a concurrent refresh cannot tear the cells
    // under it.
    thread_local std::vector<dota::nav::Cell> s_cells;
    thread_local std::vector<float> s_dist;
    thread_local std::vector<int32_t> s_parent;
    thread_local std::vector<int32_t> s_heap_pos;
    thread_local std::vector<uint8_t> s_closed;
    thread_local std::vector<uint32_t> s_heap;
    thread_local dota::nav::Path<nav_host_detail::kNavPathCap> s_path;
    thread_local std::vector<dota::Vec3> s_out;

    dota::nav::NavSnapshot snap{};
    {
        std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
        nav_host_detail::SharedModel &st = nav_host_detail::State();
        nav_host_detail::RefreshLocked(st);
        snap = st.model.Pin();
        // Copy the pinned front cells (snap.cells), never st.front: after a
        // Flip the vectors swap roles, so only the model pointer is current.
        s_cells.assign(snap.cells,
                       snap.cells + static_cast<size_t>(snap.w) *
                           static_cast<size_t>(snap.h));
        snap.cells = s_cells.data();
    }

    s_out.clear();
    const size_t n = static_cast<size_t>(snap.w) * static_cast<size_t>(snap.h);
    if (s_dist.size() < n) {
        s_dist.assign(n, 0.0f);
        s_parent.assign(n, 0);
        s_heap_pos.assign(n, 0);
        s_closed.assign(n, 0);
        s_heap.assign(n, 0u);
    }
    const dota::nav::SolveScratch sc{
        std::span<float>(s_dist.data(), s_dist.size()),
        std::span<int32_t>(s_parent.data(), s_parent.size()),
        std::span<int32_t>(s_heap_pos.data(), s_heap_pos.size()),
        std::span<uint8_t>(s_closed.data(), s_closed.size()),
        std::span<uint32_t>(s_heap.data(), s_heap.size())};
    dota::nav::SolveOpts opts;
    opts.speed = dota::Speed{300.0f};
    opts.profile.tree_walker = ignore_trees;
    auto from = snap.WorldToCell(start);
    auto dst = snap.WorldToCell(goal);
    bool ok = false;
    if (from.HasValue() && dst.HasValue()) {
        auto r = dota::nav::Solve(snap, *from, *dst, opts, sc, s_path);
        if (r.IsOk() && s_path.n > 0) {
            for (uint32_t i = 0; i < s_path.n; ++i) {
                dota::Vec3 wp = s_path.pts[i];
                wp.z = start.z;
                s_out.push_back(wp);
            }
            ok = true;
        }
    }
    if (!ok) {
        // Best effort, like the old detour: hand back the goal itself.
        s_out.push_back(goal);
    }
    return std::span<const dota::Vec3>(s_out.data(), s_out.size());
}

dota::Vec3 Anim_EmulateAttachment(dota::Handle unit, std::string_view /*attach_name*/,
                                  dota::Enum::GameActivity /*activity*/, float cycle_0_to_1, int32_t /*variant*/) {
    dota::Vec3 pos = Entity_GetAbsOrigin(unit);
    const auto* info = Entity_GetSnapshot(unit);
    float yaw_rad = (info ? info->yaw : 0.0f) * (3.14159265358979323846f / 180.0f);
    float reach = 35.0f + 45.0f * cycle_0_to_1;
    return {pos.x + std::cos(yaw_rad) * reach, pos.y + std::sin(yaw_rad) * reach, pos.z + 96.0f};
}

std::string_view Schema_ReadNetTableString(std::string_view table_name, std::string_view key_name) {
    dota::Hash64 h = dota::Hash64Str(table_name) ^ (dota::Hash64Str(key_name) * 1099511628211ULL);
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    auto it = host::g_Omni.net_tables.find(h);
    return it != host::g_Omni.net_tables.end() ? host::InternString(it->second) : std::string_view{};
}

float Schema_ReadNetTableFloat(std::string_view table_name, std::string_view key_name, float fallback) {
    auto sv = Schema_ReadNetTableString(table_name, key_name);
    if (sv.empty()) return fallback;
    char* end = nullptr;
    float v = std::strtof(std::string(sv).c_str(), &end);
    return (end != nullptr) ? v : fallback;
}

int64_t Schema_ReadNetTableInt(std::string_view table_name, std::string_view key_name, int64_t fallback) {
    auto sv = Schema_ReadNetTableString(table_name, key_name);
    if (sv.empty()) return fallback;
    char* end = nullptr;
    long long v = std::strtoll(std::string(sv).c_str(), &end, 10);
    return (end != nullptr) ? static_cast<int64_t>(v) : fallback;
}

uint64_t Profiler_BeginZone(std::string_view zone_name) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    uint64_t tok = host::g_Omni.next_id++;
    LARGE_INTEGER qpc{};
    QueryPerformanceCounter(&qpc);
    host::g_Omni.active_zones[tok] = {std::string(zone_name), static_cast<uint64_t>(qpc.QuadPart)};
    ++host::g_Omni.zone_depth;
    return tok;
}

void Profiler_EndZone(uint64_t zone_token) {
    LARGE_INTEGER qpc_end{};
    QueryPerformanceCounter(&qpc_end);
    LARGE_INTEGER freq{};
    QueryPerformanceFrequency(&freq);
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    auto it = host::g_Omni.active_zones.find(zone_token);
    if (it != host::g_Omni.active_zones.end()) {
        // SAM-217: completed-zone record for the profile bands (per tick
        // phase / plugin): duration + 250ms over-budget mark. Bounded ring,
        // oldest dropped first; counters survive the ring.
        const uint64_t qpc_begin = it->second.second;
        uint64_t dur_ns = 0;
        if (freq.QuadPart != 0 &&
            static_cast<uint64_t>(qpc_end.QuadPart) >= qpc_begin) {
            const uint64_t delta =
                static_cast<uint64_t>(qpc_end.QuadPart) - qpc_begin;
            dur_ns = delta * 1000000000ULL /
                     static_cast<uint64_t>(freq.QuadPart);
        }
        host::OmniRuntimeState::ProfilerCompletedZone cz{};
        const std::string &nm = it->second.first;
        const size_t n = nm.size() < sizeof(cz.name) - 1
                             ? nm.size()
                             : sizeof(cz.name) - 1;
        std::memcpy(cz.name, nm.data(), n);
        cz.name[n] = '\0';
        cz.dur_ns = dur_ns;
        cz.qpc_end = static_cast<uint64_t>(qpc_end.QuadPart);
        cz.qpc_freq = static_cast<uint64_t>(freq.QuadPart);
        cz.depth = static_cast<uint8_t>(
            host::g_Omni.zone_depth > 255 ? 255 : host::g_Omni.zone_depth);
        cz.over_budget =
            dur_ns >= host::OmniRuntimeState::kProfilerOverBudgetNs;
        if (host::g_Omni.completed_zones.size() >=
            host::OmniRuntimeState::kProfilerCompletedCap)
            host::g_Omni.completed_zones.pop_front();
        host::g_Omni.completed_zones.push_back(cz);
        ++host::g_Omni.profiler_zones_total;
        if (cz.over_budget)
            ++host::g_Omni.profiler_zones_over_budget;
        if (dur_ns > host::g_Omni.profiler_max_dur_ns) {
            host::g_Omni.profiler_max_dur_ns = dur_ns;
            std::memcpy(host::g_Omni.profiler_max_name, cz.name,
                        sizeof(host::g_Omni.profiler_max_name));
        }
        host::g_Omni.active_zones.erase(it);
    }
    if (host::g_Omni.zone_depth > 0) --host::g_Omni.zone_depth;
}

// SAM-217: counters snapshot for tests and the headless JSON export.
ProfilerSnapshot Profiler_SnapshotForTest() {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    ProfilerSnapshot s{};
    s.total = host::g_Omni.profiler_zones_total;
    s.over_budget = host::g_Omni.profiler_zones_over_budget;
    s.max_dur_ns = host::g_Omni.profiler_max_dur_ns;
    s.stored = host::g_Omni.completed_zones.size();
    std::memcpy(s.max_name, host::g_Omni.profiler_max_name,
                sizeof(s.max_name));
    return s;
}

void Profiler_ResetForTest() {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    host::g_Omni.completed_zones.clear();
    host::g_Omni.profiler_zones_total = 0;
    host::g_Omni.profiler_zones_over_budget = 0;
    host::g_Omni.profiler_max_dur_ns = 0;
    host::g_Omni.profiler_max_name[0] = '\0';
}

// SAM-217: headless Chrome-trace-compatible export of completed profiler
// bands: {"profile":{counters},"traceEvents":[{X events with ts/dur in us,
// args.over250ms mark}]}. Opens in ui.perfetto.dev. Truncation-safe: events
// that do not fit whole are dropped, the document stays valid JSON.
size_t Profiler_ExportJson(char *out, size_t cap) {
    struct Ev {
        char name[48]{};
        double ts_us = 0.0;
        double dur_us = 0.0;
        uint32_t tid = 0;
        bool over = false;
    };
    std::vector<Ev> evs;
    ProfilerSnapshot snap{};
    {
        std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
        snap.total = host::g_Omni.profiler_zones_total;
        snap.over_budget = host::g_Omni.profiler_zones_over_budget;
        snap.max_dur_ns = host::g_Omni.profiler_max_dur_ns;
        std::memcpy(snap.max_name, host::g_Omni.profiler_max_name,
                    sizeof(snap.max_name));
        const auto &ring = host::g_Omni.completed_zones;
        if (!ring.empty()) {
            uint64_t base = ring.front().qpc_end;
            for (const auto &cz : ring) {
                // Double math: dur_ns * freq overflows u64 for hour-long
                // zones; precision loss (~ticks) is invisible in us.
                const uint64_t sub = static_cast<uint64_t>(
                    static_cast<double>(cz.dur_ns) *
                    (static_cast<double>(cz.qpc_freq) / 1000000000.0));
                const uint64_t begin =
                    cz.qpc_end > sub ? cz.qpc_end - sub : 0;
                if (begin < base)
                    base = begin;
            }
            evs.reserve(ring.size());
            for (const auto &cz : ring) {
                Ev e{};
                std::memcpy(e.name, cz.name, sizeof(e.name));
                if (cz.qpc_freq != 0) {
                    const double to_us =
                        1000000.0 / static_cast<double>(cz.qpc_freq);
                    e.ts_us = (static_cast<double>(cz.qpc_end) -
                               static_cast<double>(base)) *
                              to_us;
                    e.dur_us = static_cast<double>(cz.dur_ns) / 1000.0;
                    if (e.ts_us < 0.0)
                        e.ts_us = 0.0;
                }
                e.tid = cz.depth;
                e.over = cz.over_budget;
                evs.push_back(e);
            }
        }
    }
    // Manual JSON writer (host has no JSON dep on this path): every event
    // commits whole or not at all (valid JSON always); the return is the
    // full length (snprintf semantics), counting dropped events too.
    std::string head("{\"profile\":{\"total\":");
    head += std::to_string(snap.total);
    head += ",\"over250\":";
    head += std::to_string(snap.over_budget);
    head += ",\"max_ns\":";
    head += std::to_string(snap.max_dur_ns);
    head += ",\"max_name\":\"";
    for (const char *p = snap.max_name; *p; ++p) {
        if (*p == '\"' || *p == '\\')
            head += '\\';
        head += *p;
    }
    head += "\"},\"traceEvents\":[";
    const std::string tail("]}");
    std::string doc = head;
    size_t full = head.size() + tail.size();
    const bool measuring = (out == nullptr || cap == 0);
    bool first_doc = true, first_full = true;
    for (const Ev &e : evs) {
        std::string esc;
        for (const char *p = e.name; *p; ++p) {
            if (*p == '\"' || *p == '\\')
                esc += '\\';
            esc += *p;
        }
        // Size the event exactly first: a truncated snprintf buffer is
        // dropped whole below, never pasted as a prefix.
        const int n = std::snprintf(
            nullptr, 0,
            "{\"name\":\"%s\",\"cat\":\"profile\",\"ph\":\"X\",\"pid\":1,"
            "\"tid\":%u,\"ts\":%.3f,\"dur\":%.3f,\"args\":{\"over250ms\":%s}}",
            esc.c_str(), e.tid, e.ts_us, e.dur_us,
            e.over ? "true" : "false");
        if (n <= 0)
            continue;
        std::string body(static_cast<size_t>(n) + 1, '\0');
        const int m = std::snprintf(
            body.data(), body.size(),
            "{\"name\":\"%s\",\"cat\":\"profile\",\"ph\":\"X\",\"pid\":1,"
            "\"tid\":%u,\"ts\":%.3f,\"dur\":%.3f,\"args\":{\"over250ms\":%s}}",
            esc.c_str(), e.tid, e.ts_us, e.dur_us,
            e.over ? "true" : "false");
        if (m != n)
            continue;
        body.resize(static_cast<size_t>(n));
        full += body.size() + (first_full ? 0 : 1);
        first_full = false;
        const size_t need = body.size() + (first_doc ? 0 : 1);
        if (measuring || doc.size() + need + tail.size() + 1 <= cap) {
            if (!first_doc)
                doc += ',';
            doc += body;
            first_doc = false;
        }
        // Else: drop the whole event; full still counts it.
    }
    doc += tail;
    if (out && cap > 0) {
        // Rows reserve tail + NUL on commit, so a short doc only means the
        // bare skeleton itself does not fit: emit empty, never a prefix.
        if (doc.size() + 1 > cap) {
            out[0] = '\0';
        } else {
            std::memcpy(out, doc.data(), doc.size());
            out[doc.size()] = '\0';
        }
    }
    return full;
}

bool DevTools_IsInspectorOpen() {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    return host::g_Omni.inspector_open;
}

void DevTools_SetInspectorOpen(bool open) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    host::g_Omni.inspector_open = open;
}

// SAM-217: debug-overlay enable flag (menu command; see overlay checkbox in
// RenderEntityAndPluginInspectors). Render_* verbs gate on it in
// RenderTelemetryState::Record; default on.
bool DebugOverlays_IsEnabled() {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    return host::g_Omni.debug_overlays_enabled;
}

void DebugOverlays_SetEnabled(bool on) {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    host::g_Omni.debug_overlays_enabled = on;
}
