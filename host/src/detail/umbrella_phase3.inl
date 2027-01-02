// Included directly inside namespace host / host_impl from schema_bridge.cpp

// ==================== Phase 3: Trackers, Orders, Camps, Lanes, Umbrella Parity ====================

namespace {

bool ContainsCaseInsensitive(std::string_view haystack, std::string_view needle) noexcept {
    if (needle.empty()) return true;
    if (haystack.size() < needle.size()) return false;
    for (size_t i = 0; i + needle.size() <= haystack.size(); ++i) {
        bool eq = true;
        for (size_t j = 0; j < needle.size(); ++j) {
            unsigned char ca = static_cast<unsigned char>(haystack[i + j]);
            unsigned char cb = static_cast<unsigned char>(needle[j]);
            if (std::tolower(ca) != std::tolower(cb)) {
                eq = false;
                break;
            }
        }
        if (eq) return true;
    }
    return false;
}

dota::Enum::LaneId ClassifyPointLane(dota::Vec3 pos) noexcept {
    float diff = pos.x - pos.y;
    if (std::fabs(diff) < 1800.0f) return dota::Enum::LaneId::Mid;
    if (pos.y > pos.x) return dota::Enum::LaneId::Top;
    return dota::Enum::LaneId::Bot;
}

float ComputeLaneProgress0To1(dota::Vec3 pos) noexcept {
    float p = (pos.x + pos.y + 13000.0f) / 26000.0f;
    return (std::clamp)(p, 0.0f, 1.0f);
}

dota::Vec3 CanonicalLaneMidpoint(dota::Enum::LaneId lane) noexcept {
    switch (lane) {
        case dota::Enum::LaneId::Top: return {-6000.0f, 6000.0f, 128.0f};
        case dota::Enum::LaneId::Mid: return {0.0f, 0.0f, 128.0f};
        case dota::Enum::LaneId::Bot: return {6000.0f, -6000.0f, 128.0f};
        default: return {};
    }
}

dota::Hash32 ReadSchemaFieldOrZeroU32(dota::Handle target, std::string_view field_name) {
    dota::Hash32 out = 0;
    const dota::Hash32 chain[1] = {dota::Hash(field_name)};
    if (Schema_ReadField(target, dota::Hash("client"), chain, &out, sizeof(out))) {
        return out;
    }
    return 0;
}

std::string_view ReturnBufferedLocalizerString(std::string s) {
    static thread_local std::array<std::string, 16> s_ring{};
    static thread_local size_t s_idx = 0;
    std::string& slot = s_ring[s_idx % s_ring.size()];
    s_idx = (s_idx + 1) % s_ring.size();
    slot = std::move(s);
    return slot;
}

} // namespace

size_t Trackers_GetParticles(dota::TrackedParticleAbi* out_buf, size_t max_count) {
    if (!out_buf || max_count == 0) return 0;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    size_t n = 0;
    for (int32_t id : host::g_Runtime.tracked_particle_order) {
        if (n >= max_count) break;
        auto it = host::g_Runtime.tracked_particles.find(id);
        if (it != host::g_Runtime.tracked_particles.end() && it->second.active) {
            out_buf[n++] = it->second;
        }
    }
    return n;
}

bool Trackers_GetParticleByIndex(int32_t particle_index, dota::TrackedParticleAbi* out_info) {
    if (!out_info || particle_index <= 0) return false;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    auto it = host::g_Runtime.tracked_particles.find(particle_index);
    if (it == host::g_Runtime.tracked_particles.end() || !it->second.active) return false;
    *out_info = it->second;
    return true;
}

float Trackers_GetRecentDamage(dota::Handle target, float window_sec, dota::Handle attacker_filter) {
    if (!target.IsValid() || window_sec <= 0.0f) return 0.0f;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    float now = host::g_Runtime.game_time;
    float sum = 0.0f;
    for (const auto& entry : host::g_Runtime.damage_history) {
        if (entry.target != target) continue;
        if (attacker_filter.IsValid() && entry.source != attacker_filter) continue;
        float dt = now - entry.game_time;
        if (dt >= 0.0f && dt <= window_sec) {
            sum += entry.damage;
        }
    }
    return sum;
}

bool Trackers_GetLastDamage(dota::Handle target, dota::DamageEventAbi* out_event) {
    if (!out_event || !target.IsValid()) return false;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    for (auto it = host::g_Runtime.damage_history.rbegin();
         it != host::g_Runtime.damage_history.rend(); ++it) {
        if (it->target != target) continue;
        out_event->attacker = it->source;
        out_event->victim = it->target;
        out_event->inflictor = it->ability;
        out_event->damage = it->damage;
        out_event->damage_bits = it->damage_bits;
        out_event->game_time = it->game_time;
        return true;
    }
    return false;
}

bool Trackers_GetUnitAnimation(dota::Handle unit, dota::UnitAnimationStateAbi* out_state) {
    if (!out_state || !unit.IsValid()) return false;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    auto it = host::g_Runtime.unit_animations.find(unit.raw);
    if (it == host::g_Runtime.unit_animations.end()) return false;
    *out_state = it->second;
    return true;
}

bool Orders_SubmitTagged(const dota::TaggedOrderAbi& ord) {
    // SAM-220 (plan_v3 K-15): в Demo/Spectate мир есть, а глаголов
    // ордеров нет — отказ кодом (SDK маппит false в OrderError::Denied).
    if (!dota::coff::ModeAllowsOrders(
            host::GetModuleManager().GetHostMode())) {
        return false;
    }
    float submit_now = 0.0f;
    {
        std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
        float now = host::g_Runtime.game_time;
        submit_now = now;
        if (ord.order.issuer.IsValid()) {
            if (auto lit = host::g_Runtime.unit_leases.find(ord.order.issuer.raw);
                lit != host::g_Runtime.unit_leases.end()) {
                if (lit->second.expire_game_time <= now) {
                    host::g_Runtime.unit_leases.erase(lit);
                } else if (lit->second.priority > ord.priority) {
                    return false;
                }
            }
        }
        std::erase_if(host::g_Runtime.recent_tagged_orders, [now](const host::RecentOrderTagEntry& e) {
            return (now - e.game_time) > 2.0f || now < e.game_time;
        });
        if (ord.dedup_window_sec > 0.0f) {
            for (const auto& prev : host::g_Runtime.recent_tagged_orders) {
                if (prev.unit == ord.order.issuer &&
                    prev.order == ord.order.order &&
                    prev.target == ord.order.target_unit &&
                    prev.tag_hash == ord.tag_hash &&
                    prev.pos.Dist2D(ord.order.target_pos) < 8.0f &&
                    (now - prev.game_time) < ord.dedup_window_sec) {
                    return false;
                }
            }
        }
        host::g_Runtime.recent_tagged_orders.push_back(host::RecentOrderTagEntry{
            ord.order.issuer,
            ord.order.order,
            ord.order.target_unit,
            ord.order.target_pos,
            ord.tag_hash,
            now,
        });
        if (host::g_Runtime.recent_tagged_orders.size() > 128) {
            host::g_Runtime.recent_tagged_orders.erase(host::g_Runtime.recent_tagged_orders.begin());
        }
    }
    Order_Submit(ord.order, ord.priority, ord.ttl_ms);
    // SAM-220 supr 1/7: повторный гейт — режим мог смениться между
    // верхним гейтом и вызовом выше (Order_Submit дропнул ордер
    // молча). Откатываем только что записанный dedup-слот и
    // отказываем кодом вместо true при дропнутом ордере.
    if (!dota::coff::ModeAllowsOrders(
            host::GetModuleManager().GetHostMode())) {
        std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
        std::erase_if(host::g_Runtime.recent_tagged_orders,
                      [&](const host::RecentOrderTagEntry& e) {
                        return e.unit == ord.order.issuer &&
                               e.order == ord.order.order &&
                               e.target == ord.order.target_unit &&
                               e.tag_hash == ord.tag_hash &&
                               e.game_time == submit_now;
                      });
        return false;
    }
    return true;
}

