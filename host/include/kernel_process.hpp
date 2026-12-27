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

#include "fn/manifest.hpp"

#include "dota/phase.hpp"

#include <cstddef>
#include <cstdint>
#include <mutex>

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

// --- Hang watchdog (SAM-191, plan_v3 K-09; Q-30: budgets removed) ---
//
// No quotas: a plugin gets no time slice. One fixed policy for every entry
// (hook, tick, task, callback, middleware): past kProfileUs the overrun is
// a profile mark (CoreEvent::LongTick + FlightRecorder, no fault); past
// kHangUs it is a hang and rides the single recovery ladder below through
// the normal fault path (synthetic code kHangFaultCode).
struct WatchdogPolicy {
  static constexpr uint64_t kProfileUs = 250000;   // 250 ms: profile mark
  static constexpr uint64_t kHangUs = 3000000;     // 3 s: hang, fault path
  static constexpr uint32_t kHangFaultCode = 0xE191u; // synthetic hang code

  // K-09 entry level: on Game/Hook the hung call cannot be preempted (the
  // game stands with the plugin), so a hang holds the module disabled till
  // the user enables it again; on Worker/Idle the hang rides the normal
  // ladder (restart with a pause, the pool keeps the other tasks running).
  enum class EntryLevel : uint8_t { Game = 0, Hook = 1, Worker = 2, Idle = 3 };

  static constexpr bool IsPinned(EntryLevel level) noexcept {
    return level == EntryLevel::Game || level == EntryLevel::Hook;
  }

  enum class Verdict : uint8_t { Ok = 0, ProfileMark = 1, Hang = 2 };

  static constexpr Verdict Classify(uint64_t elapsed_us) noexcept {
    if (elapsed_us >= kHangUs)
      return Verdict::Hang;
    if (elapsed_us >= kProfileUs)
      return Verdict::ProfileMark;
    return Verdict::Ok;
  }

  static const char *VerdictName(Verdict v) noexcept {
    switch (v) {
    case Verdict::Ok:
      return "ok";
    case Verdict::ProfileMark:
      return "profile-mark";
    case Verdict::Hang:
      return "hang";
    }
    return "?";
  }
};

// --- One recovery ladder (SAM-191, plan_v3 K-09; Q-33: single policy) ---
//
// The only policy for every fault (SEH crash, hang, component fault).
// Counters and thresholds live here and nowhere else; the full text is in
// docs/recovery.md. Wiring: ModuleManager feeds NoteFault/NoteMatchBoundary
// on the fault path; restart itself rides ReloadPlugin.
enum class RecoveryAction : uint8_t {
  RestartAfterPause = 0, // restart, pause in Decision.pause_ms
  DisableTillMatchEnd = 1, // off till match end, report saved
  DisableTillUpdate = 2,   // broken till plugin update (user may force-enable)
};

inline const char *RecoveryActionName(RecoveryAction a) noexcept {
  switch (a) {
  case RecoveryAction::RestartAfterPause:
    return "restart";
  case RecoveryAction::DisableTillMatchEnd:
    return "disabled-till-match-end";
  case RecoveryAction::DisableTillUpdate:
    return "disabled-till-update";
  }
  return "?";
}

struct RecoveryPolicy {
  // Thresholds (single place, see docs/recovery.md).
  static constexpr uint32_t kFaultsToDisable = 3;  // 3rd fault in a match
  static constexpr uint32_t kMatchesToBreak = 3;   // faults in 3 matches in a row
  static constexpr uint64_t kRestartPauseMs1 = 100;
  static constexpr uint64_t kRestartPauseMs2 = 2000;
  // Synthetic fault code for a component fault escalated to the module
  // (OnComponentFault at the ladder top, same path as a hang).
  static constexpr uint32_t kComponentFaultCode = 0xE192u;

  struct Decision {
    RecoveryAction action = RecoveryAction::RestartAfterPause;
    uint64_t pause_ms = 0;
  };

  uint32_t faults_in_match = 0;
  uint32_t matches_with_faults_row = 0;
  bool broken_till_update = false;

  // One fault: first two restart with a growing pause, third disables.
  // A broken module stays broken (action only, no counter motion); past the
  // ladder top the counter clamps at kFaultsToDisable (no 4, 5, ...).
  constexpr Decision NoteFault() noexcept {
    if (broken_till_update)
      return {RecoveryAction::DisableTillUpdate, 0};
    if (faults_in_match >= kFaultsToDisable)
      return {RecoveryAction::DisableTillMatchEnd, 0};
    ++faults_in_match;
    if (faults_in_match == 1)
      return {RecoveryAction::RestartAfterPause, kRestartPauseMs1};
    if (faults_in_match == 2)
      return {RecoveryAction::RestartAfterPause, kRestartPauseMs2};
    return {RecoveryAction::DisableTillMatchEnd, 0};
  }

  // Match boundary: the per-match counter resets here (fresh ladder next
  // match); the row of faulty matches grows only on faulty matches and a
  // clean match resets it. Three faulty matches in a row break the module
  // till its update; an update (NoteUpdated) clears everything.
  constexpr void NoteMatchBoundary(bool had_fault) noexcept {
    if (had_fault) {
      if (++matches_with_faults_row >= kMatchesToBreak)
        broken_till_update = true;
    } else {
      matches_with_faults_row = 0;
    }
    faults_in_match = 0;
  }

  constexpr void NoteUpdated() noexcept {
    faults_in_match = 0;
    matches_with_faults_row = 0;
    broken_till_update = false;
  }

  // Short user text; the full report is the crash-report file (recovery.md).
  static const char *UserText(RecoveryAction a) noexcept {
    switch (a) {
    case RecoveryAction::RestartAfterPause:
      return "plugin restarted after a fault";
    case RecoveryAction::DisableTillMatchEnd:
      return "plugin disabled till match end, report saved";
    case RecoveryAction::DisableTillUpdate:
      return "plugin broken, waiting for update";
    }
    return "?";
  }
};

