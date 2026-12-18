// SAM-114: verb игрового потока из контекста воркера (выражено типом).
// EXPECT: [SAM114-E12]
// EXPECT: [E1212]
#include "dota/human_errors.hpp"

namespace {
struct ProbeTick {
  static constexpr bool kIsMainTick = true;
  static constexpr bool kCanEmitOrders = true;
  static constexpr ::fn::exec::Affinity kAffinity = ::fn::exec::Affinity::MainTick;
  void Enqueue(void (*)(void *) noexcept, void *) noexcept {}
};
struct ProbeWorker {
  static constexpr bool kIsMainTick = false;
  static constexpr bool kCanEmitOrders = false;
  static constexpr ::fn::exec::Affinity kAffinity = ::fn::exec::Affinity::Pool;
  void Enqueue(void (*)(void *) noexcept, void *) noexcept {}
};
} // namespace

static_assert(dota::GameThreadScheduler<ProbeTick>);
static_assert(!dota::GameThreadScheduler<ProbeWorker>);

void Sam114E12() { dota::RequireGameThread<ProbeWorker>(); }
