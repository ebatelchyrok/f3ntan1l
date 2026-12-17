// SAM-114: fn::Vec без политики аллокации, где она обязательна.
// EXPECT: [SAM114-E14]
// EXPECT: [E1213]
#include "dota/human_errors.hpp"

static_assert(dota::VecMemPolicy<fn::QuotaPolicy>);

void Sam114E14() { dota::RequireVecPolicy<int>(); }
