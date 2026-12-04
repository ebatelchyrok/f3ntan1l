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

#include "host_core.hpp"
#include <array>
#include <atomic>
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

// moved verbatim: schema_bridge.cpp:888-922
struct ParallelBatch {
  void (*fn)(void *ctx, uint32_t idx) = nullptr;
  void *ctx = nullptr;
  uint32_t count = 0;
  uint32_t grain = 1;
  std::atomic<uint32_t> next_idx{0};
  uint32_t active_or_pending_workers = 0;
  std::condition_variable done_cv;
  // Owner snapshot taken from tl_CurrentOwner at ParallelFor entry.
  // 0 = unattributed: CancelByOwner waits for such slices conservatively.
  uint64_t owner_token = 0;
};

struct AsyncJobItem {
  enum class Kind : uint8_t { Single = 0, ParallelSlice = 1 };
  Kind kind = Kind::Single;
  uint64_t owner_token = 0;
  void (*fn)(void *ctx) = nullptr;
  void *ctx = nullptr;
  ParallelBatch *batch = nullptr;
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
  // True for ParallelFor slices (owner may be 0 = unattributed).
  bool parallel_slice = false;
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
  std::mutex mtx_;
  std::condition_variable work_cv_;
  std::condition_variable cancel_cv_;
  std::vector<std::thread> workers_;
  std::deque<AsyncJobItem> async_queue_;
  std::deque<MainTickJobItem> main_tick_queue_;
  std::vector<ActiveJobExec> active_execs_;
  uint64_t next_main_seq_ = 1;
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
    uint32_t hw = std::thread::hardware_concurrency();
    uint32_t n = (std::clamp)(hw > 0 ? hw - 1u : 1u, 1u, 8u);
    started_ = true;
    workers_.reserve(n);
    for (uint32_t i = 0; i < n; ++i) {
      workers_.emplace_back([this]() { WorkerLoop(); });
    }
  }

  void EraseActiveExecLocked(std::thread::id tid, uint64_t owner_token,
                             bool parallel_slice) {
    for (size_t i = active_execs_.size(); i > 0; --i) {
      if (active_execs_[i - 1].tid == tid &&
          active_execs_[i - 1].owner_token == owner_token &&
          active_execs_[i - 1].parallel_slice == parallel_slice) {
        active_execs_.erase(active_execs_.begin() +
                            static_cast<ptrdiff_t>(i - 1));
        break;
      }
    }
  }

  void WorkerLoop() {
    auto scratch = std::make_unique<WorkerScratchBlock>();
    tl_WorkerScratchPtr = scratch->data.data();
    tl_WorkerOffset = 0;
    tl_InWorkerThread = true;

    for (;;) {
      AsyncJobItem item{};
      {
        std::unique_lock<std::mutex> lock(mtx_);
        work_cv_.wait(lock, [this]() {
          return stopping_.load(std::memory_order_acquire) ||
                 !async_queue_.empty();
        });
        if (stopping_.load(std::memory_order_acquire) && async_queue_.empty()) {
          break;
        }
        item = async_queue_.front();
        async_queue_.pop_front();
        if (item.kind == AsyncJobItem::Kind::Single) {
          active_execs_.push_back(
              {std::this_thread::get_id(), item.owner_token, false});
        } else if (item.kind == AsyncJobItem::Kind::ParallelSlice &&
                   item.batch) {
          // Track parallel slices like Single jobs so CancelByOwner waits
          // for them. The batch outlives this entry: the ParallelFor caller
          // stays blocked until active_or_pending_workers reaches zero.
          active_execs_.push_back(
              {std::this_thread::get_id(), item.batch->owner_token, true});
        }
      }

      tl_WorkerOffset = 0;
      if (item.kind == AsyncJobItem::Kind::Single) {
        if (item.fn) {
          tl_CurrentOwner = item.owner_token;
          InvokeJobVoidSEH(item.fn, item.ctx);
          tl_CurrentOwner = 0;
        }
        tl_WorkerOffset = 0;
        {
          std::lock_guard<std::mutex> lock(mtx_);
          EraseActiveExecLocked(std::this_thread::get_id(), item.owner_token,
                                false);
          cancel_cv_.notify_all();
        }
      } else if (item.kind == AsyncJobItem::Kind::ParallelSlice && item.batch) {
        ParallelBatch *batch = item.batch;
        for (;;) {
          uint32_t beg = batch->next_idx.fetch_add(batch->grain,
                                                   std::memory_order_relaxed);
          if (beg >= batch->count)
            break;
          uint32_t end = (std::min)(batch->count, beg + batch->grain);
          for (uint32_t i = beg; i < end; ++i) {
            InvokeJobParItemSEH(batch->fn, batch->ctx, i);
            tl_WorkerOffset = 0;
          }
        }
        tl_WorkerOffset = 0;
        {
          std::lock_guard<std::mutex> lock(mtx_);
          EraseActiveExecLocked(std::this_thread::get_id(), batch->owner_token,
                                true);
          if (batch->active_or_pending_workers > 0) {
            --batch->active_or_pending_workers;
          }
          if (batch->active_or_pending_workers == 0) {
            batch->done_cv.notify_all();
          }
          cancel_cv_.notify_all();
        }
      }
    }

    tl_WorkerScratchPtr = nullptr;
    tl_WorkerOffset = 0;
    tl_InWorkerThread = false;
  }

