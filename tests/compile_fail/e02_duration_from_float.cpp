// SAM-114: длительность из голого числа.
// EXPECT: [SAM114-E02]
// EXPECT: [E1202]
#include "dota/human_errors.hpp"

void Sam114E02() { dota::RequireDuration(1.5f); }
