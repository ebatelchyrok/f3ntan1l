/**
 * fenv-schema worker — gameplay probes (implementation)
 */
#include "game_probes.hpp"

#include <cmath>
#include <cstring>
#include <utility>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include "entity_walk.hpp"
#include "gameplay_abi.hpp"
#include "pattern_scan.hpp"
#include "probe_patterns.hpp"
#include "seh_memory.hpp"

namespace fenv::worker {
namespace {

namespace abi = gameplay_abi;

fenv::ProbeIR MakeProbe(const char *name, fenv::ProbeStatus status,
                        const char *reason, const char *module = "") {
  fenv::ProbeIR probe;
  probe.name = name;
  probe.status = status;
  probe.reason = reason;
  probe.module = module;
  return probe;
}

void AddAnchor(fenv::ProbeIR &probe, const LoadedModule &module,
               const ProbePattern &pattern, const PatternScanResult &scan) {
  fenv::ProbeAnchorIR anchor;
  anchor.module = module.name;
  anchor.name = pattern.name;
  anchor.rva = scan.rva;
  anchor.value = scan.value;
  probe.anchors.push_back(std::move(anchor));
}

const LoadedModule *ModuleFor(const std::vector<LoadedModule> &modules,
                              const ProbePattern &pattern) {
  return FindLoadedModule(modules, pattern.module);
}

// Resolves one pattern and records the anchor when it matched uniquely.
PatternScanResult ScanAndRecord(const std::vector<LoadedModule> &modules,
                                ProbePatternId id, fenv::ProbeIR &probe) {
  const ProbePattern &pattern = PatternFor(id);
  const PatternScanResult scan = ScanPattern(modules, pattern);
  if (scan.matches == 1 && scan.reason != nullptr &&
      std::strcmp(scan.reason, "ok") == 0) {
    if (const LoadedModule *module = ModuleFor(modules, pattern))
      AddAnchor(probe, *module, pattern, scan);
  }
  return scan;
}

bool ReadFieldI32(std::uintptr_t address, std::uint32_t size,
                  std::int32_t &out) {
  out = 0;
  if (size == 4)
    return ReadI32(address, out);
  if (size == 1) {
    std::int8_t byte = 0;
    if (!ReadI8(address, byte))
      return false;
    out = byte;
    return true;
  }
  if (size == 2) {
    std::int16_t word = 0;
    if (!ReadI16(address, word))
      return false;
    out = word;
    return true;
  }
  return false;
}

} // namespace

// ---------------------------------------------------------------------------
// Order queue
// ---------------------------------------------------------------------------

bool ReadOrderQueue(std::uintptr_t owner, OrderQueueView &out,
                    const char *&reason) {
  out = OrderQueueView{};
  reason = "ok";
  if (owner < kMinValidAddress) {
    reason = "owner-invalid";
    return false;
  }

  std::int32_t count = 0;
  if (!ReadI32(owner + abi::kOrderQueueCountOffset, count)) {
    reason = "count-unreadable";
    return false;
  }
  if (count < 0) {
    reason = "count-negative";
    return false;
  }
  if (count > abi::kMaxOrderQueueEntries) {
    // A drained per-frame queue cannot be this long: treat the whole slice as
    // drift instead of walking an implausible count.
    reason = "count-out-of-range";
    return false;
  }
  out.count = count;

  std::uintptr_t entries = 0;
  if (!ReadPtr(owner + abi::kOrderQueueEntriesOffset, entries)) {
    reason = "entries-unreadable";
    return false;
  }
  if (count == 0) {
    out.entries_readable = true; // nothing is dereferenced for an empty queue
    return true;
  }
  if (entries < kMinValidAddress) {
    reason = "entries-invalid";
    return false;
  }

  // Prove the entry buffer is readable without interpreting an entry: the
  // 64-byte layout is UNVERIFIED, so only the byte range is touched.
  std::uint8_t scratch[abi::kMaxOrderQueueEntries * 64] = {};
  const std::size_t bytes =
      static_cast<std::size_t>(count) * abi::kOrderQueueEntryStride;
  if (!ReadBytes(entries, scratch, bytes)) {
    reason = "entries-unreadable";
    return false;
  }
  out.entries_readable = true;
  return true;
}

fenv::ProbeIR ProbeOrderQueue(const std::vector<LoadedModule> &modules) {
  fenv::ProbeIR probe = MakeProbe("order_queue", fenv::ProbeStatus::Blocked,
                                  "order-manager-root-unverified");
  const ProbePattern &count_pattern =
      PatternFor(ProbePatternId::OrderQueueCount);
  if (ModuleFor(modules, count_pattern) == nullptr) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "client-dll-absent";
    return probe;
  }

