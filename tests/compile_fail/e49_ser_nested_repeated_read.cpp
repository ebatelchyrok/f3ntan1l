// SAM-186: read-сторона запрета вложенных repeated (компаньон e45).
// Пишущий путь покрыт e45 (WriteMessage -> [SAM186-E02]); здесь чтение
// (ParseMessage -> ReadValueInto, [SAM186-E02]) обязано упасть той же
// подсказкой: иначе регрессия только в читающем static_assert гейтом
// не ловится.
// EXPECT: [SAM186-E02]
#include "fn/inplace_vec.hpp"
#include "fn/ser.hpp"

#include <cstdint>

struct Sam186E49NestedRead {
  fn::InplaceVec<fn::InplaceVec<int32_t, 4>, 4> nested;
};

void Sam186E49Trigger() {
  const uint8_t buf[64]{};
  fn::ser::Reader r(buf, sizeof(buf));
  Sam186E49NestedRead v{};
  (void)fn::ser::ParseMessage(r, v);
}