// --- Watchdog in-flight registry (SAM-191, plan_v3 K-09) ---
//
// A return measurement alone never sees a true hang (hung code never
// returns), so every entry into plugin code (hook, tick, task, callback,
// net intercept) registers here and unregisters on exit. A poll
// (ModuleManager::PollWatchdog, every tick) faults entries older than
// kHangUs with fault_addr = the hung callback (symbolication names the
// "завис в функции Y" function); the 250 ms mark stays on the exit path.
// Clock is caller-provided microseconds (QPC in prod, fake in tests), so the
// whole registry is deterministic without sleeps. Fixed slots, one mutex,
// no allocation; game thread only drains, workers only enter/exit.
class WatchdogFlight {
public:
  static constexpr size_t kSlots = 16;
  // Token layout (int, -1 = registry full): low 4 bits = slot index,
  // the rest = slot generation. A late ExitAt from a hung thread must not
  // close a reused slot and must not bill the new entry's start time, so
  // every generation check below compares the full token, not the index.
  static constexpr uint32_t kIndexBits = 4;
  static constexpr uint32_t kGenMask = 0x07FFFFFFu; // token stays >= 0

  struct Slot {
    bool active = false;
    const void *addr = nullptr; // hung callback for fault_addr/symbolication
    uint32_t tag = 0;           // topic or entry kind hash (profile line)
    uint64_t start_us = 0;      // caller clock
    uint32_t gen = 0;           // entry generation (never 0 while active)
    WatchdogPolicy::EntryLevel level =
        WatchdogPolicy::EntryLevel::Game; // K-09: pinned unless stated
  };

  // Token is index|generation, -1 when full (caller still runs unguarded;
  // full means 16 hung entries, the poll is already faulting them).
  // Locking, so not noexcept (same rule as CoreJournal below).
  // Level defaults to Game (pinned, conservative): callers on preemptible
  // paths (pool workers) pass Worker/Idle explicitly.
  int EnterAt(const void *addr, uint32_t tag, uint64_t now_us,
              WatchdogPolicy::EntryLevel level =
                  WatchdogPolicy::EntryLevel::Game) {
    std::lock_guard<std::mutex> lock(mtx_);
    for (size_t i = 0; i < kSlots; ++i) {
      if (!slots_[i].active) {
        slots_[i].active = true;
        slots_[i].addr = addr;
        slots_[i].tag = tag;
        slots_[i].start_us = now_us;
        slots_[i].gen = NextGenLocked();
        slots_[i].level = level;
        return TokenOf(i, slots_[i].gen);
      }
    }
    return -1;
  }

  // False for a stale token: the slot was dropped (fault containment) and
  // either sleeps free or runs a newer entry — a returning hung thread
  // then measures nothing (elapsed stays 0: Ok, silent) instead of billing
  // the stranger's start time.
  bool ExitAt(int token, uint64_t now_us, uint64_t *out_elapsed_us) {
    if (out_elapsed_us)
      *out_elapsed_us = 0;
    std::lock_guard<std::mutex> lock(mtx_);
    const int idx = LiveIndexLocked(token);
    if (idx < 0)
      return false;
    if (out_elapsed_us)
      *out_elapsed_us = now_us >= slots_[idx].start_us
                            ? now_us - slots_[idx].start_us
                            : 0;
    slots_[idx].active = false;
    return true;
  }

  // Drop exactly the entry the token names (generation-checked): parallel
  // pool items share one callback address with different tags, so dropping
  // by address would kill innocent siblings. False for a stale token.
  bool DropToken(int token) {
    std::lock_guard<std::mutex> lock(mtx_);
    const int idx = LiveIndexLocked(token);
    if (idx < 0)
      return false;
    slots_[idx].active = false;
    return true;
  }

  // Entries at/over the hang threshold (slot order, at most cap).
  // They stay active: the faulter drops each by its token after
  // containment (DropToken, same generation check as ExitAt).
  size_t CollectHung(uint64_t now_us, Slot *out, int *out_tok, size_t cap) {
    if (!out || !out_tok || cap == 0)
      return 0;
    std::lock_guard<std::mutex> lock(mtx_);
    size_t n = 0;
    for (size_t i = 0; i < kSlots && n < cap; ++i) {
      if (!slots_[i].active)
        continue;
      const uint64_t elapsed = now_us >= slots_[i].start_us
                                   ? now_us - slots_[i].start_us
                                   : 0;
      if (elapsed >= WatchdogPolicy::kHangUs) {
        out[n] = slots_[i];
        out_tok[n] = TokenOf(i, slots_[i].gen);
        ++n;
      }
    }
    return n;
  }

  void DropAll() {
    std::lock_guard<std::mutex> lock(mtx_);
    for (auto &s : slots_)
      s.active = false;
  }

  size_t ActiveCount() const {
    std::lock_guard<std::mutex> lock(mtx_);
    size_t n = 0;
    for (const auto &s : slots_)
      n += s.active ? 1 : 0;
    return n;
  }

  WatchdogFlight(const WatchdogFlight &) = delete;
  WatchdogFlight &operator=(const WatchdogFlight &) = delete;
  WatchdogFlight() = default;

private:
  // Caller holds mtx_. Token -1 (registry full) never reaches here.
  static int TokenOf(size_t i, uint32_t gen) noexcept {
    return static_cast<int>((gen << kIndexBits) |
                            static_cast<uint32_t>(i));
  }

  // Caller holds mtx_. Generations are process-monotonic, so a live entry
  // never aliases an older token of the same slot within 2^27 entries;
  // 0 is skipped so a zeroed token never validates.
  uint32_t NextGenLocked() {
    uint32_t g = next_gen_++ & kGenMask;
    if (g == 0)
      g = next_gen_++ & kGenMask;
    return g == 0 ? 1 : g;
  }

