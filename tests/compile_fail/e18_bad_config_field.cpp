// SAM-114: произвольный тип как поле cfg.
// EXPECT: [SAM114-E18]
#include "dota/human_errors.hpp"

namespace {
struct ProbeToggle {
  bool Snapshot() const noexcept { return value; }
  bool value = true;
};
} // namespace

static_assert(dota::ConfigField<ProbeToggle>);

void Sam114E18() { dota::RequireConfigField<int>(); }
