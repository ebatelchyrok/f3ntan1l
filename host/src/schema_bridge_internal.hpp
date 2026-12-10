// schema_bridge_internal.hpp — shared internal declarations for
// the schema_bridge split translation units (host-only).
// Zero behavior change: this header only moves declarations and
// type definitions verbatim out of schema_bridge.cpp; every
// definition still exists exactly once across the split TUs.
#pragma once

// COFF/host separation: COFF plugin targets must never see this.
#ifdef DOTA_BUILD_COFF
#error "schema_bridge_internal.hpp is host-only (DOTA_HOST_BUILD)."
#endif

#include "dota/jobs_abi.hpp"
#include "host_core.hpp"
#include "pool_trace.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <malloc.h>
#include <memory>
#include <mutex>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Forward declarations for schema parameter types. The full
// struct definitions come from internal-sdk headers included by
// each TU before this header; pointers need only be declared.
namespace sdk {
struct C_DOTA_BaseNPC;
struct C_DOTABaseAbility;
} // namespace sdk

namespace host {

// Forward declarations for entities completed in owning TUs.
// - EconSchemaLayout lives in schema_bridge_world.cpp; only
//   references/pointers cross translation units.
struct EconSchemaLayout;
// - HostJobSystem is completed below in this header; the early
//   declaration lets extern globals name it first.
class HostJobSystem;

// ---- Shared state types (moved verbatim) ----
// moved verbatim: schema_bridge.cpp:271-462
struct CachedUnitBundle {
  uint32_t tick = 0;
  dota::HeroInfo info{};
  std::string unit_name;
  std::string class_name;
  dota::Hash32 class_hash = 0;
  int32_t player_id = -1;
  int32_t facet_id = 0;
  std::vector<dota::ActionInfo> actions;
  std::vector<dota::Handle> abilities;
  std::vector<dota::Handle> items;
  std::vector<dota::Handle> buffs;
};

struct CachedBuffInfo {
  dota::Handle id{};
  dota::Handle parent{};
  dota::Handle caster{};
  dota::Handle ability{};
  std::string name;
  dota::Hash32 name_hash = 0;
  float duration = 0.0f;
  float die_time = 0.0f;
  int32_t stacks = 0;
  bool is_debuff = false;
  int32_t serial = 0;
  const void *live_ptr = nullptr;
};

struct DamageHistoryEntry {
  dota::Handle source{};
  dota::Handle target{};
  dota::Handle ability{};
  float damage = 0.0f;
  float game_time = 0.0f;
};

struct UnitLeaseEntry {
  uint64_t owner_token = 0;
  int32_t priority = 0;
  float expire_game_time = 0.0f;
};

struct RecentOrderTagEntry {
  dota::Handle unit{};
  dota::Enum::UnitOrder order = dota::Enum::UnitOrder::None;
  dota::Handle target{};
  dota::Vec3 pos{};
  dota::Hash32 tag_hash = 0;
  float game_time = 0.0f;
};

struct RuntimeState {
  std::recursive_mutex mtx;
  uintptr_t client_base = 0;
  uintptr_t engine2_base = 0;
  uint32_t tick_count = 0;
  float game_time = 0.0f;
  float dota_time = 0.0f;
  float frame_dt = 1.0f / 30.0f;
  dota::Enum::GameState game_state = dota::Enum::GameState::Init;
  bool is_daytime = true;
  bool is_nightstalker_night = false;
  float time_of_day = 0.5f;
  std::array<float, 15> glyph_cd{};
  std::array<float, 15> scan_cd{};
  std::array<int32_t, 15> scan_charges{};

  dota::Handle local_hero{};
  dota::Handle tempest_double{};
  dota::Handle gamerules_handle{};
  void *gamerules_ptr = nullptr;
  dota::Handle player_resource_handle{};
  void *player_resource_ptr = nullptr;
  dota::Handle local_controller_handle{};
  int32_t local_player_id = -1;

  std::vector<dota::Handle> all_heroes;
  std::vector<dota::Handle> all_creeps;
  std::vector<dota::Handle> all_towers;
  std::vector<dota::Handle> all_buildings;
  std::vector<dota::Handle> all_couriers;
  std::vector<dota::Handle> all_live_entities;
  std::vector<dota::Handle> controlled_units;
  std::unordered_map<uint64_t, const void *> live_class_infos;
  std::unordered_map<uint64_t, CachedUnitBundle> unit_cache;
  std::unordered_map<uint64_t, dota::ActionInfo> action_cache;
  std::unordered_map<uint64_t, std::string> action_names;
  std::unordered_map<uint64_t, int32_t> action_costs;
  std::unordered_map<uint64_t, int32_t> action_charges;
  std::unordered_map<uint64_t, CachedBuffInfo> buff_cache;
  std::unordered_map<uint64_t, dota::Handle> live_buff_handles;
  uint64_t next_live_buff_seq = 1;

  std::vector<dota::TreeInfoAbi> trees;
  std::vector<dota::RuneInfoAbi> runes;
  std::vector<dota::PhysicalItemInfoAbi> physical_items;
  std::vector<dota::ThinkerInfoAbi> thinkers;
  std::vector<dota::WardInfoAbi> wards;
  std::vector<dota::TrackingProjectileAbi> tracking_projectiles;
  std::vector<dota::LinearProjectileEventAbi> linear_projectiles;
  std::vector<dota::AttackEventAbi> attacks;
  // M3 read-poll hardening: TTL + generation counters for handle_id
  // recycling (entity handles/entindexes recycle; combatlog names never
  // identity). Served through Projectiles_GetTracking/GetLinear only;
  // never part of the ABI (no DOTA_SDK_API_TABLE growth).
  ProjectileTrackState projectile_track;
  std::vector<dota::PlayerEconomyAbi> economies;
  // Per-tick identity cache rebuilt by ScanLiveEntityChunksLocked from
  // CBasePlayerController (name hash / SteamID64 / HLTV) and
  // C_DOTA_PlayerResource::m_vecPlayerData (SteamID64 / team / bot).
  std::unordered_map<int32_t, dota::PlayerInfoAbi> player_identity;
  std::unordered_map<int32_t, dota::PlayerResourceStatsAbi>
      player_resource_stats;

  // C_DOTA_DataNonSpectator singleton reached through the same identity walk
  // (it is an ordinary entity; no baked address). m_vecDataTeam holds the
  // DataTeamPlayer_t gold/farm block.
  dota::Handle data_non_spectator_handle{};
  void *data_non_spectator_ptr = nullptr;

  // C_DOTATeam entities, indexed by static_cast<size_t>(Enum::TeamNum).
  std::array<dota::Handle, 16> team_handles{};
  std::vector<dota::TeamStatsAbi> team_stats;

  // Live entity class census built from the identity walk (bounded; the
  // schema class meta cache is keyed by CSchemaClassInfo*, so class-name
  // hashing happens once per class, not per entity).
  std::vector<dota::ClassCensusEntryAbi> class_census;
  std::unordered_map<dota::Hash32, uint32_t> class_census_index;
  dota::WorldCensusAbi census{};

  // Provenance counters for the live economy/team readers (this tick).
  dota::EconomyDiagnosticsAbi econ_diag{};
  std::unordered_map<int32_t, std::vector<dota::Hash32>> quick_buy;
  std::unordered_map<dota::Hash32, std::array<int32_t, 15>> item_stock;
  dota::CameraStateAbi camera{};
  std::unordered_map<uint32_t, bool> live_keys_down;
  std::unordered_map<uint32_t, bool> live_prev_keys_down;
  std::unordered_map<uint32_t, bool> live_pressed_this_tick;

  std::unordered_map<uint64_t, std::vector<dota::Handle>> grid_npc_maps;
  uint64_t next_grid_map = 1;

  // Cross-tick delta state for event publishing
  std::unordered_set<uint64_t> emitted_entities;
  std::unordered_map<uint64_t, dota::Handle> emitted_buff_parents;
  struct UnitWatch {
    bool alive = false;
    bool dormant = false;
    uint64_t items = 0;
  };
  struct BuffWatch {
    int32_t stacks = 0;
    float duration = 0.0f;
  };
  std::unordered_map<uint64_t, UnitWatch> unit_watch;
  std::unordered_map<uint64_t, BuffWatch> buff_watch;
  dota::Enum::GameState emitted_game_state = dota::Enum::GameState::Init;
  bool emitted_game_state_valid = false;

  // Monitor snapshot deltas (refreshed every tick, published as events).
  std::unordered_set<uint32_t> emitted_linear_ids;
  std::vector<dota::TeleportInfoAbi> emitted_tps;
  dota::RoshanStatusAbi emitted_roshan{};
  bool emitted_roshan_valid = false;
  bool emitted_gameend_fired = false;

  // FoW awareness & cooldown estimation state
  std::unordered_map<uint64_t, dota::LastSeenInfoAbi> last_seen_heroes;
  std::unordered_map<uint64_t, float> last_known_hero_speed;
  std::unordered_map<uint64_t, float> ability_cd_end_time;

  // Phase 3: Stateful trackers, arbitration, camps, UI selection, localizer
  // reverse cache
  std::unordered_map<int32_t, dota::TrackedParticleAbi> tracked_particles;
  std::vector<int32_t> tracked_particle_order;
  int32_t next_particle_id = 1;
  std::unordered_map<int32_t, bool> particle_should_draw;
  std::vector<DamageHistoryEntry> damage_history;
  std::unordered_map<uint64_t, dota::UnitAnimationStateAbi> unit_animations;
  std::unordered_map<uint64_t, float> last_manual_order_time;
  std::unordered_map<uint64_t, UnitLeaseEntry> unit_leases;
  std::vector<RecentOrderTagEntry> recent_tagged_orders;
  std::vector<dota::CampBoxInfoAbi> camp_boxes;

  // Live monitors: focus-fire (victim raw -> last published signature, so
  // OnFocusFire fires on change/threshold only) and FoW camp activity
  // (camp id -> last fire game_time, 5s debounce).
  std::unordered_map<uint64_t, uint64_t> focusfire_sigs;
  std::unordered_map<uint32_t, float> fow_camp_last_fire;
  std::vector<dota::Handle> selected_units;
  bool selection_cleared = false;
  dota::Handle query_unit{};
  std::unordered_map<int32_t, dota::PlayerNeutralInfoAbi> player_neutral_info;
  std::unordered_map<dota::Hash32, std::string> known_name_by_hash;
  int32_t orders_this_tick = 0;
  uint32_t orders_tick_id = 0;
  dota::HumanizerMode humanizer_mode = dota::HumanizerMode::StrictLegit;
};

// moved verbatim: schema_bridge.cpp:509-557
struct MenuWidgetState {
  uint64_t id = 0;
  uint8_t kind =
      0; // 0=bool,1=int,2=float,3=color,4=keybind,5=combo,6=multiselect,7=priority,8=button,250=container
  dota::Hash64 path_hash = 0;
  std::string name;
  std::string text;
  uint64_t parent = 0;
  bool bval = false;
  int32_t ival = 0;
  float fval = 0.0f;
  dota::Color cval{};
  int32_t vk = 0;
  uint8_t key_mode = 0;
  bool toggle_state = false;
  bool prev_key_down = false;
  bool disabled = false;
  bool visible = true;
  std::string icon;
  std::string tip;
  void (*cb)(void *) = nullptr;
  void *cb_ctx = nullptr;
  // Host-side cleanup attribution: module that created the widget. First
  // creator wins; shared group-0 widgets (UI::Var/KeyBind paths) are
  // last-writer-wins by design, see ClearMenuWidgetsForModule.
  uint64_t owner_module = 0;
  std::vector<std::string> combo_items;
  std::vector<dota::Hash32> multi_ids;
  uint64_t multi_mask = 0;
  std::vector<dota::Hash32> priority_order;
};

struct MenuWidgetSnapshot {
  uint8_t kind = 0;
  bool bval = false;
  int32_t ival = 0;
  float fval = 0.0f;
  dota::Color cval{};
  int32_t vk = 0;
  uint8_t key_mode = 0;
  bool toggle_state = false;
  uint64_t multi_mask = 0;
  std::vector<dota::Hash32> priority_order;
};

struct ConfigProfileSnapshot {
  std::unordered_map<uint64_t, MenuWidgetSnapshot> by_widget_id;
  std::unordered_map<dota::Hash64, MenuWidgetSnapshot> by_path_hash;
};

// moved verbatim: schema_bridge.cpp:576-633
struct RenderCommandRecord {
  uint8_t kind = 0;
  dota::Vec2 p1{};
  dota::Vec2 p2{};
  dota::Vec3 w1{};
  dota::Vec3 w2{};
  dota::Color col{};
  float f1 = 0.0f;
  float f2 = 0.0f;
  dota::Enum::IconKind icon_kind = dota::Enum::IconKind::Hero;
  dota::Hash32 id_hash = 0;
  uint32_t point_count = 0;
  bool closed = false;
};

struct RenderTelemetryState {
  static constexpr size_t kMaxRecorded = 2048;
  std::mutex mtx;
  std::atomic<uint64_t> total_calls{0};
  std::atomic<uint64_t> line2d_calls{0};
  std::atomic<uint64_t> rect_outline_calls{0};
  std::atomic<uint64_t> gradient_rect_calls{0};
  std::atomic<uint64_t> arc2d_calls{0};
  std::atomic<uint64_t> polyline2d_calls{0};
  std::atomic<uint64_t> polyline3d_calls{0};
  std::atomic<uint64_t> draw_icon_calls{0};
  std::atomic<uint64_t> clip_push_calls{0};
  std::atomic<uint64_t> clip_pop_calls{0};
  std::atomic<uint32_t> clip_depth{0};
  float global_alpha = 1.0f;
  std::deque<RenderCommandRecord> commands;

  void Record(const RenderCommandRecord &rec) {
    total_calls.fetch_add(1, std::memory_order_relaxed);
    std::lock_guard<std::mutex> lock(mtx);
    if (commands.size() >= kMaxRecorded) {
      commands.pop_front();
    }
    commands.push_back(rec);
  }

  void Reset() {
    total_calls.store(0, std::memory_order_relaxed);
    line2d_calls.store(0, std::memory_order_relaxed);
    rect_outline_calls.store(0, std::memory_order_relaxed);
    gradient_rect_calls.store(0, std::memory_order_relaxed);
    arc2d_calls.store(0, std::memory_order_relaxed);
    polyline2d_calls.store(0, std::memory_order_relaxed);
    polyline3d_calls.store(0, std::memory_order_relaxed);
    draw_icon_calls.store(0, std::memory_order_relaxed);
    clip_push_calls.store(0, std::memory_order_relaxed);
    clip_pop_calls.store(0, std::memory_order_relaxed);
    clip_depth.store(0, std::memory_order_relaxed);
    std::lock_guard<std::mutex> lock(mtx);
    global_alpha = 1.0f;
    commands.clear();
  }
};

// moved verbatim: schema_bridge.cpp:637-642
struct HotStateEntry {
  size_t size = 0;
  size_t align = 0;
  uint32_t type_tag = 0;
  void *ptr = nullptr;
};

// moved verbatim: schema_bridge.cpp:656-682
struct NavObstacleEntry {
  uint64_t id = 0;
  uint8_t kind = 0; // 0=circle, 1=segment, 2=polygon
  dota::Vec3 p1{};
  dota::Vec3 p2{};
  float radius = 0.0f;
  float cost_multiplier = 10.0f;
  std::vector<dota::Vec3> poly;
  uint64_t expire_ms = 0;
};

struct BakedSurfaceEntry {
  uint64_t id = 0;
  std::string key;
  dota::Vec2 size{};
  bool dirty = true;
};

struct PacketInterceptEntry {
  uint64_t id = 0;
  bool is_recv = false;
  uint32_t msg_id = 0;
  uint8_t (*cb)(void *, void *, size_t) = nullptr;
  void *ctx = nullptr;
  int32_t priority = 0;
  uint64_t owner_module = 0; // CoffEnvironment::module_id of the creator
};

// moved verbatim: schema_bridge.cpp:684-704
struct OmniRuntimeState {
  std::mutex mtx;
  uint64_t next_id = 1;
  std::vector<NavObstacleEntry> obstacles;
  std::unordered_map<uint64_t, BakedSurfaceEntry> baked_surfaces;
  std::unordered_map<dota::Hash64, uint64_t> baked_key_index;
  std::vector<PacketInterceptEntry> net_interceptors;
  std::unordered_map<dota::Hash64, std::string> net_tables;
  dota::RoshanStatusAbi roshan{true,
                               6000.0f,
                               {-2200.0f, 1800.0f, 160.0f},
                               dota::Enum::RoshanLocation::TopPit,
                               0.0f,
                               0.0f};
  std::vector<dota::TeleportInfoAbi> active_tps;
  std::vector<dota::CampInfoAbi> neutral_camps;
  dota::CUserCmd current_cmd{};
  // P0 live-write fail-closed accounting (host-internal only, never ABI).
  // Every MANIPULATION stub that cannot touch the engine increments its
  // drop counter and emits an OutputDebugStringA + flight-recorder entry
  // so a silent no-op is impossible. Counters are protected by mtx.
  uint64_t drop_order_live = 0;
  uint64_t drop_net_send = 0;
  uint64_t drop_net_spoof = 0;
  uint64_t drop_gc = 0;
  uint64_t drop_callbyhash = 0;
  uint64_t drop_global = 0;
  uint64_t drop_resource = 0;
  uint64_t drop_exec = 0;
  uint64_t drop_chat_say = 0;
  uint64_t drop_panorama_live = 0;
  uint64_t drop_camera_live = 0;
  bool inspector_open = false;
  uint64_t zone_depth = 0;
  std::unordered_map<uint64_t, std::pair<std::string, uint64_t>> active_zones;
};

// moved verbatim: schema_bridge.cpp:775-787
struct VersionedServiceEntry {
  dota::SemVer ver{};
  const void *table = nullptr;
};

struct ChannelClaim {
  uint64_t scope_id = 0;
  int32_t priority = -999999;
};

struct UnitChannelReservations {
  std::array<ChannelClaim, 4> channels{};
};

// moved verbatim: schema_bridge.cpp:789-803
struct AlignedArenaBuffer {
  uint8_t *ptr = nullptr;
  explicit AlignedArenaBuffer(size_t cap) noexcept
      : ptr(static_cast<uint8_t *>(_aligned_malloc(cap, 64))) {
    if (ptr)
      std::memset(ptr, 0, cap);
  }
  ~AlignedArenaBuffer() {
    if (ptr)
      _aligned_free(ptr);
  }
  AlignedArenaBuffer(const AlignedArenaBuffer &) = delete;
  AlignedArenaBuffer &operator=(const AlignedArenaBuffer &) = delete;
  uint8_t *data() noexcept { return ptr; }
};

// moved verbatim: schema_bridge.cpp:805-843
struct IndustrialState {
  std::mutex mtx;
  uint64_t start_qpc = 0;
  uint64_t qpc_freq = 1;

  static constexpr size_t kArenaCap = 4 * 1024 * 1024;
  AlignedArenaBuffer arena_buf{kArenaCap};
  size_t arena_offset = 0;

  size_t quota_limit_bytes = 16 * 1024 * 1024;
  size_t quota_used_bytes = 0;
  struct QuotaAllocRecord {
    size_t size = 0;
    CoffEnvironment *env = nullptr; // owning module, null = host/test caller
  };
  std::unordered_map<uintptr_t, QuotaAllocRecord> quota_alloc_sizes;

  std::vector<dota::Handle> soa_handles;
  std::vector<dota::Vec3> soa_positions;
  std::vector<float> soa_healths;
  std::vector<float> soa_max_healths;
  std::vector<float> soa_manas;
  std::vector<uint8_t> soa_teams;
  std::vector<uint32_t> soa_flags;

  uint32_t planner_tick = 0;
  std::unordered_map<uint64_t, UnitChannelReservations> planner_claims;
  std::vector<uint64_t> preempted_scopes;

  std::unordered_map<dota::Hash64, VersionedServiceEntry> versioned_services;
  uint32_t watchdog_budget_us = 4000;
  uint32_t last_elapsed_us = 0;
  uint64_t last_tick_qpc = 0;

