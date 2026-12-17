// SAM-114: число вместо идентификатора домена в PriorityList.
// EXPECT: [SAM114-E19]
// EXPECT: [E1218]
#include "dota/human_errors.hpp"

void Sam114E19() { dota::RequirePriorityId<float>(); }
