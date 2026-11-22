/**
 * fenv-schema worker — read-only entity identity walk (implementation)
 */
#include "entity_walk.hpp"

#include <cstring>
#include <map>
#include <utility>

#include "gameplay_abi.hpp"
#include "probe_patterns.hpp"
#include "seh_memory.hpp"

namespace fenv::worker {
namespace {

namespace abi = gameplay_abi;

// `mov rbx,[rip+disp32]` — the signature guarantees this 7-byte form; only the
// displacement is read from the match.
constexpr std::uint32_t kRipDispOffset = 3;
constexpr std::uint32_t kRipInstructionLength = 7;

bool ReadClassName(std::uintptr_t entity_class, std::string &out) {
  std::uintptr_t name_ptr = 0;
  if (!ReadPtr(entity_class + abi::kEntityClassNameOffset, name_ptr) ||
      name_ptr < kMinValidAddress) {
    return false;
  }
  char buffer[kMaxStringLength + 1] = {};
  if (!ReadStringCopy(name_ptr, buffer, sizeof(buffer)))
    return false;
  out.assign(buffer);
  return true;
}

} // namespace

ModuleRanges RangesFromModules(const std::vector<LoadedModule> &modules) {
  ModuleRanges ranges;
  for (const LoadedModule &module : modules) {
    if (module.base >= kMinValidAddress && module.size != 0)
      ranges.Add(module.base, module.size);
  }
  return ranges;
}

EntitySystemResolution
ResolveGameEntitySystem(const std::vector<LoadedModule> &modules,
                        const char *module_name) {
  EntitySystemResolution resolution;
  resolution.scan =
      ScanPattern(modules, PatternFor(ProbePatternId::GameEntitySystem));
  if (!resolution.scan.found)
    return resolution;

  const LoadedModule *module = FindLoadedModule(modules, module_name);
  if (module == nullptr)
    return resolution;

  std::int32_t displacement = 0;
  if (!ReadBytes(module->base + resolution.scan.rva + kRipDispOffset,
                 &displacement, sizeof(displacement))) {
    return resolution;
  }
  const std::int64_t target = static_cast<std::int64_t>(
      resolution.scan.rva + kRipInstructionLength + displacement);
  if (target < 0 || static_cast<std::uint64_t>(target) >= module->size) {
    return resolution;
  }
  std::uintptr_t ges = 0;
  if (!ReadPtr(module->base + static_cast<std::uintptr_t>(target), ges) ||
      ges < kMinValidAddress) {
    return resolution;
  }
  resolution.ges = ges;
  return resolution;
}

EntityWalk::EntityWalk(std::uintptr_t game_entity_system, ModuleRanges ranges)
    : ges_(game_entity_system), ranges_(ranges) {}

void EntityWalk::Collect(const std::vector<std::string> &class_names,
                         std::size_t max_matches, std::vector<EntityMatch> &out,
                         EntityWalkStats &stats) {
  if (!Ready() || class_names.empty() || max_matches == 0)
    return;

  // vtable -> class name. An empty entry means "resolution failed"; it is
  // cached so a broken vtable is not retried 512 times.
  std::map<std::uintptr_t, std::string> class_cache;

  for (std::uint32_t chunk = 0; chunk < abi::kEntityChunkCount; ++chunk) {
    std::uintptr_t chunk_base = 0;
    if (!ReadPtr(ges_ + abi::kEntityChunkTableOffset +
                     static_cast<std::uintptr_t>(chunk) *
                         sizeof(std::uintptr_t),
                 chunk_base)) {
      ++stats.chunk_faults;
      continue;
    }
    if (chunk_base < kMinValidAddress)
      continue; // empty chunk slot is normal
    ++stats.chunks_read;

    for (std::uint32_t slot = 0; slot < abi::kEntityChunkSlots; ++slot) {
      const std::uintptr_t identity =
          chunk_base +
          static_cast<std::uintptr_t>(slot) * abi::kEntityIdentityStride;
      std::uint32_t handle = 0;
      if (!ReadU32(identity + abi::kIdentityHandleOffset, handle)) {
        ++stats.invalid_handle;
        continue;
      }
      ++stats.identities_seen;
      if (handle == abi::kInvalidHandle || handle == abi::kPendingHandle) {
        ++stats.invalid_handle;
        continue;
      }
      const std::uint32_t index = handle & abi::kEntityIndexMask;
      if ((index >> abi::kEntityChunkShift) != chunk ||
          (index & abi::kEntitySlotMask) != slot) {
        // The engine's own lookup compares the whole handle; an identity whose
        // handle does not encode this (chunk, slot) is not trusted.
        ++stats.invalid_handle;
        continue;
      }

      std::uintptr_t instance = 0;
      if (!ReadPtr(identity + abi::kIdentityInstanceOffset, instance) ||
          instance < kMinValidAddress) {
        ++stats.null_instance;
        continue;
      }
      ++stats.identities_valid;

      std::uintptr_t vtable = 0;
      if (!ReadPtr(instance, vtable) || vtable < kMinValidAddress) {
        ++stats.class_resolve_failed;
        continue;
      }

      auto cached = class_cache.find(vtable);
      if (cached == class_cache.end()) {
        std::uintptr_t entity_class = 0;
        std::string name;
        if (CallEntityClassSlot(instance, ranges_, entity_class) &&
            ReadClassName(entity_class, name)) {
          cached = class_cache.emplace(vtable, std::move(name)).first;
          ++stats.classes_cached;
        } else {
          ++stats.class_resolve_failed;
          class_cache.emplace(vtable, std::string());
          continue;
        }
      }
      if (cached->second.empty())
        continue;

      bool wanted = false;
      for (const std::string &candidate : class_names) {
        if (cached->second == candidate) {
          wanted = true;
          break;
        }
      }
      if (!wanted)
        continue;

      EntityMatch match;
      match.class_name = cached->second;
      match.handle = handle;
      match.entity_index = index;
      match.instance = instance;
      out.push_back(std::move(match));
      ++stats.matches;
      if (out.size() >= max_matches)
        return;
    }
  }
}

} // namespace fenv::worker
