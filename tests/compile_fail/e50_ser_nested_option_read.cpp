// SAM-186: read-сторона запрета вложенного Option (компаньон e48).
// Пишущий путь покрыт e48 (WriteMessage -> [SAM186-E01]); здесь чтение
// (ParseMessage -> ReadValueInto, [SAM186-E01]) обязано упасть той же
// подсказкой: иначе регрессия только в читающем static_assert гейтом
// не ловится.
// EXPECT: [SAM186-E01]
#include "fn/option.hpp"
#include "fn/ser.hpp"

#include <cstdint>

struct Sam186E50NestedOptRead {
  fn::Option<fn::Option<int32_t>> maybe;
};

void Sam186E50Trigger() {
  const uint8_t buf[64]{};
  fn::ser::Reader r(buf, sizeof(buf));
  Sam186E50NestedOptRead v{};
  (void)fn::ser::ParseMessage(r, v);
}
