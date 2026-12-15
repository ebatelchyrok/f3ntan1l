#pragma once

// SAM-159 [B0-5]: COFF loader as the kernel core — PluginProcess state,
// kernel object manager, load error codes, load journal.
//
// Host-only. No Windows.h, no exceptions, no RTTI, no macros, no dynamic
// allocation in this header: every type here is trivially copyable and
// usable from the headless test TU exactly like host/src/pool_trace.hpp.
//
// Inventory ("what lives where", K-02/K-06 audit for the PR record):
//   - Plugin resources before SAM-159: hook subs (CoffEnvironment.hook_subs +
//     EventBus), menu widgets (env.menu_widgets + g_MenuWidgets), net
//     intercepts (env.net_intercepts + g_Omni.net_interceptors), unsafe hooks
//     (env.unsafe_hooks), services (g_Services, NO owner), tasks (JobSystem
//     nodes keyed by owner_token, drained via CancelJobsByOwner), heap
//     (per-env quota + SweepQuotaForModule). There is no host timer registry
//     (timers are fn::timer_wheel on the plugin side); there are no per-task
//     host handles (Jobs_* verbs return void, scopes are owner-scoped).
//   - After SAM-159: every resource above is ALSO a kernel object owned by
//     the module_id, closed via KernelObjectManager::CloseOwner on the single
//     unload path (ModuleManager::UnloadCoffAt) and revoked on the fault path
//     (MarkFaultedByEnv -> RevokeOwner). Timer/Task object kinds exist for
//     the K-06 namespace; live per-handle tracking for them arrives with the
//     K-08 capability wave (no host registry to migrate today).

#include <cstddef>
#include <cstdint>

