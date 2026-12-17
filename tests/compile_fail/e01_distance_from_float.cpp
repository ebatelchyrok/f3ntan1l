// SAM-114: сложение/принятие дистанции из голого числа.
// EXPECT: [SAM114-E01]
// EXPECT: [E1201]
#include "dota/human_errors.hpp"

void Sam114E01() { dota::RequireDistance(900.0f); }