  const PatternScanResult count =
      ScanAndRecord(modules, ProbePatternId::OrderQueueCount, probe);
  const PatternScanResult entries =
      ScanAndRecord(modules, ProbePatternId::OrderQueueEntries, probe);
  const PatternScanResult append =
      ScanAndRecord(modules, ProbePatternId::OrderQueueAppend, probe);
  probe.module = count_pattern.module;
  probe.resolved = static_cast<std::uint32_t>(probe.anchors.size());

  if (!count.found || !entries.found || !append.found) {
    probe.reason = "order-queue-layout-drift";
    probe.skipped = 3 - probe.resolved;
    return probe;
  }

  // The layout slice is proven; the owner pointer is not. Reading the queue
  // requires `a1` from `sub_181FF9530`, which the contract still marks
  // UNVERIFIED (orders_projectiles_plan.md A2 / E1), so nothing is read here.
  return probe;
}

// ---------------------------------------------------------------------------
// Projectile store
// ---------------------------------------------------------------------------

bool DecodeLinearProjectileElement(const std::uint8_t *bytes,
                                   LinearProjectileView &out,
                                   const char *&reason) {
  out = LinearProjectileView{};
  reason = "ok";
  if (bytes == nullptr) {
    reason = "entry-null";
    return false;
  }
  std::uint32_t handle = 0;
  std::uint32_t source_handle = 0;
  float origin[3] = {};
  float velocity[3] = {};
  std::memcpy(&handle, bytes + abi::kLinearHandleOffset, sizeof(handle));
  std::memcpy(origin, bytes + abi::kLinearOriginOffset, sizeof(origin));
  std::memcpy(velocity, bytes + abi::kLinearVelocityOffset, sizeof(velocity));
  std::memcpy(&source_handle, bytes + abi::kLinearSourceHandleOffset,
              sizeof(source_handle));
  if (handle == 0) {
    reason = "handle-zero";
    return false;
  }
  for (float value : origin) {
    if (!std::isfinite(value)) {
      reason = "non-finite";
      return false;
    }
  }
  for (float value : velocity) {
    if (!std::isfinite(value)) {
      reason = "non-finite";
      return false;
    }
  }
  out.handle_id = handle;
  out.origin[0] = origin[0];
  out.origin[1] = origin[1];
  out.origin[2] = origin[2];
  out.velocity[0] = velocity[0];
  out.velocity[1] = velocity[1];
  out.velocity[2] = velocity[2];
  out.source_handle = source_handle;
  return true;
}

