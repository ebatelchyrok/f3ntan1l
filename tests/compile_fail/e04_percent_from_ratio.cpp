// SAM-114: процент из доли 0.25 вместо 25_pct.
// EXPECT: [SAM114-E04]
// EXPECT: [E1204]
#include "dota/human_errors.hpp"

void Sam114E04() { dota::RequirePercent(0.25f); }
