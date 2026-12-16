// SAM-180: fn::InplaceVec is not copyable, Clone() is explicit.
// EXPECT: deleted
#include "fn/inplace_vec.hpp"

void Sam180E39() {
  fn::InplaceVec<int, 2> a;
  fn::InplaceVec<int, 2> b = a;
}