bool Orders_IsUnderManualOverride(dota::Handle unit, float window_sec) {
    if (!unit.IsValid() || window_sec <= 0.0f) return false;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    auto it = host::g_Runtime.last_manual_order_time.find(unit.raw);
    if (it == host::g_Runtime.last_manual_order_time.end()) return false;
    float dt = host::g_Runtime.game_time - it->second;
    return dt >= 0.0f && dt <= window_sec;
}

bool Orders_ClaimUnit(dota::Handle unit, uint64_t owner_token, int32_t priority, float duration_sec) {
    if (!unit.IsValid() || owner_token == 0ULL || duration_sec <= 0.0f) return false;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    float now = host::g_Runtime.game_time;
    if (auto it = host::g_Runtime.unit_leases.find(unit.raw); it != host::g_Runtime.unit_leases.end()) {
        if (it->second.expire_game_time > now &&
            it->second.owner_token != owner_token &&
            it->second.priority > priority) {
            return false;
        }
    }
    host::g_Runtime.unit_leases[unit.raw] = host::UnitLeaseEntry{
        owner_token,
        priority,
        now + duration_sec,
    };
    return true;
}

void Orders_ReleaseUnit(dota::Handle unit, uint64_t owner_token) {
    if (!unit.IsValid()) return;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    auto it = host::g_Runtime.unit_leases.find(unit.raw);
    if (it == host::g_Runtime.unit_leases.end()) return;
    if (owner_token == 0ULL || it->second.owner_token == owner_token) {
        host::g_Runtime.unit_leases.erase(it);
    }
}

bool Orders_IsUnitClaimedByOther(dota::Handle unit, uint64_t owner_token) {
    if (!unit.IsValid()) return false;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    auto it = host::g_Runtime.unit_leases.find(unit.raw);
    if (it == host::g_Runtime.unit_leases.end()) return false;
    if (it->second.expire_game_time <= host::g_Runtime.game_time) {
        host::g_Runtime.unit_leases.erase(it);
        return false;
    }
    return it->second.owner_token != owner_token;
}

bool Humanizer_IsInServerCameraBounds(dota::Vec3 pos) {
    dota::CameraStateAbi cam = Camera_GetState();
    float bound = (std::max)(800.0f, cam.distance * 1.25f);
    return pos.Dist2D(cam.pos) <= bound;
}

dota::Vec3 Humanizer_GetServerCameraPos() {
    return Camera_GetState().pos;
}

dota::Vec3 Humanizer_GetServerCursorPos() {
    return Input_GetCursorWorldPos();
}

bool Humanizer_IsSafeTarget(dota::Handle entity) {
    if (!entity.IsValid()) return false;
    const dota::HeroInfo* info = Entity_GetSnapshot(entity);
    if (!info || info->is_dormant) return false;
    return Humanizer_IsInServerCameraBounds(info->pos);
}

int32_t Humanizer_OrdersCanBeCastedThisTick() {
    constexpr int32_t kMaxOrdersPerTick = 8;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    if (host::g_Runtime.orders_tick_id != host::g_Runtime.tick_count) {
        return kMaxOrdersPerTick;
    }
    return (std::max)(0, kMaxOrdersPerTick - host::g_Runtime.orders_this_tick);
}

bool Humanizer_IsSafeToCastOrder() {
    return Humanizer_OrdersCanBeCastedThisTick() > 0;
}

size_t Camp_GetBoxes(dota::CampBoxInfoAbi* out_buf, size_t max_count) {
    if (!out_buf || max_count == 0) return 0;
    std::vector<dota::CampBoxInfoAbi> result;
    {
        std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
        if (!host::g_Runtime.camp_boxes.empty()) {
            result = host::g_Runtime.camp_boxes;
        } else {
            {
                std::lock_guard<std::mutex> olock(host::g_Omni.mtx);
                for (size_t i = 0; i < host::g_Omni.neutral_camps.size(); ++i) {
                    const auto& nc = host::g_Omni.neutral_camps[i];
                    dota::CampBoxInfoAbi box{};
                    box.id = nc.id != 0u ? nc.id : static_cast<uint32_t>(i + 1);
                    box.tier = static_cast<uint8_t>(nc.tier);
                    box.center = nc.pos;
                    box.box_min = {nc.pos.x - 350.0f, nc.pos.y - 350.0f, nc.pos.z - 128.0f};
                    box.box_max = {nc.pos.x + 350.0f, nc.pos.y + 350.0f, nc.pos.z + 256.0f};
                    box.known_stacks = nc.is_stacked ? 2 : 1;
                    box.is_known_clear = false;
                    result.push_back(box);
                }
            }
            if (result.empty()) {
                uint32_t sid = 1;
                for (const auto& [hraw, b] : host::g_Runtime.unit_cache) {
                    if (ContainsCaseInsensitive(b.class_name, "NeutralSpawner")) {
                        dota::CampBoxInfoAbi box{};
                        box.id = sid++;
                        box.tier = 1;
                        box.center = b.info.pos;
                        box.box_min = {b.info.pos.x - 350.0f, b.info.pos.y - 350.0f, b.info.pos.z - 128.0f};
                        box.box_max = {b.info.pos.x + 350.0f, b.info.pos.y + 350.0f, b.info.pos.z + 256.0f};
                        result.push_back(box);
                    }
                }
            }
            if (result.empty()) {
                struct FallbackCamp { dota::Vec3 center; uint8_t tier; };
                static constexpr std::array<FallbackCamp, 4> kFallbacks = {{
                    {{ 3200.0f, -4500.0f, 128.0f}, 0},
                    {{ 4300.0f, -3600.0f, 128.0f}, 2},
                    {{-3200.0f,  4500.0f, 128.0f}, 0},
                    {{-4300.0f,  3600.0f, 128.0f}, 2},
                }};
                for (size_t i = 0; i < kFallbacks.size(); ++i) {
                    const auto& fc = kFallbacks[i];
                    dota::CampBoxInfoAbi box{};
                    box.id = static_cast<uint32_t>(i + 1);
                    box.tier = fc.tier;
                    box.center = fc.center;
                    box.box_min = {fc.center.x - 350.0f, fc.center.y - 350.0f, fc.center.z - 128.0f};
                    box.box_max = {fc.center.x + 350.0f, fc.center.y + 350.0f, fc.center.z + 256.0f};
                    result.push_back(box);
                }
            }
            host::g_Runtime.camp_boxes = result;
        }

        // Compute dynamic occupancy from live neutral creeps when known_stacks wasn't pre-populated
        for (auto& box : result) {
            int32_t creeps_inside = 0;
            for (dota::Handle ch : host::g_Runtime.all_creeps) {
                const auto* b = host::GetOrBuildUnitBundle(ch);
                if (!b || !b->info.is_alive) continue;
                const dota::Vec3& p = b->info.pos;
                if (p.x >= box.box_min.x && p.x <= box.box_max.x &&
                    p.y >= box.box_min.y && p.y <= box.box_max.y) {
                    ++creeps_inside;
                }
            }
            if (creeps_inside > 0 && box.known_stacks == 0) {
                box.known_stacks = 1;
                box.is_known_clear = false;
            } else if (creeps_inside == 0 && box.known_stacks == 0) {
                box.is_known_clear = true;
            }
        }
    }
    size_t n = (std::min)(max_count, result.size());
    for (size_t i = 0; i < n; ++i) out_buf[i] = result[i];
    return n;
}

