// SAM-114: не-сущность как элемент UnitStream.
// EXPECT: [SAM114-E13]
#include "dota/human_errors.hpp"

void Sam114E13() { dota::RequireUnitStreamElement<int>(); }
