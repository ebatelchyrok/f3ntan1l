// SAM-181: талант чужого героя не собирается: Talent<>() чужого типа падает
// с [SAM181-E01] (hero_base.hpp), а не молча читает присутствие баффа.
// EXPECT: [SAM181-E01]
#include "dota/heroes/lion.hpp"
#include "dota/generated/heroes/talents.gen.hpp"

void Sam181E42() noexcept {
  ::dota::heroes::Lion lion{};
  (void)lion.Talent<::dota::talents::AntimageTalent10Left>();
}
