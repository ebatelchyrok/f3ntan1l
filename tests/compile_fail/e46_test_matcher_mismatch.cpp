// SAM-188: матчер без Describe не подходит к ExpectThat.
// EXPECT: [SAM188-E03]
#include "fn/test.hpp"

struct Sam188NoDescribe {
  bool Matches(int v) const { return v > 0; }
};

void Sam188E46(fn::test::Ctx& ctx) {
  Sam188NoDescribe m{};
  fn::test::ExpectThat(ctx, 1, m);
}
