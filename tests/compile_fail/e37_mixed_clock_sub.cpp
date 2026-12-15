// SAM-171: вычитание точек разных часов запрещено ([SAM171-E01]).
// EXPECT: [SAM171-E01]
#include "fn/clock.hpp"

void Sam171E37() {
  fn::GameTime::Point g{};
  fn::WallTime::Point w{};
  (void)(g - w);
}
