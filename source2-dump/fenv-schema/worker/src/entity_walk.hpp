/**
 * fenv-schema worker — read-only entity identity walk
 *
 * Contract (docs/ida_contracts/nav_map_full.md §9.2, VERIFIED from the PE):
 *
 *   chunk_table = `*(GES + 0x10)`; chunk = `chunk_table[handle >> 9]`
 *   slot        = `handle & 0x1FF`; identity = `chunk + slot * 0x70`
 *   identity+0x10 holds the full `CHandle`; identity+0x00 the
 * `CEntityInstance*`
 *
 * The walk validates every identity against itself before reading further: the
 * handle must encode its own (chunk, slot), which is exactly the check the
 * engine's own lookup performs. An identity that fails it is counted and
 * skipped, never "repaired". Class names come from the instance's vtable[0]
 * `CEntityClass*` (see `entity_call.hpp`) and are cached per vtable so the walk
 * performs one engine call per distinct entity class, not per entity.
 */
#pragma once
#ifndef FENV_WORKER_ENTITY_WALK_HPP
#define FENV_WORKER_ENTITY_WALK_HPP

#include <cstdint>
#include <string>
#include <vector>

#include "entity_call.hpp"
#include "module_list.hpp"
#include "pattern_scan.hpp"

namespace fenv::worker {

struct EntityMatch {
  std::string class_name;
  std::uint32_t handle = 0;
  std::uint32_t entity_index = 0;
  std::uintptr_t instance = 0;
  std::uintptr_t entity_class = 0;
};

struct EntityWalkStats {
  int chunks_read = 0;
  int chunk_faults = 0;
  int identities_seen = 0;
  int identities_valid = 0;
  int invalid_handle = 0;
  int null_instance = 0;
  int class_resolve_failed = 0;
  int classes_cached = 0;
  int matches = 0;
};

// Resolves the `CGameEntitySystem` singleton from the `dwGameEntitySystem`
// signature (no baked global address). `ges` stays 0 when the scan is not
// unique or the resolved global is not readable.
struct EntitySystemResolution {
  PatternScanResult scan;
  std::uintptr_t ges = 0;
};

EntitySystemResolution
ResolveGameEntitySystem(const std::vector<LoadedModule> &modules,
                        const char *module_name = "client.dll");

class EntityWalk {
public:
  EntityWalk(std::uintptr_t game_entity_system, ModuleRanges ranges);

  bool Ready() const { return ges_ >= 0x10000 && !ranges_.empty(); }

  // Collects identities whose class name equals one of `class_names`, up to
  // `max_matches`. `out` is appended to.
  void Collect(const std::vector<std::string> &class_names,
               std::size_t max_matches, std::vector<EntityMatch> &out,
               EntityWalkStats &stats);

private:
  std::uintptr_t ges_ = 0;
  ModuleRanges ranges_;
};

// Builds the module-range set the guarded call validates against.
ModuleRanges RangesFromModules(const std::vector<LoadedModule> &modules);

} // namespace fenv::worker

#endif // FENV_WORKER_ENTITY_WALK_HPP