  // Caller holds mtx_. Index of the live entry the token names, -1 for a
  // foreign, dropped or reused slot.
  int LiveIndexLocked(int token) const noexcept {
    if (token < 0)
      return -1;
    const uint32_t u = static_cast<uint32_t>(token);
    const size_t idx = u & 0xFu;
    if (idx >= kSlots || !slots_[idx].active ||
        slots_[idx].gen != (u >> kIndexBits))
      return -1;
    return static_cast<int>(idx);
  }

  mutable std::mutex mtx_;
  Slot slots_[kSlots]{};
  uint32_t next_gen_ = 1;
};

// --- OTP supervision scope (SAM-191, plan_v3 K-09) ---
//
// The component tree lives in the image; the host keeps the declared
// strategy, counts the fault on the single ladder and computes which
// components restart. Physical restart runs in-image (it reads its own
// manifest); the ladder top escalates to a module fault.
struct SuperviseScope {
  uint32_t begin = 0; // first component index to restart
  uint32_t count = 0; // how many (0 = nothing to restart)
};

constexpr SuperviseScope
SuperviseRestartSet(fn::RestartStrategy strategy, uint32_t failed,
                    uint32_t total) noexcept {
  if (total == 0)
    return {};
  if (failed >= total)
    failed = total - 1;
  switch (strategy) {
  case fn::RestartStrategy::OneForAll:
    return {0, total};
  case fn::RestartStrategy::RestForOne:
    return {failed, total - failed};
  case fn::RestartStrategy::OneForOne:
  default:
    return {failed, 1};
  }
}

// --- Tick phase driver (SAM-191, plan_v3 R-10) ---
//
// The host owns the phase clock: FentanylTick enters Ingest/Think/Decide/
// Frame/Idle around the real stages (profile band + OnTickPhase topic per
// transition so each plugin mirrors it into its own PhaseBeacon). Work that
// misses tick N returns in Decide of N+1 with a TickLate mark; DrainDecide
// reports how late it was (profile + FlightRecord, no Ticket type yet —
// order receipts belong to the order-pipeline wave). Fixed ring, no
// allocation; game thread only.
class TickPhaseDriver {
public:
  static constexpr size_t kDeferredCap = 48;

  struct Deferred {
    void (*fn)(void *, ::dota::TickLate) noexcept = nullptr;
    void *ctx = nullptr;
    uint32_t from_tick = 0;
  };

  struct DrainStats {
    uint32_t ran = 0;
    uint32_t late = 0;     // items with LateByTicks > 0
    uint32_t max_late = 0; // worst LateByTicks this drain
    uint32_t dropped = 0;  // cumulative overflow drops
  };

  void EnterPhase(::dota::TickPhase p) noexcept { phase_ = p; }
  ::dota::TickPhase Current() const noexcept { return phase_; }

  // False when the ring is full (dropped_ grows; the caller logs it).
  bool Defer(void (*fn)(void *, ::dota::TickLate) noexcept, void *ctx,
             uint32_t from_tick) noexcept {
    if (!fn || count_ >= kDeferredCap) {
      ++dropped_;
      return false;
    }
    ring_[tail_] = Deferred{fn, ctx, from_tick};
    tail_ = (tail_ + 1) % kDeferredCap;
    ++count_;
    return true;
  }

  size_t Pending() const noexcept { return count_; }

  DrainStats DrainDecide(uint32_t now_tick) noexcept {
    DrainStats st{};
    st.dropped = dropped_;
    while (count_ > 0) {
      Deferred d = ring_[head_];
      head_ = (head_ + 1) % kDeferredCap;
      --count_;
      const ::dota::TickLate late{d.from_tick};
      const uint32_t by = late.LateByTicks(now_tick);
      if (by > 0) {
        ++st.late;
        if (by > st.max_late)
          st.max_late = by;
      }
      ++st.ran;
      if (d.fn)
        d.fn(d.ctx, late);
    }
    return st;
  }

  TickPhaseDriver(const TickPhaseDriver &) = delete;
  TickPhaseDriver &operator=(const TickPhaseDriver &) = delete;
  TickPhaseDriver() = default;

private:
  ::dota::TickPhase phase_ = ::dota::TickPhase::Unknown;
  Deferred ring_[kDeferredCap]{};
  size_t head_ = 0;
  size_t tail_ = 0;
  size_t count_ = 0;
  uint32_t dropped_ = 0;
};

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
  Timer = 0,       // SAM-179: ядерный таймер (реестр на fn::TimerWheel,
                   // закрытие — CloseOwner тем же путём, что подписки)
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

// --- Host modes (SAM-178, plan_v3 K-15) ---
//
// Pure transition rule for mode gating. Ready modules are left alone here:
// the first tick promotes Ready -> Running (MarkTicked) and immediately
// suspends when the modes mismatch, so the transition table needs no new
// edge (Ready -> Suspended stays illegal by construction).
inline PluginState ModeTargetState(PluginState cur, uint32_t modes,
                                   uint32_t host_mode) noexcept {
  const bool allowed = ::fn::ModeAllowed(modes, host_mode);
  if (!allowed && cur == PluginState::Running)
    return PluginState::Suspended;
  if (allowed && cur == PluginState::Suspended)
    return PluginState::Running;
  return cur;
}

// --- Core journal (SAM-178, plan_v3 K-16) ---
//
// ETW-like ring: fixed capacity, overwrites the oldest, never grows.
// seq orders events; tick stamps the host tick (0 when tickless).
// Index of a single capability bit (kCapIntercept -> 10); 0 for empty.
constexpr uint32_t CapBitIndex(uint64_t cap) noexcept {
  uint32_t i = 0;
  while (cap > 1u) {
    cap >>= 1;
    ++i;
  }
  return i;
}

