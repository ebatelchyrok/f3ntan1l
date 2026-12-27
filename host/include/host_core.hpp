#pragma once

#include "coff_env.hpp"
#include "edition_gate.hpp"
#include "kernel_process.hpp"
#include "dota/fentanyl.hpp"
#include "dota/player_resource_abi.hpp"
#include "manual_map.hpp"
#include <Windows.h>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <vector>

namespace host {

struct MockUnit {
  dota::HeroInfo info{};
  std::string unit_name;
  std::string class_name;
  dota::Hash32 class_hash = 0;
  bool is_local_hero = false;
  std::vector<dota::Handle> abilities;
  std::vector<dota::Handle> items;
  std::vector<dota::Handle> buffs;
};

struct MockAction {
  dota::ActionInfo info{};
  std::string name;
  std::string class_name;
  int32_t charges = 0;
  int32_t cost = 0;
  bool is_item = false;
  std::unordered_map<dota::Hash32, float> special_values;
};

struct MockBuff {
  dota::Handle id{};
  dota::Handle parent{};
  std::string name;
  dota::Hash32 name_hash = 0;
  float duration = 0.0f;
  float die_time = 0.0f;
  int32_t stacks = 0;
  bool is_debuff = false;
  dota::Handle caster{};
  dota::Handle ability{};
};

struct MockInputState {
  dota::Vec2 cursor_screen{};
  dota::Vec3 cursor_world{};
  dota::Handle under_cursor{};
  std::unordered_map<uint32_t, bool> keys_down;
  std::unordered_map<uint32_t, bool> prev_keys_down;
  std::unordered_map<uint32_t, bool> pressed_this_tick;
};

// M3 projectile read-poll hardening (host-internal only; never ABI, never
// sdk/include). Entity handles/entindexes recycle and combatlog names never
// establish identity, so each live handle_id carries a monotonic generation
// plus a last-seen timestamp: stale entries expire by TTL and a recycled
// handle_id (same id, different source/target fingerprint) bumps generation
// instead of aliasing the previous projectile. Capacity mirrors the engine
// C_DOTA_ProjectileManager MAX_PROJECTILES array (1024).
struct ProjectileTrackState {
  static constexpr size_t kStoreCap = 1024;
  static constexpr float kTtlSec = 30.0f;
  // handle_id -> monotonic generation (recycling guard).
  std::unordered_map<uint32_t, uint64_t> generation_by_handle;
  // handle_id -> last game_time the id was observed live.
  std::unordered_map<uint32_t, float> last_seen_by_handle;
  // handle_id -> source/target identity fingerprint (recycle detector).
  std::unordered_map<uint32_t, uint64_t> fingerprint_by_handle;
  uint64_t generation_seq = 1;
};

struct MockFieldMeta {
  std::string name;
  std::string type;
};

struct MockWorldState {
  std::mutex mtx;
  bool enabled = false;
  bool in_game = false;
  float game_time = 0.0f;
  float dota_time = 0.0f;
  int32_t game_state = 0;
  int32_t game_mode = 0;
  bool is_daytime = true;
  bool game_paused = false;
  bool input_captured = false;
  bool is_nightstalker_night = false;
  float time_of_day = 0.5f;
  std::array<float, 15> glyph_cooldown_until{};
  std::array<float, 15> scan_cooldown_until{};
  std::array<int32_t, 15> scan_charges{};
  uint64_t next_handle_seq = 1;
  dota::Handle local_hero{};
  int32_t local_player_id = 0;

  std::unordered_map<uint64_t, MockUnit> units;
  std::vector<uint64_t> unit_order;
  std::unordered_map<uint64_t, MockAction> actions;
  std::unordered_map<uint64_t, MockBuff> buffs;
  std::unordered_map<uint64_t,
                     std::unordered_map<dota::Hash32, std::vector<uint8_t>>>
      schema_fields;
  // SAM-127 round 2: field name/type metadata for the inspector (hashes
  // from MockSetSchemaField are not reversible); filled by
  // MockDefineSchemaFieldMeta, merged on enumeration.
  std::unordered_map<uint64_t,
                     std::unordered_map<dota::Hash32, MockFieldMeta>>
      schema_field_meta;

  std::vector<dota::TreeInfoAbi> trees;
  std::vector<dota::RuneInfoAbi> runes;
  std::vector<dota::PhysicalItemInfoAbi> physical_items;
  std::vector<dota::ThinkerInfoAbi> thinkers;
  std::vector<dota::WardInfoAbi> wards;
  std::vector<dota::TrackingProjectileAbi> tracking_projectiles;
  std::vector<dota::LinearProjectileEventAbi> linear_projectiles;
  std::vector<dota::AttackEventAbi> attacks;
  std::vector<dota::TrackingProjectileAbi> pending_tracking_events;
  std::vector<dota::AttackEventAbi> pending_attack_events;

  std::unordered_map<int32_t, dota::PlayerEconomyAbi> economies;
  std::unordered_map<int32_t, dota::PlayerInfoAbi> player_identities;
  std::unordered_map<int32_t, dota::PlayerResourceStatsAbi>
      player_resource_stats;
  // Keyed by static_cast<uint8_t>(dota::Enum::TeamNum).
  std::unordered_map<uint8_t, dota::TeamStatsAbi> team_stats;
  std::unordered_map<int32_t, std::vector<dota::Hash32>> quick_buy;
  std::unordered_map<dota::Hash32, int32_t> item_costs;
  std::unordered_map<dota::Hash32, std::array<int32_t, 15>> item_stock;