namespace host {

// --- PluginProcess state machine (K-02) ---
//
// Task text names Loading/Ready/Running/Suspended/Faulted/Unloading; the K-02
// table names Mapped/Initializing/.../Gone. Mapping: Loading covers
// Mapped+Initializing (image mapped, entry/OnLoad not yet done), Ready covers
// "initialized, no tick yet". Disabled (policy/user off, image gone) is kept
// from K-02. Transitions run only in the kernel (ModuleManager); user code
// never touches the state field directly.

enum class PluginState : uint8_t {
  Loading = 0, // image mapped, entry/OnLoad pending
  Ready = 1,   // initialized, waiting for the first tick
  Running = 2, // receives ticks, events, tasks
  Suspended = 3, // paused by user/mode: no ticks, no orders (K-15, wave 2)
  Faulted = 4,   // crash contained, resources revoked, policy decides
  Reloading = 5, // ReloadCoffAt holds the slot while swapping generations
  Unloading = 6, // drain + OnUnload + free in progress
  Disabled = 7,  // policy/user off, image unloaded (K-08/K-15, wave 2)
  Gone = 8,      // terminal: record erased
};

inline const char *PluginStateName(PluginState s) noexcept {
  switch (s) {
  case PluginState::Loading:
    return "Loading";
  case PluginState::Ready:
    return "Ready";
  case PluginState::Running:
    return "Running";
  case PluginState::Suspended:
    return "Suspended";
  case PluginState::Faulted:
    return "Faulted";
  case PluginState::Reloading:
    return "Reloading";
  case PluginState::Unloading:
    return "Unloading";
  case PluginState::Disabled:
    return "Disabled";
  case PluginState::Gone:
    return "Gone";
  }
  return "?";
}

// Kernel-only transition check. False = illegal transition, state unchanged.
constexpr bool PluginStateTransitionOk(PluginState from, PluginState to) noexcept {
  switch (from) {
  case PluginState::Loading:
    return to == PluginState::Ready || to == PluginState::Unloading;
  case PluginState::Ready:
    return to == PluginState::Running || to == PluginState::Faulted ||
           to == PluginState::Reloading || to == PluginState::Unloading;
  case PluginState::Running:
    return to == PluginState::Suspended || to == PluginState::Faulted ||
           to == PluginState::Reloading || to == PluginState::Unloading;
  case PluginState::Suspended:
    return to == PluginState::Running || to == PluginState::Faulted ||
           to == PluginState::Reloading || to == PluginState::Unloading;
  case PluginState::Faulted:
    return to == PluginState::Reloading || to == PluginState::Unloading ||
           to == PluginState::Disabled;
  case PluginState::Reloading:
    // Reload swaps the image in place: the drain below keeps Reloading
    // (UnloadCoffAt skips the Unloading hop while set), then Ready/Gone.
    // Running/Suspended are quarantine rollbacks: a failed reload returns
    // the slot to the still-working old generation (ReloadCoffAt).
    return to == PluginState::Ready || to == PluginState::Running ||
           to == PluginState::Suspended || to == PluginState::Faulted ||
           to == PluginState::Unloading;
  case PluginState::Unloading:
    return to == PluginState::Gone;
  case PluginState::Disabled:
    return to == PluginState::Loading;
  case PluginState::Gone:
    return false;
  }
  return false;
}

// Applies the transition when legal; returns false and keeps `state`
// untouched otherwise.
inline bool PluginStateTryEnter(PluginState &state, PluginState to) noexcept {
  if (!PluginStateTransitionOk(state, to))
    return false;
  state = to;
  return true;
}

// --- Load errors: E1xxx codes (K-04; index owned by the wave-2 error task) ---

enum class LoadError : uint16_t {
  Ok = 0,
  FileTruncated = 1001,   // unreadable / truncated object (E1001)
  BadMachine = 1002,      // not AMD64 COFF (E1002)
  WritableExecutable = 1003, // section asks W+X (E1003)
  TlsSection = 1004,      // .tls/.tdata: no TLS in the controlled loader (E1004)
  XcuPayload = 1005,      // non-zero .CRT$XCU: CRT init would be skipped (E1005)
  BannedExternal = 1006,  // CRT throw/unwind/TLS machinery (E1006)
  DeniedExternal = 1007,  // import outside the X-table safe list (E1007)
  BadReloc = 1008,        // unsupported relocation type (E1008)
  UnresolvedReloc = 1009, // relocation against a missing symbol (E1009)
  MissingEntry = 1010,    // no DotaPluginEntry (E1010)
  OverflowRelocs = 1011,  // extended relocation counts (E1011)
  FileIo = 1012,          // cannot read file / size outside caps (E1012)
  ImageTooBig = 1013,     // hostile-object image cap (E1013)
  EntryFailed = 1014,     // DotaPluginEntry false/crashed (E1014)
  OnLoadFailed = 1015,    // plugin OnLoad false/crashed (E1015)
  AbiMismatch = 1016,     // CoreApiTable version/pin mismatch (E1016)
  QuotaExhausted = 1017,  // instance alloc failed under module quota (E1017)
  ProtectFailed = 1018,   // VirtualProtect/HeapCreate/image commit failed (E1018)
  BadManifest = 1019,    // unknown cap bit / optional outside required (E1019)
};

inline const char *LoadErrorCodeText(LoadError e) noexcept {
  switch (e) {
  case LoadError::Ok:
    return "E1000";
  case LoadError::FileTruncated:
    return "E1001";
  case LoadError::BadMachine:
    return "E1002";
  case LoadError::WritableExecutable:
    return "E1003";
  case LoadError::TlsSection:
    return "E1004";
  case LoadError::XcuPayload:
    return "E1005";
  case LoadError::BannedExternal:
    return "E1006";
  case LoadError::DeniedExternal:
    return "E1007";
  case LoadError::BadReloc:
    return "E1008";
  case LoadError::UnresolvedReloc:
    return "E1009";
  case LoadError::MissingEntry:
    return "E1010";
  case LoadError::OverflowRelocs:
    return "E1011";
  case LoadError::FileIo:
    return "E1012";
  case LoadError::ImageTooBig:
    return "E1013";
  case LoadError::EntryFailed:
    return "E1014";
  case LoadError::OnLoadFailed:
    return "E1015";
  case LoadError::AbiMismatch:
    return "E1016";
  case LoadError::QuotaExhausted:
    return "E1017";
  case LoadError::ProtectFailed:
    return "E1018";
  case LoadError::BadManifest:
    return "E1019";
  }
  return "E1???";
}

// Short fix-oriented text. Header-only (no OS dependency, no host link):
// the loader prefixes audit failures with [E1xxx] so `f3n explain` (K-16,
// wave 2) can resolve them without parsing prose. The single-TU headless
// tests use these without linking the host library.
inline const char *LoadErrorText(LoadError e) noexcept {
  switch (e) {
  case LoadError::Ok:
    return "ok";
  case LoadError::FileTruncated:
    return "object truncated or unreadable (E1001): rebuild the plugin .obj";
  case LoadError::BadMachine:
    return "unsupported machine, need AMD64 COFF (E1002): check the compiler target";
  case LoadError::WritableExecutable:
    return "section asks W+X (E1003): rebuild without writable-executable sections";
  case LoadError::TlsSection:
    return "TLS section rejected (E1004): COFF modules must not carry TLS";
  case LoadError::XcuPayload:
    return "non-zero .CRT$XCU payload (E1005): dynamic initializers never run, "
           "move init into OnLoad";
  case LoadError::BannedExternal:
    return "banned external (E1006): exception/unwind/CRT-throw machinery is "
           "forbidden, build CRT-free (/Zl /GS- /EHs-c- /GR-)";
  case LoadError::DeniedExternal:
    return "external not on the safe list (E1007): import only via the X-table";
  case LoadError::BadReloc:
    return "unsupported relocation type (E1008): only ABSOLUTE/ADDR64/ADDR32NB/REL32*";
  case LoadError::UnresolvedReloc:
    return "unresolved relocation (E1009): external failed the audit";
  case LoadError::MissingEntry:
    return "DotaPluginEntry missing (E1010): the object defines no plugin entry";
  case LoadError::OverflowRelocs:
    return "extended relocation counts unsupported (E1011)";
  case LoadError::FileIo:
    return "cannot read the object file (E1012): missing file or size outside caps";
  case LoadError::ImageTooBig:
    return "image exceeds the hostile-object cap (E1013)";
  case LoadError::EntryFailed:
    return "DotaPluginEntry failed (E1014): returned false, version mismatch, or crashed";
  case LoadError::OnLoadFailed:
    return "plugin OnLoad failed (E1015): see the debug channel for details";
  case LoadError::AbiMismatch:
    return "plugin ABI version/pin mismatch (E1016): rebuild against this host";
  case LoadError::QuotaExhausted:
    return "plugin instance allocation failed (E1017): module quota exhausted";
  case LoadError::ProtectFailed:
    return "cannot protect the mapped image (E1018): VirtualProtect/heap failure";
  case LoadError::BadManifest:
    return "bad plugin manifest (E1019): unknown capability bit or "
           "DotaPluginCapsOptional outside DotaPluginCaps";
  }
  return "unknown load error";
}

// Maps a CoffLoader::AuditCode numeric value (host_core.hpp) to LoadError.
// Unknown codes map to FileTruncated (fail closed, never Ok).
inline LoadError LoadErrorFromAudit(int audit_code) noexcept {
  // Numeric mirror of CoffLoader::AuditCode (host_core.hpp).
  switch (audit_code) {
  case 0:
    return LoadError::Ok;
  case 1:
    return LoadError::FileTruncated;
  case 2:
    return LoadError::BadMachine;
  case 3:
    return LoadError::TlsSection;
  case 4:
    return LoadError::XcuPayload;
  case 5:
    return LoadError::BannedExternal;
  case 6:
    return LoadError::DeniedExternal;
  case 7:
    return LoadError::BadReloc;
  case 8:
    return LoadError::UnresolvedReloc;
  case 9:
    return LoadError::MissingEntry;
  case 10:
    return LoadError::OverflowRelocs;
  case 11:
    return LoadError::WritableExecutable;
  default:
    return LoadError::FileTruncated;
  }
}

// --- Kernel objects and handles (K-06) ---
//
// The plugin sees a handle as index+generation (stale handles never alias a
// recycled object). Owner is always the module_id (stable across reload
// generations and independent of the Jobs owner_token, which is assigned
// lazily at first enqueue). Namespace: \Plugins\<stem>\<Type>\<id>,
// services live at \Services\<id-hex>.

enum class KernelObjectType : uint8_t {
  Timer = 0,       // reserved: no host timer registry in wave 0 (fn::timer_wheel
                   // is plugin-side); CloseOwner asserts none live
  Subscription = 1, // EventBus sub owned by the module
  Task = 2,        // reserved: JobSystem nodes stay owner_token-drained via
                   // CancelJobsByOwner; per-task handles arrive with K-08
  Service = 3,     // g_Services entry with a module owner (owner 0 = host)
  Heap = 4,        // per-module quota heap (swept by SweepQuotaForModule)
  MenuWidget = 5,  // retained menu widget created by the module
  NetIntercept = 6, // packet intercept owned by the module
  UnsafeHook = 7,  // detour/VMT hook (kCapRaw), removed before image free
};

inline const char *KernelObjectTypeName(KernelObjectType t) noexcept {
  switch (t) {
  case KernelObjectType::Timer:
    return "Timer";
  case KernelObjectType::Subscription:
    return "Subscription";
  case KernelObjectType::Task:
    return "Task";
  case KernelObjectType::Service:
    return "Service";
  case KernelObjectType::Heap:
    return "Heap";
  case KernelObjectType::MenuWidget:
    return "MenuWidget";
  case KernelObjectType::NetIntercept:
    return "NetIntercept";
  case KernelObjectType::UnsafeHook:
    return "UnsafeHook";
  }
  return "?";
}

struct KernelHandle {
  uint32_t index = 0xFFFFFFFFu;
  uint32_t gen = 0;

