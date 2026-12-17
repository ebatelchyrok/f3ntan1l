// SAM-186: запрет Option<контейнер> в бинарном кодеке обязан видеть сквозь
// const/volatile Setting (компаньон e46). StripSetting специализируется и на
// const/volatile-квалифицированный Setting, иначе Option<const Setting<Vec>>
// тихо теряет все элементы кроме последнего.
// EXPECT: [SAM186-E01]
#include "fn/inplace_vec.hpp"
#include "fn/option.hpp"
#include "fn/reflect.hpp"
#include "fn/ser.hpp"

#include <cstdint>

struct Sam186E52ConstSettingVec {
  fn::Option<const fn::Setting<fn::InplaceVec<int32_t, 4>, fn::AlwaysPass>> maybe;
};

struct Sam186E52VolatileSettingVec {
  fn::Option<volatile fn::Setting<fn::InplaceVec<int32_t, 4>, fn::AlwaysPass>> maybe;
};

void Sam186E52Trigger() {
  uint8_t buf[64]{};
  fn::ser::Writer w(buf, sizeof(buf));
  Sam186E52ConstSettingVec a{};
  (void)fn::ser::WriteMessage(w, a);
  Sam186E52VolatileSettingVec b{};
  (void)fn::ser::WriteMessage(w, b);
}
