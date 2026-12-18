// SAM-201: пропущен обязательный параметр каста.
// EXPECT: [SAM201-E02]
// EXPECT: пропущен обязательный параметр
#include "dota/generated/abilities/lion.gen.hpp"
#include "dota/ticket.hpp"

void Sam201E42() {
  dota::Live<dota::CHero> me{};
  me.Cast<dota::abilities::LionVoodoo>();
}
