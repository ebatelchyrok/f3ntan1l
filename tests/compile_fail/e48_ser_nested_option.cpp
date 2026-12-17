// SAM-186: Some(None) неотличим от None (пустое поле), чтение в
// предзаполненный out оставляет старое значение. Вложенный Option обязан
// не компилироваться (та же потеря есть в json через null).
// EXPECT: [SAM186-E01]
#include "fn/option.hpp"
#include "fn/ser.hpp"

#include <cstdint>

struct Sam186E48NestedOpt {
  fn::Option<fn::Option<int32_t>> maybe;
};

void Sam186E48Trigger() {
  uint8_t buf[64]{};
  fn::ser::Writer w(buf, sizeof(buf));
  Sam186E48NestedOpt v{};
  (void)fn::ser::WriteMessage(w, v);
}