  static constexpr size_t kRecorderCap = 2048;
  std::array<dota::FlightRecordEntry, kRecorderCap> recorder{};
  size_t recorder_write = 0;
  size_t recorder_count = 0;
};

// SAM-57: work-stealing pool primitives (§6.1, §6.7-М4).
// Type-erased узел задачи фиксированного размера: fn + ctx либо inline-state
// (до 64 байт, копируется хостом), owner-токен, полоса, stop-флаг, дедлайн.
// Узлы живут в пуле хоста (freelist + new fallback), никогда в квоте плагина;
// границу COFF пересекают только opaque handle + thunk модуля.
struct RangeBatch;

struct JobNode {
  enum class Kind : uint8_t { Single = 0, Range = 1 };
  Kind kind = Kind::Single;
  void (*fn)(void *ctx) = nullptr;
  void *ctx = nullptr;
  uint8_t inline_state[64]{};
  uint8_t inline_size = 0;
  const volatile uint32_t *stop_flag = nullptr;
  uint64_t owner_token = 0;
  uint64_t scope_id = 0; // scope Jobs_ScopeEnter владельца, 0 = вне scope
  uint64_t wait_id = 0;  // запись ожидания Jobs_Spawn/Join2, 0 = fire-and-forget
  uint32_t deadline_tick = 0; // 0 = без дедлайна (тики хоста)
  uint8_t lane = 1;           // dota::Lane как uint8_t (0=Critical…)
  // Kind::Range: полуинтервал [range_lo, range_hi), батч для учёта.
  void (*range_fn)(void *ctx, uint32_t idx) = nullptr;
  void *range_ctx = nullptr;
  uint32_t range_lo = 0;
  uint32_t range_hi = 0;
  RangeBatch *batch = nullptr;
  uint64_t enqueue_ns = 0; // возраст для диагностики in-flight
};

// Диапазонный батч Jobs_ParallelFor: стартовый grain — по числу сущностей,
// далее split пополам при краже (см. HostJobSystem::RunRange). Каждый индекс
// зачитывается ровно один раз: исполнением либо сбросом при отмене.
struct RangeBatch {
  void (*fn)(void *ctx, uint32_t idx) = nullptr;
  void *ctx = nullptr;
  uint32_t count = 0;
  uint32_t grain = 1;
  // Пол stealing-сплита из min_batch-подсказки плагина (п.5): вор не делит
  // интервал мельче min_batch. Стартовую нарезку не грубит — крупные батчи
  // всё равно раздаются многим ворам, мельче hint не дробимся.
  uint32_t min_batch = 0;
  uint64_t owner_token = 0;
  std::atomic<uint32_t> done{0};
  std::mutex mtx;
  std::condition_variable done_cv;
  bool finished = false; // под mtx
  void CreditDone(uint32_t n) {
    const uint32_t prev = done.fetch_add(n, std::memory_order_acq_rel);
    if (prev + n >= count) {
      std::lock_guard<std::mutex> lock(mtx);
      if (!finished) {
        finished = true;
        done_cv.notify_all();
      }
    }
  }
};

// Bounded Chase-Lev deque (single owner, multi thieves), без роста:
// PushBottom/PopBottom — владелец (LIFO), Steal — воры (FIFO, CAS по top).
// Переполнение PushBottom возвращает false — вызывающий маршрутизирует узел
// в injector. Пустой PopBottom/Steal — nullptr (гонка CAS тоже nullptr).
// Слоты buf_ — atomic (relaxed): владелец пишет слот конкурентно с чтением
// воров; упорядоченность даёт пара top_/bottom_ (классика Chase-Lev).
class ChaseLevDeque {
  static constexpr int64_t kCap = 2048;
  static constexpr int64_t kMask = kCap - 1;
  std::array<std::atomic<JobNode *>, 2048> buf_{};
  alignas(64) std::atomic<int64_t> top_{0};
  alignas(64) std::atomic<int64_t> bottom_{0};

public:
  bool PushBottom(JobNode *n) {
    const int64_t b = bottom_.load(std::memory_order_relaxed);
    const int64_t t = top_.load(std::memory_order_acquire);
    if (b - t >= kCap)
      return false;
    buf_[static_cast<size_t>(b & kMask)].store(n, std::memory_order_relaxed);
    bottom_.store(b + 1, std::memory_order_release);
    return true;
  }
  JobNode *PopBottom() {
    int64_t b = bottom_.load(std::memory_order_relaxed) - 1;
    bottom_.store(b, std::memory_order_seq_cst);
    const int64_t t = top_.load(std::memory_order_seq_cst);
    if (t <= b) {
      JobNode *n = buf_[static_cast<size_t>(b & kMask)].load(std::memory_order_relaxed);
      if (t == b) {
        int64_t expect = t;
        if (!top_.compare_exchange_strong(expect, t + 1,
                                          std::memory_order_seq_cst,
                                          std::memory_order_relaxed)) {
          n = nullptr;
        }
        bottom_.store(t + 1, std::memory_order_relaxed);
      }
      return n;
    }
    bottom_.store(t, std::memory_order_relaxed);
    return nullptr;
  }
  JobNode *Steal() {
    int64_t t = top_.load(std::memory_order_acquire);
    const int64_t b = bottom_.load(std::memory_order_acquire);
    if (t >= b)
      return nullptr;
    JobNode *n = buf_[static_cast<size_t>(t & kMask)].load(std::memory_order_relaxed);
    if (!top_.compare_exchange_strong(t, t + 1, std::memory_order_seq_cst,
                                      std::memory_order_relaxed)) {
      return nullptr;
    }
    return n;
  }
  // Диагностический gauge (может врать под гонкой; точен в покое).
  int64_t SizeApprox() const {
    const int64_t d = bottom_.load(std::memory_order_relaxed) -
                      top_.load(std::memory_order_relaxed);
    return d > 0 ? d : 0;
  }
  // Подсчёт чужих узлов для диагностики (указатели валидны всегда: узлы из
  // пула хоста, освобождение — только возврат в freelist, не free).
  size_t CountOwned(uint64_t owner) const {
    const int64_t t = top_.load(std::memory_order_acquire);
    const int64_t b = bottom_.load(std::memory_order_acquire);
    size_t n = 0;
    for (int64_t i = t; i < b; ++i) {
      JobNode *node =
          buf_[static_cast<size_t>(i & kMask)].load(std::memory_order_relaxed);
      if (node && node->owner_token == owner)
        ++n;
    }
    return n;
  }
  // Подсчёт scope-узлов для покоя ScopeExit. Вызывается под mtx_ дренировщика:
  // повторное использование узла (FreeNode/Evict*) требует mtx_, поэтому поля
  // узла стабильны во время сканирования; снятый, но ещё не завершённый узел
  // даёт консервативный «не покой» и сходится по завершении.
  size_t CountScope(uint64_t scope) const {
    if (scope == 0)
      return 0;
    const int64_t t = top_.load(std::memory_order_acquire);
    const int64_t b = bottom_.load(std::memory_order_acquire);
    size_t n = 0;
    for (int64_t i = t; i < b; ++i) {
      JobNode *node =
          buf_[static_cast<size_t>(i & kMask)].load(std::memory_order_relaxed);
      if (node && node->scope_id == scope)
        ++n;
    }
    return n;
  }
};

// Запись ожидания Jobs_Spawn/Jobs_Join2 (host heap, не квота плагина).
// Несоединённые записи подбирает ScopeExit/CancelByOwner/Shutdown.
struct JobWait {
  std::atomic<bool> done{false};
  std::mutex mtx;
  std::condition_variable cv;
  uint64_t owner_token = 0;
  uint64_t scope_id = 0;
  void MarkDone() {
    if (!done.exchange(true, std::memory_order_acq_rel)) {
      std::lock_guard<std::mutex> lock(mtx);
      cv.notify_all();
    }
  }
};

// Structured scope модуля (Jobs_ScopeEnter/Exit): stop_requested — мягкий
// (кооперативный, виден в Jobs_YieldNow), счётчик active — жёсткий учёт.
struct JobScope {
  uint64_t id = 0;
  uint64_t owner_token = 0;
  std::atomic<uint32_t> stop_requested{0};
  std::atomic<uint32_t> active{0};
};

struct SnapEntry {
  uint32_t tick = 0;
  uint32_t refs = 0; // интерфейс §6.7-М2; наполнение данными — задача [5/8]
};

struct MainTickJobItem {
  uint64_t seq = 0;
  uint64_t owner_token = 0;
  void (*fn)(void *ctx) = nullptr;
  void *ctx = nullptr;
};

struct ActiveJobExec {
  std::thread::id tid{};
  uint64_t owner_token = 0;
  uint64_t scope_id = 0;
  // True для ParallelFor-срезов и помощи Join2 (owner может быть 0).
  bool parallel_slice = false;
  uint8_t lane = 1;
  void (*fn)(void *ctx) = nullptr;
  uint64_t enqueue_ns = 0;
  // Точный ключ Single-узла (уникален на пул); 0 — нет узла (main-tick,
  // ParallelFor-срезы вызывающего, Range-срезы). Снятие по wait_id вместо
  // кортежа, а без узла — по расширенному кортежу (tid, fn, enqueue_ns,
  // owner, scope, lane, slice): два одинаковых Single на одном потоке
  // (вложенный Join2-helping) в пределах одного тика SteadyNs больше не
  // снимают чужую запись; классы записей без узла (main-tick/helper/Range)
  // и чужие owner/scope больше не пересекаются. Ключ диагностический:
  // остаточное окно — один поток и один тик SteadyNs.
  uint64_t wait_id = 0;
};

// moved verbatim: schema_bridge.cpp:1471-1477
struct SimStateHeader {
  dota::Handle center;
  float radius;
  float elapsed;
  float accumulated_dmg;
  uint32_t unit_count;
};

// moved verbatim: schema_bridge.cpp:1479-1483
template <typename T> struct CNetworkUtlVectorRaw {
  int32_t size;
  uint32_t pad;
  T *data;
};

// moved verbatim: schema_bridge.cpp:3130-3155
constexpr size_t kFeedCap = 32;

template <typename T, size_t Cap = kFeedCap> struct FeedRing {
  std::array<T, Cap> items{};
  // Parallel to items[]: monotonic push sequence per slot. Powers
  // CopySince (cursor subscriptions): slot order stays oldest-first after
  // the shift in Push, so seqs[] is non-decreasing over [0, count).
  std::array<uint64_t, Cap> seqs{};
  size_t count = 0;
  uint64_t next_seq = 1;

  void Push(const T &value) {
    const uint64_t seq = next_seq++;
    if (count < Cap) {
      items[count] = value;
      seqs[count] = seq;
      ++count;
      return;
    }
    for (size_t i = 1; i < Cap; ++i) {
      items[i - 1] = items[i];
      seqs[i - 1] = seqs[i];
    }
    items[Cap - 1] = value;
    seqs[Cap - 1] = seq;
  }

  size_t Copy(T *out, size_t max_count) const {
    if (!out || max_count == 0 || count == 0)
      return 0;
    size_t n = count < max_count ? count : max_count;
    size_t begin = count - n;
    for (size_t i = 0; i < n; ++i)
      out[i] = items[begin + i];
    return n;
  }

  // Copies events newer than *cursor oldest-first (up to max_count) and
  // advances *cursor to the newest copied sequence. Each cursor is
  // per-subscriber state, so several subscribers drain independently.
  // Events evicted before the call are skipped, never repeated: the cursor
  // only moves forward. Returns the number of entries written.
  size_t CopySince(T *out, size_t max_count, uint64_t *cursor) const {
    if (!out || max_count == 0 || cursor == nullptr || count == 0)
      return 0;
    size_t n = 0;
    size_t last = 0;
    for (size_t i = 0; i < count && n < max_count; ++i) {
      if (seqs[i] <= *cursor)
        continue;
      out[n++] = items[i];
      last = i;
    }
    if (n > 0)
      *cursor = seqs[last];
    return n;
  }
};

// moved verbatim: schema_bridge.cpp:3289-3297
struct PanelNode {
  uint64_t id = 0;
  uint64_t parent = 0;
  dota::Hash32 name = 0;
  bool visible = true;
  dota::Rect rect{};
  std::string text;
  std::vector<uint64_t> kids;
};

// moved verbatim: schema_bridge.cpp:1592-1645
#pragma pack(push, 1)
struct SchemaClassFieldDataAbi {
  const char *name;
  const void *schema_type;
  int32_t offset;
  int16_t metadata_size;
  int16_t pad;
  const void *metadata;
};

struct SchemaBaseClassInfoDataAbi {
  int32_t offset;
  uint32_t pad;
  const void *base_class_info;
};

struct SchemaClassInfoLegacyAbi {
  const void *self;
  const char *name;
  const char *module;
  int32_t size_of;
  int16_t field_count;
  int16_t static_field_count;
  int16_t static_metadata_count;
  uint8_t align_of;
  int8_t base_class_count;
  uint32_t pad24;
  const SchemaClassFieldDataAbi *fields;
  const void *static_fields;
  const SchemaBaseClassInfoDataAbi *base_classes;
};

struct SchemaClassInfoCurrentAbi {
  const void *self;
  const char *name;
  const char *module;
  const char *alt_name;
  int32_t size_of;
  int16_t field_count;
  int16_t static_metadata_count;
  uint8_t align_of;
  int8_t base_class_count;
  int16_t multi_inherit_depth;
  int16_t single_inherit_depth;
  uint16_t pad2e;
  const SchemaClassFieldDataAbi *fields;
  const SchemaBaseClassInfoDataAbi *base_classes;
};

struct SchemaTypeHeaderAbi {
  const void *vtable;
  const char *name;
};
#pragma pack(pop)

// moved verbatim: schema_bridge.cpp:1647-1663
struct DynamicFieldMeta {
  int32_t offset = 0;
  int32_t size = 0;
  std::string type_name;
  bool is_pointer = false;
  std::string pointee_class;
};

struct DynamicClassMeta {
  const void *class_info = nullptr;
  std::string name;
  std::string module_name;
  dota::Hash32 name_hash = 0;
  int32_t size_of = 0;
  std::unordered_set<dota::Hash32> ancestor_hashes;
  std::unordered_map<dota::Hash32, DynamicFieldMeta> fields;
};

// moved verbatim: schema_bridge.cpp:847
inline constexpr size_t kWorkerScratchCap = 262144;

// ---- Shared globals (defined once in schema_bridge.cpp) ----
extern EventBus g_EventBus;
extern ModuleManager g_ModuleManager;
extern SchemaBridge g_SchemaBridge;
extern RuntimeState g_Runtime;
extern std::mutex g_StringMtx;
extern std::deque<std::string> g_InternedStrings;
extern std::unordered_map<std::string, std::string_view> g_InternLookup;
extern std::mutex g_ServiceMtx;
extern std::unordered_map<dota::Hash64, const void *> g_Services;
extern std::mutex g_MenuMtx;
extern uint64_t g_NextMenuId;
extern std::unordered_map<uint64_t, MenuWidgetState> g_MenuWidgets;
extern std::unordered_map<dota::Hash64, uint64_t> g_MenuPathIndex;
extern std::unordered_map<uint64_t, std::string> g_MenuSearch;
extern std::array<dota::Color, 8> g_Theme;
extern std::unordered_map<std::string, ConfigProfileSnapshot> g_ConfigProfiles;
extern RenderTelemetryState g_RenderTelemetry;
extern std::mutex g_HotStateMtx;
extern std::unordered_map<dota::Hash64, HotStateEntry> g_HotState;
extern OmniRuntimeState g_Omni;
extern IndustrialState g_Ind;
extern std::atomic<bool> g_InDllDetach;
extern std::atomic<bool> g_HostProcessTerminating;
extern thread_local uint8_t *tl_WorkerScratchPtr;
extern thread_local size_t tl_WorkerOffset;
extern thread_local bool tl_InWorkerThread;
extern thread_local uint64_t tl_CurrentOwner;
// SAM-57: индекс воркера пула (-1 вне пула) и исполняемый узел (YieldNow).
extern thread_local int tl_WorkerIndex;
extern thread_local JobNode *tl_CurrentNode;
extern HostJobSystem g_JobSystem;
extern std::mutex g_DynSchemaMtx;
extern std::unordered_map<const void *, DynamicClassMeta> g_DynClassCache;
extern std::unordered_map<dota::Hash64, const void *> g_DynClassByModNameHash;
extern const dota::IOrderService g_DefaultOrderService;
extern const dota::ITinkerBrainService g_DefaultTinkerService;
extern std::mutex g_FeedMtx;
extern FeedRing<dota::ChatLineEvent> g_FeedChat;
extern FeedRing<dota::OverheadEvent> g_FeedOverhead;
extern FeedRing<dota::TextInputEvent> g_FeedText;
extern FeedRing<dota::GameEventAbi> g_FeedGame;
extern FeedRing<dota::GameEventExAbi, dota::kGameEventExRingCap> g_FeedGameEx;
extern FeedRing<dota::GestureEvent> g_FeedGesture;
extern FeedRing<dota::Handle> g_FeedSpawned;
extern FeedRing<dota::Handle> g_FeedDying;
extern std::mutex g_PanelMtx;
extern std::unordered_map<uint64_t, PanelNode> g_Panels;
extern std::unordered_map<dota::Hash32, uint64_t> g_PanelByName;
extern uint64_t g_NextPanel;
extern bool g_HudSeeded;

// ---- Shared functions (defined once across the split TUs) ----
uintptr_t GetClientBase() noexcept;                 // L466
uintptr_t GetEngineBase() noexcept;                 // L474
std::string_view InternString(std::string_view sv); // L492
void ClearAllHotState();                            // L647
float PointToSegmentDist2D(dota::Vec3 p, dota::Vec3 a, dota::Vec3 b,
                           dota::Vec3 *out_closest = nullptr) noexcept; // L708
bool PointInPoly2D(dota::Vec3 pt,
                   const std::vector<dota::Vec3> &poly) noexcept; // L726
float ObstaclePenaltyAt(dota::Vec3 pt) noexcept;                  // L744
void PruneExpiredObstaclesLocked() noexcept;                      // L765
void InvokeJobVoidInner(void (*fn)(void *), void *ctx) noexcept;  // L860
void InvokeJobVoidSEH(void (*fn)(void *), void *ctx) noexcept;    // L867
void InvokeJobParItemSEH(void (*fn)(void *, uint32_t), void *ctx,
                         uint32_t idx) noexcept; // L875
void InvokeJobParItemInner(void (*fn)(void *, uint32_t), void *ctx,
                           uint32_t idx) noexcept;                    // L880
void EnsureClockInitLocked() noexcept;                                // L1409
void RecordInternalLocked(const dota::FlightRecordEntry &e) noexcept; // L1420
void RebuildSoACacheLocked();                                         // L1429
bool SafeCopyBytesSEH(uintptr_t src_addr, void *dst,
                      size_t size) noexcept; // L1488
bool SafeWriteBytesSEH(uintptr_t dst_addr, const void *src,
                       size_t size) noexcept; // L1499
bool SafeCopyCStringSEH(const char *ptr, char *out_buf,
                        size_t cap) noexcept;                       // L1511
const void *GetEntityClassInfoSEH(const void *entity_ptr) noexcept; // L1530
bool GetSchemaTypeSizesSEH(const void *schema_type_ptr,
                           int32_t *out_size) noexcept; // L1544
bool ReadVecHeaderSEH(uintptr_t vec_addr, int32_t *out_size,
                      uintptr_t *out_data) noexcept;                    // L1563
bool IsValidReadablePtrSEH(uintptr_t ptr) noexcept;                     // L1582
const char *ModuleNameFromHash(dota::Hash32 mod_hash) noexcept;         // L1669
void ParseSchemaTypeNames(const char *raw_type, DynamicFieldMeta &out); // L1691
bool ReadClassHeaderSEH(
    const void *ci, char *out_name, size_t name_cap, char *out_mod,
    size_t mod_cap, int32_t *out_size_of, int16_t *out_field_cnt,
    const SchemaClassFieldDataAbi **out_fields, int8_t *out_base_cnt,
    const SchemaBaseClassInfoDataAbi **out_bases) noexcept; // L1707
const DynamicClassMeta *EnsureDynamicClassMetaLocked(const void *ci,
                                                     int depth = 0); // L1747
const DynamicClassMeta *LookupDynamicClassByModAndHashLocked(
    dota::Hash32 mod_hash, dota::Hash32 class_hash,
    const char *opt_class_name = nullptr); // L1841
int32_t GetSchemaClassSize(const char *mod_name,
                           const char *class_name); // L1864
bool MockClassIsA(std::string_view cls,
                  dota::Hash32 target_hash) noexcept; // L1873
dota::Hash32
InferObjectiveHashFromUnitName(std::string_view unit_name,
                               std::string_view class_name) noexcept; // L1932
const char *DefaultClassNameForKind(dota::EntityKind kind) noexcept;  // L1972
int32_t LookupCanonicalItemCost(dota::Hash32 id_hash) noexcept;       // L1997
bool TryReadMockSyntheticField(uint64_t target_raw, dota::Hash32 field_hash,
                               void *out_bytes, size_t expected_size);  // L2001
const char *SafeReadCStringPtr(void *p) noexcept;                       // L2097
bool LooksLikeIdentifierString(const char *s, size_t max_len) noexcept; // L2107
void WarnEntityPatternsUnresolvedOnce() noexcept;                       // L2130
std::string ReadEntityDesignerNameLive(const void *ent_ptr, uint32_t stride,
                                       uint32_t handle_disp) noexcept; // L2139
bool ReadRawEHandleFromEntity(const void *ent_ptr,
                              uint32_t *out_ehandle) noexcept;       // L2215
void *ResolveEntityByIndexRaw(uint32_t index) noexcept;              // L2237
void *ResolveEntityFromHandleRaw(dota::Handle h) noexcept;           // L2274
dota::Handle HandleFromRawPtrInternal(const void *raw_ptr) noexcept; // L2290
bool ReadEmbeddedNetworkVarVectorSEH(uintptr_t blob_addr, uintptr_t client_base,
                                     int32_t *out_size,
                                     uintptr_t *out_data) noexcept; // L2303
void FillHeroInfoFromRawSEH(sdk::C_DOTA_BaseNPC *npc, dota::Handle h,
                            dota::EntityKind kind, dota::HeroInfo &out,
                            char *out_unit_name, size_t unit_name_cap,
                            int32_t *out_player_id,
                            int32_t *out_facet_id) noexcept; // L2333
void FillActionInfoFromRawSEH(sdk::C_DOTABaseAbility *ab, dota::Handle act_h,
                              dota::Handle owner_h, const dota::HeroInfo &owner,
                              uint8_t slot, float game_time, bool is_item,
                              dota::ActionInfo &out, int32_t *out_charges,
                              int32_t *out_cost) noexcept; // L2413
bool ExtractModifierListSEH(sdk::C_DOTA_BaseNPC *npc, dota::Handle owner_h,
                            void **out_buffs, size_t max_buffs,
                            size_t *out_count) noexcept; // L2462
bool ReadBuffDetailsSEH(void *buff_ptr, char *out_name, size_t name_cap,
                        int32_t *out_serial, float *out_duration,
                        float *out_die_time, int32_t *out_stacks,
                        dota::Handle *out_caster, dota::Handle *out_ability,
                        dota::Handle *out_parent,
                        int32_t *out_team) noexcept; // L2521
dota::Handle AllocLiveBuffHandleLocked(dota::Handle parent, int32_t serial,
                                       dota::Hash32 name_hash); // L2559
CachedUnitBundle *GetOrBuildUnitBundle(dota::Handle h);         // L2574
dota::Handle AllocateMockHandle() noexcept;                     // L2765
void SyncRuntimeFromMockLocked();                               // L2781
// M3 read-poll hardening: stamp generations + last-seen for the live
// projectile stores, expire entries past TTL, recycle-bump reused
// handle_ids, and truncate stores to ProjectileTrackState::kStoreCap.
// Caller must hold g_Runtime.mtx. Defined in schema_bridge_probe.cpp.
void NoteProjectilesSeenLocked(float now_game_time); // M3 poll guard
void DefaultOrderCastNoTarget(dota::Handle issuer, dota::Handle action,
                              int32_t priority); // L2987
void DefaultOrderCastTarget(dota::Handle issuer, dota::Handle action,
                            dota::Handle target, int32_t priority); // L2996
void DefaultOrderCastPosition(dota::Handle issuer, dota::Handle action,
                              dota::Vec3 pos, int32_t priority); // L3006
void DefaultOrderAttack(dota::Handle issuer, dota::Handle target,
                        int32_t priority); // L3016
void DefaultOrderMoveTo(dota::Handle issuer, dota::Vec3 pos,
                        int32_t priority);           // L3025
float TB_EnemyRiskAt(dota::Vec3, float);             // L3041
float TB_EnemyTowerRisk(dota::Vec3);                 // L3042
bool TB_TowerSafe(dota::Vec3);                       // L3043
bool TB_LaneUnsafe(dota::Vec3, bool, float);         // L3044
bool TB_ChannelThreatNear(dota::Vec3, dota::Vec3 *); // L3045
bool TB_FindBestKeenLanding(dota::Vec3 stand, bool, dota::Vec3 *out_l,
                            float *out_r); // L3046
bool TB_FindTreeHideSpot(dota::Vec3 hero_pos, float blink_max,
                         dota::Vec3 *out_spot);             // L3054
dota::Vec3 TB_SnapWalkable(dota::Vec3 desired, dota::Vec3); // L3060
dota::Vec3 TB_FriendlyFountainPos();                        // L3061
dota::Vec3 TB_ProtectedWaitSpot(dota::Vec3 stand);          // L3065
bool TB_EvaluateScheduleAndRoute(float, float, float, bool, bool, bool, bool,
                                 dota::FarmSpot *, dota::FSMState *out_s,
                                 dota::GameTime *); // L3066
bool TB_UpdateLiveWaveSpot(dota::FarmSpot &, int32_t *out_c,
                           bool *out_nc); // L3073
float TB_ReadLiveCampEhp(const dota::FarmSpot &, bool *out_occ,
                         bool *out_vis);                               // L3080
dota::Handle TB_FindAncientLaserTarget(const dota::FarmSpot &, float); // L3087
dota::Handle TB_FindCampAggroTarget(const dota::FarmSpot &);           // L3090
bool TB_DispatchSaveOnModifier(dota::Handle, dota::Handle,
                               dota::Handle); // L3091
bool InvokeSubscriberSEH(dota::EventCallback cb, void *ctx, const void *payload,
                         size_t sz, dota::Enum::Flow *out,
                         DWORD *out_exc) noexcept;           // L3114
void FillFixed(char *dst, size_t cap, std::string_view src); // L3167
void FeedReset();                                            // L3178
void FeedPushChat(dota::Hash32 channel, dota::Handle sender,
                  std::string_view text); // L3190
void FeedPushOverhead(dota::Handle unit, dota::Hash32 alert,
                      int32_t value);               // L3203
void FeedPushText(uint32_t codepoint, uint16_t vk); // L3212
void FeedPushGame(dota::Hash32 name, dota::Handle entity, int32_t n,
                  float f);                                            // L3221
void FeedPushGameEx(const dota::GameEventExAbi &in);                   // L3230
void FeedPushGesture(dota::Handle unit, int32_t activity, float rate); // L3264
void FeedNoteSpawn(dota::Handle unit);                                 // L3273
void FeedNoteDying(dota::Handle unit);                                 // L3281
uint64_t PanelEnsure(dota::Hash32 name, uint64_t parent);              // L3305
void PanelSeedHud();                                                   // L3323
bool ReadGameRulesStateLiveSEH(void *gr_ptr, dota::Enum::GameState *out_state,
                               bool *out_day, bool *out_ns_night,
                               float *out_tod, float *out_start_time,
                               float *out_pregame_start, float *out_glyph_cds,
                               float *out_scan_cds, int32_t *out_scan_charges,
                               size_t team_cap) noexcept; // L3432
void ReadRuneLiveSEH(void *raw, dota::Handle h,
                     dota::RuneInfoAbi &out) noexcept; // L3483
void ReadPhysicalItemLiveSEH(void *raw, dota::Handle h,
                             dota::PhysicalItemInfoAbi &out) noexcept; // L3498
void ReadTempTreeLiveSEH(void *raw, dota::Handle h,
                         dota::TreeInfoAbi &out) noexcept; // L3513
void ReadWardLiveSEH(void *raw, dota::Handle h, bool is_sentry, float game_time,
                     dota::WardInfoAbi &out) noexcept; // L3532
void *ReadGameRulesFromProxySEH(void *raw) noexcept;   // L3559
void ReadLocalControllerInfoSEH(void *raw, bool *out_is_local, int32_t *out_pid,
                                int32_t *out_tickbase,
                                dota::Handle *out_hero) noexcept; // L3569
void ReadThinkerInfoSEH(void *raw, dota::Handle h,
                        dota::ThinkerInfoAbi *out) noexcept; // L3591
float ReadSimTimeSEH(void *raw) noexcept;                    // L3608
void ReadHeroControllableSEH(void *raw, uint64_t *out_mask,
                             bool *out_is_clone) noexcept; // L3618
uint64_t ReadNpcControllableMaskSEH(void *raw) noexcept;   // L3632
const EconSchemaLayout &EnsureEconSchemaLayout();          // L3717
bool ReadI32At(uintptr_t base, int32_t off, int32_t *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept;         // L3784
bool ReadI32At(uintptr_t base, int32_t off, int32_t *out) noexcept; // L3800
bool ReadF32At(uintptr_t base, int32_t off, float *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept; // L3804
bool ReadU64At(uintptr_t base, int32_t off, uint64_t *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept; // L3819
bool ReadPlayerTeamDataElemSEH(
    uintptr_t elem, int32_t pid, float game_time, const EconSchemaLayout &L,
    dota::PlayerEconomyAbi *out,
    dota::EconomyDiagnosticsAbi *diag) noexcept; // L3840
bool ReadDataTeamPlayerElemSEH(
    uintptr_t elem, const EconSchemaLayout &L, uint64_t *out_steamid,
    dota::PlayerEconomyAbi *out,
    dota::EconomyDiagnosticsAbi *diag) noexcept; // L3899
void ReadTeamStatsFromRawSEH(
    void *raw, dota::Handle h, const EconSchemaLayout &L,
    dota::TeamStatsAbi *out,
    dota::EconomyDiagnosticsAbi *diag) noexcept; // L3953
void ReadPlayerControllerIdentitySEH(
    void *raw, int32_t pid, dota::PlayerInfoAbi *out) noexcept; // L4052
bool ReadPlayerDataIdentitySEH(uintptr_t elem, int32_t pid,
                               dota::PlayerInfoAbi *out) noexcept; // L4080
void MergePlayerIdentityLocked(
    int32_t pid, const dota::PlayerInfoAbi &incoming) noexcept;        // L4112
void RecordCensusClassLocked(dota::Hash32 class_hash, dota::Handle h); // L4145
void ScanLiveEntityChunksLocked(uintptr_t client_base);                // L4176
void UpdateFoWAwarenessLocked();                                       // L4603
float ComputeMonitorIncomingLocked(dota::Handle target, float now);    // L4675
EventBus &GetEventBus();                                               // L5508
ModuleManager &GetModuleManager();                                     // L5509
SchemaBridge &GetSchemaBridge();                                       // L5510
void *QuotaAllocForEnv(CoffEnvironment *env, size_t size,
                       size_t align) noexcept; // L5518
void QuotaFreeForEnv(CoffEnvironment *env_hint, void *ptr, size_t size,
                     size_t /*align*/) noexcept;         // L5559
size_t QuotaAllocSize(const void *ptr) noexcept;         // L5593
void SweepQuotaForModule(CoffEnvironment *env) noexcept; // L5603
void CancelJobsByOwner(uint64_t owner_token) noexcept;   // L5629
void ClearMenuWidgetsForModule(
    uint64_t module_id, const std::vector<uint64_t> &ids) noexcept; // L5636
void UninterceptNetForModule(
    const std::vector<uint64_t> &ids) noexcept; // L5677

// HostJobSystem with its inline methods (moved verbatim).
// Method bodies see the externs/declarations above.
// moved verbatim: schema_bridge.cpp:924-1405
class HostJobSystem {
  // SAM-57: work-stealing пул (§6.1): 4–10 воркеров (игровой поток вне пула),
  // у каждого Chase-Lev deque (owner LIFO / steal FIFO), глобальный MPMC
  // injector с тремя полосами, парковка на condvar без спина и thundering
  // herd (notify_one при инъекции, notify_all при fork).
  static constexpr uint32_t kMinWorkers = 4;
  static constexpr uint32_t kMaxWorkers = 10;
  static constexpr int kStealTries = 4;
  static constexpr uint64_t kScopeDrainTimeoutNs = 10'000'000'000ULL;
  // Таймаут owner-дренирования (§6.4 Р7): тот же бюджет, что у scope —
  // зависший owner без scope не блокирует reload/unload навсегда.
  static constexpr uint64_t kOwnerDrainTimeoutNs = 10'000'000'000ULL;
  static constexpr uint64_t kDrainDiagThresholdNs = 500'000'000ULL;
  // Потолок waits_: сверх него SubmitDesc подбирает завершённые (done) записи,
  // оставленные fire-and-forget без Join2. In-flight записи не трогаем.
  static constexpr size_t kMaxWaits = 4096;

  mutable std::mutex mtx_;
  std::condition_variable work_cv_;
  std::condition_variable cancel_cv_;
  std::vector<std::thread> workers_;
  std::vector<std::unique_ptr<ChaseLevDeque>> deques_;
  // MPMC injector: индекс = dota::Lane (0=Critical, 1=Default, 2=Background).
  std::array<std::deque<JobNode *>, 3> injector_;
  uint32_t parked_ = 0; // под mtx_: сколько воркеров спит на work_cv_
  std::deque<MainTickJobItem> main_tick_queue_;
  std::vector<ActiveJobExec> active_execs_;
  std::unordered_map<uint64_t, std::shared_ptr<JobWait>> waits_;
  std::unordered_map<uint64_t, JobScope> scopes_; // scope_id -> scope
  // owner -> стек scope (вершина — текущий; задачи владельца приписываются ей)
  std::unordered_map<uint64_t, std::vector<uint64_t>> owner_scopes_;
  std::unordered_map<uint64_t, SnapEntry> snaps_;
  std::unordered_map<uint64_t, bool> cancelled_owners_; // жёсткая отмена: drop
  // Scope на выходе (ScopeExit): queued-узлы scope в деках воркеров сбрасываются
  // при взятии (drop, как cancelled_owners_), injector-узлы выселяет EvictScope.
  std::unordered_set<uint64_t> exiting_scopes_;
  std::vector<JobNode *> node_free_; // пул узлов хоста (не квота плагина)
  std::unordered_set<RangeBatch *> live_batches_; // force-finish в Shutdown
  uint64_t next_main_seq_ = 1;
  uint64_t next_job_id_ = 1;
  uint64_t next_scope_id_ = 1;
  uint64_t next_snap_id_ = 1;
  // 0 = default; иначе SetWorkerCount (4–10) или SetWorkerCountForTest (1–10).
  uint32_t configured_workers_ = 0;
  std::atomic<uint32_t> pool_tick_{0};
  std::atomic<uint64_t> tick_start_ns_{0};
  std::atomic<uint64_t> tick_budget_ns_{33333333ULL};
  std::atomic<uint64_t> main_tick_drained_count_{0};
  // Latch of the thread that drives DrainMainTickJobs (the game/main
  // thread). Refreshed on every drain; also latched by the first thread
  // that starts the pool so Jobs_IsMainThread works before the first tick.
  std::thread::id main_tid_;
  bool main_tid_set_ = false;
  bool started_ = false;
  std::atomic<bool> stopping_{false};
  HMODULE self_module_ = nullptr;

  struct alignas(64) WorkerScratchBlock {
    std::array<uint8_t, kWorkerScratchCap> data{};
  };

  static uint64_t SteadyNs() noexcept {
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now().time_since_epoch())
            .count());
  }

  // SAM-57: default min(hw-1, 8), но не ниже 4 и не выше 10.
  static uint32_t DefaultWorkerCount() noexcept {
    const uint32_t hw = std::thread::hardware_concurrency();
    uint32_t base = hw == 0 ? 6u : (hw > 1u ? hw - 1u : 1u);
    if (base > 8u)
      base = 8u;
    return (std::clamp)(base, kMinWorkers, kMaxWorkers);
  }

  uint32_t TargetWorkerCountLocked() const noexcept {
    // 1 – kMaxWorkers: продовый SetWorkerCount пропускает только 4–10, а
    // тестовый крюк SetWorkerCountForTest — 1–10, поэтому configured 1–3
    // означает бенч-базлайн (§12) и обязан учитываться, а не подменяться
    // дефолтом. 0 = не настроено → DefaultWorkerCount().
    if (configured_workers_ >= 1 && configured_workers_ <= kMaxWorkers) {
      return configured_workers_;
    }
    return DefaultWorkerCount();
  }

  // Хост-конфигурация N до старта (4–10; дефолт DefaultWorkerCount 4–10).
  // Вне диапазона — false без эффекта. N=1 — только бенч-базлайн §12 через
  // тестовый крюк SetWorkerCountForTest; продовый хост на N<4 не
  // конфигурируется. После старта — false, без эффекта.
  bool SetWorkerCount(uint32_t n) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (started_)
      return false;
    if (n < kMinWorkers || n > kMaxWorkers)
      return false;
    configured_workers_ = n;
    return true;
  }

  // Тестовый крюк для бенч-базлайна N=1 (§12): 1–10, вне тестов не
  // использовать. После старта — false, без эффекта.
  bool SetWorkerCountForTest(uint32_t n) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (started_)
      return false;
    if (n < 1 || n > kMaxWorkers)
      return false;
    configured_workers_ = n;
    return true;
  }