dota::Handle CustomEntities_GetSpiritBear(dota::Handle hero) {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    dota::Handle target = hero.IsValid() ? hero : host::g_Runtime.local_hero;
    dota::Handle bear_from_schema{};
    if (target.IsValid()) {
        const dota::Hash32 chain[1] = {dota::Hash("m_hBear")};
        sdk::CHandle ch{};
        if (Schema_ReadField(target, dota::Hash("client"), chain, &ch, sizeof(ch))) {
            bear_from_schema = ch.to_handle();
        }
        if (bear_from_schema.IsValid()) return bear_from_schema;
    }
    dota::Enum::TeamNum target_team = target.IsValid() ? Entity_GetTeamNum(target) : dota::Enum::TeamNum::None;
    for (dota::Handle h : host::g_Runtime.all_creeps) {
        const auto* b = host::GetOrBuildUnitBundle(h);
        if (!b || !b->info.is_alive) continue;
        bool is_bear = (b->info.name_hash == static_cast<dota::Hash32>(dota::UnitClassId::SpiritBear)) ||
                       ContainsCaseInsensitive(b->unit_name, "spirit_bear") ||
                       ContainsCaseInsensitive(b->class_name, "SpiritBear");
        if (!is_bear) continue;
        if (target.IsValid() && Entity_GetOwner(h) == target) return h;
        if (target_team == dota::Enum::TeamNum::None || b->info.team == target_team) return h;
    }
    return {};
}

dota::Handle CustomEntities_GetTempestDouble(dota::Handle hero) {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    dota::Handle target = hero.IsValid() ? hero : host::g_Runtime.local_hero;
    for (dota::Handle h : host::g_Runtime.all_heroes) {
        const auto* b = host::GetOrBuildUnitBundle(h);
        if (!b || !b->info.is_alive || !b->info.is_clone) continue;
        if (h == target) continue;
        if (!target.IsValid() || b->info.real_hero_id == target || Entity_GetOwner(h) == target ||
            b->info.team == Entity_GetTeamNum(target)) {
            return h;
        }
    }
    if (host::g_Runtime.tempest_double.IsValid() && host::g_Runtime.tempest_double != target) {
        return host::g_Runtime.tempest_double;
    }
    return {};
}

dota::Handle CustomEntities_GetVengeIllusion(dota::Handle hero) {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    dota::Handle target = hero.IsValid() ? hero : host::g_Runtime.local_hero;
    for (dota::Handle h : host::g_Runtime.all_heroes) {
        const auto* b = host::GetOrBuildUnitBundle(h);
        if (!b || !b->info.is_alive || !b->info.is_illusion) continue;
        if (h == target) continue;
        if (!target.IsValid() || b->info.real_hero_id == target || Entity_GetOwner(h) == target) {
            return h;
        }
    }
    return {};
}

dota::Handle CustomEntities_GetTetheredUnit(dota::Handle hero) {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    dota::Handle target = hero.IsValid() ? hero : host::g_Runtime.local_hero;
    if (!target.IsValid()) return {};
    constexpr dota::Hash32 kTetherMod = static_cast<dota::Hash32>(dota::BuffId::Modifier_WispTether);
    dota::Handle mod = NPC_GetModifierById(target, kTetherMod);
    if (mod.IsValid()) {
        const dota::Hash32 chain[1] = {dota::Hash("m_hTarget")};
        sdk::CHandle ch{};
        if (Schema_ReadField(mod, dota::Hash("client"), chain, &ch, sizeof(ch))) {
            const dota::Handle tethered = ch.to_handle();
            if (tethered.IsValid() && tethered != target) return tethered;
        }
        dota::Handle caster = Modifier_GetCaster(mod);
        if (caster.IsValid() && caster != target) return caster;
    }
    for (dota::Handle h : host::g_Runtime.all_heroes) {
        if (h == target) continue;
        dota::Handle other_mod = NPC_GetModifierById(h, kTetherMod);
        if (other_mod.IsValid()) {
            dota::Handle caster = Modifier_GetCaster(other_mod);
            if (!caster.IsValid() || caster == target) return h;
        }
    }
    for (dota::Handle h : host::g_Runtime.all_creeps) {
        if (h == target) continue;
        dota::Handle other_mod = NPC_GetModifierById(h, kTetherMod);
        if (other_mod.IsValid()) {
            dota::Handle caster = Modifier_GetCaster(other_mod);
            if (!caster.IsValid() || caster == target) return h;
        }
    }
    return {};
}

int32_t CustomEntities_GetMeepoIndex(dota::Handle hero) {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    dota::Handle target = hero.IsValid() ? hero : host::g_Runtime.local_hero;
    if (!target.IsValid()) return -1;
    int32_t idx = -1;
    const dota::Hash32 chain[1] = {dota::Hash("m_nWhichMeepo")};
    if (Schema_ReadField(target, dota::Hash("client"), chain, &idx, sizeof(idx)) && idx >= 0) {
        return idx;
    }
    const auto* tb = host::GetOrBuildUnitBundle(target);
    if (!tb) return -1;
    constexpr dota::Hash32 kMeepoId = static_cast<dota::Hash32>(dota::HeroId::Meepo);
    if (tb->info.name_hash != kMeepoId && !ContainsCaseInsensitive(tb->unit_name, "meepo")) {
        return -1;
    }
    int32_t clone_order = 1;
    if (!tb->info.is_clone) return 0;
    for (dota::Handle h : host::g_Runtime.all_heroes) {
        const auto* hb = host::GetOrBuildUnitBundle(h);
        if (!hb || hb->info.team != tb->info.team || !hb->info.is_clone) continue;
        if (hb->info.name_hash != kMeepoId && !ContainsCaseInsensitive(hb->unit_name, "meepo")) continue;
        if (h == target) return clone_order;
        ++clone_order;
    }
    return clone_order;
}

