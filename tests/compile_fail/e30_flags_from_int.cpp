// SAM-166: fn::Flags только для enum class, голый int запрещён.
// SAM-166: unscoped enum тоже запрещён (неявно конвертируется в целое).
// EXPECT: [SAM166-E10]
#include "fn/flags.hpp"

#include <cstdint>

enum Sam166PlainMask : uint32_t { Sam166PlainRead = 1u };

void Sam166E30() {
  fn::Flags<int> f{};
  (void)f;
  fn::Flags<Sam166PlainMask> g{};
  (void)g;
}