  // Только под mtx_: НЕ вызывает CalibratePoolTsc (внутри ~50 мс сна —
  // держать её под локом пула нельзя). Каждый вызывающий обязан вызвать
  // CalibratePoolTsc() / EnsurePoolTraceCalibrated() ДО взятия mtx_.
  // Поведение пула не меняется.
  void EnsureStartedLocked() {
    if (!main_tid_set_) {
      main_tid_ = std::this_thread::get_id();
      main_tid_set_ = true;
    }
    if (started_ || stopping_.load(std::memory_order_acquire) ||
        g_InDllDetach.load(std::memory_order_acquire)) {
      return;
    }
    HMODULE mod = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                           reinterpret_cast<LPCWSTR>(&GetSchemaBridge), &mod)) {
      self_module_ = mod;
    }
    const uint32_t n = TargetWorkerCountLocked();
    started_ = true;
    workers_.reserve(n);
    deques_.reserve(n);
    for (uint32_t i = 0; i < n; ++i) {
      deques_.emplace_back(new ChaseLevDeque());
      workers_.emplace_back([this, i]() { WorkerLoop(i); });
    }
  }

  JobNode *AllocNode() {
    std::lock_guard<std::mutex> lock(mtx_);
    if (!node_free_.empty()) {
      JobNode *n = node_free_.back();
      node_free_.pop_back();
      return n;
    }
    return new (std::nothrow) JobNode();
  }

  // Сброс узла — строго под mtx_: CountOwned/CountScope дренировщика читают
  // owner_token/scope_id узлов в деках под тем же mtx_; сброс до лока —
  // формальная гонка (скан мог увидеть полуобнулённый узел). Повторное
  // использование узла из freelist тоже требует mtx_ (AllocNode), поэтому
  // инвариант «поля узла стабильны вне mtx_» держится.
  void FreeNode(JobNode *n) {
    if (!n)
      return;
    std::lock_guard<std::mutex> lock(mtx_);
    *n = JobNode{};
    if (node_free_.size() < 4096) {
      node_free_.push_back(n);
    } else {
      delete n;
    }
  }

  // Без учёта (только Shutdown: батчи/ожидания мёртвых стеков трогать нельзя).
  void AbandonNode(JobNode *n) {
    if (!n)
      return;
    *n = JobNode{};
    node_free_.push_back(n);
  }

  void PushActiveExec(const ActiveJobExec &e) {
    std::lock_guard<std::mutex> lock(mtx_);
    active_execs_.push_back(e);
  }

  void EraseActiveExec(const ActiveJobExec &e) {
    std::lock_guard<std::mutex> lock(mtx_);
    for (size_t i = active_execs_.size(); i > 0; --i) {
      const ActiveJobExec &c = active_execs_[i - 1];
      const bool match =
          (e.wait_id != 0)
              ? (c.tid == e.tid && c.wait_id == e.wait_id)
              : (c.tid == e.tid && c.fn == e.fn &&
                 c.enqueue_ns == e.enqueue_ns &&
                 c.owner_token == e.owner_token &&
                 c.scope_id == e.scope_id && c.lane == e.lane &&
                 c.parallel_slice == e.parallel_slice);
      if (match) {
        active_execs_.erase(active_execs_.begin() +
                            static_cast<ptrdiff_t>(i - 1));
        cancel_cv_.notify_all();
        return;
      }
    }
  }

  // Вершина scope-стека владельца (под mtx_).
  uint64_t TopScopeLocked(uint64_t owner) const {
    if (owner == 0)
      return 0;
    auto it = owner_scopes_.find(owner);
    if (it == owner_scopes_.end() || it->second.empty())
      return 0;
    return it->second.back();
  }

  bool IsCancelledLocked(uint64_t owner) const {
    return owner != 0 && cancelled_owners_.find(owner) != cancelled_owners_.end();
  }

  bool IsScopeExitingLocked(uint64_t scope) const {
    return scope != 0 && exiting_scopes_.find(scope) != exiting_scopes_.end();
  }

  // Полосы: Critical(0) > Default(1) > Background(2). Background идёт только
  // при пустых остальных (проверяется порядком обхода).
  JobNode *InjectorPopLocked() {
    for (size_t lane = 0; lane < 3; ++lane) {
      auto &q = injector_[lane];
      if (!q.empty()) {
        JobNode *n = q.front();
        q.pop_front();
        return n;
      }
    }
    return nullptr;
  }

  JobNode *InjectorPop() {
    std::lock_guard<std::mutex> lock(mtx_);
    return InjectorPopLocked();
  }

  // Только Critical-полоса injector (§6.7-М4: Critical первый глобально).
  // Воркер/помощник опрашивают её до собственного deque, иначе Default-бэклог
  // воркера задерживает чужой Critical, а приоритет действует лишь внутри
  // injector. Пустой Critical — nullptr без побочных эффектов.
  JobNode *InjectorPopCritical() {
    std::lock_guard<std::mutex> lock(mtx_);
    auto &q = injector_[0];
    if (q.empty())
      return nullptr;
    JobNode *n = q.front();
    q.pop_front();
    return n;
  }

  // Random victim, до kStealTries попыток (steal FIFO — крадётся самая
  // крупная/старая задача). Возвращает nullptr при пустом пуле.
  JobNode *TrySteal(uint32_t self, std::mt19937 &rng) {
    const size_t n = deques_.size();
    if (n <= 1)
      return nullptr;
    std::uniform_int_distribution<size_t> pick(0, n - 1);
    for (int k = 0; k < kStealTries; ++k) {
      const size_t victim = pick(rng);
      if (victim == self)
        continue;
      if (JobNode *stolen = deques_[victim]->Steal()) {
        // Трейс steal (lock-free, поведение пула не меняет).
        RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Steal),
                        stolen->owner_token, stolen->wait_id,
                        static_cast<uint32_t>(self));
        return stolen;
      }
    }
    return nullptr;
  }

  // Подтверждает scope узла (под mtx_): счётчик active scope растёт, узел не
  // теряется для ScopeExit; scope закрытого/неизвестного scope сбрасывается в 0.
  void RetainScopeLocked(JobNode *n) {
    if (n->scope_id == 0)
      return;
    auto it = scopes_.find(n->scope_id);
    if (it != scopes_.end())
      it->second.active.fetch_add(1, std::memory_order_relaxed);
    else
      n->scope_id = 0;
  }

  // Приписывает узел вершине scope-стека владельца (под mtx_): счётчик active
  // scope растёт атомарно с постановкой, узел не теряется для ScopeExit.
  void AttachScopeLocked(JobNode *n) {
    n->scope_id = TopScopeLocked(n->owner_token);
    RetainScopeLocked(n);
  }

  // Маршрутизация узла: Default с воркера — в свой дек (LIFO-локальность),
  // Critical/Background и всё извне пула — в injector (точный порядок полос).
  // PushBottom потокобезопасен сам по себе; injector и побудка — под mtx_.
  // wake_all — каскад при fork (RunRange): работа сразу видна всем спящим.
  void RouteNode(JobNode *n, bool wake_all = false) {
    bool to_deque = false;
    if (n->lane == 1 && tl_WorkerIndex >= 0 &&
        static_cast<size_t>(tl_WorkerIndex) < deques_.size()) {
      to_deque = deques_[static_cast<size_t>(tl_WorkerIndex)]->PushBottom(n);
    }
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (!to_deque)
        injector_[n->lane > 2 ? 1 : n->lane].push_back(n);
      // Work-announcement: без thundering herd, кроме каскада при fork.
      if (parked_ > 0) {
        if (wake_all)
          work_cv_.notify_all();
        else
          work_cv_.notify_one();
      }
    }
    // Трейс submit (lock-free, поведение пула не меняет).
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Submit),
                    n->owner_token, n->wait_id,
                    static_cast<uint32_t>(tl_WorkerIndex));
  }

  // Scope приписывается по вершине стека владельца на момент submit'а.
  void SubmitNode(JobNode *n) {
    {
      std::lock_guard<std::mutex> lock(mtx_);
      AttachScopeLocked(n);
    }
    RouteNode(n);
  }

  // Учёт завершения Single-узла: ожидание Join2 + счётчик scope + будильники.
  // Вызывается под mtx_.
  void CompleteSingleLocked(JobNode *n) {
    if (n->wait_id != 0) {
      auto it = waits_.find(n->wait_id);
      if (it != waits_.end())
        it->second->MarkDone();
    }
    if (n->scope_id != 0) {
      auto it = scopes_.find(n->scope_id);
      if (it != scopes_.end())
        it->second.active.fetch_sub(1, std::memory_order_acq_rel);
    }
    cancel_cv_.notify_all();
  }

  // Сброс узла (жёсткая отмена владельца): выполнение пропускается, учёт
  // (JoinWait/batch/scope) проводится как за выполненный.
  void DropNode(JobNode *n) {
    if (!n)
      return;
    if (n->kind == JobNode::Kind::Range && n->batch) {
      const uint32_t len =
          n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
      n->batch->CreditDone(len);
    }
    {
      std::lock_guard<std::mutex> lock(mtx_);
      CompleteSingleLocked(n);
    }
    FreeNode(n);
  }

  // Исполнение диапазона с adaptive splitting: большой интервал делится
  // пополам (остаток — в свой дек / injector), выполняется своя половина.
  void RunRange(JobNode *n) {
    RangeBatch *batch = n->batch;
    if (!batch) {
      std::lock_guard<std::mutex> lock(mtx_);
      CompleteSingleLocked(n);
      return;
    }
    uint32_t lo = n->range_lo;
    uint32_t hi = n->range_hi;
    uint32_t split_min = batch->grain * 4u + 1u;
    if (batch->min_batch > split_min)
      split_min = batch->min_batch;
    while (hi - lo > split_min) {
      const uint32_t mid = lo + (hi - lo) / 2u;
      JobNode *rest = AllocNode();
      if (!rest)
        break;
      *rest = JobNode{};
      rest->kind = JobNode::Kind::Range;
      rest->range_fn = n->range_fn;
      rest->range_ctx = n->range_ctx;
      rest->range_lo = mid;
      rest->range_hi = hi;
      rest->batch = batch;
      rest->owner_token = n->owner_token;
      rest->scope_id = n->scope_id;
      rest->lane = n->lane;
      rest->deadline_tick = n->deadline_tick;
      rest->enqueue_ns = n->enqueue_ns;
      {
        std::lock_guard<std::mutex> lock(mtx_);
        RetainScopeLocked(rest); // остаток наследует scope делимого интервала
      }
      RouteNode(rest, true); // каскад при fork: работа сразу видна всем спящим
      hi = mid;
    }
    for (uint32_t i = lo; i < hi; ++i) {
      InvokeJobParItemSEH(n->range_fn, n->range_ctx, i);
      tl_WorkerOffset = 0;
    }
    batch->CreditDone(hi - lo);
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (n->scope_id != 0) {
        auto it = scopes_.find(n->scope_id);
        if (it != scopes_.end())
          it->second.active.fetch_sub(1, std::memory_order_acq_rel);
      }
      cancel_cv_.notify_all();
    }
  }

  void RunNode(JobNode *n) {
    if (!n)
      return;
    bool hard_cancelled = false;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      hard_cancelled = IsCancelledLocked(n->owner_token) ||
                       IsScopeExitingLocked(n->scope_id);
      // Мягкий stop scope (как в Jobs_YieldNow): задача с поднятым флагом до
      // старта не исполняется — сбрасывается с точным учётом, а не
      // выполняется полностью.
      if (!hard_cancelled && n->scope_id != 0) {
        auto it = scopes_.find(n->scope_id);
        if (it != scopes_.end() &&
            it->second.stop_requested.load(std::memory_order_acquire) != 0)
          hard_cancelled = true;
      }
    }
    // Кооперативные границы (зеркало Jobs_YieldNow): stop уже поднят или
    // дедлайн прошёл до старта — не исполняем.
    if (!hard_cancelled && n->stop_flag && *n->stop_flag != 0)
      hard_cancelled = true;
    if (!hard_cancelled && n->deadline_tick != 0 &&
        pool_tick_.load(std::memory_order_acquire) > n->deadline_tick)
      hard_cancelled = true;
    if (hard_cancelled) {
      DropNode(n);
      return;
    }
    ActiveJobExec exec{};
    exec.tid = std::this_thread::get_id();
    exec.owner_token = n->owner_token;
    exec.scope_id = n->scope_id;
    exec.parallel_slice = (n->kind == JobNode::Kind::Range);
    exec.lane = n->lane;
    exec.fn = (n->kind == JobNode::Kind::Range) ? nullptr : n->fn;
    exec.enqueue_ns = n->enqueue_ns;
    exec.wait_id = n->wait_id; // точный ключ снятия (Range: 0 → кортеж)
    PushActiveExec(exec);

    // Трейс start: номер процессора (нужен задаче топологии), CPU
    // запрашивается только при включённом трейсе. Поведение не меняем.
    RecordPoolTraceStart(n->owner_token, n->wait_id);
    JobNode *prev_node = tl_CurrentNode;
    const uint64_t prev_owner = tl_CurrentOwner;
    tl_CurrentNode = n;
    tl_CurrentOwner = n->owner_token;
    tl_WorkerOffset = 0;
    if (n->kind == JobNode::Kind::Single) {
      if (n->fn) {
        void *arg = (n->inline_size != 0) ? static_cast<void *>(n->inline_state)
                                         : n->ctx;
        InvokeJobVoidSEH(n->fn, arg);
      }
      tl_WorkerOffset = 0;
      {
        std::lock_guard<std::mutex> lock(mtx_);
        CompleteSingleLocked(n);
      }
    } else {
      RunRange(n);
    }
    // Трейс end (lock-free, поведение пула не меняет).
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::End), n->owner_token,
                    n->wait_id, static_cast<uint32_t>(tl_WorkerIndex));
    tl_CurrentNode = prev_node;
    tl_CurrentOwner = prev_owner;
    EraseActiveExec(exec);
    FreeNode(n);
  }

  void WorkerLoop(uint32_t self) {
    // Кольцо трейса — на входе воркера: первая запись (2 МБ + регистрация
    // под RingsMutex) уходит с горячего пути, дальше Record локов не берёт.
    if (PoolTraceEnabled())
      (void)ThisThreadPoolTraceRing();
    auto scratch = std::make_unique<WorkerScratchBlock>();
    tl_WorkerScratchPtr = scratch->data.data();
    tl_WorkerOffset = 0;
    tl_InWorkerThread = true;
    tl_WorkerIndex = static_cast<int>(self);
    std::mt19937 rng(self * 2654435761u + 0x9E3779B9u);

    for (;;) {
      // §6.7-М4: Critical глобально первый — даже перед собственным Default.
      if (JobNode *n = InjectorPopCritical()) {
        RunNode(n);
        continue;
      }
      if (JobNode *n = deques_[self]->PopBottom()) { // owner LIFO
        RunNode(n);
        continue;
      }
      if (JobNode *n = TrySteal(self, rng)) { // воры FIFO
        RunNode(n);
        continue;
      }
      if (JobNode *n = InjectorPop()) { // внешний мир, порядок полос
        RunNode(n);
        continue;
      }
      // Парковка: финальный свип уже сделан выше (pop/steal/injector), ждём
      // work-announcement без спина. Предикат перепроверяет дек и injector
      // под mtx_, поэтому потерянных побудок нет.
      {
        std::unique_lock<std::mutex> lock(mtx_);
        if (stopping_.load(std::memory_order_acquire))
          break;
        if (!injector_[0].empty() || !injector_[1].empty() ||
            !injector_[2].empty() || deques_[self]->SizeApprox() > 0)
          continue;
        ++parked_;
        // Холодный путь парковки (пул простаивает): сама запись локов не
        // берёт (кольцо зарегистрировано на входе воркера), поведение не меняем.
        RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Park), 0, 0,
                        static_cast<uint32_t>(self));
        work_cv_.wait(lock, [this, self]() {
          return stopping_.load(std::memory_order_acquire) ||
                 !injector_[0].empty() || !injector_[1].empty() ||
                 !injector_[2].empty() || deques_[self]->SizeApprox() > 0;
        });
        if (!stopping_.load(std::memory_order_acquire))
          RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Wake), 0, 0,
                          static_cast<uint32_t>(self));
        --parked_;
      }
    }

    tl_WorkerScratchPtr = nullptr;
    tl_WorkerOffset = 0;
    tl_InWorkerThread = false;
    tl_WorkerIndex = -1;
  }

