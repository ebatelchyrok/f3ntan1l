// SAM-114: сырое число вместо сущности в цели приказа.
// EXPECT: [SAM114-E11]
// EXPECT: [E1211]
#include "dota/human_errors.hpp"

namespace {
struct FakeUnit {
  FakeUnit() noexcept = default;
  explicit FakeUnit(dota::Handle h) noexcept : h_(h) {}
  dota::Handle Id() const noexcept { return h_; }
  dota::Handle h_{};
};
} // namespace

static_assert(dota::OrderTarget<FakeUnit>);
static_assert(!dota::OrderTarget<int>);

void Sam114E11() { dota::RequireOrderTarget(42); }
