// SAM-205: урон Damage и здоровье Health — разные единицы.
// EXPECT: [SAM205-E02]
#include "dota/units.hpp"

#include <type_traits>

static_assert(std::is_convertible_v<dota::Health, dota::Damage>,
              "[SAM205-E02] health is not damage: keep Health and Damage "
              "apart, convert only via explicit game rules");
