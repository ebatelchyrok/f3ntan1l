// SAM-114: Health там, где нужен Damage.
// EXPECT: [SAM114-E21]
#include "dota/human_errors.hpp"

void Sam114E21() { dota::RequireDamage(dota::Health{100}); }
