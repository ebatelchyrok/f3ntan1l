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

#include "cpu_topology.hpp"
#include "dota/detail/api_verbs.hpp"
#include "dota/detail/bridge_def.hpp"
#include "dota/jobs_abi.hpp"
#include "host_core.hpp"
#include "job_scheduler.hpp"
#include "pool_governor.hpp"
#include "pool_trace.hpp"
#include "snapshot_ring.hpp"
#include "thread_profile.hpp"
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
// SAM-115: lock-free Spawn hot path. Узлы несут учёт и ожидание в себе,
// поэтому остальному пулу нужны только указатели — полные определения ниже.
struct JobScope;
struct OwnerState;
struct NodeCache;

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
  uint32_t damage_bits = 0; // SAM-31: entity_hurt damagebits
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

  void Record(const RenderCommandRecord &rec);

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
  uint64_t drop_sound_play = 0;
  uint32_t next_sound_guid = 1;
  uint64_t drop_panorama_live = 0;
  uint64_t drop_camera_live = 0;
  std::atomic<bool> inspector_open{false};
  uint64_t zone_depth = 0;
  std::unordered_map<uint64_t, std::pair<std::string, uint64_t>> active_zones;
  // SAM-217: completed profiler zones (bands by tick phase / plugin).
  // Bounded ring (oldest dropped); counters survive the ring.
  static constexpr uint64_t kProfilerOverBudgetNs = 250000000ULL; // 250 ms
  static constexpr size_t kProfilerCompletedCap = 64;
  struct ProfilerCompletedZone {
    char name[48]{};
    uint64_t dur_ns = 0;
    uint64_t qpc_begin = 0;
    uint64_t qpc_end = 0;
    uint64_t qpc_freq = 0;
    uint8_t depth = 0;
    bool over_budget = false;
  };
  std::deque<ProfilerCompletedZone> completed_zones;
  uint64_t profiler_zones_total = 0;
  uint64_t profiler_zones_over_budget = 0;
  uint64_t profiler_max_dur_ns = 0;
  char profiler_max_name[48]{};
  // SAM-217: debug overlays (plugin Render_* verbs) enabled by menu command.
  // Atomic: Record() on the tick path reads it lock-free while SetEnabled
  // writes it under g_Omni.mtx.
#ifdef NDEBUG
  // plan_v3 U-11: debug overlays stripped from user (release) builds.
  std::atomic<bool> debug_overlays_enabled{false};
#else
  std::atomic<bool> debug_overlays_enabled{true};
#endif
  // SAM-217 U-03/R-16: suspended coroutine tasks published by the SDK
  // (fn::AsyncStackTrace walk, innermost first). Guarded by mtx; bounded.
  struct AsyncTaskStackEntry {
    uint64_t owner = 0;
    uint64_t task_key = 0;
    std::vector<std::pair<std::string, uint32_t>> frames;
  };
  static constexpr size_t kAsyncTaskStackCap = 64;
  static constexpr size_t kAsyncTaskFrameCap = 16;
  std::vector<AsyncTaskStackEntry> async_task_stacks;
};

// moved verbatim: schema_bridge.cpp:775-787
// SAM-178 (plan_v3 K-11): versioned services carry their provider owner like
// g_Services entries (owner 0 = host defaults that survive unload), so
// Service_UnregisterByOwner can erase both tables on unload and no
// Service_QueryVersioned keeps pointing into a freed COFF image.
struct VersionedServiceEntry {
  dota::SemVer ver{};
  const void *table = nullptr;
  uint64_t owner_module_id = 0;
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

  // SAM-174: class count shared by the heap ledger, the per-module map and
  // the transient per-half arena counters (MemClass values are ABI-stable).
  static constexpr size_t kMemClassCount = 8;
  static constexpr size_t kArenaCap = 4 * 1024 * 1024; // bytes per half
  // SAM-118: double-buffered frame arena. Tick N allocates in the active
  // half; the previous half stays readable through the end of tick N+1
  // (grace, same rule as the snapshot) and is recycled on the next flip.
  AlignedArenaBuffer arena_half_a{kArenaCap};
  AlignedArenaBuffer arena_half_b{kArenaCap};
  size_t arena_half_offset[2] = {0, 0};
  uint32_t arena_active = 0; // index of the tick-current half
  // Watermark half-tag: SaveWatermark returns offset | kArenaHalfTag for
  // half 1, so a stale cross-tick restore is detected, not applied.
  static constexpr size_t kArenaHalfTag = size_t{1}
                                          << (sizeof(size_t) * 8 - 1);
  // SAM-118: per-half arena footprint by owning module (null callers are
  // host/test traffic and stay global-only). Lets the module quota bound
  // the arena like it bounds the quota heap; credited on flip/reset and
  // erased on sweep. Fixed inline table, NOT a node-based map: recording
  // a footprint must never heap-allocate, otherwise the tick path would
  // break the zero-heap-traffic goal (and that traffic would bypass
  // tick_alloc_count). Linear scan under mtx; module count is tiny.
  // Table-full (>kArenaEnvSlots distinct modules in one half-window) is
  // pathological: untagged extra bytes stay global-only (the module charge
  // is rolled back at the alloc site), still bounded by the global cap,
  // while a tagged class fails the alloc outright so the global and
  // per-module class splits cannot diverge.
  struct ArenaEnvUse {
    CoffEnvironment *env = nullptr;
    size_t bytes = 0;
    // SAM-174 round 3: per-class split of the footprint above, so
    // Mem_ModuleClassStats covers bump classes (Frame/Tick) per module.
    // env-null (host/test) traffic is never recorded and stays global-only.
    size_t class_bytes[kMemClassCount] = {};
    size_t class_count[kMemClassCount] = {};
  };
  static constexpr size_t kArenaEnvSlots = 32;
  ArenaEnvUse arena_half_env[2][kArenaEnvSlots]{};
  size_t arena_half_env_n[2] = {0, 0};
  // SAM-174 round 1: transient bump bytes per half per class (tagged arenas
  // only; legacy Arena_Alloc stays unattributed). Live bytes at any moment
  // are active + grace halves; the flip zeroes the recycled half, so the
  // Mem_ClassStats Frame/Tick split is real, not a constant zero.
  size_t arena_half_class_bytes[2][kMemClassCount] = {};
  size_t arena_half_class_count[2][kMemClassCount] = {};
  // SAM-174 review round 1: per-half LIFO log of tagged bump allocs.
  // Arena_RestoreWatermark frees the tail [watermark, cur), whose class mix
  // the aggregate counters above cannot attribute — so each tagged alloc
  // appends one entry (owner, end offset, class, bytes). Restore pops every
  // entry above the watermark, debiting the global half counters AND the
  // owner's per-module class slot; without this the Frame/Tick split stays
  // overstated until the next flip and a later sweep subtracts a stale
  // slot from live global bytes. Adjacent same-(owner, class) entries
  // coalesce (the save/alloc/restore discipline is usually one class, so
  // one entry covers the window). Fixed capacity: on overflow the oldest
  // entry is dropped and a far-back restore degrades to today's safe
  // direction (global over-counts until flip, the sweep saturates).
  struct ArenaTagEntry {
    CoffEnvironment *env = nullptr;
    size_t end_off = 0; // end offset of a contiguous same-class range
    uint8_t mem_class = 0;
    size_t bytes = 0; // == end_off - start_off, the charged delta
    size_t count = 0; // tagged allocs merged into this entry
  };
  static constexpr size_t kArenaTagLogCap = 256;
  ArenaTagEntry arena_half_taglog[2][kArenaTagLogCap]{};
  size_t arena_half_taglog_n[2] = {0, 0};

  size_t quota_limit_bytes = 16 * 1024 * 1024;
  size_t quota_used_bytes = 0;
  size_t quota_peak_bytes = 0; // SAM-118: high-water mark of quota_used_bytes
  // SAM-118: controlled-allocator traffic during the current/last tick
  // (quota heap + Mem_Alloc + HotState creates; the bump arena, footprint
  // bookkeeping included, never heap-allocates by construction). Reset by
  // FrameTickArm, frozen by FrameTickDisarm; lock-free so worker threads
  // report without the mutex.
  std::atomic<uint64_t> tick_alloc_count{0};
  std::atomic<uint64_t> tick_alloc_last{0};
  std::atomic<bool> tick_alloc_armed{false};
  // SAM-127 round 2: tick-thread identity + in-tick window for inspector
  // writes (writes land only on the tick thread between ticks).
  std::atomic<bool> tick_in_progress{false};
  std::atomic<uint64_t> tick_thread_hash{0};
  struct QuotaAllocRecord {
    size_t size = 0;
    CoffEnvironment *env = nullptr; // owning module, null = host/test caller
    // SAM-174 round 2 (review): module_id snapshotted at alloc time, so the
    // leak enumeration never dereferences env after the lock is released
    // (a parallel unload may destroy the environment in between).
    uint64_t owner_module = 0;
    // SAM-174: memory class (dota::MemClass value) + tagged allocation site
    // for the unload leak report. Untagged legacy callers record Plugin/0/0.
    uint8_t mem_class = 4; // dota::MemClass::Plugin
    uint32_t file_hash = 0;
    uint32_t line = 0;
  };
  std::unordered_map<uintptr_t, QuotaAllocRecord> quota_alloc_sizes;
  // SAM-174: dev guard-page blocks (Mem_AllocGuarded). Join the leak
  // ledger and the sweep below, and the quota too (the sz the release heap
  // would charge — a dev over-quota alloc refuses exactly where release
  // would, instead of overrunning invisibly).
  struct GuardedAllocRecord {
    void *base = nullptr; // VirtualAlloc base (page aligned)
    size_t total_bytes = 0;
    size_t user_bytes = 0; // aligned user size (for the 0xDD wipe on free)
    size_t charged_bytes = 0; // quota charge (sz = size ? size : 1)
    CoffEnvironment *env = nullptr;
    // SAM-174 round 2 (review): module_id snapshotted at alloc time, like
    // the quota ledger above (never dereference env after unlock).
    uint64_t owner_module = 0;
    // SAM-174 round 1 (review): tagged allocation site, like the quota
    // ledger (untagged Mem_AllocGuarded records 0/0).
    uint32_t file_hash = 0;
    uint32_t line = 0;
  };
  std::unordered_map<uintptr_t, GuardedAllocRecord> guarded_allocs;
  // Global heap bytes/live-block counts per dota::MemClass value.
  // Updated under mtx next to quota_alloc_sizes; read via Mem_ClassStats.
  // Arena classes (Frame/Tick) do NOT accumulate here: bump bytes live in
  // arena_half_class_* above and are summed at read time.
  size_t mem_class_bytes[kMemClassCount] = {};
  size_t mem_class_count[kMemClassCount] = {};
  // SAM-174 round 1 (+round 3 bump split): the same split per owning
  // module (key = module_id, 0 = host/test caller). Heap (quota + guarded)
  // bytes are attributed here; live bump-arena bytes per module live in the
  // ArenaEnvUse::class_* slots of both halves (active + grace, the same
  // window as the global read) and die with the slot on flip/reset/sweep.
  // env-null (host/test) bump traffic is never recorded and stays
  // global-only. Read via Mem_ModuleClassStats; drained on free/sweep next
  // to the global arrays.
  struct ModuleClassUsage {
    size_t bytes[kMemClassCount] = {};
    size_t count[kMemClassCount] = {};
  };
  std::unordered_map<uint64_t, ModuleClassUsage> mem_class_by_module;
  // What: add one heap allocation to the global + per-module class ledgers.
  // Caller holds g_Ind.mtx (both maps live under it).
  void AddClassUsage(CoffEnvironment *env, uint8_t cls, size_t bytes) {
    if (cls >= kMemClassCount)
      return;
    mem_class_bytes[cls] += bytes;
    mem_class_count[cls] += 1;
    const uint64_t owner = env != nullptr ? env->module_id : 0;
    ModuleClassUsage &u = mem_class_by_module[owner];
    u.bytes[cls] += bytes;
    u.count[cls] += 1;
  }
  // What: drop one heap allocation from the global + per-module ledgers.
  // Caller holds g_Ind.mtx; saturates instead of underflowing on drift.
  void RemoveClassUsage(CoffEnvironment *env, uint8_t cls, size_t bytes) {
    if (cls >= kMemClassCount)
      return;
    size_t &b = mem_class_bytes[cls];
    b = b >= bytes ? b - bytes : 0;
    size_t &c = mem_class_count[cls];
    c = c > 0 ? c - 1 : 0;
    const uint64_t owner = env != nullptr ? env->module_id : 0;
    auto it = mem_class_by_module.find(owner);
    if (it == mem_class_by_module.end())
      return;
    size_t &mb = it->second.bytes[cls];
    mb = mb >= bytes ? mb - bytes : 0;
    size_t &mc = it->second.count[cls];
    mc = mc > 0 ? mc - 1 : 0;
  }
  // SAM-174 round 2: per-tick handle->pointer cache counters for the B0-8
  // gate (repeat access within a tick costs one load). The hot path loads
  // this flag once per access and counts only while armed via
  // Entity_CacheStatsArm, so the release hot path pays one predictable
  // branch instead of atomic RMWs. Read via Entity_CacheStats.
  std::atomic<bool> entity_cache_stats_armed{false};
  std::atomic<uint64_t> entity_cache_hits{0};
  std::atomic<uint64_t> entity_cache_misses{0};

  // SAM-162: staging-черновик колонок (заполняет RebuildSoACacheLocked).
  // Публикуемым хранилищем больше не является: читатели видят только чанки
  // опубликованных версий (см. World_GetSoAView + snap_ring ниже).
  std::vector<dota::Handle> soa_handles;
  std::vector<dota::Vec3> soa_positions;
  std::vector<float> soa_healths;
  std::vector<float> soa_max_healths;
  std::vector<float> soa_manas;
  std::vector<uint8_t> soa_teams;
  std::vector<uint32_t> soa_flags;
  // SAM-162 [R-05 шаг 2]: COW-кольцо версий снимка. Публикует игровой тик
  // через PublishSnapshotLocked (строго граница тика); читатели закрепляют
  // эпохи через Jobs_SnapshotAcquire/Release (пины по тику).
  SnapshotRing snap_ring;
  // SAM-173 [B1-6]: per-cell тики изменений колонок снимка. Обновляются в
  // PublishSnapshotLocked через dota::UpdateColumnTicks (prev — head кольца,
  // cur — staging); индекс — строка cur-снимка. Per-column часы col_lane_ticks
  // повторяют SnapVersion::col_tick (сверка — FN_ASSERT в публикации).
  // Двойной буфер: col_cell_ticks выравнивается под cur, col_prev_cell_ticks
  // хранит тики прошлого тика (под prev); после публикации меняются местами.
  std::vector<uint32_t> col_cell_ticks;
  std::vector<uint32_t> col_prev_cell_ticks;
  uint32_t col_lane_ticks[kSnapColumns]{};

  uint32_t planner_tick = 0;
  std::unordered_map<uint64_t, UnitChannelReservations> planner_claims;
  std::vector<uint64_t> preempted_scopes;

  std::unordered_map<dota::Hash64, VersionedServiceEntry> versioned_services;
  // SAM-191 (Q-30): per-plugin time budgets removed; the field is gone, the
  // verb stays ABI-compatible and is ignored (fixed 250 ms / 3 s policy).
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
// Узлы живут в slab-реестре хоста, никогда в квоте плагина;
// границу COFF пересекают только opaque handle + thunk модуля.
struct RangeBatch;

// SAM-115: узел — единица учёта и ожидания (§2.1). Вместо записи в waits_ —
// state+generation прямо в узле; JobHandle = {индекс узла: 32, generation: 32}.
// Индекс стабилен весь процесс (slab-реестр ниже, память slab не unmap до
// деструктора пула), generation растёт при каждом recycle — устаревший handle
// распознаётся без таблицы, Join2 на завершённую задачу — атомарные загрузки.
// Выравнивание 64: узел целиком на своей кэш-линии, state/generation рядом.
struct alignas(64) JobNode {
  enum class Kind : uint8_t { Single = 0, Range = 1 };
  // Жизненный цикл: 0=queued, 1=running, 2=done, 3=cancelled. Переходы строго
  // вперёд. Пишет исполнитель/дренировщик, читают Join2/helping.
  // Порядок: тело задачи happens-before store(done/cancelled, release) в
  // CompleteSingle/DropNode; Join2 load(acquire) после этого видит и тело, и
  // счётчики. Остальные переходы наблюдают только сам факт.
  static constexpr uint32_t kQueued = 0;
  static constexpr uint32_t kRunning = 1;
  static constexpr uint32_t kDone = 2;
  static constexpr uint32_t kCancelled = 3;
  std::atomic<uint32_t> state{kQueued};
  // Поколение recycle: bump при каждом освобождении (relaxed — узел в этот
  // момент никому не виден; читатели Join2 сверяются толерантно, см. WaitHandle).
  // Никогда не 0 (0 = слот не выдавался, см. handle 0 = kInvalidJob).
  std::atomic<uint32_t> generation{1};
  uint32_t slab_index = 0; // стабильный индекс в реестре (0 = не выдавался)
  Kind kind = Kind::Single;
  void (*fn)(void *ctx) = nullptr;
  void *ctx = nullptr;
  uint8_t inline_state[64]{};
  uint8_t inline_size = 0;
  const volatile uint32_t *stop_flag = nullptr;
  uint64_t owner_token = 0;
  uint64_t scope_id = 0; // scope Jobs_ScopeEnter владельца, 0 = вне scope
  uint64_t wait_id = 0;  // handle задачи (индекс+generation); у Range — тоже
                       // (виден через Jobs_CurrentTask), учёт срезов — по батчу
  uint32_t deadline_tick = 0; // 0 = без дедлайна (тики хоста)
  // Полоса — атомик: читается конкурентно (MaybeBoost по DecodeHandle,
  // urgent-peek) и пишется держателем узла вне слот-замка (промоция,
  // наследование). Plain-поле здесь было формальным data race.
  std::atomic<uint8_t> lane{1}; // dota::Lane как uint8_t (0=Critical…)
  // SAM-121 (R6): ключи планировщика. enqueue_tick/seq ставятся в SubmitNode
  // (единая точка перед постановкой); интрузивные связи — пока узел в laneq_.
  uint32_t enqueue_tick = 0;
  uint64_t enqueue_seq = 0;
  JobNode *sched_next = nullptr;
  JobNode *sched_prev = nullptr;
  // Точный admission на (owner, полоса): резерв держится, пока узел в любой
  // очереди (laneq_ или деке); снимается ровно один раз при выходе из очереди,
  // переносится при смене полосы (промоция/наследование). adm_lane — полоса,
  // на которую посчитан резерв.
  uint8_t adm_lane = 1;
  bool adm_reserved = false;
  // Исходная полоса на submit (база наследования и возврата Unboost).
  // Пишется один раз до публикации узла, читается после — plain достаточно.
  uint8_t orig_lane = 1;
  // Донация приоритета от ждущих (SAM-163, R-03): минимальная полоса среди
  // доноров, 0xFF = нет. Min-семантика: выигрывает высшая полоса. Липкая:
  // живёт до конца задачи (нужна транзитивным join: поднятый узел донирует
  // дальше свой эффективный приоритет); сбрасывается в ResetPayload и
  // Jobs_UnboostTask. Для узлов в деках воров laneq_-Remove мимо — deque
  // произвольного узла не вынимает, поэтому флаг подхватывается при взятии
  // (RequeueBoosted).
  // Учёт доноров: каждый MaybeBoost добавляет одного (даже без CAS — донор
  // outstanding, пока не Unboost или пока узел не переработан), каждый
  // UnboostTask снимает одного; флаг гаснет только на нуле. Поэтому один
  // unlock при нескольких вейтерах чужие донации не стирает. Несбалансированные
  // MaybeBoost (host-Join2 никогда не Unboost) держат флаг до переработки
  // узла — безопасное направление (повышенный приоритет, не инверсия).
  std::atomic<uint8_t> boost_lane{0xFF};
  std::atomic<uint32_t> boost_donors{0};
  // Эффективная полоса узла: своя или донированная (минимальная).
  uint8_t EffLane() const noexcept {
    const uint8_t d = boost_lane.load(std::memory_order_relaxed);
    const uint8_t l = lane.load(std::memory_order_relaxed);
    return d < l ? d : l;
  }
  // Kind::Range: полуинтервал [range_lo, range_hi), батч для учёта.
  void (*range_fn)(void *ctx, uint32_t idx) = nullptr;
  void *range_ctx = nullptr;
  uint32_t range_lo = 0;
  uint32_t range_hi = 0;
  RangeBatch *batch = nullptr;
  uint64_t enqueue_ns = 0; // возраст для диагностики in-flight
  JobNode *next_free = nullptr; // интрузивный стек freelist/remote (только пока свободен)
  // Учёт in-flight без карт и локов: сырые указатели, захваченные под mtx_ на
  // submit; время жизни — пока узел посчитан (active/inflight > 0 запрещает
  // recycle объекта), сами объекты не unmap до деструктора пула (pool-reuse).
  // owner_gen/scope_gen — эра объекта на момент Attach: Detach декрементирует
  // только при совпадении gen (иначе объект уже recycled/reset — сброс покрыл
  // наш inc, dec пропускается вместо underflow).
  JobScope *scope_ptr = nullptr;
  OwnerState *owner_ptr = nullptr;
  uint64_t owner_gen = 0;
  uint64_t scope_gen = 0;
  NodeCache *home = nullptr; // slab-владелец для remote free (mimalloc-style)

  // Сброс полезной нагрузки для reuse. Вызывается только владельцем свободного
  // узла (нигде не опубликован), поэтому все записи plain/relaxed; state —
  // последним. slab_index/generation/home — identity, сохраняются.
  // inline_state не обнуляется: читается только [0, inline_size), который
  // submitter всегда задаёт заново.
  void ResetPayload() noexcept {
    kind = Kind::Single;
    fn = nullptr;
    ctx = nullptr;
    inline_size = 0;
    stop_flag = nullptr;
    owner_token = 0;
    scope_id = 0;
    wait_id = 0;
    deadline_tick = 0;
    lane.store(1, std::memory_order_relaxed);
    boost_donors.store(0, std::memory_order_relaxed);
    orig_lane = 1;
    enqueue_tick = 0;
    enqueue_seq = 0;
    sched_next = nullptr;
    sched_prev = nullptr;
    adm_lane = 1;
    adm_reserved = false;
    boost_lane.store(0xFF, std::memory_order_relaxed);
    range_fn = nullptr;
    range_ctx = nullptr;
    range_lo = 0;
    range_hi = 0;
    batch = nullptr;
    enqueue_ns = 0;
    next_free = nullptr;
    scope_ptr = nullptr;
    owner_ptr = nullptr;
    owner_gen = 0;
    scope_gen = 0;
    state.store(kQueued, std::memory_order_relaxed);
  }

