// SAM-186: читающая сторона запрета вложенного Option в json (компаньон e47).
// Пишущий путь покрыт e47 (Write -> WriteInto, [SAM186-E03]); здесь чтение
// (Parse -> ParseInto, [SAM186-E03]) обязано упасть той же подсказкой:
// иначе регрессия только в читающем static_assert гейтом не ловится.
// EXPECT: [SAM186-E03]
#include "fn/json.hpp"
#include "fn/option.hpp"

#include <cstdint>

struct Sam186E51NestedOptRead {
  fn::Option<fn::Option<int32_t>> maybe;
};

void Sam186E51Trigger() {
  fn::json::Doc<16, 64> doc;
  (void)doc.Parse("{\"maybe\":null}");
  Sam186E51NestedOptRead v{};
  (void)fn::json::Parse(doc, v);
}
