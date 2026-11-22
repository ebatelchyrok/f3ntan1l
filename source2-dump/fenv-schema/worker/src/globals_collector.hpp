/**
 * fenv-schema worker — engine globals collector (read-only)
 *
 * The dump used to carry zero `globals` rows because no producer filled the
 * collection. This collector fills it without baking a single address:
 *
 *   1. a documented table of `(module, CreateInterface name)` pairs names the
 *      engine interfaces whose factories return global singletons
 *      (`docs/ida_contracts/interfaces.md` §2,
 *      `docs/ida_contracts/interfaces_full.md` §1/§2);
 *   2. the loaded module's own `CreateInterface` export is called with that
 *      name (the same acquisition the schema walker uses for
 *      `SchemaSystem_001`; Source 2 factories take no arguments, return a
 *      pre-allocated singleton and are idempotent — contract §1.1);
 *   3. the returned pointer is validated against the loaded-module snapshot,
 *      its first qword is read through `seh_memory` and matched against the
 *      RTTI vtables already scanned for that image, and the C++ class name,
 *      parent and slot count come from that record (contract §1 step 3).
 *
 * Every failure is a counted skip with a stable token, and no row is invented:
 * module absent, export absent, unregistered name, factory fault, pointer
 * outside every image, unreadable vtable, vtable outside every image, no RTTI
 * record, duplicate identity. The emitted row carries no RVA or pointer — the
 * identity is (module, class) plus the documented interface token.
 */
#pragma once
#ifndef FENV_WORKER_GLOBALS_COLLECTOR_HPP
#define FENV_WORKER_GLOBALS_COLLECTOR_HPP

#include <cstdint>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

#include "fenv/ir.hpp"
#include "ir_builder.hpp" // RttiRecord
#include "module_list.hpp"
#include "schema_walker.hpp"

namespace fenv::worker {

// One documented interface: the module whose `CreateInterface` chain owns the
// name, and the exact token passed to it. Both are identity, never an address.
struct InterfaceSpec {
  const char *module = nullptr;
  const char *name = nullptr;
};

// The committed acquisition table (see the .cpp for per-row citations). It is
// data-only: extending it never requires an RVA or a code change. Returned as a
// span over a constexpr array, so a manual-mapped image never depends on a
// function-local static's guard/destructor to enumerate it.
std::span<const InterfaceSpec> DocumentedInterfaces();

// Outcome of one `CreateInterface` call, kept distinct so the skip counters
// distinguish "the module has no export" from "the name is not registered".
enum class CreateInterfaceStatus : std::uint8_t {
  Resolved = 0,
  ExportAbsent = 1,
  NotRegistered = 2,
  Faulted = 3,
};

// Injected process boundary. Declared as a function pointer so the self-test
// can drive the collector with synthetic modules and a fake factory chain; the
// live implementation is `MakeProcessGlobalsHost()`.
struct GlobalsHost {
  CreateInterfaceStatus (*create_interface)(void *context,
                                            const LoadedModule &module,
                                            const char *name,
                                            void *&out) = nullptr;
  void *context = nullptr;
};

GlobalsHost MakeProcessGlobalsHost();

// Log-only counters (never serialized). `rows` is the number of emitted rows;
// every other field is a fail-closed skip reason except `specs`.
struct GlobalsStats {
  int specs = 0;
  int rows = 0;
  int module_absent = 0;
  int export_absent = 0;
  int not_registered = 0;
  int host_unavailable = 0;
  int faults = 0;
  int instance_invalid = 0; // non-null but below the pointer floor / misaligned
  int instance_outside_image = 0;
  int vtable_unreadable = 0;
  int vtable_outside_image = 0;
  int rtti_unresolved = 0;
  int duplicate = 0;
};

class GlobalsCollector {
public:
  // `modules`, `rtti` and `walker` are borrowed and must outlive the collector
  // (the worker calls `Collect` before any of them is destroyed).
  GlobalsCollector(const std::vector<LoadedModule> &modules,
                   const std::vector<RttiRecord> &rtti,
                   const SchemaWalker *walker, GlobalsHost host,
                   std::span<const InterfaceSpec> specs);

  // Appends one `fenv::GlobalIR` per proven identity to `out`. Call once.
  void Collect(std::vector<fenv::GlobalIR> &out);

  const GlobalsStats &stats() const { return stats_; }

private:
  const LoadedModule *ImageContaining(std::uintptr_t address) const;

  const std::vector<LoadedModule> &modules_;
  const std::vector<RttiRecord> &rtti_;
  const SchemaWalker *walker_ = nullptr;
  GlobalsHost host_{};
  std::vector<InterfaceSpec> specs_;
  // Absolute vtable address -> RTTI class record. Built from the same scan the
  // IR emits, so a collected name is always one the dump also carries.
  std::unordered_map<std::uintptr_t, const RttiClass *> vtables_;
  GlobalsStats stats_{};
};

// True when `specs` has no empty/duplicate (module, name) pair. Exposed so the
// self-test can lock the committed table shape.
bool InterfaceSpecsAreValid(std::span<const InterfaceSpec> specs);

// Worker diagnostics. `LogGlobalsBegin` is called before the collector is
// constructed and `LogGlobalsDone` after it returns (or after a documented
// failure), so a zero-row or aborted collection can never be silent. Both are
// exposed so the self-test can assert the exact line shape through the log
// sink.
void LogGlobalsBegin(int specs, int modules, int rtti, bool host_available);
void LogGlobalsDone(const GlobalsStats &stats);

} // namespace fenv::worker

#endif // FENV_WORKER_GLOBALS_COLLECTOR_HPP