namespace {

std::vector<dota::LaneWaveInfoAbi> BuildLaneWavesLocked() {
    struct ClusterAccum {
        dota::Enum::LaneId  lane = dota::Enum::LaneId::Unknown;
        dota::Enum::TeamNum team = dota::Enum::TeamNum::None;
        dota::Vec3          sum_pos{};
        float               total_hp = 0.0f;
        uint32_t            count = 0;
    };
    std::vector<ClusterAccum> clusters;
    for (dota::Handle h : host::g_Runtime.all_creeps) {
        const auto* b = host::GetOrBuildUnitBundle(h);
        if (!b || !b->info.is_alive || b->info.is_dormant) continue;
        if (b->info.team != dota::Enum::TeamNum::Radiant &&
            b->info.team != dota::Enum::TeamNum::Dire) {
            continue;
        }
        dota::Enum::LaneId lane = ClassifyPointLane(b->info.pos);
        bool merged = false;
        for (auto& c : clusters) {
            if (c.team == b->info.team && c.lane == lane) {
                dota::Vec3 centroid = c.sum_pos * (1.0f / static_cast<float>(c.count));
                if (centroid.Dist2D(b->info.pos) <= 900.0f) {
                    c.sum_pos = c.sum_pos + b->info.pos;
                    c.total_hp += b->info.hp;
                    ++c.count;
                    merged = true;
                    break;
                }
            }
        }
        if (!merged) {
            clusters.push_back(ClusterAccum{lane, b->info.team, b->info.pos, b->info.hp, 1u});
        }
    }
    std::vector<dota::LaneWaveInfoAbi> waves;
    waves.reserve(clusters.size());
    uint32_t wid = 1;
    for (const auto& c : clusters) {
        dota::Vec3 cent = c.sum_pos * (1.0f / static_cast<float>(c.count));
        dota::LaneWaveInfoAbi w{};
        w.wave_id = wid++;
        w.lane = c.lane;
        w.team = c.team;
        w.centroid = cent;
        w.mirrored_enemy_pos = {-cent.x, -cent.y, cent.z};
        w.creep_count = c.count;
        w.total_hp = c.total_hp;
        w.progress_0_to_1 = ComputeLaneProgress0To1(cent);
        float dir_sign = (c.team == dota::Enum::TeamNum::Radiant) ? 1.0f : -1.0f;
        w.velocity = {230.0f * dir_sign, 230.0f * dir_sign, 0.0f};
        waves.push_back(w);
    }
    return waves;
}

} // namespace

size_t Lane_GetWaves(dota::LaneWaveInfoAbi* out_buf, size_t max_count) {
    if (!out_buf || max_count == 0) return 0;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    std::vector<dota::LaneWaveInfoAbi> waves = BuildLaneWavesLocked();
    size_t n = (std::min)(max_count, waves.size());
    for (size_t i = 0; i < n; ++i) out_buf[i] = waves[i];
    return n;
}

dota::LaneClashPredictionAbi Lane_PredictClash(dota::Enum::LaneId lane) {
    dota::LaneClashPredictionAbi pred{};
    pred.lane = lane;
    pred.clash_pos = CanonicalLaneMidpoint(lane);
    pred.progress_0_to_1 = 0.5f;
    pred.is_valid = false;
    if (lane == dota::Enum::LaneId::Unknown) return pred;

    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    std::vector<dota::LaneWaveInfoAbi> waves = BuildLaneWavesLocked();
    const dota::LaneWaveInfoAbi* rad_front = nullptr;
    const dota::LaneWaveInfoAbi* dire_front = nullptr;
    for (const auto& w : waves) {
        if (w.lane != lane) continue;
        if (w.team == dota::Enum::TeamNum::Radiant) {
            if (!rad_front || w.progress_0_to_1 > rad_front->progress_0_to_1) rad_front = &w;
        } else if (w.team == dota::Enum::TeamNum::Dire) {
            if (!dire_front || w.progress_0_to_1 < dire_front->progress_0_to_1) dire_front = &w;
        }
    }
    if (rad_front && dire_front) {
        pred.clash_pos = (rad_front->centroid + dire_front->centroid) * 0.5f;
        float dist = rad_front->centroid.Dist2D(dire_front->centroid);
        pred.eta_seconds = dist / 650.0f;
        pred.progress_0_to_1 = ComputeLaneProgress0To1(pred.clash_pos);
        pred.is_valid = true;
    }
    return pred;
}

dota::Enum::RuneType Item_GetBottleRuneType(dota::Handle bottle) {
    if (!bottle.IsValid()) return dota::Enum::RuneType::Invalid;
    int32_t rune_val = static_cast<int32_t>(dota::Enum::RuneType::Invalid);
    const dota::Hash32 chain[1] = {dota::Hash("m_iStoredRuneType")};
    if (Schema_ReadField(bottle, dota::Hash("client"), chain, &rune_val, sizeof(rune_val))) {
        return static_cast<dota::Enum::RuneType>(rune_val);
    }
    return dota::Enum::RuneType::Invalid;
}

dota::Enum::Attribute Item_GetPowerTreadsStat(dota::Handle power_treads) {
    if (!power_treads.IsValid()) return dota::Enum::Attribute::Strength;
    int32_t stat_val = 0;
    const dota::Hash32 chain[1] = {dota::Hash("m_iStat")};
    if (Schema_ReadField(power_treads, dota::Hash("client"), chain, &stat_val, sizeof(stat_val))) {
        if (stat_val >= 0 && stat_val <= 2) {
            return static_cast<dota::Enum::Attribute>(stat_val);
        }
    }
    return dota::Enum::Attribute::Strength;
}

dota::Enum::Attribute Item_GetVambraceStat(dota::Handle vambrace) {
    return Item_GetPowerTreadsStat(vambrace);
}

size_t Item_GetTierTokenChoices(dota::Handle tier_token, dota::Hash32* out_ids, size_t max_count) {
    if (!tier_token.IsValid() || !out_ids || max_count == 0) return 0;
    std::array<dota::Hash32, 4> choices{};
    size_t count = 0;
    const dota::Hash32 vec_chain[1] = {dota::Hash("m_vecItemChoices")};
    if (Schema_ReadField(tier_token, dota::Hash("client"), vec_chain, choices.data(), sizeof(choices))) {
        for (dota::Hash32 ch : choices) {
            if (ch != 0u && count < max_count) out_ids[count++] = ch;
        }
        if (count > 0) return count;
    }
    static constexpr std::array<std::string_view, 4> kChoiceFields = {
        "m_iChoice0", "m_iChoice1", "m_iChoice2", "m_iChoice3"
    };
    for (std::string_view fn : kChoiceFields) {
        dota::Hash32 ch = ReadSchemaFieldOrZeroU32(tier_token, fn);
        if (ch != 0u && count < max_count) out_ids[count++] = ch;
    }
    if (count > 0) return count;

    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    dota::Handle owner = Ability_GetOwnerNPC(tier_token);
    if (owner.IsValid()) {
        int32_t pid = Hero_GetPlayerID(owner);
        if (auto it = host::g_Runtime.player_neutral_info.find(pid);
            it != host::g_Runtime.player_neutral_info.end()) {
            for (dota::Hash32 ch : it->second.current_tier_choices) {
                if (ch != 0u && count < max_count) out_ids[count++] = ch;
            }
        }
    }
    return count;
}

dota::Enum::DrunkenBrawlerState Ability_GetDrunkenBrawlerState(dota::Handle ability) {
    if (!ability.IsValid()) return dota::Enum::DrunkenBrawlerState::Earth;
    int32_t st = 0;
    const dota::Hash32 chain[1] = {dota::Hash("m_iBrawlerState")};
    if (Schema_ReadField(ability, dota::Hash("client"), chain, &st, sizeof(st))) {
        if (st >= 0 && st <= 3) {
            return static_cast<dota::Enum::DrunkenBrawlerState>(st);
        }
    }
    dota::Handle owner = Ability_GetOwnerNPC(ability);
    if (owner.IsValid()) {
        if (NPC_HasModifierById(owner, dota::Hash("modifier_brewmaster_drunken_brawler_void"))) {
            return dota::Enum::DrunkenBrawlerState::Void;
        }
        if (NPC_HasModifierById(owner, dota::Hash("modifier_brewmaster_drunken_brawler_fire"))) {
            return dota::Enum::DrunkenBrawlerState::Fire;
        }
        if (NPC_HasModifierById(owner, dota::Hash("modifier_brewmaster_drunken_brawler_storm"))) {
            return dota::Enum::DrunkenBrawlerState::Storm;
        }
    }
    return dota::Enum::DrunkenBrawlerState::Earth;
}