public:
  ~HostJobSystem() {
    Shutdown(g_InDllDetach.load(std::memory_order_acquire),
             g_HostProcessTerminating.load(std::memory_order_acquire));
  }

  void ParallelFor(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
                   void *ctx) {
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

    ParallelBatch batch{};
    batch.fn = fn;
    batch.ctx = ctx;
    batch.count = count;
    // Attribute slices to the owner on whose behalf this call runs:
    // a Single/main-tick job sets tl_CurrentOwner around its body, so
    // plugin ParallelFor calls from inside a job are attributable.
    // Direct calls from unowned threads stay 0 (unattributed).
    batch.owner_token = tl_CurrentOwner;
    uint32_t queued_helpers = 0;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      EnsureStartedLocked();
      uint32_t n_workers = static_cast<uint32_t>(workers_.size());
      if (n_workers > 0 && !stopping_.load(std::memory_order_acquire)) {
        batch.grain = (std::max)(1u, count / ((n_workers + 1u) * 4u));
        uint32_t max_tasks = (count + batch.grain - 1u) / batch.grain;
        queued_helpers =
            (std::min)(n_workers, max_tasks > 1u ? max_tasks - 1u : 0u);
        batch.active_or_pending_workers = queued_helpers;
        for (uint32_t w = 0; w < queued_helpers; ++w) {
          AsyncJobItem item{};
          item.kind = AsyncJobItem::Kind::ParallelSlice;
          item.owner_token = batch.owner_token;
          item.batch = &batch;
          async_queue_.push_front(item);
        }
      }
    }
    if (queued_helpers > 0) {
      work_cv_.notify_all();
    }

    for (;;) {
      uint32_t beg =
          batch.next_idx.fetch_add(batch.grain, std::memory_order_relaxed);
      if (beg >= count)
        break;
      uint32_t end = (std::min)(count, beg + batch.grain);
      for (uint32_t i = beg; i < end; ++i) {
        InvokeJobParItemSEH(fn, ctx, i);
      }
    }

    if (queued_helpers > 0) {
      std::unique_lock<std::mutex> lock(mtx_);
      for (auto it = async_queue_.begin(); it != async_queue_.end();) {
        if (it->kind == AsyncJobItem::Kind::ParallelSlice &&
            it->batch == &batch) {
          it = async_queue_.erase(it);
          if (batch.active_or_pending_workers > 0) {
            --batch.active_or_pending_workers;
          }
        } else {
          ++it;
        }
      }
      batch.done_cv.wait(
          lock, [&batch]() { return batch.active_or_pending_workers == 0; });
    }
  }

  void EnqueueAsync(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
    if (!fn || g_InDllDetach.load(std::memory_order_acquire))
      return;
    // Decide under the lock, invoke outside it: running plugin code while
    // holding mtx_ would serialize the pool and risk lock-order inversion
    // with jobs that re-enter the job system.
    bool run_inline = false;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (stopping_.load(std::memory_order_acquire))
        return;
      EnsureStartedLocked();
      if (workers_.empty()) {
        run_inline = true;
      } else {
        AsyncJobItem item{};
        item.kind = AsyncJobItem::Kind::Single;
        item.owner_token = owner_token;
        item.fn = fn;
        item.ctx = ctx;
        async_queue_.push_back(item);
      }
    }
    if (run_inline) {
      tl_CurrentOwner = owner_token;
      InvokeJobVoidSEH(fn, ctx);
      tl_CurrentOwner = 0;
    } else {
      work_cv_.notify_one();
    }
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

  // Evicts queued work owned by owner_token. Erasing a queued
  // ParallelSlice also retires its pending-worker slot so the owning
  // ParallelFor's done_cv accounting stays exact. Returns evicted count.
  size_t EraseQueuedOwnedLocked(uint64_t owner_token) {
    size_t erased = 0;
    for (auto it = async_queue_.begin(); it != async_queue_.end();) {
      const bool owned_single = it->kind == AsyncJobItem::Kind::Single &&
                                it->owner_token == owner_token;
      const bool owned_slice = it->kind == AsyncJobItem::Kind::ParallelSlice &&
                               it->batch &&
                               it->batch->owner_token == owner_token;
      if (owned_single || owned_slice) {
        if (owned_slice) {
          if (it->batch->active_or_pending_workers > 0) {
            --it->batch->active_or_pending_workers;
          }
          if (it->batch->active_or_pending_workers == 0) {
            it->batch->done_cv.notify_all();
          }
        }
        it = async_queue_.erase(it);
        ++erased;
      } else {
        ++it;
      }
    }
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

  // True while owner_token still has in-flight work visible to a thread
  // other than self_tid: active Singles of the owner, active slices
  // attributed to the owner, or unattributed (owner 0) active slices.
  // Unattributed slices are stack-bound synchronous ParallelFor work that
  // must finish before any module unload, so they are waited on
  // conservatively.
  bool HasOwnedInflightLocked(uint64_t owner_token,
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

  bool HasOwnedQueuedLocked(uint64_t owner_token) const {
    for (const auto &j : async_queue_) {
      if (j.kind == AsyncJobItem::Kind::Single && j.owner_token == owner_token)
        return true;
      if (j.kind == AsyncJobItem::Kind::ParallelSlice && j.batch &&
          j.batch->owner_token == owner_token)
        return true;
    }
    for (const auto &j : main_tick_queue_) {
      if (j.owner_token == owner_token)
        return true;
    }
    return false;
  }

  void CancelByOwner(uint64_t owner_token) {
    // Run-to-completion by design: evict queued work, then wait for active
    // work. The loop closes the enqueue-after-cancel race: a job that
    // enqueues follow-up work for the same owner while we wait is picked up
    // by the next pass instead of leaking past OnUnload. No timeout return:
    // callers must not unload a module with live jobs.
    const auto self_tid = std::this_thread::get_id();
    uint64_t erased_total = 0;
    uint32_t passes = 0;
    for (;;) {
      ++passes;
      size_t erased = 0;
      {
        std::lock_guard<std::mutex> lock(mtx_);
        erased = EraseQueuedOwnedLocked(owner_token);
        erased_total += erased;
      }
      {
        std::unique_lock<std::mutex> lock(mtx_);
        cancel_cv_.wait(lock, [&]() {
          if (g_HostProcessTerminating.load(std::memory_order_acquire))
            return true;
          return !HasOwnedInflightLocked(owner_token, self_tid);
        });
      }
      if (g_HostProcessTerminating.load(std::memory_order_acquire))
        break;
      {
        std::lock_guard<std::mutex> lock(mtx_);
        if (erased == 0 && !HasOwnedQueuedLocked(owner_token) &&
            !HasOwnedInflightLocked(owner_token, self_tid))
          break;
      }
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
      {
        std::lock_guard<std::mutex> lock(mtx_);
        if (main_tick_queue_.empty() ||
            main_tick_queue_.front().seq >= limit_seq) {
          break;
        }
        job = main_tick_queue_.front();
        main_tick_queue_.pop_front();
        active_execs_.push_back(
            {std::this_thread::get_id(), job.owner_token, false});
      }

      if (job.fn) {
        tl_CurrentOwner = job.owner_token;
        InvokeJobVoidSEH(job.fn, job.ctx);
        tl_CurrentOwner = 0;
      }
      main_tick_drained_count_.fetch_add(1, std::memory_order_relaxed);

      {
        std::lock_guard<std::mutex> lock(mtx_);
        EraseActiveExecLocked(std::this_thread::get_id(), job.owner_token,
                              false);
        cancel_cv_.notify_all();
      }
    }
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
      for (auto &item : async_queue_) {
        if (item.kind == AsyncJobItem::Kind::ParallelSlice && item.batch) {
          if (item.batch->active_or_pending_workers > 0) {
            --item.batch->active_or_pending_workers;
          }
          if (item.batch->active_or_pending_workers == 0) {
            item.batch->done_cv.notify_all();
          }
        }
      }
      async_queue_.clear();
      main_tick_queue_.clear();
      to_join = std::move(workers_);
      workers_.clear();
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
void Jobs_EnqueueAsync(void (*fn)(void *ctx), void *ctx,
                       uint64_t owner_token); // L7533
void Jobs_EnqueueMainTick(void (*fn)(void *ctx), void *ctx,
                          uint64_t owner_token); // L7541
void Jobs_CancelByOwner(uint64_t owner_token);   // L7550
bool Jobs_IsMainThread();                        // L7576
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