  constexpr bool Valid() const noexcept { return index != 0xFFFFFFFFu; }
  constexpr bool operator==(const KernelHandle &) const noexcept = default;
};

inline constexpr KernelHandle kInvalidKernelHandle{};

// --- Load journal (K-04 step timings, feeds K-16) ---
//
// Fixed capacity, no allocation: recorded with a QueryPerformanceCounter
// delta per step on the load path, printed to the debug channel and kept on
// the module record. durations are microseconds.

enum class LoadStep : uint8_t {
  ReadFile = 0,
  Parse = 1,
  Audit = 2,
  MapSections = 3,
  Relocate = 4,
  Protect = 5,
  ResolveEntry = 6,
  BuildApi = 7,
  RunEntry = 8,
  RunOnLoad = 9,
  RegisterImage = 10,
  Done = 11,
};

inline const char *LoadStepName(LoadStep s) noexcept {
  switch (s) {
  case LoadStep::ReadFile:
    return "read";
  case LoadStep::Parse:
    return "parse";
  case LoadStep::Audit:
    return "audit";
  case LoadStep::MapSections:
    return "map";
  case LoadStep::Relocate:
    return "reloc";
  case LoadStep::Protect:
    return "protect";
  case LoadStep::ResolveEntry:
    return "entry";
  case LoadStep::BuildApi:
    return "api";
  case LoadStep::RunEntry:
    return "run-entry";
  case LoadStep::RunOnLoad:
    return "onload";
  case LoadStep::RegisterImage:
    return "register";
  case LoadStep::Done:
    return "done";
  }
  return "?";
}

struct LoadJournal {
  static constexpr size_t kCap = 12;
  struct Entry {
    LoadStep step = LoadStep::ReadFile;
    uint64_t duration_us = 0;
  };
  Entry entries[kCap]{};
  uint8_t count = 0;

