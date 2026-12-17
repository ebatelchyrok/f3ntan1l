// SAM-114: золото из дробного числа.
// EXPECT: [SAM114-E05]
// EXPECT: [E1205]
#include "dota/human_errors.hpp"

void Sam114E05() { dota::RequireGold(499.99f); }
