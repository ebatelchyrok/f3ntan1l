#pragma once

// Host-side engine interface resolver (Source 2 `CreateInterface`).
//
// Every engine module exports `CreateInterface(name, error_out)` (see
// docs/ida_findings.md). This module resolves the P0 interface set lazily:
// the only production trigger is SchemaBridge::BeginTick, never DllMain, so a
// missing module, a missing export or a faulting factory can never break DLL
// attach. Results are cached per interface id; failures are retried with a
// coarse tick backoff.
//
// Contract rules (docs/ida_findings.md, "Rules derived"):
//   * interface names and module names are the only hardcoded facts here;
//     no RVAs, no vtable indices;
//   * the returned pointer is validated (module range + optional vtable shape
//     probe) before it is published, but NO vtable method is called here:
//     callers must verify the per-build layout before using the pointer;
//   * no exceptions, no RTTI, no CoreApiTable entries: pure host internals.
//
// Win32 types are deliberately absent from this header: modules are opaque
// `void *` handles, so the resolver stays unit-testable without a game.

#include "dota/generated/domain_ids.gen.hpp"

#include <cstddef>
#include <cstdint>

namespace host::engine {

// One state value per interface id. `ResolvedFallbackVersion` means a lower
// rung of the version ladder answered: the pointer is usable only after the
// caller confirms that version's layout, which is why it is not folded into
// `Resolved`.
enum class Status : uint8_t {
  NeverAttempted = 0,
  Resolved = 1,
  ResolvedFallbackVersion = 2,
  UnknownInterface = 3,
  ModuleMissing = 4,
  ExportMissing = 5,
  NotFound = 6,
  CreateFaulted = 7,
  BadPointer = 8,
  ShapeMismatch = 9,
};

const char *StatusName(Status status) noexcept;
bool IsResolved(Status status) noexcept;

struct InterfaceEntry {
  Status status = Status::NeverAttempted;
  void *ptr = nullptr;
  // Static-storage strings from the spec table (or the test ladder); never
  // owned by the entry.
  const char *module = nullptr;
  const char *version = nullptr;
  uint32_t attempts = 0;
};

// Test seam only. Production leaves every field null and the resolver uses
// the Win32 provider (GetModuleHandleA / GetProcAddress / GetModuleHandleExW
// range check / VirtualQuery). Tests install fakes to exercise module lookup,
// the version ladder, bad pointers and vtable shape without a game process.
struct BridgeHost {
  void *(*get_module)(const char *module_name) noexcept = nullptr;
  void *(*get_export)(void *module, const char *proc_name) noexcept = nullptr;
  // True when [ptr, ptr + size) lies inside the image of `module`.
  bool (*module_contains)(void *module, const void *ptr,
                          size_t size) noexcept = nullptr;
  bool (*is_executable)(const void *ptr, size_t size) noexcept = nullptr;
};

// Single process-wide resolver. All state lives in engine_bridge.cpp, so the
// class is an empty facade: no header-owned storage, no ABI surface.
class EngineInterfaces final {
public:
  static EngineInterfaces &Get() noexcept;

  // Resolves one id now (ignores the retry backoff). Already-resolved ids
  // return their cached status without touching the engine.  Never call from
  // DllMain.
  Status Resolve(dota::InterfaceId id) noexcept;

  // Resolves every P0 spec that is not resolved yet. Retries ModuleMissing /
  // ExportMissing / NotFound / ShapeMismatch at most once per backoff window.
  // Called from SchemaBridge::BeginTick only.
  void ResolveAllPending(uint32_t tick_count) noexcept;

  Status GetStatus(dota::InterfaceId id) noexcept;
  // Copies the cached entry. False when the id is not part of the P0 table.
  bool TryGet(dota::InterfaceId id, InterfaceEntry &out) noexcept;

  // --- P0 spec table (read-only, no allocation) ---
  static size_t SpecCount() noexcept;
  static dota::InterfaceId SpecId(size_t index) noexcept;
  static const char *SpecModule(size_t index) noexcept;
  static size_t SpecVersionCount(size_t index) noexcept;
  static const char *SpecVersion(size_t index, size_t version_index) noexcept;
  // -1 when the id has no spec.
  static int SpecIndexOf(dota::InterfaceId id) noexcept;

  // --- Test seams ---
  // Null restores the Win32 provider. Does not clear resolved entries.
  void SetBridgeHostForTests(const BridgeHost *bridge_host) noexcept;
  // Replaces the version ladder of one spec so the fallback path is testable
  // without inventing unverified engine strings. `versions` must outlive the
  // resolution; null/count 0 restores the compiled-in ladder.
  bool SetLadderForTests(dota::InterfaceId id, const char *const *versions,
                         size_t count) noexcept;
  // Clears every cached status, the module cache, and all test seams.
  void ResetForTests() noexcept;

private:
  EngineInterfaces() = default;
};

} // namespace host::engine
