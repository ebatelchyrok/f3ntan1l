// SAM-114: текстовый идентификатор там, где нужен BuffId.
// EXPECT: [SAM114-E08]
// EXPECT: [E1208]
#include "dota/human_errors.hpp"

void Sam114E08() { dota::RequireBuffId("stunned"); }
