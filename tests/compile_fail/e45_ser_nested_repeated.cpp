// SAM-186: бинарный кодек пишет repeated-поля плоскими тегами без длины,
// поэтому вложенные контейнеры стирают границы элементов ([[1,2],[3]]
// читается как [[1],[2],[3]]). Такое поле обязано не компилироваться.
// EXPECT: [SAM186-E02]
#include "fn/inplace_vec.hpp"
#include "fn/ser.hpp"

#include <cstdint>

struct Sam186E45Nested {
  fn::InplaceVec<fn::InplaceVec<int32_t, 4>, 4> nested;
};

void Sam186E45Trigger() {
  uint8_t buf[64]{};
  fn::ser::Writer w(buf, sizeof(buf));
  Sam186E45Nested v{};
  (void)fn::ser::WriteMessage(w, v);
}