  MockInputState input{};
  dota::CameraStateAbi camera{};
  std::unordered_map<dota::Hash32, float> cvar_floats;
  std::unordered_map<dota::Hash32, int32_t> cvar_ints;
  std::unordered_map<dota::Hash32, std::string> cvar_strings;
  std::unordered_map<dota::Hash32, dota::Rect> panorama_panels;
  std::unordered_map<dota::Hash32, bool> panorama_visible;
  std::vector<dota::OrderEvent> recorded_orders;
};

extern MockWorldState g_Mock;

void MockReset();
void MockSetTime(float game_time, float dota_time, int32_t game_state,
                 bool is_daytime);
uint64_t MockSpawnUnit(const dota::HeroInfo *info, const char *unit_name,
                       const char *class_name, bool is_local_hero);
void MockDestroyEntity(uint64_t handle_raw);
uint64_t MockAddAction(uint64_t owner_raw, const dota::ActionInfo *info,
                       const char *ability_name, int32_t charges, int32_t cost);
void MockSetSpecialValue(uint64_t action_raw, uint32_t key_hash, float value);
void MockSetSchemaField(uint64_t target_raw, uint32_t field_hash,
                        const void *bytes, size_t size);
void MockDefineSchemaFieldMeta(uint64_t target_raw, uint32_t field_hash,
                                    const char *name, const char *type);
uint64_t MockAddBuff(uint64_t parent_raw, const char *buff_name, float duration,
                     float die_time, int32_t stacks, bool is_debuff,
                     uint64_t caster_raw, uint64_t ability_raw);
void MockAddTree(const dota::TreeInfoAbi *info);
void MockAddRune(const dota::RuneInfoAbi *info);
void MockAddPhysicalItem(const dota::PhysicalItemInfoAbi *info);
void MockAddThinker(const dota::ThinkerInfoAbi *info);
void MockAddWard(const dota::WardInfoAbi *info);
void MockAddTrackingProjectile(const dota::TrackingProjectileAbi *info);
void MockAddAttack(const dota::AttackEventAbi *info);
void MockSetPlayerEconomy(const dota::PlayerEconomyAbi *info);
void MockSetPlayerIdentity(const dota::PlayerInfoAbi *info);
void MockSetPlayerResourceStats(const dota::PlayerResourceStatsAbi *info);
void MockSetTeamStats(const dota::TeamStatsAbi *info);
void MockSetInput(dota::Vec2 screen_pos, dota::Vec3 world_pos,
                  uint64_t under_cursor_raw, uint32_t down_vk);
void MockSetConVarFloat(uint32_t cvar_hash, float val);
size_t MockPopOrders(dota::OrderEvent *out_orders, size_t max_count);
void MockUpdateUnit(uint64_t handle_raw, const dota::HeroInfo *info);
void MockSetActionCooldown(uint64_t action_raw, float cd_rem, float cd_max);

// --- SAM-123 [R11]: replay-рекордер (реализация — host/src/replay_host.cpp).
// Игровой поток дёшево сериализует чанк и кладёт в очередь; пишет на диск
// фоновый поток Recorder. max_bytes=0 — лимит по умолчанию (256 МБ).
bool ReplayStartRecording(const std::string &path, const std::string &plugin,
                          uint64_t max_bytes);
void ReplayStopRecording();
bool ReplayIsRecording();
uint32_t ReplayTicksWritten();
std::string ReplayLastError();
std::string ReplayActivePlugin();
std::string ReplayActivePath();
void ReplayOnTickEnd(uint32_t tick_no); // хук конца FentanylTick
void ReplayNoteOrder(const dota::OrderEvent &order); // хук Order_Submit
bool CancelJobsByOwner(uint64_t owner_token) noexcept;
// SAM-179 review раунд 2 (M4): отмена ядерных таймеров модуля (колесо +
// реестр g_Timers). Вызывается из CloseOwner и из MarkFaultedByEnv.
void TimerCancelForModule(uint64_t module_id) noexcept;
// Quota/ownership primitives shared with the COFF controlled loader.
// CoffEnvironment is fully defined via coff_env.hpp (included above).
void *QuotaAllocForEnv(CoffEnvironment *env, size_t size,
                       size_t align) noexcept;
void QuotaFreeForEnv(CoffEnvironment *env_hint, void *ptr, size_t size,
                     size_t align) noexcept;
size_t QuotaAllocSize(const void *ptr) noexcept;
void SweepQuotaForModule(CoffEnvironment *env) noexcept;
void ClearMenuWidgetsForModule(uint64_t module_id,
                               const std::vector<uint64_t> &ids) noexcept;
void UninterceptNetForModule(const std::vector<uint64_t> &ids) noexcept;
// SAM-159: plugin services die with their PluginProcess; host defaults
// (owner 0) are never removed. Runs on the unload path and on the fault path
// (both after the manager table is already updated).
void Service_UnregisterByOwner(uint64_t owner_module_id);
// SAM-178 fix: LoadLibrary plugins have no CoffEnvironment, so their
// entry/OnLoad ran with a null dispatch env and every Service_Register
// landed in owner 0 — immortal by design, leaking past UnloadAll. While a
// DLL load is on the stack this override attributes its registrations to
// that DLL (a real nonzero owner); UnloadAll/ReloadPlugin revoke it.
void SetDllServiceOwner(uint64_t owner) noexcept;
uint64_t GetDllServiceOwner() noexcept;
// Stable per-path module id (FNV-1a over the canonical path, ASCII-folded).
// Defined in coff_loader.cpp; reused by the manual-map path so its service
// owners live in the same id domain as every other module id.
uint64_t ModuleIdForPath(const std::wstring &path) noexcept;
void SetDllDetachState(bool in_detach, bool process_terminating) noexcept;
uint64_t GetRenderCallCount() noexcept;
void ResetRenderTelemetry() noexcept;
uint64_t GetMainTickJobDrainCount() noexcept;

// --- SAM-125: Faulted pipeline (host-DLL only; never exposed to COFF) ---
// Адрес исключения из EXCEPTION_POINTERS (только чтение; для __except-фильтров
// и обработчиков, где GetExceptionInformation() валиден).
inline const void *SehFaultAddress(EXCEPTION_POINTERS *p) noexcept {
  return (p && p->ExceptionRecord)
             ? p->ExceptionRecord->ExceptionAddress
             : nullptr;
}
// Последний SEH-крэш текущего потока: Inner-обёртки пишут в фильтре,
// граница вызова забирает Take'ом и зовёт HostOnPluginFault. Без мьютексов.
void SetLastSehFault(uint32_t code, const void *addr) noexcept;
bool TakeLastSehFault(uint32_t *out_code, const void **out_addr) noexcept;
// Последний FN_ASSERT текущего потока: Crt_Panic кладёт (reason/file/line —
// строковые литералы, живут вечно), HostOnPluginFault забирает в отчёт.
void SetLastPanic(const char *msg, const char *file, int32_t line) noexcept;
bool TakeLastPanic(const char **out_msg, const char **out_file,
                   int32_t *out_line) noexcept;
// Центральная точка: COFF env (или nullptr) + код/адрес крэша. При env != null
// и загруженном модуле — полный Faulted: отписка тиков/событий, сброс меню и
// net-перехватов, CancelByOwner, тост оверлея, отчёт на фоновом потоке.
// Возвращает false, когда модуль не найден (legacy per-callback containment
// уже применён вызывающей границей). Не бросает; остальные плагины не трогает.
// hold_till_update (только K-09 pinned-зависание Game/Hook): вместо лестничного
// решения модуль сразу помечается сломанным до обновления/включения
// пользователем (DisableTillUpdate + персист в Storage).
bool HostOnPluginFault(const CoffEnvironment *env, uint32_t code,
                       const void *fault_addr,
                       bool hold_till_update = false) noexcept;
// PDB рядом с .obj: тот же каталог и stem, расширение .pdb (конвенция сборки
// BUCK, закрывает §8 вопрос 4 — ручных настроек нет).
std::wstring PdbPathForObj(const std::wstring &obj_path);
// Отцепить net-перехваты модуля (объявлено здесь для Faulted-пути, реализация
// рядом с остальной очисткой владения).
void UninterceptNetForModule(const std::vector<uint64_t> &ids) noexcept;
// Монотонный тик для штампа крэша (чтение без лока, как в Publish).
uint32_t CurrentTickCount() noexcept;
// QPC-разность в микросекундах (реализация в coff_loader.cpp; переиспользуют
// SetHostMode/LoadPluginsOrdered и DllMain для шагов K-01).
uint64_t QpcDeltaUs(const LARGE_INTEGER &t0, const LARGE_INTEGER &t1,
                    const LARGE_INTEGER &freq) noexcept;
// Запись фильтра __except: фиксирует код/адрес/стек, возвращает
// EXCEPTION_EXECUTE_HANDLER. Один вызов в фильтре каждой Inner-обёртки.
uint32_t RecordSehFault(uint32_t code, EXCEPTION_POINTERS *p) noexcept;
// Забрать стек крэша текущего потока (адреса-возврата, новые сверху).
size_t TakeLastSehStack(void **out, size_t cap) noexcept;
// Снимок для фонового писателя отчёта: только копии, указатели в плагин
// не утекают (имя/пути — std::string/wstring, стек — массив адресов).
struct CrashReportSnapshot {
  std::wstring plugin_path;
  std::wstring pdb_path;
  std::string plugin_name;
  uint64_t module_id = 0;
  uint64_t generation = 0;
  uint32_t api_version = 0;
  uint32_t api_pin = 0;
  uint32_t code = 0;
  uint32_t tick = 0;
  // SAM-191: ladder decision behind this fault (toast + report show it).
  RecoveryAction recovery_action = RecoveryAction::RestartAfterPause;
  const void *fault_addr = nullptr;
  const void *image_base = nullptr;
  size_t image_size = 0;
  uint64_t owner_token = 0;
  std::vector<void *> stack;
  bool has_panic = false;
  std::string panic_msg;
  std::string panic_file;
  int32_t panic_line = 0;
};
// Поставить отчёт в очередь фонового потока (копия snap уезжает в поток).
void RequestCrashReport(CrashReportSnapshot snap);

// --- Dear ImGui runtime (host-DLL only; never exposed to COFF plugins) ---
// RenderMenuImGui draws the retained Menu_* tree with ImGui. Safe to call
// only between ImGui::NewFrame() and ImGui::Render().
void RenderMenuImGui();
// ApplyImGuiTheme copies the retained g_Theme slots onto the ImGui style.
void ApplyImGuiTheme();
bool ImGui_Init(void *swapchain, void *hwnd);
void ImGui_Shutdown();
bool ImGui_IsReady() noexcept;
bool IsImGuiFrameActive() noexcept;
bool IsImGuiThread() noexcept;
bool IsImGuiMenuVisible() noexcept;
void ImGui_SetMenuVisible(bool visible);
void ImGui_ToggleMenuVisible();
uint32_t ImGui_ToggleVk() noexcept;
void ImGui_SetToggleVk(uint32_t vk);
void ImGui_OnResize(int w, int h);
void ImGui_OnDeviceLost();
void ImGui_OnDeviceRestored();
// Host-side notification queue (fixed cap, mutex-guarded). `level` matches
// dota::UiNotifyLevel (0=info,1=ok,2=warn,3=error); toasts auto-expire after
// ~5s and are drawn by RenderMenuImGui. Safe to call from any thread.
void ImGui_Notify(uint8_t level, std::string_view text);
struct ImGuiToast {
  uint8_t level = 0;
  float age_sec = 0.0f;
  char text[192]{};
};
size_t ImGui_PullToasts(ImGuiToast *out, size_t max_count);
void ImGui_DismissToasts();
// Persistent menu layout (position/size/visible/tab/profile/toggle key).
// POD blob; Storage-backed when a game root exists, in-memory otherwise, so
// headless runs never touch the disk and never fail.
struct ImGuiLayoutPod {
  uint32_t magic = 0;
  uint32_t version = 0;
  float pos_x = 0.0f;
  float pos_y = 0.0f;
  float size_x = 0.0f;
  float size_y = 0.0f;
  int32_t tab = 0;
  uint32_t toggle_vk = 0;
  uint8_t visible = 1;
  uint8_t reserved[3]{};
  char profile[64]{};
};
void ImGuiLayout_Save(const ImGuiLayoutPod &pod);
bool ImGuiLayout_Load(ImGuiLayoutPod &out);
void ImGui_NewFrame();
void ImGui_Render();
// Returns 1 when the message was consumed by the menu, 0 otherwise.
int ImGui_WndProc(void *hwnd, unsigned msg, size_t w, size_t l);
void ImGui_GetDrawStats(uint32_t *verts, uint32_t *idx, uint32_t *cmds);

// --- DX11 Present / WndProc hook (live-only, optional, single instance) ---
// InstallHooks patches IDXGISwapChain vtable slots 8 (Present) and 13
// (ResizeBuffers) and optionally subclasses `hwnd`. The hook frame is:
// ImGui_NewFrame() -> OnDraw publish (FentanylDraw equivalent) ->
// ImGui_Render() -> original Present/ResizeBuffers. All frame entry points
// are thread-guarded no-ops when ImGui is not ready, so installed hooks are
// harmless headless. Returns false when already installed, when `swapchain`
// is null/unreadable, or when the slots already point at our hooks
// (external hook present: never double-patch). Uninstall restores only slots
// that still point at our hooks and the WndProc only when it is still ours.
// Thread-safe; safe to call twice.
bool ImGui_InstallHooks(void *swapchain, void *hwnd);
void ImGui_UninstallHooks();

struct EventSubscription {
  uint64_t id = 0;
  dota::TopicId topic = 0;
  dota::EventCallback cb = nullptr;
  void *ctx = nullptr;
  int32_t priority = 0;
  // SAM-175: false when the subscriber's module lacks kCapIntercept.
  // Publish downgrades such a subscriber's Consume on lifecycle topics to
  // Continue, so a default-load plugin cannot starve others' ticks.
  bool intercept_entitled = true;
};

class EventBus {
  std::mutex mtx_;
  uint64_t next_id_ = 1;
  std::vector<EventSubscription> subs_;

public:
  uint64_t Subscribe(dota::TopicId topic, dota::EventCallback cb, void *ctx,
                     int32_t priority, bool intercept_entitled = true);
  void Unsubscribe(uint64_t sub_id);
  // Drop every subscriber whose callback lives inside [begin,end). Used on
  // plugin unload so an untracked/failed-unsubscribe hook cannot fire into a
  // freed image.
  void UnsubscribeInRange(uintptr_t begin, uintptr_t end);
  dota::Enum::Flow Publish(dota::TopicId topic, const void *payload,
                           size_t payload_size);
  void Clear();
};

class CoffLoader {
public:
  // SAM-217 U-03: COFF section map + address->file:line map decoded from
  // .debug$S (DEBUG_S_LINES / string table / file checksums) at load.
  struct SectionMapEntry {
    std::string name;
    uint64_t rva = 0;
    uint64_t size = 0;
  };
  struct LineMapEntry {
    uint64_t rva = 0;
    uint32_t size = 0;
    std::string file;
    uint32_t line = 0;
  };

