// SAM-166: деление разных единиц (Distance / Duration) запрещено.
// EXPECT: [SAM166-E01]
#include "fn/units.hpp"

void Sam166E36() {
  using namespace fn::literals;
  (void)(600_u / 2_s);
}
