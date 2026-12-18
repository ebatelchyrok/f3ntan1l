// SAM-201: каст неизвестной способности вне уровня.
// EXPECT: [SAM201-E03]
// EXPECT: вне уровня
#include "dota/ticket.hpp"

namespace {
struct FakePassive {
  static constexpr dota::AbilityId kId =
      static_cast<dota::AbilityId>(0xDEADBEEFu);
};
} // namespace

void Sam201E43() {
  dota::Live<dota::CHero> me{};
  dota::CNPC foe{dota::Handle{1}};
  me.Cast<FakePassive>(foe);
}