public:
  ~HostJobSystem() {
    Shutdown(g_InDllDetach.load(std::memory_order_acquire),
             g_HostProcessTerminating.load(std::memory_order_acquire));
  }

  // min_batch (п.5, Jobs_ParallelForEx): пол разреза при stealing-сплите —
  // вор не делит интервал мельче min_batch. 0 = эвристика хоста (как раньше,
  // путь Jobs_ParallelFor без изменений).
  void ParallelFor(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
                   void *ctx, uint32_t min_batch = 0) {
    if (!fn || count == 0)
      return;
    if (tl_InWorkerThread || count == 1 ||
        g_InDllDetach.load(std::memory_order_acquire)) {
      for (uint32_t i = 0; i < count; ++i) {
        InvokeJobParItemSEH(fn, ctx, i);
        if (tl_InWorkerThread)
          tl_WorkerOffset = 0;
      }
      return;
    }

    RangeBatch batch{};
    batch.fn = fn;
    batch.ctx = ctx;
    batch.count = count;
    // Attribute slices to the owner on whose behalf this call runs:
    // a Single/main-tick job sets tl_CurrentOwner around its body, so
    // plugin ParallelFor calls from inside a job are attributable.
    // Direct calls from unowned threads stay 0 (unattributed).
    batch.owner_token = tl_CurrentOwner;
    // Калибровка tsc→нс — до лока (внутри ~50 мс сна на первом старте).
    CalibratePoolTsc();
    {
      std::lock_guard<std::mutex> lock(mtx_);
      EnsureStartedLocked();
      const uint32_t n_workers = static_cast<uint32_t>(workers_.size());
      if (n_workers > 0 && !stopping_.load(std::memory_order_acquire)) {
        // Стартовый grain по числу сущностей (§6.1): воры делят дальше сами.
        batch.grain = (std::max)(1u, count / ((n_workers + 1u) * 4u));
        batch.min_batch = min_batch;
      }
      live_batches_.insert(&batch);
    }
    // Начальная нарезка крупными чанками в injector (Default); воры и
    // помогающий вызывающий делят их пополам при краже/взятии.
    const uint32_t chunk = batch.grain * 4u + 1u;
    for (uint32_t lo = 0; lo < count; lo += chunk) {
      JobNode *n = AllocNode();
      if (!n) {
        // Пул узлов исчерпан (практически недостижимо): остаток — инлайн,
        // учёт — напрямую, без потери индексов.
        for (uint32_t i = lo; i < count; ++i)
          InvokeJobParItemSEH(fn, ctx, i);
        batch.CreditDone(count - lo);
        break;
      }
      *n = JobNode{};
      n->kind = JobNode::Kind::Range;
      n->range_fn = fn;
      n->range_ctx = ctx;
      n->range_lo = lo;
      n->range_hi = (std::min)(count, lo + chunk);
      n->batch = &batch;
      n->owner_token = batch.owner_token;
      n->lane = 1;
      n->enqueue_ns = SteadyNs();
      SubmitNode(n);
    }
    {
      std::lock_guard<std::mutex> lock(mtx_);
      work_cv_.notify_all(); // каскад при fork
    }

    // Помогающий вызывающий: исполняет чужую работу вместо ожидания, как в
    // rayon join. Регистрируемся в active, чтобы CancelByOwner видел и нас
    // (иначе срез вызывающего невидим для дренирования при unload).
    ActiveJobExec help_exec{};
    help_exec.tid = std::this_thread::get_id();
    help_exec.owner_token = batch.owner_token;
    help_exec.parallel_slice = true;
    help_exec.lane = 1;
    help_exec.fn = nullptr;
    help_exec.enqueue_ns = SteadyNs();
    PushActiveExec(help_exec);
    for (;;) {
      bool finished = false;
      {
        std::lock_guard<std::mutex> lock(batch.mtx);
        finished = batch.finished;
      }
      if (finished)
        break;
      if (JobNode *n = HelpOnce()) {
        RunNode(n);
        continue;
      }
      std::unique_lock<std::mutex> lock(batch.mtx);
      batch.done_cv.wait_for(lock, std::chrono::milliseconds(1),
                             [&batch]() { return batch.finished; });
    }
    {
      std::lock_guard<std::mutex> lock(mtx_);
      live_batches_.erase(&batch);
    }
    EraseActiveExec(help_exec);
  }

  // Старый путь Jobs_EnqueueAsync поверх Spawn: полоса Default, без inline-state.
  void EnqueueAsync(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
    if (!fn || g_InDllDetach.load(std::memory_order_acquire))
      return;
    // Decide under the lock, invoke outside it: running plugin code while
    // holding mtx_ would serialize the pool and risk lock-order inversion
    // with jobs that re-enter the job system.
    bool pool_empty = false;
    // Путь каждой задачи: только дешёвая проверка (калибровка уже была).
    EnsurePoolTraceCalibrated();
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (stopping_.load(std::memory_order_acquire))
        return;
      EnsureStartedLocked();
      pool_empty = workers_.empty();
    }
    JobNode *n = pool_empty ? nullptr : AllocNode();
    if (!n) {
      // Пул не стартовал (detach/shutdown): инлайн, как раньше.
      JobNode *prev_node = tl_CurrentNode;
      tl_CurrentNode = nullptr;
      tl_CurrentOwner = owner_token;
      InvokeJobVoidSEH(fn, ctx);
      tl_CurrentOwner = 0;
      tl_CurrentNode = prev_node;
      return;
    }
    *n = JobNode{};
    n->fn = fn;
    n->ctx = ctx;
    n->owner_token = owner_token;
    n->lane = 1;
    n->enqueue_ns = SteadyNs();
    SubmitNode(n);
  }

  void EnqueueMainTick(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
    if (!fn || g_InDllDetach.load(std::memory_order_acquire))
      return;
    std::lock_guard<std::mutex> lock(mtx_);
    if (stopping_.load(std::memory_order_acquire))
      return;
    MainTickJobItem item{};
    item.seq = next_main_seq_++;
    item.owner_token = owner_token;
    item.fn = fn;
    item.ctx = ctx;
    main_tick_queue_.push_back(item);
  }

  // Общий цикл выселения из injector (под mtx_): предикат выбирает узлы
  // (owner vs scope). Учёт — как за выполненные (batch/scope/wait), сброс —
  // вручную в freelist (FreeNode лочит mtx_, мы уже под ним).
  // Background-полоса первая (первая жертва отмены, §6.7-М4), затем остальные.
  template <typename Pred> size_t EvictIfLocked(Pred &&match) {
    size_t erased = 0;
    for (size_t lane = 2; lane < 3; --lane) {
      auto &q = injector_[lane];
      for (auto it = q.begin(); it != q.end();) {
        if (match(*it)) {
          JobNode *n = *it;
          it = q.erase(it);
          if (n->kind == JobNode::Kind::Range && n->batch) {
            const uint32_t len =
                n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
            n->batch->CreditDone(len);
          }
          CompleteSingleLocked(n);
          *n = JobNode{};
          node_free_.push_back(n);
          ++erased;
        } else {
          ++it;
        }
      }
      if (lane == 0)
        break;
    }
    return erased;
  }

  // Evicts queued work owned by owner_token. Erasing a queued
  // ParallelSlice also retires its pending-worker slot so the owning
  // ParallelFor's done_cv accounting stays exact. Returns evicted count.
  size_t EvictOwnedLocked(uint64_t owner_token) {
    size_t erased = EvictIfLocked([owner_token](const JobNode *n) {
      return n->owner_token == owner_token;
    });
    auto mt_new_end =
        std::remove_if(main_tick_queue_.begin(), main_tick_queue_.end(),
                       [owner_token](const MainTickJobItem &j) {
                         return j.owner_token == owner_token;
                       });
    erased +=
        static_cast<size_t>(std::distance(mt_new_end, main_tick_queue_.end()));
    main_tick_queue_.erase(mt_new_end, main_tick_queue_.end());
    return erased;
  }

  // True, пока у owner_token есть активная работа, видимая не только потоку
  // self_tid: активные Singles владельца + активные срезы, приписанные
  // владельцу, + неприписанные (owner 0) срезы. Неприписанные — стековый
  // синхронный ParallelFor, обязанный завершиться до unload: ждём
  // консервативно (наследие прежней семантики).
  bool HasOwnedActiveLocked(uint64_t owner_token,
                            const std::thread::id &self_tid) const {
    for (const auto &act : active_execs_) {
      if (act.tid == self_tid)
        continue;
      if (!act.parallel_slice) {
        if (act.owner_token == owner_token)
          return true;
      } else if (act.owner_token == owner_token || act.owner_token == 0) {
        return true;
      }
    }
    return false;
  }

  bool HasOwnedInjectorLocked(uint64_t owner_token) const {
    for (const auto &q : injector_) {
      for (const JobNode *n : q) {
        if (n && n->owner_token == owner_token)
          return true;
      }
    }
    return false;
  }

  bool HasOwnedScopeActiveLocked(uint64_t scope_id,
                                 const std::thread::id &self_tid) const {
    if (scope_id == 0)
      return false;
    for (const auto &act : active_execs_) {
      if (act.tid == self_tid)
        continue;
      if (act.scope_id == scope_id)
        return true;
    }
    return false;
  }

  // Жёсткий учёт scope: active растёт в RetainScopeLocked (submit/сплит) и
  // падает в CompleteSingleLocked (finish/drop/evict) — всё под mtx_, поэтому
  // active==0 означает «нет неудавленных узлов scope» даже между приписыванием
  // scope и постановкой в очередь (это окно сканы очередей не видят).
  // Собственные active_execs_ вызывающего вычитаются: дренировщик внутри
  // своей же задачи сходится, как HasOwned*Locked (исключают self_tid), —
  // иначе ScopeExit из собственной задачи всегда уходил бы в карантин.
  bool ScopeQuietLocked(uint64_t scope_id,
                        const std::thread::id &self_tid) const {
    if (scope_id == 0)
      return true;
    uint32_t self_n = 0;
    for (const auto &act : active_execs_) {
      if (act.tid == self_tid && act.scope_id == scope_id)
        ++self_n;
    }
    auto it = scopes_.find(scope_id);
    const uint32_t active =
        (it != scopes_.end())
            ? it->second.active.load(std::memory_order_acquire)
            : 0;
    return active <= self_n &&
           !HasOwnedScopeActiveLocked(scope_id, self_tid) &&
           !HasOwnedScopeQueuedLocked(scope_id);
  }

  // Покой scope: injector + деки воркеров. Деки сканируются под mtx_
  // дренировщика (повторное использование узла требует mtx_), снятый, но ещё
  // не завершённый узел даёт консервативный «не покой».
  bool HasOwnedScopeQueuedLocked(uint64_t scope_id) const {
    if (scope_id == 0)
      return false;
    for (const auto &q : injector_) {
      for (const JobNode *n : q) {
        if (n && n->scope_id == scope_id)
          return true;
      }
    }
    for (const auto &dq : deques_) {
      if (dq && dq->CountScope(scope_id) != 0)
        return true;
    }
    return false;
  }

  // Покой owner в деках: узлы владельца, поданные с воркера (Default),
  // лежат в ChaseLevDeque, а не в injector.
  bool HasOwnedDequeLocked(uint64_t owner_token) const {
    if (owner_token == 0)
      return false;
    for (const auto &dq : deques_) {
      if (dq && dq->CountOwned(owner_token) != 0)
        return true;
    }
    return false;
  }

  // Диагностика in-flight (§6.4 Р7): при зависшем дренировании хост называет
  // scope и задачи, которые не остановились, — вместо немого «reload иногда
  // просто не работает». Строка в дебаг-канал + запись FlightRecorder.
  // Вызывается под mtx_.
  void LogInflightLocked(uint64_t owner_token, uint64_t scope_id) {
    char msg[256]{};
    std::snprintf(msg, sizeof(msg),
                  "[Fentanyl] Jobs drain stuck: owner=0x%llX scope=0x%llX "
                  "workers=%zu parked=%u\n",
                  static_cast<unsigned long long>(owner_token),
                  static_cast<unsigned long long>(scope_id), workers_.size(),
                  parked_);
    OutputDebugStringA(msg);
    size_t shown = 0;
    for (const auto &act : active_execs_) {
      if (shown >= 16)
        break;
      if ((owner_token != 0 && act.owner_token != owner_token) ||
          (scope_id != 0 && act.scope_id != scope_id))
        continue;
      char line[256]{};
      std::snprintf(
          line, sizeof(line),
          "[Fentanyl]   active fn=%p owner=0x%llX scope=0x%llX lane=%u "
          "slice=%d age_ns=%llu\n",
          act.fn, static_cast<unsigned long long>(act.owner_token),
          static_cast<unsigned long long>(act.scope_id), act.lane,
          act.parallel_slice ? 1 : 0,
          static_cast<unsigned long long>(SteadyNs() - act.enqueue_ns));
      OutputDebugStringA(line);
      ++shown;
    }
    for (const auto &dq : deques_) {
      const int64_t approx = dq->SizeApprox();
      if (approx == 0)
        continue;
      char line[160]{};
      std::snprintf(line, sizeof(line),
                    "[Fentanyl]   deque approx=%lld queued (owner=0x%llX: %zu)\n",
                    static_cast<long long>(approx),
                    static_cast<unsigned long long>(owner_token),
                    owner_token != 0 ? dq->CountOwned(owner_token)
                                     : static_cast<size_t>(0));
      OutputDebugStringA(line);
    }
    dota::FlightRecordEntry rec{};
    rec.tick = pool_tick_.load(std::memory_order_relaxed);
    rec.game_time = 0.0f;
    rec.category = 2; // Preempt: owner-scoped drain on the unload path
    rec.tag_hash = static_cast<uint32_t>(owner_token ^ (owner_token >> 32) ^
                                         scope_id ^ (scope_id >> 32));
    RecordInternalLocked(rec);
  }

  // Выселяет только узлы scope из injector (ScopeExit не трогает чужую работу
  // владельца). Узлы scope в деках воркеров сбрасываются при взятии через
  // exiting_scopes_-флаг (RunNode -> DropNode), как cancelled_owners_ для owner.
  void EvictScopeLocked(uint64_t scope_id) {
    (void)EvictIfLocked(
        [scope_id](const JobNode *n) { return n->scope_id == scope_id; });
  }

  // Общий дренирующий цикл: выселение + ожидание active + двойная проверка
  // покоя (закрывает enqueue-after-cancel гонку, как раньше). timeout_ns=0 —
  // бесконечно. Узлы в деках сбрасываются воркерами при взятии
  // (cancelled_owners_/exiting_scopes_-флаги), каждое завершение будит
  // cancel_cv_, цикл сходится.
  // Возвращает true, если покой наступил до таймаута. scope_only=true —
  // режим ScopeExit: чужую работу владельца не трогаем.
  bool DrainOwner(uint64_t owner_token, uint64_t scope_id, uint64_t timeout_ns,
                  bool scope_only = false) {
    const auto self_tid = std::this_thread::get_id();
    const uint64_t t0 = SteadyNs();
    uint32_t quiet_passes = 0;
    for (;;) {
      {
        std::unique_lock<std::mutex> lock(mtx_);
        if (scope_only)
          EvictScopeLocked(scope_id);
        else
          EvictOwnedLocked(owner_token);
        const bool owner_quiet =
            scope_only || (!HasOwnedActiveLocked(owner_token, self_tid) &&
                           !HasOwnedInjectorLocked(owner_token) &&
                           !HasOwnedDequeLocked(owner_token));
        const bool done =
            owner_quiet && ScopeQuietLocked(scope_id, self_tid);
        if (done) {
          if (++quiet_passes >= 2)
            return true;
        } else {
          quiet_passes = 0;
        }
        if (timeout_ns != 0 && SteadyNs() - t0 > timeout_ns)
          return false;
        cancel_cv_.wait_for(lock, std::chrono::milliseconds(5), [&]() {
          const bool q =
              scope_only || (!HasOwnedActiveLocked(owner_token, self_tid) &&
                             !HasOwnedInjectorLocked(owner_token) &&
                             !HasOwnedDequeLocked(owner_token));
          return g_HostProcessTerminating.load(std::memory_order_acquire) ||
                 (q && ScopeQuietLocked(scope_id, self_tid));
        });
        if (g_HostProcessTerminating.load(std::memory_order_acquire))
          return true;
      }
    }
  }

  // true = owner дренирован, учёт зачищен, unload разрешён. false =
  // карантин: таймаут вышел, а задачи с ctx в памяти плагина ещё живы —
  // stop уже запрошен, флаги/скоупы/ожидания оставлены как есть, память
  // плагина освобождать и выгружать модуль нельзя (добьёт повторный
  // CancelByOwner после завершения задач). Диагностика in-flight — при
  // таймауте (§6.4 Р7), а не только после успешного дренирования.
  bool CancelByOwner(uint64_t owner_token) {
    // Reload = request_stop по owner-scope → дренирование → unload (§6.4 Р7).
    // Run-to-completion для активной работы; queued-работа сбрасывается с
    // точным учётом.
    const uint64_t t0 = SteadyNs();
    {
      std::lock_guard<std::mutex> lock(mtx_);
      auto it = owner_scopes_.find(owner_token);
      if (it != owner_scopes_.end()) {
        for (uint64_t scope : it->second) {
          auto s = scopes_.find(scope);
          if (s != scopes_.end())
            s->second.stop_requested.store(1, std::memory_order_release);
        }
      }
      cancelled_owners_[owner_token] = true;
      if (parked_ > 0)
        work_cv_.notify_all();
    }
    // Дренирование с таймаутом (§6.4 Р7): зависший owner без scope больше
    // не блокирует reload/unload навсегда и молча.
    const bool ok = DrainOwner(owner_token, 0, kOwnerDrainTimeoutNs, false);
    if (g_HostProcessTerminating.load(std::memory_order_acquire))
      return true;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (!ok) {
        LogInflightLocked(owner_token, 0);
        cancel_cv_.notify_all();
        return false; // карантин: cancelled_owners_/скоупы живы, unload запрещён
      }
      for (auto it = waits_.begin(); it != waits_.end();) {
        if (it->second->owner_token == owner_token)
          it = waits_.erase(it);
        else
          ++it;
      }
      auto os = owner_scopes_.find(owner_token);
      if (os != owner_scopes_.end()) {
        for (uint64_t scope : os->second) {
          scopes_.erase(scope);
          exiting_scopes_.erase(scope);
        }
        owner_scopes_.erase(os);
      }
      cancelled_owners_.erase(owner_token);
      if (SteadyNs() - t0 > kDrainDiagThresholdNs)
        LogInflightLocked(owner_token, 0);
      return true;
    }
  }

  bool IsMainThread() {
    std::lock_guard<std::mutex> lock(mtx_);
    return main_tid_set_ && std::this_thread::get_id() == main_tid_;
  }

  void DrainMainTickJobs() {
    uint64_t limit_seq = 0;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      // The drain always runs on the game/main thread: refresh the latch
      // so Jobs_IsMainThread stays correct across host restarts.
      main_tid_ = std::this_thread::get_id();
      main_tid_set_ = true;
      if (main_tick_queue_.empty())
        return;
      limit_seq = next_main_seq_;
    }
    for (;;) {
      MainTickJobItem job{};
      ActiveJobExec exec{};
      {
        std::lock_guard<std::mutex> lock(mtx_);
        if (main_tick_queue_.empty() ||
            main_tick_queue_.front().seq >= limit_seq) {
          break;
        }
        job = main_tick_queue_.front();
        main_tick_queue_.pop_front();
        exec.tid = std::this_thread::get_id();
        exec.owner_token = job.owner_token;
        exec.parallel_slice = false;
        exec.lane = 1;
        exec.fn = job.fn;
        exec.enqueue_ns = SteadyNs();
        active_execs_.push_back(exec);
      }

      // Main-tick задачи — не узлы пула: YieldNow внутри них — false.
      JobNode *prev_node = tl_CurrentNode;
      tl_CurrentNode = nullptr;
      if (job.fn) {
        tl_CurrentOwner = job.owner_token;
        InvokeJobVoidSEH(job.fn, job.ctx);
        tl_CurrentOwner = 0;
      }
      tl_CurrentNode = prev_node;
      main_tick_drained_count_.fetch_add(1, std::memory_order_relaxed);
      EraseActiveExec(exec);
    }
    // Трейс tick_end (только когда очередь была непуста; поведение не меняем).
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::TickEnd), 0, limit_seq,
                    static_cast<uint32_t>(tl_WorkerIndex));
  }

  void Shutdown(bool from_dll_detach, bool process_terminating) {
    if (process_terminating) {
      stopping_.store(true, std::memory_order_release);
      for (auto &t : workers_) {
        if (t.joinable())
          t.detach();
      }
      workers_.clear();
      return;
    }

    HMODULE mod_to_free = nullptr;
    std::vector<std::thread> to_join;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      stopping_.store(true, std::memory_order_release);
      // Teardown-путь: стековые RangeBatch живых вызывающих здесь НЕ трогаем.
      // CreditDone до join воркеров — UAF: вызывающий ParallelFor вернулся бы
      // и разрушил стековый батч, пока воркеры ещё исполняют разрезы на нём.
      // Донесение учёта — только после join (ниже), когда ни один поток
      // срезы больше не исполняет.
      // Ожидающие Join2 отпускаем: записи — host heap (не стеки), пометка
      // выполненными безопасна в любой момент teardown.
      for (auto &kv : waits_)
        kv.second->MarkDone();
      to_join = std::move(workers_);
      workers_.clear();
      // Деки не трогаем: воркеры (включая detached) могут дочитывать их при
      // выходе; деки живут до деструктора HostJobSystem.
      started_ = false;
      mod_to_free = self_module_;
      self_module_ = nullptr;
    }

    work_cv_.notify_all();
    cancel_cv_.notify_all();

    if (!from_dll_detach) {
      for (auto &t : to_join) {
        if (t.joinable())
          t.join();
      }
      // Воркеры остановлены (join выше): ни один поток срезы больше не
      // исполняет, поэтому остатки Range донести до живых стековых батчей
      // безопасно, а Single-записи бросаем без учёта, как раньше (батчей и
      // ожиданий мёртвых стеков больше нет: join дождался всех исполнителей).
      // Деки пересоздаём при следующем EnsureStartedLocked: join гарантирует,
      // что воркеры их больше не читают (detach-путь выше деки сохраняет).
      {
        std::lock_guard<std::mutex> lock(mtx_);
        for (auto &dq : deques_) {
          while (JobNode *n = dq->PopBottom()) {
            if (n->kind == JobNode::Kind::Range && n->batch) {
              const uint32_t len =
                  n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
              n->batch->CreditDone(len);
            }
            AbandonNode(n);
          }
        }
        deques_.clear();
        for (auto &q : injector_) {
          for (JobNode *n : q) {
            if (n->kind == JobNode::Kind::Range && n->batch) {
              const uint32_t len =
                  n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
              n->batch->CreditDone(len);
            }
            AbandonNode(n);
          }
          q.clear();
        }
        // Живые вызывающие ParallelFor ждут на done_cv своих стековых батчей:
        // все индексы либо исполнены, либо донесены выше — отпускаем явно.
        // Воркеров уже нет, batch* касается только сам вызывающий.
        for (RangeBatch *batch : live_batches_) {
          if (!batch)
            continue;
          std::lock_guard<std::mutex> block(batch->mtx);
          batch->finished = true;
          batch->done_cv.notify_all();
        }
        live_batches_.clear();
        main_tick_queue_.clear();
        waits_.clear();
        scopes_.clear();
        owner_scopes_.clear();
        snaps_.clear();
        cancelled_owners_.clear();
        exiting_scopes_.clear();
        active_execs_.clear();
      }
      if (mod_to_free) {
        FreeLibrary(mod_to_free);
      }
      stopping_.store(false, std::memory_order_release);
    } else {
      for (auto &t : to_join) {
        if (t.joinable())
          t.detach();
      }
    }
  }

  // ---- SAM-57: Jobs ABI v2 (§6.1, §6.4, §6.7-М4) ----

  uint32_t WorkerCount() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return static_cast<uint32_t>(workers_.size());
  }

  void PoolInfo(dota::JobsPoolInfo *out) {
    if (!out)
      return;
    dota::JobsPoolInfo info{};
    // Калибровка tsc→нс — до лока (внутри ~50 мс сна на первом старте).
    CalibratePoolTsc();
    {
      std::lock_guard<std::mutex> lock(mtx_);
      EnsureStartedLocked();
      info.worker_count = static_cast<uint32_t>(workers_.size());
      info.queued_total = 0;
      for (const auto &q : injector_)
        info.queued_total += static_cast<uint32_t>(q.size());
      for (const auto &dq : deques_) {
        const int64_t approx = dq->SizeApprox();
        if (approx > 0)
          info.queued_total += static_cast<uint32_t>(approx);
      }
      info.active_total = static_cast<uint32_t>(active_execs_.size());
    }
    info.worker_index = (tl_WorkerIndex >= 0)
                            ? static_cast<uint32_t>(tl_WorkerIndex)
                            : dota::kNoWorker;
    info.is_worker_thread = (tl_WorkerIndex >= 0) ? 1 : 0;
    info.is_main_thread = IsMainThread() ? 1 : 0;
    *out = info;
  }

  void BeginTick(uint32_t tick, float frame_dt) {
    pool_tick_.store(tick, std::memory_order_release);
    tick_start_ns_.store(SteadyNs(), std::memory_order_release);
    uint64_t budget = 33333333ULL;
    if (frame_dt > 0.0f && frame_dt < 1.0f)
      budget = static_cast<uint64_t>(static_cast<double>(frame_dt) * 1e9);
    tick_budget_ns_.store(budget, std::memory_order_release);
    // Трейс tick_begin (поведение пула не меняет).
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::TickBegin), 0, tick,
                    static_cast<uint32_t>(tl_WorkerIndex));
  }

  uint64_t NowNs() noexcept { return SteadyNs(); }

  uint64_t TickRemainingNs() noexcept {
    const uint64_t start = tick_start_ns_.load(std::memory_order_acquire);
    if (start == 0)
      return tick_budget_ns_.load(std::memory_order_acquire);
    const uint64_t budget = tick_budget_ns_.load(std::memory_order_acquire);
    const uint64_t now = SteadyNs();
    if (now - start >= budget)
      return 0;
    return budget - (now - start);
  }

  uint64_t SnapshotAcquire(uint32_t tick) {
    std::lock_guard<std::mutex> lock(mtx_);
    const uint32_t t = tick != 0 ? tick : pool_tick_.load(std::memory_order_acquire);
    if (next_snap_id_ == 0)
      next_snap_id_ = 1;
    const uint64_t id = next_snap_id_++;
    snaps_[id] = SnapEntry{t, 1};
    return id;
  }

  void SnapshotRelease(uint64_t snap_handle) {
    if (snap_handle == 0)
      return;
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = snaps_.find(snap_handle);
    if (it == snaps_.end())
      return;
    if (it->second.refs > 1) {
      --it->second.refs;
    } else {
      snaps_.erase(it);
    }
  }

  uint64_t ScopeEnter(uint64_t owner_token) {
    if (owner_token == 0 ||
        g_InDllDetach.load(std::memory_order_acquire))
      return 0;
    // Калибровка tsc→нс — до лока (внутри ~50 мс сна на первом старте).
    CalibratePoolTsc();
    std::lock_guard<std::mutex> lock(mtx_);
    if (stopping_.load(std::memory_order_acquire))
      return 0;
    EnsureStartedLocked();
    if (next_scope_id_ == 0)
      next_scope_id_ = 1;
    const uint64_t id = next_scope_id_++;
    // JobScope некопируем (атомики): запись конструируется на месте.
    JobScope &slot = scopes_[id];
    slot.id = id;
    slot.owner_token = owner_token;
    slot.stop_requested.store(0, std::memory_order_relaxed);
    slot.active.store(0, std::memory_order_relaxed);
    owner_scopes_[owner_token].push_back(id);
    return id;
  }

  // true = scope дренирован и закрыт. false = карантин: таймаут вышел, а
  // задачи с ctx в памяти плагина ещё живы — scope, счётчики и ожидания
  // оставлены как есть (stop уже запрошен), unload/reload обязан дождаться
  // CancelByOwner, освобождать память плагина и выгружать модуль нельзя.
  bool ScopeExit(uint64_t scope_id) {
    if (scope_id == 0)
      return true;
    uint64_t owner = 0;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      auto it = scopes_.find(scope_id);
      if (it == scopes_.end())
        return true; // идемпотентно: повторный выход или чужой scope
      owner = it->second.owner_token;
      it->second.stop_requested.store(1, std::memory_order_release);
      // Деки воркеров невидимы выселению: queued-узлы scope в них сбрасываются
      // при взятии (RunNode видит флаг), поэтому флаг ставим до дренирования.
      exiting_scopes_.insert(scope_id);
      if (parked_ > 0)
        work_cv_.notify_all();
    }
    // Дренирование с таймаутом (§6.4 Р7): ждём кооперативного завершения.
    // Карантин вместо освобождения: возврат при живых задачах — это UAF при
    // reload, поэтому неуспех не стирает scope, а запрещает unload.
    const bool ok = DrainOwner(owner, scope_id, kScopeDrainTimeoutNs, true);
    if (!ok) {
      std::lock_guard<std::mutex> lock(mtx_);
      LogInflightLocked(owner, scope_id);
      cancel_cv_.notify_all();
      return false; // карантин: флаг exiting_scopes_ остаётся, unload добьёт
    }
    {
      std::lock_guard<std::mutex> lock(mtx_);
      for (auto it = waits_.begin(); it != waits_.end();) {
        if (it->second->scope_id == scope_id)
          it = waits_.erase(it);
        else
          ++it;
      }
      exiting_scopes_.erase(scope_id);
      scopes_.erase(scope_id);
      auto os = owner_scopes_.find(owner);
      if (os != owner_scopes_.end()) {
        auto &stack = os->second;
        stack.erase(std::remove(stack.begin(), stack.end(), scope_id),
                    stack.end());
        if (stack.empty())
          owner_scopes_.erase(os);
      }
      cancel_cv_.notify_all();
    }
    return true;
  }

  std::shared_ptr<JobWait> FindWaitLocked(uint64_t id) {
    if (id == 0)
      return nullptr;
    auto it = waits_.find(id);
    return it != waits_.end() ? it->second : nullptr;
  }

  // Неблокирующая попытка взять чужую работу (для helping: Join2, YieldNow,
  // помогающий вызывающий ParallelFor). Critical первый глобально (§6.7-М4).
  JobNode *HelpOnce() {
    if (JobNode *n = InjectorPopCritical())
      return n;
    if (tl_WorkerIndex >= 0 &&
        static_cast<size_t>(tl_WorkerIndex) < deques_.size()) {
      if (JobNode *n = deques_[static_cast<size_t>(tl_WorkerIndex)]->PopBottom())
        return n;
      std::mt19937 rng(static_cast<uint32_t>(
          SteadyNs() + static_cast<uint64_t>(tl_WorkerIndex) * 0x9E3779B9ULL));
      if (JobNode *n =
              TrySteal(static_cast<uint32_t>(tl_WorkerIndex), rng))
        return n;
    } else if (!deques_.empty()) {
      std::mt19937 rng(static_cast<uint32_t>(
          SteadyNs() ^ (static_cast<uint64_t>(
                            std::hash<std::thread::id>{}(std::this_thread::get_id())) &
                        0xFFFFFFFFULL)));
      std::uniform_int_distribution<size_t> pick(0, deques_.size() - 1);
      for (int k = 0; k < kStealTries; ++k) {
        if (JobNode *n = deques_[pick(rng)]->Steal()) {
          // Трейс steal помогающего вызывающего (поведение пула не меняет).
          RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Steal),
                          n->owner_token, n->wait_id,
                          static_cast<uint32_t>(tl_WorkerIndex));
          return n;
        }
      }
    }
    return InjectorPop();
  }

  uint64_t SubmitDesc(const dota::JobsTaskDesc *desc, uint8_t lane) {
    if (!desc || !desc->fn || lane > 2 || desc->state_size > 64)
      return 0;
    if (g_InDllDetach.load(std::memory_order_acquire))
      return 0;
    // Путь каждой задачи: только дешёвая проверка (калибровка уже была).
    EnsurePoolTraceCalibrated();
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (stopping_.load(std::memory_order_acquire))
        return 0;
      EnsureStartedLocked();
      if (workers_.empty()) {
        // Пул недоступен: честный отказ (0 = не запущено), не тихий дроп
        // с handle, за которым ничего нет.
        return 0;
      }
    }
    JobNode *n = AllocNode();
    if (!n)
      return 0;
    *n = JobNode{};
    n->fn = desc->fn;
    if (desc->state_size != 0) {
      std::memcpy(n->inline_state, desc->state, desc->state_size);
      n->inline_size = desc->state_size;
      n->ctx = nullptr;
    } else {
      n->ctx = desc->ctx;
    }
    n->stop_flag = desc->stop_flag;
    n->owner_token = desc->owner_token;
    n->deadline_tick = desc->deadline_tick;
    n->lane = lane;
    n->enqueue_ns = SteadyNs();
    // Всё под одним локом: wait-запись, приписывание scope и постановка в
    // очередь атомарны относительно CancelByOwner/ScopeExit — handle не может
    // потерять свой узел между созданием и постановкой.
    uint64_t id = 0;
    bool to_deque = false;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (stopping_.load(std::memory_order_acquire)) {
        *n = JobNode{};
        if (node_free_.size() < 4096)
          node_free_.push_back(n);
        else
          delete n;
        return 0;
      }
      if (next_job_id_ == 0)
        next_job_id_ = 1;
      id = next_job_id_++;
      auto wait = std::make_shared<JobWait>();
      wait->owner_token = desc->owner_token;
      waits_[id] = wait;
      n->wait_id = id;
      AttachScopeLocked(n);
      if (n->scope_id != 0)
        wait->scope_id = n->scope_id;
      // Fire-and-forget без Join2 оставлял запись в waits_ до ScopeExit/
      // CancelByOwner — в долгой сессии таблица росла без bounds. Чистим
      // завершённые (done) при переполнении: in-flight не трогаем.
      if (waits_.size() > kMaxWaits) {
        for (auto it = waits_.begin(); it != waits_.end();) {
          if (it->second->done.load(std::memory_order_acquire))
            it = waits_.erase(it);
          else
            ++it;
        }
      }
      if (n->lane == 1 && tl_WorkerIndex >= 0 &&
          static_cast<size_t>(tl_WorkerIndex) < deques_.size()) {
        to_deque = deques_[static_cast<size_t>(tl_WorkerIndex)]->PushBottom(n);
      }
      if (!to_deque)
        injector_[n->lane > 2 ? 1 : n->lane].push_back(n);
      if (parked_ > 0)
        work_cv_.notify_one();
    }
    // Трейс submit (lock-free, поведение пула не меняет).
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Submit),
                    desc->owner_token, id,
                    static_cast<uint32_t>(tl_WorkerIndex));
    return id;
  }

  // Невалидная полоса — честный отказ (0), как LaneSubmit: тихого маппинга
  // в Default нет, SubmitDesc отклоняет lane>2.
  uint64_t Spawn(const dota::JobsTaskDesc *desc) {
    if (!desc || desc->lane > 2)
      return 0;
    return SubmitDesc(desc, desc->lane);
  }

  // Полоса — явный параметр (побеждает desc->lane); Spawn читает desc->lane.
  uint64_t LaneSubmit(uint8_t lane, const dota::JobsTaskDesc *desc) {
    if (lane > 2)
      return 0;
    return SubmitDesc(desc, lane);
  }

  // Rayon join: ожидающий воркер сам ворует и исполняет чужую работу, пока
  // пара не завершится; не-воркер ждёт блокирующе. 0 = пустой handle (no-op).
  void Join2(uint64_t a, uint64_t b) {
    std::shared_ptr<JobWait> wa;
    std::shared_ptr<JobWait> wb;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      wa = FindWaitLocked(a);
      wb = (b != a) ? FindWaitLocked(b) : wa;
    }
    if (!wa && !wb)
      return;
    if (tl_WorkerIndex >= 0) {
      for (;;) {
        const bool da = !wa || wa->done.load(std::memory_order_acquire);
        const bool db = !wb || wb->done.load(std::memory_order_acquire);
        if (da && db)
          break;
        if (JobNode *n = HelpOnce()) {
          RunNode(n);
          continue;
        }
        std::shared_ptr<JobWait> pend = !da ? wa : wb;
        if (pend) {
          std::unique_lock<std::mutex> lock(pend->mtx);
          pend->cv.wait_for(lock, std::chrono::milliseconds(1),
                            [&pend]() {
                              return pend->done.load(std::memory_order_acquire);
                            });
        }
      }
    } else {
      for (const auto &w : {wa, wb}) {
        if (!w)
          continue;
        std::unique_lock<std::mutex> lock(w->mtx);
        w->cv.wait(lock,
                   [&w]() { return w->done.load(std::memory_order_acquire); });
      }
    }
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (a != 0)
        waits_.erase(a);
      if (b != 0 && b != a)
        waits_.erase(b);
    }
  }

  // Кооперативная уступка внутри длинной задачи: исполняет один чужой узел
  // (если есть) и проверяет stop/дедлайн. Возвращает true, когда плагину пора
  // сворачиваться. Вне задачи пула — false.
  bool YieldNow() {
    JobNode *n = tl_CurrentNode;
    if (!n)
      return false;
    if (JobNode *other = HelpOnce())
      RunNode(other);
    if (n->stop_flag && *n->stop_flag != 0)
      return true;
    if (n->deadline_tick != 0 &&
        pool_tick_.load(std::memory_order_acquire) > n->deadline_tick)
      return true;
    if (n->scope_id != 0) {
      std::lock_guard<std::mutex> lock(mtx_);
      auto it = scopes_.find(n->scope_id);
      if (it != scopes_.end() &&
          it->second.stop_requested.load(std::memory_order_acquire) != 0)
        return true;
    }
    return false;
  }

  uint64_t MainTickDrainCount() const noexcept {
    return main_tick_drained_count_.load(std::memory_order_relaxed);
  }
};

} // namespace host