bool Player_GetNeutralInfo(int32_t player_id, dota::PlayerNeutralInfoAbi* out_info) {
    if (player_id < 0 || !out_info) return false;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    if (auto it = host::g_Runtime.player_neutral_info.find(player_id);
        it != host::g_Runtime.player_neutral_info.end()) {
        *out_info = it->second;
        return true;
    }
    dota::PlayerNeutralInfoAbi info{};
    info.player_id = player_id;
    float gtime = host::g_Runtime.game_time;
    if (gtime >= 3600.0f) info.highest_unlocked_tier = 5;
    else if (gtime >= 2100.0f) info.highest_unlocked_tier = 4;
    else if (gtime >= 1500.0f) info.highest_unlocked_tier = 3;
    else if (gtime >= 900.0f) info.highest_unlocked_tier = 2;
    else if (gtime >= 300.0f) info.highest_unlocked_tier = 1;

    dota::Handle hero{};
    for (const auto& ec : host::g_Runtime.economies) {
        if (ec.player_id == player_id && ec.hero.IsValid()) {
            hero = ec.hero;
            break;
        }
    }
    if (!hero.IsValid() && player_id == host::g_Runtime.local_player_id) {
        hero = host::g_Runtime.local_hero;
    }
    if (hero.IsValid()) {
        dota::Handle neutral = NPC_GetItemByIndex(hero, static_cast<int32_t>(dota::Enum::InventorySlot::NeutralItem));
        if (neutral.IsValid()) {
            Item_GetTierTokenChoices(neutral, info.current_tier_choices.data(), info.current_tier_choices.size());
        }
    }
    *out_info = info;
    return true;
}

size_t Player_GetSelectedUnits(dota::Handle* out_buf, size_t max_count) {
    if (!out_buf || max_count == 0) return 0;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    if (!host::g_Runtime.selected_units.empty()) {
        size_t n = (std::min)(max_count, host::g_Runtime.selected_units.size());
        for (size_t i = 0; i < n; ++i) out_buf[i] = host::g_Runtime.selected_units[i];
        return n;
    }
    if (!host::g_Runtime.selection_cleared && host::g_Runtime.local_hero.IsValid()) {
        out_buf[0] = host::g_Runtime.local_hero;
        return 1;
    }
    return 0;
}

void Player_AddSelectedUnit(dota::Handle unit) {
    if (!unit.IsValid()) return;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    host::g_Runtime.selection_cleared = false;
    for (dota::Handle h : host::g_Runtime.selected_units) {
        if (h == unit) return;
    }
    host::g_Runtime.selected_units.push_back(unit);
}

void Player_ClearSelectedUnits() {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    host::g_Runtime.selected_units.clear();
    host::g_Runtime.selection_cleared = true;
}

dota::Handle Player_GetQueryUnit() {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    if (host::g_Runtime.query_unit.IsValid()) return host::g_Runtime.query_unit;
    if (!host::g_Runtime.selected_units.empty()) return host::g_Runtime.selected_units.front();
    return host::g_Runtime.local_hero;
}

void Player_SetQueryUnit(dota::Handle unit) {
    // Shadow-coherent write: no verified engine selection contract exists,
    // so the g_Runtime shadow is the store of record and Player_GetQueryUnit
    // reads it back. The write is observable through the read path (never
    // silent), so no live-drop is counted; engine reflection is out of scope.
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    host::g_Runtime.query_unit = unit;
}

void Engine_SetQuickBuy(dota::Hash32 item_id_hash, bool reset) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    int32_t pid = host::g_Runtime.local_player_id >= 0 ? host::g_Runtime.local_player_id : 0;
    auto& rvec = host::g_Runtime.quick_buy[pid];
    if (reset) rvec.clear();
    if (item_id_hash != 0u) rvec.push_back(item_id_hash);
    if (host::g_Mock.enabled) {
        auto& mvec = host::g_Mock.quick_buy[pid];
        if (reset) mvec.clear();
        if (item_id_hash != 0u) mvec.push_back(item_id_hash);
    }
}

dota::Enum::UnitTypeFlags NPC_GetUnitTypeFlags(dota::Handle npc) {
    using F = dota::Enum::UnitTypeFlags;
    if (!npc.IsValid()) return F::None;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    const auto* b = host::GetOrBuildUnitBundle(npc);
    if (!b) return F::None;
    F flags = F::None;
    switch (b->info.kind) {
        case dota::EntityKind::Hero:
            flags |= F::Hero | F::ConsideredHero;
            break;
        case dota::EntityKind::Tower:
            flags |= F::Tower | F::Structure;
            break;
        case dota::EntityKind::Building:
            flags |= F::Structure;
            break;
        case dota::EntityKind::Creep:
            flags |= F::Creep;
            if (ContainsCaseInsensitive(b->unit_name, "goodguys") ||
                ContainsCaseInsensitive(b->unit_name, "badguys") ||
                ContainsCaseInsensitive(b->unit_name, "lane")) {
                flags |= F::LaneCreep;
            }
            break;
        case dota::EntityKind::Courier:
            flags |= F::Courier;
            break;
        case dota::EntityKind::Ward:
            flags |= F::Ward;
            break;
        case dota::EntityKind::Roshan:
            flags |= F::Roshan | F::Boss;
            break;
        default:
            break;
    }
    if (ContainsCaseInsensitive(b->unit_name, "fort") || ContainsCaseInsensitive(b->class_name, "Fort")) {
        flags |= F::Fort | F::Ancient | F::Structure;
    }
    if (ContainsCaseInsensitive(b->unit_name, "barracks") || ContainsCaseInsensitive(b->class_name, "Barracks")) {
        flags |= F::Barracks | F::Structure;
    }
    if (ContainsCaseInsensitive(b->unit_name, "shop") || ContainsCaseInsensitive(b->class_name, "Shop")) {
        flags |= F::Shop;
    }
    if (ContainsCaseInsensitive(b->unit_name, "miniboss") || ContainsCaseInsensitive(b->unit_name, "tormentor")) {
        flags |= F::Tormentor | F::Boss;
    }
    if (ContainsCaseInsensitive(b->unit_name, "spirit_bear")) {
        flags |= F::ConsideredHero | F::Creep;
    }
    return flags;
}

float NPC_GetStateDuration(dota::Handle npc, dota::Enum::ModifierState state) {
    if (!npc.IsValid() || !NPC_HasState(npc, state)) return 0.0f;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    const auto* b = host::GetOrBuildUnitBundle(npc);
    if (!b) return 0.0f;
    float max_rem = 0.0f;
    for (dota::Handle bh : b->buffs) {
        float rem = Modifier_GetRemainingTime(bh);
        if (rem > max_rem) max_rem = rem;
    }
    return max_rem;
}

