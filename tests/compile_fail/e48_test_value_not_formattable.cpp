// SAM-188: ExpectEq печатает обе стороны через Format.
// EXPECT: [SAM188-E05]
#include "fn/test.hpp"

struct Sam188Opaque {};

void Sam188E48(fn::test::Ctx& ctx) {
  fn::test::ExpectEq(ctx, Sam188Opaque{}, Sam188Opaque{});
}
