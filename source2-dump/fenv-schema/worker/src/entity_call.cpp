/**
 * fenv-schema worker — guarded engine virtual call (implementation)
 */
#include "entity_call.hpp"

#include "seh_memory.hpp"

namespace fenv::worker {

void ModuleRanges::Add(std::uintptr_t base, std::size_t size) {
  if (count_ >= kMaxRanges || base < kMinValidAddress || size == 0)
    return;
  base_[count_] = base;
  end_[count_] = base + size;
  ++count_;
}

bool ModuleRanges::Contains(std::uintptr_t address) const {
  for (std::size_t i = 0; i < count_; ++i) {
    if (address >= base_[i] && address < end_[i])
      return true;
  }
  return false;
}

bool CallEntityClassSlot(std::uintptr_t instance, const ModuleRanges &ranges,
                         std::uintptr_t &entity_class) {
  entity_class = 0;
  if (instance < kMinValidAddress || ranges.empty())
    return false;

  __try {
    const auto *vtable = *reinterpret_cast<void *const *const *>(instance);
    if (vtable == nullptr)
      return false;
    const std::uintptr_t slot = reinterpret_cast<std::uintptr_t>(vtable[0]);
    if (!ranges.Contains(slot))
      return false;
    using GetEntityClassFn = void *(*)(void *);
    const auto get_entity_class = reinterpret_cast<GetEntityClassFn>(slot);
    void *const result = get_entity_class(reinterpret_cast<void *>(instance));
    if (result == nullptr)
      return false;
    entity_class = reinterpret_cast<std::uintptr_t>(result);
    return entity_class >= kMinValidAddress;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    entity_class = 0;
    return false;
  }
}

} // namespace fenv::worker