bool ReadProjectileStore(std::uintptr_t manager, ProjectileStoreView &out,
                         const char *&reason) {
  out = ProjectileStoreView{};
  reason = "ok";
  if (manager < kMinValidAddress) {
    reason = "manager-invalid";
    return false;
  }

  constexpr std::size_t kSlotBytes =
      static_cast<std::size_t>(abi::kProjectileStoreSlots) * sizeof(std::uint64_t);
  std::uintptr_t linear_slots[abi::kProjectileStoreSlots] = {};
  std::uintptr_t tracking_slots[abi::kProjectileStoreSlots] = {};
  if (!ReadBytes(manager + abi::kProjectileLinearStoreOffset, linear_slots,
                 kSlotBytes)) {
    reason = "linear-store-unreadable";
    return false;
  }
  if (!ReadBytes(manager + abi::kProjectileTrackingStoreOffset, tracking_slots,
                 kSlotBytes)) {
    reason = "tracking-store-unreadable";
    return false;
  }

  std::uint8_t scratch[abi::kLinearProjectileEntrySize] = {};
  for (std::uintptr_t slot : linear_slots) {
    if (slot == 0)
      continue; // free slot: insertion reuses holes, so keep scanning
    ++out.linear_occupied;
    if (slot < kMinValidAddress) {
      ++out.unreadable_slots;
      continue;
    }
    if (!ReadBytes(slot, scratch, sizeof(scratch))) {
      ++out.unreadable_slots;
      continue;
    }
    LinearProjectileView view;
    const char *decode_reason = nullptr;
    if (DecodeLinearProjectileElement(scratch, view, decode_reason))
      ++out.linear_decoded;
    else
      ++out.unreadable_slots;
  }
  for (std::uintptr_t slot : tracking_slots) {
    if (slot == 0)
      continue;
    ++out.tracking_occupied;
    if (slot < kMinValidAddress)
      ++out.unreadable_slots;
    // Element layout is only partly decoded (source/target u16 at +0x18,
    // position/target at +0x0C/+0x24, homogeneity unproven): count only.
  }
  return true;
}

fenv::ProbeIR ProbeProjectileStore(const std::vector<LoadedModule> &modules) {
  fenv::ProbeIR probe =
      MakeProbe("projectile_store", fenv::ProbeStatus::Blocked,
                "projectile-manager-root-unverified");
  const ProbePattern &pattern = PatternFor(ProbePatternId::ProjectileSpawnCore);
  if (ModuleFor(modules, pattern) == nullptr) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "client-dll-absent";
    return probe;
  }
  const PatternScanResult scan =
      ScanAndRecord(modules, ProbePatternId::ProjectileSpawnCore, probe);
  probe.module = pattern.module;
  probe.resolved = static_cast<std::uint32_t>(probe.anchors.size());
  if (!scan.found) {
    probe.reason = "projectile-spawn-anchor-drift";
    probe.skipped = 1;
    return probe;
  }
  // `sub_181BED250(projman, &parsed)` is the spawn core and its signature now
  // pins the linear-store offset (+0x2038); `ReadProjectileStore` is ready for
  // an identity-validated manager, but the manager root has no verified
  // resolver and the per-element scalar/tracking semantics are still open (E6),
  // so the store is not read live.
  probe.skipped = 1;
  return probe;
}

// ---------------------------------------------------------------------------
// CNavMesh instance
// ---------------------------------------------------------------------------

fenv::ProbeIR ProbeNavMesh(const std::vector<LoadedModule> &modules) {
  fenv::ProbeIR probe =
      MakeProbe("nav_mesh_instance", fenv::ProbeStatus::Blocked,
                "cnavmesh-instance-unverified");
  const ProbePattern &ground =
      PatternFor(ProbePatternId::NavMeshGetGroundHeight);
  if (ModuleFor(modules, ground) == nullptr) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "server-dll-absent";
    return probe;
  }
  const PatternScanResult ground_scan =
      ScanAndRecord(modules, ProbePatternId::NavMeshGetGroundHeight, probe);
  const PatternScanResult nearest_scan =
      ScanAndRecord(modules, ProbePatternId::NavMeshGetNearestNav, probe);
  probe.module = ground.module;
  probe.resolved = static_cast<std::uint32_t>(probe.anchors.size());
  if (!ground_scan.found || !nearest_scan.found) {
    probe.reason = "navmesh-anchor-drift";
    probe.skipped = 2 - probe.resolved;
    return probe;
  }
  // Both server-side copies resolve, but the `CNavMesh*` instance is
  // UNRESOLVED (nav_map_full.md §10.1): there is no verified way to obtain it,
  // so no instance field is read.
  probe.skipped = 1;
  return probe;
}

