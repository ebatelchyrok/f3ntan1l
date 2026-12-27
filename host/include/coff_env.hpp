#pragma once

// Fentanyl COFF controlled environment (CoffEnvironment).
//
// A COFF/.obj plugin never sees the global CoreApiTable. At load time the
// host builds a private, capability-filtered copy for the module and hands
// that copy to DotaPluginEntry. The copy is owned by the module and dies
// with it, so a stale table can never outlive an unload.
//
// Ownership model (all host-side, no plugin cooperation required):
//  - Hook_Subscribe / Menu_Create* / Net_InterceptPacket record the calling
//    module via return-address lookup (CoffEnvForAddress). DLL plugins,
//    the test harness and host-internal callers resolve to nullptr and keep
//    the legacy untracked behavior.
//  - On unload/reload the host unsubscribes hooks, clears menu callbacks,
//    removes owned widgets and un-intercepts packets, then cancels
//    owner-scoped jobs. No dangling callbacks into a freed image.
//
// Quota model:
//  - Crt_QuotaAlloc/Free resolve the owning module (thread-local dispatch
//    scope first, return-address lookup second) and charge that module's
//    quota; every charge is mirrored to the global aggregate so the
//    historical Crt_GetQuotaUsedBytes() accounting is unchanged.
//  - malloc/calloc/realloc/free and operator new/delete externals offered
//    to COFF modules route through the same dispatch.
//  - Outstanding per-module allocations are swept (freed) on unload, so a
//    reload never leaks the previous generation into the aggregate.
//
// Hot reload model:
//  - ModuleManager watches loaded .obj/.dll paths (mtime + size + FNV-1a
//    content hash, debounced). PollHotReload() reloads changed modules:
//    OnUnload -> host ownership cleanup -> image free -> load -> entry ->
//    OnLoad, with the generation counter bumped.
//  - HotState and Config profiles live outside the image and survive.
//  - Reload is refused while plugin code is on the stack (dispatch depth
//    guard); PollHotReload retries on the next tick.
//
// Config / UI / Panorama across reload (no per-module host state kept):
//  - Config profiles are keyed by stable menu path hash
//    (dota::Config::StorageKey), not by widget id, so Config_Save before
//    unload + Config_Load after reload restores values onto recreated
//    widgets. The profile store itself is never cleared by unload.
//  - Ui_* is immediate-mode: no retained widgets, callbacks or ids exist
//    host-side, so there is nothing to clean and nothing dangles.
//  - Panorama_* has no callbacks or interceptors in the ABI (Find / Child /
//    Parent / ChildCount / ChildAt / PanelVisible / PanelRect / GetText /
//    SetText only); panel handles are engine ids, not module resources, so
//    no host cleanup is needed. A plugin must not keep a panel handle in
//    HotState across reload and expect it to stay valid — re-Find panels
//    on OnLoad instead (handles are cheap to re-resolve).

#include "dota/coff_caps.hpp"
#include "dota/detail/abi_autogen.hpp"
#include "kernel_process.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace host {

struct CoffEnvironment {
  CoffEnvironment() = default;
  CoffEnvironment(const CoffEnvironment &) = delete;
  CoffEnvironment &operator=(const CoffEnvironment &) = delete;
  CoffEnvironment(CoffEnvironment &&o) noexcept { *this = std::move(o); }
  CoffEnvironment &operator=(CoffEnvironment &&o) noexcept {
    module_id = o.module_id;
    generation = o.generation;
    path = std::move(o.path);
    capabilities = o.capabilities;
    declared_caps = o.declared_caps;
    declared_caps_found = o.declared_caps_found;
    declared_caps_optional = o.declared_caps_optional;
    abi_requires = o.abi_requires;
    manifest_modes = o.manifest_modes;
    manifest_name = std::move(o.manifest_name);
    manifest_edition = o.manifest_edition;
    manifest_edition_found = o.manifest_edition_found;
    restart_strategy = o.restart_strategy;
    manifest_order_links = std::move(o.manifest_order_links);
    quota_used.store(o.quota_used.load(std::memory_order_relaxed),
                     std::memory_order_relaxed);
    quota_limit.store(o.quota_limit.load(std::memory_order_relaxed),
                      std::memory_order_relaxed);
    api = std::move(o.api);
    owner_token.store(o.owner_token.load(std::memory_order_relaxed),
                      std::memory_order_relaxed);
    trial_mute_orders.store(o.trial_mute_orders.load(std::memory_order_relaxed),
                            std::memory_order_relaxed);
    load_journal = o.load_journal;
    file_mtime = o.file_mtime;
    file_size = o.file_size;
    file_hash = o.file_hash;
    watched = o.watched;
    pdb_path = std::move(o.pdb_path);
    return *this;
  }

