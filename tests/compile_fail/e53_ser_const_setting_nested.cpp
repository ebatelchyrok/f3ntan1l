// SAM-186: запрет Vec<контейнер> в бинарном кодеке обязан видеть сквозь
// const/volatile Setting (компаньон e45). Иначе Vec<const Setting<Vec>>
// стирает границы вложенных элементов ([[1,2],[3]] читается как
// [[1],[2],[3]]).
// EXPECT: [SAM186-E02]
#include "fn/inplace_vec.hpp"
#include "fn/reflect.hpp"
#include "fn/ser.hpp"

#include <cstdint>

struct Sam186E53ConstSettingNested {
  fn::InplaceVec<const fn::Setting<fn::InplaceVec<int32_t, 4>, fn::AlwaysPass>, 4> nested;
};

struct Sam186E53VolatileSettingNested {
  fn::InplaceVec<volatile fn::Setting<fn::InplaceVec<int32_t, 4>, fn::AlwaysPass>, 4> nested;
};

void Sam186E53Trigger() {
  uint8_t buf[128]{};
  fn::ser::Writer w(buf, sizeof(buf));
  Sam186E53ConstSettingNested a{};
  (void)fn::ser::WriteMessage(w, a);
  Sam186E53VolatileSettingNested b{};
  (void)fn::ser::WriteMessage(w, b);
}
