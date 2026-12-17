// SAM-114: verb игрового потока из контекста воркера (выражено типом).
// EXPECT: [SAM114-E12]
// EXPECT: [E1212]
#include "dota/human_errors.hpp"

namespace {
struct ProbeTick {
  static constexpr bool kCanEmitOrders = true;
  void Enqueue(void (*)(void *) noexcept, void *) noexcept {}
};
struct ProbeWorker {
  static constexpr bool kCanEmitOrders = false;
};
} // namespace

static_assert(dota::GameThreadScheduler<ProbeTick>);
static_assert(!dota::GameThreadScheduler<ProbeWorker>);

void Sam114E12() { dota::RequireGameThread<ProbeWorker>(); }
