// SAM-114: текстовый идентификатор там, где нужен AbilityId.
// EXPECT: [SAM114-E06]
#include "dota/human_errors.hpp"

void Sam114E06() { dota::RequireAbilityId("lion_impale"); }
