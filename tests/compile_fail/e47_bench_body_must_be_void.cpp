// SAM-188: тело бенча обязано быть void(uint64_t), без результата.
// EXPECT: [SAM188-E04]
#include "fn/bench.hpp"

void Sam188E47() {
  (void)fn::bench::RunOne("x", [](uint64_t) { return 1; });
}