dota::Vec3 NPC_GetAttachmentPosById(dota::Handle npc, dota::Hash32 attach_hash) {
    if (!npc.IsValid()) return {};
    dota::Vec3 origin = Entity_GetAbsOrigin(npc);
    using A = dota::Enum::AttachmentId;
    if (attach_hash == static_cast<dota::Hash32>(A::Head) || attach_hash == static_cast<dota::Hash32>(A::Eyes)) {
        return origin + dota::Vec3{0.0f, 0.0f, 120.0f};
    }
    if (attach_hash == static_cast<dota::Hash32>(A::HitLoc) || attach_hash == static_cast<dota::Hash32>(A::Weapon)) {
        return origin + dota::Vec3{0.0f, 0.0f, 65.0f};
    }
    if (attach_hash == static_cast<dota::Hash32>(A::Attack1) || attach_hash == static_cast<dota::Hash32>(A::Attack2)) {
        return origin + dota::Vec3{30.0f, 0.0f, 75.0f};
    }
    return origin;
}

bool NPC_HasScepter(dota::Handle npc) {
    if (!npc.IsValid()) return false;
    if (NPC_HasModifierById(npc, static_cast<dota::Hash32>(dota::BuffId::Modifier_ItemUltimateScepter)) ||
        NPC_HasModifierById(npc, static_cast<dota::Hash32>(dota::BuffId::Modifier_ItemUltimateScepterConsumed)) ||
        NPC_HasModifierById(npc, static_cast<dota::Hash32>(dota::BuffId::Modifier_ItemUltimateScepterConsumedAlchemist))) {
        return true;
    }
    return NPC_GetItemById(npc, static_cast<dota::Hash32>(dota::ItemId::UltimateScepter), true).IsValid();
}

bool NPC_HasShard(dota::Handle npc) {
    if (!npc.IsValid()) return false;
    if (NPC_HasModifierById(npc, static_cast<dota::Hash32>(dota::BuffId::Modifier_ItemAghanimsShard)) ||
        NPC_HasModifierById(npc, static_cast<dota::Hash32>(dota::BuffId::Modifier_AghanimsShard))) {
        return true;
    }
    bool has_shard = false;
    const dota::Hash32 chain[1] = {dota::Hash("m_bHasShard")};
    if (Schema_ReadField(npc, dota::Hash("client"), chain, &has_shard, sizeof(has_shard)) && has_shard) {
        return true;
    }
    return false;
}

bool NPC_IsInRangeOfShop(dota::Handle npc, dota::Enum::ShopType shop, bool specific) {
    if (!npc.IsValid()) return false;
    dota::Vec3 pos = Entity_GetAbsOrigin(npc);
    dota::Enum::TeamNum team = Entity_GetTeamNum(npc);
    {
        std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
        for (const auto& [hraw, b] : host::g_Runtime.unit_cache) {
            if (!ContainsCaseInsensitive(b.class_name, "shop") &&
                !ContainsCaseInsensitive(b.unit_name, "shop")) {
                continue;
            }
            if (b.info.pos.Dist2D(pos) > 700.0f) continue;
            if (!specific || shop == dota::Enum::ShopType::None) return true;
            if (shop == dota::Enum::ShopType::Secret && ContainsCaseInsensitive(b.unit_name, "secret")) return true;
            if (shop == dota::Enum::ShopType::Side && ContainsCaseInsensitive(b.unit_name, "side")) return true;
            if (shop == dota::Enum::ShopType::Home &&
                !ContainsCaseInsensitive(b.unit_name, "secret") &&
                !ContainsCaseInsensitive(b.unit_name, "side")) {
                return true;
            }
        }
    }
    auto in_home = [&]() {
        bool rad = pos.Dist2D({-7100.0f, -6600.0f, 384.0f}) <= 950.0f;
        bool dire = pos.Dist2D({7100.0f, 6600.0f, 384.0f}) <= 950.0f;
        if (!specific) return rad || dire;
        if (team == dota::Enum::TeamNum::Radiant) return rad;
        if (team == dota::Enum::TeamNum::Dire) return dire;
        return rad || dire;
    };
    auto in_secret = [&]() {
        return pos.Dist2D({-5000.0f, 1950.0f, 256.0f}) <= 750.0f ||
               pos.Dist2D({ 4700.0f, -1300.0f, 256.0f}) <= 750.0f;
    };
    auto in_side = [&]() {
        return pos.Dist2D({-7300.0f,  4100.0f, 128.0f}) <= 750.0f ||
               pos.Dist2D({ 7300.0f, -4100.0f, 128.0f}) <= 750.0f;
    };
    switch (shop) {
        case dota::Enum::ShopType::Home: return in_home();
        case dota::Enum::ShopType::Secret: return in_secret();
        case dota::Enum::ShopType::Side: return in_side();
        case dota::Enum::ShopType::None: return in_home() || in_secret() || in_side();
        default: return in_home() || in_secret();
    }
}

dota::Handle Tower_GetAttackTarget(dota::Handle tower) {
    if (!tower.IsValid()) return {};
    const dota::Hash32 chain1[1] = {dota::Hash("m_hAttackTarget")};
    sdk::CHandle ch{};
    if (Schema_ReadField(tower, dota::Hash("client"), chain1, &ch, sizeof(ch))) {
        const dota::Handle target = ch.to_handle();
        if (target.IsValid()) return target;
    }
    const dota::Hash32 chain2[1] = {dota::Hash("m_hTowerAttackTarget")};
    ch = sdk::CHandle{};
    if (Schema_ReadField(tower, dota::Hash("client"), chain2, &ch, sizeof(ch))) {
        const dota::Handle target = ch.to_handle();
        if (target.IsValid()) return target;
    }
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    for (const auto& atk : host::g_Runtime.attacks) {
        if (atk.source == tower && atk.target.IsValid()) return atk.target;
    }
    for (const auto& proj : host::g_Runtime.tracking_projectiles) {
        if (proj.source == tower && proj.is_attack && proj.target.IsValid()) return proj.target;
    }
    return {};
}

bool Hero_TalentIsLearned(dota::Handle hero, int32_t talent_idx) {
    if (!hero.IsValid() || talent_idx < 0 || talent_idx >= 8) return false;
    uint32_t mask = 0;
    const dota::Hash32 chain[1] = {dota::Hash("m_iTalentBitmask")};
    if (Schema_ReadField(hero, dota::Hash("client"), chain, &mask, sizeof(mask))) {
        return ((mask >> static_cast<uint32_t>(talent_idx)) & 1u) != 0u;
    }
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    const auto* b = host::GetOrBuildUnitBundle(hero);
    if (!b) return false;
    // Table-aware path: talent_idx is the position in db::TalentsFor, so match
    // the expected talent by name hash. Counting spawned talents in insertion
    // order misattributes a lone tier-15 talent to index 0.
    if (dota::db::FindHero(static_cast<dota::HeroId>(dota::Hash(b->unit_name))) != nullptr) {
        const auto talents = dota::db::TalentsFor(
            static_cast<dota::HeroId>(dota::Hash(b->unit_name)));
        if (talent_idx >= static_cast<int32_t>(talents.size())) return false;
        const uint32_t want =
            static_cast<uint32_t>(talents[static_cast<size_t>(talent_idx)]);
        for (dota::Handle ah : b->abilities) {
            auto it = host::g_Runtime.action_names.find(ah.raw);
            if (it == host::g_Runtime.action_names.end()) continue;
            if (static_cast<uint32_t>(dota::Hash(std::string_view(it->second))) != want)
                continue;
            return Ability_GetLevel(ah) > 0;
        }
        return false;
    }
    int32_t seen_talent = 0;
    for (dota::Handle ah : b->abilities) {
        if (auto it = host::g_Runtime.action_names.find(ah.raw);
            it != host::g_Runtime.action_names.end() &&
            ContainsCaseInsensitive(it->second, "special_bonus_")) {
            if (seen_talent == talent_idx) {
                return Ability_GetLevel(ah) > 0;
            }
            ++seen_talent;
        }
    }
    dota::Handle slot_ab = NPC_GetAbilityByIndex(hero, 10 + talent_idx);
    return slot_ab.IsValid() && Ability_GetLevel(slot_ab) > 0;
}

