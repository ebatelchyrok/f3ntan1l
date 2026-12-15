// SAM-166: Refined отвергает внедиапазонное значение при компиляции.
// EXPECT: [SAM166-E30]
#include "fn/units.hpp"

void Sam166E31() {
  constexpr fn::Level bad = fn::Level::MakeChecked<99>();
  (void)bad;
}