  bool Record(LoadStep step, uint64_t duration_us) noexcept {
    if (count >= kCap)
      return false;
    entries[count].step = step;
    entries[count].duration_us = duration_us;
    ++count;
    return true;
  }
  void Reset() noexcept { count = 0; }
};

// --- Kernel object manager (host side; definition in kernel_process.cpp) ---
//
// Single table for all plugin-owned resources. Every Track* path creates one
// object; the single unload path (UnloadCoffAt) closes the whole owner table
// so a leaked handle is impossible by construction; a dev-build leftover is
// printed with its \Plugins\... name. Thread-safe.

class KernelObjectManager {
public:
  // Creates an object; payload is the underlying id (sub/widget/service id,
  // 0 for Heap). Returns an invalid handle only when out of slots.
  // Not noexcept: the name copy may allocate (fail-closed only via terminate,
  // same as every other allocating host path; callers pass short names).
  KernelHandle Create(KernelObjectType type, uint64_t owner_module_id,
                      uint64_t payload_id, const char *name);

  // Drops every object whose payload equals payload_id (single-unsubscribe
  // paths: Hook_Unsubscribe, Net_UninterceptPacket).
  size_t ReleaseByPayload(KernelObjectType type, uint64_t payload_id) noexcept;

  // Copies payload ids of (owner, type) into out (up to cap); returns the
  // total count. Fault path: explicit revocation walks these lists.
  size_t CollectPayloads(uint64_t owner_module_id, KernelObjectType type,
                         uint64_t *out, size_t cap) noexcept;
  // True when another live owner tracks the same payload (shared menu
  // widgets resolve by path hash across modules/generations).
  bool IsPayloadOwnedElsewhere(KernelObjectType type, uint64_t self_owner,
                               uint64_t payload_id) noexcept;

  // Closes ALL objects of an owner: per-type release of live resources, then
  // bookkeeping drop. Returns the number of live objects closed. Any live
  // object here is a plugin leak; each is printed with its name, except
  // MenuWidget (no Menu_Remove verb exists, so the kernel always closes it —
  // printing it would flag every plugin on every unload). Not noexcept: the
  // leak report allocates (K-06 "leak reads as the list of objects the
  // plugin never closed").
  size_t CloseOwner(uint64_t owner_module_id);
  // Drops bookkeeping only (fault path: resources already revoked).
  size_t RevokeOwner(uint64_t owner_module_id) noexcept;

  size_t LiveCount(uint64_t owner_module_id) noexcept;
  size_t LiveCountFor(uint64_t owner_module_id, KernelObjectType type) noexcept;
  size_t LiveTotal() noexcept;
  uint64_t CreatedTotal() noexcept;
  uint64_t ClosedTotal() noexcept;

  KernelObjectManager(const KernelObjectManager &) = delete;
  KernelObjectManager &operator=(const KernelObjectManager &) = delete;

private:
  friend KernelObjectManager &KernelObjects() noexcept;
  KernelObjectManager() = default;
};

KernelObjectManager &KernelObjects() noexcept;

} // namespace host
