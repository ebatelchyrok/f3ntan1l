// SAM-114: указатель в состоянии, переносимом при hot reload.
// EXPECT: [SAM114-E17]
#include "dota/human_errors.hpp"

namespace {
struct RawPtrState {
  int *p = nullptr;
};
} // namespace

void Sam114E17() { dota::RequireReloadableState<RawPtrState>(); }
