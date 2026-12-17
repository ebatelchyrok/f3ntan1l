// SAM-114: текстовый идентификатор там, где нужен ItemId.
// EXPECT: [SAM114-E07]
// EXPECT: [E1207]
#include "dota/human_errors.hpp"

void Sam114E07() { dota::RequireItemId("blink"); }
