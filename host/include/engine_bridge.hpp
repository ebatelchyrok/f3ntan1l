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
#include "dota/types.hpp"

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

  // --- Hash-gated lookup (plugin-facing ABI) ---
  // The hash is FNV-1a of the interface version string (e.g. dota::Hash(
  // "VEngineCvar007")), exactly what a plugin or the generator produces.
  // ResolveByHash() has the same retry/backoff semantics as Resolve().
  // Unknown hashes report Status::UnknownInterface and never touch the engine.
  Status ResolveByHash(uint32_t interface_hash) noexcept;
  Status GetStatusByHash(uint32_t interface_hash) noexcept;
  bool TryGetByHash(uint32_t interface_hash, InterfaceEntry &out) noexcept;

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

// ---------------------------------------------------------------------------
// Host ABI glue declarations.
//
// Defined in schema_bridge_abi_core.cpp and bound into CoreApiTable by the
// X-macro expansion in schema_bridge_events.cpp, which includes this header.
// They are declared here only because that translation unit needs the
// prototypes; no resolver state is exposed. Slots and module facts stay inside
// the host implementation.
// ---------------------------------------------------------------------------
namespace host_impl {

int32_t Schema_ResolveOffsetByHash(dota::Hash32 mod_hash,
                                   dota::Hash32 class_hash,
                                   dota::Hash32 field_hash);
bool Schema_GetStatic(dota::Hash32 mod_hash, dota::Hash32 class_hash,
                      dota::Hash32 field_hash, void *out_bytes, size_t size);
void *Interface_Acquire(dota::Hash32 interface_hash);
uint32_t Interface_GetStatus(dota::Hash32 interface_hash);
bool Interface_CallByHash(dota::Hash32 interface_hash,
                          dota::Hash32 method_hash, const void *args_blob,
                          size_t args_size, void *out_ret, size_t ret_size);
void *Global_Get(dota::Hash32 global_hash);
void *Resource_Acquire(dota::Hash32 resource_hash);
int32_t Particle_CreateByHash(dota::Hash32 path_hash,
                              dota::Enum::ParticleAttachment attach,
                              dota::Handle ent);

} // namespace host_impl