void Render_RoundedProgressRect(dota::Vec2 start, dota::Vec2 end, dota::Color col, float pct, float rounding, float thickness) {
    host::RenderCommandRecord rec{};
    rec.kind = 13;
    rec.p1 = start;
    rec.p2 = end;
    rec.col = col;
    rec.f1 = (std::clamp)(pct, 0.0f, 1.0f);
    rec.f2 = rounding;
    rec.w1.x = thickness;
    host::g_RenderTelemetry.Record(rec);
}

void Render_ShadowRect(dota::Vec2 start, dota::Vec2 end, dota::Color col, float thickness, float rounding) {
    host::RenderCommandRecord rec{};
    rec.kind = 14;
    rec.p1 = start;
    rec.p2 = end;
    rec.col = col;
    rec.f1 = thickness;
    rec.f2 = rounding;
    host::g_RenderTelemetry.Record(rec);
}

void Render_ShadowCircle(dota::Vec2 center, float radius, dota::Color col, float thickness) {
    host::RenderCommandRecord rec{};
    rec.kind = 15;
    rec.p1 = center;
    rec.col = col;
    rec.f1 = radius;
    rec.f2 = thickness;
    host::g_RenderTelemetry.Record(rec);
}

void Render_PushClip(dota::Vec2 start, dota::Vec2 end, bool intersect) {
    host::g_RenderTelemetry.clip_push_calls.fetch_add(1, std::memory_order_relaxed);
    host::g_RenderTelemetry.clip_depth.fetch_add(1, std::memory_order_relaxed);
    host::RenderCommandRecord rec{};
    rec.kind = 16;
    rec.p1 = start;
    rec.p2 = end;
    rec.closed = intersect;
    host::g_RenderTelemetry.Record(rec);
}

void Render_PopClip() {
    host::g_RenderTelemetry.clip_pop_calls.fetch_add(1, std::memory_order_relaxed);
    uint32_t cur = host::g_RenderTelemetry.clip_depth.load(std::memory_order_relaxed);
    while (cur > 0 &&
           !host::g_RenderTelemetry.clip_depth.compare_exchange_weak(
               cur, cur - 1, std::memory_order_relaxed)) {
    }
    host::RenderCommandRecord rec{};
    rec.kind = 17;
    host::g_RenderTelemetry.Record(rec);
}

void Render_SetGlobalAlpha(float alpha) {
    float clamped = (std::clamp)(alpha, 0.0f, 1.0f);
    {
        std::lock_guard<std::mutex> lock(host::g_RenderTelemetry.mtx);
        host::g_RenderTelemetry.global_alpha = clamped;
    }
    host::RenderCommandRecord rec{};
    rec.kind = 18;
    rec.f1 = clamped;
    host::g_RenderTelemetry.Record(rec);
}

void Render_ResetGlobalAlpha() {
    Render_SetGlobalAlpha(1.0f);
}

void Render_CenteredNotification(std::string_view text, float duration) {
    host::RenderCommandRecord rec{};
    rec.kind = 19;
    rec.id_hash = dota::Hash(text);
    rec.f1 = duration;
    host::g_RenderTelemetry.Record(rec);
    Log_Write(1, text);
}

void MiniMap_Ping(dota::Vec3 world_pos, dota::Enum::PingType type) {
    // Local emit: overlay-owned render telemetry plus the read-side ping
    // ring/topic. Live incoming ally ping capture has no verified engine
    // dispatcher yet (see docs/post-patch-runbook.md), so the ring is fed by
    // local emits and Events_PostPing only.
    host::RenderCommandRecord rec{};
    rec.kind = 20;
    rec.w1 = world_pos;
    rec.f1 = static_cast<float>(static_cast<int32_t>(type));
    host::g_RenderTelemetry.Record(rec);
    dota::PingEventAbi pe{};
    pe.pos = world_pos;
    pe.type = type;
    host::FeedPushPing(pe);
}

uint32_t Sound_Play(dota::Hash32 sound_hash, dota::Vec3 pos, float volume,
                    dota::Handle source) {
    dota::SoundEventAbi ev{};
    ev.sound_hash = sound_hash;
    ev.source = source;
    ev.pos = pos;
    ev.volume = volume;
    {
        std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
        ev.guid = host::g_Omni.next_sound_guid++;
    }
    {
        std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
        ev.game_time = host::g_Runtime.game_time;
    }
    // The live engine playback call is UNVERIFIED. In mock the local
    // feed/topic records the request; outside mock no sound plays, so do not
    // publish a synthetic OnGameSound and count a live-drop instead.
    if (host::g_Mock.enabled) {
        host::FeedPushSound(ev);
    } else {
        NoteLiveDrop(host::g_Omni.drop_sound_play, "Sound_Play",
                     static_cast<uint32_t>(dota::Hash("Sound_Play")), source,
                     pos);
    }
    return ev.guid;
}

void MiniMap_DrawLine(dota::Vec3 from, dota::Vec3 to, dota::Color col, float thickness) {
    host::RenderCommandRecord rec{};
    rec.kind = 23;
    rec.w1 = from;
    rec.w2 = to;
    rec.col = col;
    rec.f1 = thickness;
    host::g_RenderTelemetry.Record(rec);
}

void MiniMap_DrawCircle(dota::Vec3 world_pos, dota::Color col, float size) {
    host::RenderCommandRecord rec{};
    rec.kind = 21;
    rec.w1 = world_pos;
    rec.col = col;
    rec.f1 = size;
    host::g_RenderTelemetry.Record(rec);
}

void MiniMap_DrawHeroIcon(dota::Hash32 hero_id_hash, dota::Vec3 world_pos, dota::Color col, float size) {
    host::RenderCommandRecord rec{};
    rec.kind = 22;
    rec.w1 = world_pos;
    rec.col = col;
    rec.id_hash = hero_id_hash;
    rec.icon_kind = dota::Enum::IconKind::Hero;
    rec.f1 = size;
    host::g_RenderTelemetry.Record(rec);
}

bool MiniMap_IsCursorOnMinimap() {
    dota::Vec2 cur = Input_GetCursorScreenPos();
    return Gui_MinimapBounds().Contains(cur);
}