namespace host_impl {

extern std::wstring g_StorageRoot;

// Moved verbatim (was an anonymous-namespace inline in the
// combined TU; inline keeps a single program entity).

// Orders/menus/renders mutate retained host state owned by the main thread.
// A worker-thread call is a plugin bug: log on the debug channel + flight
// recorder and continue. Trapping would hang the pool; dropping the call
// would silently change plugin behavior, so the guard observes only.
inline void NoteWorkerThreadMutation(const char *op) noexcept {
  if (!host::tl_InWorkerThread)
    return;
  char msg[128]{};
  std::snprintf(msg, sizeof(msg),
                "[Fentanyl] %s from worker thread: mutation guard tripped\n",
                op ? op : "?");
  OutputDebugStringA(msg);
  dota::FlightRecordEntry rec{};
  rec.tick = host::g_Runtime.tick_count;
  rec.game_time = host::g_Runtime.game_time;
  rec.category = 3; // Anomaly
  rec.tag_hash = 0xBADC0DE1u;
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::RecordInternalLocked(rec);
}

// P0 live-write fail-closed accounting: every MANIPULATION stub that cannot
// touch the engine calls this instead of silently dropping. Increments the
// per-op g_Omni counter (host-internal, never ABI), emits OutputDebugStringA
// (throttled for per-tick callers) + a category-3 flight-recorder entry so a
// silent no-op is impossible. Callers must NOT hold g_Omni.mtx (it is taken
// here); g_Ind.mtx is taken for RecordInternalLocked. Reads tick/game_time
// under g_Runtime.mtx.
inline void NoteLiveDrop(uint64_t &counter, const char *op, uint32_t tag_hash,
                         dota::Handle actor = {},
                         dota::Vec3 pos = {}) noexcept {
  uint64_t n = 0;
  {
    std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
    n = ++counter;
  }
  uint32_t tick = 0;
  float gt = 0.0f;
  {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    tick = host::g_Runtime.tick_count;
    gt = host::g_Runtime.game_time;
  }
  if (n <= 8 || ((n & 255u) == 1u)) {
    char msg[192]{};
    std::snprintf(msg, sizeof(msg),
                  "[Fentanyl] LIVE-DROP %s #%llu tag=0x%08X (engine contract "
                  "unverified, fail-closed)\n",
                  op ? op : "?", static_cast<unsigned long long>(n), tag_hash);
    OutputDebugStringA(msg);
  }
  dota::FlightRecordEntry rec{};
  rec.tick = tick;
  rec.game_time = gt;
  rec.category = 3; // Anomaly / live-drop
  rec.tag_hash = tag_hash;
  rec.actor = actor;
  rec.pos = pos;
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::RecordInternalLocked(rec);
}

std::wstring ToWide(std::string_view s);                       // L91
std::wstring FindGameRoot();                                   // L98
std::wstring StorageRootDir();                                 // L119
std::wstring StorageFilePath(uint32_t key);                    // L130
bool Storage_SetRoot(const char *root);                        // L141
const char *Storage_GetRoot();                                 // L152
bool Storage_Set(uint32_t key, const void *data, size_t size); // L163
bool Storage_Get(uint32_t key, void *out, size_t size,
                 size_t *out_size); // L179
bool Http_Get(const char *url, char *out, size_t out_len,
              size_t *out_used);                                        // L196
void *Mem_Alloc(size_t size, size_t align);                             // L5720
void Mem_Free(void *ptr);                                               // L5725
void *Mem_Cpy(void *dst, size_t dst_sz, const void *src, size_t count); // L5727
void *Mem_Set(void *dst, int val, size_t count);                        // L5734
bool Engine_IsInGame();                                                 // L5740
void Engine_ExecuteCommand(std::string_view /*cmd*/);                   // L5746
float GameRules_GetGameTime();                                          // L5748
float GameRules_GetDOTATime(bool pregame, bool negative);               // L5750
float GameRules_GetPing();                                              // L5757
uint32_t GameRules_GetTick();                                           // L5758
dota::Handle GameRules_GetSingleton(dota::Hash32 singleton_name_hash);  // L5760
dota::Enum::GameState GameRules_GetState();                             // L5781
bool GameRules_IsDaytime();                                             // L5786
bool GameRules_IsNightstalkerNight();                                   // L5791
float GameRules_GetTimeOfDay();                                         // L5796
float GameRules_GetGlyphCooldown(dota::Enum::TeamNum team);             // L5801
float GameRules_GetScanCooldown(dota::Enum::TeamNum team);              // L5812
int32_t GameRules_GetScanCharges(dota::Enum::TeamNum team);             // L5823
int32_t Schema_ResolveOffset(const char *module_name, const char *class_name,
                             const char *field_name); // L5831
bool Schema_ReadField(dota::Handle target, dota::Hash32 mod_hash,
                      std::span<const dota::Hash32> field_chain,
                      void *out_bytes, size_t expected_size); // L5836
dota::Enum::GameMode GameRules_GetGameMode();                 // L5920
bool Schema_WriteClientField(dota::Handle target, dota::Hash32 mod_hash,
                             std::span<const dota::Hash32> field_chain,
                             const void *src_bytes, size_t size); // L5937
size_t
Schema_GetContainerSize(dota::Handle target, dota::Hash32 /*mod_hash*/,
                        std::span<const dota::Hash32> field_chain); // L6007
bool Schema_ReadContainerElem(dota::Handle target, dota::Hash32 /*mod_hash*/,
                              std::span<const dota::Hash32> field_chain,
                              size_t index, void *out_bytes,
                              size_t elem_size); // L6022
bool Schema_IsA(dota::Handle target, dota::Hash32 /*mod_hash*/,
                dota::Hash32 class_hash);                  // L6044
std::string_view Schema_GetClassName(dota::Handle target); // L6091
void *Schema_ResolveRawPtr(dota::Handle target);           // L6124
dota::Handle Schema_HandleFromRawPtr(const void *raw_ptr); // L6128
size_t Schema_FindEntitiesByClass(dota::Hash32 mod_hash,
                                  dota::Hash32 base_class_hash,
                                  std::span<dota::Handle> out_handles); // L6132
const dota::AbilityVData *
    Data_FindAbilityVData(std::string_view /*ability_name*/); // L6154
float Data_EvalAbilitySpecial(dota::Handle ability, dota::Hash32 key_hash,
                              int32_t level_override);  // L6171
dota::Hash32 Data_GetRuntimeNameHash(dota::Handle obj); // L6220
dota::Handle Heroes_GetLocal();                         // L6239
dota::Handle Heroes_GetTempestDouble();                 // L6240
std::span<const dota::Handle> Heroes_GetAll();          // L6244
size_t Heroes_InRadius(dota::Vec3 center, float radius,
                       dota::Enum::TeamNum team, dota::Enum::TeamType type,
                       bool omit_illusions, bool omit_dormant,
                       dota::Handle *out_buf, size_t max_count); // L6248
size_t Control_GetUnits(dota::Enum::UnitRole /*role_mask*/,
                        dota::Handle *out_buf, size_t max_count);      // L6278
const dota::HeroInfo *Entity_GetSnapshot(dota::Handle ent);            // L6289
int32_t Entity_GetIndex(dota::Handle ent);                             // L6295
dota::EntityKind Entity_GetKind(dota::Handle ent);                     // L6299
dota::Handle Entity_FromIndex(int32_t index);                          // L6304
std::string_view Entity_GetClassName(dota::Handle ent);                // L6330
std::string_view Entity_GetUnitName(dota::Handle ent);                 // L6334
dota::Enum::TeamNum Entity_GetTeamNum(dota::Handle ent);               // L6352
bool Entity_IsAlive(dota::Handle ent);                                 // L6357
bool Entity_IsDormant(dota::Handle ent);                               // L6362
int32_t Entity_GetHealth(dota::Handle ent);                            // L6367
int32_t Entity_GetMaxHealth(dota::Handle ent);                         // L6372
dota::Vec3 Entity_GetAbsOrigin(dota::Handle ent);                      // L6377
dota::Handle Entity_GetOwner(dota::Handle ent);                        // L6544
float NPC_GetMana(dota::Handle npc);                                   // L6572
float NPC_GetMaxMana(dota::Handle npc);                                // L6577
float NPC_GetHealthRegen(dota::Handle npc);                            // L6582
float NPC_GetManaRegen(dota::Handle npc);                              // L6587
float NPC_GetMoveSpeed(dota::Handle npc);                              // L6592
int32_t NPC_GetAttackRange(dota::Handle npc);                          // L6597
float NPC_GetHullRadius(dota::Handle npc);                             // L6602
int32_t NPC_GetHealthBarOffset(dota::Handle npc, bool check_override); // L6613
bool NPC_HasState(dota::Handle npc, dota::Enum::ModifierState state);  // L6635
bool NPC_IsRunning(dota::Handle npc);                                  // L6643
bool NPC_IsChannelling(dota::Handle npc);                              // L6661
bool NPC_IsVisibleToEnemies(dota::Handle npc);                         // L6682
bool NPC_IsIllusion(dota::Handle npc);                                 // L6687
bool NPC_IsClone(dota::Handle npc);                                    // L6692
dota::Handle NPC_GetOriginalHero(dota::Handle npc);                    // L6697
dota::Vec3 NPC_PredictPos(dota::Handle npc, float time_ahead,
                          bool /*clamp_path*/); // L6702
dota::Vec3 NPC_GetBonePos(dota::Handle npc,
                          std::string_view /*bone_name*/); // L6730
dota::Handle NPC_GetItemById(dota::Handle npc, dota::Hash32 item_id_hash,
                             bool only_active_slots); // L6734
dota::Handle NPC_GetItem(dota::Handle npc, std::string_view name,
                         bool only_active_slots);                // L6751
dota::Handle NPC_GetItemByIndex(dota::Handle npc, int32_t slot); // L6756
dota::Handle NPC_GetAbilityById(dota::Handle npc,
                                dota::Hash32 ability_id_hash);        // L6766
dota::Handle NPC_GetAbility(dota::Handle npc, std::string_view name); // L6781
dota::Handle NPC_GetAbilityByIndex(dota::Handle npc, int32_t index);  // L6785
dota::Handle NPC_GetModifierById(dota::Handle npc,
                                 dota::Hash32 buff_id_hash);           // L6795
bool NPC_HasModifierById(dota::Handle npc, dota::Hash32 buff_id_hash); // L6810
dota::Handle NPC_GetModifier(dota::Handle npc, std::string_view name); // L6814
std::span<const dota::ActionInfo> NPC_GetAllActions(dota::Handle npc); // L6818
size_t NPC_GetAbilities(dota::Handle npc, dota::Handle *out_buf,
                        size_t max_count); // L6826
size_t NPC_GetItems(dota::Handle npc, dota::Handle *out_buf,
                    size_t max_count); // L6840
size_t NPC_GetModifiers(dota::Handle npc, dota::Handle *out_buf,
                        size_t max_count);                    // L6853
int32_t Hero_GetCurrentLevel(dota::Handle hero);              // L6867
int32_t Hero_GetAbilityPoints(dota::Handle hero);             // L6872
float Hero_GetStrengthTotal(dota::Handle hero);               // L6890
float Hero_GetAgilityTotal(dota::Handle hero);                // L6895
float Hero_GetIntellectTotal(dota::Handle hero);              // L6900
int32_t Hero_GetRecentDamage(dota::Handle hero);              // L6905
int32_t Hero_GetFacetID(dota::Handle hero);                   // L6923
const dota::ActionInfo *Ability_GetSnapshot(dota::Handle ab); // L6940
std::string_view Ability_GetName(dota::Handle ab);            // L6946
int32_t Ability_GetLevel(dota::Handle ab);                    // L6957
bool Ability_IsReady(dota::Handle ab);                        // L6975
bool Ability_IsCastable(dota::Handle ab, float owner_mana);   // L6980
bool Ability_IsChannelling(dota::Handle ab);                  // L7005
bool Ability_IsInAbilityPhase(dota::Handle ab);               // L7022
bool Ability_IsHidden(dota::Handle ab);                       // L7038
float Ability_GetCooldown(dota::Handle ab);                   // L7054
float Ability_GetCooldownTotal(dota::Handle ab);              // L7074
int32_t Ability_GetCurrentCharges(dota::Handle ab);           // L7086
int32_t Ability_GetMaxCharges(dota::Handle ab);               // L7102
float Ability_GetManaCost(dota::Handle ab);                   // L7108
float Ability_GetCastRange(dota::Handle ab);                  // L7127
float Ability_GetCastPoint(dota::Handle ab);                  // L7134
uint64_t Ability_GetBehavior(dota::Handle ab);                // L7152
dota::Handle Ability_GetOwnerNPC(dota::Handle ab);            // L7157
int32_t Item_GetCurrentCharges(dota::Handle it);              // L7162
int32_t Item_GetSecondaryCharges(dota::Handle it);            // L7175
int32_t Item_GetCost(dota::Handle it);                        // L7193
int32_t Item_GetSlot(dota::Handle it);                        // L7220
bool Item_IsCombineLocked(dota::Handle it);                   // L7225
bool Item_IsDisassemblable(dota::Handle it);                  // L7243
bool Item_IsItemEnabled(dota::Handle it);                     // L7261
std::string_view Modifier_GetName(dota::Handle mod);          // L7281
float Modifier_GetDuration(dota::Handle mod);                 // L7289
float Modifier_GetDieTime(dota::Handle mod);                  // L7295
float Modifier_GetRemainingTime(dota::Handle mod);            // L7301
int32_t Modifier_GetStackCount(dota::Handle mod);             // L7312
bool Modifier_IsDebuff(dota::Handle mod);                     // L7318
dota::Handle Modifier_GetAbility(dota::Handle mod);           // L7325
dota::Handle Modifier_GetCaster(dota::Handle mod);            // L7332
dota::Handle Modifier_GetParent(dota::Handle mod);            // L7339
dota::Handle Modifier_GetAuraOwner(dota::Handle mod);         // L7346
void Order_Submit(const dota::OrderEvent &order, int32_t /*priority*/,
                  uint32_t /*ttl_ms*/);                    // L7358
void Order_SetHumanizerMode(dota::HumanizerMode /*mode*/); // L7413
dota::SpatialAoEResult
Spatial_BestCircleAoE(dota::Vec3 origin, float cast_range, float radius,
                      std::span<const dota::Handle> candidates); // L7416
dota::SpatialAoEResult
Spatial_BestRectAoE(dota::Vec3 origin, float cast_range, float length,
                    float width,
                    std::span<const dota::Handle> candidates); // L7439
dota::SpatialAoEResult
Spatial_BestVectorAoE(dota::Vec3 origin, float cast_range, float length,
                      float width,
                      std::span<const dota::Handle> candidates); // L7446
uint64_t GridNav_CreateNpcMap(std::span<const dota::Handle> excluded,
                              bool /*include_temp_trees*/); // L7457
void GridNav_ReleaseNpcMap(uint64_t map_handle);            // L7465
bool GridNav_IsTraversable(dota::Vec3 pos);                 // L7470
std::span<const dota::Vec3> GridNav_BuildPath(dota::Vec3 start, dota::Vec3 end,
                                              bool /*ignore_trees*/,
                                              uint64_t /*map_handle*/); // L7481
bool Sim_Capture(dota::Handle center, float radius, void *buf_8kb);     // L7490
void Sim_InjectAction(void *buf_8kb, dota::Handle act, dota::Handle /*target*/,
                      dota::Vec3 /*pos*/); // L7500
void Sim_Step(void *buf_8kb, float duration,
              uint8_t /*adversary_lvl*/); // L7509
dota::EvalMetrics Sim_Evaluate(const void *buf_8kb, dota::Handle /*target*/,
                               const dota::RiskProfile &prof); // L7516
void Jobs_ParallelFor(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
                      void *ctx); // L7528
void Jobs_ParallelForEx(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
                         void *ctx, uint32_t min_batch); // SAM-57 round-1
void Jobs_EnqueueAsync(void (*fn)(void *ctx), void *ctx,
                       uint64_t owner_token); // L7533
void Jobs_EnqueueMainTick(void (*fn)(void *ctx), void *ctx,
                          uint64_t owner_token); // L7541
void Jobs_CancelByOwner(uint64_t owner_token);   // L7550
bool Jobs_IsMainThread();                        // L7576
// SAM-57: Jobs ABI v2 (реализация в schema_bridge_abi_services.cpp).
void Jobs_PoolInfo(dota::JobsPoolInfo *out);
uint64_t Jobs_Spawn(const dota::JobsTaskDesc *desc);
void Jobs_Join2(uint64_t a, uint64_t b);
uint64_t Jobs_ScopeEnter(uint64_t owner_token);
bool Jobs_ScopeExit(uint64_t scope_id);
bool Jobs_YieldNow();
uint64_t Jobs_NowNs();
uint64_t Jobs_TickRemainingNs();
uint64_t Jobs_SnapshotAcquire(uint32_t tick);
void Jobs_SnapshotRelease(uint64_t snap_handle);
uint64_t Jobs_LaneSubmit(uint8_t lane, const dota::JobsTaskDesc *desc);
int32_t Render_LoadFont(std::string_view /*name*/, uint32_t /*flags*/,
                        int32_t /*weight*/);                  // L7578
dota::Vec2 Render_ScreenSize();                               // L7583
dota::ScreenPoint Render_WorldToScreen(dota::Vec3 world_pos); // L7598
dota::Vec2 Render_TextSize(int32_t /*font*/, float size,
                           std::string_view text); // L7626
void Render_Text(int32_t /*font*/, float size, std::string_view /*text*/,
                 dota::Vec2 pos, dota::Color col); // L7631
void Render_FilledRect(dota::Vec2 start, dota::Vec2 end, dota::Color col,
                       float rounding); // L7642
void Render_Circle2D(dota::Vec2 center, float radius, dota::Color col,
                     float thickness); // L7654
void Render_Circle3D(dota::Vec3 center, float radius, dota::Color col,
                     float thickness); // L7665
void Render_Line3D(dota::Vec3 p1, dota::Vec3 p2, dota::Color col,
                   float thickness); // L7676
void Render_Line2D(dota::Vec2 p1, dota::Vec2 p2, dota::Color col,
                   float thickness); // L7687
void Render_RectOutline(dota::Vec2 min_pt, dota::Vec2 max_pt, dota::Color col,
                        float rounding, float thickness); // L7700
void Render_GradientRect(dota::Vec2 min_pt, dota::Vec2 max_pt, dota::Color c_tl,
                         dota::Color /*c_tr*/, dota::Color /*c_br*/,
                         dota::Color /*c_bl*/); // L7714
void Render_Arc2D(dota::Vec2 center, float radius, float start_deg,
                  float sweep_deg, dota::Color col, float thickness); // L7727
void Render_Polyline2D(std::span<const dota::Vec2> pts, dota::Color col,
                       float thickness, bool closed); // L7741
void Render_Polyline3D(std::span<const dota::Vec3> pts, dota::Color col,
                       float thickness, bool closed); // L7758
void Render_DrawIcon(dota::Enum::IconKind kind, dota::Hash32 id_hash,
                     dota::Rect bounds, float rounding, float opacity); // L7775
int32_t Particle_Create(std::string_view path,
                        dota::Enum::ParticleAttachment attach,
                        dota::Handle ent); // L7790
void Particle_SetControlPoint(int32_t index, int32_t cp,
                              dota::Vec3 val); // L7836
void Particle_Destroy(int32_t index);          // L7858
uint64_t Menu_CreateTab(std::string_view first, std::string_view section,
                        std::string_view second); // L7879
uint64_t Menu_CreateSubTab(uint64_t parent_tab,
                           std::string_view sub_tab); // L7907
uint64_t Menu_CreateGroup(uint64_t tab_id,
                          std::string_view group_name); // L7935
uint64_t Menu_CreateWidget(uint64_t group_id, uint8_t kind,
                           std::string_view name,
                           const void *init_data); // L7963
uint64_t Menu_CreateCombo(uint64_t group_id, std::string_view name,
                          std::span<const std::string_view> items,
                          int32_t default_idx); // L8010
uint64_t Menu_CreateMultiSelect(uint64_t group_id, std::string_view name,
                                std::span<const dota::Hash32> item_ids,
                                uint64_t default_mask);          // L8055
uint64_t Menu_GetMultiSelectMask(uint64_t widget_id);            // L8092
void Menu_SetMultiSelectMask(uint64_t widget_id, uint64_t mask); // L8098
uint64_t
Menu_CreatePriorityList(uint64_t group_id, std::string_view name,
                        std::span<const dota::Hash32> default_order); // L8117
size_t Menu_GetPriorityOrder(uint64_t widget_id, dota::Hash32 *out_ids,
                             size_t max_count); // L8146
void Menu_SetPriorityOrder(uint64_t widget_id,
                           std::span<const dota::Hash32> order);      // L8161
uint64_t Menu_CreateButton(uint64_t group_id, std::string_view name); // L8181
bool Config_SaveProfile(std::string_view profile_name);               // L8300
bool Config_LoadProfile(std::string_view profile_name);               // L8333
bool Menu_GetBool(uint64_t widget_id);                                // L8400
void Menu_SetBool(uint64_t widget_id, bool v);                        // L8406
int32_t Menu_GetInt(uint64_t widget_id);                              // L8426
void Menu_SetInt(uint64_t widget_id, int32_t v);                      // L8432
float Menu_GetFloat(uint64_t widget_id);                              // L8456
void Menu_SetFloat(uint64_t widget_id, float v);                      // L8462
dota::Color Menu_GetColor(uint64_t widget_id);                        // L8482
void Menu_SetColor(uint64_t widget_id, dota::Color v);                // L8488
void Menu_SetWidgetMeta(uint64_t widget_or_tab_id, uint8_t meta_kind,
                        std::string_view str, bool flag); // L8507
void Menu_SetWidgetCallback(uint64_t widget_id, void (*cb)(void *), void *ctx,
                            bool force_call); // L8523
uint64_t Hook_Subscribe(dota::TopicId topic,
                        dota::Enum::Flow (*cb)(void *ctx, const void *payload,
                                               size_t size),
                        void *ctx, int32_t priority); // L8540
void Hook_Unsubscribe(uint64_t sub_id);               // L8552
dota::Enum::Flow Hook_Publish(dota::TopicId topic, const void *payload,
                              size_t size);                            // L8556
bool Service_Register(dota::Hash64 service_id, const void *api_table); // L8593
const void *Service_Query(dota::Hash64 service_id);                    // L8599
void Log_Write(uint8_t /*level*/, std::string_view msg);               // L8605
float Clock_GetEngineTime();                                           // L8620
float Clock_GetRealTime();                                             // L8626
void *Arena_Alloc(size_t bytes, size_t align);                         // L8651
void Arena_Reset();                                                    // L8681
size_t Arena_GetUsedBytes();                                           // L8690
size_t Arena_SaveWatermark();                                          // L8698
void Arena_RestoreWatermark(size_t watermark);                         // L8706
dota::SoAEntityView World_GetSoAView();                                // L8746
bool Planner_SubmitIntent(dota::Handle unit, uint8_t channel_mask,
                          int32_t priority, uint64_t scope_id,
                          const dota::OrderEvent &order); // L8762
bool Planner_IsScopePreempted(uint64_t scope_id);         // L8809
void Planner_ReleaseScope(uint64_t scope_id);             // L8820
bool Service_RegisterVersioned(dota::Hash64 service_id, dota::SemVer ver,
                               const void *api_table); // L8833
const void *Service_QueryVersioned(dota::Hash64 service_id,
                                   dota::SemVer min_ver,
                                   dota::SemVer *out_actual_ver); // L8842
void Watchdog_SetBudgetUs(uint32_t max_microseconds);             // L8868
uint32_t Watchdog_GetLastElapsedUs();                             // L8873
void Recorder_Log(const dota::FlightRecordEntry &entry);          // L8878
size_t Recorder_GetRecent(dota::FlightRecordEntry *out_buf,
                          size_t max_count);              // L8883
bool Recorder_DumpToFile(std::string_view file_path);     // L8898
void *Crt_QuotaAlloc(size_t size, size_t align);          // L8922
void Crt_QuotaFree(void *ptr, size_t size, size_t align); // L8926
size_t Crt_GetQuotaUsedBytes();                           // L8930
void Crt_SetQuotaLimitBytes(size_t max_bytes);            // L8935
int32_t Crt_VFormat(char *dst, size_t cap, const char *fmt,
                    void *va_list_ptr); // L8940
int32_t Crt_FormatStr(char *out_buf, size_t buf_cap, const char *fmt,
                      ...);                                         // L8951
float Crt_Sin(float x);                                             // L8965
float Crt_Cos(float x);                                             // L8966
float Crt_Sqrt(float x);                                            // L8967
float Crt_Atan2(float y, float x);                                  // L8968
void Crt_Panic(const char *reason, const char *file, int32_t line); // L8970
bool Awareness_GetLastSeen(dota::Handle hero,
                           dota::LastSeenInfoAbi *out_info); // L8990
float Awareness_GetEstimatedCooldown(dota::Handle ability);  // L9003
bool Awareness_IsConfirmedRealHero(dota::Handle hero);       // L9032
void *HotState_GetOrCreate(dota::Hash64 key_hash, size_t size, size_t align,
                           uint32_t type_tag, bool *out_existed); // L9047
void HotState_Remove(dota::Hash64 key_hash);                      // L9082
float World_GroundZ(dota::Vec3 pos);                              // L9095
bool World_HasLineOfSight(dota::Vec3 from, dota::Vec3 to);        // L9099
bool GameRules_IsPaused();                                        // L9103
float GameRules_GetFrameTime();                                   // L9116
bool Input_IsCaptured();                                          // L9121
bool Http_Request(uint32_t method, const char *url, const char *body, char *out,
                  size_t out_len, size_t *out_used);                // L9133
size_t WriteOut(std::string_view src, char *out, size_t cap);       // L9221
bool FoldHas(std::string_view hay, std::string_view needle);        // L9231
uint64_t Panorama_Find(dota::Hash32 id_hash);                       // L9255
uint64_t Panorama_Child(uint64_t parent, dota::Hash32 id_hash);     // L9262
uint64_t Panorama_Parent(uint64_t panel);                           // L9276
size_t Panorama_ChildCount(uint64_t panel);                         // L9282
uint64_t Panorama_ChildAt(uint64_t panel, size_t index);            // L9289
bool Panorama_PanelVisible(uint64_t panel);                         // L9298
dota::Rect Panorama_PanelRect(uint64_t panel);                      // L9317
size_t Panorama_GetText(uint64_t panel, char *out, size_t out_len); // L9336
void Panorama_SetText(uint64_t panel, std::string_view text);       // L9344
uint64_t Menu_CreateText(uint64_t group_id, std::string_view name,
                         std::string_view initial);                 // L9352
size_t Menu_GetText(uint64_t widget_id, char *out, size_t out_len); // L9380
void Menu_SetText(uint64_t widget_id, std::string_view text);       // L9388
void Menu_SetSearch(uint64_t scope_id, std::string_view query);     // L9396
bool Menu_WidgetMatches(uint64_t widget_id);                        // L9401
void Menu_SetThemeColor(uint8_t slot, dota::Color color);           // L9412
dota::Color Menu_GetThemeColor(uint8_t slot);                       // L9418
void Events_PostChat(dota::Hash32 channel, dota::Handle sender,
                     std::string_view text); // L9425
void Events_PostOverhead(dota::Handle unit, dota::Hash32 alert,
                         int32_t value);               // L9430
void Events_PostText(uint32_t codepoint, uint16_t vk); // L9434
void Events_PostGame(dota::Hash32 name, dota::Handle entity, int32_t n,
                     float f);                          // L9438
void Events_PostGameEx(const dota::GameEventExAbi *ev); // L9456
void Events_PostGesture(dota::Handle unit, int32_t activity,
                        float rate);                                    // L9462
size_t Events_CopyChat(dota::ChatLineEvent *out, size_t max_count);     // L9466
size_t Events_CopyOverhead(dota::OverheadEvent *out, size_t max_count); // L9471
size_t Events_CopyText(dota::TextInputEvent *out, size_t max_count);    // L9476
size_t Events_CopyGame(dota::GameEventAbi *out, size_t max_count);      // L9481
size_t Events_CopyGameEx(dota::GameEventExAbi *out, size_t max_count);  // L9486
size_t Events_CopyGameExSince(dota::GameEventExAbi *out, size_t max_count,
                              uint64_t *cursor); // cursor subscription: newer
                                                 // than *cursor, advances it
size_t Events_CopyGesture(dota::GestureEvent *out, size_t max_count);   // L9491
size_t Events_CopySpawned(dota::Handle *out, size_t max_count);         // L9496
size_t Events_CopyDying(dota::Handle *out, size_t max_count);           // L9501
const dota::detail::CoreApiTable *GetHostApiTable() noexcept;           // L9513

namespace seh {

dota::Handle ReadEntityOwner(void *raw) noexcept;                     // L6402
int32_t ReadHealthBarOffset(void *raw, bool check_override) noexcept; // L6412
float ReadAbilityChannelStart(void *raw) noexcept;                    // L6430
int32_t ReadItemCharges(void *raw) noexcept;                          // L6441
int32_t ReadItemPurchasedPrice(void *raw) noexcept;                   // L6451
int32_t ReadNpcPlayerOwnerId(void *raw) noexcept;                     // L6461
bool ReadControllerCursor(void *raw, int32_t *out_cx,
                          int32_t *out_cy) noexcept;             // L6474
void ReadControllerDrawPos(void *raw, dota::Vec3 *out) noexcept; // L6490
dota::Handle ReadControllerQueryUnit(void *raw) noexcept;        // L6500
float ReadControllerCameraZoom(void *raw) noexcept;              // L6512
void WriteControllerCameraZoom(void *raw, float dist) noexcept;  // L6523
dota::Handle ReadBuffAuraOwner(const void *raw) noexcept;        // L6531

} // namespace seh

int32_t
Hero_GetPlayerID(dota::Handle hero); // host/src/detail/omni_pillars.inl:5
float NPC_GetPhysicalArmor(
    dota::Handle npc); // host/src/detail/omni_pillars.inl:20
float NPC_GetMagicalResistance(
    dota::Handle npc); // host/src/detail/omni_pillars.inl:25
float NPC_GetModifierProperty(
    dota::Handle npc,
    dota::Enum::ModifierFunction fn); // host/src/detail/omni_pillars.inl:30
float NPC_GetModifierPropertyHighest(
    dota::Handle npc,
    dota::Enum::ModifierFunction fn); // host/src/detail/omni_pillars.inl:38
float NPC_GetStatusResistance(
    dota::Handle npc); // host/src/detail/omni_pillars.inl:42
float NPC_GetBarrier(
    dota::Handle npc,
    dota::Enum::DamageType dmg_type); // host/src/detail/omni_pillars.inl:46
bool Traits_ClassifyAbility(
    dota::Handle ability,
    dota::TraitDescriptor *out_desc); // host/src/detail/omni_pillars.inl:56
float Traits_CalcEffectiveDamage(
    dota::Handle ability,
    dota::Handle target); // host/src/detail/omni_pillars.inl:190
float Traits_CalcEffectiveDuration(
    dota::Handle ability,
    dota::Handle target); // host/src/detail/omni_pillars.inl:208
bool Monitors_GetRoshanStatus(
    dota::RoshanStatusAbi *out_status); // host/src/detail/omni_pillars.inl:217
size_t Monitors_GetActiveTeleports(
    dota::TeleportInfoAbi *out_buf,
    size_t max_count); // host/src/detail/omni_pillars.inl:224
size_t Monitors_GetNeutralCamps(
    dota::CampInfoAbi *out_buf,
    size_t max_count); // host/src/detail/omni_pillars.inl:232
dota::Vec3 Spatial_FindSafestPointInDisc(
    dota::Vec3 center, float radius); // host/src/detail/omni_pillars.inl:240
void Net_SendPacket(uint32_t /*msg_id*/, const void * /*payload*/,
                    size_t /*size*/,
                    bool /*reliable*/); // host/src/detail/omni_pillars.inl:281
void Net_SpoofRecvPacket(
    uint32_t /*msg_id*/, const void * /*payload*/,
    size_t /*size*/); // host/src/detail/omni_pillars.inl:283
uint64_t
Net_InterceptPacket(bool is_recv, uint32_t msg_id,
                    uint8_t (*cb)(void *ctx, void *payload, size_t size),
                    void *ctx,
                    int32_t priority); // host/src/detail/omni_pillars.inl:285
void Net_UninterceptPacket(
    uint64_t intercept_id); // host/src/detail/omni_pillars.inl:303
bool Net_GetChannelStats(dota::NetChannelStatsAbi *
                             out_stats); // host/src/detail/omni_pillars.inl:312
bool Net_RequestGC(uint32_t /*emsg_id*/, const void * /*req*/,
                   size_t /*req_size*/, void * /*resp*/,
                   size_t *resp_size); // host/src/detail/omni_pillars.inl:334
void Net_IssueStructuredOrder(
    const dota::StructuredOrderAbi &ord,
    int32_t priority);                   // host/src/detail/omni_pillars.inl:339
dota::CUserCmd *Net_GetCurrentUserCmd(); // host/src/detail/omni_pillars.inl:360
void Scene_SetWorldLighting(
    dota::Color /*ambient*/, dota::Color /*shadow*/,
    float /*specular_power*/); // host/src/detail/omni_pillars.inl:364
void Scene_SetWeatherMode(
    int32_t /*weather_id*/); // host/src/detail/omni_pillars.inl:365
void Scene_SetRiverPaint(
    int32_t /*river_type*/); // host/src/detail/omni_pillars.inl:366
void Scene_ReplaceTreeModels(
    std::string_view /*vmdl_path*/,
    float /*scale*/); // host/src/detail/omni_pillars.inl:367
void Scene_SetFogClip(bool /*disable_white_fog*/,
                      bool /*render_particles_in_fow*/,
                      float /*far_z*/); // host/src/detail/omni_pillars.inl:368
void Scene_SetEntityModel(
    dota::Handle /*ent*/,
    std::string_view /*vmdl_path*/); // host/src/detail/omni_pillars.inl:370
void Scene_SetMeshGroupMask(
    dota::Handle /*ent*/,
    uint64_t /*mask*/); // host/src/detail/omni_pillars.inl:371
void Scene_SetArcanaColorGem(
    dota::Handle /*ent*/,
    dota::Color /*gem_color*/); // host/src/detail/omni_pillars.inl:372
void Scene_SetEntityGlow(
    dota::Handle ent, bool enable,
    dota::Color glow_color); // host/src/detail/omni_pillars.inl:374
uint64_t Gfx_CompileShader(
    uint8_t /*stage*/,
    std::string_view hlsl_code); // host/src/detail/omni_pillars.inl:384
void Gfx_SetShaderUniform(
    uint64_t /*shader_id*/, std::string_view /*name*/, const void * /*data*/,
    size_t /*bytes*/); // host/src/detail/omni_pillars.inl:390
uint64_t
Gfx_CreateBakedSurface(std::string_view id,
                       dota::Vec2 size); // host/src/detail/omni_pillars.inl:392
void Gfx_InvalidateBakedSurface(
    uint64_t surf_id); // host/src/detail/omni_pillars.inl:404
void Gfx_RenderBakedSurface(
    uint64_t surf_id, dota::Vec2 /*pos*/, bool (*bake_cb)(void *ctx), void *ctx,
    float /*opacity*/); // host/src/detail/omni_pillars.inl:411
void Gfx_BlurBakedSurface(
    uint64_t /*surf_id*/,
    float /*radius*/); // host/src/detail/omni_pillars.inl:429
void Gfx_BlurScreenRect(
    dota::Vec2 /*min_pt*/, dota::Vec2 /*max_pt*/,
    float /*strength*/); // host/src/detail/omni_pillars.inl:430
void Gfx_DrawPolygon3D(std::span<const dota::Vec3> pts, dota::Color border,
                       dota::Color /*fill*/,
                       float thickness); // host/src/detail/omni_pillars.inl:432
dota::Rect Gui_TopBarHeroPortrait(
    int32_t player_id); // host/src/detail/omni_pillars.inl:444
dota::Rect Gui_TopBarUltimateIndicator(
    int32_t player_id); // host/src/detail/omni_pillars.inl:465
dota::Rect Gui_LowerHudAbilitySlot(
    uint32_t slot_idx); // host/src/detail/omni_pillars.inl:472
dota::Rect Gui_LowerHudInventorySlot(
    uint32_t slot_idx);         // host/src/detail/omni_pillars.inl:482
dota::Rect Gui_MinimapBounds(); // host/src/detail/omni_pillars.inl:495
dota::Vec3 Gui_MinimapToWorld(
    dota::Vec2 screen_pt); // host/src/detail/omni_pillars.inl:502
dota::Vec2
Gui_WorldToMinimap(dota::Vec3 world_pt); // host/src/detail/omni_pillars.inl:510
uint64_t Nav_AddCircleBlocker(
    dota::Vec3 center, float radius,
    float duration_sec); // host/src/detail/omni_pillars.inl:518
uint64_t Nav_AddSegmentBlocker(
    dota::Vec3 p1, dota::Vec3 p2, float thickness,
    float duration_sec); // host/src/detail/omni_pillars.inl:526
uint64_t Nav_AddDangerPolygon(
    std::span<const dota::Vec3> pts, float traversal_cost_multiplier,
    float duration_sec); // host/src/detail/omni_pillars.inl:534
void Nav_RemoveObstacle(
    uint64_t obstacle_id); // host/src/detail/omni_pillars.inl:543
std::span<const dota::Vec3>
Nav_FindSafePath(dota::Handle mover, dota::Vec3 goal,
                 bool /*ignore_trees*/); // host/src/detail/omni_pillars.inl:551
dota::Vec3 Anim_EmulateAttachment(
    dota::Handle unit, std::string_view /*attach_name*/,
    dota::Enum::GameActivity /*activity*/, float cycle_0_to_1,
    int32_t /*variant*/); // host/src/detail/omni_pillars.inl:600
std::string_view Schema_ReadNetTableString(
    std::string_view table_name,
    std::string_view key_name); // host/src/detail/omni_pillars.inl:609
float Schema_ReadNetTableFloat(
    std::string_view table_name, std::string_view key_name,
    float fallback); // host/src/detail/omni_pillars.inl:616
int64_t Schema_ReadNetTableInt(
    std::string_view table_name, std::string_view key_name,
    int64_t fallback); // host/src/detail/omni_pillars.inl:624
uint64_t Profiler_BeginZone(
    std::string_view zone_name); // host/src/detail/omni_pillars.inl:632
void Profiler_EndZone(
    uint64_t zone_token);        // host/src/detail/omni_pillars.inl:642
bool DevTools_IsInspectorOpen(); // host/src/detail/omni_pillars.inl:648
void DevTools_SetInspectorOpen(
    bool open); // host/src/detail/omni_pillars.inl:653
size_t
World_GetCreeps(dota::Handle *out_buf,
                size_t max_count); // host/src/detail/world_economy_trace.inl:21
size_t
World_GetTowers(dota::Handle *out_buf,
                size_t max_count); // host/src/detail/world_economy_trace.inl:26
size_t World_GetBuildings(
    dota::Handle *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:31
size_t World_GetCouriers(
    dota::Handle *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:36
size_t
World_GetTrees(dota::TreeInfoAbi *out_buf,
               size_t max_count); // host/src/detail/world_economy_trace.inl:41
size_t
World_GetRunes(dota::RuneInfoAbi *out_buf,
               size_t max_count); // host/src/detail/world_economy_trace.inl:46
size_t World_GetPhysicalItems(
    dota::PhysicalItemInfoAbi *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:51
size_t World_GetThinkers(
    dota::ThinkerInfoAbi *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:57
size_t
World_GetWards(dota::WardInfoAbi *out_buf,
               size_t max_count); // host/src/detail/world_economy_trace.inl:62
size_t World_GetMapObjectives(
    dota::Hash32 kind_hash, dota::Handle *out_buf,
    size_t max_count);       // host/src/detail/world_economy_trace.inl:67
int32_t Player_GetLocalID(); // host/src/detail/world_economy_trace.inl:87
size_t Player_GetAllEconomies(
    dota::PlayerEconomyAbi *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:94
bool Player_GetEconomy(
    int32_t player_id,
    dota::PlayerEconomyAbi
        *out_econ); // host/src/detail/world_economy_trace.inl:100
bool Player_GetPlayerInfo(
    int32_t player_id,
    dota::PlayerInfoAbi
        *out_info); // host/src/detail/world_economy_trace.inl:113
bool Player_GetResourceStats(int32_t player_id,
                             dota::PlayerResourceStatsAbi *out_stats);
bool Player_GetResourceSummary(dota::PlayerResourceSummaryAbi *out_summary);
bool Player_GetEconomyDiagnostics(
    dota::EconomyDiagnosticsAbi
        *out_diag); // host/src/detail/world_economy_trace.inl:167
bool Team_GetStats(
    dota::Enum::TeamNum team,
    dota::TeamStatsAbi
        *out_stats); // host/src/detail/world_economy_trace.inl:175
bool World_GetCensus(
    dota::WorldCensusAbi
        *out_census); // host/src/detail/world_economy_trace.inl:205
size_t World_GetClassCensus(
    dota::ClassCensusEntryAbi *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:213
size_t Player_GetQuickBuy(
    int32_t player_id, dota::Hash32 *out_item_ids,
    size_t max_count); // host/src/detail/world_economy_trace.inl:225
int32_t Shop_GetItemCostById(
    dota::Hash32 item_id_hash); // host/src/detail/world_economy_trace.inl:237
bool Shop_CanPurchase(
    dota::Hash32 item_id_hash,
    dota::Handle buyer); // host/src/detail/world_economy_trace.inl:254
int32_t Shop_GetStockCount(
    dota::Hash32 item_id_hash,
    dota::Enum::TeamNum team); // host/src/detail/world_economy_trace.inl:288
dota::Enum::CourierState Courier_GetState(
    dota::Handle courier); // host/src/detail/world_economy_trace.inl:306
bool Courier_IsFlying(
    dota::Handle courier); // host/src/detail/world_economy_trace.inl:330
float Courier_GetRespawnTime(
    dota::Handle courier); // host/src/detail/world_economy_trace.inl:351
size_t Projectiles_GetTracking(
    dota::TrackingProjectileAbi *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:374
size_t Projectiles_GetLinear(
    dota::LinearProjectileEventAbi *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:380
size_t Attacks_GetActive(
    dota::AttackEventAbi *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:386
float HealthPred_IncomingDamage(
    dota::Handle target,
    float ahead_sec); // host/src/detail/world_economy_trace.inl:391
float HealthPred_PredictHP(
    dota::Handle target,
    float ahead_sec); // host/src/detail/world_economy_trace.inl:456
dota::Vec2
Input_GetCursorScreenPos(); // host/src/detail/world_economy_trace.inl:471
dota::Vec3
Input_GetCursorWorldPos(); // host/src/detail/world_economy_trace.inl:494
dota::Handle
Input_GetEntityUnderCursor(); // host/src/detail/world_economy_trace.inl:511
bool Input_IsKeyDown(
    uint32_t vk); // host/src/detail/world_economy_trace.inl:540
bool Input_WasKeyPressed(
    uint32_t vk); // host/src/detail/world_economy_trace.inl:551
dota::CameraStateAbi
Camera_GetState(); // host/src/detail/world_economy_trace.inl:566
void Camera_SetDistance(
    float dist); // host/src/detail/world_economy_trace.inl:586
float ConVar_GetFloat(
    dota::Hash32 name_hash,
    float fallback); // host/src/detail/world_economy_trace.inl:626
int32_t
ConVar_GetInt(dota::Hash32 name_hash,
              int32_t fallback); // host/src/detail/world_economy_trace.inl:642
std::string_view ConVar_GetString(
    dota::Hash32 name_hash); // host/src/detail/world_economy_trace.inl:657
void ReportDeniedConVarWrite(
    const dota::ConVarSpec *spec,
    std::string_view op); // host/src/detail/world_economy_trace.inl:704
bool ConVar_FindVar(
    dota::Hash32 name_hash);  // host/src/detail/world_economy_trace.inl:724
uint8_t Permission_GetTier(); // host/src/detail/world_economy_trace.inl:733
bool Permission_SetTier(
    uint8_t tier); // host/src/detail/world_economy_trace.inl:737
bool Permission_IsSvCheatsEnabled(); // host/src/detail/world_economy_trace.inl:744
bool Permission_CanWriteConVars(); // host/src/detail/world_economy_trace.inl:749
bool ConVar_FindChildCommand(
    dota::Hash32 parent_hash,
    dota::Hash32 child_hash); // host/src/detail/world_economy_trace.inl:754
size_t ConVar_Count();        // host/src/detail/world_economy_trace.inl:828
size_t ConVar_Enumerate(
    dota::ConVarInfoAbi *out_buf,
    size_t max_count); // host/src/detail/world_economy_trace.inl:833
bool ConVar_SetVarFloat(
    dota::Hash32 name_hash,
    float value); // host/src/detail/world_economy_trace.inl:843
bool ConVar_SetVarInt(
    dota::Hash32 name_hash,
    int32_t value); // host/src/detail/world_economy_trace.inl:855
bool ConVar_SetVarString(
    dota::Hash32 name_hash,
    std::string_view value); // host/src/detail/world_economy_trace.inl:867
bool Panorama_IsPanelVisible(
    dota::Hash32 panel_hash); // host/src/detail/world_economy_trace.inl:878
dota::Rect Panorama_GetPanelRect(
    dota::Hash32 panel_hash); // host/src/detail/world_economy_trace.inl:889
float Trace_GroundHeight(
    dota::Vec2 xy); // host/src/detail/world_economy_trace.inl:952
bool Trace_IsGroundHeightFailure(
    float z) noexcept; // host/src/detail/world_economy_trace.inl:948
bool Trace_HasLineOfSight(
    dota::Vec3 from, dota::Vec3 to,
    bool ignore_trees); // host/src/detail/world_economy_trace.inl:977
dota::RayCastResultAbi Trace_RayCastWorld(
    dota::Vec3 start, dota::Vec3 end,
    float max_dist); // host/src/detail/world_economy_trace.inl:1003
size_t Trackers_GetParticles(
    dota::TrackedParticleAbi *out_buf,
    size_t max_count); // host/src/detail/umbrella_phase3.inl:66
bool Trackers_GetParticleByIndex(
    int32_t particle_index,
    dota::TrackedParticleAbi
        *out_info); // host/src/detail/umbrella_phase3.inl:80
float Trackers_GetRecentDamage(
    dota::Handle target, float window_sec,
    dota::Handle attacker_filter); // host/src/detail/umbrella_phase3.inl:89
bool Trackers_GetUnitAnimation(
    dota::Handle unit,
    dota::UnitAnimationStateAbi
        *out_state); // host/src/detail/umbrella_phase3.inl:105
bool Orders_SubmitTagged(
    const dota::TaggedOrderAbi &ord); // host/src/detail/umbrella_phase3.inl:114
bool Orders_IsUnderManualOverride(
    dota::Handle unit,
    float window_sec); // host/src/detail/umbrella_phase3.inl:159
bool Orders_ClaimUnit(
    dota::Handle unit, uint64_t owner_token, int32_t priority,
    float duration_sec); // host/src/detail/umbrella_phase3.inl:168
void Orders_ReleaseUnit(
    dota::Handle unit,
    uint64_t owner_token); // host/src/detail/umbrella_phase3.inl:187
bool Orders_IsUnitClaimedByOther(
    dota::Handle unit,
    uint64_t owner_token); // host/src/detail/umbrella_phase3.inl:197
bool Humanizer_IsInServerCameraBounds(
    dota::Vec3 pos); // host/src/detail/umbrella_phase3.inl:209
dota::Vec3
Humanizer_GetServerCameraPos(); // host/src/detail/umbrella_phase3.inl:215
dota::Vec3
Humanizer_GetServerCursorPos(); // host/src/detail/umbrella_phase3.inl:219
bool Humanizer_IsSafeTarget(
    dota::Handle entity); // host/src/detail/umbrella_phase3.inl:223
int32_t
Humanizer_OrdersCanBeCastedThisTick(); // host/src/detail/umbrella_phase3.inl:230
bool Humanizer_IsSafeToCastOrder(); // host/src/detail/umbrella_phase3.inl:239
size_t
Camp_GetBoxes(dota::CampBoxInfoAbi *out_buf,
              size_t max_count); // host/src/detail/umbrella_phase3.inl:243
dota::Handle CustomEntities_GetSpiritBear(
    dota::Handle hero); // host/src/detail/umbrella_phase3.inl:327
dota::Handle CustomEntities_GetTempestDouble(
    dota::Handle hero); // host/src/detail/umbrella_phase3.inl:353
dota::Handle CustomEntities_GetVengeIllusion(
    dota::Handle hero); // host/src/detail/umbrella_phase3.inl:371
dota::Handle CustomEntities_GetTetheredUnit(
    dota::Handle hero); // host/src/detail/umbrella_phase3.inl:385
int32_t CustomEntities_GetMeepoIndex(
    dota::Handle hero); // host/src/detail/umbrella_phase3.inl:420
size_t
Lane_GetWaves(dota::LaneWaveInfoAbi *out_buf,
              size_t max_count); // host/src/detail/umbrella_phase3.inl:506
dota::LaneClashPredictionAbi Lane_PredictClash(
    dota::Enum::LaneId lane); // host/src/detail/umbrella_phase3.inl:515
dota::Enum::RuneType Item_GetBottleRuneType(
    dota::Handle bottle); // host/src/detail/umbrella_phase3.inl:545
dota::Enum::Attribute Item_GetPowerTreadsStat(
    dota::Handle power_treads); // host/src/detail/umbrella_phase3.inl:555
dota::Enum::Attribute Item_GetVambraceStat(
    dota::Handle vambrace); // host/src/detail/umbrella_phase3.inl:567
size_t Item_GetTierTokenChoices(
    dota::Handle tier_token, dota::Hash32 *out_ids,
    size_t max_count); // host/src/detail/umbrella_phase3.inl:571
dota::Enum::DrunkenBrawlerState Ability_GetDrunkenBrawlerState(
    dota::Handle ability); // host/src/detail/umbrella_phase3.inl:605
bool Player_GetNeutralInfo(
    int32_t player_id, dota::PlayerNeutralInfoAbi *
                           out_info); // host/src/detail/umbrella_phase3.inl:629
size_t Player_GetSelectedUnits(
    dota::Handle *out_buf,
    size_t max_count); // host/src/detail/umbrella_phase3.inl:666
void Player_AddSelectedUnit(
    dota::Handle unit);             // host/src/detail/umbrella_phase3.inl:681
void Player_ClearSelectedUnits();   // host/src/detail/umbrella_phase3.inl:691
dota::Handle Player_GetQueryUnit(); // host/src/detail/umbrella_phase3.inl:697
void Player_SetQueryUnit(
    dota::Handle unit); // host/src/detail/umbrella_phase3.inl:704
void Engine_SetQuickBuy(dota::Hash32 item_id_hash,
                        bool reset); // host/src/detail/umbrella_phase3.inl:709
dota::Enum::UnitTypeFlags NPC_GetUnitTypeFlags(
    dota::Handle npc); // host/src/detail/umbrella_phase3.inl:723
float NPC_GetStateDuration(
    dota::Handle npc,
    dota::Enum::ModifierState state); // host/src/detail/umbrella_phase3.inl:778
dota::Vec3 NPC_GetAttachmentPosById(
    dota::Handle npc,
    dota::Hash32 attach_hash); // host/src/detail/umbrella_phase3.inl:791
bool NPC_HasScepter(
    dota::Handle npc);               // host/src/detail/umbrella_phase3.inl:807
bool NPC_HasShard(dota::Handle npc); // host/src/detail/umbrella_phase3.inl:817
bool NPC_IsInRangeOfShop(
    dota::Handle npc, dota::Enum::ShopType shop,
    bool specific); // host/src/detail/umbrella_phase3.inl:831
dota::Handle Tower_GetAttackTarget(
    dota::Handle tower); // host/src/detail/umbrella_phase3.inl:878
bool Hero_TalentIsLearned(
    dota::Handle hero,
    int32_t talent_idx); // host/src/detail/umbrella_phase3.inl:902
void Render_RoundedProgressRect(
    dota::Vec2 start, dota::Vec2 end, dota::Color col, float pct,
    float rounding, float thickness); // host/src/detail/umbrella_phase3.inl:927
void Render_ShadowRect(
    dota::Vec2 start, dota::Vec2 end, dota::Color col, float thickness,
    float rounding); // host/src/detail/umbrella_phase3.inl:939
void Render_ShadowCircle(
    dota::Vec2 center, float radius, dota::Color col,
    float thickness); // host/src/detail/umbrella_phase3.inl:950
void Render_PushClip(dota::Vec2 start, dota::Vec2 end,
                     bool intersect); // host/src/detail/umbrella_phase3.inl:960
void Render_PopClip();                // host/src/detail/umbrella_phase3.inl:971
void Render_SetGlobalAlpha(
    float alpha);               // host/src/detail/umbrella_phase3.inl:983
void Render_ResetGlobalAlpha(); // host/src/detail/umbrella_phase3.inl:995
void Render_CenteredNotification(
    std::string_view text,
    float duration); // host/src/detail/umbrella_phase3.inl:999
void MiniMap_Ping(
    dota::Vec3 world_pos,
    dota::Enum::PingType type); // host/src/detail/umbrella_phase3.inl:1008
void MiniMap_DrawLine(
    dota::Vec3 from, dota::Vec3 to, dota::Color col,
    float thickness); // host/src/detail/umbrella_phase3.inl:1016
void MiniMap_DrawCircle(dota::Vec3 world_pos, dota::Color col,
                        float size); // host/src/detail/umbrella_phase3.inl:1026
void MiniMap_DrawHeroIcon(
    dota::Hash32 hero_id_hash, dota::Vec3 world_pos, dota::Color col,
    float size);                  // host/src/detail/umbrella_phase3.inl:1035
bool MiniMap_IsCursorOnMinimap(); // host/src/detail/umbrella_phase3.inl:1046
void Particle_SetControlPointEnt(
    int32_t index, int32_t cp, dota::Handle ent,
    dota::Enum::ParticleAttachment attach, dota::Hash32 attach_hash,
    dota::Vec3 offset,
    bool lock_orient); // host/src/detail/umbrella_phase3.inl:1051
void Particle_SetShouldDraw(
    int32_t index,
    bool should_draw); // host/src/detail/umbrella_phase3.inl:1077
std::string_view FindInternalName(
    dota::Hash32 token_hash); // host/src/detail/umbrella_phase3.inl:1083
std::string_view Localizer_FindToken(
    dota::Hash32 token_hash); // host/src/detail/umbrella_phase3.inl:1114
std::string_view FindLocalizedDisplayName(
    std::string_view internal, std::string_view prefix_a,
    std::string_view prefix_b); // host/src/detail/umbrella_phase3.inl:1131
std::string_view Localizer_FindAbilityName(
    dota::Hash32 ability_hash); // host/src/detail/umbrella_phase3.inl:1154
std::string_view Localizer_FindItemName(
    dota::Hash32 item_hash); // host/src/detail/umbrella_phase3.inl:1166
std::string_view Localizer_FindNpcName(
    dota::Hash32 unit_hash); // host/src/detail/umbrella_phase3.inl:1178
void Chat_PrintClient(
    std::string_view channel,
    std::string_view text); // host/src/detail/umbrella_phase3.inl:1222
void Chat_Say(
    std::string_view channel,
    std::string_view text); // host/src/detail/umbrella_phase3.inl:1231
void Chat_Roll(int32_t min_val,
               int32_t max_val); // host/src/detail/umbrella_phase3.inl:1240
void Chat_Flip();                // host/src/detail/umbrella_phase3.inl:1246

} // namespace host_impl