  struct LoadedCoff {
    HANDLE heap = nullptr;
    void *image_base = nullptr;
    size_t image_size = 0;
    dota::PluginCallbacks callbacks{};
    std::string path;
    // OS-registered unwind table for the mapped image (RtlAddFunctionTable).
    // Null when the object carried no usable .pdata.
    void *func_table = nullptr;
    uint32_t func_table_count = 0;
    std::vector<SectionMapEntry> sections;
    std::vector<LineMapEntry> lines;
  };

  // Machine-checkable audit outcome for AuditBuffer().
  enum class AuditCode : int {
    Ok = 0,
    Truncated = 1,
    BadMachine = 2,
    TlsSection = 3,
    XcuPayload = 4,
    BannedExternal = 5,
    DeniedExternal = 6,
    BadReloc = 7,
    UnresolvedReloc = 8,
    MissingEntry = 9,
    OverflowRelocs = 10,
    // SAM-159: W+X section. Appended last: numeric values 0..10 are pinned
    // by Suite 21 + the fuzz harness, never renumber.
    WritableExecutable = 11,
  };

  static bool Load(const std::wstring &path,
                   const dota::detail::CoreApiTable *api, LoadedCoff &out);
  static void Unload(LoadedCoff &mod);

  // Parse + audit raw .obj bytes without mapping. Returns Ok when the image
  // would be accepted by Load; otherwise fills *err with a human-readable
  // reason (also when err is null the code alone is reported).
  static AuditCode AuditBuffer(const void *data, size_t size, std::string *err);

  // Last Load/AuditBuffer failure reason for the calling thread.
  static const char *LastError() noexcept;

