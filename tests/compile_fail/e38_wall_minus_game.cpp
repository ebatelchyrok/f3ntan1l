// SAM-171: обратный порядок тоже запрещён ([SAM171-E01]).
// EXPECT: [SAM171-E01]
#include "fn/clock.hpp"

void Sam171E38() {
  fn::WallTime::Point w{};
  fn::GameTime::Point g{};
  (void)(w - g);
}