enum class CoreEvent : uint8_t {
  Boot = 0,       // boot step finished (code = BootStep)
  Load = 1,       // module loaded/unloaded (code = LoadError)
  StateChange = 2, // PluginState transition (code = new state)
  Fault = 3,      // crash contained (code = exception code)
  Handle = 4, // kernel object open/close (open: code = KernelObjectType;
               // owner drain: code = closed count)
  Deny = 5,       // capability/right refused (code = CapBitIndex(right))
  LongTick = 6,   // tick over the watchdog threshold (пишет сторож K-09)
  Override = 7,   // чужое действие перебито (пишет конвейер ордеров M)
  Service = 8,    // service registered/lost (code = 0 register, 1 lost)
  Reload = 9,     // K-10 reload-transaction step (code = dota::ReloadStep)
};

inline const char *CoreEventName(CoreEvent e) noexcept {
  switch (e) {
  case CoreEvent::Boot:
    return "boot";
  case CoreEvent::Load:
    return "load";
  case CoreEvent::StateChange:
    return "state";
  case CoreEvent::Fault:
    return "fault";
  case CoreEvent::Handle:
    return "handle";
  case CoreEvent::Deny:
    return "deny";
  case CoreEvent::LongTick:
    return "longtick";
  case CoreEvent::Override:
    return "override";
  case CoreEvent::Service:
    return "service";
  case CoreEvent::Reload:
    return "reload";
  }
  return "?";
}

struct CoreEventRecord {
  uint64_t seq = 0;        // 1-based, strictly increasing
  uint32_t tick = 0;       // host tick at record time
  CoreEvent kind = CoreEvent::Boot;
  uint64_t plugin_hash = 0; // module_id, 0 for host-wide events
  uint32_t code = 0;       // kind-specific code (see CoreEvent)
  uint64_t duration_us = 0; // step time for Boot, elapsed ms for LongTick
};

class CoreJournal {
public:
  static constexpr size_t kCap = 256;

  // Locking (std::mutex), so deliberately NOT noexcept: a lock failure must
  // propagate instead of terminating the host from a noexcept boundary.
  void Record(uint32_t tick, CoreEvent kind, uint64_t plugin_hash,
              uint32_t code, uint64_t duration_us = 0) {
    std::lock_guard<std::mutex> lock(mtx_);
    CoreEventRecord r{};
    r.seq = seq_next_++;
    r.tick = tick;
    r.kind = kind;
    r.plugin_hash = plugin_hash;
    r.code = code;
    r.duration_us = duration_us;
    ring_[head_] = r;
    head_ = (head_ + 1) % kCap;
    if (count_ < kCap)
      ++count_;
  }

  size_t Count() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return count_;
  }
  static constexpr size_t Cap() noexcept { return kCap; }

  // Copies records oldest-first into out (up to cap), returns copied count.
  // The same order feeds the match-recording save (K-16). Locking, so not
  // noexcept (see Record).
  size_t Snapshot(CoreEventRecord *out, size_t cap) const {
    if (!out || cap == 0)
      return 0;
    std::lock_guard<std::mutex> lock(mtx_);
    const size_t n = count_ < cap ? count_ : cap;
    const size_t start = (head_ + kCap - count_) % kCap;
    for (size_t i = 0; i < n; ++i)
      out[i] = ring_[(start + i) % kCap];
    return n;
  }

  // Clears buffered records; seq stays strictly increasing across resets
  // (seq_next_ is preserved), so a seq still orders records host-wide and a
  // post-reset record never collides with a pre-reset one. Locking, so not
  // noexcept (see Record).
  void Reset() {
    std::lock_guard<std::mutex> lock(mtx_);
    count_ = 0;
    head_ = 0;
  }

  CoreJournal(const CoreJournal &) = delete;
  CoreJournal &operator=(const CoreJournal &) = delete;
  CoreJournal() = default;

private:
  mutable std::mutex mtx_;
  CoreEventRecord ring_[kCap]{};
  size_t head_ = 0;
  size_t count_ = 0;
  uint64_t seq_next_ = 1;
};

// --- Boot steps (SAM-178, plan_v3 K-01) ---
//
// Fixed host start steps; every step writes one CoreEvent::Boot record with
// its duration, so the journal shows the time of each step. Steps the build
// does not perform stay Skipped (never silently zero).
enum class BootStep : uint8_t {
  CheckGame = 0,   // версия игры и отпечаток схем
  CheckPatterns = 1, // быстрая проверка паттернов при обновлении
  BuildBridges = 2,  // мосты к схемам/движку
  BuildXTable = 3,   // сборка X-таблицы
  ReadManifests = 4, // чтение манифестов до выполнения кода
  SortDeps = 5,      // топосорт по DotaPluginDeps
  LoadPackages = 6,  // загрузка пакетов
  EnterMode = 7,     // переход в рабочий режим
};

inline const char *BootStepName(BootStep s) noexcept {
  switch (s) {
  case BootStep::CheckGame:
    return "check-game";
  case BootStep::CheckPatterns:
    return "check-patterns";
  case BootStep::BuildBridges:
    return "bridges";
  case BootStep::BuildXTable:
    return "xtable";
  case BootStep::ReadManifests:
    return "manifests";
  case BootStep::SortDeps:
    return "sort-deps";
  case BootStep::LoadPackages:
    return "load";
  case BootStep::EnterMode:
    return "enter-mode";
  }
  return "?";
}

enum class BootStatus : uint8_t { Skipped = 0, Ran = 1, Failed = 2 };

struct BootLog {
  static constexpr size_t kSteps = 8;
  uint64_t duration_us[kSteps]{};
  BootStatus status[kSteps]{};

  void Record(BootStep step, uint64_t dur_us,
              BootStatus st) noexcept {
    const size_t i = static_cast<size_t>(step);
    if (i >= kSteps)
      return;
    duration_us[i] = dur_us;
    status[i] = st;
  }