  // Category id (dota::coff::ExternalCategory) for FentanylCoffCheckExternal.
  static bool CheckExternal(const char *name, uint32_t *out_category) noexcept;
};

struct CoffModule {
  CoffEnvironment env;
  CoffLoader::LoadedCoff image;
  bool loaded = false;
  // SAM-196: raw bytes of the last successfully booted image. A failed
  // reload reboots the old generation in place from these bytes (the file
  // on disk already holds the broken new image, so re-reading is useless).
  // Set on every successful load/reload, never on failure.
  std::vector<uint8_t> last_good_image;
  // SAM-196: armed by ReloadCoffAt on success, consumed by MarkTicked at the
  // first promotion. While armed, the module's first Running tick is the
  // order-free trial (order verbs stay nulled in its private table); Switch
  // is journaled at promotion, Trial when the mute clears on the next tick.
  bool reload_trial_armed = false;
  // SAM-159: PluginProcess state (K-02). Transitions run only in the kernel
  // (ModuleManager via PluginStateTryEnter); user code never writes this.
  PluginState state = PluginState::Loading;
  // SAM-57 §6.4 Р7: OnUnload вызывается ровно один раз за выгрузку. Второй
  // CancelJobsByOwner после OnUnload может вернуть карантин (OnUnload сам
  // спавнит задачу owner'а или гонка спавна) — повторный UnloadCoffAt обязан
  // пропустить уже вызванный OnUnload и только добрить дренирование.
  bool on_unload_called = false;
  // SAM-125: «остановлен с ошибкой». SEH на границе вызова плагина переводит
  // модуль сюда: тики/события отписаны, задачи отменены, образ НЕ выгружен
  // (нужен для символизации и reload). Остальные плагины работают дальше.
  bool faulted = false;
  uint32_t fault_code = 0; // GetExceptionCode() первого крэша
  uint32_t fault_tick = 0; // g_Runtime.tick_count на момент крэша
  std::string fault_report; // UTF-8 путь к файлу отчёта (пусто — отчёта нет)
  // SAM-191: единая лестница (K-09): счёт на модуль, решение — в
  // last_decision, исполнение — ReloadCoffAt(reason) из PollHotReload /
  // NotifyMatchEnd / ForceEnable (пауза) / Disabled.
  RecoveryPolicy recovery;
  RecoveryPolicy::Decision last_decision;
  uint64_t recover_not_before_ms = 0; // GetTickCount64, 0 — срок вышел
};

// SAM-191: why a module image is being reloaded (single ladder execution).
enum class ReloadReason : uint8_t {
  FileChanged = 0, // new bits on disk (or explicit user reload of changed
                   // file): always allowed, success clears the ladder
  Ladder = 1,      // scheduled restart after a fault: faulted modules only,
                   // RestartAfterPause with an elapsed pause; a healthy
                   // module reloads plain (no counter motion)
  MatchBoundary = 2, // disabled-till-match-end module at a fresh match
  Explicit = 3, // explicit host/user ReloadPlugin of the same bits: bypasses
                // only the ladder pause (the caller is the restart decision),
                // Disabled still refuses, counters are kept (no update)
  Force = 4, // user "enable anyway" (ForceEnableModule): bypasses the broken
             // flag, the disabled refusals and the ladder pause in one
             // explicit decision; counters are kept (no update)
};

// SAM-125: снимок статуса плагина для меню (Status page). POD-копия, меню
// не трогает живые записи под мьютексом во время отрисовки.
struct PluginStatusInfo {
  std::wstring path; // канонический путь модуля
  bool loaded = false;
  bool faulted = false;
  uint32_t fault_code = 0;
  uint32_t fault_tick = 0;
  std::string report_path; // UTF-8, пусто — отчёта нет
};

// Last load failure for the calling thread (defined in coff_loader.cpp,
// shared by the DLL and manual-map paths so no refusal is silent).
void SetLastErrorStr(const std::string &msg);

// Bounded view of a plugin-owned NUL-terminated manifest string: never
// reads past `cap` bytes, never throws.
inline std::string_view AbiRequiresView(const char *p,
                                        std::size_t cap = 2048) noexcept {
  if (!p)
    return {};
  std::size_t n = 0;
  while (n < cap && p[n] != '\0')
    ++n;
  return std::string_view(p, n);
}

// Same, clamped to a mapped image: never reads past the image end either.
inline std::string_view AbiRequiresImageView(const char *p, const void *base,
                                             std::size_t size,
                                             std::size_t cap = 2048) noexcept {
  const auto *b = static_cast<const char *>(base);
  if (!p || !b || p < b || static_cast<std::size_t>(p - b) >= size)
    return {};
  const std::size_t left =
      size - static_cast<std::size_t>(p - b);
  std::size_t n = 0;
  while (n < left && n < cap && p[n] != '\0')
    ++n;
  return std::string_view(p, n);
}

// SAM-160 (plan_v3 V-02): single-major table gate shared by the COFF, DLL
// and manual-map load paths (all three call this). Returns "" when the
// plugin may load; otherwise the user-facing reason: a foreign major names
// both majors and the `f3n migrate` path (docs/migrate.md); a manifest that
// wants a newer group minor (or is malformed / names an unknown group)
// explains itself and points at docs/layers.md. Same major + absent
// manifest (legacy plugin) loads: the table is append-only.
inline std::string AbiGateCheck(uint32_t plugin_version, uint32_t plugin_pin,
                                std::string_view req_text) {
  const uint32_t host_version = dota::detail::kCurrentApiVersion;
  const dota::abi::TableVerdict v = dota::abi::DecideTableLoad(
      host_version, plugin_version, dota::abi::kAbiGroupIndex(), req_text);
  if (v.decision == dota::abi::LoadDecision::kLoad)
    return {};
  const uint16_t host_major = dota::abi::AbiMajor(host_version);
  const uint16_t plugin_major = dota::abi::AbiMajor(plugin_version);
  if (v.decision == dota::abi::LoadDecision::kRejectMajor)
    return "plugin ABI major " + std::to_string(plugin_major) +
           " does not match host major " + std::to_string(host_major) +
           " (host supports exactly one ABI major; run `f3n migrate`, see "
           "docs/migrate.md)";
  if (v.req.malformed) {
    const std::string seen(req_text.substr(0, 120));
    return "malformed " +
           std::string(dota::abi::kAbiRequiresSymbol) + " manifest ('" + seen +
           "'); want \"Group>=MAJOR.MINOR,...\" (see docs/layers.md)";
  }
  const std::string group(v.req.group);
  if (group.empty() || v.req.host.major == 0)
    return "plugin wants unknown ABI group '" + group +
           "' (a newer host is required; see docs/layers.md)";
  return "plugin wants " + group + ">=" +
         std::to_string(v.req.want.major) + "." +
         std::to_string(v.req.want.minor) + " but host provides " +
         std::to_string(v.req.host.major) + "." +
         std::to_string(v.req.host.minor) +
         " (a newer host is required; see docs/layers.md; same-major pin " +
         "drift itself is fine: version " + std::to_string(plugin_version) +
         " pin " + std::to_string(plugin_pin) + ")";
}

// SAM-230 (plan_v3 V-03): the edition gate lives in edition_gate.hpp
// (Windows-free, test-pinned); all three load paths call it from here.
class ModuleManager {
  struct LoadedDll {
    HMODULE hmod = nullptr;
    dota::PluginCallbacks callbacks{};
    std::wstring original_path;
    std::wstring shadow_path;
    // SAM-125: per-callback containment для DLL (полный Faulted — только COFF,
    // см. HostOnPluginFault): фиксируем первый крэш для статуса в меню.
    bool faulted = false;
    uint32_t fault_code = 0;
    // SAM-178: режимы/имя DLL (опциональные экспорты, как в COFF).
    uint32_t manifest_modes = ::fn::kModeAny;
    std::string manifest_name; // копия имени (для `f3n ps`)
    // SAM-204: копия DotaPluginOrderLinks (для `f3n ps`, поле order_links).
    std::string manifest_order_links;
    // SAM-178 fix: owner для сервисов, зарегистрированных entry/OnLoad
    // этого DLL (dispatch env у LoadLibrary-модулей нет, без этого всё
    // падало в owner 0 и переживало выгрузку). 0 = нет (не грузится).
    uint64_t service_owner = 0;
  };

  std::recursive_mutex mtx_;
  std::vector<std::unique_ptr<CoffModule>> coff_modules_;
  // Lock-free address -> env index for the job hot path (FindEnvByAddress):
  // UnloadAll holds mtx_ while draining, and a job starting under it must not
  // wait on mtx_ (it would never start before the drain times out). Written
  // under mtx_ (publish after load, retract before unmap); read without it.
  struct EnvRange {
    std::atomic<uintptr_t> base{0}; // 0 = free slot
    std::atomic<size_t> size{0};
    std::atomic<CoffEnvironment *> env{nullptr};
  };
  static constexpr size_t kMaxEnvRanges = 64;
  EnvRange env_ranges_[kMaxEnvRanges];
  void PublishEnvRange(CoffModule &m) noexcept;
  void RetractEnvRange(const CoffModule &m) noexcept;
  std::vector<LoadedDll> dll_modules_;
  std::vector<ManualMapModule> manual_modules_;
  bool hot_reload_enabled_ = false;
  uint64_t last_poll_ms_ = 0;
  // Карантин unload (§6.4 Р7): module_id → тик следующей попытки reload.
  // Пока задачи owner живы, повторный опрос не должен снова вставать в
  // 10-секундное дренирование на каждой итерации.
  std::unordered_map<uint64_t, uint64_t> quarantine_retry_ms_;
  // SAM-191: match boundary arrived while plugin code was on the stack
  // (dispatch depth > 0): counters reset now, MatchBoundary restarts ride
  // the next PollHotReload (same no-dispatch rule as the file path).
  bool match_boundary_pending_ = false;
  // SAM-191 review: сторож-тред K-09 (см. EnsureWatchdogThread). once_flag —
  // ленивый старт вне loader lock; stop + join — в деструкторе.
  std::once_flag watchdog_once_;
  std::atomic<bool> watchdog_stop_{false};
  std::thread watchdog_thread_;
  // SAM-178 (K-15): текущий режим хоста (один бит fn::kMode*).
  std::atomic<uint32_t> host_mode_{::fn::kModeMatch};
  // SAM-178 (plan_v3 K-15): Publish fast-path hint - false means no module
  // is suspended, so AnySuspended skips the lock+scan. Written under mtx_
  // at every Suspended entry (SetHostMode, MarkTicked) and reconciled by
  // the slow scan itself; stale-true only costs one extra scan, stale-false
  // is impossible (no Suspended entry skips the update).
  std::atomic<bool> any_suspended_hint_{false};
  // The AnySuspended scan body; caller must hold mtx_.
  bool ComputeAnySuspendedLocked() noexcept;

public:
  // SAM-159: first tick after load moves Ready modules to Running.
  // Kernel-only transition (K-02); called from FentanylTick.
  void MarkTicked() noexcept;
  // SAM-178 (plan_v3 K-15): current host mode (single fn::kMode* bit).
  // Default is Match (the working mode); SetHostMode moves Running modules
  // out of their modes to Suspended and back, then publishes
  // dota::Topic::OnModeChanged. No-op for anything but one known bit.
  uint32_t GetHostMode() const noexcept;
  void SetHostMode(uint32_t mode);
  // SAM-178 (plan_v3 K-01): ordered batch load. Reads manifests without
  // executing code, sorts by DotaPluginDeps (cycle among known modules
  // refuses the batch with E1019 naming the cycle), then LoadPluginEx in
  // order. Steps land in HostBootLog/HostJournal.
  bool LoadPluginsOrdered(const std::wstring *paths, size_t count);
  bool LoadPlugin(const std::wstring &path);
  // Explicit capability + quota control for COFF modules. caps is a
  // dota::coff:: capability bitmask (kCapAll = legacy behavior);
  // quota_limit_bytes caps the module's Crt/malloc/new heap.
  bool LoadPluginEx(const std::wstring &path, uint64_t caps,
                    size_t quota_limit_bytes);
  bool LoadPluginManual(const std::wstring &path);
  void UnloadAll();
  size_t PluginCount();
  // True when addr points into a currently live module image (host, COFF or
  // manually mapped DLL). Used to drop stale EventBus subscribers before they
  // can be invoked after unload.
  bool IsLiveCodeAddress(const void *addr) noexcept;
  // SAM-178: true when addr lands in a COFF module currently Suspended by
  // mode gating, or in a DLL/manual-map module whose manifest modes exclude
  // the host mode (DLLs and manual maps carry no PluginState, the Publish
  // filter is their gating).
  // Publish skips such subscribers (K-02: подписки не срабатывают), except
  // the mode/service notices (OnModeChanged/OnServiceLost) which are always
  // delivered so a suspended module learns why it stopped.
  bool IsSuspendedCodeAddress(const void *addr) noexcept;
  // SAM-178: Publish fast-path — one lock+scan per Publish instead of one
  // per subscriber; false means IsSuspendedCodeAddress is pure overhead.
  bool AnySuspended() noexcept;
  // SAM-178 (plan_v3 K-16/K-19, `f3n ps` задел): JSON snapshot over live
  // modules (WritePluginPsJson schema). Always NUL-terminated; returns the
  // needed length like snprintf.
  size_t WritePsJson(char *out, size_t cap);
  // SAM-217 (plan_v3 U-03): COFF-section map for the debugger
  // ({"modules":[{kind,name,base,size,pdb}]}). Host-only, no CoreApiTable
  // change. Always NUL-terminated; returns the needed length like snprintf.
  size_t WriteDebugModulesJson(char *out, size_t cap);

