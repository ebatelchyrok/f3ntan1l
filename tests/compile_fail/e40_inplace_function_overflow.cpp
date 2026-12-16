// SAM-180: fn::InplaceFunction with an oversized capture must not compile.
// EXPECT: Lambda capture exceeds fn::InplaceFn inline buffer
#include "fn/fn_ref.hpp"

void Sam180E40() {
  char big[128] = {};
  fn::InplaceFunction<int(), 32> f = [big]() { return static_cast<int>(big[0]); };
}
