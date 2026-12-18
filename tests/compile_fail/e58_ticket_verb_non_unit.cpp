// SAM-201: глагол на ручке не-юнита — вне уровня (Live<CAbility> не кастер).
// EXPECT: [SAM201-E04]
// EXPECT: вне уровня
#include "dota/ticket.hpp"

void Sam201E58() {
  dota::Live<dota::CAbility> finger{};
  finger.Stop();
}