  // Re-assert the emulated implicit-TLS block of manually mapped modules for
  // the calling thread (see manual_map.hpp: ntdll can reassign our TlsAlloc
  // index to a module it loads). Cheap: one TlsGetValue per indexed module.
  void EnsureManualMapTls() noexcept;

  // Hot reload: watch loaded modules and re-resolve them on change.
  void EnableHotReload(bool enable);
  // Force-reload one module now (also used for DLLs via unload+load).
  // Returns false when plugin code is on the stack (caller retries later),
  // when the reload fails (old generation already unloaded), or on
  // quarantine (§6.4 Р7: owner tasks still live — old generation stays
  // loaded, caller retries after they drain).
  bool ReloadPlugin(const std::wstring &path);
  // Reload every watched module whose file changed. Returns reload count.
  // Debounced: re-stats at most every 200 ms.
  int PollHotReload();

  // Registry for return-address owner attribution. Null when addr belongs
  // to no loaded COFF image.
  CoffEnvironment *FindEnvByAddress(const void *addr) noexcept;
  CoffEnvironment *FindEnvByPath(const std::wstring &path) noexcept;
  // SAM-119: owner_token/module_id → имя файла модуля для подписи экспорта
  // Perfetto. Указатель на внутренний буфер (экспорт копирует сразу) или
  // nullptr, когда owner неизвестен. Сверяет и owner_token плагина, и
  // module_id (зоны вне задач падают на module_id).
  const char *ModuleNameForOwner(uint64_t owner) noexcept;
  const void *ModuleApiProc(const std::wstring &path,
                            const char *proc_name) noexcept;
  // SAM-175 round-2: сырое поле копии таблицы модуля БЕЗ import gate —
  // доказывает, что BuildModuleApiCopy занулил глагол в таблице плагина.
  const void *ModuleApiTableField(const std::wstring &path,
                                  const char *proc_name) noexcept;
  // SAM-175 round-2: необязательные права, не выданные хостом, — сигнал
  // сокращённого режима (0 — всё выданное необязательное на месте).
  uint64_t ModuleReducedCaps(const std::wstring &path) noexcept;
  // SAM-147: квота модуля по owner_token/module_id для таблицы Perf.
  // False — модуль не найден (host/тестовый owner без квоты).
  bool QuotaForOwner(uint64_t owner, size_t *out_used,
                     size_t *out_limit) noexcept;
  bool ModuleStats(const std::wstring &path, uint64_t *out_generation,
                   uint64_t *out_module_id, size_t *out_widgets,
                   size_t *out_hooks, size_t *out_quota_used,
                   size_t *out_quota_limit) noexcept;
  bool SetModuleQuota(const std::wstring &path, size_t max_bytes);
  // True when a different loaded COFF module still tracks the widget
  // (shared by path-hash dedup). Used to avoid erasing shared widgets.
  bool IsMenuWidgetTrackedElsewhere(uint64_t self_module_id,
                                    uint64_t widget_id) noexcept;
  // SAM-125: снимок статусов всех модулей (COFF + DLL) для меню.
  void PluginStatuses(std::vector<PluginStatusInfo> &out);
  // SAM-125: перевести COFF-модуль env в Faulted (первый крэш побеждает).
  // True + заполненный snap — модуль найден и только что остановлен (зовущий
  // пишет отчёт); false — чужой env или уже Faulted (containment уже был).
  // Не бросает, образ не трогает: нужен для символизации и reload.
  // hold_till_update (только K-09 pinned-зависание): форсирует
  // DisableTillUpdate вместо лестничного решения + персист в Storage.
  bool MarkFaultedByEnv(const CoffEnvironment *env, uint32_t code,
                        const void *fault_addr, CrashReportSnapshot *out_snap,
                        bool hold_till_update = false);
  // Test hook (Suite 159f): crash containment for the loaded module at path
  // without a real crash. False when the module is missing or already faulted.
  bool FaultModuleByPathForTest(const std::wstring &path);
  // SAM-191: match boundary for the single ladder (prod: SchemaBridge on
  // OnGameEnd; tests: FentanylNotifyMatchEndForTest). Resets per-match
  // counters and restarts modules disabled till match end.
  void NotifyMatchEnd();
  // SAM-191: user "enable anyway" for a ladder-parked module (broken till
  // update or disabled till match end: clears broken_till_update and reloads
  // with Force; counters stay). False when the module is missing or the
  // reload fails.
  bool ForceEnableModule(const std::wstring &path);
  // SAM-191: declared OTP restart strategy (DotaPluginRestart, default
  // OneForOne as a raw value). False when the module is missing.
  bool RestartStrategyFor(const std::wstring &path, uint32_t *out) noexcept;
  // SAM-191: component-fault core shared by OnComponentFault (by path) and
  // the Supervision_ReportComponentFault verb (caller env). Same validation
  // and ladder in both: stale or foreign env is false, no counter motion.
  bool OnComponentFaultEnv(CoffEnvironment *env, uint32_t failed,
                           uint32_t total, uint32_t *out_begin,
                           uint32_t *out_count);
  // SAM-191: component fault (OTP scope). Counts on the single ladder and
  // returns the restart set for the in-image supervisor; at the ladder top
  // the fault escalates to a module fault. False when missing/bad index.
  bool OnComponentFault(const std::wstring &path, uint32_t failed,
                        uint32_t total, uint32_t *out_begin,
                        uint32_t *out_count);
  // SAM-191: fault entries hung past kHangUs (every tick; the exit path only
  // sees code that returned).
  void PollWatchdog();
  // SAM-191 review: K-09 pinned-зависания (Game/Hook) вешают игровой поток,
  // поэтому опрос только из FentanylTick их не ловит. Отдельный сторож-тред
  // опрашивает реестр каждые 100 мс; стартует лениво из FentanylTick
  // (вне loader lock), останавливается StopWatchdogThread (shutdown/detach)
  // и в деструкторе. Сам PollWatchdog потокобезопасен (все мутации под
  // mtx_, FindEnvByAddress lock-free).
  void EnsureWatchdogThread();
  // Остановить сторож-тред (идемпотентно): флаг + join. Зовут shutdown-пути
  // до UnloadAll, чтобы опрос не шёл посреди teardown.
  void StopWatchdogThread();
  ~ModuleManager();
  // Test hooks (Suite 191): same prod paths with explicit clocks, no sleeps.
  // WatchdogSimulateForTest runs the shared watchdog exit path for module
  // code with the given elapsed time; returns the Classify verdict (0/1/2),
  // -1 when the module is missing.
  int WatchdogSimulateForTest(const std::wstring &path, uint64_t elapsed_us);
  // WatchdogEnterHangForTest plants one flight entry for the module image
  // with start_us = now - age_us: the next FentanylTick runs the real
  // PollWatchdog against it (no sleeps). Returns the entry token, -1 when
  // the module is missing.
  int WatchdogEnterHangForTest(const std::wstring &path, uint64_t age_us);
  // SupervisionVerbForTest runs the real Supervision_ReportComponentFault
  // verb under this module's dispatch scope (the same ResolveCallerCoffEnv
  // path a plugin takes); returns the verb verdict with the restart scope.
  // False when the module is missing (verb would see an unknown caller).
  bool SupervisionVerbForTest(const std::wstring &path, uint32_t failed,
                              uint32_t total, uint32_t *out_begin,
                              uint32_t *out_count);
  // DeferDecideForTest enqueues one probe item stamped from_tick, drained in
  // Decide of the next tick with a TickLate mark (Suite 191h).
  bool DeferDecideForTest(uint32_t from_tick);
  // ExpireLadderPauseForTest обнуляет recover_not_before_ms модуля и его
  // карантинную отсрочку: следующий PollHotReload перезапускает сразу, без
  // реальных Sleep в тесте. Паузы лестницы в проде не меняет. False, когда
  // модуль не найден. Только для Suite 191h.
  bool ExpireLadderPauseForTest(const std::wstring &path);
  // SAM-125: путь готового отчёта (пишет фоновый поток после записи файла).
  void SetFaultReport(uint64_t module_id, const std::string &path);
  // SAM-125: отметить DLL-крэш (per-callback containment) для статуса в меню.
  void MarkDllFaulted(const void *cb_addr, uint32_t code) noexcept;

private:
  void UnloadManualLocked();
  bool ReloadCoffAt(size_t index, ReloadReason reason);
  bool UnloadCoffAt(size_t index);
};

class SchemaBridge {
public:
  void Initialize();
  void Shutdown();
  void BeginTick(uint32_t tick_count, float frame_dt = 0.0f);
};

EventBus &GetEventBus();
ModuleManager &GetModuleManager();
SchemaBridge &GetSchemaBridge();
// SAM-191: single watchdog in-flight registry + tick phase driver (the game
// thread owns the driver; workers only enter/exit the registry).
WatchdogFlight &WatchdogFlights();
TickPhaseDriver &TickDriver();
// SAM-191: QPC as microseconds (0 when the clock is not initialized yet).
uint64_t HostQpcUs() noexcept;
// SAM-191: shared watchdog exit path (every entry guard ends here):
// ProfileMark records journal + flight record, Hang returns for the caller
// to fault, Ok is silent.
WatchdogPolicy::Verdict HostWatchdogExit(const void *addr, uint32_t tag,
                                         uint64_t elapsed_us);

} // namespace host

