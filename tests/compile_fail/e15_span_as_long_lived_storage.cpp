// SAM-114: временный fn::Span в долгоживущем хранилище.
// EXPECT: [SAM114-E15]
// EXPECT: [E1214]
#include "dota/human_errors.hpp"

static_assert(dota::ShortView<fn::Span<int>>);

void Sam114E15() { dota::RequireOwnedStorage<fn::Span<int>>(); }