  uint64_t TotalRanUs() const noexcept {
    uint64_t total = 0;
    for (size_t i = 0; i < kSteps; ++i)
      if (status[i] == BootStatus::Ran)
        total += duration_us[i];
    return total;
  }

  void Reset() noexcept {
    for (size_t i = 0; i < kSteps; ++i) {
      duration_us[i] = 0;
      status[i] = BootStatus::Skipped;
    }
  }
};

// --- Dependency-ordered load (SAM-178, plan_v3 K-01) ---
//
// Kahn over manifest names; unknown dep targets are external services and
// do not constrain the order; a cycle among KNOWN modules (self-dep counts)
// refuses the whole batch. Deterministic: independent modules keep their
// input order. No allocation: the caller owns out_order/scratch (all size
// n). Returns true with out_order filled (input indices in load order);
// false with *out_cycle0/*out_cycle1 naming two inputs of the cycle.
struct ManifestNode {
  std::string_view name{};
  std::string_view deps{}; // "имя[>=версия],..." (может быть пусто)
};

inline bool OrderByManifestDeps(const ManifestNode *nodes, size_t n,
                                size_t *out_order, size_t *scratch_indeg,
                                size_t *scratch_queue,
                                size_t *out_cycle0 = nullptr,
                                size_t *out_cycle1 = nullptr) noexcept {
  if (n == 0)
    return true;
  if (!nodes || !out_order || !scratch_indeg || !scratch_queue)
    return false;
  auto find = [&](std::string_view name) -> size_t {
    if (name.empty())
      return n;
    for (size_t i = 0; i < n; ++i)
      if (!nodes[i].name.empty() && nodes[i].name == name)
        return i;
    return n;
  };
  // Counts segs of node i that target module u (with multiplicity; the
  // release phase decrements by the same count, so duplicates are safe).
  auto count_to = [&](size_t i, size_t u) -> size_t {
    size_t cnt = 0;
    std::string_view rest = nodes[i].deps;
    while (!rest.empty()) {
      size_t comma = rest.find(',');
      std::string_view seg = ::fn::detail_manifest::Trim(
          comma == std::string_view::npos ? rest : rest.substr(0, comma));
      if (comma == std::string_view::npos)
        rest = {};
      else
        rest = rest.substr(comma + 1);
      if (seg.empty())
        continue;
      if (find(::fn::detail_manifest::DepEntryTarget(seg)) == u)
        ++cnt;
    }
    return cnt;
  };
  for (size_t i = 0; i < n; ++i) {
    scratch_indeg[i] = 0;
    std::string_view rest = nodes[i].deps;
    while (!rest.empty()) {
      size_t comma = rest.find(',');
      std::string_view seg = ::fn::detail_manifest::Trim(
          comma == std::string_view::npos ? rest : rest.substr(0, comma));
      if (comma == std::string_view::npos)
        rest = {};
      else
        rest = rest.substr(comma + 1);
      if (seg.empty())
        continue;
      const size_t t = find(::fn::detail_manifest::DepEntryTarget(seg));
      if (t == i) {
        // Self-dep is a one-node cycle; report it directly.
        if (out_cycle0)
          *out_cycle0 = i;
        if (out_cycle1)
          *out_cycle1 = i;
        return false;
      }
      if (t == n)
        continue; // external service: no order constraint
      ++scratch_indeg[i];
    }
  }
  size_t qh = 0, qt = 0, placed = 0;
  for (size_t i = 0; i < n; ++i)
    if (scratch_indeg[i] == 0)
      scratch_queue[qt++] = i;
  while (qh < qt) {
    const size_t u = scratch_queue[qh++];
    out_order[placed++] = u;
    for (size_t i = 0; i < n; ++i) {
      if (i == u || scratch_indeg[i] == 0)
        continue;
      const size_t cnt = count_to(i, u);
      if (cnt > 0) {
        scratch_indeg[i] -= cnt;
        if (scratch_indeg[i] == 0)
          scratch_queue[qt++] = i;
      }
    }
  }
  if (placed == n)
    return true;
  // Cycle: first leftover node + one of its leftover deps.
  for (size_t i = 0; i < n; ++i) {
    if (scratch_indeg[i] == 0)
      continue;
    std::string_view rest = nodes[i].deps;
    while (!rest.empty()) {
      size_t comma = rest.find(',');
      std::string_view seg =
          ::fn::detail_manifest::Trim(comma == std::string_view::npos
                                          ? rest
                                          : rest.substr(0, comma));
      if (comma == std::string_view::npos)
        rest = {};
      else
        rest = rest.substr(comma + 1);
      if (seg.empty())
        continue;
      const size_t t = find(::fn::detail_manifest::DepEntryTarget(seg));
      if (t != n && scratch_indeg[t] > 0) {
        if (out_cycle0)
          *out_cycle0 = i;
        if (out_cycle1)
          *out_cycle1 = t;
        return false;
      }
    }
    if (out_cycle0)
      *out_cycle0 = i;
    if (out_cycle1)
      *out_cycle1 = i;
    return false;
  }
  return false;
}

// --- `f3n ps` JSON (SAM-178, plan_v3 K-16/K-19, задел) ---
//
// Schema: {"plugins":[{"name":..,"state":..,"loaded":..,"faulted":..,
// "fault_code":..,"widgets":..,"hooks":..,"quota_used":..,"quota_limit":..}]}.
// Always NUL-terminated. A row is written only when it fits whole (with the
// separating comma when needed); rows that do not fit are dropped, never
// torn, so a truncated buffer is still valid JSON. The return is always the
// needed length (snprintf semantics): out == nullptr || cap == 0 counts
// without writing, and dropped rows still count.
struct PsRow {
  const char *name = "";
  const char *state = "";
  bool loaded = false;
  bool faulted = false;
  uint32_t fault_code = 0;
  size_t widgets = 0;
  size_t hooks = 0;
  size_t quota_used = 0;
  size_t quota_limit = 0;
  // SAM-204: сырой текст DotaPluginOrderLinks (порядок звеньев виден в ps
  // без выполнения кода плагина; пусто — звеньев нет).
  const char *order_links = "";
};

