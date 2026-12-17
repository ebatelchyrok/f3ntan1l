// SAM-114: смешивание AbilityId и ItemId.
// EXPECT: [SAM114-E10]
// EXPECT: [E1210]
#include "dota/human_errors.hpp"

void Sam114E10() {
  dota::RequireSameDomainId(dota::AbilityId{}, dota::ItemId{});
}