// ---------------------------------------------------------------------------
// Schema base walk
// ---------------------------------------------------------------------------

InstanceFieldRef ResolveInstanceField(const SchemaWalker &walker,
                                      const std::string &module,
                                      const std::string &class_name,
                                      const char *field_name) {
  InstanceFieldRef ref;
  if (field_name == nullptr)
    return ref;

  std::string current = class_name;
  std::uint32_t base_offset = 0;
  for (int depth = 0; depth < 8; ++depth) {
    const WalkClass *walked = walker.FindClass(module, current);
    if (walked == nullptr)
      return ref; // a missing link in the chain would shift the offset
    for (const WalkField &field : walked->fields) {
      if (field.name == field_name) {
        if (field.offset < 0)
          return ref;
        ref.ok = true;
        ref.offset = base_offset + static_cast<std::uint32_t>(field.offset);
        ref.size = field.size > 0 ? static_cast<std::uint32_t>(field.size) : 0;
        ref.owner = current;
        return ref;
      }
    }
    if (walked->bases.size() != 1)
      return ref; // multiple/absent bases: the field is not on this chain
    if (walked->bases[0].offset < 0)
      return ref;
    base_offset += static_cast<std::uint32_t>(walked->bases[0].offset);
    current = walked->bases[0].name;
  }
  return ref;
}

// ---------------------------------------------------------------------------
// C_Team
// ---------------------------------------------------------------------------

namespace {

fenv::ProbeIR ProbeTeamStateImpl(const GameProbeContext &context,
                                 GameProbeOutput &out) {
  fenv::ProbeIR probe = MakeProbe("team_state", fenv::ProbeStatus::Blocked,
                                  "entity-system-unverified");
  if (context.modules == nullptr || context.walker == nullptr) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "no-context";
    return probe;
  }
  const std::vector<LoadedModule> &modules = *context.modules;
  const SchemaWalker &walker = *context.walker;
  if (FindLoadedModule(modules, "client.dll") == nullptr) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "client-dll-absent";
    return probe;
  }
  probe.module = "client.dll";

  // Pick the class that actually exists in the schema: the client type is
  // `C_DOTATeam`; `C_Team` is its base and is the fallback name.
  std::string team_class;
  for (const char *candidate : {"C_DOTATeam", "C_Team"}) {
    if (walker.FindClass("client.dll", candidate) != nullptr) {
      team_class = candidate;
      break;
    }
  }
  if (team_class.empty()) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "team-class-absent";
    return probe;
  }

  const InstanceFieldRef score =
      ResolveInstanceField(walker, "client.dll", team_class, "m_iScore");
  const InstanceFieldRef name =
      ResolveInstanceField(walker, "client.dll", team_class, "m_szTeamname");
  const InstanceFieldRef team_num =
      ResolveInstanceField(walker, "client.dll", team_class, "m_iTeamNum");
  probe.resolved = static_cast<std::uint32_t>(score.ok) +
                   static_cast<std::uint32_t>(name.ok) +
                   static_cast<std::uint32_t>(team_num.ok);
  if (!score.ok || !name.ok) {
    probe.reason = "team-fields-unverified";
    probe.skipped = static_cast<std::uint32_t>(!score.ok) +
                    static_cast<std::uint32_t>(!name.ok);
    return probe;
  }

  const EntitySystemResolution entity_system =
      ResolveGameEntitySystem(modules, "client.dll");
  if (entity_system.ges == 0) {
    probe.reason = "entity-system-anchor-drift";
    probe.skipped = 1;
    return probe;
  }

  EntityWalk walk(entity_system.ges, RangesFromModules(modules));
  std::vector<std::string> names;
  names.push_back(team_class);
  if (team_class != "C_Team" &&
      walker.FindClass("client.dll", "C_Team") != nullptr)
    names.push_back("C_Team");

  std::vector<EntityMatch> matches;
  EntityWalkStats stats;
  walk.Collect(names, 4, matches, stats);
  out.team_entities = static_cast<int>(matches.size());
  probe.observed = static_cast<std::uint32_t>(matches.size());

  if (matches.empty()) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "team-entity-absent";
    return probe;
  }

  int read_ok = 0;
  int read_failed = 0;
  for (const EntityMatch &match : matches) {
    std::int32_t value = 0;
    if (ReadFieldI32(match.instance + score.offset, score.size, value))
      ++read_ok;
    else
      ++read_failed;

    if (name.size != 0) {
      char buffer[kMaxStringLength + 1] = {};
      const std::size_t capacity =
          name.size + 1 < sizeof(buffer) ? name.size + 1 : sizeof(buffer);
      if (ReadStringCopy(match.instance + name.offset, buffer, capacity))
        ++read_ok;
      else
        ++read_failed;
    } else {
      ++read_failed;
    }

    if (team_num.ok) {
      std::int32_t team = 0;
      if (ReadFieldI32(match.instance + team_num.offset, team_num.size, team))
        ++read_ok;
      else
        ++read_failed;
    }
  }
  probe.skipped = static_cast<std::uint32_t>(read_failed);
  if (read_ok == 0) {
    probe.reason = "team-read-failed";
    return probe;
  }
  probe.status = fenv::ProbeStatus::Ok;
  probe.reason.clear();
  return probe;
}

} // namespace