namespace host_impl {

const dota::detail::CoreApiTable *GetHostApiTable() noexcept;

// SAM-191 (plan_v3 K-09): OTP component-fault report called from the image.
// Defined in host/src/schema_bridge_abi_core.cpp; declared here (not via the
// internal bridge header) so ModuleManager paths in coff_loader.cpp can reach
// the real verb under the module dispatch scope (Suite 191j).
bool Supervision_ReportComponentFault(uint32_t failed, uint32_t total,
                                      uint32_t *out_begin,
                                      uint32_t *out_count);

// Immediate-mode Ui_* overlay (implemented in host/src/imgui_ui.cpp).
bool Ui_BeginWindow(std::string_view label, bool *p_open, uint32_t flags);
void Ui_EndWindow();
bool Ui_BeginChild(std::string_view id, dota::Vec2 size);
void Ui_EndChild();
bool Ui_TreeNode(std::string_view label);
void Ui_TreePop();
bool Ui_CollapsingHeader(std::string_view label);
void Ui_Text(std::string_view text);
void Ui_TextColored(dota::Color color, std::string_view text);
void Ui_Separator();
void Ui_SameLine(float offset_x);
void Ui_NewLine();
void Ui_Spacing();
dota::UiResponse Ui_Button(std::string_view label, dota::Vec2 size);
dota::UiResponse Ui_Checkbox(std::string_view label, bool *value);
dota::UiResponse Ui_SliderInt(std::string_view label, int32_t *value,
                              int32_t min_v, int32_t max_v);
dota::UiResponse Ui_SliderFloat(std::string_view label, float *value,
                                float min_v, float max_v);
dota::UiResponse Ui_Combo(std::string_view label, int32_t *current,
                          std::span<const std::string_view> items);
dota::UiResponse Ui_InputText(std::string_view label, char *out, size_t cap,
                              size_t *out_used);
dota::UiResponse Ui_ColorEdit(std::string_view label, dota::Color *color);
void Ui_ProgressBar(float fraction, dota::Vec2 size);
void Ui_PlotLines(std::string_view label, std::span<const float> values);
void Ui_PushStyleVar(uint8_t kind, float value);
void Ui_PopStyleVar();
void Ui_PushStyleColor(uint8_t kind, dota::Color color);
void Ui_PopStyleColor();
void Ui_SetNextWindowPos(dota::Vec2 pos);
void Ui_SetNextWindowSize(dota::Vec2 size);
bool Ui_IsItemHovered();
bool Ui_IsItemClicked();
dota::Rect Ui_GetItemRect();
dota::Vec2 Ui_GetCursorScreenPos();
bool Ui_WantCaptureMouse();
bool Ui_WantCaptureKeyboard();
void Ui_PushId(std::string_view id);
void Ui_PopId();
bool Ui_BeginTable(std::string_view label, int32_t columns, uint32_t flags);
void Ui_EndTable();
void Ui_TableNextRow();
void Ui_TableNextColumn();
void Ui_TableSetupColumn(std::string_view label, uint32_t flags, float width);
bool Ui_BeginMenuBar();
void Ui_EndMenuBar();
bool Ui_BeginMenu(std::string_view label, bool enabled);
void Ui_EndMenu();
dota::UiResponse Ui_MenuItem(std::string_view label, std::string_view shortcut,
                             bool selected, bool enabled);
dota::UiResponse Ui_Selectable(std::string_view label, bool *selected);
dota::UiResponse Ui_RadioButton(std::string_view label, bool active);
dota::UiResponse Ui_DragInt(std::string_view label, int32_t *value, float speed,
                            int32_t min_v, int32_t max_v);
dota::UiResponse Ui_DragFloat(std::string_view label, float *value, float speed,
                              float min_v, float max_v);
dota::UiResponse Ui_InputInt(std::string_view label, int32_t *value);
dota::UiResponse Ui_InputFloat(std::string_view label, float *value);
bool Ui_BeginListBox(std::string_view label, dota::Vec2 size);
void Ui_EndListBox();
bool Ui_BeginTabBar(std::string_view id);
void Ui_EndTabBar();
bool Ui_BeginTabItem(std::string_view label, bool *p_open);
void Ui_EndTabItem();
void Ui_TextWrapped(std::string_view text);
void Ui_BulletText(std::string_view text);
void Ui_LabelText(std::string_view label, std::string_view value);
bool Ui_BeginTooltip();
void Ui_EndTooltip();
void Ui_SetTooltip(std::string_view text);
dota::UiResponse Ui_InputTextMultiline(std::string_view label, char *out,
                                       size_t cap, size_t *out_used);
void Ui_SeparatorText(std::string_view label);

} // namespace host_impl

#ifdef DOTA_HOST_BUILD
#define FENTANYL_HOST_API __declspec(dllexport)
#else
#define FENTANYL_HOST_API __declspec(dllimport)
#endif

