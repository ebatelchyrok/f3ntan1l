// SAM-198: обе формы Think сразу запрещены (молчаливый игнор хуже шума).
// EXPECT: or Think(GameCtx&), not both
#include "dota/plugin.hpp"

namespace sam198e57 {
struct BothForms {
  void Think(dota::Tick<dota::TickPhase::Think>) {}
  void Think(dota::GameCtx &) {}
};
} // namespace sam198e57

void Sam198E57Wire() {
  dota::detail_plugin::WireNewCallbacks(
      static_cast<sam198e57::BothForms *>(nullptr), 0);
}