// Writer core shared by the measuring and the writing pass: with out ==
// nullptr it only counts into pos.
struct PsJsonWriter {
  char *out = nullptr;
  size_t cap = 0;
  size_t pos = 0;

  void emit(const char *s, size_t len) noexcept {
    if (out && cap > 0 && pos < cap) {
      const size_t room = cap - pos - 1; // keep one byte for NUL
      const size_t w = len < room ? len : room;
      for (size_t i = 0; i < w; ++i)
        out[pos + i] = s[i];
    }
    pos += len; // pos always counts the needed length
  }
  void emit_c(char c) noexcept { emit(&c, 1); }
  void emit_lit(const char *s) noexcept {
    for (const char *p = s; *p; ++p)
      emit_c(*p);
  }
  void emit_u64(uint64_t v) noexcept {
    char buf[20]{};
    size_t len = 0;
    if (v == 0) {
      buf[0] = '0';
      len = 1;
    } else {
      char rev[20]{};
      while (v > 0 && len < sizeof(rev)) {
        rev[len++] = static_cast<char>('0' + (v % 10));
        v /= 10;
      }
      for (size_t i = 0; i < len; ++i)
        buf[i] = rev[len - 1 - i];
    }
    emit(buf, len);
  }
  void emit_str(const char *s) noexcept {
    emit_c('"');
    if (s) {
      for (const char *p = s; *p; ++p) {
        const char c = *p;
        if (c == '"' || c == '\\') {
          emit_c('\\');
          emit_c(c);
        } else if (static_cast<unsigned char>(c) < 0x20) {
          char esc[6]{'\\', 'u', '0', '0', '0', '0'};
          const char *hex = "0123456789abcdef";
          esc[4] = hex[(static_cast<unsigned char>(c) >> 4) & 0xF];
          esc[5] = hex[static_cast<unsigned char>(c) & 0xF];
          emit(esc, 6);
        } else {
          emit_c(c);
        }
      }
    }
    emit_c('"');
  }
  void row(const PsRow &r) noexcept {
    emit_lit("{\"name\":");
    emit_str(r.name);
    emit_lit(",\"state\":");
    emit_str(r.state);
    emit_lit(",\"loaded\":");
    emit(r.loaded ? "true" : "false", r.loaded ? 4 : 5);
    emit_lit(",\"faulted\":");
    emit(r.faulted ? "true" : "false", r.faulted ? 4 : 5);
    emit_lit(",\"fault_code\":");
    emit_u64(r.fault_code);
    emit_lit(",\"widgets\":");
    emit_u64(static_cast<uint64_t>(r.widgets));
    emit_lit(",\"hooks\":");
    emit_u64(static_cast<uint64_t>(r.hooks));
    emit_lit(",\"quota_used\":");
    emit_u64(static_cast<uint64_t>(r.quota_used));
    emit_lit(",\"quota_limit\":");
    emit_u64(static_cast<uint64_t>(r.quota_limit));
    emit_lit(",\"order_links\":");
    emit_str(r.order_links);
    emit_c('}');
  }
};

inline size_t WritePluginPsJson(const PsRow *rows, size_t n, char *out,
                                size_t cap) noexcept {
  if (n != 0 && !rows) {
    // Fail closed instead of dereferencing: no rows, no output.
    if (out && cap > 0)
      out[0] = '\0';
    return 0;
  }
  PsJsonWriter w{out, cap, 0};
  w.emit_lit("{\"plugins\":[");
  bool any_written = false;
  size_t dropped = 0;
  for (size_t i = 0; i < n; ++i) {
    // Measure first (no buffer touched), then commit the row only whole.
    // The separator belongs to position i > 0 in the FULL output, not to
    // the written prefix: a dropped row 0 followed by a kept row 1 still
    // needs no comma in the buffer, but the returned length must count the
    // full output (snprintf semantics), which HAS that comma.
    PsJsonWriter m{nullptr, 0, 0};
    if (i > 0)
      m.emit_c(',');
    m.row(rows[i]);
    const size_t need = m.pos;
    // The first written row carries no comma even when i > 0 (nothing
    // precedes it in the buffer): do not reserve it, but count it as
    // dropped - it exists in the full output.
    const size_t reserve = need - ((i > 0 && !any_written) ? 1 : 0);
    // Reserve the 2-byte tail plus NUL whenever a real buffer is present,
    // so the closing "]}" always fits after an accepted row.
    const bool fits = !out || cap == 0 || w.pos + reserve + 3 <= cap;
    if (fits) {
      if (any_written) {
        w.emit_c(',');
      } else if (i > 0) {
        dropped += 1;
      }
      w.row(rows[i]);
      any_written = true;
    } else {
      // Dropped rows count toward the needed length but must not move the
      // write cursor: w.pos drives the tail emit, so advancing it here
      // would skip the closing "]}" and leave truncated JSON unterminated.
      dropped += need;
    }
  }
  w.emit_lit("]}");
  if (out && cap > 0)
    out[w.pos < cap ? w.pos : cap - 1] = '\0';
  return w.pos + dropped;
}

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

// SAM-178: process-wide core journal (K-16) and boot log (K-01). Defined in
// kernel_process.cpp; header-only tests use local CoreJournal/BootLog.
CoreJournal &HostJournal() noexcept;
BootLog &HostBootLog() noexcept;

