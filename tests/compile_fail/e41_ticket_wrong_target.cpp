// SAM-201: юнит-таргетная способность не принимает точку.
// EXPECT: [SAM201-E01]
// EXPECT: принимает только юнита, а передан WorldPos
#include "dota/generated/abilities/lion.gen.hpp"
#include "dota/ticket.hpp"

void Sam201E41() {
  dota::Live<dota::CHero> me{};
  me.Cast<dota::abilities::LionVoodoo>(dota::WorldPos{});
}