namespace host {
// Полные определения — в host/src/snapshot_ring.hpp (кольцо знает хост;
// тесты и бенч включают тот же заголовок относительно).
struct SnapshotRingStatsData;
struct SnapshotRingStressStats;
} // namespace host

extern "C" {

FENTANYL_HOST_API const dota::detail::CoreApiTable *FentanylGetApiTable();
FENTANYL_HOST_API bool FentanylLoadPlugin(const wchar_t *path);
FENTANYL_HOST_API bool FentanylLoadPluginEx(const wchar_t *path, uint64_t caps,
                                            size_t quota_limit_bytes);
FENTANYL_HOST_API bool FentanylLoadPluginManual(const wchar_t *path);
FENTANYL_HOST_API void FentanylUnloadAll();
FENTANYL_HOST_API void FentanylSetHotReload(bool enable);
FENTANYL_HOST_API int FentanylPollHotReload();
FENTANYL_HOST_API bool FentanylReloadPlugin(const wchar_t *path);
// SAM-178 (plan_v3 K-15): host mode gate (single fn::kMode* bit). No-op for
// anything but one known bit. Publishes dota::Topic::OnModeChanged.
FENTANYL_HOST_API uint32_t FentanylGetHostMode();
FENTANYL_HOST_API void FentanylSetHostMode(uint32_t mode);
// SAM-178 (plan_v3 K-01): ordered batch load (manifests first, topo order,
// then loading). False for null paths, cycles (E1019) or load failures.
FENTANYL_HOST_API bool FentanylLoadPluginsOrdered(const wchar_t *const *paths,
                                                 size_t count);
// SAM-178 (plan_v3 K-16/K-19): `f3n ps` snapshot (WritePluginPsJson schema).
// Always NUL-terminated; returns the needed length like snprintf.
FENTANYL_HOST_API size_t FentanylPluginsPsJson(char *out, size_t cap);
// SAM-217 (plan_v3 U-03): debugger section map (WriteDebugModulesJson
// schema). Host-only, no CoreApiTable change. Always NUL-terminated;
// returns the needed length like snprintf.
FENTANYL_HOST_API size_t FentanylDebugModulesJson(char *out, size_t cap);
// SAM-217 (plan_v3 B4-3): headless inspector + profiler snapshots (no UI).
// Host-only, no CoreApiTable change. Always NUL-terminated; returns the
// needed length like snprintf.
FENTANYL_HOST_API size_t FentanylInspectorSnapshotJson(char *out, size_t cap);
FENTANYL_HOST_API size_t FentanylProfilerSnapshotJson(char *out, size_t cap);
FENTANYL_HOST_API bool FentanylCoffCheckExternal(const char *name,
                                                 uint32_t *out_category);
FENTANYL_HOST_API int FentanylCoffAuditBuffer(const void *data, size_t size,
                                              char *err_buf, size_t err_cap);
FENTANYL_HOST_API const void *FentanylCoffGetApiProc(const wchar_t *path,
                                                     const char *proc_name);
// SAM-175 round-2: сырое поле копии таблицы модуля БЕЗ import gate (host-only,
// no CoreApiTable change). Доказывает табличное закрытие глагола при отказе.
FENTANYL_HOST_API const void *FentanylCoffGetApiTableFieldForTest(
    const wchar_t *path, const char *proc_name);
// SAM-175 round-2: необязательные права без гранта хоста — сигнал сокращённого
// режима (host-only, no CoreApiTable change). 0 — модуль не найден или всё
// необязательное выдано.
FENTANYL_HOST_API uint64_t
FentanylCoffReducedCapsForTest(const wchar_t *path);
FENTANYL_HOST_API bool
FentanylCoffModuleStats(const wchar_t *path, uint64_t *out_generation,
                        uint64_t *out_module_id, size_t *out_widgets,
                        size_t *out_hooks, size_t *out_quota_used,
                        size_t *out_quota_limit);
FENTANYL_HOST_API bool FentanylCoffSetModuleQuota(const wchar_t *path,
                                                  size_t max_bytes);
// SAM-159: kernel object accounting for the 100-cycle QA test (host-only,
// no CoreApiTable change, no ABI bump). Absolute counters since host start.
FENTANYL_HOST_API void FentanylCoffKernelStats(uint64_t *out_live,
                                              uint64_t *out_created,
                                              uint64_t *out_closed);
FENTANYL_HOST_API void FentanylShutdownHost();
FENTANYL_HOST_API void FentanylTick(uint32_t tick_count, float dt);
// SAM-191: single-ladder execution + supervision + watchdog + phases
// (host-only, no CoreApiTable change, no ABI bump). ForceEnable is the
// "enable anyway" surface for UI/CLI; the rest are Suite 191 hooks into the
// same prod paths (explicit clocks, no sleeps).
FENTANYL_HOST_API void FentanylNotifyMatchEndForTest();
FENTANYL_HOST_API bool FentanylForceEnableModule(const wchar_t *path);
FENTANYL_HOST_API bool FentanylModuleRestartForTest(const wchar_t *path,
                                                   uint32_t *out_strategy);
FENTANYL_HOST_API bool FentanylComponentFaultForTest(const wchar_t *path,
                                                     uint32_t failed,
                                                     uint32_t total,
                                                     uint32_t *out_begin,
                                                     uint32_t *out_count);
FENTANYL_HOST_API int FentanylWatchdogSimulateForTest(const wchar_t *path,
                                                      uint64_t elapsed_us);
FENTANYL_HOST_API bool FentanylDeferDecideForTest(uint32_t from_tick);
FENTANYL_HOST_API int FentanylWatchdogEnterHangForTest(const wchar_t *path,
                                                      uint64_t age_us);
FENTANYL_HOST_API bool FentanylSupervisionVerbForTest(
    const wchar_t *path, uint32_t failed, uint32_t total, uint32_t *out_begin,
    uint32_t *out_count);
// SAM-118: host-only QA inspection, no CoreApiTable change, no version bump.
FENTANYL_HOST_API uint64_t FentanylTickAllocCountForTest();
FENTANYL_HOST_API size_t FentanylQuotaPeakForTest();
// SAM-164 (plan_v3 K-05): last ModuleApiProcByName denial (E1007) for
// headless tests (host-only, no CoreApiTable change, no ABI bump). Returns
// bytes written; 0 with empty out means no denial was recorded yet.
FENTANYL_HOST_API size_t FentanylCoffGetApiProcDenyForTest(char *out,
                                                          size_t cap);
// SAM-164 (plan_v3 K-05/R-08): last worker-thread level-guard trip text for
// headless tests (host-only, no CoreApiTable change, no ABI bump). Returns
// the trip count; fills out with the last message (empty = no trip yet).
FENTANYL_HOST_API uint64_t FentanylWorkerMutationLastForTest(char *out,
                                                             size_t cap);
FENTANYL_HOST_API void FentanylDraw();
FENTANYL_HOST_API uint64_t FentanylGetRenderCallCount();
FENTANYL_HOST_API void FentanylResetRenderTelemetry();
FENTANYL_HOST_API uint64_t FentanylGetMainTickJobDrainCount();
// --- Jobs pool config (host-only, бенч-кривая SAM-57 §12) ---
// Без CoreApiTable и без bump версии: настройка N воркеров (4–10) до старта
// пула и перезапуск пула для бенч-прогонов. SetWorkerCount после старта —
// false без эффекта (как HostJobSystem::SetWorkerCount); N<4/N>10 — тоже
// false. Бенч-базлайн N=1 — только через ForTest-крюк ниже.
// Тестовый крюк, вне бенчей не использовать.
FENTANYL_HOST_API bool FentanylJobsSetWorkerCount(uint32_t n);
FENTANYL_HOST_API bool FentanylJobsSetWorkerCountForTest(uint32_t n);
FENTANYL_HOST_API void FentanylJobsRestartPool();
// --- Jobs R6 scheduling config + counters (SAM-121, host-only) ---
// Конфиг планировщика задаёт владелец хоста (веса — не из манифеста плагина,
// решение SAM-104). Без CoreApiTable и без bump версии сверх верба
// Jobs_LastRejectReason: прямые экспорты DLL для хоста/тестов, как выше.
FENTANYL_HOST_API bool FentanylJobsSetScheduling(uint32_t aging_k,
                                                 uint32_t quantum,
                                                 uint32_t max_queued);
FENTANYL_HOST_API bool FentanylJobsSetOwnerWeight(uint64_t owner,
                                                 uint32_t weight);
FENTANYL_HOST_API uint64_t FentanylJobsOwnerCpuNsForTest(uint64_t owner);
FENTANYL_HOST_API uint64_t FentanylJobsOwnerExpiredForTest(uint64_t owner);
FENTANYL_HOST_API uint64_t FentanylJobsOwnerLateForTest(uint64_t owner);
FENTANYL_HOST_API uint64_t FentanylJobsOwnerLateTicksForTest(uint64_t owner);
FENTANYL_HOST_API uint64_t FentanylJobsAgedPromotedForTest();

// --- Engine interface resolver (host-only, additive exports) ---
// No CoreApiTable entry and no kCurrentApiVersion bump: resolution is host
// internals plus a status/pointer inspection surface for headless tests.
// `FentanylEngineInterfaceResolve` never calls a vtable method; it returns the
// Status id (host::engine::Status) and, when resolved, the raw pointer and the
// matched version string.
FENTANYL_HOST_API int FentanylEngineInterfaceResolve(uint32_t interface_id,
                                                     void **out_ptr,
                                                     const char **out_version);
FENTANYL_HOST_API int FentanylEngineInterfaceStatus(uint32_t interface_id);
FENTANYL_HOST_API const char *FentanylEngineInterfaceStatusName(int status);
FENTANYL_HOST_API uint32_t FentanylEngineInterfaceSpecCount();
FENTANYL_HOST_API uint32_t FentanylEngineInterfaceSpecId(uint32_t index);
FENTANYL_HOST_API const char *FentanylEngineInterfaceSpecModule(uint32_t index);
FENTANYL_HOST_API uint32_t
FentanylEngineInterfaceSpecVersionCount(uint32_t index);
FENTANYL_HOST_API const char *
FentanylEngineInterfaceSpecVersion(uint32_t index, uint32_t version_index);
FENTANYL_HOST_API void FentanylEngineInterfaceSetTestHost(
    void *(*get_module)(const char *module_name) noexcept,
    void *(*get_export)(void *module, const char *proc_name) noexcept,
    bool (*module_contains)(void *module, const void *ptr,
                            size_t size) noexcept,
    bool (*is_executable)(const void *ptr, size_t size) noexcept);
FENTANYL_HOST_API bool FentanylEngineInterfaceSetTestLadder(
    uint32_t interface_id, const char *const *versions, uint32_t count);
FENTANYL_HOST_API void FentanylEngineInterfaceReset();

// --- Dear ImGui overlay (host-DLL only, no ABI-table change) ---
FENTANYL_HOST_API bool FentanylImGui_Init(void *swapchain, void *hwnd);
FENTANYL_HOST_API void FentanylImGui_Shutdown();
FENTANYL_HOST_API bool FentanylImGui_IsReady();
FENTANYL_HOST_API void FentanylImGui_NewFrame();
FENTANYL_HOST_API void FentanylImGui_Render();
FENTANYL_HOST_API int FentanylImGui_WndProc(void *hwnd, unsigned msg, size_t w,
                                            size_t l);
FENTANYL_HOST_API bool FentanylImGui_InstallHooks(void *swapchain, void *hwnd);
FENTANYL_HOST_API void FentanylImGui_UninstallHooks();
FENTANYL_HOST_API void
FentanylImGui_GetDrawStats(uint32_t *verts, uint32_t *idx, uint32_t *cmds);
FENTANYL_HOST_API void FentanylImGui_SetVisible(bool visible);
FENTANYL_HOST_API bool FentanylImGui_IsVisible();
FENTANYL_HOST_API void FentanylImGui_Toggle();
FENTANYL_HOST_API void FentanylImGui_OnResize(int w, int h);
FENTANYL_HOST_API void FentanylImGui_OnDeviceLost();
FENTANYL_HOST_API void FentanylImGui_OnDeviceRestored();
FENTANYL_HOST_API void FentanylImGui_Notify(uint8_t level, const char *text);

FENTANYL_HOST_API void FentanylMockReset();
FENTANYL_HOST_API void FentanylMockSetTime(float game_time, float dota_time,
                                           int32_t game_state, bool is_daytime);
FENTANYL_HOST_API uint64_t FentanylMockSpawnUnit(const dota::HeroInfo *info,
                                                 const char *unit_name,
                                                 const char *class_name,
                                                 bool is_local_hero);
FENTANYL_HOST_API void FentanylMockDestroyEntity(uint64_t handle_raw);
FENTANYL_HOST_API uint64_t FentanylMockAddAction(uint64_t owner_raw,
                                                 const dota::ActionInfo *info,
                                                 const char *ability_name,
                                                 int32_t charges, int32_t cost);
FENTANYL_HOST_API void FentanylMockSetSpecialValue(uint64_t action_raw,
                                                   uint32_t key_hash,
                                                   float value);
FENTANYL_HOST_API void FentanylMockSetSchemaField(uint64_t target_raw,
                                                  uint32_t field_hash,
                                                  const void *bytes,
                                                  size_t size);
FENTANYL_HOST_API void FentanylMockDefineSchemaFieldMeta(
    uint64_t target_raw, uint32_t field_hash, const char *name,
    const char *type);
FENTANYL_HOST_API uint64_t FentanylMockAddBuff(
    uint64_t parent_raw, const char *buff_name, float duration, float die_time,
    int32_t stacks, bool is_debuff, uint64_t caster_raw, uint64_t ability_raw);
FENTANYL_HOST_API void FentanylMockAddTree(const dota::TreeInfoAbi *info);
FENTANYL_HOST_API void FentanylMockAddRune(const dota::RuneInfoAbi *info);
FENTANYL_HOST_API void
FentanylMockAddPhysicalItem(const dota::PhysicalItemInfoAbi *info);
FENTANYL_HOST_API void FentanylMockAddThinker(const dota::ThinkerInfoAbi *info);
FENTANYL_HOST_API void FentanylMockAddWard(const dota::WardInfoAbi *info);
FENTANYL_HOST_API void
FentanylMockAddTrackingProjectile(const dota::TrackingProjectileAbi *info);
FENTANYL_HOST_API void FentanylMockAddAttack(const dota::AttackEventAbi *info);
FENTANYL_HOST_API void
FentanylMockSetPlayerEconomy(const dota::PlayerEconomyAbi *info);
FENTANYL_HOST_API void
FentanylMockSetPlayerIdentity(const dota::PlayerInfoAbi *info);
FENTANYL_HOST_API void
FentanylMockSetPlayerResourceStats(const dota::PlayerResourceStatsAbi *info);
FENTANYL_HOST_API void FentanylMockSetInput(dota::Vec2 screen_pos,
                                            dota::Vec3 world_pos,
                                            uint64_t under_cursor_raw,
                                            uint32_t down_vk);
FENTANYL_HOST_API void FentanylMockSetConVarFloat(uint32_t cvar_hash,
                                                  float val);
FENTANYL_HOST_API size_t FentanylMockPopOrders(dota::OrderEvent *out_orders,
                                               size_t max_count);
FENTANYL_HOST_API void FentanylMockUpdateUnit(uint64_t handle_raw,
                                              const dota::HeroInfo *info);
FENTANYL_HOST_API void
FentanylMockSetActionCooldown(uint64_t action_raw, float cd_rem, float cd_max);

// --- SAM-123 [R11]: хостовые экспорты управления записью replay ---
FENTANYL_HOST_API bool FentanylReplayStart(const char *path_utf8,
                                          const char *plugin_name,
                                          uint64_t max_bytes);
FENTANYL_HOST_API void FentanylReplayStop();
FENTANYL_HOST_API bool FentanylReplayIsRecording();
FENTANYL_HOST_API uint32_t FentanylReplayTicksWritten();
FENTANYL_HOST_API size_t FentanylReplayLastError(char *out, size_t cap);

// --- SAM-162 [R-05 шаг 2]: COW-кольцо версий снимка. Host-only тестовые
// экспорты, ABI плагинов (CoreApiTable) не меняется. ---
FENTANYL_HOST_API void
FentanylSnapshotRingStats(host::SnapshotRingStatsData *out);
FENTANYL_HOST_API void FentanylSnapshotRingStress(
    uint64_t seed, uint32_t writer_ticks, uint32_t reader_count,
    host::SnapshotRingStressStats *out);

} // extern "C"