fenv::ProbeIR ProbeTeamState(const GameProbeContext &context,
                             GameProbeOutput &out) {
  return ProbeTeamStateImpl(context, out);
}

// ---------------------------------------------------------------------------
// World tree state
// ---------------------------------------------------------------------------

WorldTreeDiff DiffWorldTreeState(const std::uint8_t *before,
                                 const std::uint8_t *after, std::size_t bytes) {
  WorldTreeDiff diff;
  if (before == nullptr || after == nullptr || bytes < 8 || (bytes % 8) != 0)
    return diff;
  diff.valid = true;
  for (std::size_t offset = 0; offset < bytes; offset += 8) {
    std::uint64_t left = 0;
    std::uint64_t right = 0;
    std::memcpy(&left, before + offset, sizeof(left));
    std::memcpy(&right, after + offset, sizeof(right));
    if (left == right)
      continue;
    ++diff.changed_words;
    std::uint64_t changed = left ^ right;
    while (changed != 0) {
      changed &= changed - 1;
      ++diff.set_bits;
    }
  }
  return diff;
}

fenv::ProbeIR ProbeWorldTreeState(const GameProbeContext &context,
                                  GameProbeOutput &out) {
  fenv::ProbeIR probe =
      MakeProbe("world_tree_state", fenv::ProbeStatus::Blocked,
                "world-tree-field-unverified");
  if (context.modules == nullptr || context.walker == nullptr) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "no-context";
    return probe;
  }
  const std::vector<LoadedModule> &modules = *context.modules;
  const SchemaWalker &walker = *context.walker;
  if (FindLoadedModule(modules, "client.dll") == nullptr) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "client-dll-absent";
    return probe;
  }
  probe.module = "client.dll";

  const char *holder_class = "C_DOTA_DataNonSpectator";
  if (walker.FindClass("client.dll", holder_class) == nullptr) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "data-nonspectator-absent";
    return probe;
  }
  const InstanceFieldRef field = ResolveInstanceField(
      walker, "client.dll", holder_class, "m_bWorldTreeState");
  if (!field.ok) {
    probe.skipped = 1;
    return probe; // field not in this build's schema: stay Blocked
  }

  // Validate the schema-resolved layout against the independently verified
  // anchor (offset 1624, 2048 bytes). This is what keeps the reader honest on a
  // build that differs from the one the contract was written against: a moved
  // field fails here instead of producing a plausible but wrong bitmap.
  if (field.offset != kWorldTreeExpectedOffset) {
    probe.reason = "world-tree-offset-mismatch";
    ++probe.skipped;
    return probe;
  }
  if (field.size != 0 && field.size != kWorldTreeExpectedBytes) {
    probe.reason = "world-tree-size-mismatch";
    ++probe.skipped;
    return probe;
  }
  probe.resolved = 1;

  const std::size_t bytes = kWorldTreeStateBytes;

  const EntitySystemResolution entity_system =
      ResolveGameEntitySystem(modules, "client.dll");
  if (entity_system.ges == 0) {
    probe.reason = "entity-system-anchor-drift";
    ++probe.skipped;
    return probe;
  }

  EntityWalk walk(entity_system.ges, RangesFromModules(modules));
  std::vector<std::string> names{holder_class};
  std::vector<EntityMatch> matches;
  EntityWalkStats stats;
  walk.Collect(names, 1, matches, stats);
  if (matches.empty()) {
    probe.status = fenv::ProbeStatus::Skip;
    probe.reason = "data-nonspectator-absent";
    return probe;
  }

  std::vector<std::uint8_t> before;
  before.resize(bytes);
  if (!ReadBytes(matches[0].instance + field.offset, before.data(), bytes)) {
    probe.reason = "world-tree-unreadable";
    ++probe.skipped;
    return probe;
  }

  std::vector<std::uint8_t> after;
  after.resize(bytes);
  bool have_after = false;
  if (context.world_tree_settle_ms != 0) {
    ::Sleep(context.world_tree_settle_ms);
    have_after =
        ReadBytes(matches[0].instance + field.offset, after.data(), bytes);
  }
  probe.observed = static_cast<std::uint32_t>(bytes / 8);
  out.world_tree_words = static_cast<int>(bytes / 8);
  if (have_after) {
    const WorldTreeDiff diff =
        DiffWorldTreeState(before.data(), after.data(), bytes);
    out.world_tree_changed_words =
        diff.valid ? static_cast<int>(diff.changed_words) : -1;
  }
  // The changed-word count is deliberately not serialized: it is live state,
  // and the IR must stay byte-identical for the same build. The self-test
  // proves the diff itself.
  probe.status = fenv::ProbeStatus::Ok;
  probe.reason.clear();
  return probe;
}

