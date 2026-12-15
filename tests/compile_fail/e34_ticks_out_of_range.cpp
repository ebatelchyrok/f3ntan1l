// SAM-166: целочисленный _ticks вне int32 запрещён (без молчаливого усечения).
// EXPECT: [SAM166-E32]
#include "fn/units.hpp"

void Sam166E34() {
  using namespace fn::literals;
  (void)(9999999999_ticks);
}
