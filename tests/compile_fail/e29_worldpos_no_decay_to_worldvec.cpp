// SAM-205: точка WorldPos не должна неявно превращаться в вектор WorldVec.
// EXPECT: [SAM205-E01]
#include "dota/spaces.hpp"

#include <type_traits>

static_assert(std::is_convertible_v<dota::WorldPos, dota::WorldVec>,
              "[SAM205-E01] point must not decay into a vector: use "
              "dota::Delta(a, b) to get a WorldVec");