// ---------------------------------------------------------------------------
// Wire descriptors
// ---------------------------------------------------------------------------

fenv::ProbeIR ProbeWireDescriptors(std::uint32_t blobs,
                                   std::uint32_t modules_scanned,
                                   std::uint32_t rejected) {
  fenv::ProbeIR probe = MakeProbe("wire_descriptors", fenv::ProbeStatus::Skip,
                                  "descriptors-absent");
  probe.observed = blobs;
  probe.resolved = modules_scanned;
  probe.skipped = rejected;
  if (blobs != 0) {
    probe.status = fenv::ProbeStatus::Ok;
    probe.reason.clear();
  }
  return probe;
}

// ---------------------------------------------------------------------------
// Orchestration
// ---------------------------------------------------------------------------

void RunGameProbes(const GameProbeContext &context, GameProbeOutput &out) {
  out = GameProbeOutput{};
  if (context.modules == nullptr)
    return;
  const std::vector<LoadedModule> &modules = *context.modules;
  out.probes.push_back(ProbeOrderQueue(modules));
  out.probes.push_back(ProbeProjectileStore(modules));
  out.probes.push_back(ProbeNavMesh(modules));
  out.probes.push_back(ProbeTeamState(context, out));
  out.probes.push_back(ProbeWorldTreeState(context, out));
}

} // namespace fenv::worker
