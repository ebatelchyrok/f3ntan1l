/**
 * fenv-schema worker — gameplay probes (read-only observation)
 *
 * Each probe emits exactly one `fenv::ProbeIR` row, including when it could not
 * run. The rule from `docs/ida_contracts/orders_projectiles_plan.md` is applied
 * literally: **no live emission, no hooks, no writes**, and a slice whose
 * layout byte is UNVERIFIED reports `Blocked` instead of reading at a guessed
 * offset.
 *
 * Status of each slice in this build:
 *
 *   order_queue        layout (+0x9A0 count / +0x9A8 entries / stride 64) is
 *                      pinned by three signatures and verified at runtime; the
 *                      owner (`a1`) has no verified resolver, so the queue is
 *                      not read live -> Blocked. `ReadOrderQueue` is the ready
 *                      reader for the E1/E2 resolver.
 *   projectile_store   `sub_181BED250` anchor is resolved and pins the linear
 *                      store offset (+0x2038); the linear entry layout is
 *                      decoded up to the identity/origin/velocity fields and
 *                      `ReadProjectileStore` is the ready reader. The manager
 *                      root has no verified resolver and the scalar/ability
 *                      field semantics plus the tracking element layout stay
 *                      UNRESOLVED -> Blocked, no store fields are read.
 *   nav_mesh_instance  both server-side `CNavMesh` anchors resolve; the
 *                      `CNavMesh*` instance is UNRESOLVED -> Blocked.
 *   team_state         entity walk + schema base-walk read `C_Team` score/name
 *                      and count the results (values are volatile and are not
 *                      serialized, so the IR stays deterministic).
 *   world_tree_state   `m_bWorldTreeState` is sampled twice and diffed; only
 *                      the sampled word count reaches the IR.
 */
#pragma once
#ifndef FENV_WORKER_GAME_PROBES_HPP
#define FENV_WORKER_GAME_PROBES_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "fenv/ir.hpp"
#include "module_list.hpp"
#include "schema_walker.hpp"

namespace fenv::worker {

// --- order queue ----------------------------------------------------------

struct OrderQueueView {
  std::int32_t count = 0;
  bool entries_readable = false;
};

// Reads the client order queue from an already-resolved owner pointer. Count
// only: the 64-byte entry layout is UNVERIFIED, so entries are proven readable
// (bounded by count) but never interpreted.
bool ReadOrderQueue(std::uintptr_t owner, OrderQueueView &out,
                    const char *&reason);

// --- projectile store -----------------------------------------------------

// Fields verified for one linear-projectile element (0xB0 bytes) by the
// spawn/destroy decompile. The ABI event also needs max_dist/max_speed/
// fow_radius/ability whose element offsets are not yet mapped, so callers must
// not publish a complete LinearProjectileEventAbi from this view alone.
struct LinearProjectileView {
  std::uint32_t handle_id = 0;
  float origin[3] = {};
  float velocity[3] = {};
  std::uint32_t source_handle = 0;
};

struct ProjectileStoreView {
  std::uint32_t linear_occupied = 0; // non-NULL slot pointers
  std::uint32_t linear_decoded = 0;  // elements that passed plausibility
  std::uint32_t tracking_occupied = 0; // non-NULL slot pointers (not derefed)
  std::uint32_t unreadable_slots = 0; // invalid pointer or read fault
};

// Decodes one 0xB0 linear-projectile element buffer. Rejects a zero handle and
// non-finite origin/velocity floats; never interprets the unresolved scalar
// group (+0x7C..+0x8C).
bool DecodeLinearProjectileElement(const std::uint8_t *bytes,
                                   LinearProjectileView &out,
                                   const char *&reason);

// Reads the two store arrays of an already-resolved, identity-validated
// `C_DOTA_ProjectileManager`. Every pointer dereference is SEH-guarded; NULL
// slots are holes (scan continues across all 1024), out-of-range pointers and
// read faults are counted instead of guessed. Tracking entries are counted
// only. Returns false only when the manager or a store array itself is
// unreadable/invalid.
bool ReadProjectileStore(std::uintptr_t manager, ProjectileStoreView &out,
                         const char *&reason);

// --- schema base walk -----------------------------------------------------

struct InstanceFieldRef {
  bool ok = false;
  std::uint32_t offset = 0; // offset from the instance base
  std::uint32_t size = 0;   // schema type width, 0 when the schema omitted it
  std::string owner;        // class that actually declares the field
};

// Resolves a field declared anywhere along the class's primary base chain,
// summing the base offsets. Fails closed when a base class is missing from the
// walk (a partial chain would produce a wrong offset).
InstanceFieldRef ResolveInstanceField(const SchemaWalker &walker,
                                      const std::string &module,
                                      const std::string &class_name,
                                      const char *field_name);

// --- world tree -----------------------------------------------------------

inline constexpr std::size_t kWorldTreeStateBytes = 2048; // 256 * uint64

// Independently verified client layout (fresh IDA pass, client.dll
// 19875331ec99): `C_DOTA_DataNonSpectator::m_bWorldTreeState` is a 2048-byte
// bitmap at instance offset 1624. The probe resolves the field through the
// schema base walk and then *validates* it against this anchor; a different
// offset means this build moved the field (or the chain is wrong), so the slice
// is blocked instead of reading a plausible-but-wrong bitmap. Nothing is
// hardcoded: the value read still comes from the schema.
inline constexpr std::uint32_t kWorldTreeExpectedOffset = 1624;
inline constexpr std::uint32_t kWorldTreeExpectedBytes = 2048;

struct WorldTreeDiff {
  bool valid = false;
  std::uint32_t changed_words = 0;
  std::uint32_t set_bits = 0; // popcount(before XOR after)
};

WorldTreeDiff DiffWorldTreeState(const std::uint8_t *before,
                                 const std::uint8_t *after, std::size_t bytes);

// --- orchestration --------------------------------------------------------

struct GameProbeContext {
  const std::vector<LoadedModule> *modules = nullptr;
  const SchemaWalker *walker = nullptr;
  std::uint32_t world_tree_settle_ms = 200;
};

struct GameProbeOutput {
  std::vector<fenv::ProbeIR> probes;
  // Log-only counters (never serialized).
  int order_anchors = 0;
  int team_entities = 0;
  int world_tree_words = 0;
  int world_tree_changed_words = -1;
};

void RunGameProbes(const GameProbeContext &context, GameProbeOutput &out);

// Individual probes, exposed for the synthetic self-test.
fenv::ProbeIR ProbeOrderQueue(const std::vector<LoadedModule> &modules);
fenv::ProbeIR ProbeProjectileStore(const std::vector<LoadedModule> &modules);
fenv::ProbeIR ProbeNavMesh(const std::vector<LoadedModule> &modules);
fenv::ProbeIR ProbeTeamState(const GameProbeContext &context,
                             GameProbeOutput &out);
fenv::ProbeIR ProbeWorldTreeState(const GameProbeContext &context,
                                  GameProbeOutput &out);
fenv::ProbeIR ProbeWireDescriptors(std::uint32_t blobs,
                                   std::uint32_t modules_scanned,
                                   std::uint32_t rejected);

} // namespace fenv::worker

#endif // FENV_WORKER_GAME_PROBES_HPP