void Particle_SetControlPointEnt(int32_t index, int32_t cp, dota::Handle ent,
                                 dota::Enum::ParticleAttachment attach, dota::Hash32 attach_hash,
                                 dota::Vec3 offset, bool lock_orient) {
    dota::Vec3 pos = ent.IsValid() ? NPC_GetAttachmentPosById(ent, attach_hash) : dota::Vec3{};
    pos = pos + offset;
    dota::TrackedParticleAbi tp{};
    bool found = false;
    {
        std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
        if (auto it = host::g_Runtime.tracked_particles.find(index);
            it != host::g_Runtime.tracked_particles.end()) {
            it->second.attach_type = attach;
            if (cp >= 0 && cp < 16) {
                it->second.cp[static_cast<size_t>(cp)] = pos;
                it->second.cp_mask = static_cast<uint16_t>(it->second.cp_mask | (1u << cp));
            }
            (void)lock_orient;
            tp = it->second;
            found = true;
        }
    }
    if (found) {
        host::GetEventBus().Publish(dota::Hash64Str("OnParticleUpdate"), &tp, sizeof(tp));
    }
}

void Particle_SetShouldDraw(int32_t index, bool should_draw) {
    if (index <= 0) return;
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    host::g_Runtime.particle_should_draw[index] = should_draw;
}

std::string_view FindInternalName(dota::Hash32 token_hash) {
    if (token_hash == 0u) return {};
    std::string found;
    {
        std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
        if (auto it = host::g_Runtime.known_name_by_hash.find(token_hash);
            it != host::g_Runtime.known_name_by_hash.end()) {
            found = it->second;
        } else {
            for (const auto& [_, name] : host::g_Runtime.action_names) {
                if (dota::Hash(name) == token_hash) {
                    found = name;
                    break;
                }
            }
            if (found.empty()) {
                for (const auto& [_, b] : host::g_Runtime.unit_cache) {
                    if (b.info.name_hash == token_hash && !b.unit_name.empty()) {
                        found = b.unit_name;
                        break;
                    }
                }
            }
        }
    }
    if (!found.empty()) {
        return ReturnBufferedLocalizerString(std::move(found));
    }
    return {};
}

std::string_view Localizer_FindToken(dota::Hash32 token_hash) {
    if (token_hash == 0u) return {};
#if FENTANYL_HAS_LOCALIZATION_GEN
    if (std::string_view loc = ::host::loc::Find(token_hash); !loc.empty()) {
        return loc;
    }
#endif
    if (std::string_view internal = FindInternalName(token_hash);
        !internal.empty()) {
        return internal;
    }
    char buf[32]{};
    std::snprintf(buf, sizeof(buf), "#token_0x%08X", static_cast<unsigned>(token_hash));
    return ReturnBufferedLocalizerString(buf);
}

#if FENTANYL_HAS_LOCALIZATION_GEN
std::string_view FindLocalizedDisplayName(std::string_view internal,
                                          std::string_view prefix_a,
                                          std::string_view prefix_b) {
    if (internal.empty()) return {};
    std::string key;
    key.reserve(prefix_a.size() + internal.size());
    key.append(prefix_a);
    key.append(internal);
    if (std::string_view loc = ::host::loc::Find(dota::Hash(key));
        !loc.empty()) {
        return loc;
    }
    key.clear();
    key.append(prefix_b);
    key.append(internal);
    if (std::string_view loc = ::host::loc::Find(dota::Hash(key));
        !loc.empty()) {
        return loc;
    }
    return {};
}
#endif

std::string_view Localizer_FindAbilityName(dota::Hash32 ability_hash) {
#if FENTANYL_HAS_LOCALIZATION_GEN
    std::string internal{FindInternalName(ability_hash)};
    if (std::string_view loc = FindLocalizedDisplayName(internal, "DOTA_Tooltip_ability_",
                                                        "DOTA_Tooltip_Ability_");
        !loc.empty()) {
        return loc;
    }
#endif
    return Localizer_FindToken(ability_hash);
}

std::string_view Localizer_FindItemName(dota::Hash32 item_hash) {
#if FENTANYL_HAS_LOCALIZATION_GEN
    std::string internal{FindInternalName(item_hash)};
    if (std::string_view loc = FindLocalizedDisplayName(internal, "DOTA_Tooltip_Ability_",
                                                        "DOTA_Tooltip_ability_");
        !loc.empty()) {
        return loc;
    }
#endif
    return Localizer_FindToken(item_hash);
}

std::string_view Localizer_FindNpcName(dota::Hash32 unit_hash) {
#if FENTANYL_HAS_LOCALIZATION_GEN
    std::string internal{FindInternalName(unit_hash)};
    if (!internal.empty()) {
        std::string key = internal;
        key.append(":n");
        if (std::string_view loc = ::host::loc::Find(dota::Hash(key));
            !loc.empty()) {
            return loc;
        }
        key = internal;
        key.append("__en:n");
        if (std::string_view loc = ::host::loc::Find(dota::Hash(key));
            !loc.empty()) {
            return loc;
        }
        if (std::string_view loc = ::host::loc::Find(dota::Hash(internal));
            !loc.empty()) {
            return loc;
        }
        // Valve key shape without shipped entries yet:
        // DOTA_Tooltip_npc_dota_hero_<bare>. Tried last; the :n entries
        // above win whenever present.
        {
            std::string_view bare{internal};
            constexpr std::string_view kHeroPrefix{"npc_dota_hero_"};
            if (bare.size() > kHeroPrefix.size() &&
                bare.substr(0, kHeroPrefix.size()) == kHeroPrefix) {
                bare.remove_prefix(kHeroPrefix.size());
            }
            if (!bare.empty()) {
                std::string tkey{"DOTA_Tooltip_npc_dota_hero_"};
                tkey.append(bare);
                if (std::string_view loc = ::host::loc::Find(dota::Hash(tkey));
                    !loc.empty()) {
                    return loc;
                }
            }
        }
    }
#endif
    return Localizer_FindToken(unit_hash);
}

void Chat_PrintClient(std::string_view channel, std::string_view text) {
    std::string line = "[";
    line.append(channel);
    line.append("] ");
    line.append(text);
    Log_Write(1, line);
    host::FeedPushChat(dota::Hash(channel), {}, text);
}

void Chat_Say(std::string_view channel, std::string_view text) {
    std::string line = "[SAY:";
    line.append(channel);
    line.append("] ");
    line.append(text);
    Log_Write(1, line);
    host::FeedPushChat(dota::Hash(channel), {}, text);
    // Local feed stays ungated (observer/test compat); the live engine chat
    // send is UNVERIFIED, so count it as a live-drop outside mock runs.
    if (!host::g_Mock.enabled) {
        NoteLiveDrop(host::g_Omni.drop_chat_say, "Chat_Say",
                     static_cast<uint32_t>(dota::Hash("Chat_Say")));
    }
}

void Chat_Roll(int32_t min_val, int32_t max_val) {
    char buf[64]{};
    std::snprintf(buf, sizeof(buf), "/roll %d %d", min_val, max_val);
    Log_Write(1, buf);
    // /roll needs a live engine chat send (UNVERIFIED): fail closed + count.
    if (!host::g_Mock.enabled) {
        NoteLiveDrop(host::g_Omni.drop_chat_say, "Chat_Roll",
                     static_cast<uint32_t>(dota::Hash("Chat_Roll")));
    }
}

void Chat_Flip() {
    Log_Write(1, "/flip");
    // /flip needs a live engine chat send (UNVERIFIED): fail closed + count.
    if (!host::g_Mock.enabled) {
        NoteLiveDrop(host::g_Omni.drop_chat_say, "Chat_Flip",
                     static_cast<uint32_t>(dota::Hash("Chat_Flip")));
    }
}
