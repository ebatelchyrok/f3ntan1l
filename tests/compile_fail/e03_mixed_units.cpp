// SAM-114: смешивание разных единиц (Distance с Duration).
// EXPECT: [SAM114-E03]
#include "dota/human_errors.hpp"

void Sam114E03() { dota::RequireSameUnits(dota::Distance{}, dota::Duration{}); }