  // Bump поколения при освобождении; через 0 запрещено (0 = слот не выдавался).
  void BumpGeneration() noexcept {
    uint32_t g =
        generation.load(std::memory_order_relaxed) + 1;
    if (g == 0)
      g = 1;
    generation.store(g, std::memory_order_relaxed);
  }
};

// Учёт in-flight владельца без сканирования очередей: один счётчик на
// owner_token. Inc на submit (быстрый путь через TLS-кэш), dec на
// complete/drop. Quiet (inflight==0 + скан active-слотов) доказывает отсутствие
// и queued, и running узлов владельца: каждый посчитанный узел ровно один раз
// декрементирует. Объект живёт в store хоста и не unmap до деструктора пула
// (pool-reuse после quiet), поэтому сырые указатели из узлов всегда валидны
// для atomic-RMW, а транзиентный inc/dec при epoch-гонке самокорректируется.
struct OwnerState {
  std::atomic<uint32_t> inflight{0};
  std::atomic<uint32_t> cancelled{0}; // 1 = CancelByOwner запрошен (сброс при взятии)
  // SAM-121 (R6): учёт CPU (нс, rdtsc-дельты через калибровку трейса) и
  // просрочек take-time для оверлея (R10) и governor (R5). Сброс — вместе с
  // inflight/cancelled при создании эры (см. ResolveAccountingLocked).
  std::atomic<uint64_t> cpu_ns{0};
  std::atomic<uint64_t> expired{0};
  // SAM-163 (R-03): опоздавшие задачи НЕ отменяются, а выполняются с пометкой.
  // late — число задач, взятых/стартовавших после дедлайна; late_ticks —
  // суммарное опоздание в тиках. Та же эра, что cpu_ns/expired.
  std::atomic<uint64_t> late{0};
  std::atomic<uint64_t> late_ticks{0};
  // SAM-121 (R6, round-1): точный admission на (owner, полоса) — задачи в
  // очередях (laneq_ + деки). Резерв/освобождение — lock-free RMW из
  // SubmitNode/RunRange и выходов из очередей; сброс — при создании эры.
  // Инвариант: queued>0 ⇒ inflight>0 (каждый резерв покрыт Attach), поэтому
  // recycle (только при quiet, inflight==0) застаёт нули.
  std::atomic<uint32_t> queued[3]{0, 0, 0};
  // SAM-147: отказы admission на (owner, полоса) — инкремент в ReserveQueueSlot
  // на холодном пути отказа; сброс — при создании эры, как queued выше.
  std::atomic<uint32_t> rejected[3]{0, 0, 0};
  // Поколение эры владения объектом: бамп при каждом возврате в pool (под
  // mtx_, release). Узел запоминает gen на Attach; Detach декрементирует
  // только при совпадении — поздний Detach после recycle/Shutdown-reset
  // пропускается вместо underflow до UINT32_MAX (сброс уже снял его inc).
  // Порядок: gen-store(release) при возврате happens-before gen-load(acquire)
  // в Detach; сам счётчик живёт своей acq_rel-парой inc/dec.
  std::atomic<uint64_t> gen{1};
};

// Per-thread slab-кэш узлов (mimalloc-style). local — LIFO-стек владельца
// (однопоточный, без атомиков); remote — Treiber-стек чужих освобождений.
// Порядок: чужой пишет next_free ДО CAS-push (release) — узел публикуется этим
// CAS; владелец забирает всё одним exchange (acquire) — единственный
// потребитель, поэтому ABA на pop-all невозможна. Объект кэша создаётся
// лениво на поток и никогда не удаляется (при выходе потока не трогается —
// иначе teardown-order UAF; узлы мёртвого потока не переиспользуются, leak
// bounded): home-указатели in-flight узлов не висят никогда.
struct NodeCache {
  JobNode *local = nullptr;
  std::atomic<JobNode *> remote{nullptr};
  void PushLocal(JobNode *n) noexcept {
    n->next_free = local;
    local = n;
  }
  JobNode *PopLocal() noexcept {
    JobNode *n = local;
    if (n)
      local = n->next_free;
    return n;
  }
  // Чужое освобождение: lock-free MPSC push (порядок — см. выше).
  void RemoteFree(JobNode *n) noexcept {
    JobNode *h = remote.load(std::memory_order_relaxed);
    do {
      n->next_free = h;
    } while (!remote.compare_exchange_weak(h, n, std::memory_order_release,
                                           std::memory_order_relaxed));
  }
  // Забор remote-пачки владельцем; возвращает голову цепочки next_free.
  JobNode *DrainRemote() noexcept {
    return remote.exchange(nullptr, std::memory_order_acquire);
  }
};

// Быстрый путь приписывания scope/owner на submit: single-entry TLS-кэш +
// epoch протокола (см. SubmitNode). Заполняется под mtx_ в ResolveAccounting.
struct SubmitCacheEntry {
  uint64_t owner = 0;
  uint64_t epoch = 0; // 0 = пуст (struct_epoch_ стартует с 1)
  JobScope *scope = nullptr;
  OwnerState *ostate = nullptr;
};

// Ограниченная lock-free MPMC-очередь на полосу (кольцо Вьюкова).
// Ёмкость — степень двойки (маска вместо деления). Push: проверка места, затем
// резерв через CAS tail; переполнение — false без блокировки (admission, Ф3).
// Публикация: ptr пишется до seq-store(release); потребитель видит узел через
// seq-load(acquire). Pop: чтение head БЕЗ резервирования — пустая очередь
// возвращается сразу (nullptr); захват — CAS head (монотонен, ABA нет); ptr
// читается после выигранного CAS до seq-store (защита от reuse ячейки следующим
// циклом: продюсер цикла h+cap ждёт именно наш seq-store). Push ждёт только
// in-progress операции пиров (bounded число шагов при живых потоках — как
// удержание мьютекса на ~10 нс); pop — строго lock-free (проигравший CAS
// перечитывает свежий head и сходится).
template <size_t kCap> struct VyukovMpmcRing {
  static_assert(kCap >= 2 && (kCap & (kCap - 1)) == 0,
                "ring capacity must be a power of two");
  static constexpr size_t kMask = kCap - 1;
  struct Cell {
    std::atomic<uint64_t> seq{0};
    JobNode *ptr = nullptr;
  };
  VyukovMpmcRing() {
    cells_ = std::make_unique<Cell[]>(kCap);
    for (size_t i = 0; i < kCap; ++i)
      cells_[i].seq.store(static_cast<uint64_t>(i),
                          std::memory_order_relaxed);
  }
  VyukovMpmcRing(const VyukovMpmcRing &) = delete;
  VyukovMpmcRing &operator=(const VyukovMpmcRing &) = delete;

  bool Push(JobNode *n) noexcept {
    uint64_t t = tail_.load(std::memory_order_relaxed);
    for (;;) {
      const uint64_t h = head_.load(std::memory_order_acquire);
      // Знаковое сравнение: head/tail монотонны, разлёт < 2^63 всегда.
      if (static_cast<int64_t>(t - h) >= static_cast<int64_t>(kCap))
        return false; // полно — отказ без блокировки
      if (tail_.compare_exchange_weak(t, t + 1, std::memory_order_acq_rel,
                                      std::memory_order_relaxed))
        break;
      // Проигрыш CAS — чужой резерв: перечитать head, перепроверить место.
    }
    Cell &c = cells_[t & kMask];
    // Ячейка освобождена потребителем цикла t-cap строго до нашего резерва
    // (проверка места выше: head > t-cap означает, что pop t-cap взят в работу
    // и завершится за bounded шагов); ждём свой seq паузой вместо голодания.
    while (c.seq.load(std::memory_order_acquire) != t)
      YieldProcessor();
    c.ptr = n; // наша ячейка (резерв выигран): конкурентов-писателей нет
    c.seq.store(t + 1, std::memory_order_release); // публикация потребителям
    return true;
  }

  JobNode *Pop() noexcept {
    uint64_t h = head_.load(std::memory_order_relaxed);
    for (;;) {
      Cell &c = cells_[h & kMask];
      // seq == h+1 ⟺ продюсер опубликовал узел (release-пара с нашим acquire).
      // Иначе пусто (или публикация in-progress — тоже пусто: резервирования
      // нет, узел заберёт следующий вызов, дыр в порядке head не остаётся).
      if (c.seq.load(std::memory_order_acquire) != h + 1)
        return nullptr;
      if (head_.compare_exchange_weak(h, h + 1, std::memory_order_acq_rel,
                                      std::memory_order_relaxed))
        break;
      // Проигрыш CAS — узел забрал конкурент: перечитать свежий head.
    }
    Cell &c = cells_[h & kMask];
    JobNode *n = c.ptr; // наш захват: писателей нет (см. выше)
    c.seq.store(h + kCap, std::memory_order_release); // слот — циклу h+cap
    return n;
  }

  // Парковочный handshake читает хвост/голову здесь: acquire-пара к
  // release-публикации push (резерв tail + seq-store узла), иначе на ARM сон
  // мог бы пропустить уже опубликованную работу (на x86 стабилизируется TSO).
  bool Empty() const noexcept {
    const int64_t d =
        static_cast<int64_t>(tail_.load(std::memory_order_acquire) -
                             head_.load(std::memory_order_acquire));
    return d <= 0;
  }

  int64_t SizeApprox() const noexcept {
    const int64_t d =
        static_cast<int64_t>(tail_.load(std::memory_order_acquire) -
                             head_.load(std::memory_order_acquire));
    return d > 0 ? d : 0;
  }

private:
  std::unique_ptr<Cell[]> cells_;
  alignas(64) std::atomic<uint64_t> head_{0};
  alignas(64) std::atomic<uint64_t> tail_{0};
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
  // SAM-163 (R-03): опоздание считается раз на ParallelFor-вызов, а не на
  // срез — первый опоздавший срез ставит флаг, остальные пропускают MarkLate.
  std::atomic<uint32_t> late_reported{0};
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

// Chase-Lev deque (single owner, multi thieves), ограниченный буфер с ростом:
// PushBottom/PopBottom — владелец (LIFO), Steal — воры с холодного конца
// (FIFO, CAS по top: вор забирает самую старую задачу — «кража с хвоста»,
// владелец продолжает самую свежую). Переполнение PushBottom на предельной
// ёмкости возвращает false — вызывающий маршрутизирует узел в laneq_
// (RouteNode: потерь задач нет и без роста).
// Рост — только владелец внутри PushBottom (удвоение до kMaxCap): воры видят
// кольцо через acquire-загрузку указателя, публикация нового кольца —
// store(release) после копирования занятого отрезка; старые кольца живут в
// retired_ до разрушения дека (воркеры уже остановлены — висячих читателей
// нет). Копируются только значения указателей [top, bottom): гонка с вором,
// выигравшим CAS по top на копируемый слот, безопасна, пока вор читает слот
// из того же кольца, что покрывает его снимок индексов. Смена кольца между
// загрузками вора этому протоколу не покрывается (индекс за пределами
// скопированного окна алиасится по старой маске на исполненный слот) —
// поэтому Steal перечитывает published_ после снимка top_/bottom_ и при смене
// кольца повторяет попытку со свежим видом, а не читает по устаревшей маске.
// Порядки: слоты — relaxed (упорядочены парой top_/bottom_), публикация
// кольца/индексов — release/acquire, гонка последнего элемента — seq_cst
// (классика Chase-Lev: Dekker-пара PopBottom/Steal).
class ChaseLevDeque {
  struct Ring {
    std::atomic<JobNode *> *slots = nullptr;
    int64_t cap = 0;
    int64_t mask = 0;
    ~Ring() { delete[] slots; }
  };
  static constexpr int64_t kInitCap = 2048;
  static constexpr int64_t kMaxCap = 65536;
  // Текущее кольцо (только владелец) + опубликованный вид для воров.
  std::unique_ptr<Ring> owner_;
  // Отставшие кольца: живут до разрушения дека (воркеры к этому моменту уже
  // остановлены — висячих читателей нет). Верхняя граница памяти на дек:
  // живое кольцо ≤ kMaxCap слотов + сумма retired_ (геометрический ряд
  // удвоений ≤ kMaxCap) — итого ≤ 2×65536×8 Б ≈ 1 МБ на воркер в пике.
  // Ужимание не делаем сознательно: shrink потребовал бы эпох/хазардов на
  // горячем пути воров; пик держится до рестарта пула.
  std::vector<std::unique_ptr<Ring>> retired_;
  std::atomic<Ring *> published_{nullptr};
  alignas(64) std::atomic<int64_t> top_{0};
  alignas(64) std::atomic<int64_t> bottom_{0};

  // Удвоение кольца под владельца. Копирование — только занятый отрезок
  // [t, b): индексы монотонны, маска нового кольца уже применена.
  // Возвращает false на предельной ёмкости или отказе аллокации (nothrow —
  // без исключений на горячем пути, иначе throw улетел бы через плагинный
  // /EHs-c- кадр в terminate): вызывающий идёт в laneq_.
  // Порядок — строго: сначала nothrow-резерв retired_ (единственная операция,
  // способная бросить), затем сборка нового кольца в локалах, публикация —
  // последней. Инвариант: published_ всегда указывает на живое кольцо
  // (владелец либо retired_), висячих указателей нет.
  // Рост — холодный путь (аллокация); steady-state остаётся lock-free.
  bool Grow(int64_t t, int64_t b) noexcept {
    Ring *old = owner_.get();
    if (!old || old->cap >= kMaxCap)
      return false;
    // Резерв места под старое кольцо до любых видимых изменений: успех =
    // push_back ниже не переаллоцирует и не бросит. Неудача — тихий false.
    try {
      retired_.reserve(retired_.size() + 1);
    } catch (...) {
      return false;
    }
    int64_t fresh_cap = old->cap * 2;
    if (fresh_cap > kMaxCap)
      fresh_cap = kMaxCap;
    auto *fresh_slots =
        new (std::nothrow) std::atomic<JobNode *>[static_cast<size_t>(fresh_cap)]();
    if (!fresh_slots)
      return false;
    const int64_t fresh_mask = fresh_cap - 1;
    for (int64_t i = t; i < b; ++i)
      fresh_slots[static_cast<size_t>(i & fresh_mask)].store(
          old->slots[static_cast<size_t>(i & old->mask)].load(
              std::memory_order_relaxed),
          std::memory_order_relaxed);
    auto *fresh = new (std::nothrow) Ring();
    if (!fresh) {
      delete[] fresh_slots;
      return false;
    }
    fresh->slots = fresh_slots;
    fresh->cap = fresh_cap;
    fresh->mask = fresh_mask;
    // Всё готово и зарезервировано: увозим старое кольцо в retired_, затем
    // публикация release — последней операцией. push_back не бросает
    // (ёмкость зарезервирована, move unique_ptr noexcept); страховка ниже
    // порядок не меняет — published_ ещё старое. Воры, подхватившие новое
    // кольцо через acquire, видят и слоты, и (cap, mask) — всё записано до
    // этой точки (sequenced-before).
    try {
      retired_.push_back(std::move(owner_));
    } catch (...) {
      delete fresh;
      return false;
    }
    owner_.reset(fresh);
    published_.store(fresh, std::memory_order_release);
    return true;
  }

public:
  ChaseLevDeque() noexcept {
    Ring *r = new (std::nothrow) Ring();
    if (r) {
      r->slots =
          new (std::nothrow) std::atomic<JobNode *>[static_cast<size_t>(kInitCap)]();
      if (r->slots) {
        r->cap = kInitCap;
        r->mask = kInitCap - 1;
      }
      // Частичная конструкция без слотов (OOM) — тоже публикуем: PushBottom /
      // Steal / PopBottom проверяют slots на null и честно отказывают
      // (потерь нет — вызывающий уходит в laneq_).
      owner_.reset(r);
      // Публикация до старта воркеров (конкуренции ещё нет): relaxed достаточно.
      published_.store(r, std::memory_order_relaxed);
    }
    // r == nullptr (OOM в конструкторе): все операции — честный отказ,
    // как OOM в Grow.
  }

  bool PushBottom(JobNode *n) {
    Ring *r = owner_.get();
    if (!r || !r->slots)
      return false;
    const int64_t b = bottom_.load(std::memory_order_relaxed);
    // acquire: full-проверка видит последний успешный steal (top bump).
    const int64_t t = top_.load(std::memory_order_acquire);
    if (b - t >= r->cap) {
      if (!Grow(t, b))
        return false;
      r = owner_.get();
    }
    r->slots[static_cast<size_t>(b & r->mask)].store(n, std::memory_order_relaxed);
    // release: слот виден ворам раньше, чем индекс (пара к acquire в Steal).
    bottom_.store(b + 1, std::memory_order_release);
    return true;
  }
  JobNode *PopBottom() {
    Ring *r = published_.load(std::memory_order_acquire);
    if (!r || !r->slots)
      return nullptr;
    int64_t b = bottom_.load(std::memory_order_relaxed) - 1;
    bottom_.store(b, std::memory_order_seq_cst);
    const int64_t t = top_.load(std::memory_order_seq_cst);
    if (t <= b) {
      JobNode *n = r->slots[static_cast<size_t>(b & r->mask)].load(std::memory_order_relaxed);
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
    // acquire кольца: слоты, записанные владельцем до bottom-store(release)
    // и до publish-store(release) при росте, видны через эту загрузку.
    // Кольцо перечитывается после снимка индексов: Grow между загрузками
    // делает маску/слоты r устаревшими — индекс t за пределами скопированного
    // окна алиасился бы по старой маске на уже исполненный (и, возможно,
    // переиспользованный slab-пулом) слот, CAS по живому top_ прошёл бы, а
    // задача нового кольца под индексом t потерялась бы. При смене кольца
    // попытка повторяется со свежим видом (ростов за жизнь дека — не более
    // пяти удвоений 2048→65536, цикл практически одноходовой); вызывающие
    // циклы опроса (TryStealFiltered/HelpOnce/дренаж) nullptr переносят.
    for (;;) {
      Ring *r = published_.load(std::memory_order_acquire);
      if (!r || !r->slots)
        return nullptr;
      const int64_t t = top_.load(std::memory_order_acquire);
      const int64_t b = bottom_.load(std::memory_order_acquire);
      if (t >= b)
        return nullptr;
      // Ревалидация: кольцо должно быть тем же, что покрывает снимок [t, b).
      // Grow после этой точки безопасен: слот t либо скопирован в новое
      // кольцо (дубликат исключается самим CAS по top_), либо t устарел и
      // CAS проиграет.
      if (published_.load(std::memory_order_acquire) != r)
        continue;
      JobNode *n =
          r->slots[static_cast<size_t>(t & r->mask)].load(std::memory_order_relaxed);
      int64_t expect = t;
      if (!top_.compare_exchange_strong(expect, t + 1, std::memory_order_seq_cst,
                                        std::memory_order_relaxed)) {
        return nullptr;
      }
      return n;
    }
  }
  // Диагностический gauge (может врать под гонкой; точен в покое).
  // Тот же парковочный предикат, что кольца выше: acquire, а не relaxed.
  int64_t SizeApprox() const {
    const int64_t d = bottom_.load(std::memory_order_acquire) -
                      top_.load(std::memory_order_acquire);
    return d > 0 ? d : 0;
  }
  // SAM-115: сканы CountOwned/CountScope удалены — покой дренировщика
  // доказывается атомарными счётчиками in-flight (OwnerState/JobScope.active),
  // а не обходом деков под mtx_.
};

// SAM-115: JobWait удалён — ожидание встроено в узел (state+generation).
// Несоединённые handle не держат ресурсов: узел просто переиспользуется,
// устаревший handle распознаётся по generation и считается завершённым.

// Structured scope модуля (Jobs_ScopeEnter/Exit): stop_requested — мягкий
// (кооперативный, виден в Jobs_YieldNow), счётчик active — жёсткий учёт.
struct JobScope {
  uint64_t id = 0;
  uint64_t owner_token = 0;
  std::atomic<uint32_t> stop_requested{0};
  std::atomic<uint32_t> active{0};
  // Поколение эры — как OwnerState::gen: бамп при возврате в scope_pool_.
  // Detach сверяет scope_gen узла и декрементирует только свою эру.
  std::atomic<uint64_t> gen{1};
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
  // Handle узла (индекс+generation, уникален на пул, у Range — тоже);
  // 0 — нет узла (main-tick, ParallelFor-срезы вызывающего). Поле
  // диагностическое: снятие exec идёт по active-слоту потока, а не по ключу.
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
  // SAM-127: field name for the in-game inspector (the hash key is not
  // reversible, so the name is stored alongside the meta).
  std::string name;
};

struct DynamicClassMeta {
  const void *class_info = nullptr;
  std::string name;
  std::string module_name;
  dota::Hash32 name_hash = 0;
  int32_t size_of = 0;
  std::unordered_set<dota::Hash32> ancestor_hashes;
  std::unordered_map<dota::Hash32, DynamicFieldMeta> fields;
  // SAM-127: direct + transitive base class names (insertion order) for the
  // entity inspector; capped during construction.
  std::vector<std::string> base_names;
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
// SAM-178 (K-11): serializes every register check+write sequence (plain and
// versioned) against Service_QueryVersioned. Taken outermost, never nested
// inside other locks: versioned register/query paths take it first, the
// unversioned query takes only g_ServiceMtx (the unversioned write holds it).
// This closes the race where two concurrent registers left the versioned and
// unversioned tables disagreeing, and the one where a query between the two
// writes saw a hybrid of new unversioned + old versioned rows.
extern std::mutex g_ServiceRegMtx;
// SAM-159: every service has an owner (K-06). Owner 0 = host defaults that
// survive unload; plugin services are removed with their PluginProcess.
struct ServiceEntry {
  const void *api_table = nullptr;
  uint64_t owner_module_id = 0;
};
extern std::unordered_map<dota::Hash64, ServiceEntry> g_Services;
// SAM-178 (K-11): unversioned-table half of a registration. Resolves the
// caller owner (DLL/manual-map override, else calling COFF module, else 0),
// refuses a LIVE other owner's id, evicts a dead owner's stale entry (owner 0
// is never dead), creates the kernel Service object BEFORE the map insert and
// writes the entry. Requires g_ServiceRegMtx AND g_ServiceMtx held by the
// caller; the Create-before-insert order is what makes the LiveCount liveness
// check sound (a live owner always has its kernel object before its map entry
// becomes visible, so no racing register can mistake it for dead).
// Returns false with the tables untouched on refusal; *out_owner always
// receives the resolved owner. Implemented in kernel_process.cpp.
bool RegisterServiceEntryLocked(dota::Hash64 service_id, const void *api_table,
                                uint64_t *out_owner);
// Owner attribution shared by the plain and versioned register (see above).
// Implemented in kernel_process.cpp.
uint64_t ResolveServiceOwner(CoffEnvironment **out_env);
// Read-only refusal test for the unversioned table (requires g_ServiceMtx):
// true when a live other owner holds service_id. Implemented in
// kernel_process.cpp.
bool IsServiceIdHeldByLiveOwnerLocked(dota::Hash64 service_id, uint64_t owner);
// Unchecked write half (requires g_ServiceMtx, refusal checks passed):
// evicts a dead owner's stale entry, creates the kernel object, inserts.
// Implemented in kernel_process.cpp.
void WriteServiceEntryLocked(dota::Hash64 service_id, const void *api_table,
                             uint64_t owner, CoffEnvironment *owner_env);
// SAM-159: removes every service owned by module_id (unload path, K-06).
// Owner 0 (host defaults) is never removed. Implemented in kernel_process.cpp.
// SAM-178: erases g_Services AND IndustrialState::versioned_services (kept in
// lockstep: every versioned register writes both tables), one OnServiceLost
// per lost id so consumers observe the loss and their next Query returns null.
void Service_UnregisterByOwner(uint64_t owner_module_id);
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
// SAM-217: overlay gate (complete OmniRuntimeState + g_Omni visible here).
// Off = no queued draw commands; per-verb call counters still count attempts.
inline void RenderTelemetryState::Record(const RenderCommandRecord &rec) {
  total_calls.fetch_add(1, std::memory_order_relaxed);
  if (!g_Omni.debug_overlays_enabled.load(std::memory_order_relaxed))
    return;
  std::lock_guard<std::mutex> lock(mtx);
  if (commands.size() >= kMaxRecorded) {
    commands.pop_front();
  }
  commands.push_back(rec);
}
extern IndustrialState g_Ind;
extern std::atomic<bool> g_InDllDetach;
extern std::atomic<bool> g_HostProcessTerminating;
extern thread_local uint8_t *tl_WorkerScratchPtr;
extern thread_local size_t tl_WorkerOffset;
extern thread_local bool tl_InWorkerThread;
extern thread_local uint64_t tl_CurrentOwner;
// SAM-164: last worker-thread level-guard trip (observe-only diagnostics).
extern std::mutex g_WorkerMutationMtx;
extern char g_WorkerMutationLast[192];
extern std::uint64_t g_WorkerMutationTrips;
// SAM-164: last import-denial reason (ModuleApiProcByName E1007).
extern std::mutex g_ImportDenyMtx;
extern char g_ImportDenyLast[256];
// SAM-57: индекс воркера пула (-1 вне пула) и исполняемый узел (YieldNow).
extern thread_local int tl_WorkerIndex;
extern thread_local JobNode *tl_CurrentNode;
// SAM-115: per-thread slab-кэш узлов (ленивый, при выходе потока не трогается —
// иначе teardown-order UAF; см. schema_bridge.cpp); single-entry кэш учёта
// submit; LIFO-стек active-слотов.
extern thread_local NodeCache *tl_NodeCache;
extern thread_local SubmitCacheEntry tl_SubmitCache;
extern thread_local uint16_t tl_ActiveSlotStack[16];
extern thread_local uint8_t tl_ActiveSlotDepth;
// SAM-121 (R6): причина последнего отказа Spawn/LaneSubmit — на поток
// вызывающего. Хост хранит в своём TLS, плагин свой TLS не использует.
extern thread_local uint8_t tl_LastReject;
// SAM-163 (R-02): полоса текущей подписки (EventBus::Publish ставит вокруг
// вызова колбэка, см. SubLaneForPriority); 0xFF — вне подписки. Inherit
// резолвится в неё, когда спавн идёт не из задачи пула. Хост хранит в своём
// TLS, плагин свой TLS не использует.
extern thread_local uint8_t tl_SubLane;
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
extern FeedRing<dota::PingEventAbi> g_FeedPing;
extern FeedRing<dota::SoundEventAbi> g_FeedSound;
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
void PublishSnapshotLocked(); // staging -> COW-кольцо, только граница тика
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
// publish_ring=true — только с границы тика (BeginTick). Мок-мутации сцены
// перестраивают лишь staging; иначе каждый спавн клал бы версию в кольцо.
void SyncRuntimeFromMockLocked(bool publish_ring = false); // L2781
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
void FeedPushPing(const dota::PingEventAbi &ev);
void FeedPushSound(const dota::SoundEventAbi &ev);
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
void *QuotaAllocTaggedForEnv(CoffEnvironment *env, size_t size, size_t align,
                             uint8_t mem_class, uint32_t file_hash,
                             uint32_t line) noexcept; // SAM-174
// SAM-174 round 1: power-of-two align normalization shared by the quota
// heap, the guard-page allocator and the tagged bump arena (single rule:
// at least pointer-sized, rounded up to a power of two).
size_t NormalizePowerOfTwoAlign(size_t align) noexcept;
void QuotaFreeForEnv(CoffEnvironment *env_hint, void *ptr, size_t size,
                     size_t /*align*/) noexcept;         // L5559
// SAM-174 round 2: single guarded-span drain shared by Mem_FreeGuarded,
// QuotaFreeForEnv (cross-guard) and Mem_Free. Erases the ledger record with
// its per-module accounting, debug-wipes the user range and releases the
// VirtualAlloc span. True when ptr was a live guarded block.
bool FreeGuardedIfPresent(void *ptr) noexcept;
size_t QuotaAllocSize(const void *ptr) noexcept;         // L5593
void SweepQuotaForModule(CoffEnvironment *env) noexcept; // L5603
// SAM-118: saturating credit of a module's arena footprint. Caller holds
// g_Ind.mtx (the maps above live under it); the atomic itself is exact
// under contention via CAS, mirroring QuotaFreeForEnv.
void CreditArenaEnvLocked(CoffEnvironment *env, size_t bytes) noexcept;
void FrameTickArm() noexcept;   // SAM-118: flip arena halves, arm tick counter
void FrameTickDisarm() noexcept;// SAM-118: freeze tick counter into last
bool CancelJobsByOwner(uint64_t owner_token) noexcept;   // L5629
void ClearMenuWidgetsForModule(
    uint64_t module_id, const std::vector<uint64_t> &ids) noexcept; // L5636
void UninterceptNetForModule(
    const std::vector<uint64_t> &ids) noexcept; // L5677

// HostJobSystem with its inline methods (moved verbatim).
// Method bodies see the externs/declarations above.
// moved verbatim: schema_bridge.cpp:924-1405
class HostJobSystem {
  // SAM-57: work-stealing пул (§6.1): 4–10 воркеров (игровой поток вне пула),
  // у каждого Chase-Lev deque (owner LIFO / steal FIFO), очереди трёх полос —
  // шардированный планировщик R6 поверх структур R2 (см. laneq_ и
  // job_scheduler.hpp).
  // SAM-115: горячий путь без mtx_ и аллокаций (§2.1): per-thread slab-кэши
  // узлов, ожидание в узле (state+generation), покой — атомарные счётчики
  // in-flight. mtx_ остался только холодным путям (старт/стоп пула,
  // scope/owner-реестры, снапшоты).
  // SAM-116 (§2.2): парковка — WaitOnAddress на слове анонсов (futex-семантика
  // без мьютекса), ищут не больше половины воркеров, короткий адаптивный спин,
  // цепное пробуждение. condvar work_cv_ удалён; остались join_cv_ (Join2),
  // cancel_cv_ (дренировщик) и done_cv батчей (shutdown/дрен scope/owner).
  // SAM-121: очереди полос — шардированный планировщик поверх структур R2:
  // Critical — глобальный EDF по deadline_tick (см. laneq_ и job_scheduler.hpp),
  // Default/Background — DRR между шардами owner; admission — точный, на
  // (owner, полоса) в OwnerState::queued (см. ReserveQueueSlot); старение
  // Background — тик-гейтованный свип в голову Default + ограниченная инверсия
  // PopTop (≤ K+1 тиков при любом потоке Critical).
  static constexpr uint32_t kMinWorkers = 4;
  static constexpr uint32_t kMaxWorkers = 10;
  static constexpr int kStealTries = 4;
  // Адаптивный спин поиска (§2.2): раунд = полный опрос (3 кольца + свой дек +
  // до 4 краж, ~0.1–0.2 мкс) с экспоненциальной паузой YieldProcessor 1..64,
  // с kSearchYieldFromRound — SwitchToThread вместо паузы. Суммарно несколько
  // микросекунд: жёсткий потолок kSpinBudgetNs; точные цифры — [owner-check]
  // бенчмарком SAM-111 wake_parked_pool на реальной машине.
  static constexpr uint32_t kSearchSpinRounds = 16;
  static constexpr uint32_t kSearchYieldFromRound = 10;
  static constexpr uint32_t kMaxSearchPause = 64;
  static constexpr uint64_t kSpinBudgetNs = 5000;
  // Страховка живости сна: WaitOnAddress с таймаутом вместо INFINITE — предел
  // теоретической потери пробуждения (см. доказательство у announce_). Цена —
  // перепроверка очередей раз в 5 мс на спящего воркера (~десятки нс, ~0.002%
  // CPU), тест простоя (§QA) проходит с запасом.
  static constexpr uint32_t kParkRevalidateMs = 5;
  static constexpr uint64_t kScopeDrainTimeoutNs = 10'000'000'000ULL;
  // Таймаут owner-дренирования (§6.4 Р7): тот же бюджет, что у scope —
  // зависший owner без scope не блокирует reload/unload навсегда.
  static constexpr uint64_t kOwnerDrainTimeoutNs = 10'000'000'000ULL;
  static constexpr uint64_t kDrainDiagThresholdNs = 500'000'000ULL;
  // SAM-115: ёмкость lock-free injector на полосу (§2.1). SAM-121: кольца
  // заменены шардами планировщика; константа оставлена как дефолт лимита
  // admission (sched_max_queued_) — тот же порядок величины.
  static constexpr size_t kInjectorCap = 4096;
  // Slab-реестр узлов: 64 узла на slab, до 1024 slab (65536 узлов).
  static constexpr uint32_t kNodeSlabSize = 64;
  static constexpr uint32_t kMaxNodeSlabs = 1024;
  static constexpr uint32_t kMaxNodes = kNodeSlabSize * kMaxNodeSlabs;
  // Active-слоты вместо active_execs_: claim через CAS, стек глубины 16 на поток.
  static constexpr size_t kMaxActiveSlots = 256;
  static constexpr uint16_t kNoSlot = 0xFFFF;

  // Исход SubmitNode: kOk — handle валиден (узел посчитан и поставлен);
  // kRefused — узел НЕ поставлен и НЕ посчитан (вызывающий владеет узлом:
  // FreeNode/инлайн); kVoided — узел УЖЕ поставлен, но Shutdown-окно закрылось:
  // assist под mtx_ снял его из очередей и учёл (Credit/Detach/Abandon),
  // вызывающий узлом НЕ владеет и handle не выдаёт (инлайн без повторного
  // учёта для Range, инлайн для Single, отказ для Spawn).
  enum class SubmitResult : uint8_t { kOk, kRefused, kVoided };

  mutable std::mutex mtx_;
  std::condition_variable cancel_cv_;
  std::vector<std::thread> workers_;
  std::vector<std::unique_ptr<ChaseLevDeque>> deques_;
  // SAM-116 (§2.2): searching-парковка на futex-слове анонсов.
  // searching_ — сколько воркеров сейчас ищут (спин); одновременно ищут не
  // больше MaxSearchers() = ceil(N/2), остальные сразу паркуются.
  // parked_ — сколько воркеров спит на announce_ (атомик вместо счёта под
  // mtx_: submit-путь больше не берёт лок ради решения о побудке).
  std::atomic<uint32_t> searching_{0};
  std::atomic<uint32_t> parked_{0};
  // Слово анонсов для WaitOnAddress/WakeByAddressSingle: bump на КАЖДУЮ
  // публикацию (submit и цепное пробуждение) и на WakeAll (shutdown/дрени).
  // Доказательство отсутствия потерянного пробуждения (порядок — ключевой).
  // Submit: push узла (release-публикация laneq_/дека) → announce_.fetch_add
  // (acq_rel) → чтение searching_/parked_ (acquire) → WakeByAddressSingle
  // только если searching_==0 && parked_>0. Bump безусловен: он же страхует
  // пропущенный wake (см. ниже) ценой одного fetch_add на submit.
  // Воркер: searching_-- (release, конец спина) → parked_++ → cur =
  // announce_.load(acquire) → перепроверка очередей (acquire-чтения laneq_ и
  // деков) → WaitOnAddress(&announce_, cur); тот же цикл — при ревалидации.
  // Почему потеря невозможна. Спящий воркер: ядро атомарно сверяет *announce
  // с cur и лишь затем блокирует. Submit делает fetch_add СТРОГО до WakeSingle
  // (program order), поэтому для спящего либо bump уже виден ядру (mismatch →
  // WaitOnAddress возвращается сразу, воркер перепроверяет и видит узел), либо
  // bump ещё не виден (воркер блокируется, но WakeSingle уже в пути и
  // разбудит его — ядро сериализует Wait и Wake на одном адресе). Это
  // futex-гарантия ядра, а не порядки хоста.
  // Пропущенный wake (submit увидел searching_>0 и не разбудил): в этот момент
  // живёт ищущий воркер — он переопрашивает очереди каждые ~сотни нс ещё ~5
  // мкс (спин ≫ распространение store), т.е. узел подберёт он сам. Уход
  // ищущего в сон идёт через тот же announce-протокол: он читает cur ПОСЛЕ
  // decrement searching_, а submit bump'ает ДО чтения searching_; значит либо
  // cur старше bump'а (mismatch-страховка выше), либо перепроверка воркера
  // happens-before-после push submit'а (транзитивно через release/acquire-пару
  // на announce_: bump(release) → cur-load(acquire) → recheck) и обязана
  // увидеть узел по release/acquire-паре публикации на той же ячейке.
  // Остаточный теоретический зазор (устаревшее чтение searching_ на ~нс +
  // невидимость push/bump в том же окне при последнем submit) ограничен
  // kParkRevalidateMs и снимается любым будущим submit'ом (каждый bump'ает
  // и перепроверяет).
  alignas(64) std::atomic<uint32_t> announce_{0};
  // SAM-121 (R6): планировщик полос поверх структур R2. Индекс = dota::Lane
  // (0=Critical, 1=Default, 2=Background). Каждая полоса — шарды по
  // owner_token с DRR-выборкой (см. job_scheduler.hpp); глобального мьютекса
  // на горячем пути нет (только per-slot spinlocks + атомики).
  std::array<LaneQueue<JobNode>, 3> laneq_;
  // Конфиг хоста R6 (атомики — чтение на горячем пути без локов; запись —
  // холодный путь/тест-хуки; env-значения применяются один раз при старте).
  // aging_k=0 отключает старение и urgent-обслуживание (строгий приоритет
  // полос без ограниченной инверсии).
  std::atomic<uint32_t> sched_aging_k_{8}; // K тиков Background -> Default
  std::atomic<uint32_t> sched_quantum_{1}; // DRR-квант (задач за визит)
  std::atomic<uint32_t> sched_max_queued_{4096}; // admission на (owner, полоса)
  OwnerWeightTable owner_weights_;                // вес задаёт владелец хоста
  // SAM-117: governor кадра (§2.4). Оба флага по умолчанию выключены (решение
  // SAM-104); при выключенных поведение пула идентично прежнему: active_ == N
  // всегда (одна проверка флага на пути), окно Background всегда открыто,
  // метрики не копятся. Создаём N потоков как раньше, меняем только число
  // АКТИВНЫХ (1..N); очередь Critical не трогаем (порядок выборки тот же).
  std::atomic<bool> governor_enabled_{false};
  std::atomic<bool> governor_frame_windows_{false};
  std::atomic<uint32_t> governor_active_{0}; // 0 = пул ещё не стартовал
  std::atomic<uint64_t> governor_window_ns_{kGovFrameWindowNsDefault};
  std::atomic<uint64_t> frame_window_end_ns_{0}; // конец окна Background
  // Окно метрик (нс, сброс каждые window_ticks тиков в GovernorApplyDecision).
  std::atomic<uint64_t> gov_tick_sum_{0};
  std::atomic<uint64_t> gov_cont_sum_{0};
  std::atomic<uint64_t> gov_busy_sum_{0};
  std::atomic<uint32_t> gov_ticks_{0};
  // Длительность прошлого DrainMainTickJobs (ставит дренировщик, забирает тик)
  // и busy-воркеры в tsc (перевод в нс — в GovernorOnTick по калибровке).
  std::atomic<uint64_t> gov_last_drain_ns_{0};
  std::atomic<uint64_t> gov_busy_tsc_{0};
  std::atomic<uint64_t> sched_seq_{1};      // FIFO tie-break EDF (уникален)
  std::atomic<uint64_t> aged_promoted_{0};  // диагностика старений
  std::atomic<uint32_t> anon_queued_[3]{};  // admission для owner 0 (общий)
  std::atomic<uint32_t> anon_rejected_[3]{}; // SAM-147: отказы owner 0
  // SAM-147: счётчики пула для оверлея Perf (холодное чтение) и тестов.
  PoolTraceCounters pool_counters_;
  std::atomic<uint32_t> last_sweep_tick_{0}; // тик-гейт свипа старения
  std::once_flag sched_env_once_;
  // SAM-120: топология CPU (P/E-группы, CCD/L3, EcoQoS, имена, ideal).
  // cpu_topo_/worker_fast_/worker_l3_/worker_fast_ord_ пишутся под mtx_ на
  // старте до создания потоков, далее read-only (join в Shutdown —
  // happens-before рестарта): воркеры чужие слоты читают без локов, гонки
  // нет. worker_ideal_done_: каждый воркер пишет только свой слот (после
  // game_cpu_ready_), читает только свой — гонки нет.
  std::atomic<bool> topology_aware_{true}; // pool.topology_aware (дефолт вкл.)
  std::atomic<bool> topo_explicit_{false}; // ручной SetTopologyAware > env
  CpuTopology cpu_topo_;
  std::vector<char> worker_fast_;    // индекс воркера -> P(1)/E(0)
  // SAM-117: позиция удержания governor (E-воркеры — в хвосте: при снижении
  // active паркуются первыми, т.к. обслуживают Background; индекс 0 всегда
  // быстрый и уходит последним). Пишется под mtx_ до старта, далее read-only.
  std::vector<uint32_t> worker_keep_pos_;
  std::vector<uint8_t> worker_l3_;   // L3 из назначенных наборов (не миграция)
  std::vector<uint32_t> worker_fast_ord_; // порядковый № среди быстрых (ideal)
  std::vector<char> worker_ideal_done_; // отложенный ideal применён (свой слот)
  std::mutex game_cpu_mtx_;
  std::unordered_map<uint32_t, uint32_t> game_cpu_hist_; // cpu_key -> тики
  std::atomic<uint32_t> game_cpu_key_{0}; // снапшот для воркеров без лока
  std::atomic<bool> game_cpu_ready_{false};
  std::deque<MainTickJobItem> main_tick_queue_;
  struct ActiveSlot {
    std::atomic<uint32_t> busy{0}; // 0=свободен, 1=claim (заполнение), 2=жив
    // Сиквенс-лок чтения (чёт=покой): claim делает +1 до и после записи exec,
    // читатель сверяет seq до/после копии и отбрасывает рваное чтение при reuse.
    std::atomic<uint32_t> seq{0};
    ActiveJobExec exec{};
  };
  std::array<ActiveSlot, kMaxActiveSlots> active_slots_{};
  // Join2 без per-handle мьютексов: медленный путь ждёт общий join_cv_ по
  // предикату узла; completion будит только при join_waiters_ > 0 (вне локов).
  std::mutex join_mtx_;
  std::condition_variable join_cv_;
  std::atomic<uint32_t> join_waiters_{0};
  std::atomic<uint32_t> drain_waiters_{0}; // то же для cancel_cv_ дренировщика
  std::unordered_map<uint64_t, JobScope *> scopes_; // scope_id -> scope
  // owner -> стек scope (вершина — текущий; задачи владельца приписываются ей)
  std::unordered_map<uint64_t, std::vector<uint64_t>> owner_scopes_;
  // SAM-162: SnapEntry/snaps_/next_snap_id_ удалены — реестр закреплений
  // живёт в кольце (g_Ind.snap_ring: Acquire/Release по тику, см. ниже).
  // Учёт in-flight владельцев: карта для дренировщика + never-free store/pool.
  std::unordered_map<uint64_t, OwnerState *> owner_states_;
  std::vector<std::unique_ptr<OwnerState>> owner_store_; // владеет всеми
  std::vector<OwnerState *> owner_pool_;                 // свободные (заимств.)
  std::vector<std::unique_ptr<JobScope>> scope_store_;   // владеет всеми
  std::vector<JobScope *> scope_pool_;                   // свободные (заимств.)
  // Epoch структурных изменений scope/owner-реестров: инвалидация TLS-кэшей
  // submit. Бамп под mtx_ на Enter/Exit/Cancel/Shutdown.
  std::atomic<uint64_t> struct_epoch_{1};
  // Slab-реестр узлов: указатели slab публикуются release, память живёт до
  // деструктора пула. Индексы монотонны (без сброса на рестарт — живые
  // TLS-кэши и новые slab не пересекаются). Рост и spill — только под
  // node_mtx_ (холодный путь).
  std::array<std::atomic<JobNode *>, kMaxNodeSlabs> node_slabs_{};
  std::atomic<uint32_t> next_node_index_{1}; // 0 зарезервирован (kInvalidJob)
  std::mutex node_mtx_;
  std::vector<std::unique_ptr<JobNode[]>> node_slab_store_; // владеет памятью
  std::vector<JobNode *> node_spill_; // холодный freelist (выход потоков)
  std::unordered_set<RangeBatch *> live_batches_; // force-finish в Shutdown
  uint64_t next_main_seq_ = 1;
  uint64_t next_scope_id_ = 1;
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
  // SAM-115: started_/worker_count_ — atomic для быстрого пути Spawn
  // (проверка «пул запущен» без mtx_); пишутся под mtx_ на старте/останове.
  std::atomic<bool> started_{false};
  std::atomic<uint32_t> worker_count_{0};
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

public:  // exported through FentanylJobsSetWorkerCount* (dllmain.cpp)
  // Хост-конфигурация N до старта (4–10; дефолт DefaultWorkerCount 4–10).
  // Вне диапазона — false без эффекта. N=1 — только бенч-базлайн §12 через
  // тестовый крюк SetWorkerCountForTest; продовый хост на N<4 не
  // конфигурируется. После старта — false, без эффекта.
  bool SetWorkerCount(uint32_t n) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (started_.load(std::memory_order_acquire))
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
    if (started_.load(std::memory_order_acquire))
      return false;
    if (n < 1 || n > kMaxWorkers)
      return false;
    configured_workers_ = n;
    return true;
  }

private:

  // SAM-120: флаг pool.topology_aware (холодный путь/тесты). Ручная установка
  // побеждает env (как explicit_set у трейса); env перечитывается на каждом
  // старте, пока нет ручной установки — тесты переключают через env+рестарт.
  bool SetTopologyAware(bool on) {
    topo_explicit_.store(true, std::memory_order_relaxed);
    topology_aware_.store(on, std::memory_order_relaxed);
    return true;
  }

  bool WorkerIsFast(uint32_t self) const noexcept {
    if (!topology_aware_.load(std::memory_order_relaxed) ||
        !cpu_topo_.Heterogeneous())
      return true; // однородный CPU или флаг выкл — поведение как до задачи
    return self < worker_fast_.size() ? worker_fast_[self] != 0 : true;
  }

  bool TopologyStealActive() const noexcept {
    return topology_aware_.load(std::memory_order_relaxed) &&
           cpu_topo_.HasL3Groups() && worker_l3_.size() == deques_.size();
  }

  // Только под mtx_, до создания потоков: env (если не explicit), запрос
  // топологии, раскладка воркеров (см. AssignWorkerFastFlags: пропорционально
  // долям P/E с перемежением, не `i % N`) и L3 из назначенных наборов (см.
  // AssignWorkerL3, не снапшот миграции). Далее всё read-only — воркеры
  // чужие слоты читают без синхронизации, гонки нет.
  void ApplyTopologyLocked(uint32_t n) {
    if (!topo_explicit_.load(std::memory_order_relaxed))
      topology_aware_.store(ReadTopologyAwareEnv(), std::memory_order_relaxed);
    cpu_topo_ = topology_aware_.load(std::memory_order_relaxed)
                    ? QuerySystemTopology()
                    : CpuTopology{};
    worker_fast_.assign(n, 1);
    worker_keep_pos_.assign(n, 0);
    worker_l3_.assign(n, 0);
    worker_fast_ord_.assign(n, 0);
    worker_ideal_done_.assign(n, 0);
    if (cpu_topo_.valid) {
      worker_fast_ = AssignWorkerFastFlags(cpu_topo_, n);
      worker_l3_ = AssignWorkerL3(cpu_topo_, worker_fast_);
      uint32_t fast_seen = 0;
      for (uint32_t i = 0; i < n; ++i) {
        if (worker_fast_[i])
          worker_fast_ord_[i] = fast_seen++;
      }
    }
    // Порядок удержания: быстрые (по индексу), затем эффективные — снижение
    // active сначала паркует E-воркеров (Background), быстрый индекс 0 —
    // последний (Critical обслуживается быстрым до конца). Считается ПОСЛЕ
    // AssignWorkerFastFlags: до него worker_fast_ весь 1 и позиция удержания
    // вырождалась бы в индекс.
    {
      uint32_t pos = 0;
      for (uint32_t i = 0; i < n; ++i)
        if (worker_fast_[i])
          worker_keep_pos_[i] = pos++;
      for (uint32_t i = 0; i < n; ++i)
        if (!worker_fast_[i])
          worker_keep_pos_[i] = pos++;
    }
  }

  // Статистика ядра игрового потока (холодный путь тика, под game_cpu_mtx_).
  // Вершина — через MostFrequentCpu (тот же результат, что инкрементный
  // счётчик, без рассинхрона с тестами модуля).
  void NoteGameThreadCpu() {
    const uint32_t key = CurrentCpuKey();
    std::lock_guard<std::mutex> lock(game_cpu_mtx_);
    ++game_cpu_hist_[key];
    game_cpu_key_.store(MostFrequentCpu(game_cpu_hist_),
                        std::memory_order_release);
    game_cpu_ready_.store(true, std::memory_order_release);
  }

  // Отложенный ideal быстрого воркера: статистика игрового ядра обычно готова
  // позже старта воркеров; применяется один раз на холодном пути (парковка/
  // простой опроса), горячий путь — одна проверка флага своего слота.
  // Каждому быстрому воркеру — свой ideal (порядковый № среди быстрых).
  void MaybeApplyIdealOnce(uint32_t self) {
    if (!topology_aware_.load(std::memory_order_relaxed))
      return; // флаг выкл — поведение как до задачи, без новых syscalls
    if (self >= worker_ideal_done_.size() || worker_ideal_done_[self] != 0)
      return;
    if (!game_cpu_ready_.load(std::memory_order_acquire))
      return;
    worker_ideal_done_[self] = 1;
    if (!WorkerIsFast(self))
      return;
    const uint32_t ord =
        (self < worker_fast_ord_.size()) ? worker_fast_ord_[self] : 0;
    const IdealProc ideal =
        ChooseIdealProcessor(true, ord, true,
                             game_cpu_key_.load(std::memory_order_acquire),
                             cpu_topo_);
    if (ideal.found)
      ApplyIdealProcessor(ideal.group, ideal.number);
  }

  // Только под mtx_: НЕ вызывает CalibratePoolTsc (внутри ~50 мс сна —
  // держать её под локом пула нельзя). Каждый вызывающий обязан вызвать
  // CalibratePoolTsc() / EnsurePoolTraceCalibrated() ДО взятия mtx_.
  // Поведение пула не меняется.
  void EnsureStartedLocked() {
    ApplySchedEnvOnce(); // SAM-121: env-конфиг планировщика, один раз
    if (!main_tid_set_) {
      main_tid_ = std::this_thread::get_id();
      main_tid_set_ = true;
    }
    if (started_.load(std::memory_order_acquire) ||
        stopping_.load(std::memory_order_acquire) ||
        g_InDllDetach.load(std::memory_order_acquire)) {
      return;
    }
    HMODULE mod = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                           reinterpret_cast<LPCWSTR>(&GetSchemaBridge), &mod)) {
      self_module_ = mod;
    }
    const uint32_t n = TargetWorkerCountLocked();
    ApplyTopologyLocked(n); // SAM-120: топология до создания потоков
    // SAM-117: governor стартует с полного состава; окно метрик — с нуля.
    governor_active_.store(static_cast<uint32_t>(n), std::memory_order_release);
    gov_tick_sum_.store(0, std::memory_order_relaxed);
    gov_cont_sum_.store(0, std::memory_order_relaxed);
    gov_busy_sum_.store(0, std::memory_order_relaxed);
    gov_ticks_.store(0, std::memory_order_relaxed);
    started_.store(true, std::memory_order_release);
    worker_count_.store(static_cast<uint32_t>(n), std::memory_order_release);
    workers_.reserve(n);
    deques_.reserve(n);
    for (uint32_t i = 0; i < n; ++i) {
      deques_.emplace_back(new ChaseLevDeque());
      workers_.emplace_back([this, i]() { WorkerLoop(i); });
    }
  }

  // Горячий путь аллокатора: свой TLS-кэш → своя remote-пачка → холодный
  // AllocNodeSlow (spill/slab под node_mtx_). Ноль глобальных локов и ноль
  // аллокаций на обычном пути; одна аллокация на поток за весь процесс.
  JobNode *AllocNode() {
    NodeCache *c = tl_NodeCache;
    if (!c) {
      c = new (std::nothrow) NodeCache();
      if (!c)
        return nullptr;
      tl_NodeCache = c; // объект кэша не удаляется (см. schema_bridge.cpp)
    }
    if (JobNode *n = c->PopLocal()) {
      n->ResetPayload();
      return n;
    }
    if (JobNode *batch = c->DrainRemote()) {
      // Пачка remote: первый — вызывающему, остальные — в local.
      JobNode *n = batch;
      batch = n->next_free;
      while (batch) {
        JobNode *nx = batch->next_free;
        c->PushLocal(batch);
        batch = nx;
      }
      n->ResetPayload();
      return n;
    }
    return AllocNodeSlow(c);
  }

  // Холодный путь: spill (abandon/teardown-остатки) → новый slab 64 узла.
  // Всё под node_mtx_; mtx_ пула здесь никогда не берётся (дисциплина порядка
  // локов: mtx_ → node_mtx_ разрешено, обратного пути нет — цикла нет).
  JobNode *AllocNodeSlow(NodeCache *c) {
    std::lock_guard<std::mutex> lock(node_mtx_);
    for (int i = 0; i < 64 && !node_spill_.empty(); ++i) {
      JobNode *n = node_spill_.back();
      node_spill_.pop_back();
      n->home = c; // смена владельца: узел был свободен, гонки нет
      c->PushLocal(n);
    }
    if (JobNode *n = c->PopLocal()) {
      n->ResetPayload();
      return n;
    }
    uint32_t base = next_node_index_.load(std::memory_order_relaxed);
    if (base + kNodeSlabSize > kMaxNodes)
      return nullptr; // реестр полон — admission отказ (kInvalidJob выше)
    auto slab = std::make_unique<JobNode[]>(kNodeSlabSize);
    JobNode *raw = slab.get();
    const uint32_t slab_no = base / kNodeSlabSize;
    for (uint32_t i = 0; i < kNodeSlabSize; ++i) {
      raw[i].slab_index = base + i;
      raw[i].home = c;
      // generation наследован от value-init (=1): слот не выдавался.
      c->PushLocal(&raw[i]);
    }
    node_slabs_[slab_no].store(raw, std::memory_order_release);
    // Публикация slab (release) sequenced-before возврат handle вызывающему;
    // декодер Join2 на том же потоке видит всё, на чужом — через sync вызывающего.
    next_node_index_.store(base + kNodeSlabSize, std::memory_order_release);
    node_slab_store_.push_back(std::move(slab)); // память — до деструктора пула
    JobNode *n = c->PopLocal();
    n->ResetPayload();
    return n;
  }

  // Освобождение без mtx_: свой кэш — в local, чужой — в remote-стек владельца
  // (lock-free MPSC). Bump поколения — до возврата, чтобы Join2 со stale-handle
  // видел mismatch и считался завершённым (см. WaitHandle).
  void FreeNode(JobNode *n) {
    if (!n)
      return;
    n->BumpGeneration();
    // state остаётся терминальным до ResetPayload при следующем Alloc — Join2,
    // заставший окно между bump и reuse, видит done/cancelled (корректно).
    NodeCache *c = tl_NodeCache;
    NodeCache *home = n->home;
    if (home && home != c)
      home->RemoteFree(n); // home жив всегда (кэши не удаляются)
    else if (c)
      c->PushLocal(n);
    else {
      // Нет кэша (ранний teardown): в холодный spill.
      std::lock_guard<std::mutex> lock(node_mtx_);
      node_spill_.push_back(n);
    }
  }

  // Без учёта (только Shutdown, однопоточно после join): узел в очередь больше
  // не вернётся, но индекс переиспользуется после рестарта — generation уже
  // bump, state=cancelled виден ждущим Join2 до broadcast.
  void AbandonNode(JobNode *n) {
    if (!n)
      return;
    n->BumpGeneration();
    n->ResetPayload();
    n->state.store(JobNode::kCancelled, std::memory_order_release);
    std::lock_guard<std::mutex> lock(node_mtx_);
    node_spill_.push_back(n);
  }

  // SAM-115: спила кэша при выходе потока нет (guard удалён — иначе
  // teardown-order UAF при выгрузке DLL): узлы мёртвого потока просто не
  // переиспользуются. Индексы реестра монотонны (сброса нет), поэтому живые
  // кэши и новые slab никогда не пересекаются — переиспользования «чужого»
  // индекса после рестарта не бывает.

  // Claim active-слота без mtx_: exec пишется ПОСЛЕ выигранного CAS (слот наш),
  // затем busy=2 (release) — дренировщик читает busy acquire и только потом
  // поля; конкурентные claim-писатели исключены (пишет только победитель CAS).
  // Слот запоминается в LIFO-стеке потока (глубина 16); переполнение стека или
  // таблицы — kNoSlot: задача исполняется без слота (диагностика слепа,
  // покой — по счётчикам + таймаут; безопасное направление).
  // Перебор ограничен kClaimProbes от hint: в hot path RunNode не крутим до
  // 256 тяжёлых CAS (бюджет §2.1); занято одновременно — порядка числа потоков,
  // hint обычно попадает с первой попытки. kNoSlot при переполнении — только
  // деградация видимости (покой посчитанных узлов — по счётчикам in-flight);
  // [owner-check] прямой бенчмарк claim по воркеру — в PR по SAM-111.
  static constexpr size_t kClaimProbes = 64;
  uint16_t ClaimActiveSlot(const ActiveJobExec &e) noexcept {
    const uint32_t hint = (tl_WorkerIndex >= 0)
                              ? static_cast<uint32_t>(tl_WorkerIndex)
                              : (static_cast<uint32_t>(SteadyNs()) & 255u);
    for (size_t k = 0; k < kClaimProbes; ++k) {
      const size_t i = (hint + k) & (kMaxActiveSlots - 1);
      uint32_t expect = 0;
      if (!active_slots_[i].busy.compare_exchange_strong(
              expect, 1, std::memory_order_acq_rel,
              std::memory_order_relaxed))
        continue;
      active_slots_[i].seq.fetch_add(1, std::memory_order_relaxed); // →нечет
      active_slots_[i].exec = e;
      active_slots_[i].busy.store(2, std::memory_order_release);
      // Публикация записи: exec happens-before seq-even (release), читатель
      // видит exec через acquire-пару со вторым инкрементом.
      active_slots_[i].seq.fetch_add(1, std::memory_order_release); // →чёт
      if (tl_ActiveSlotDepth < 16) {
        tl_ActiveSlotStack[tl_ActiveSlotDepth++] = static_cast<uint16_t>(i);
        return static_cast<uint16_t>(i);
      }
      active_slots_[i].busy.store(0, std::memory_order_release);
      return kNoSlot;
    }
    return kNoSlot;
  }

  // Release слота без mtx_: busy=0 (release); побудка дренировщика только при
  // drain_waiters_ > 0, ВНЕ каких-либо локов. LIFO: слот — вершина стека потока.
  void ReleaseActiveSlot(uint16_t slot) noexcept {
    if (slot == kNoSlot)
      return;
    if (tl_ActiveSlotDepth > 0)
      --tl_ActiveSlotDepth;
    active_slots_[slot].busy.store(0, std::memory_order_release);
    if (drain_waiters_.load(std::memory_order_acquire) != 0)
      cancel_cv_.notify_all();
  }

  // SAM-115: IsCancelledLocked/IsScopeExitingLocked/TopScopeLocked удалены:
  // отмена видна через атомики OwnerState::cancelled и JobScope::stop_requested
  // (читаются в RunNode без mtx_ по указателям из узла), вершина scope-стека
  // резолвится в ResolveAccountingLocked. Карты cancelled_owners_/exiting_scopes_
  // больше не нужны и удалены вместе с методами.
  // атомики OwnerState::cancelled и JobScope::stop_requested (читаются в RunNode
  // без mtx_ по указателям из узла). Карты cancelled_owners_/exiting_scopes_
  // больше не нужны и удалены вместе с методами.
  // SAM-115: InjectorPopLocked/InjectorPop/InjectorPopCritical удалены.
  // SAM-121: полосы опрашиваются через PopLane (WorkerLoop/HelpOnce), порядок
  // полос Critical > Default > Background сохранён порядком обхода.

  // Random victim, до kStealTries попыток (steal FIFO — крадётся самая
  // крупная/старая задача). SAM-120: при активных L3-группах сначала жертвы
  // из своей группы (межчиплетная кража дороже), затем из чужих; фильтр лишь
  // пропускает чужих в первой фазе — корректность кражи от него не зависит.
  // Возвращает nullptr при пустом пуле.
  JobNode *TrySteal(uint32_t self, std::mt19937 &rng) {
    if (TopologyStealActive()) {
      if (JobNode *n = TryStealFiltered(self, rng, true))
        return n;
    }
    return TryStealFiltered(self, rng, false);
  }

  JobNode *TryStealFiltered(uint32_t self, std::mt19937 &rng,
                            bool only_same_l3) {
    const size_t n = deques_.size();
    if (n <= 1)
      return nullptr;
    const uint8_t my_l3 =
        (self < worker_l3_.size()) ? worker_l3_[self] : 0;
    std::uniform_int_distribution<size_t> pick(0, n - 1);
    // Пропуски (свой дек, чужая L3-группа в первой фазе) попытку не тратят:
    // считается только реальный Steal(). Цикл ограничен, чтобы при
    // перекошенных группах первая фаза не крутилась бесконечно.
    int steals = 0;
    const size_t spins = static_cast<size_t>(kStealTries) * (n + 1);
    for (size_t s = 0; s < spins && steals < kStealTries; ++s) {
      const size_t victim = pick(rng);
      if (victim == self)
        continue;
      if (only_same_l3 && victim < worker_l3_.size() &&
          worker_l3_[victim] != my_l3)
        continue;
      ++steals;
      if (JobNode *stolen = deques_[victim]->Steal()) {
        // Трейс steal (lock-free, поведение пула не меняет).
        RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Steal),
                        stolen->owner_token, TraceJobKey(stolen),
                        static_cast<uint32_t>(self),
                        stolen->lane.load(std::memory_order_relaxed));
        pool_counters_.RecordSteal(); // SAM-147: счётчик краж
        return stolen;
      }
    }
    return nullptr;
  }

  // Холодный путь приписывания учёта (под mtx_): резолвит вершину scope-стека
  // владельца и OwnerState (get-or-create из pool/store), заполняет TLS-кэш.
  // entry_epoch — epoch на входе в SubmitNode: если за время submit случилось
  // структурное изменение (epoch сменился) И нужный объект пришлось создавать
  // (map miss — старое снесли Cancel/ScopeExit/Shutdown), значит этот submit
  // начался ДО завершения чужого дрена: принимать его — значит посчитать узел
  // на свежесозданном объекте уже после quiet и исполнить после unload.
  // Отказ (false) — безопасное направление: вызывающий выполнит инлайн или
  // вернёт admission-отказ, дренировщик своего quiet не теряет. Чистое создание
  // (без структурной гонки: entry_epoch актуален) принимается всегда.
  bool ResolveAccountingLocked(JobNode *n, uint64_t entry_epoch) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (stopping_.load(std::memory_order_acquire))
      return false;
    SubmitCacheEntry &c = tl_SubmitCache;
    const uint64_t owner = n->owner_token;
    // had_scope: кэш ждал scope (тот же owner) — его отсутствие это retire,
    // а не «ещё не создан».
    const bool had_scope =
        (c.owner == owner && c.scope != nullptr && c.epoch != 0);
    bool owner_missed = false;
    bool scope_missed = false;
    OwnerState *op = nullptr;
    OwnerState *op_pooled = nullptr;
    if (owner != 0) {
      auto it = owner_states_.find(owner);
      if (it == owner_states_.end()) {
        owner_missed = true;
        if (!owner_pool_.empty()) {
          op_pooled = owner_pool_.back();
          owner_pool_.pop_back(); // else the next new owner reuses (and zeroes) it too
          op = op_pooled;
        } else {
          owner_store_.emplace_back(new OwnerState());
          op = owner_store_.back().get();
        }
        // Эра acquire: счётчики нули (инвариант pooled-объекта), gen унаследован
        // и уникален (бамп — только на возврате в pool).
        op->inflight.store(0, std::memory_order_relaxed);
        op->cancelled.store(0, std::memory_order_relaxed);
        op->cpu_ns.store(0, std::memory_order_relaxed); // SAM-121: та же эра
        op->expired.store(0, std::memory_order_relaxed);
        op->late.store(0, std::memory_order_relaxed); // SAM-163: та же эра
        op->late_ticks.store(0, std::memory_order_relaxed);
        for (auto &q : op->queued)
          q.store(0, std::memory_order_relaxed); // admission: та же эра
        for (auto &r : op->rejected)
          r.store(0, std::memory_order_relaxed); // SAM-147: та же эра
        owner_states_[owner] = op;
      } else {
        op = it->second;
      }
    }
    // Scope создаёт только ScopeEnter: отсутствие ожидаемого scope — retire.
    JobScope *sp = nullptr;
    if (owner != 0) {
      auto it = owner_scopes_.find(owner);
      if (it != owner_scopes_.end() && !it->second.empty()) {
        auto s = scopes_.find(it->second.back());
        if (s != scopes_.end())
          sp = s->second;
        else
          scope_missed = true;
      } else if (had_scope) {
        scope_missed = true;
      }
    }
    const uint64_t cur = struct_epoch_.load(std::memory_order_relaxed);
    if (entry_epoch != cur && (owner_missed || scope_missed)) {
      // Устаревший submit (начался до чужого retire): откатываем захват.
      if (owner_missed) {
        owner_states_.erase(owner);
        if (op_pooled)
          owner_pool_.push_back(op_pooled);
      }
      return false;
    }
    c.owner = owner;
    c.epoch = cur;
    c.scope = sp;
    c.ostate = op;
    return true;
  }

  // Inc счётчиков по TLS-кэшу (быстрый путь): указатели уже проверены epoch
  // вызывающим. Порядок: inc, затем recheck epoch в SubmitNode — транзиентный
  // inc на переиспользованный pooled-объект откатывается (см. ниже). Эра (gen)
  // запоминается вместе с указателем: Detach правит только свою эру.
  void AttachCounted(JobNode *n) noexcept {
    SubmitCacheEntry &c = tl_SubmitCache;
    n->owner_ptr = c.ostate;
    n->scope_ptr = c.scope;
    n->scope_id = c.scope ? c.scope->id : 0;
    n->owner_gen = 0;
    n->scope_gen = 0;
    if (c.ostate) {
      // Acquire к release-бампу gen при возврате объекта в pool: видим эру,
      // в которую засчитываемся.
      n->owner_gen = c.ostate->gen.load(std::memory_order_acquire);
      c.ostate->inflight.fetch_add(1, std::memory_order_acq_rel);
    }
    if (c.scope) {
      n->scope_gen = c.scope->gen.load(std::memory_order_acquire);
      c.scope->active.fetch_add(1, std::memory_order_acq_rel);
    }
  }

  // Dec только своей эры: объект могли вернуть в pool и переиспользовать
  // (recycle бампает gen и сбрасывает счётчик — наш inc уже покрыт сбросом).
  // Без сверки поздний Detach уводил бы чужой счётчик в UINT32_MAX и прятал
  // ещё не поставленный узел от дренировщика. Указатели зануляются всегда.
  void DetachCounted(JobNode *n) noexcept {
    if (n->owner_ptr &&
        n->owner_ptr->gen.load(std::memory_order_acquire) == n->owner_gen)
      n->owner_ptr->inflight.fetch_sub(1, std::memory_order_acq_rel);
    if (n->scope_ptr &&
        n->scope_ptr->gen.load(std::memory_order_acquire) == n->scope_gen)
      n->scope_ptr->active.fetch_sub(1, std::memory_order_acq_rel);
    n->owner_ptr = nullptr;
    n->scope_ptr = nullptr;
    n->scope_id = 0;
    n->owner_gen = 0;
    n->scope_gen = 0;
  }

  // Потолок ищущих (§2.2): одновременно ищут не больше половины воркеров
  // (N=1 — один). Читается без mtx_ (worker_count_ — атомик).
  uint32_t MaxSearchers() const noexcept {
    const uint32_t n = worker_count_.load(std::memory_order_acquire);
    if (n <= 1)
      return 1;
    return (n + 1) / 2; // == ceil(n/2): 4→2, 5→3, 8→4, 10→5
  }

  // Вход в searching: CAS пока не достигнут потолок. Ложный отказ невозможен:
  // decrement только у владельца слота после спина.
  bool TryEnterSearching() noexcept {
    const uint32_t max = MaxSearchers();
    uint32_t cur = searching_.load(std::memory_order_acquire);
    while (cur < max) {
      if (searching_.compare_exchange_weak(cur, cur + 1,
                                           std::memory_order_acq_rel,
                                           std::memory_order_acquire))
        return true;
    }
    return false;
  }

  void LeaveSearching() noexcept {
    searching_.fetch_sub(1, std::memory_order_release);
  }

  // Побудка одного спящего (§2.2): bump announce_ БЕЗУСЛОВНО (страховка
  // пропущенного wake — см. доказательство у announce_), сам WakeSingle —
  // только если нет ищущего (ищущий подберёт узел в спине) и есть спящие.
  void WakeSingleIfIdle() noexcept {
    announce_.fetch_add(1, std::memory_order_acq_rel);
    if (searching_.load(std::memory_order_acquire) == 0 &&
        parked_.load(std::memory_order_acquire) > 0) {
      WakeByAddressSingle(&announce_);
    }
  }

  // Побудка всех спящих: shutdown, CancelByOwner, ScopeExit. Редкие пути —
  // безусловный bump + WakeAll, точность не нужна.
  void WakeAllParked() noexcept {
    announce_.fetch_add(1, std::memory_order_acq_rel);
    WakeByAddressAll(&announce_);
  }

  // Маршрутизация узла — единый RouteNode ниже (SAM-121 + SAM-116): сплиты
  // Range с воркера — в свой дек (LIFO-локальность), внешние submit — всегда
  // в очередь полосы (там точный admission и DRR-справедливость); побудка —
  // через AnnounceNode (безусловный bump announce_ + WakeSingleIfIdle без
  // лока и без thundering herd, см. доказательство выше).
  // Снапшот конфига R6 на один вызов (атомики читаются один раз, без локов).
  SchedParams LoadSchedParams() const noexcept {
    SchedParams p{};
    p.aging_k = sched_aging_k_.load(std::memory_order_relaxed);
    p.quantum = sched_quantum_.load(std::memory_order_relaxed);
    p.max_queued = sched_max_queued_.load(std::memory_order_relaxed);
    return p;
  }

  // Точный admission на (owner, полоса): счётчик — OwnerState::queued
  // (owner 0 — общий anon-счётчик полосы). Резерв берётся в SubmitNode/RunRange
  // до постановки и покрывает любое число owner без коллизий (в отличие от
  // старого слот-хэшного лимита). Правила владения резервом:
  // - снимается ровно один раз при выходе узла из любой очереди
  //   (laneq_-pop/steal/deque-pop/remove/drain — см. ReleaseQueueSlot);
  // - переносится между полосами без перепроверки лимита (внутренние
  //   перемещения — старение, наследование: узел уже посчитан);
  // - владелец счётчика жив, пока резерв держится (инвариант queued>0 ⇒
  //   inflight>0 запрещает recycle; сверка gen — пояс безопасности).
  static uint8_t ClampLane(uint8_t lane) noexcept {
    return lane > 2 ? 1 : lane;
  }

  // SAM-163 (plan_v3 R-02): приоритет подписки (int-порядок колбэков) в
  // транспортную полосу задач, спавнящихся из её хендлера. Дефолты подписок
  // (AutoWire/ScopedHook — 500, ScopedNetTap — 100) едут Default; явно
  // срочная подписка (>=1000) — Critical; отрицательная — Background.
  // Чистая функция: пороги — решение задачи ([decision]: явная срочность
  // только от +1000, тихие подписки не вытесняют Reflex чужого плагина).
  // Публична: нужна EventBus::Publish (schema_bridge.cpp) и юнит-тестам.
 public:
  static uint8_t SubLaneForPriority(int32_t sub_priority) noexcept {
    if (sub_priority >= 1000)
      return 0;
    if (sub_priority < 0)
      return 2;
    return 1;
  }

 private:
  // SAM-119: ключ задачи для стыковки Submit/Steal со Start/End в экспорте.
  // У Range-узлов ключом служит адрес узла (уникален, пока узел жив;
  // FreeNode — после End): параллельные срезы делили бы один wait_id.
  // У Single — wait_id (handle задачи).
  static uint64_t TraceJobKey(const JobNode *n) noexcept {
    if (!n)
      return 0;
    return (n->kind == JobNode::Kind::Range) ? reinterpret_cast<uint64_t>(n)
                                             : n->wait_id;
  }

  // SAM-163 (R-03, minor): handle узла (индекс+generation). Single — в
  // SubmitDesc/EnqueueAsync; Range — тоже: срезы ParallelFor видят его через
  // Jobs_CurrentTask (донация Mutex внутри среза; 0 там означал бы «вне
  // пула» вопреки контракту верба). Наружу handle не утекает (ParallelFor
  // возвращает void), стыковка трейса срезов — по-прежнему по адресу узла.
  static void AssignWaitId(JobNode *n) noexcept {
    if (!n)
      return;
    n->wait_id = (static_cast<uint64_t>(
                      n->generation.load(std::memory_order_relaxed))
                  << 32) |
                 n->slab_index;
  }

  std::atomic<uint32_t> *QueueCounter(JobNode *n, uint8_t lane) noexcept {
    if (!n)
      return nullptr;
    const uint8_t l = ClampLane(lane);
    if (n->owner_ptr) {
      if (n->owner_ptr->gen.load(std::memory_order_acquire) != n->owner_gen)
        return nullptr; // чужая эра: счётчик уже сброшен без нас
      return &n->owner_ptr->queued[l];
    }
    return &anon_queued_[l];
  }

  bool ReserveQueueSlot(JobNode *n, uint8_t lane, uint32_t max) noexcept {
    std::atomic<uint32_t> *c = QueueCounter(n, lane);
    if (!c) {
      pool_counters_.RecordInjectorOverflow(); // резерв не взят — отказ
      return false;
    }
    const uint32_t prev = c->fetch_add(1, std::memory_order_relaxed);
    if (prev + 1 > max) {
      c->fetch_sub(1, std::memory_order_relaxed); // сверх лимита — Busy
      // SAM-147: отказ admission — в хост-счётчик и на (owner, полоса).
      pool_counters_.RecordInjectorOverflow();
      const uint8_t l = ClampLane(lane);
      if (n && n->owner_ptr &&
          n->owner_ptr->gen.load(std::memory_order_acquire) == n->owner_gen)
        n->owner_ptr->rejected[l].fetch_add(1, std::memory_order_relaxed);
      else
        anon_rejected_[l].fetch_add(1, std::memory_order_relaxed);
      return false;
    }
    n->adm_lane = ClampLane(lane);
    n->adm_reserved = true;
    return true;
  }

  void ReleaseQueueSlot(JobNode *n) noexcept {
    if (!n || !n->adm_reserved)
      return;
    n->adm_reserved = false;
    if (std::atomic<uint32_t> *c = QueueCounter(n, n->adm_lane))
      c->fetch_sub(1, std::memory_order_relaxed);
  }

  void TransferQueueSlot(JobNode *n, uint8_t to_lane) noexcept {
    if (!n)
      return;
    const uint8_t l = ClampLane(to_lane);
    const uint8_t from = ClampLane(n->adm_lane);
    if (n->adm_reserved && from != l) {
      if (std::atomic<uint32_t> *cold = QueueCounter(n, from))
        cold->fetch_sub(1, std::memory_order_relaxed);
      if (std::atomic<uint32_t> *cnew = QueueCounter(n, l))
        cnew->fetch_add(1, std::memory_order_relaxed);
    } else if (!n->adm_reserved) {
      if (std::atomic<uint32_t> *cnew = QueueCounter(n, l))
        cnew->fetch_add(1, std::memory_order_relaxed);
    }
    n->adm_lane = l;
    n->adm_reserved = true;
  }

  // Тик-гейтованный свип старения: не чаще раза на тик (CAS-избрание одного
  // свипующего; остальные pop продолжают без ожидания). Состарившиеся головы
  // Background уходят в голову Default (срочно, раньше FIFO-хвоста); pending
  // boost старше старения — сразу в целевую полосу boost. Вызывается из
  // каждого PopLane, поэтому не зависит от того, опрашивается ли Background.
  void MaybeSweepAged(uint32_t now_tick) {
    const uint32_t last = last_sweep_tick_.load(std::memory_order_relaxed);
    if (last == now_tick)
      return;
    uint32_t expect = last;
    if (!last_sweep_tick_.compare_exchange_strong(expect, now_tick,
                                                 std::memory_order_relaxed,
                                                 std::memory_order_relaxed))
      return; // другой поток уже свипнул этот тик
    SweepAged(now_tick);
  }

  static bool IsExpiredAt(JobNode *n, uint32_t now_tick) noexcept {
    return n && n->deadline_tick != 0 &&
           static_cast<int32_t>(now_tick - n->deadline_tick) > 0;
  }

  void SweepAged(uint32_t now_tick) {
    const SchedParams p = LoadSchedParams();
    if (p.aging_k == 0)
      return;
    for (size_t i = 0; i < LaneQueue<JobNode>::kSlotCount; ++i) {
      JobNode *n = nullptr;
      if (!laneq_[2].TakeAgedHead(i, now_tick, p.aging_k, n))
        continue;
      // SAM-163 (R-03): протухшая здесь НЕ метится — пометка late ставится
      // ровно один раз при старте исполнения в RunNode (иначе очередь+старт
      // считали бы её дважды, sweep-путь — трижды).
      uint8_t target = 1;
      const uint8_t b = n->boost_lane.load(std::memory_order_relaxed);
      if (b <= 1) // наследование ждёт дольше старения — сразу к цели boost
        target = b;
      TransferQueueSlot(n, target);
      n->lane.store(target, std::memory_order_relaxed);
      if (target == 0)
        laneq_[0].Push(n, owner_weights_, true);
      else
        laneq_[1].PushHead(n, owner_weights_);
      aged_promoted_.fetch_add(1, std::memory_order_relaxed);
    }
    // SAM-163 (R-03): EDF-сортировка Default (Tactic с ранним дедлайном
    // впереди) хоронит состарившиеся INF-узлы Strategy за потоком ранних —
    // urgent-peek голов (TakeUrgentLower/SlotHeadAged) их не видит. Раз в тик
    // поднимаем первый состарившийся узел каждого непустого слота Default в
    // голову; дальше его забирает обычный urgent-путь. Внутренняя
    // переупорядоченность, не промоция: aged_promoted_ не трогаем.
    for (size_t i = 0; i < LaneQueue<JobNode>::kSlotCount; ++i)
      laneq_[1].PromoteAgedToHead(i, now_tick, p.aging_k);
  }

  // Выборка из полосы R6: Critical — глобальный EDF по головам всех слотов
  // (порядок по deadline_tick не зависит от owner/slot/cursor), Default/
  // Background — DRR между шардами owner. Протухшие НЕ дропаются (SAM-163,
  // R-03): задача выполняется, пометку late ставит RunNode при старте;
  // состарившиеся Background поднимаются в Default (узел уже посчитан —
  // лимит не перепроверяется, счётчик переносится). Резерв admission снимается
  // внутри PopLane (kTask/kExpired) либо переносится (kAged): вызывающий
  // учётом резерва не занимается. Возвращает только исполнимую задачу.
  JobNode *PopLane(uint8_t lane) {
    const uint32_t pop_now = pool_tick_.load(std::memory_order_acquire);
    MaybeSweepAged(pop_now);
    // SAM-117: окно кадра (эксперимент): Background выпускается только в окне
    // после тика. Исключение (защита от голодания, намеренно): состарившийся
    // (>K) Background исполняется и вне окна — свип выше уже поднял такие в
    // Default, TakeUrgentLower (PopTopImpl) тоже идёт мимо окна; дрейн
    // очередей не касается (DrainOne).
    if (lane == 2 && governor_frame_windows_.load(std::memory_order_relaxed) &&
        !FrameWindowOpen(SteadyNs(),
                         frame_window_end_ns_.load(std::memory_order_relaxed)))
      return nullptr;
    const bool edf = (lane == 0);
    const bool age = (lane == 2);
    const SchedParams p = LoadSchedParams();
    for (;;) {
      JobNode *n = nullptr;
      const auto r = laneq_[lane].Pop(pop_now, p, owner_weights_, edf, age, n);
      if (r == LaneQueue<JobNode>::PopOutcome::kTask) {
        ReleaseQueueSlot(n);
        return n;
      }
      if (r == LaneQueue<JobNode>::PopOutcome::kEmpty)
        return nullptr;
      if (r == LaneQueue<JobNode>::PopOutcome::kExpired) {
        // SAM-163 (R-03): просрочка в очереди — не сброс: задача выполняется,
        // пометку late ставит RunNode при старте (ровно один раз).
        ReleaseQueueSlot(n);
        return n;
      }
      // kAged: только Background (age=true). Наследование старше: цель boost.
      // Донация липкая (как в SweepAged/MaybeBoost/RequeueBoosted): поднятый
      // узел донирует дальше свой эффективный приоритет (транзит); сброс —
      // в ResetPayload/UnboostTask.
      uint8_t target = 1;
      const uint8_t b = n->boost_lane.load(std::memory_order_relaxed);
      if (b <= 1)
        target = b;
      TransferQueueSlot(n, target);
      n->lane.store(target, std::memory_order_relaxed);
      if (target == 0)
        laneq_[0].Push(n, owner_weights_, true);
      else
        laneq_[1].PushHead(n, owner_weights_);
      aged_promoted_.fetch_add(1, std::memory_order_relaxed);
    }
  }

  // Верх WorkerLoop/helping воркера: состарившаяся голова нижней полосы
  // обслуживается раньше Critical. Свежие задачи строже: Critical первый
  // (§6.7-М4); ограниченная инверсия только для выждавших >K — отсюда
  // граница «Background завершается за ≤ K+1 тиков» при любом потоке Critical.
  // SAM-120: порядок полос зависит от класса воркера (см. WorkerLaneOrder).
  // Быстрые — как раньше (Critical первым); эффективные — состарившиеся
  // нижние, затем Default, Background. Хвостовой Critical для E запрещён
  // строгим правилом LaneAllowedForWorker (SAM-163, R-04): Reflex — только
  // P-ядра, очередь Critical разбирают быстрые.
  JobNode *PopTopImpl(bool fast) {
    const uint32_t now = pool_tick_.load(std::memory_order_acquire);
    MaybeSweepAged(now); // состарившиеся — в голову Default до urgent-проверки
    const uint32_t k = sched_aging_k_.load(std::memory_order_relaxed);
    if (k != 0) {
      // SAM-163: срочный кандидат возвращается сразу; протухший — тоже
      // (не сбрасывается, пометку late ставит RunNode при старте).
      if (JobNode *aged = TakeUrgentLower(now, k)) {
        ReleaseQueueSlot(aged);
        return aged;
      }
    }
    if (fast)
      return PopLane(0);
    if (JobNode *n = PopLane(1))
      return n;
    if (JobNode *n = PopLane(2))
      return n;
    // SAM-163 (R-04): E-воркер полосу 0 не берёт даже последним средством
    // (строгое правило; очередь Critical разбирают быстрые). Однородный CPU
    // и выключенный флаг сюда не попадают: там все воркеры быстрые.
    if (!LaneAllowedForWorker(fast, topology_aware_.load(std::memory_order_relaxed),
                              cpu_topo_.Heterogeneous(), 0))
      return nullptr;
    return PopLane(0);
  }

  // Срочный кандидат нижних полос: первая состарившаяся (>K) голова Default,
  // иначе — Background. Узел уже снят с очереди и без резерва (как в PopLane).
  // Протухшесть проверяет вызывающий (PopTopImpl): peek не классифицирует.
  JobNode *TakeUrgentLower(uint32_t now, uint32_t k) {
    size_t slot = 0;
    if (!laneq_[1].Empty()) {
      for (size_t i = 0; i < LaneQueue<JobNode>::kSlotCount; ++i) {
        if (laneq_[1].SlotHeadAged(i, now, k, slot)) {
          JobNode *n = nullptr;
          if (laneq_[1].PopSlotHead(slot, n)) {
            ReleaseQueueSlot(n);
            return n;
          }
          return nullptr; // гонка взятия — дальше обычный порядок
        }
      }
    }
    if (!laneq_[2].Empty()) {
      for (size_t i = 0; i < LaneQueue<JobNode>::kSlotCount; ++i) {
        if (laneq_[2].SlotHeadAged(i, now, k, slot)) {
          JobNode *n = nullptr;
          if (laneq_[2].PopSlotHead(slot, n)) {
            ReleaseQueueSlot(n);
            return n;
          }
          return nullptr;
        }
      }
    }
    return nullptr;
  }

  // SAM-163 (R-03): опоздавшая задача НЕ отменяется, а выполняется с пометкой
  // «опоздала на N тиков». Единственная точка учёта — старт исполнения в
  // RunNode (ровно один раз на исполнение; сброшенные/отменённые узлы сюда
  // не попадают). Учёт — по owner_ptr той же эры (пояс безопасности, как в
  // DetachCounted); owner 0 (анонимные задачи) — выполнение без счётчика.
  void MarkLate(JobNode *n, uint32_t now_tick) noexcept {
    if (!n)
      return;
    uint32_t late = 0;
    if (n->deadline_tick != 0 && now_tick > n->deadline_tick)
      late = now_tick - n->deadline_tick;
    if (n->owner_ptr &&
        n->owner_ptr->gen.load(std::memory_order_acquire) == n->owner_gen) {
      n->owner_ptr->late.fetch_add(1, std::memory_order_relaxed);
      n->owner_ptr->late_ticks.fetch_add(late, std::memory_order_relaxed);
    }
  }

  // Учёт CPU по owner: rdtsc-дельта границ задачи в нс калибровкой трейса
  // (SAM-111). Вызывать до Detach/Complete, пока owner_ptr жив.
  static void AddCpuNs(JobNode *n, uint64_t tsc_delta) noexcept {
    if (!n || !n->owner_ptr || tsc_delta == 0)
      return;
    const double ns_per = PoolTraceNsPerTick();
    if (ns_per <= 0.0)
      return;
    n->owner_ptr->cpu_ns.fetch_add(
        static_cast<uint64_t>(static_cast<double>(tsc_delta) * ns_per),
        std::memory_order_relaxed);
  }

  // Наследование приоритета при join (R6 + SAM-163, R-03): задача ждёт задачу,
  // стоящую в очереди с полосой ниже своей ЭФФЕКТИВНОЙ — та поднимается
  // (перенос узла). Донация липкая (min-wins): пишется всегда, даже если цель
  // уже взята — поднятый узел донирует дальше свой эффективный приоритет
  // (транзитивное наследование через цепочки join/mutex). Уже взятые воркером
  // узлы очередью не трогаются (их ускоряет помогающий join).
  // Сплиты Range живут в деках воров (произвольный узел оттуда не вынуть) —
  // для них работает только донация: deque-pop пути поднимут узел до цели
  // при взятии (RequeueBoosted). Вызывать только из задачи пула
  // (tl_CurrentNode != nullptr).
  void MaybeBoost(uint64_t h) {
    JobNode *self = tl_CurrentNode;
    if (!self || h == 0)
      return;
    const uint8_t want = ClampLane(self->EffLane());
    JobNode *target = DecodeHandle(h);
    if (!target)
      return;
    const uint32_t hg = static_cast<uint32_t>(h >> 32);
    if (target->generation.load(std::memory_order_relaxed) != hg)
      return; // stale handle
    // Учёт донора: outstanding до Unboost/переработки (пару держит вызывающий;
    // host-Join2 не снимает — его доля держит флаг до конца задачи).
    target->boost_donors.fetch_add(1, std::memory_order_relaxed);
    // Донация — всегда (min-победа): нужна и бегущей/ждущей цели для транзита.
    uint8_t b = target->boost_lane.load(std::memory_order_relaxed);
    while (want < b) {
      if (target->boost_lane.compare_exchange_weak(b, want,
                                                   std::memory_order_relaxed,
                                                   std::memory_order_relaxed))
        break;
    }
    const uint8_t from =
        ClampLane(target->lane.load(std::memory_order_relaxed));
    if (from <= want)
      return; // уже не ниже
    if (target->state.load(std::memory_order_acquire) != JobNode::kQueued)
      return; // исполняется/завершена — поможет helping, донация записана
    if (laneq_[from].Remove(target, h)) {
      // Липкая донация НЕ сбрасывается: поднятый узел донирует дальше свой
      // эффективный приоритет (транзитив). Сброс — в ResetPayload/Unboost.
      TransferQueueSlot(target, want);
      target->lane.store(want, std::memory_order_relaxed);
      laneq_[want].Push(target, owner_weights_, want <= 1);
    }
    // Не в laneq_ (дек вора либо гонка взятия): донации достаточно —
    // RequeueBoosted поднимет узел при взятии, взятый — исполнится как есть
    // (быстрее любого подъёма).
  }

  // Подъём deque-узла с флагом boost при взятии: вместо исполнения в низкой
  // полосе — обратно в laneq_ целевой полосы (обычно забирается оттуда же
  // следующим опросом). Возвращает true, если узел переложен (резерв перенесён,
  // вызывающий берёт следующую задачу). Best-effort: флаг, выставленный после
  // взятия, уедет на исполнение как есть — это быстрее любой перекладки.
  bool RequeueBoosted(JobNode *n) {
    if (!n)
      return false;
    const uint8_t b = n->boost_lane.load(std::memory_order_relaxed);
    const uint8_t cur = ClampLane(n->lane.load(std::memory_order_relaxed));
    if (b == 0xFF || b >= cur)
      return false;
    // Липкая донация сохраняется (транзитивные join поднятого узла донируют
    // дальше); сброс — в ResetPayload/Unboost.
    TransferQueueSlot(n, b);
    n->lane.store(b, std::memory_order_relaxed);
    laneq_[b].Push(n, owner_weights_, b <= 1);
    return true;
  }

  // Маршрутизация узла без mtx_: сплиты Range с воркера — в свой дек
  // (LIFO-локальность; admission-резерв уже взят вызывающим и покрывает дек),
  // внешние submit (SubmitNode) — всегда в очередь полосы (там точный admission
  // и DRR-справедливость по owner; дек бы их обошёл). laneq_ безлимитен
  // (ограничивает резерв вызывающего): дек полон — узел падает в laneq_ и
  // всегда встаёт. Отказ — только через резерв вызывающего (Busy).
  // Побудка — WakeSingleIfIdle ВНЕ лока: push публикует узел через release
  // ДО bump announce_ (см. доказательство у announce_), воркер перепроверяет
  // очереди после чтения announce_ — потерянные побудки исключены.
  // SAM-116: fork (сплиты RunRange) WakeAll не делает — тот же одиночный wake,
  // что у submit; рампа идёт цепным пробуждением, а не штормом.
  bool RouteNode(JobNode *n, bool allow_deque = true) {
    if (allow_deque && n &&
        ClampLane(n->lane.load(std::memory_order_relaxed)) == 1 &&
        tl_WorkerIndex >= 0 &&
        static_cast<size_t>(tl_WorkerIndex) < deques_.size()) {
      if (deques_[static_cast<size_t>(tl_WorkerIndex)]->PushBottom(n))
        return AnnounceNode(n);
    }
    if (n) {
      const uint8_t lane =
          ClampLane(n->lane.load(std::memory_order_relaxed));
      // SAM-163: EDF-вставка внутри шарда для Critical и Default (Tactic vs
      // Strategy различаются дедлайном); Background — FIFO. Выборка Default
      // остаётся DRR между шардами (PopLane), глобальный EDF — только Critical.
      laneq_[lane].Push(n, owner_weights_, lane <= 1);
    }
    return AnnounceNode(n);
  }

  // Побудка + трейс постановки (общее плечо RouteNode для дека и laneq_):
  // один WakeSingleIfIdle на узел (SAM-116, без шторма) — и для submit,
  // и для сплитов Range.
  bool AnnounceNode(JobNode *n) {
    if (!n)
      return false;
    WakeSingleIfIdle();
    // Трейс submit (lock-free, поведение пула не меняет; ключ — как в Start).
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Submit),
                    n->owner_token, TraceJobKey(n),
                    static_cast<uint32_t>(tl_WorkerIndex),
                    n->lane.load(std::memory_order_relaxed));
    return true;
  }

  // Учёт снятого из очереди узла в shutdown-окне (assist/Shutdown): Dec своей
  // эры, Credit среза Range-батчу, затем Abandon (терминальное состояние +
  // bump поколения + spill). Вызывается только под mtx_ (холодный путь);
  // порядок локов mtx_ → node_mtx_ (Abandon) — как в Shutdown.
  void AbandonQueuedNode(JobNode *x) {
    if (!x)
      return;
    if (x->kind == JobNode::Kind::Range && x->batch) {
      const uint32_t len =
          x->range_hi > x->range_lo ? x->range_hi - x->range_lo : 0;
      x->batch->CreditDone(len);
    }
    ReleaseQueueSlot(x); // узел выходит из очереди — резерв снимается здесь
    DetachCounted(x);
    AbandonNode(x);
  }

  // Холодное закрытие гонки «push после Pop-дрейна Shutdown» (только под mtx_,
  // только в окне stopping_): снимает ВСЕ очереди (полосы — DrainOne, деки —
  // Steal: PopBottom чужих деков здесь нельзя — владельцы-воркеры ещё живы до
  // join, Steal кросс-поточен по построению) и уводит снятое в Abandon
  // (там же снимается admission-резерв). Наш узел либо найден (снят и учтён
  // нами → kVoided), либо его уже забрал воркер/Shutdown — все pop-пути
  // резолвят узел терминально (run/drop/abandon), handle валиден.
  // Возвращает true, если наш узел снят нами.
  bool AssistShutdownDrainLocked(JobNode *mine) {
    bool found = false;
    for (auto &dq : deques_) {
      while (JobNode *x = dq->Steal()) {
        if (x == mine)
          found = true;
        AbandonQueuedNode(x);
      }
    }
    for (auto &lane : laneq_) {
      JobNode *x = nullptr;
      while (lane.DrainOne(x)) {
        if (x == mine)
          found = true;
        AbandonQueuedNode(x);
        x = nullptr;
      }
    }
    return found;
  }

  // Приписывание scope/owner + постановка. Быстрый путь — без mtx_: TLS-кэш,
  // валидированный struct_epoch_. Протокол epoch (порядок — ключевой):
  // inc счётчиков, затем recheck epoch; структурное изменение (Enter/Exit/
  // Cancel/Shutdown) между чтением кэша и inc делает inc транзиентным на живом
  // pooled-объекте (unmap нет до деструктора пула) — откатываем DetachCounted
  // и идём медленным путём. Ложный inc/dec самокорректируется, UAF невозможен.
  // Проверка — дважды: stopping_ до RouteNode (быстрый отказ) и stopping_ +
  // started_ после (дешёвые acquire-load; в окне останова — assist под mtx_,
  // закрывающий гонку «push после Pop-дрейна Shutdown»: без него handle выдан,
  // воркеров нет, Join2 висел бы вечно).
  SubmitResult SubmitNode(JobNode *n) {
    // SAM-121: ключи планировщика (EDF tie-break + старение). Единая точка
    // для внешних submit (SubmitDesc, ParallelFor-чанки, EnqueueAsync);
    // сплиты RunRange ставят сами (мимо SubmitNode).
    n->enqueue_tick = pool_tick_.load(std::memory_order_relaxed);
    n->enqueue_seq = sched_seq_.fetch_add(1, std::memory_order_relaxed);
    SubmitCacheEntry &c = tl_SubmitCache;
    const uint64_t entry_epoch = struct_epoch_.load(std::memory_order_acquire);
    if (c.owner != n->owner_token || c.epoch != entry_epoch || c.epoch == 0) {
      if (!ResolveAccountingLocked(n, entry_epoch))
        return SubmitResult::kRefused;
    }
    AttachCounted(n);
    if (c.epoch != struct_epoch_.load(std::memory_order_acquire)) {
      DetachCounted(n);
      if (!ResolveAccountingLocked(n, entry_epoch))
        return SubmitResult::kRefused;
      AttachCounted(n);
      // Повторный recheck: эра могла смениться уже после slow-resolve.
      // Отказ — безопасное направление (инлайн/ admission), повтора нет.
      if (c.epoch != struct_epoch_.load(std::memory_order_acquire)) {
        DetachCounted(n);
        return SubmitResult::kRefused;
      }
    }
    if (stopping_.load(std::memory_order_acquire)) {
      DetachCounted(n);
      return SubmitResult::kRefused;
    }
    // Точный admission на (owner, полоса) — до постановки: сверх лимита узел
    // не занимает очередь и возвращается вызывающему (kInvalidJob + Busy).
    // Резерв покрывает и дек, и laneq_ (см. ReleaseQueueSlot на выходах).
    if (!ReserveQueueSlot(
            n, n->lane.load(std::memory_order_relaxed),
            sched_max_queued_.load(std::memory_order_relaxed))) {
      DetachCounted(n);
      return SubmitResult::kRefused;
    }
    // Воркер-порождённые задачи Default-полосы — в свой дек (LIFO-локальность
    // Chase–Lev, SAM-158 §R-01); внешние submit (tl_WorkerIndex < 0) и
    // не-Default полосы RouteNode всё равно уводит в laneq_. Admission-резерв
    // взят выше и покрывает оба пути, Critical остаётся первым в опросах.
    if (!RouteNode(n, true)) {
      ReleaseQueueSlot(n);
      DetachCounted(n);
      return SubmitResult::kRefused;
    }
    // Быстрый путь — только при живом пуле: после завершённого Shutdown
    // (stopping_=false, started_=false, worker_count_=0) handle выдавать
    // нельзя — узел остался бы в очереди без воркеров и Join2 висел бы вечно.
    // Симметрично условию assist ниже (stopping_ || !started_).
    if (!stopping_.load(std::memory_order_acquire) &&
        started_.load(std::memory_order_acquire))
      return SubmitResult::kOk;
    bool voided = false;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (stopping_.load(std::memory_order_acquire) ||
          !started_.load(std::memory_order_acquire)) {
        bool found = AssistShutdownDrainLocked(n);
        // LaneQueue::DrainOne — блокирующий (холодный путь под mtx_, дедлока
        // нет: слот-лок никогда не держится через mtx_): связанный узел виден
        // всегда. Повторный дрейн с паузой — на случай конкурентного pop:
        // узел либо снимается нами, либо забирается соперником (run/drop/
        // abandon — state уходит из queued). Вечного ожидания нет.
        while (!found) {
          if (n->state.load(std::memory_order_acquire) != JobNode::kQueued)
            break; // running/done — исполняется, cancelled — снят соперником
          YieldProcessor();
          found = AssistShutdownDrainLocked(n);
        }
        // Узел мог снять конкурент (Shutdown-дрейн/второй assist): тогда он уже
        // терминален (abandon), handle выдавать нельзя. Живой узел чужого pop'а
        // — running/done: его доставят (run/drop), handle валиден.
        voided = found || (n->state.load(std::memory_order_acquire) ==
                           JobNode::kCancelled);
      }
    }
    if (voided)
      WakeWaiters(); // наш узел снят и учтён: дренировщики пересчитают quiet
    return voided ? SubmitResult::kVoided : SubmitResult::kOk;
  }

  // Побудка ждущих Join2 и дренировщика после завершения/отмены узла.
  // Вызывается БЕЗ каких-либо локов (горячий путь): notify только при
  // ненулевых счётчиках ждущих (acquire), иначе — ничего (completion остаётся
  // дешёвым). Симметричный протокол против lost-wakeup на слабых порядках:
  // dec/state-store(release) ДО проверки счётчиков (acquire) у сигналящего;
  // inc счётчика (acq_rel) ДО проверки предиката у ждущего — обе стороны
  // acq_rel/acquire, на x86 стабилизируется TSO и так.
  void WakeWaiters() noexcept {
    // Dekker pairing with WaitHandle: our state store must be globally visible
    // before we read join_waiters_ (x86 lets that load pass the store).
    std::atomic_thread_fence(std::memory_order_seq_cst);
    if (join_waiters_.load(std::memory_order_acquire) != 0) {
      // Empty lock: a waiter between its predicate check and wait() holds
      // join_mtx_, so this orders the notify after it sleeps (lost wakeup).
      { std::lock_guard<std::mutex> sync(join_mtx_); }
      join_cv_.notify_all();
    }
    if (drain_waiters_.load(std::memory_order_acquire) != 0)
      cancel_cv_.notify_all();
  }

  // Учёт завершения Single-узла БЕЗ mtx_ (горячий путь): dec счётчиков,
  // state=done (release — публикация тела задачи для Join2), побудка.
  void CompleteSingle(JobNode *n) {
    DetachCounted(n);
    n->state.store(JobNode::kDone, std::memory_order_release);
    WakeWaiters();
  }

  // Сброс узла (жёсткая отмена владельца/scope): выполнение пропускается, учёт
  // (batch/scope/owner) проводится как за выполненный, state=cancelled.
  void DropNode(JobNode *n) {
    if (!n)
      return;
    if (n->kind == JobNode::Kind::Range && n->batch) {
      const uint32_t len =
          n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
      n->batch->CreditDone(len);
    }
    DetachCounted(n);
    n->state.store(JobNode::kCancelled, std::memory_order_release);
    WakeWaiters();
    FreeNode(n);
  }

  // Исполнение диапазона с adaptive splitting: большой интервал делится
  // пополам (остаток — в свой дек / очередь полосы), выполняется своя половина.
  void RunRange(JobNode *n) {
    RangeBatch *batch = n->batch;
    if (!batch) {
      CompleteSingle(n);
      return;
    }
    // SAM-121: границы среза для учёта CPU (до CreditDone/Detach ниже).
    const uint64_t range_t0 = PoolTraceRing::ReadTsc();
    uint32_t lo = n->range_lo;
    uint32_t hi = n->range_hi;
    // Split down to grain: ParallelFor seeds chunks of grain*4+1, so a
    // grain*4+1 threshold never split them and left nothing to steal.
    uint32_t split_min = batch->grain > 0 ? batch->grain : 1u;
    if (batch->min_batch > split_min)
      split_min = batch->min_batch;
    while (hi - lo > split_min) {
      const uint32_t mid = lo + (hi - lo) / 2u;
      JobNode *rest = AllocNode();
      if (!rest)
        break;
      rest->ResetPayload();
      rest->kind = JobNode::Kind::Range;
      rest->range_fn = n->range_fn;
      rest->range_ctx = n->range_ctx;
      rest->range_lo = mid;
      rest->range_hi = hi;
      rest->batch = batch;
      rest->owner_token = n->owner_token;
      rest->lane.store(n->lane.load(std::memory_order_relaxed),
                       std::memory_order_relaxed);
      // SAM-163 (round-1 minor): сплит наследует и исходную полосу, иначе
      // UnboostTask вернул бы queued-сплит с lane≠1 в Default вместо неё.
      rest->orig_lane = n->orig_lane;
      rest->deadline_tick = n->deadline_tick;
      rest->enqueue_ns = n->enqueue_ns;
      AssignWaitId(rest); // SAM-163: у сплитов тоже handle (см. AssignWaitId)
      // SAM-121: сплит идёт мимо SubmitNode — ключи планировщика ставим сами.
      rest->enqueue_tick = pool_tick_.load(std::memory_order_relaxed);
      rest->enqueue_seq = sched_seq_.fetch_add(1, std::memory_order_relaxed);
      // Остаток наследует учёт делимого интервала напрямую (без mtx_ и epoch:
      // родитель посчитан ⇒ scope/owner-объекты живы, recycle исключён,
      // эра та же — копируем gen для Detach-сверки).
      rest->owner_ptr = n->owner_ptr;
      rest->scope_ptr = n->scope_ptr;
      rest->scope_id = n->scope_id;
      rest->owner_gen = n->owner_gen;
      rest->scope_gen = n->scope_gen;
      if (rest->owner_ptr)
        rest->owner_ptr->inflight.fetch_add(1, std::memory_order_acq_rel);
      if (rest->scope_ptr)
        rest->scope_ptr->active.fetch_add(1, std::memory_order_acq_rel);
      // Резерв admission — как в SubmitNode (сплит идёт мимо него): отказ —
      // остаток исполняется инлайн ниже, учёт rest-узла откатывается.
      if (!ReserveQueueSlot(
              rest, rest->lane.load(std::memory_order_relaxed),
              sched_max_queued_.load(std::memory_order_relaxed))) {
        DetachCounted(rest);
        FreeNode(rest);
        break;
      }
      if (!RouteNode(rest)) {
        // Дек полон, laneq_ всегда принимает — ветвь недостижима; страховка:
        // остаток НЕ потерян — break оставляет hi нетронутым, родительский
        // цикл ниже исполняет весь [lo,hi) инлайн с полным CreditDone.
        ReleaseQueueSlot(rest);
        DetachCounted(rest);
        FreeNode(rest);
        break;
      }
      hi = mid;
    }
    for (uint32_t i = lo; i < hi; ++i) {
      InvokeJobParItemSEH(n->range_fn, n->range_ctx, i);
      tl_WorkerOffset = 0;
    }
    // SAM-117: загрузка воркеров для governor (как в Single выше).
    const uint64_t range_task_tsc = PoolTraceRing::ReadTsc() - range_t0;
    AddCpuNs(n, range_task_tsc);
    if (governor_enabled_.load(std::memory_order_relaxed))
      gov_busy_tsc_.fetch_add(range_task_tsc, std::memory_order_relaxed);
    batch->CreditDone(hi - lo);
    DetachCounted(n);
    n->state.store(JobNode::kDone, std::memory_order_release);
    WakeWaiters();
  }

  void RunNode(JobNode *n) {
    if (!n)
      return;
    n->state.store(JobNode::kRunning, std::memory_order_relaxed);
    // Жёсткая отмена — атомики по указателям из узла (без mtx_): объект жив,
    // пока узел посчитан. Мягкий stop scope — тот же флаг (ScopeExit поднимает
    // stop_requested до дренирования): задача с поднятым флагом до старта не
    // исполняется — сбрасывается с точным учётом.
    bool hard_cancelled = false;
    bool expired = false;
    if (n->owner_ptr &&
        n->owner_ptr->cancelled.load(std::memory_order_acquire) != 0)
      hard_cancelled = true;
    else if (n->scope_ptr &&
             n->scope_ptr->stop_requested.load(std::memory_order_acquire) != 0)
      hard_cancelled = true;
    // Кооперативные границы (зеркало Jobs_YieldNow): stop уже поднят —
    // не исполняем. SAM-163 (R-03): дедлайн, прошедший между PopLane и
    // стартом, — не сброс, а пометка late (задача выполняется).
    else if (n->stop_flag && *n->stop_flag != 0)
      hard_cancelled = true;
    else if (n->deadline_tick != 0 &&
             pool_tick_.load(std::memory_order_acquire) > n->deadline_tick)
      expired = true;
    if (hard_cancelled) {
      DropNode(n);
      return;
    }
    // SAM-163 (round-1 minor): late — раз на задачу: у Range-узлов один
    // ParallelFor-вызов — один учёт (первый опоздавший срез ставит флаг
    // батча), а не по числу срезов.
    if (expired &&
        (n->kind != JobNode::Kind::Range || n->batch == nullptr ||
         n->batch->late_reported.exchange(1, std::memory_order_acq_rel) ==
             0))
      MarkLate(n, pool_tick_.load(std::memory_order_acquire));
    ActiveJobExec exec{};
    exec.tid = std::this_thread::get_id();
    exec.owner_token = n->owner_token;
    exec.scope_id = n->scope_id;
    exec.parallel_slice = (n->kind == JobNode::Kind::Range);
    exec.lane = n->lane.load(std::memory_order_relaxed);
    exec.fn = (n->kind == JobNode::Kind::Range) ? nullptr : n->fn;
    exec.enqueue_ns = n->enqueue_ns;
    exec.wait_id = n->wait_id; // handle узла (у Range — тоже, SAM-163)
    const uint16_t slot = ClaimActiveSlot(exec);

    // SAM-120: EcoQoS на время Background-задачи, обратно — на
    // Default/Critical; только при смене флага между соседними задачами
    // (флаг pool.topology_aware, на однородном CPU тоже работает).
    // Игровой поток (helping в ParallelFor) не трогаем: душить QoS можно
    // только воркеры пула.
    {
      const uint8_t lane = n->lane.load(std::memory_order_relaxed);
      thread_local uint8_t tl_prev_lane = 0xFF;
      if (tl_InWorkerThread &&
          topology_aware_.load(std::memory_order_relaxed) &&
          EcoQoSSwitchNeeded(tl_prev_lane, lane))
        ApplyEcoQoS(lane == kTopoLaneBackground);
      tl_prev_lane = lane;
    }

    // Трейс start: номер процессора (нужен задаче топологии), CPU
    // запрашивается только при включённом трейсе. Поведение не меняем.
    // SAM-119: параллельные срезы делили бы один wait_id и перезаписали бы
    // друг друга при стыковке Start/End по job_id в экспорте, поэтому ключом
    // служит адрес узла (уникален, пока узел жив; FreeNode — после End).
    const uint64_t trace_job = (n->kind == JobNode::Kind::Range)
                                   ? reinterpret_cast<uint64_t>(n)
                                   : n->wait_id;
    RecordPoolTraceStart(n->owner_token, trace_job,
                             n->lane.load(std::memory_order_relaxed));
    JobNode *prev_node = tl_CurrentNode;
    const uint64_t prev_owner = tl_CurrentOwner;
    tl_CurrentNode = n;
    tl_CurrentOwner = n->owner_token;
    tl_WorkerOffset = 0;
    // SAM-121: границы задачи для учёта CPU по owner (rdtsc; перевод в нс
    // калибровкой SAM-111 в AddCpuNs). До Detach/Complete, пока owner_ptr жив.
    const uint64_t cpu_t0 = PoolTraceRing::ReadTsc();
    if (n->kind == JobNode::Kind::Single) {
      if (n->fn) {
        void *arg = (n->inline_size != 0) ? static_cast<void *>(n->inline_state)
                                         : n->ctx;
        InvokeJobVoidSEH(n->fn, arg);
      }
      tl_WorkerOffset = 0;
      // SAM-117: та же дельта — в загрузку воркеров для governor (одна
      // проверка флага + relaxed-add при включённом; при выключенном — ноль).
      const uint64_t task_tsc = PoolTraceRing::ReadTsc() - cpu_t0;
      AddCpuNs(n, task_tsc);
      if (governor_enabled_.load(std::memory_order_relaxed))
        gov_busy_tsc_.fetch_add(task_tsc, std::memory_order_relaxed);
      CompleteSingle(n);
    } else {
      RunRange(n);
    }
    // Трейс end (lock-free, поведение пула не меняет; тот же ключ, что в Start).
    RecordPoolTraceEnd(n->owner_token, trace_job,
                       n->lane.load(std::memory_order_relaxed));
    tl_CurrentNode = prev_node;
    tl_CurrentOwner = prev_owner;
    ReleaseActiveSlot(slot);
    FreeNode(n);
  }

  // Один полный опрос очередей без смены состояния: §6.7-М4 + R6 —
  // состарившиеся/urgent и Critical глобально первые (даже перед собственным
  // Default), затем свой дек (LIFO), кража (FIFO), остальные полосы.
  // Переложенный по boost узел НЕ возвращается (снова подберётся опросом из
  // laneq_); снятый из дека — уже без admission-резерва, как в PopLane.
  // Возвращает узел или nullptr.
  // Хвост опроса: нижние полосы порядком WorkerLaneOrder, lane 0 — строгим
  // правилом LaneAllowedForWorker (E при hetero+topo-aware его не берёт;
  // Critical уже разобран PopTopImpl выше). Для быстрых и при выключенном
  // флаге/однородном CPU — ровно старый порядок (Default, Background).
  JobNode *PopLowerFor(bool fast) {
    const bool aware = topology_aware_.load(std::memory_order_relaxed);
    const bool hetero = cpu_topo_.Heterogeneous();
    const auto order = WorkerLaneOrder(fast, aware, hetero);
    for (uint8_t lane : order) {
      if (!LaneAllowedForWorker(fast, aware, hetero, lane))
        continue;
      if (JobNode *n = PopLane(lane))
        return n;
    }
    return nullptr;
  }

  JobNode *TryGrabWork(uint32_t self, std::mt19937 &rng) {
    const bool fast = WorkerIsFast(self);
    for (;;) {
      if (JobNode *n = PopTopImpl(fast))
        return n;
      if (self < deques_.size()) {
        if (JobNode *n = deques_[self]->PopBottom()) {
          if (RequeueBoosted(n))
            continue; // поднят в laneq_ — опрос подберёт его оттуда
          ReleaseQueueSlot(n);
          return n;
        }
      }
      if (JobNode *n = TrySteal(self, rng)) {
        if (RequeueBoosted(n))
          continue;
        ReleaseQueueSlot(n);
        return n;
      }
      return PopLowerFor(fast);
    }
  }

  // Неразрушающая проверка «есть ли работа» для перепроверки перед сном и
  // цепного пробуждения. Тот же порядок, что TryGrabWork (полосы, свой дек,
  // чужие деки — крадомая работа тоже видна, иначе цепное пробуждение её
  // пропустит); acquire-пары — публикациям push (см. доказательство у
  // announce_). SizeApprox чужого дека — пара acquire-load, дёшево.
  bool HasQueuedWork(uint32_t self) const {
    if (!laneq_[0].Empty() || !laneq_[1].Empty() || !laneq_[2].Empty())
      return true;
    if (self < deques_.size() && deques_[self]->SizeApprox() > 0)
      return true; // свой дек — быстрый путь без скана
    for (size_t i = 0; i < deques_.size(); ++i) {
      if (i != self && deques_[i]->SizeApprox() > 0)
        return true;
    }
    return false;
  }

  // Адаптивный спин ищущего (§2.2): раунды кражи с экспоненциальной паузой,
  // затем SwitchToThread, затем парковка вызывающего. Возвращает узел или
  // nullptr (работы нет либо stopping_). Паузы — в пределах kSpinBudgetNs;
  // сам SwitchToThread под перегрузом может отдать квант длиннее бюджета,
  // поэтому бюджет перепроверяется и сразу после него — лишних раундов
  // поверх просрочки нет, следующий шаг уже парковка.
  JobNode *SpinSearch(uint32_t self, std::mt19937 &rng) {
    const uint64_t t0 = SteadyNs();
    uint32_t pause = 1;
    for (uint32_t round = 0; round < kSearchSpinRounds; ++round) {
      if (stopping_.load(std::memory_order_acquire))
        return nullptr;
      if (JobNode *n = TryGrabWork(self, rng))
        return n;
      if (SteadyNs() - t0 >= kSpinBudgetNs)
        break;
      if (round >= kSearchYieldFromRound) {
        SwitchToThread(); // квант — чужому потоку, не ядру игры вхолостую
        if (SteadyNs() - t0 >= kSpinBudgetNs)
          break;
      } else {
        const uint32_t budget =
            pause < kMaxSearchPause ? pause : kMaxSearchPause;
        for (uint32_t i = 0; i < budget; ++i)
          YieldProcessor();
        pause += pause; // экспонента, потолок — budget выше
      }
    }
    return nullptr;
  }

  // Цепное пробуждение (§2.2): ищущий, нашедший работу и оставивший в очереди
  // ещё, будит следующего — потоки поднимаются по одному на каждую порцию, а
  // не штормом. Вызывать ДО RunNode (перекрывает латентность wake исполнением).
  void ChainWakeIfMoreWork(uint32_t self) {
    if (HasQueuedWork(self))
      WakeSingleIfIdle(); // сам решает: wake лишь без ищущих при спящих
  }

  // Парковка на слове анонсов (§2.2): объявить сон (parked_++) → перепроверить
  // очереди → спать на WaitOnAddress. Возвращает false только на stopping_.
  bool ParkWorker(uint32_t self) {
    parked_.fetch_add(1, std::memory_order_acq_rel);
    pool_counters_.RecordPark(); // SAM-147: счётчик парковок
    // Холодный путь парковки (пул простаивает): запись трейса локов не берёт
    // (кольцо зарегистрировано на входе воркера), поведение не меняем.
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Park), 0, 0,
                    static_cast<uint32_t>(self));
    bool ok = true;
    for (;;) {
      uint32_t cur = announce_.load(std::memory_order_acquire);
      if (stopping_.load(std::memory_order_acquire)) {
        ok = false;
        break;
      }
      if (HasQueuedWork(self))
        break; // работа пришла между спином и сном — без сна
      // Ядро блокирует лишь при *announce==cur (см. доказательство), иначе —
      // немедленный возврат и перепроверка. Таймаут — страховка живости.
      WaitOnAddress(&announce_, &cur, sizeof(cur), kParkRevalidateMs);
    }
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Wake), 0, 0,
                    static_cast<uint32_t>(self));
    pool_counters_.RecordWake(); // SAM-147: счётчик пробуждений
    parked_.fetch_sub(1, std::memory_order_acq_rel);
    return ok;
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
    // Детерминированный сид жертвы кражи (SAM-158, §R-01): фиксированная
    // функция индекса воркера — тот же прогон даёт ту же последовательность
    // жертв (см. HelpVictimRng для helping-путей).
    std::mt19937 rng(self * 2654435761u + 0x9E3779B9u);
    // SAM-120: имя потока, CPU sets класса (P/E), ideal вне ядра игры
    // (ядро игры на старте обычно неизвестно — доберётся отложенно ниже).
    // Только при включённом флаге: при выключенном поведение как до задачи
    // (никаких новых syscalls, включая имя). Класс/L3 воркера уже назначены
    // под mtx_ до старта (ApplyTopologyLocked) — здесь только применение к
    // потоку, общей памяти не пишем, лок не нужен.
    if (topology_aware_.load(std::memory_order_relaxed)) {
      const uint32_t ord0 =
          (self < worker_fast_ord_.size()) ? worker_fast_ord_[self] : 0;
      ApplyWorkerTopology(self, WorkerIsFast(self), ord0, cpu_topo_,
                          game_cpu_ready_.load(std::memory_order_acquire),
                          game_cpu_key_.load(std::memory_order_acquire));
    }

    for (;;) {
      // Быстрый путь без searching-слота: при загруженном пуле спин и счётчик
      // вообще не трогаем. Порядок опроса — R6 (§6.7-М4 + EDF/старение/boost,
      // см. TryGrabWork): состарившиеся/urgent и Critical глобально первые,
      // затем свой дек, кража, остальные полосы. E-воркеры — своим порядком
      // (см. PopTopImpl/PopLowerFor).
      MaybeApplyIdealOnce(self); // SAM-120: холодный путь, обычно один флаг
      // SAM-117: неактивный воркер governor паркуется и не крадёт (при
      // выключенном флаге GovernorParked всегда false — путь как раньше).
      if (GovernorParked(self)) {
        if (!ParkGovernor(self))
          break; // stopping_: выход, join в Shutdown
        continue;
      }
      if (JobNode *n = TryGrabWork(self, rng)) {
        ChainWakeIfMoreWork(self);
        RunNode(n);
        continue;
      }
      // Пусто: только половина воркеров крутится в спине, остальные паркуются
      // на слове анонсов (SAM-116, без condvar и thundering herd).
      if (TryEnterSearching()) {
        JobNode *found = SpinSearch(self, rng);
        LeaveSearching();
        if (found) {
          ChainWakeIfMoreWork(self);
          RunNode(found);
          continue;
        }
      }
      if (!ParkWorker(self))
        break; // stopping_: выход, join в Shutdown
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
    // Начальная нарезка крупными чанками в очередь Default; воры и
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
      n->ResetPayload();
      n->kind = JobNode::Kind::Range;
      n->range_fn = fn;
      n->range_ctx = ctx;
      n->range_lo = lo;
      n->range_hi = (std::min)(count, lo + chunk);
      n->batch = &batch;
      n->owner_token = batch.owner_token;
      n->lane.store(1, std::memory_order_relaxed);
      n->enqueue_ns = SteadyNs();
      AssignWaitId(n); // SAM-163: у срезов тоже handle (см. AssignWaitId)
      const SubmitResult sr = SubmitNode(n);
      if (sr != SubmitResult::kOk) {
        // Останов или лимит admission: чанк — инлайн, как остаток выше.
        // kVoided: assist уже снял узел из очередей и провёл учёт
        // (Credit/Detach/Abandon) — инлайн БЕЗ повторного Credit/Free.
        for (uint32_t i = lo; i < (std::min)(count, lo + chunk); ++i)
          InvokeJobParItemSEH(fn, ctx, i);
        if (sr == SubmitResult::kRefused) {
          batch.CreditDone((std::min)(count, lo + chunk) - lo);
          FreeNode(n);
        }
      }
    }
    // SAM-116: fork не делает notify_all — каждый чанк выше прошёл через
    // SubmitNode→RouteNode→WakeSingleIfIdle (wake максимум одному спящему
    // и лишь при отсутствии ищущих), дальше рампа идёт цепным пробуждением
    // воркеров (без шторма).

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
    const uint16_t help_slot = ClaimActiveSlot(help_exec);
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
    ReleaseActiveSlot(help_slot);
  }

  // Путь Jobs_EnqueueAsync поверх Spawn без inline-state: явной полосы в
  // сигнатуре нет, поэтому Inherit-резолв как в SubmitDesc — полоса создателя
  // (эффективная, с учётом донаций), вне задачи пула — полоса текущей
  // подписки, иначе Default. Быстрый путь — без mtx_ (started_/
  // worker_count_ — атомики); инлайн при останове/admission — как раньше.
  void EnqueueAsync(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
    if (!fn || g_InDllDetach.load(std::memory_order_acquire))
      return;
    // Путь каждой задачи: только дешёвая проверка (калибровка уже была).
    EnsurePoolTraceCalibrated();
    if (stopping_.load(std::memory_order_acquire))
      return;
    if (!started_.load(std::memory_order_acquire)) {
      CalibratePoolTsc(); // до лока (~50 мс сна), как требует EnsureStartedLocked
      std::lock_guard<std::mutex> lock(mtx_);
      if (stopping_.load(std::memory_order_acquire))
        return;
      EnsureStartedLocked();
    }
    const bool pool_empty = worker_count_.load(std::memory_order_acquire) == 0;
    JobNode *n = pool_empty ? nullptr : AllocNode();
    if (n) {
      n->ResetPayload();
      n->fn = fn;
      n->ctx = ctx;
      n->owner_token = owner_token;
      // SAM-163 (R-02): без явной полосы — наследование как Inherit в
      // SubmitDesc (создатель/подписка/Default). orig_lane — база Unboost.
      uint8_t async_lane = 1;
      if (JobNode *creator = tl_CurrentNode)
        async_lane = ClampLane(creator->EffLane());
      else if (tl_SubLane != 0xFF)
        async_lane = ClampLane(tl_SubLane);
      n->lane.store(async_lane, std::memory_order_relaxed);
      n->orig_lane = async_lane;
      n->wait_id = (static_cast<uint64_t>(
                        n->generation.load(std::memory_order_relaxed))
                    << 32) |
                   n->slab_index;
      n->enqueue_ns = SteadyNs();
      const SubmitResult sr = SubmitNode(n);
      if (sr == SubmitResult::kOk)
        return;
      // kVoided: assist снял узел из очередей и учёл (Detach/Abandon) — работа
      // потеряна из очередей, исполняем инлайн БЕЗ FreeNode (узел уже в spill).
      if (sr == SubmitResult::kRefused)
        FreeNode(n);
    }
    // Пул недоступен/остановлен/admission: инлайн, как раньше.
    JobNode *prev_node = tl_CurrentNode;
    tl_CurrentNode = nullptr;
    tl_CurrentOwner = owner_token;
    InvokeJobVoidSEH(fn, ctx);
    tl_CurrentOwner = 0;
    tl_CurrentNode = prev_node;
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

  // SAM-115: EvictIfLocked/EvictScopeLocked удалены. Планировщик R6 тоже не
  // поддерживает выборочное выселение по предикату (интрузивные списки без
  // скана); queued-узлы отменяемого owner/scope сбрасываются лениво при взятии
  // (cancelled/stop-флаги в RunNode, как раньше сбрасывались узлы в деках).
  // Жадное выселение осталось только для main-tick очереди (её задачи — не
  // узлы и не посчитаны).
  size_t EvictOwnedLocked(uint64_t owner_token) {
    auto mt_new_end =
        std::remove_if(main_tick_queue_.begin(), main_tick_queue_.end(),
                       [owner_token](const MainTickJobItem &j) {
                         return j.owner_token == owner_token;
                       });
    const size_t erased = static_cast<size_t>(
        std::distance(mt_new_end, main_tick_queue_.end()));
    main_tick_queue_.erase(mt_new_end, main_tick_queue_.end());
    return erased;
  }

  // Чтение живого active-слота (сиквенс-лок): seq чётен и не изменился за
  // копию, busy==2 — слот наш (см. Claim). Порядок: seq(a, acquire) → busy →
  // копия → seq(b, acquire); публикация exec видна через release-пару со
  // вторым инкрементом. Рваное чтение при reuse отбрасывается (a != b).
  bool SlotLive(size_t i, ActiveJobExec &out) const {
    const uint32_t a = active_slots_[i].seq.load(std::memory_order_acquire);
    if ((a & 1u) != 0)
      return false;
    if (active_slots_[i].busy.load(std::memory_order_acquire) != 2)
      return false;
    out = active_slots_[i].exec;
    return active_slots_[i].seq.load(std::memory_order_acquire) == a;
  }

  // True, пока у owner_token есть активная работа, видимая не только потоку
  // self_tid: активные Singles владельца + активные срезы, приписанные
  // владельцу, + неприписанные (owner 0) срезы. Неприписанные — стековый
  // синхронный ParallelFor, обязанный завершиться до unload: ждём
  // консервативно (наследие прежней семантики).
  bool HasOwnedActiveLocked(uint64_t owner_token,
                            const std::thread::id &self_tid) const {
    ActiveJobExec act{};
    for (size_t i = 0; i < kMaxActiveSlots; ++i) {
      if (!SlotLive(i, act))
        continue;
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

  bool HasOwnedScopeActiveLocked(uint64_t scope_id,
                                 const std::thread::id &self_tid) const {
    if (scope_id == 0)
      return false;
    ActiveJobExec act{};
    for (size_t i = 0; i < kMaxActiveSlots; ++i) {
      if (!SlotLive(i, act))
        continue;
      if (act.tid == self_tid)
        continue;
      if (act.scope_id == scope_id)
        return true;
    }
    return false;
  }

  // Покой owner без сканов очередей: inflight==0 означает отсутствие и queued,
  // и running посчитанных узлов (каждый посчитанный ровно один раз
  // декрементирует: complete/drop; между inc и постановкой узел посчитан —
  // окно submit'а покой не ломает, а лишь откладывает). Foreign running виден
  // в active-слотах; собственные exec дренировщика исключаются через self_tid.
  bool OwnerQuietLocked(uint64_t owner_token,
                       const std::thread::id &self_tid) const {
    if (owner_token == 0)
      return true; // неприписанные — только через scope/активные срезы
    auto it = owner_states_.find(owner_token);
    const uint32_t inflight =
        (it != owner_states_.end())
            ? it->second->inflight.load(std::memory_order_acquire)
            : 0;
    return inflight == 0 && !HasOwnedActiveLocked(owner_token, self_tid);
  }

  // Жёсткий учёт scope: active растёт на submit/сплит и падает на
  // complete/drop — всё атомарно, без mtx_, поэтому active==0 означает «нет
  // неудавленных узлов scope» даже между inc и постановкой в очередь.
  // Собственные exec вызывающего вычитаются (self_n), как раньше, — иначе
  // ScopeExit из собственной задачи всегда уходил бы в карантин.
  // Точность без скана очередей: каждый running-узел scope имеет exec-запись
  // (HasOwnedScopeActiveLocked ловит чужие), а собственные exec 1:1 покрыты
  // self_n (main-tick/helper exec scope_id не несут); queued не покрыт ничем,
  // кроме active — и именно active<=self_n при отсутствии чужих exec даёт
  // queued==0: active = queued + running_own + running_foreign, foreign==0,
  // running_own==self_n ⇒ queued<=0.
  bool ScopeQuietLocked(uint64_t scope_id,
                        const std::thread::id &self_tid) const {
    if (scope_id == 0)
      return true;
    uint32_t self_n = 0;
    ActiveJobExec act{};
    for (size_t i = 0; i < kMaxActiveSlots; ++i) {
      if (!SlotLive(i, act))
        continue;
      if (act.tid == self_tid && act.scope_id == scope_id)
        ++self_n;
    }
    auto it = scopes_.find(scope_id);
    const uint32_t active =
        (it != scopes_.end())
            ? it->second->active.load(std::memory_order_acquire)
            : 0;
    return active <= self_n && !HasOwnedScopeActiveLocked(scope_id, self_tid);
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
                  parked_.load(std::memory_order_relaxed));
    OutputDebugStringA(msg);
    size_t shown = 0;
    ActiveJobExec act{};
    for (size_t i = 0; i < kMaxActiveSlots && shown < 16; ++i) {
      if (!SlotLive(i, act))
        continue;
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
    // Счётчики in-flight вместо сканов очередей (сканы удалены в SAM-115).
    {
      uint32_t owner_inf = 0, scope_act = 0;
      auto oi = owner_states_.find(owner_token);
      if (oi != owner_states_.end())
        owner_inf = oi->second->inflight.load(std::memory_order_acquire);
      auto si = scopes_.find(scope_id);
      if (si != scopes_.end())
        scope_act = si->second->active.load(std::memory_order_acquire);
      char line[160]{};
      std::snprintf(line, sizeof(line),
                    "[Fentanyl]   inflight owner=0x%llX:%u scope=0x%llX:%u "
                    "lanes=%lld/%lld/%lld\n",
                    static_cast<unsigned long long>(owner_token), owner_inf,
                    static_cast<unsigned long long>(scope_id), scope_act,
                    static_cast<long long>(laneq_[0].SizeApprox()),
                    static_cast<long long>(laneq_[1].SizeApprox()),
                    static_cast<long long>(laneq_[2].SizeApprox()));
      OutputDebugStringA(line);
    }
    for (const auto &dq : deques_) {
      const int64_t approx = dq->SizeApprox();
      if (approx == 0)
        continue;
      char line[160]{};
      std::snprintf(line, sizeof(line),
                    "[Fentanyl]   deque approx=%lld queued\n",
                    static_cast<long long>(approx));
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

  // Общий дренирующий цикл: выселение main-tick + ожидание покоя по счётчикам
  // in-flight + двойная проверка (закрывает enqueue-after-cancel гонку, как
  // раньше). timeout_ns=0 — бесконечно. Queued-узлы пула сбрасываются воркерами
  // при взятии (cancelled/stop-флаги), каждое завершение будит cancel_cv_
  // (только при drain_waiters_ > 0), цикл сходится.
  // Возвращает true, если покой наступил до таймаута. scope_only=true —
  // режим ScopeExit: чужую работу владельца не трогаем.
  bool DrainOwner(uint64_t owner_token, uint64_t scope_id, uint64_t timeout_ns,
                  bool scope_only = false) {
    const auto self_tid = std::this_thread::get_id();
    const uint64_t t0 = SteadyNs();
    uint32_t quiet_passes = 0;
    drain_waiters_.fetch_add(1, std::memory_order_acq_rel);
    for (;;) {
      {
        std::unique_lock<std::mutex> lock(mtx_);
        if (!scope_only)
          EvictOwnedLocked(owner_token);
        const bool owner_quiet =
            scope_only || OwnerQuietLocked(owner_token, self_tid);
        const bool done =
            owner_quiet && ScopeQuietLocked(scope_id, self_tid);
        if (done) {
          if (++quiet_passes >= 2) {
            drain_waiters_.fetch_sub(1, std::memory_order_acq_rel);
            return true;
          }
        } else {
          quiet_passes = 0;
        }
        if (timeout_ns != 0 && SteadyNs() - t0 > timeout_ns) {
          drain_waiters_.fetch_sub(1, std::memory_order_acq_rel);
          return false;
        }
        cancel_cv_.wait_for(lock, std::chrono::milliseconds(5), [&]() {
          const bool q = scope_only || OwnerQuietLocked(owner_token, self_tid);
          return g_HostProcessTerminating.load(std::memory_order_acquire) ||
                 (q && ScopeQuietLocked(scope_id, self_tid));
        });
        if (g_HostProcessTerminating.load(std::memory_order_acquire)) {
          drain_waiters_.fetch_sub(1, std::memory_order_acq_rel);
          return true;
        }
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
            s->second->stop_requested.store(1, std::memory_order_release);
        }
      }
      auto os = owner_states_.find(owner_token);
      if (os != owner_states_.end())
        os->second->cancelled.store(1, std::memory_order_release);
      struct_epoch_.fetch_add(1, std::memory_order_release); // сброс TLS-кэшей
    }
    // Будим запаркованных на WaitOnAddress: флаг поднят выше, воркеры увидят
    // cancelled через указатели узлов без mtx_. Wake ВНЕ лока (SAM-115).
    if (parked_.load(std::memory_order_acquire) > 0)
      WakeAllParked();
    // Дренирование с таймаутом (§6.4 Р7): зависший owner без scope больше
    // не блокирует reload/unload навсегда и молча.
    bool ok = DrainOwner(owner_token, 0, kOwnerDrainTimeoutNs, false);
    if (g_HostProcessTerminating.load(std::memory_order_acquire))
      return true;
    // Quiet обязан подтверждаться и ПОСЛЕ дрена, под mtx_: submit, начавшийся
    // до финального quiet-прохода DrainOwner и прошедший slow-resolve уже
    // после него, Attach'ится мимо проверки — зачистка обязана его увидеть,
    // иначе узел посчитается на объекте, который мы тут же вернём в pool, и
    // исполнится после unload. Короткие повторы вместо сразу-карантина:
    // гонщик быстро сбрасывается (cancelled уже поднят) или доходит сам.
    bool cleaned = false;
    const auto self_tid = std::this_thread::get_id();
    for (int retry = 0; ok && retry < 4 && !cleaned; ++retry) {
      {
        std::lock_guard<std::mutex> lock(mtx_);
        if (OwnerQuietLocked(owner_token, self_tid)) {
          // Успех: зачистка учёта. Объекты — в pool (память не unmap, см.
          // SubmitNode): quiet доказан, живых указателей нет. Epoch бамп —
          // инвалидация TLS-кэшей после erase. Gen бамп закрывает эру: поздний
          // Detach чужой эры пропустится вместо underflow.
          auto os = owner_scopes_.find(owner_token);
          if (os != owner_scopes_.end()) {
            for (uint64_t scope : os->second) {
              auto s = scopes_.find(scope);
              if (s != scopes_.end()) {
                s->second->gen.fetch_add(1, std::memory_order_release);
                scope_pool_.push_back(s->second);
                scopes_.erase(s);
              }
            }
            owner_scopes_.erase(os);
          }
          auto ost = owner_states_.find(owner_token);
          if (ost != owner_states_.end()) {
            ost->second->inflight.store(0, std::memory_order_relaxed);
            ost->second->cancelled.store(0, std::memory_order_relaxed);
            for (auto &q : ost->second->queued)
              q.store(0, std::memory_order_relaxed); // admission: та же эра
            ost->second->gen.fetch_add(1, std::memory_order_release);
            owner_pool_.push_back(ost->second);
            owner_states_.erase(ost);
          }
          struct_epoch_.fetch_add(1, std::memory_order_release);
          if (SteadyNs() - t0 > kDrainDiagThresholdNs)
            LogInflightLocked(owner_token, 0);
          cleaned = true;
        }
      }
      if (!cleaned)
        ok = DrainOwner(owner_token, 0, 50'000'000ULL, false);
    }
    bool wake_drain = false;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (!cleaned)
        LogInflightLocked(owner_token, 0);
      wake_drain = drain_waiters_.load(std::memory_order_relaxed) != 0;
    }
    if (wake_drain)
      cancel_cv_.notify_all(); // вне лока: будим параллельные дренировщики
    if (!cleaned)
      return false; // карантин: флаги/скоупы живы, unload запрещён
    return true;
  }

  bool IsMainThread() {
    std::lock_guard<std::mutex> lock(mtx_);
    return main_tid_set_ && std::this_thread::get_id() == main_tid_;
  }

  void DrainMainTickJobs() {
    // SAM-117: длительность continuations для governor (дешёвые часы только
    // при включённом флаге; при выключенном — одна проверка, поведения нет).
    const bool gov = governor_enabled_.load(std::memory_order_relaxed);
    const uint64_t drain_t0 = gov ? SteadyNs() : 0;
    uint64_t limit_seq = 0;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      // The drain always runs on the game/main thread: refresh the latch
      // so Jobs_IsMainThread stays correct across host restarts.
      main_tid_ = std::this_thread::get_id();
      main_tid_set_ = true;
      if (main_tick_queue_.empty()) {
        if (gov)
          gov_last_drain_ns_.store(SteadyNs() - drain_t0,
                                   std::memory_order_relaxed);
        return;
      }
      limit_seq = next_main_seq_;
    }
    for (;;) {
      MainTickJobItem job{};
      ActiveJobExec exec{};
      uint16_t slot = kNoSlot;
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
        slot = ClaimActiveSlot(exec);
      }

      // Main-tick задачи — не узлы пула: YieldNow внутри них — false.
      JobNode *prev_node = tl_CurrentNode;
      tl_CurrentNode = nullptr;
      // SAM-178 (K-15): задача приостановленного модуля не выполняется —
      // тот же гейт, что в EventBus::Publish (задача сбрасывается, очередь
      // дренируется дальше). Проверка после снятия mtx_ (IsSuspended берёт
      // lock менеджера), host-код вне образов модулей гейт не проходит.
      const bool suspended =
          job.fn != nullptr && GetModuleManager().AnySuspended() &&
          GetModuleManager().IsSuspendedCodeAddress(
              reinterpret_cast<const void *>(job.fn));
      if (job.fn && !suspended) {
        tl_CurrentOwner = job.owner_token;
        InvokeJobVoidSEH(job.fn, job.ctx);
        tl_CurrentOwner = 0;
      }
      tl_CurrentNode = prev_node;
      main_tick_drained_count_.fetch_add(1, std::memory_order_relaxed);
      ReleaseActiveSlot(slot);
    }
    if (gov)
      gov_last_drain_ns_.store(SteadyNs() - drain_t0, std::memory_order_relaxed);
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
      worker_count_.store(0, std::memory_order_release);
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
      to_join = std::move(workers_);
      workers_.clear();
      worker_count_.store(0, std::memory_order_release);
      // Деки не трогаем: воркеры (включая detached) могут дочитывать их при
      // выходе; деки живут до деструктора HostJobSystem.
      started_.store(false, std::memory_order_release);
      struct_epoch_.fetch_add(1, std::memory_order_release);
      mod_to_free = self_module_;
      self_module_ = nullptr;
    }

    // wake ВНЕ лока (требование SAM-115): запаркованных на WaitOnAddress
    // будит WakeAllParked, ждущих Join2 отпустит abandon ниже.
    WakeAllParked();
    cancel_cv_.notify_all();
    join_cv_.notify_all();

    if (!from_dll_detach) {
      for (auto &t : to_join) {
        if (t.joinable())
          t.join();
      }
      // Воркеры остановлены (join выше): ни один поток срезы больше не
      // исполняет, поэтому остатки Range донести до живых стековых батчей
      // безопасно. Узлы очередей — abandon (state cancelled + bump поколения):
      // ждущие Join2 видят терминальное состояние. Деки пересоздаём при
      // следующем EnsureStartedLocked: join гарантирует, что воркеры их больше
      // не читают (detach-путь ниже деки сохраняет).
      {
        // Воркеры уже join'нуты выше: PopBottom деков безопасен (владельцы мертвы),
        // assist сюда не конкурирует (он работает только в окне stopping_, а мы
        // его сейчас завершаем). Учёт — через общий AbandonQueuedNode.
        std::lock_guard<std::mutex> lock(mtx_);
        for (auto &dq : deques_) {
          while (JobNode *n = dq->PopBottom())
            AbandonQueuedNode(n);
        }
        deques_.clear();
        for (auto &lane : laneq_) {
          JobNode *dn = nullptr;
          while (lane.DrainOne(dn)) {
            AbandonQueuedNode(dn);
            dn = nullptr;
          }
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
        // Gen бамп при каждом возврате в pool (см. OwnerState::gen): поздний
        // Detach чужой эры пропустится вместо underflow.
        for (auto &kv : scopes_) {
          kv.second->gen.fetch_add(1, std::memory_order_release);
          scope_pool_.push_back(kv.second);
        }
        scopes_.clear();
        for (auto &kv : owner_states_) {
          kv.second->inflight.store(0, std::memory_order_relaxed);
          kv.second->cancelled.store(0, std::memory_order_relaxed);
          for (auto &q : kv.second->queued)
            q.store(0, std::memory_order_relaxed); // admission: та же эра
          kv.second->gen.fetch_add(1, std::memory_order_release);
          owner_pool_.push_back(kv.second);
        }
        for (auto &q : anon_queued_)
          q.store(0, std::memory_order_relaxed); // admission owner 0
        owner_states_.clear();
        owner_scopes_.clear();
        // SAM-162: закрепления эпох живут в кольце; рестарт пула их сбрасывает
        // (кольцо берёт только свой мьютекс — порядка с mtx_ не нарушает).
        g_Ind.snap_ring.Reset();
        // Slab-память и индексы сохраняются (монотонны, сброса нет): stale-handle
        // старых эпох распознаются по generation (RestartPool — только quiescent,
        // живых ждущих Join2 в этот момент нет по контракту).
        struct_epoch_.fetch_add(1, std::memory_order_release);
      }
      join_cv_.notify_all(); // вне локов: отпустить опоздавших ждущих Join2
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
      info.worker_count = worker_count_.load(std::memory_order_relaxed);
      info.queued_total = 0;
      for (const auto &lane : laneq_)
        info.queued_total += static_cast<uint32_t>(lane.SizeApprox());
      for (const auto &dq : deques_) {
        const int64_t approx = dq->SizeApprox();
        if (approx > 0)
          info.queued_total += static_cast<uint32_t>(approx);
      }
      uint32_t active = 0;
      for (size_t i = 0; i < kMaxActiveSlots; ++i) {
        if (active_slots_[i].busy.load(std::memory_order_acquire) == 2)
          ++active;
      }
      info.active_total = active;
    }
    info.worker_index = (tl_WorkerIndex >= 0)
                            ? static_cast<uint32_t>(tl_WorkerIndex)
                            : dota::kNoWorker;
    info.is_worker_thread = (tl_WorkerIndex >= 0) ? 1 : 0;
    info.is_main_thread = IsMainThread() ? 1 : 0;
    *out = info;
  }

  // SAM-158 (R-01): счётчики исполнителя в профиль (верб Jobs_PoolStats).
  // steals/parks/wakes — монотонные relaxed-счётчики горячего пути (чтение —
  // холодный путь); deque_depth_max — max SizeApprox по декам (приблизителен
  // под гонкой, точен в покое: в idle все деки пусты → 0). Список деков читаем
  // под mtx_ (стабильность вектора), воркеры при этом не останавливаются.
  void PoolStats(dota::JobsPoolStats *out) {
    if (!out)
      return;
    dota::JobsPoolStats s{};
    const PoolTraceCountersSnapshot snap = pool_counters_.Snapshot();
    s.steals = snap.steals;
    s.parks = snap.parks;
    s.wakes = snap.wakes;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      EnsureStartedLocked();
      s.worker_count = worker_count_.load(std::memory_order_relaxed);
      int64_t depth_max = 0;
      for (const auto &dq : deques_) {
        const int64_t d = dq->SizeApprox();
        if (d > depth_max)
          depth_max = d;
      }
      s.deque_depth_max =
          static_cast<uint32_t>((depth_max > 0) ? depth_max : 0);
    }
    *out = s;
  }

  void BeginTick(uint32_t tick, float frame_dt) {
    pool_tick_.store(tick, std::memory_order_release);
    NoteGameThreadCpu(); // SAM-120: статистика ядра игрового потока
    const uint64_t now_ns = SteadyNs();
    const uint64_t prev_start =
        tick_start_ns_.exchange(now_ns, std::memory_order_acq_rel);
    // SAM-117: окно кадра для Background (эксперимент, отдельный флаг).
    if (governor_frame_windows_.load(std::memory_order_relaxed))
      frame_window_end_ns_.store(
          now_ns + governor_window_ns_.load(std::memory_order_relaxed),
          std::memory_order_relaxed);
    // SAM-117: замер тика для governor (время хука→хук). При выключенном
    // флаге метрики не копятся, поведение — как раньше.
    if (governor_enabled_.load(std::memory_order_relaxed) && prev_start != 0 &&
        now_ns > prev_start)
      GovernorOnTick(now_ns - prev_start);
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

  // SAM-162: закрепление эпохи в COW-кольце (план v3 R-05 шаг 2). Пинит
  // версию с тиком tick (0 — head); каждый вызов — новый handle. 0 и
  // повторный/чужой Release — no-op. Кольцо сериализуется своим мьютексом.
  uint64_t SnapshotAcquire(uint32_t tick) {
    return g_Ind.snap_ring.Acquire(tick);
  }

  void SnapshotRelease(uint64_t snap_handle) {
    g_Ind.snap_ring.Release(snap_handle);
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
    // Объект — из pool/store (never unmap, см. SubmitNode), не по значению:
    // JobScope некопируем (атомики), узлы держат сырые указатели.
    JobScope *sp = nullptr;
    if (!scope_pool_.empty()) {
      sp = scope_pool_.back();
      scope_pool_.pop_back();
    } else {
      scope_store_.emplace_back(new JobScope());
      sp = scope_store_.back().get();
    }
    sp->id = id;
    sp->owner_token = owner_token;
    sp->stop_requested.store(0, std::memory_order_relaxed);
    sp->active.store(0, std::memory_order_relaxed);
    scopes_[id] = sp;
    owner_scopes_[owner_token].push_back(id);
    struct_epoch_.fetch_add(1, std::memory_order_release);
    return id;
  }

  // true = scope дренирован и закрыт. false = карантин: таймаут вышел, а
  // задачи с ctx в памяти плагина ещё живы — scope и счётчики оставлены как
  // есть (stop уже запрошен), unload/reload обязан дождаться CancelByOwner,
  // освобождать память плагина и выгружать модуль нельзя.
  bool ScopeExit(uint64_t scope_id) {
    if (scope_id == 0)
      return true;
    uint64_t owner = 0;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      auto it = scopes_.find(scope_id);
      if (it == scopes_.end())
        return true; // идемпотентно: повторный выход или чужой scope
      owner = it->second->owner_token;
      it->second->stop_requested.store(1, std::memory_order_release);
      // Queued-узлы scope сбрасываются при взятии (RunNode видит stop-флаг),
      // поэтому флаг ставим до дренирования. Epoch бамп — сброс TLS-кэшей.
      struct_epoch_.fetch_add(1, std::memory_order_release);
    }
    if (parked_.load(std::memory_order_acquire) > 0)
      WakeAllParked(); // wake ВНЕ лока (требование SAM-115)
    // Дренирование с таймаутом (§6.4 Р7): ждём кооперативного завершения.
    // Карантин вместо освобождения: возврат при живых задачах — это UAF при
    // reload, поэтому неуспех не стирает scope, а запрещает unload.
    // Quiet подтверждаем и ПОСЛЕ дрена, под mtx_ (та же гонка Attach-мимо-
    // проверки, что в CancelByOwner): зачистка scope только при повторном
    // quiet, иначе узел посчитается на возвращённом в pool объекте.
    bool ok = DrainOwner(owner, scope_id, kScopeDrainTimeoutNs, true);
    bool cleaned = false;
    const auto self_tid = std::this_thread::get_id();
    for (int retry = 0; ok && retry < 4 && !cleaned; ++retry) {
      {
        std::lock_guard<std::mutex> lock(mtx_);
        auto it = scopes_.find(scope_id);
        if (it != scopes_.end() && ScopeQuietLocked(scope_id, self_tid)) {
          // Gen бамп закрывает эру: поздний Detach чужой эры пропустится.
          it->second->gen.fetch_add(1, std::memory_order_release);
          scope_pool_.push_back(it->second); // quiet доказан — живых ссылок нет
          scopes_.erase(it);
          auto os = owner_scopes_.find(owner);
          if (os != owner_scopes_.end()) {
            auto &stack = os->second;
            stack.erase(std::remove(stack.begin(), stack.end(), scope_id),
                        stack.end());
            if (stack.empty())
              owner_scopes_.erase(os);
          }
          struct_epoch_.fetch_add(1, std::memory_order_release);
          cleaned = true;
        }
      }
      if (!cleaned)
        ok = DrainOwner(owner, scope_id, 50'000'000ULL, true);
    }
    bool wake_drain = false;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (!cleaned)
        LogInflightLocked(owner, scope_id);
      wake_drain = drain_waiters_.load(std::memory_order_relaxed) != 0;
    }
    if (wake_drain)
      cancel_cv_.notify_all(); // вне лока
    if (!cleaned)
      return false; // карантин: stop-флаг остаётся, unload добьёт CancelByOwner
    return true;
  }

  // SAM-115: FindWaitLocked удалён вместе с waits_ — handle декодируется
  // напрямую в узел (WaitHandle ниже).

  // Неблокирующая попытка взять чужую работу (для helping: Join2, YieldNow,
  // помогающий вызывающий ParallelFor). Воркер: urgent-состарившиеся, затем
  // Critical глобально (§6.7-М4), затем свой дек/steal, затем остальные полосы.
  // Возвращённый узел — уже без admission-резерва (снят как в PopLane);
  // переложенный по boost узел НЕ возвращается (снова подберётся опросом).
  // Выбор жертвы кражи — детерминированный ГПСЧ потока (SAM-158, §R-01): сид —
  // фиксированная функция индекса воркера (та же формула, что в WorkerLoop)
  // либо порядковый номер первого helping-обращения внешнего потока.
  // Детерминизм: воркерный путь — полный (тот же прогон — та же
  // последовательность жертв); внешний — только при том же порядке первых
  // обращений (порядок прихода потоков — гонка, межпрогонной
  // воспроизводимости для внешних потоков нет по построению). Без SteadyNs.
  // Сид фиксируется при первом обращении на потоке (thread_local): воркер к
  // этому моменту уже выставил tl_WorkerIndex.
  static std::mt19937 &HelpVictimRng() {
    thread_local std::mt19937 rng = [] {
      if (tl_WorkerIndex >= 0) {
        return std::mt19937(static_cast<uint32_t>(tl_WorkerIndex) *
                                2654435761u +
                            0x9E3779B9u);
      }
      // Атомарный счётчик вместо hash<thread::id>: сид не зависит от
      // непрозрачного хэша реализации и воспроизводим внутри прогона.
      static std::atomic<uint32_t> ext_seq{1};
      const uint32_t idx = ext_seq.fetch_add(1u, std::memory_order_relaxed);
      return std::mt19937(idx * 2654435761u + 0x9E3779B9u);
    }();
    return rng;
  }

  JobNode *HelpOnce() {
    if (tl_WorkerIndex >= 0 &&
        static_cast<size_t>(tl_WorkerIndex) < deques_.size()) {
      const bool fast =
          WorkerIsFast(static_cast<uint32_t>(tl_WorkerIndex));
      if (JobNode *n = PopTopImpl(fast))
        return n;
      if (JobNode *n = deques_[static_cast<size_t>(tl_WorkerIndex)]->PopBottom()) {
        if (RequeueBoosted(n))
          return nullptr;
        ReleaseQueueSlot(n);
        return n;
      }
      std::mt19937 &rng = HelpVictimRng();
      if (JobNode *n =
              TrySteal(static_cast<uint32_t>(tl_WorkerIndex), rng)) {
        if (RequeueBoosted(n))
          return nullptr;
        ReleaseQueueSlot(n);
        return n;
      }
      return PopLowerFor(fast);
    }
    if (!deques_.empty()) {
      std::mt19937 &rng = HelpVictimRng();
      std::uniform_int_distribution<size_t> pick(0, deques_.size() - 1);
      for (int k = 0; k < kStealTries; ++k) {
        if (JobNode *n = deques_[pick(rng)]->Steal()) {
          // Трейс steal помогающего вызывающего (поведение пула не меняет).
          RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Steal),
                          n->owner_token, TraceJobKey(n),
                          static_cast<uint32_t>(tl_WorkerIndex));
          pool_counters_.RecordSteal(); // счётчик, как в TryStealFiltered
          if (RequeueBoosted(n))
            return nullptr;
          ReleaseQueueSlot(n);
          return n;
        }
      }
    }
    if (JobNode *n = PopLane(1))
      return n;
    return PopLane(2);
  }

  // Горячий путь Spawn: без mtx_ и аллокаций на обычном пути (TLS-кэш узлов,
  // lock-free учёт и шарды планировщика). Холодные ветви — старт пула (mtx_),
  // stopping_, пустой реестр/лимит admission (→ kInvalidJob + причина).
  // reject — код SchedReject для TLS вызывающего (nullptr — не отчитываться,
  // внутренние submit ParallelFor/сплитов).
  uint64_t SubmitDesc(const dota::JobsTaskDesc *desc, uint8_t lane,
                      uint8_t *reject = nullptr) {
    auto set_reject = [&](uint8_t r) noexcept {
      if (reject)
        *reject = r;
    };
    // SAM-163: 0xFF (kInheritLane) — не отброс: резолвится ниже в полосу
    // создателя / текущей подписки / Default.
    if (!desc || !desc->fn || (lane > 2 && lane != 0xFF) ||
        desc->state_size > 64) {
      set_reject(SchedReject::kBadDesc);
      return 0;
    }
    if (g_InDllDetach.load(std::memory_order_acquire)) {
      set_reject(SchedReject::kNoPool);
      return 0;
    }
    // Путь каждой задачи: только дешёвая проверка (калибровка уже была).
    EnsurePoolTraceCalibrated();
    if (stopping_.load(std::memory_order_acquire)) {
      set_reject(SchedReject::kNoPool);
      return 0;
    }
    if (!started_.load(std::memory_order_acquire)) {
      // Старт — холодный путь под mtx_ (калибровка tsc ~50 мс — до лока).
      CalibratePoolTsc();
      std::lock_guard<std::mutex> lock(mtx_);
      if (stopping_.load(std::memory_order_acquire)) {
        set_reject(SchedReject::kNoPool);
        return 0;
      }
      EnsureStartedLocked();
    }
    if (worker_count_.load(std::memory_order_acquire) == 0) {
      // Пул недоступен: честный отказ (0 = не запущено), не тихий дроп
      // с handle, за которым ничего нет.
      set_reject(SchedReject::kNoPool);
      return 0;
    }
    // Уже протухший дедлайн — отказ сразу (не занимаем очередь задачей,
    // которая будет сброшена при взятии).
    if (desc->deadline_tick != 0 &&
        pool_tick_.load(std::memory_order_acquire) > desc->deadline_tick) {
      set_reject(SchedReject::kExpired);
      return 0;
    }
    JobNode *n = AllocNode();
    if (!n) {
      set_reject(SchedReject::kNoPool);
      return 0;
    }
    n->ResetPayload();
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
    // SAM-163 (R-02): Inherit (0xFF) — полоса создателя (эффективная, с учётом
    // донаций); вне задачи пула — полоса текущей подписки (EventBus::Publish
    // ставит tl_SubLane вокруг колбэка), иначе Default. orig_lane — база
    // возврата Unboost.
    uint8_t resolved_lane = lane;
    if (resolved_lane == 0xFF) {
      resolved_lane = 1;
      if (JobNode *creator = tl_CurrentNode)
        resolved_lane = ClampLane(creator->EffLane());
      else if (tl_SubLane != 0xFF)
        resolved_lane = ClampLane(tl_SubLane);
    }
    n->lane.store(resolved_lane, std::memory_order_relaxed);
    n->orig_lane = resolved_lane;
    n->enqueue_ns = SteadyNs();
    n->wait_id = (static_cast<uint64_t>(
                      n->generation.load(std::memory_order_relaxed))
                  << 32) |
                 n->slab_index;
    const uint64_t id = n->wait_id;
    const SubmitResult sr = SubmitNode(n);
    if (sr != SubmitResult::kOk) {
      // kRefused — admission (лимит) или транзиентная epoch-гонка: узел наш,
      // назад в кэш; вызывающий может повторить — причина Busy. kVoided —
      // assist уже учёл и убрал узел (Abandon) в окне Shutdown: handle не
      // выдаём, причина NoPool.
      if (sr == SubmitResult::kRefused) {
        FreeNode(n);
        set_reject(SchedReject::kBusy);
      } else {
        set_reject(SchedReject::kNoPool);
      }
      return 0;
    }
    set_reject(SchedReject::kNone);
    // Трейс submit (lock-free, поведение пула не меняет).
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Submit),
                    desc->owner_token, id,
                    static_cast<uint32_t>(tl_WorkerIndex));
    return id;
  }

  // Невалидная полоса — честный отказ (0), как LaneSubmit: тихого маппинга
  // в Default нет, SubmitDesc отклоняет lane>2 (кроме 0xFF-Inherit).
  // SAM-121: исход — в TLS вызывающего (потоковый LastRejectReason).
  uint64_t Spawn(const dota::JobsTaskDesc *desc) {
    // SAM-163: 0xFF (Inherit) резолвится в SubmitDesc, здесь — не отброс.
    if (!desc || (desc->lane > 2 && desc->lane != 0xFF)) {
      tl_LastReject = SchedReject::kBadDesc;
      return 0;
    }
    uint8_t r = SchedReject::kNone;
    const uint64_t h = SubmitDesc(desc, desc->lane, &r);
    tl_LastReject = (h != 0) ? SchedReject::kNone : r;
    return h;
  }

  // Полоса — явный параметр (побеждает desc->lane); Spawn читает desc->lane.
  uint64_t LaneSubmit(uint8_t lane, const dota::JobsTaskDesc *desc) {
    // SAM-163: 0xFF (Inherit) резолвится в SubmitDesc, здесь — не отброс.
    if (lane > 2 && lane != 0xFF) {
      tl_LastReject = SchedReject::kBadDesc;
      return 0;
    }
    uint8_t r = SchedReject::kNone;
    const uint64_t h = SubmitDesc(desc, lane, &r);
    tl_LastReject = (h != 0) ? SchedReject::kNone : r;
    return h;
  }

  // SAM-121: конфиг планировщика хоста (холодный путь; env — один раз при
  // первом старте пула, дальше только явные вызовы).
  void ApplySchedEnvOnce() {
    std::call_once(sched_env_once_, [this] {
      if (const char *v = std::getenv("FENTANYL_JOBS_AGING_TICKS")) {
        if (const unsigned long k = std::strtoul(v, nullptr, 10);
            k <= 1000000u)
          sched_aging_k_.store(static_cast<uint32_t>(k),
                               std::memory_order_relaxed);
      }
      if (const char *v = std::getenv("FENTANYL_JOBS_DRR_QUANTUM")) {
        if (const unsigned long q = std::strtoul(v, nullptr, 10);
            q >= 1u && q <= 1024u)
          sched_quantum_.store(static_cast<uint32_t>(q),
                               std::memory_order_relaxed);
      }
      if (const char *v = std::getenv("FENTANYL_JOBS_MAX_QUEUED")) {
        if (const unsigned long m = std::strtoul(v, nullptr, 10);
            m >= 1u && m <= 1000000u)
          sched_max_queued_.store(static_cast<uint32_t>(m),
                                  std::memory_order_relaxed);
      }
      // SAM-117: governor.enabled / governor.frame_windows (оба default off).
      // Применяются, только если переменная задана (=1): программный
      // SetGovernor до старта пула переменная без значения не перетирает.
      if (std::getenv(kGovernorEnabledEnv) != nullptr)
        governor_enabled_.store(ReadGovernorFlagEnv(kGovernorEnabledEnv),
                                std::memory_order_relaxed);
      if (std::getenv(kGovernorFrameWindowsEnv) != nullptr)
        governor_frame_windows_.store(
            ReadGovernorFlagEnv(kGovernorFrameWindowsEnv),
            std::memory_order_relaxed);
    });
  }

  bool SetScheduling(uint32_t aging_k, uint32_t quantum, uint32_t max_queued) {
    sched_aging_k_.store(aging_k, std::memory_order_relaxed);
    sched_quantum_.store(quantum >= 1u ? quantum : 1u,
                         std::memory_order_relaxed);
    sched_max_queued_.store(max_queued >= 1u ? max_queued : 1u,
                            std::memory_order_relaxed);
    return true;
  }

  bool SetOwnerWeight(uint64_t owner, uint32_t weight) {
    owner_weights_.Set(owner, weight);
    return true;
  }

  // SAM-117: флаги governor (холодный путь/тесты). Включение стартует с
  // полного состава (active = N, дальше решает Decide); выключение
  // возвращает всех и будит запаркованных. Frame windows — независимо.
  bool SetGovernor(bool enabled, bool frame_windows) {
    governor_enabled_.store(enabled, std::memory_order_relaxed);
    governor_frame_windows_.store(frame_windows, std::memory_order_relaxed);
    // Сброс окна метрик: после выкл/вкл первое решение не должно использовать
    // устаревшие сэмплы прошлого включения.
    gov_tick_sum_.store(0, std::memory_order_relaxed);
    gov_cont_sum_.store(0, std::memory_order_relaxed);
    gov_busy_sum_.store(0, std::memory_order_relaxed);
    gov_ticks_.store(0, std::memory_order_relaxed);
    const uint32_t n = worker_count_.load(std::memory_order_acquire);
    if (n != 0)
      governor_active_.store(n, std::memory_order_release);
    WakeAllParked(); // разбудить запаркованных governor (холодный путь)
    return true;
  }

  bool SetGovernorWindowNs(uint64_t ns) {
    governor_window_ns_.store(ns, std::memory_order_relaxed);
    return true;
  }

  uint32_t GovernorActiveWorkers() const noexcept {
    const uint32_t a = governor_active_.load(std::memory_order_acquire);
    if (a != 0)
      return a;
    return worker_count_.load(std::memory_order_acquire);
  }

  // Один тик окна метрик (нс). Вызывает GovernorApplyDecision каждые
  // window_ticks тиков. Тестовый крюк кормит синтетикой напрямую.
  void GovernorAddSample(uint64_t tick_ns, uint64_t cont_ns,
                         uint64_t busy_ns) {
    gov_tick_sum_.fetch_add(tick_ns, std::memory_order_relaxed);
    gov_cont_sum_.fetch_add(cont_ns, std::memory_order_relaxed);
    gov_busy_sum_.fetch_add(busy_ns, std::memory_order_relaxed);
    const uint32_t t = gov_ticks_.fetch_add(1, std::memory_order_relaxed) + 1;
    if (t % GovernorConfig{}.window_ticks == 0)
      GovernorApplyDecision();
  }

  void GovernorInjectTickForTest(uint64_t tick_ns, uint64_t cont_ns,
                                 uint64_t busy_ns) {
    GovernorAddSample(tick_ns, cont_ns, busy_ns);
  }

  // Решение раз в окно: Decide + применение (парковка/возврат + трейс).
  // Только игровой поток (из BeginTick) и тесты — конкурентных вызовов нет.
  void GovernorApplyDecision() {
    GovernorConfig cfg;
    cfg.tick_budget_ns = tick_budget_ns_.load(std::memory_order_relaxed);
    const uint32_t n = worker_count_.load(std::memory_order_acquire);
    if (n == 0)
      return;
    GovernorWindow w{};
    w.tick_ns_sum = gov_tick_sum_.exchange(0, std::memory_order_relaxed);
    w.cont_ns_sum = gov_cont_sum_.exchange(0, std::memory_order_relaxed);
    w.busy_ns_sum = gov_busy_sum_.exchange(0, std::memory_order_relaxed);
    w.ticks = cfg.window_ticks;
    uint32_t cur = governor_active_.load(std::memory_order_acquire);
    if (cur == 0)
      cur = n;
    const uint32_t next = GovernorDecide(w, cfg, cur, n);
    if (next == cur)
      return;
    governor_active_.store(next, std::memory_order_release);
    // Трейс решения: job_id = средний тик окна (нс), поле = from|to.
    const uint64_t avg =
        w.ticks != 0 ? w.tick_ns_sum / w.ticks : 0;
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Governor), 0, avg,
                    (cur << 16) | next);
    if (next > cur)
      WakeAllParked(); // вернули воркеров — разбудить спящих
  }

  // Замер тика для окна governor (только при включённом флаге): длительность
  // тика (хук→хук), доля continuations (прошлый DrainMainTickJobs), загрузка
  // воркеров (tsc→нс по калибровке трейса).
  void GovernorOnTick(uint64_t tick_dur_ns) {
    if (tick_dur_ns == 0)
      return;
    const uint64_t cont_ns =
        gov_last_drain_ns_.exchange(0, std::memory_order_relaxed);
    const uint64_t busy_tsc =
        gov_busy_tsc_.exchange(0, std::memory_order_relaxed);
    uint64_t busy_ns = 0;
    const double ns_per = PoolTraceNsPerTick();
    if (ns_per > 0.0 && busy_tsc != 0)
      busy_ns = static_cast<uint64_t>(static_cast<double>(busy_tsc) * ns_per);
    GovernorAddSample(tick_dur_ns, cont_ns, busy_ns);
  }

  // Неактивный (запаркованный governor) воркер: при выключенном флаге — никто.
  // Позиция удержания, а не индекс: E-воркеры (Background) паркуются первыми.
  bool GovernorParked(uint32_t self) const noexcept {
    if (!governor_enabled_.load(std::memory_order_relaxed))
      return false;
    const uint32_t active = governor_active_.load(std::memory_order_acquire);
    if (self >= worker_keep_pos_.size())
      return false;
    return worker_keep_pos_[self] >= active;
  }

  // Парковка неактивного воркера: спит на announce_, работу не берёт и не
  // крадёт (в TryGrabWork не заходит); просыпается только на stopping_ или
  // возврат в активные (спящий тоже пинается каждым submit, но сразу
  // перепроверяет флаг и спит дальше — без горячего цикла).
  bool ParkGovernor(uint32_t self) {
    parked_.fetch_add(1, std::memory_order_acq_rel);
    pool_counters_.RecordPark();
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Park), 0, 0,
                    static_cast<uint32_t>(self));
    bool ok = true;
    for (;;) {
      uint32_t cur = announce_.load(std::memory_order_acquire);
      if (stopping_.load(std::memory_order_acquire)) {
        ok = false;
        break;
      }
      if (!GovernorParked(self))
        break; // снова активен — за работу
      WaitOnAddress(&announce_, &cur, sizeof(cur), kParkRevalidateMs);
    }
    RecordPoolTrace(static_cast<uint32_t>(PoolTraceKind::Wake), 0, 0,
                    static_cast<uint32_t>(self));
    pool_counters_.RecordWake();
    parked_.fetch_sub(1, std::memory_order_acq_rel);
    return ok;
  }

  // Замерочный отчёт о потоках (кнопка меню, не блокирует UI: сессия 10 с в
  // откреплённом потоке, таблица — в лог). Внимание по времени жизни: сессия
  // захватывает this (g_JobSystem, static) на ~10 с — выгрузка DLL/разрушение
  // хоста в этом окне даст use-after-free; кнопка меню практически исключает
  // это окно, но выгружать хост до конца сессии нельзя.
  void StartThreadProfile() {
    ThreadProfileCallbacks cb;
    cb.tick_now = [this]() {
      return pool_tick_.load(std::memory_order_acquire);
    };
    cb.log_line = [](const char *line) {
      if (line)
        OutputDebugStringA(line);
    };
    StartThreadProfileSession(std::move(cb));
  }

  // Счётчики R6 для оверлея (R10) и governor (R5); 0 — owner неизвестен.
  uint64_t OwnerCpuNs(uint64_t owner) const {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = owner_states_.find(owner);
    return (it != owner_states_.end())
               ? it->second->cpu_ns.load(std::memory_order_relaxed)
               : 0;
  }

  uint64_t OwnerExpired(uint64_t owner) const {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = owner_states_.find(owner);
    return (it != owner_states_.end())
               ? it->second->expired.load(std::memory_order_relaxed)
               : 0;
  }

  // SAM-163 (R-03): опоздавшие задачи (выполнены после дедлайна, не сброшены).
  uint64_t OwnerLate(uint64_t owner) const {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = owner_states_.find(owner);
    return (it != owner_states_.end())
               ? it->second->late.load(std::memory_order_relaxed)
               : 0;
  }

  uint64_t OwnerLateTicks(uint64_t owner) const {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = owner_states_.find(owner);
    return (it != owner_states_.end())
               ? it->second->late_ticks.load(std::memory_order_relaxed)
               : 0;
  }

  uint64_t AgedPromoted() const noexcept {
    return aged_promoted_.load(std::memory_order_relaxed);
  }

  // SAM-147: отказы admission owner суммарно по полосам; 0 — owner неизвестен.
  uint64_t OwnerRejected(uint64_t owner) const {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = owner_states_.find(owner);
    if (it == owner_states_.end())
      return 0;
    uint64_t r = 0;
    for (auto &x : it->second->rejected)
      r += x.load(std::memory_order_relaxed);
    return r;
  }

  // SAM-147: хост-счётчики пула (холодное чтение для оверлея и тестов).
  PoolTraceCountersSnapshot PoolCountersSnapshot() const noexcept {
    return pool_counters_.Snapshot();
  }

  // SAM-147: снапшот страницы Perf. Только холодный путь (оверлей при
  // открытой странице, тесты): скан колец трейса + копия живого учёта.
  // Без вложенных локов: учёт копируется под mtx_, квоты модулей
  // запрашиваются уже без него (обратный порядок — у unload-пути
  // ModuleManager→пул, deadlock иначе).
  PoolTraceOwnersSnapshot SnapshotPoolTraceOwners() {
    PoolTraceOwnersSnapshot snap{};
    snap.counters = pool_counters_.Snapshot();
    snap.pool_tick = pool_tick_.load(std::memory_order_acquire);
    snap.tick_budget_ns = tick_budget_ns_.load(std::memory_order_acquire);
    {
      std::lock_guard<std::mutex> lock(g_Ind.mtx);
      snap.arena_used = g_Ind.arena_half_offset[g_Ind.arena_active];
      snap.arena_cap = IndustrialState::kArenaCap;
    }
    // Окно таймингов из колец трейса (best-effort, как экспорт Perfetto).
    std::vector<PoolTraceSampleEvent> samples;
    {
      std::lock_guard<std::mutex> lock(PoolTraceRingsMutex());
      for (PoolTraceRing *r : PoolTraceRings()) {
        if (!r)
          continue;
        const uint64_t h = r->Head();
        const uint64_t lo =
            h > PoolTraceRing::kCapacity ? h - PoolTraceRing::kCapacity : 0;
        for (uint64_t s = lo; s < h; ++s) {
          const PoolTraceEvent &e = r->At(s);
          const uint32_t base = PoolTraceKindBase(e.kind);
          if (base != static_cast<uint32_t>(PoolTraceKind::Start) &&
              base != static_cast<uint32_t>(PoolTraceKind::End) &&
              base != static_cast<uint32_t>(PoolTraceKind::TickBegin))
            continue;
          samples.push_back(
              PoolTraceSampleEvent{e.tsc, base, e.owner_token, e.job_id});
        }
      }
    }
    std::unordered_map<uint64_t, PoolTraceOwnerTiming> timings;
    uint64_t ticks = 0;
    BuildPoolTraceTimings(samples.data(), samples.size(),
                          PoolTraceNsPerTick(), timings, &ticks);
    struct Live {
      uint32_t q[3] = {0, 0, 0};
      uint64_t rej = 0;
      uint64_t def = 0;
      // SAM-163 (R-03): опоздавшие задачи — живой учёт, как queued/rejected.
      uint64_t late = 0;
      uint64_t late_ticks = 0;
    };
    std::unordered_map<uint64_t, Live> live;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      for (auto &kv : owner_states_) {
        Live l{};
        for (int i = 0; i < 3; ++i) {
          l.q[i] = kv.second->queued[i].load(std::memory_order_relaxed);
          l.rej += kv.second->rejected[i].load(std::memory_order_relaxed);
        }
        l.late = kv.second->late.load(std::memory_order_relaxed);
        l.late_ticks = kv.second->late_ticks.load(std::memory_order_relaxed);
        live[kv.first] = l;
      }
      // Pending main-tick continuations — пойдут в следующий тик.
      for (const auto &j : main_tick_queue_)
        live[j.owner_token].def++;
    }
    // Квоты — без mtx_ пула (см. порядок локов выше).
    std::unordered_map<uint64_t, std::pair<size_t, size_t>> quotas;
    for (auto &kv : live) {
      size_t used = 0, limit = 0;
      if (GetModuleManager().QuotaForOwner(kv.first, &used, &limit))
        quotas[kv.first] = {used, limit};
    }
    const uint64_t budget = snap.tick_budget_ns;
    auto emit = [&](uint64_t owner, const PoolTraceOwnerTiming *t,
                    const Live *l) {
      PoolTraceOwnerRow row{};
      row.owner = owner;
      if (t) {
        row.tasks = t->tasks;
        // Окно без TickBegin (< 1 тика, трейс только включили): весь CPU окна.
        row.cpu_per_tick_ns =
            ticks != 0 ? static_cast<double>(t->cpu_ns) /
                             static_cast<double>(ticks)
                       : static_cast<double>(t->cpu_ns);
        row.p50_ns = t->p50_ns;
        row.p99_ns = t->p99_ns;
      }
      if (l) {
        for (int i = 0; i < 3; ++i)
          row.queued[i] = l->q[i];
        row.admission_rejects = l->rej;
        row.deferred = l->def;
        row.late = l->late;
        row.late_ticks = l->late_ticks;
      }
      auto qit = quotas.find(owner);
      if (qit != quotas.end()) {
        row.quota_used = static_cast<uint64_t>(qit->second.first);
        row.quota_limit = static_cast<uint64_t>(qit->second.second);
      }
      row.over_budget = (budget != 0 && row.cpu_per_tick_ns >
                                             static_cast<double>(budget));
      snap.rows.push_back(row);
    };
    for (auto &kv : live) {
      auto tit = timings.find(kv.first);
      emit(kv.first, tit != timings.end() ? &tit->second : nullptr, &kv.second);
    }
    for (auto &kv : timings) {
      if (live.find(kv.first) != live.end())
        continue;
      emit(kv.first, &kv.second, nullptr);
    }
    std::sort(snap.rows.begin(), snap.rows.end(),
              [](const PoolTraceOwnerRow &a, const PoolTraceOwnerRow &b) {
                return a.cpu_per_tick_ns > b.cpu_per_tick_ns;
              });
    return snap;
  }

  // Терминальность handle: stale generation (узел переиспользован или слот не
  // выдавался) считается завершённым. Два чтения generation вокруг чтения
  // state: mismatch любого из них с hg означает, что наша инкарнация уже
  // завершилась и узел освобождён/переиспользован (bump при FreeNode/Abandon
  // строго предшествует ResetPayload/reuse), — handle терминален, даже если
  // прочитанный state выглядит терминальным или живым. Совпадение обоих чтений
  // доказывает, что прочитанный state принадлежит нашей инкарнации (других
  // мутаций state/gen у неё нет: run/drop ставят терминальный state той же
  // инкарнации и лишь затем идёт bump), — терминален iff state done/cancelled.
  // Однократный recheck только в done-ветви неверен: recycle между чтениями
  // даёт false для устаревшего handle, и stale-Join2 ждёт чужую инкарнацию.
  // Порядок: generation relaxed (толерантное сравнение, гонки нет — см.
  // WaitHandle), state acquire (пара к release-публикации завершения).
  bool IsHandleTerminal(JobNode *n, uint32_t hg) const noexcept {
    const uint32_t g1 = n->generation.load(std::memory_order_relaxed);
    const uint32_t st = n->state.load(std::memory_order_acquire);
    const uint32_t g2 = n->generation.load(std::memory_order_relaxed);
    if (g1 != hg || g2 != hg)
      return true;
    return st == JobNode::kDone || st == JobNode::kCancelled;
  }

  // Декодер handle → узел без локов: slab-память живёт до деструктора пула
  // (читаем всегда валидную память), границы — по atomic next_node_index_.
  // Синхронизация публикации slab: sequenced-before возврата handle тому же
  // потоку; чужому потоку — через sync вызывающего. Возвращает nullptr, если
  // ждать нечего (stale/невалидный handle).
  JobNode *DecodeHandle(uint64_t h) const noexcept {
    const uint32_t idx = static_cast<uint32_t>(h);
    if (idx == 0 || idx >= next_node_index_.load(std::memory_order_acquire))
      return nullptr;
    // Indices start at 1 (0 = kInvalidJob): slab k holds [1+64k, 64+64k],
    // matching AllocNodeSlow (slab_no = base / 64 with base = 1 + 64k).
    const uint32_t pos = idx - 1;
    JobNode *base =
        node_slabs_[pos / kNodeSlabSize].load(std::memory_order_acquire);
    if (!base)
      return nullptr;
    JobNode *n = base + (pos % kNodeSlabSize);
    return n->slab_index == idx ? n : nullptr; // layout guard
  }

  // Rayon join: ожидающий воркер сам ворует и исполняет чужую работу (helping),
  // пока handle не терминален; не-воркер ждёт блокирующе на join_cv_ по
  // предикату узла. 0 = пустой handle (no-op). Завершённый handle — только
  // атомарные загрузки, без локов и ожиданий. Протокол против потерянных
  // побудок: join_waiters_++ (acq_rel) ДО проверки предиката; completion
  // делает state-store(release) ДО проверки счётчика (acquire).
  void WaitHandle(uint64_t h) {
    JobNode *node = DecodeHandle(h);
    if (!node)
      return;
    // SAM-163: join себя — no-op. Своя задача не завершена по построению, а
    // helping её не подберёт (узел Running снят с очередей): без этого
    // воркер ждал бы сам себя до конца тика/пула.
    if (node == tl_CurrentNode)
      return;
    const uint32_t hg = static_cast<uint32_t>(h >> 32);
    if (IsHandleTerminal(node, hg))
      return;
    if (tl_WorkerIndex >= 0) {
      for (;;) {
        if (IsHandleTerminal(node, hg))
          return;
        if (JobNode *w = HelpOnce()) {
          RunNode(w);
          continue;
        }
        // Работы нет — короткий сон на join_cv_ (completion будит только при
        // join_waiters_ > 0; чужие completion дают ложные пробудки — предикат
        // перепроверяется, корректность не зависит от точности wakeup).
        join_waiters_.fetch_add(1, std::memory_order_acq_rel);
        {
          std::unique_lock<std::mutex> lock(join_mtx_);
          if (!IsHandleTerminal(node, hg))
            join_cv_.wait_for(lock, std::chrono::milliseconds(1), [&]() {
              return IsHandleTerminal(node, hg);
            });
        }
        join_waiters_.fetch_sub(1, std::memory_order_acq_rel);
      }
    } else {
      join_waiters_.fetch_add(1, std::memory_order_acq_rel);
      {
        std::unique_lock<std::mutex> lock(join_mtx_);
        join_cv_.wait(lock, [&]() { return IsHandleTerminal(node, hg); });
      }
      join_waiters_.fetch_sub(1, std::memory_order_acq_rel);
    }
  }

  void Join2(uint64_t a, uint64_t b) {
    // SAM-121: наследование приоритета — до ожидания: задача полосы L,
    // ждущая queued-задачу ниже L, поднимает её до L (только из задачи пула).
    MaybeBoost(a);
    if (b != 0 && b != a)
      MaybeBoost(b);
    if (a != 0)
      WaitHandle(a);
    if (b != 0 && b != a)
      WaitHandle(b);
    // Таблицы больше нет: узел переиспользуется сам, stale-handle безопасны.
  }

  // SAM-163 (R-03): явные вербы наследования приоритета (ABI Jobs_CurrentTask /
  // Jobs_BoostTask / Jobs_UnboostTask). Тонкие: вся механика — в MaybeBoost /
  // laneq_ выше, здесь только декодирование handle и границы no-op.
  // CurrentTask — handle задачи текущего воркера (wait_id узла), 0 вне пула.
  // Чтение wait_id своего узла во время исполнения: узел принадлежит воркеру
  // до Complete, гонки нет.
  uint64_t CurrentTask() const noexcept {
    const JobNode *n = tl_CurrentNode;
    return n ? n->wait_id : 0;
  }

  // BoostTask — отдать свой эффективный приоритет цели: та же донация, что в
  // Join2 (липкая min-wins; queued-цель поднимается, бегущей — только донация
  // для транзитивных join). Вне пула — no-op (MaybeBoost требует донора).
  void BoostTask(uint64_t target) { MaybeBoost(target); }

  // UnboostTask — снять ОДНУ донацию вызывающего и, когда доноров не осталось,
  // вернуть queued-цель на исходную полосу (orig_lane на submit).
  // Stale/невалидный handle — no-op. Пока доноры есть — флаг и полоса
  // сохраняются: один unlock при нескольких вейтерах чужие донации не стирает
  // (round-2 minor). Несбалансированный вызов (счётчик уже ноль — чужая доля,
  // например host-Join2) — тоже no-op, флаг не трогаем. Цель в деке вора
  // (lane там не менялась) или уже взята воркером — только учёт счётчика;
  // RequeueBoosted с активным флагом по-прежнему поднимет узел при взятии.
  void UnboostTask(uint64_t h) {
    if (h == 0)
      return;
    JobNode *target = DecodeHandle(h);
    if (!target)
      return;
    const uint32_t hg = static_cast<uint32_t>(h >> 32);
    if (target->generation.load(std::memory_order_relaxed) != hg)
      return; // stale handle
    // Снять одну долю с полом на нуле (защита от несбалансированных вызовов).
    uint32_t donors = target->boost_donors.load(std::memory_order_relaxed);
    while (donors > 0) {
      if (target->boost_donors.compare_exchange_weak(donors, donors - 1,
                                                    std::memory_order_relaxed,
                                                    std::memory_order_relaxed))
        break;
    }
    if (donors == 0)
      return; // снимать нечего — чужие донации (и флаг) не трогаем
    if (donors > 1)
      return; // остались доноры — флаг и полоса сохраняются
    target->boost_lane.store(0xFF, std::memory_order_relaxed);
    const uint8_t orig = ClampLane(target->orig_lane);
    const uint8_t cur =
        ClampLane(target->lane.load(std::memory_order_relaxed));
    // SAM-163: возврат сохраняет законный aging-промоушн: состарившийся
    // Background, поднятый свипом в Default, по чужому Unboost не уезжает в
    // хвост исходной полосы — остаётся в Default (в голову, как при свипе).
    // enqueue_tick после публикации только читается — гонки нет.
    uint8_t dest = orig;
    bool dest_head = false;
    if (orig == 2) {
      const SchedParams sp = LoadSchedParams();
      if (sp.aging_k != 0 &&
          static_cast<int32_t>(pool_tick_.load(std::memory_order_relaxed) -
                               target->enqueue_tick) >
              static_cast<int32_t>(sp.aging_k)) {
        dest = 1;
        dest_head = true;
      }
    }
    if (cur == dest)
      return;
    if (target->state.load(std::memory_order_acquire) != JobNode::kQueued)
      return; // исполняется/завершена: полоса уже не важна
    if (laneq_[cur].Remove(target, h)) {
      TransferQueueSlot(target, dest);
      target->lane.store(dest, std::memory_order_relaxed);
      if (dest_head)
        laneq_[dest].PushHead(target, owner_weights_);
      else
        laneq_[dest].Push(target, owner_weights_, dest <= 1);
    }
    // Remove мимо (дек вора / гонка взятия): доноров больше нет, узел исполнится
    // как есть — быстрее любой перекладки (как в MaybeBoost).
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
    // Scope-флаг — напрямую по указателю из узла (без mtx_): объект жив, пока
    // узел посчитан (см. SubmitNode).
    if (n->scope_ptr &&
        n->scope_ptr->stop_requested.load(std::memory_order_acquire) != 0)
      return true;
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

// SAM-164 (plan_v3 K-05, R-08): level-aware overload for inventoried verbs.
// Same observe-only contract as above (log + flight record, never trap; the
// pool keeps running, see docs/ida_contracts/orders_projectiles_plan.md F3).
// Additionally stashes the last trip for headless tests
// (FentanylWorkerMutationLastForTest). Release/dev behave the same: one
// thread-local check on an already cold path.
inline void NoteWorkerThreadMutation(const char *op,
                                     dota::abi::ApiVerbLevel level) noexcept {
  if (!host::tl_InWorkerThread)
    return;
  // SAM-164 round-1: Any verbs are callable from any thread, pool workers
  // included, so they never trip. Unmarked falls through to the game-only
  // message (R-08 default: an uninventoried verb runs on the game thread).
  if (level == dota::abi::ApiVerbLevel::Any)
    return;
  const bool game_only = level != dota::abi::ApiVerbLevel::Any &&
                         level != dota::abi::ApiVerbLevel::Draw;
  const std::string_view lv = dota::abi::LevelName(level);
  char msg[160]{};
  std::snprintf(msg, sizeof(msg),
                "[Fentanyl] %s from worker thread: requires %s (level %.*s)\n",
                op ? op : "?", game_only ? "game thread" : "non-worker thread",
                static_cast<int>(lv.size()), lv.data());
  OutputDebugStringA(msg);
  {
    std::lock_guard<std::mutex> lock(host::g_WorkerMutationMtx);
    std::memcpy(host::g_WorkerMutationLast, msg, sizeof(msg));
    ++host::g_WorkerMutationTrips;
  }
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
// SAM-174: tagged alloc (class + site), leak ledger, class stats, dev
// guard pages. All append-only; see the Mem_* block in bridge_def.hpp.
void *Mem_AllocTagged(size_t size, size_t align, uint8_t mem_class,
                      uint32_t file_hash, uint32_t line);
size_t Mem_LeakCount();
bool Mem_LeakAt(size_t index, dota::MemLeakInfo *out);
bool Mem_ClassStats(uint8_t mem_class, size_t *out_bytes, size_t *out_count);
bool Mem_ModuleClassStats(uint64_t module_id, uint8_t mem_class,
                          size_t *out_bytes, size_t *out_count);
void *Mem_AllocGuarded(size_t size, size_t align);
void *Mem_AllocGuardedForEnv(host::CoffEnvironment *env, size_t size,
                             size_t align, uint32_t file_hash, uint32_t line);
void *Mem_AllocGuardedAt(size_t size, size_t align, uint32_t file_hash,
                         uint32_t line);
void Mem_FreeGuarded(void *ptr);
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
// SAM-136: host-canonical data tables (globals, game_database). Defined in
// dedicated host TUs (data_tables_globals.cpp, data_tables_db.cpp) that own
// the generated tables; bound into CoreApiTable via DOTA_SDK_API_TABLE.
const dota::db::HeroSpec *Data_FindHeroSpec(dota::HeroId hero);
const dota::db::AbilitySpec *Data_FindAbilitySpec(dota::AbilityId ability);
const dota::db::ItemSpec *Data_FindItemSpec(dota::ItemId item);
const dota::globals::GlobalSpec *Data_FindGlobalSpec(uint32_t name_hash);
// SAM-136 round-1: thin reference plugin reads (no game_database in its TU).
std::span<const dota::ItemId> Data_LinkensPoppers();
float Data_ItemCastRange(dota::ItemId item);
// SAM-136 round-2: generic runtime lookups so thin TUs never parse the
// game_database/globals tables. Defined in the dedicated data-table TUs.
const dota::db::ThreatSpec *Data_FindThreatSpec(dota::BuffId buff);
std::span<const dota::db::RecipeSpec> Data_RecipesFor(dota::ItemId item);
std::span<const dota::AbilityId> Data_TalentsFor(dota::HeroId hero);
std::span<const dota::db::HeroFacetSpec> Data_FacetsFor(dota::HeroId hero);
const dota::db::HeroFacetSpec *Data_FindFacet(dota::HeroId hero,
                                             uint32_t name_hash);
size_t Data_GlobalCount();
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
void Entity_CacheStats(uint64_t *out_hits, uint64_t *out_misses); // SAM-174
void Entity_CacheStatsArm(bool enable); // SAM-174 round 1: arm the counter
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
// SAM-195 (plan_v3 R-21/F-24): host-owned executor dispatch (GameExec,
// PoolExec and IdleExec route here; реализация — exec_dispatch.cpp).
void Exec_EnqueueGame(void (*fn)(void *ctx), void *ctx, uint64_t owner_token);
void Exec_EnqueuePool(void (*fn)(void *ctx), void *ctx, uint64_t owner_token);
void Exec_EnqueueIdle(void (*fn)(void *ctx), void *ctx, uint64_t owner_token);
void Jobs_CancelByOwner(uint64_t owner_token);   // L7550
bool Jobs_IsMainThread();                        // L7576
// SAM-57: Jobs ABI v2 (реализация в schema_bridge_abi_services.cpp).
void Jobs_PoolInfo(dota::JobsPoolInfo *out);
void Jobs_PoolStats(dota::JobsPoolStats *out); // SAM-158 (R-01)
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
uint8_t Jobs_LastRejectReason(); // SAM-121 (реализация — schema_bridge_abi_services.cpp)
uint64_t Jobs_CurrentTask(); // SAM-163 (реализация — schema_bridge_abi_services.cpp)
void Jobs_BoostTask(uint64_t target); // SAM-163 (реализация — schema_bridge_abi_services.cpp)
void Jobs_UnboostTask(uint64_t target); // SAM-163 (реализация — schema_bridge_abi_services.cpp)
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
int32_t Menu_GetHotkeyVk(uint64_t widget_id);
int32_t Menu_GetHotkeyMode(uint64_t widget_id);
void Menu_SetHotkey(uint64_t widget_id, int32_t vk, int32_t mode);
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
void *Arena_AllocTagged(size_t bytes, size_t align,                    // SAM-174
                        uint8_t mem_class); // class travels to Mem_ClassStats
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
uint32_t Watchdog_GetLastElapsedUs();                             // L8873
bool Supervision_ReportComponentFault(uint32_t failed, uint32_t total,
                                      uint32_t *out_begin,
                                      uint32_t *out_count); // SAM-191 K-09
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
void Reload_StashState(const void *data, size_t size);            // SAM-129
size_t Reload_TakeState(void *out, size_t cap);                   // SAM-129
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
void Events_PostPing(dota::Handle source, dota::Vec3 pos,
                     dota::Enum::PingType type, float game_time);
size_t Events_CopyPings(dota::PingEventAbi *out, size_t max_count);
size_t Events_CopySounds(dota::SoundEventAbi *out, size_t max_count);
// SAM-124: fused SoA-фильтр снапшота (AVX2/SSE2 по cpuid, иначе SSE2 SDK).
size_t Snapshot_FilterUnits(const dota::SoAEntityView *view,
                            const dota::FilterSpec *spec, uint32_t *out_rows,
                            size_t cap); // host/src/snapshot_filter.cpp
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
// SAM-217: completed-zone counters (250 ms over-budget mark), headless
// Chrome-trace-compatible JSON export, and test reset.
struct ProfilerSnapshot {
  uint64_t total = 0;
  uint64_t over_budget = 0;
  uint64_t max_dur_ns = 0;
  size_t stored = 0;
  char max_name[48]{};
};
size_t Profiler_ExportJson(char *out, size_t cap);
// SAM-217: debug-overlay enable flag (menu command; Render_* verbs gate on
// it, default on in debug builds, off under NDEBUG per plan_v3 U-11).
bool DebugOverlays_IsEnabled();
void DebugOverlays_SetEnabled(bool on);
void Trace_ZoneBegin(const char *name, const char *file,
                     uint32_t line); // SAM-119: fn::Zone
void Trace_ZoneEnd(); // SAM-119: fn::Zone
// SAM-217 U-03/R-16: plugin Task publishes its suspended async stack
// (nullptr/empty erases the entry). Owner resolved like Trace_ZoneBegin.
void Inspector_PublishTaskStack(uint64_t task_key,
                                const fn::AsyncFrame *frame);
struct InspectorTaskView {
  uint64_t task_key = 0;
  uint64_t owner = 0;
  uint32_t frame_count = 0;
};
struct InspectorTaskFrameInfo {
  char file[96] = {};
  uint32_t line = 0;
};
size_t Inspector_TaskStackCount();
bool Inspector_TaskStackAt(size_t index, InspectorTaskView *out,
                           InspectorTaskFrameInfo *frames, size_t cap);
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
bool Trackers_GetLastDamage(
    dota::Handle target,
    dota::DamageEventAbi *out_event); // host/src/detail/umbrella_phase3.inl:105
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
uint32_t Sound_Play(dota::Hash32 sound_hash, dota::Vec3 pos, float volume,
                    dota::Handle source);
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
// SAM-127 in-game inspectors (defined in schema_bridge_inspector.cpp; the
// kHostTable in schema_bridge_events.cpp binds &host_impl::name per verb,
// so each new DOTA_SDK_API_TABLE verb needs a visible declaration here).
size_t Inspector_GetEntityFieldCount(
    dota::Handle target); // host/src/schema_bridge_inspector.cpp:75
bool Inspector_GetEntityFieldAt(
    dota::Handle target, size_t index,
    dota::InspectorFieldInfo
        *out); // host/src/schema_bridge_inspector.cpp:94
bool Inspector_GetEntityClass(
    dota::Handle target,
    dota::InspectorClassInfo *out); // host/src/schema_bridge_inspector.cpp:144
void Inspector_RegisterPlugin(
    std::string_view name,
    const void *instance); // host/src/schema_bridge_inspector.cpp:183
void Inspector_UnregisterPlugin(
    dota::Hash32 plugin_hash); // host/src/schema_bridge_inspector.cpp:205
void Inspector_RegisterPluginField(
    dota::Hash32 plugin_hash,
    const dota::InspectorFieldDesc
        *field); // host/src/schema_bridge_inspector.cpp:210
bool Inspector_ReadPluginField(
    dota::Hash32 plugin_hash, dota::Hash32 field_hash, void *out_bytes,
    size_t size); // host/src/schema_bridge_inspector.cpp:229
bool Inspector_WritePluginField(
    dota::Hash32 plugin_hash, dota::Hash32 field_hash, const void *src_bytes,
    size_t size); // host/src/schema_bridge_inspector.cpp:248
// SAM-127 round 2: plugin enumeration + entity detail for the overlay.
size_t Inspector_GetPluginCount();
bool Inspector_GetPluginAt(size_t index,
                           dota::InspectorPluginInfo *out);
size_t Inspector_GetPluginFieldCount(dota::Hash32 plugin_hash);
bool Inspector_GetPluginFieldAt(dota::Hash32 plugin_hash, size_t index,
                                dota::InspectorFieldDesc *out);
size_t Inspector_GetModifierCount(dota::Handle target);
bool Inspector_GetModifierAt(dota::Handle target, size_t index, char *name_out,
                             size_t name_cap, float *duration, int32_t *stacks,
                             bool *is_debuff);
size_t Inspector_GetAbilityCount(dota::Handle target);
bool Inspector_GetAbilityAt(dota::Handle target, size_t index, char *name_out,
                            size_t name_cap, int32_t *level);
float Inspector_EvalAbilitySpecial(dota::Handle ability, dota::Hash32 key_hash,
                                  int32_t level_override);
size_t Inspector_GetAbilitySpecialKeyCount(dota::Handle ability);
bool Inspector_GetAbilitySpecialKeyAt(dota::Handle ability, size_t index,
                                      dota::Hash32 *key_hash_out);
dota::Handle Inspector_PickUnitUnderCursor();
bool Inspector_MatchFieldFilter(std::string_view name,
                                std::string_view filter) noexcept;
void Inspector_QueuePluginEdit(dota::Hash32 plugin_hash,
                               dota::Hash32 field_hash, const void *src_bytes,
                               size_t size);
void Inspector_FlushPendingEdits();
// SAM-217: headless JSON snapshot of inspector state (no UI): registered
// plugins with their fields (paradigm nodes/statuses ride on plugin fields
// via Inspector_RegisterPluginField), recent live orders
// (recent_tagged_orders), debug-overlay flag and profiler counters.
// Truncation-safe: whole rows only, valid JSON always.
size_t Inspector_ExportSnapshotJson(char *out, size_t cap);

// SAM-206: dota::raw (kCapRaw), реализация — schema_bridge_unsafe.cpp.
bool Mem_ReadGuarded(uint64_t addr, void *out, size_t n,
                     std::string_view reason, dota::UnsafeFault *fault);
bool Mem_WriteGuarded(uint64_t addr, const void *in, size_t n,
                      std::string_view reason, dota::UnsafeFault *fault);
bool Unsafe_Guard(void (*thunk)(void *ctx), void *ctx, uint64_t addr_hint,
                  std::string_view reason, dota::UnsafeFault *fault);
bool Pattern_Resolve(dota::Hash32 module_hash, std::string_view signature,
                     uint32_t flags, std::string_view reason,
                     dota::UnsafePatternResult *out, dota::UnsafeFault *fault);
bool Module_Info(dota::Hash32 module_hash, std::string_view reason,
                 dota::UnsafeModuleInfo *out);
uint64_t Detour_Install(uint64_t target, void *destination,
                        void **out_original, std::string_view reason,
                        dota::UnsafeFault *fault);
bool Detour_Remove(uint64_t id);
uint64_t VmtHook_Install(uint64_t object, uint32_t slot, void *destination,
                         void **out_original, std::string_view reason,
                         dota::UnsafeFault *fault);
bool VmtHook_Remove(uint64_t id);
size_t Unsafe_LedgerCount();
bool Unsafe_LedgerAt(size_t index, dota::UnsafeLedgerEntry *out);

} // namespace host_impl

// SAM-179 (plan_v3 K-12/K-13): kernel file + timer verbs (impl in
// host/src/schema_bridge_kernel.cpp). Io_* открыты всем (cap 0): свой каталог
// всегда, вне своего — только с kCapFiles (проверка пути в вербе).
namespace host_impl {
int32_t Io_Load(const char *path, void *out, size_t cap, size_t *out_size) noexcept; // SAM-179
int32_t Io_Write(const char *path, const void *data, size_t size) noexcept; // SAM-179
int32_t Io_Append(const char *path, const void *data, size_t size) noexcept; // SAM-179
int32_t Io_Flush() noexcept; // SAM-179
uint64_t Timer_Arm(uint8_t clock, uint64_t delay_units, uint64_t period_units,
                   void (*fn)(void *ctx), void *ctx, uint64_t owner,
                   uint8_t level) noexcept; // SAM-179
bool Timer_Cancel(uint64_t timer_id) noexcept; // SAM-179
uint32_t Timer_CancelByOwner(uint64_t owner) noexcept; // SAM-179
uint32_t Timer_AliveCount(uint64_t owner) noexcept; // SAM-179
} // namespace host_impl

namespace host {
// SAM-179: отмена ядерных таймеров модуля (CloseOwner), прокачка колёс на
// тике (BeginTick) и сброс дописок (выгрузка). Impl — schema_bridge_kernel.cpp.
void TimerCancelForModule(uint64_t module_id) noexcept;
void KernelTimersPump(uint32_t tick_count) noexcept;
void IoFlushAll() noexcept;
void IoShutdown() noexcept;
// SAM-31: bounded damage history (cap 512) shared by Hook_Publish and the
// entity_hurt game-event translator. Zero game_time uses runtime game time.
void RecordDamageHistory(dota::Handle attacker, dota::Handle victim,
                         dota::Handle inflictor, float damage,
                         float game_time, uint32_t damage_bits);
} // namespace host
