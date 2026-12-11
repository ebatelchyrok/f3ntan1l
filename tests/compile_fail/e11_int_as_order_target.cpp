// SAM-114: сырое число вместо сущности в цели приказа.
// EXPECT: [SAM114-E11]
#include "dota/human_errors.hpp"

namespace {
struct FakeUnit {
  dota::Handle Id() const noexcept { return {}; }
};
} // namespace

static_assert(dota::OrderTarget<FakeUnit>);
static_assert(!dota::OrderTarget<int>);

void Sam114E11() { dota::RequireOrderTarget(42); }
