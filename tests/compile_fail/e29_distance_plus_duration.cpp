// SAM-166: сложение разных единиц (Distance + Duration) запрещено.
// EXPECT: [SAM166-E01]
#include "fn/units.hpp"

void Sam166E29() { (void)(fn::Distance{} + fn::Duration{}); }
