// SAM-114: произвольный тип как поле cfg.
// EXPECT: [SAM114-E18]
// EXPECT: [E1217]
#include "dota/human_errors.hpp"

namespace {
struct ProbeToggle {
  using Snap = bool;
  bool Snapshot() const noexcept { return value; }
  void Restore(bool v) noexcept { value = v; }
  bool value = true;
};
} // namespace

static_assert(dota::ConfigField<ProbeToggle>);

void Sam114E18() { dota::RequireConfigField<int>(); }
