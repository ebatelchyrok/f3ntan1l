/**
 * fenv-schema worker — live flattened-serializer (netprops) collector
 *
 * Reads the `FlattenedSerializersVersion001` singleton of `networksystem.dll`
 * and turns its serializer graph into `fenv::NetpropIR` rows. The contract is
 * `docs/ida_contracts/netprops_full.md`:
 *
 *   - acquisition is `CreateInterface("FlattenedSerializersVersion001")` from
 *     `networksystem.dll`; no code RVA is used (§12.1);
 *   - the serializer set is the 32-page table at `fs+0x38`, page stride 0x90,
 *     `u16` count at page+0, 16-byte records at page+8 with the serializer at
 *     entry+8 (§12.2);
 *   - each page is read under its own `SRWLOCK` at page+0x78 in shared mode,
 *     matching the engine's own readers (§12.6);
 *   - permutations are separate objects chained through `ser+0x20`; the walk
 *     de-duplicates by pointer and guards against cycles (§12.6);
 *   - fields are 46-byte records (`netprops_abi::FieldRecord`) and their
 *     metadata comes from the per-field serializer object (§5, §6).
 *
 * Everything is read-only: no hooks, no patches, no writes into game memory.
 *
 * Encoder state is **not** read: the encoder object at `fieldSerializer+0x38`
 * is probed for presence only. Its vtable name/range call shapes are INFERRED
 * in the contract, and a mis-shaped virtual call can write through a hidden
 * sret pointer — the first live dump showed the call resolving 0 of 470,843
 * encoder pointers, so the worker reports `encoder_unavailable` /
 * `bitcount_unavailable` per field instead of calling into an unproven slot.
 *
 * Capture timing: the set is populated during signon and cleared on
 * disconnect. The worker therefore snapshots whatever is registered at the
 * moment it runs (a quiescent read with no state mutation); an empty dump on
 * a too-early or too-late run is reported through the skip counters.
 */
#pragma once
#ifndef FENV_WORKER_NETPROPS_COLLECTOR_HPP
#define FENV_WORKER_NETPROPS_COLLECTOR_HPP

#include <cstdint>
#include <vector>

#include "fenv/ir.hpp"

namespace fenv::worker {

// Rejections and truncations seen while walking the graph. They are logged and
// exposed to the self-test; none of them aborts the dump.
struct NetpropsStats {
  int pages = 0;                // pages with a non-empty entry array
  int page_errors = 0;          // page header unreadable / lock faulted
  int page_entries = 0;         // serializer slots read from the pages
  int duplicate_entries = 0;    // same pointer registered on another page
  int serializers = 0;          // unique serializer objects visited
  int permutations = 0;         // chain nodes beyond their set member
  int cycles = 0;               // chain revisited an already-visited node
  int invalid_serializers = 0;  // failed the name/count/array checks
  int truncated_chains = 0;     // chain exceeded the depth guard
  int fields = 0;               // field records accepted
  int invalid_fields = 0;       // field record rejected
  int unreadable_strings = 0;   // name/type/user-group string rejected
  int user_group_missing = 0;   // send-node name could not be resolved
  int encoder_unavailable = 0;  // no readable encoder name
  int bitcount_unavailable = 0; // range probe failed or looked implausible
  int callback_truncated = 0;   // more than the first callback was present
  int rows = 0;                 // NetpropIR rows emitted
};

class NetpropsCollector {
public:
  static constexpr const char *kModuleName = "networksystem.dll";
  static constexpr const char *kInterfaceName =
      "FlattenedSerializersVersion001";

  // `singleton` is the pointer returned by `CreateInterface`. The self-test
  // passes a synthetic object; the live worker uses `ResolveSingleton`.
  explicit NetpropsCollector(void *singleton);

  bool Ready() const { return singleton_ != nullptr; }

  // Resolves the singleton through `networksystem.dll!CreateInterface`.
  // Returns nullptr when the module, the export, the interface or the return
  // code is missing. Never falls back to a hard-coded address.
  static void *ResolveSingleton();

  // Appends one row per field of every serializer permutation. Returns true
  // when at least one row was produced. `stats()` is reset on entry.
  bool Collect(std::vector<fenv::NetpropIR> &rows);

  const NetpropsStats &stats() const { return stats_; }

private:
  void SnapshotSerializers(std::vector<std::uintptr_t> &out);
  void WalkSerializer(std::uintptr_t serializer,
                      std::vector<fenv::NetpropIR> &rows);

  void *singleton_ = nullptr;
  NetpropsStats stats_;
};

} // namespace fenv::worker

#endif // FENV_WORKER_NETPROPS_COLLECTOR_HPP
