/**
 * fenv-schema worker — ConVar enumerator (read-only)
 *
 * The live `convars` collection is populated through the documented `ICvar`
 * lookup path only (interfaces_full.md §3):
 *
 *   1. resolve `VEngineCvar007` from `tier0.dll` through the module's own
 *      `CreateInterface` export (interfaces.md §2, same acquisition the
 *      globals collector uses; never an RVA);
 *   2. validate the returned pointer against the loaded-module snapshot and
 *      read its vtable pointer through SEH;
 *   3. call the three CALLABLE enumeration slots by *index* through the vtable
 *      (interfaces_full.md §3.1: slots 18 `GetFirstConVar`, 19
 *      `GetNextConVar`, 44 handle -> `ConCommandBase*`), every call under
 *      SEH, and read the 56-byte record's name (`+0x00`), help (`+0x08`)
 *      and flags (`+0x10`) through SEH (contract §3.2, `cvarlist` handler;
 *      record layout from §3.2 `sub_1800761D0`). Records are usually
 *      heap-allocated: a 56-byte SEH readability probe plus strict name
 *      validation admits them, image containment is not required.
 *   4. iterate 16-bit handles from `GetFirstConVar` until the `0xFFFF`
 *      terminator, chained with `GetNextConVar` (contract §3.2).
 *
 * The ConVar *value* read/write path is STATUS-ONLY: no vtable slot takes a
 * (name, value) pair, so `default_value` and `type` stay empty and the row only
 * carries the name + flags the record yields (§3.3 verdict). `module` is
 * `tier0.dll`. Anything unreadable is a counted skip with a stable token; a
 * fault in any vtable call aborts the collection and keeps whatever rows were
 * already emitted.
 */
#pragma once
#ifndef FENV_WORKER_CONVARS_COLLECTOR_HPP
#define FENV_WORKER_CONVARS_COLLECTOR_HPP

#include <cstdint>
#include <vector>

#include "fenv/ir.hpp"
#include "module_list.hpp"

namespace fenv::worker {

// Documented `ICvar` vtable slots (interfaces_full.md §3.1). Indices, never
// addresses: the worker reads them from the live `VEngineCvar007` instance.
inline constexpr unsigned kCvarSlotGetFirstConVar = 18;
inline constexpr unsigned kCvarSlotGetNextConVar = 19;
inline constexpr unsigned kCvarSlotHandleToRecord = 44;

// 16-bit convar handle space (contract §3.2: `0xFFFF` = end/miss).
inline constexpr unsigned kCvarHandleInvalid = 0xFFFF;
inline constexpr unsigned kCvarHandleMax = 0xFFFE;

// Slot 18/19/44 signatures through the live `ICvar` vtable. `__fastcall` is
// accepted and ignored under the single x64 calling convention; spelling it
// keeps the call sites identical to the other SEH-isolated vtable wrappers.
// Slot 18: `GetFirstConVar(out)` — `*out = 0xFFFF` at the end.
using ConVarGetFirstFn = void(__fastcall *)(void *, std::uint16_t *);
// Slot 19: `GetNextConVar(out, prev)`.
using ConVarGetNextFn = void(__fastcall *)(void *, std::uint16_t *, int);
// Slot 44: handle -> `ConCommandBase*` (56-byte record).
using ConVarHandleToRecordFn = void *(__fastcall *)(void *, std::uint16_t);

// 56-byte `ConCommandBase` record (contract §3.2).
inline constexpr unsigned kCvarRecordSize = 56;
inline constexpr unsigned kCvarRecordNameOffset = 0;
inline constexpr unsigned kCvarRecordHelpOffset = 8;
inline constexpr unsigned kCvarRecordFlagsOffset = 16;

inline constexpr char kCvarModuleName[] = "tier0.dll";
inline constexpr char kCvarInterfaceName[] = "VEngineCvar007";

// Step guard: a corrupt chain must terminate. The engine ships thousands of
// convars; the bound is generous so a healthy dump never touches it.
inline constexpr unsigned kCvarMaxIterations = 1u << 20;

// Injected process boundary. Declared as function pointers so the self-test
// can drive the collector with a synthetic `ICvar`; the live implementation
// is `MakeProcessConVarHost()`.
struct ConVarHost {
  // Resolves the live `VEngineCvar007` singleton. Returns nullptr when the
  // module, the export, the name or the factory result is missing.
  void *(*resolve_singleton)(void *context) = nullptr;
  // Reads one pointer-sized vtable slot through SEH. Returns false on fault
  // or when the slot index is out of bounds.
  bool (*read_vtable_slot)(void *context, void *instance, unsigned slot,
                           void *&out) = nullptr;
  // Calls `GetFirstConVar(out)` — slot 18. `out_handle` receives the 16-bit
  // handle or `kCvarHandleInvalid` at the end.
  bool (*get_first)(void *context, void *slot_fn, void *instance,
                    unsigned &out_handle) = nullptr;
  // Calls `GetNextConVar(out, prev)` — slot 19.
  bool (*get_next)(void *context, void *slot_fn, void *instance,
                   unsigned prev_handle, unsigned &out_handle) = nullptr;
  // Calls handle -> record — slot 44. `out_record` is the 56-byte record.
  bool (*handle_to_record)(void *context, void *slot_fn, void *instance,
                           unsigned handle, void *&out_record) = nullptr;
  void *context = nullptr;
};

ConVarHost MakeProcessConVarHost();

// Log-only counters (never serialized). `rows` is the emitted row count.
struct ConVarStats {
  int singleton_missing = 0;
  int vtable_unreadable = 0;
  int slots_missing = 0;
  int rows = 0;
  int first_failed = 0;
  int next_failed = 0;
  int handle_failed = 0;
  int record_unreadable = 0;
  int name_unreadable = 0;
  int duplicate = 0;
  int iterations_capped = 0;
};

class ConVarCollector {
public:
  // `modules` is borrowed and must outlive the collector. `host` supplies
  // the process boundary (live or synthetic).
  explicit ConVarCollector(const std::vector<LoadedModule> &modules,
                           ConVarHost host);

  // Appends one `fenv::ConVarIR` per enumerated convar to `out`. `type` and
  // `default_value` stay empty: value access is STATUS-ONLY (§3.3). Never
  // throws; every failure is a counted skip.
  void Collect(std::vector<fenv::ConVarIR> &out);

  const ConVarStats &stats() const { return stats_; }

private:
  const LoadedModule *ImageContaining(std::uintptr_t address) const;

  const std::vector<LoadedModule> &modules_;
  ConVarHost host_{};
  ConVarStats stats_{};
};

void LogConVarsBegin(bool host_available);
void LogConVarsDone(const ConVarStats &stats);

} // namespace fenv::worker

#endif // FENV_WORKER_CONVARS_COLLECTOR_HPP
