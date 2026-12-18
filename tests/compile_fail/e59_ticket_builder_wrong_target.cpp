// SAM-201: билдер отклоняет точку для юнит-таргетной способности (E01 слоя
// билдера, а не глагола: вид проверяется в CastDraft::Target).
// EXPECT: [SAM201-E01]
// EXPECT: принимает только юнита
#include "dota/generated/abilities/lion.gen.hpp"
#include "dota/ticket.hpp"

void Sam201E59() {
  dota::CNPC me{};
  dota::Order(me).Cast<dota::abilities::LionVoodoo>().Target(dota::WorldPos{});
}
