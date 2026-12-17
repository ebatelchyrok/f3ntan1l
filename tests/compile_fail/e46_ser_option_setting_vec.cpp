// SAM-186: Setting — прозрачная обёртка (.value пишется напрямую), запрет
// Option<контейнер> обязан видеть сквозь неё: иначе многокадровый repeated
// тихо теряет все элементы кроме последнего.
// EXPECT: [SAM186-E01]
#include "fn/inplace_vec.hpp"
#include "fn/option.hpp"
#include "fn/reflect.hpp"
#include "fn/ser.hpp"

#include <cstdint>

#include <cstdint>

struct Sam186E46SettingVec {
  fn::Option<fn::Setting<fn::InplaceVec<int32_t, 4>, fn::AlwaysPass>> maybe;
};

void Sam186E46Trigger() {
  uint8_t buf[64]{};
  fn::ser::Writer w(buf, sizeof(buf));
  Sam186E46SettingVec v{};
  (void)fn::ser::WriteMessage(w, v);
}
