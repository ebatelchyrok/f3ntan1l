/**
 * fenv-schema worker — guarded engine virtual call (entity class)
 *
 * One engine call is needed to name an entity: `CEntityInstance::vtable[0]`
 * returns the `CEntityClass*` whose `+0x08` is the class-name pointer
 * (docs/dota_internals/README.md §1: "vt[0] returns CEntityClass* (hash@0,
 * name@8)"). The call is read-only, but the instance comes from walked memory,
 * so the target is validated first:
 *
 *   - the instance, its vtable pointer and vtable slot must all be readable;
 *   - the slot must point inside a loaded module image (a corrupt vtable is
 *     rejected instead of executed).
 *
 * The TU contains no unwindable C++ objects, so MSVC accepts `__try` under
 * /EHsc (C2712).
 */
#pragma once
#ifndef FENV_WORKER_ENTITY_CALL_HPP
#define FENV_WORKER_ENTITY_CALL_HPP

#include <cstddef>
#include <cstdint>

namespace fenv::worker {

// A cached set of loaded image ranges; `Contains` answers "is this address
// code/data of a module we scanned".
class ModuleRanges {
public:
  void Add(std::uintptr_t base, std::size_t size);
  bool Contains(std::uintptr_t address) const;
  bool empty() const { return count_ == 0; }

private:
  static constexpr std::size_t kMaxRanges = 512;
  std::uintptr_t base_[kMaxRanges] = {};
  std::uintptr_t end_[kMaxRanges] = {};
  std::size_t count_ = 0;
};

// Calls instance vtable slot 0. Returns false when anything about the call is
// not provably safe (unreadable slot, slot outside every module, fault).
bool CallEntityClassSlot(std::uintptr_t instance, const ModuleRanges &ranges,
                         std::uintptr_t &entity_class);

} // namespace fenv::worker

#endif // FENV_WORKER_ENTITY_CALL_HPP