// --- Host hot update (SAM-231, plan_v3 K-17/V-08) ---
//
// The old image stays live while the new one stages next to it, the same
// K-10 transaction the plugins already ride (SAM-196): Prepare snapshots the
// kernel tables, Compat gates the staged image (format version, game hooks),
// Transfer moves the snapshot in, Switch promotes the staged image. Any fault
// before Switch rolls back: the live image object is never mutated before
// Switch, so it keeps serving, and the flight is journaled as
// CoreEvent::Reload with a HostUpdateStep code (host-wide: plugin_hash 0).
// Step values intentionally match dota::reload::ReloadStep order so the
// journal reads uniformly; both enums are append-only.
//
// Per-plugin payload bytes are NOT here: they already move through the
// versioned K-10 path (Reload_StashState + dota::reload::StashStateVersioned
// with fn::Migrator hops). This block moves the kernel side: plugin records,
// kernel-object counters, host mode and tick. HostUpdateTxn is the in-image
// staging primitive (mock host + future host loop); byte serialization, the
// X-table reconnect and the full handle-table move are production work
// deferred past the mock-host QA. Freeze/Trial have no HostUpdateTxn call by
// design: the host loop emits them around this primitive when it lands.
static constexpr uint32_t kHostStateFormat = 1;

// One row of the kernel plugin table (K-02/K-06): who the module is, what it
// was doing, which modes it runs in. Trivially copyable, no pointers.
struct HostPluginRecord {
  uint64_t module_id = 0;
  PluginState state = PluginState::Loading;
  uint32_t modes = 0;

  constexpr bool operator==(const HostPluginRecord &) const noexcept = default;
};

// The kernel state that crosses a host update (K-17): records, handle-table
// counters (CreatedTotal/ClosedTotal stay comparable across images), host
// mode and tick. Fixed cap, no allocation; a full table fails AddRecord
// closed instead of growing (shortcut: 64 rows, raise only with a loader
// cap to match).
struct HostImageState {
  static constexpr size_t kCap = 64;

  uint32_t format_version = kHostStateFormat;
  uint32_t host_mode = 0;
  uint32_t tick = 0;
  uint32_t plugin_count = 0;
  uint64_t kernel_created = 0;
  uint64_t kernel_closed = 0;
  HostPluginRecord plugins[kCap]{};

  constexpr bool operator==(const HostImageState &) const noexcept = default;

  bool AddRecord(uint64_t module_id, PluginState state,
                 uint32_t modes) noexcept {
    if (plugin_count >= kCap)
      return false;
    for (uint32_t i = 0; i < plugin_count && i < kCap; ++i)
      if (plugins[i].module_id == module_id)
        return false; // module_id is the row key: no duplicates
    plugins[plugin_count] = HostPluginRecord{module_id, state, modes};
    ++plugin_count;
    return true;
  }

  const HostPluginRecord *FindRecord(uint64_t module_id) const noexcept {
    // Clamped: a state arriving from another image may carry any count.
    for (uint32_t i = 0; i < plugin_count && i < kCap; ++i)
      if (plugins[i].module_id == module_id)
        return &plugins[i];
    return nullptr;
  }
};

// Steps of one host-update flight, journaled as CoreEvent::Reload.
enum class HostUpdateStep : uint8_t {
  Prepare = 0, // live tables snapshotted; old image keeps serving
  Compat = 1,  // staged image probed: format version, game hooks
  Freeze = 2,  // plugins suspended on a tick boundary (host loop)
  Transfer = 3, // snapshot moved into the staged image
  Switch = 4,  // staged image promoted; old unloads when frames drain
  Rollback = 5, // pre-commit fault: old image untouched, keeps working
  Trial = 6,   // first post-switch tick ran order-muted (host loop)
};

inline const char *HostUpdateStepName(HostUpdateStep s) noexcept {
  switch (s) {
  case HostUpdateStep::Prepare:
    return "prepare";
  case HostUpdateStep::Compat:
    return "compat";
  case HostUpdateStep::Freeze:
    return "freeze";
  case HostUpdateStep::Transfer:
    return "transfer";
  case HostUpdateStep::Switch:
    return "switch";
  case HostUpdateStep::Rollback:
    return "rollback";
  case HostUpdateStep::Trial:
    return "trial";
  }
  return "?";
}

enum class HostUpdateFault : uint8_t {
  None = 0,
  BadFormat = 1,     // staged image speaks another state format: reject
  HooksChanged = 2,  // staged image changed game hooks: restart the game
  TransferFailed = 3, // out-of-order or gated transfer: rolled back
};

// Short fix-oriented text (same role as LoadErrorText for E1xxx).
inline const char *HostUpdateFaultText(HostUpdateFault f) noexcept {
  switch (f) {
  case HostUpdateFault::None:
    return "ok";
  case HostUpdateFault::BadFormat:
    return "staged host image has an incompatible state format: rebuild it "
           "from the same tree";
  case HostUpdateFault::HooksChanged:
    return "staged host image changed game hooks: restart the game instead "
           "of hot-updating";
  case HostUpdateFault::TransferFailed:
    return "host update transfer failed before commit: the old image keeps "
           "serving";
  }
  return "unknown host update fault";
}

// How one record crosses the update. Stable states resume verbatim on the
// new image; Loading/Reloading re-run entry there; Unloading/Gone rows are
// dropped by Transfer (nothing to resume).
inline PluginState HostUpdateCarryState(PluginState s) noexcept {
  switch (s) {
  case PluginState::Ready:
  case PluginState::Running:
  case PluginState::Suspended:
  case PluginState::Faulted:
  case PluginState::Disabled:
    return s;
  case PluginState::Loading:
  case PluginState::Reloading:
    return PluginState::Loading;
  case PluginState::Unloading:
  case PluginState::Gone:
    return PluginState::Gone;
  }
  return PluginState::Gone;
}

// One host-update flight. The live image is const until Switch: every fault
// before it leaves the old image serving, journaled as Reload/Rollback.
// Locking (CoreJournal), so deliberately NOT noexcept, like CoreJournal.
class HostUpdateTxn {
public:
  bool Prepared() const noexcept { return prepared_; }