  uint64_t module_id = 0; // FNV-1a over the canonical path
  uint32_t generation = 1;
  std::wstring path; // canonical source path (.obj/.coff/.dll)
  uint64_t capabilities = dota::coff::kCapAll;
  // SAM-U: манифест плагина (экспорт DotaPluginCaps); kCapRaw действует,
  // только если выдан хостом (capabilities) И объявлен здесь.
  uint64_t declared_caps = 0;
  bool declared_caps_found = false;
  // SAM-175: необязательные права (экспорт DotaPluginCapsOptional,
  // подмножество declared_caps). Отсутствие экспорта = всё required.
  uint64_t declared_caps_optional = 0;
  // SAM-160: групповой манифест (экспорт DotaPluginAbiRequires, текст
  // "Group>=MAJOR.MINOR,..."). Указатель в образ модуля, читается через
  // AbiRequiresImageView; nullptr — плагин без манифеста (legacy).
  const char *abi_requires = nullptr;
  // SAM-178: режимы/имя (экспорты DotaPluginModes/DotaPluginName).
  // Отсутствие = kModeAny / stem файла (legacy без переимен). Зависимости
  // (DotaPluginDeps) читаются только до загрузки (порядок), копия не хранится.
  uint32_t manifest_modes = ::fn::kModeAny; // отсутствие экспорта = везде
  std::string manifest_name; // копия имени для `f3n ps` (образ может уйти)
  // SAM-230: издание API (экспорт DotaPluginEdition, 0 = legacy без гейта).
  // Читается в MapAndProtect, проверяется в LoadInto до выполнения кода.
  uint32_t manifest_edition = 0;
  bool manifest_edition_found = false;
  // SAM-191: стратегия супервизии (`const uint32_t DotaPluginRestart`,
  // сырое значение fn::RestartStrategy). Отсутствие = OneForOne.
  uint32_t restart_strategy = 0;
  // SAM-204: звенья конвейера приказов (`const char DotaPluginOrderLinks[]`,
  // грамматика fn::CheckManifest / dota::coff::ValidateManifestOrderLinks).
  // Отсутствие/пусто = звеньев нет. Копия текста — для `f3n ps` (поле
  // order_links в WritePluginPsJson): порядок звеньев виден без выполнения
  // кода плагина.
  std::string manifest_order_links;
  // SAM-159: детуры/VMT-хуки, подписки, виджеты и перехваты модуля живут в
  // KernelObjectManager под owner module_id (см. Track* в coff_loader.cpp);
  // здесь остаётся только журнал загрузки (K-04, задел под K-16).

  std::atomic<size_t> quota_used{0};
  std::atomic<size_t> quota_limit{
      static_cast<size_t>(dota::coff::kDefaultModuleQuotaBytes)};

  std::unique_ptr<dota::detail::CoreApiTable> api; // private filtered copy
  std::atomic<uint64_t> owner_token{0}; // Jobs owner token observed at entry
  // SAM-196: trial mute for the first post-reload tick (K-10 step 4/6).
  // While set, the module's private table has the order-issuing verbs
  // nulled (plugin wrappers treat them as unavailable, as with missing
  // kCapOrders); MarkTicked clears it after one tick and journals Trial.
  std::atomic<bool> trial_mute_orders{false};
  LoadJournal load_journal; // per-load step timings (last load)

  // Hot-reload watch snapshot.
  uint64_t file_mtime = 0;
  uint64_t file_size = 0;
  uint64_t file_hash = 0;
  bool watched = false;
  // SAM-125: PDB рядом с .obj (тот же stem, расширение .pdb) — хост ищет его
  // без ручных настроек. Заполняется при загрузке, переживает reload.
  std::wstring pdb_path;
};

// Number of plugin-code dispatches currently on this thread's stack.
// Reload/unload paths refuse to run while > 0 and retry later.
int PluginDispatchDepth() noexcept;

// RAII: mark a host->plugin or plugin-entry transition as in-flight.
class PluginDispatchGuard {
public:
  PluginDispatchGuard() noexcept;
  explicit PluginDispatchGuard(const CoffEnvironment *env) noexcept;
  ~PluginDispatchGuard();
  PluginDispatchGuard(const PluginDispatchGuard &) = delete;
  PluginDispatchGuard &operator=(const PluginDispatchGuard &) = delete;

private:
  bool active_ = false;
  // SAM-179 review-1: вложенный dispatch обязан вернуть внешнее окружение,
  // а не сбросить в nullptr (иначе внешний плагин теряет атрибуцию и его
  // вербы идут доверенным путём хоста: Io_* без kCapFiles, Timer_Arm с
  // module=0). Хранится предыдущее значение tl_DispatchEnv.
  const CoffEnvironment *prev_ = nullptr;
};

// Thread-local override used when the host invokes a known module's code
// (callback dispatch). Null outside dispatch.
const CoffEnvironment *CurrentDispatchEnv() noexcept;

// SAM-159: canonical kernel object name for Track*/Service_Register:
// \Plugins\<stem>\<Type>\<id> (K-06 namespace). Defined in coff_loader.cpp.
std::string KernelObjectName(const CoffEnvironment *env,
                             KernelObjectType type, uint64_t payload_id);
void SetCurrentDispatchEnv(const CoffEnvironment *env) noexcept;

// Resolve the environment that owns a code address (linear scan over loaded
// COFF images). Returns nullptr for host/test/DLL addresses.
CoffEnvironment *CoffEnvForAddress(const void *addr) noexcept;

// Allocator dispatch: dispatch-scope env first, return-address owner second,
// nullptr when neither applies (host/test caller -> global accounting).
CoffEnvironment *ResolveCallerCoffEnv() noexcept;

// Ownership tracking (called from host_impl::* entry points).
void TrackHookSub(CoffEnvironment *env, uint64_t sub_id) noexcept;
void TrackMenuWidget(CoffEnvironment *env, uint64_t widget_id) noexcept;
void TrackNetIntercept(CoffEnvironment *env, uint64_t intercept_id) noexcept;
void TrackUnsafeHook(CoffEnvironment *env, uint64_t hook_id) noexcept;
void TrackTimer(CoffEnvironment *env, uint64_t timer_id) noexcept; // SAM-179

// Release every host-side resource owned by env. Safe to call twice.
void ClearCoffOwnership(CoffEnvironment *env) noexcept;

// Rebuild env->api from the global host table with capabilities applied.
// Core is always forced on.
void BuildModuleApiCopy(CoffEnvironment &env) noexcept;

// Look up a procedure in a module's private table by CoreApiTable field
// name (e.g. "Panorama_Find"). Returns nullptr when absent or nulled by
// capability filtering.
const void *ModuleApiProcByName(const CoffEnvironment &env,
                                const char *proc_name) noexcept;

} // namespace host
