// SAM-114: Distance там, где нужна Speed.
// EXPECT: [SAM114-E22]
// EXPECT: [E1221]
#include "dota/human_errors.hpp"

void Sam114E22() { dota::RequireSpeed(dota::Distance{}); }