  // Snapshots the live tables; the old image keeps serving untouched.
  // Re-Prepare abandons the previous flight loudly (Rollback) and restarts.
  HostUpdateFault Prepare(const HostImageState &live, CoreJournal &journal,
                          uint32_t tick) {
    if (prepared_)
      Abort(journal, tick);
    if (live.format_version != kHostStateFormat)
      return HostUpdateFault::BadFormat; // stale image: no flight, silent
    if (live.plugin_count > HostImageState::kCap)
      return HostUpdateFault::BadFormat; // corrupt table: no flight, no OOB
    snapshot_ = live;
    snapshot_.tick = tick; // prepare-time provenance; Transfer stamps its own
    compat_ok_ = false;
    transferred_ = false;
    prepared_ = true;
    journal.Record(tick, CoreEvent::Reload, 0,
                   static_cast<uint32_t>(HostUpdateStep::Prepare));
    return HostUpdateFault::None;
  }

  // Gates the staged image. BadFormat: version/pin mismatch, reject (V-13).
  // HooksChanged: game hooks moved, hot swap is unsafe (K-17) — the host
  // reports it and asks for a game restart instead of swapping. Either fault
  // closes the flight: exactly one Rollback, no resurrection by retry.
  HostUpdateFault CheckCompat(uint32_t staged_format_version,
                              bool staged_hooks_changed, CoreJournal &journal,
                              uint32_t tick) {
    if (!prepared_)
      return HostUpdateFault::TransferFailed; // no flight: silent, no journal
    journal.Record(tick, CoreEvent::Reload, 0,
                   static_cast<uint32_t>(HostUpdateStep::Compat));
    if (staged_format_version != kHostStateFormat) {
      journal.Record(tick, CoreEvent::Reload, 0,
                     static_cast<uint32_t>(HostUpdateStep::Rollback));
      ResetFlight();
      return HostUpdateFault::BadFormat;
    }
    if (staged_hooks_changed) {
      journal.Record(tick, CoreEvent::Reload, 0,
                     static_cast<uint32_t>(HostUpdateStep::Rollback));
      ResetFlight();
      return HostUpdateFault::HooksChanged;
    }
    compat_ok_ = true;
    return HostUpdateFault::None;
  }

  // Moves the snapshot into the staged image: records carried per
  // HostUpdateCarryState (Gone rows dropped), counters/mode moved, tick
  // stamped at transfer. A stale snapshot version fails instead of silently
  // upgrading without migration; any fault closes the flight with one
  // Rollback.
  HostUpdateFault Transfer(HostImageState &staged, CoreJournal &journal,
                           uint32_t tick) {
    if (!prepared_ || !compat_ok_) {
      if (prepared_) {
        journal.Record(tick, CoreEvent::Reload, 0,
                       static_cast<uint32_t>(HostUpdateStep::Rollback));
        ResetFlight();
      }
      return HostUpdateFault::TransferFailed;
    }
    if (snapshot_.format_version != kHostStateFormat ||
        snapshot_.plugin_count > HostImageState::kCap) {
      journal.Record(tick, CoreEvent::Reload, 0,
                     static_cast<uint32_t>(HostUpdateStep::Rollback));
      ResetFlight();
      return HostUpdateFault::TransferFailed;
    }
    HostImageState next{};
    next.format_version = kHostStateFormat; // gated above: no silent upgrade
    next.host_mode = snapshot_.host_mode;
    next.tick = tick;
    next.kernel_created = snapshot_.kernel_created;
    next.kernel_closed = snapshot_.kernel_closed;
    for (uint32_t i = 0; i < snapshot_.plugin_count && i < HostImageState::kCap;
         ++i) {
      const PluginState carried =
          HostUpdateCarryState(snapshot_.plugins[i].state);
      if (carried == PluginState::Gone)
        continue; // Unloading/Gone: nothing to resume on the new image
      next.AddRecord(snapshot_.plugins[i].module_id, carried,
                     snapshot_.plugins[i].modes);
    }
    staged_ = next;
    staged = next;
    transferred_ = true;
    journal.Record(tick, CoreEvent::Reload, 0,
                   static_cast<uint32_t>(HostUpdateStep::Transfer));
    return HostUpdateFault::None;
  }

  // Promotes the staged image. True: journaled Switch, flight over. False:
  // the flight is aborted (journaled Rollback), the live image is untouched.
  // The journal goes first: if Record throws, the promotion never happened
  // and the caller can still Abort.
  bool Switch(HostImageState &live, CoreJournal &journal, uint32_t tick) {
    if (!prepared_ || !transferred_) {
      if (prepared_)
        Abort(journal, tick);
      return false;
    }
    journal.Record(tick, CoreEvent::Reload, 0,
                   static_cast<uint32_t>(HostUpdateStep::Switch));
    live = staged_;
    ResetFlight();
    return true;
  }

  // Ends the flight after a fault: journaled Rollback, live never touched.
  void Abort(CoreJournal &journal, uint32_t tick) {
    journal.Record(tick, CoreEvent::Reload, 0,
                   static_cast<uint32_t>(HostUpdateStep::Rollback));
    ResetFlight();
  }

  HostUpdateTxn(const HostUpdateTxn &) = delete;
  HostUpdateTxn &operator=(const HostUpdateTxn &) = delete;
  HostUpdateTxn() = default;

private:
  void ResetFlight() noexcept {
    prepared_ = false;
    compat_ok_ = false;
    transferred_ = false;
    snapshot_ = HostImageState{};
    staged_ = HostImageState{};
  }

  HostImageState snapshot_{};
  HostImageState staged_{};
  bool prepared_ = false;
  bool compat_ok_ = false;
  bool transferred_ = false;
};

} // namespace host
