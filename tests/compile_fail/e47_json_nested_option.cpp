// SAM-186: Some(None) неотличим от None (оба пишутся отсутствием тега в
// ser и null в json), чтение оставляет старое значение. Вложенный Option
// обязан не компилироваться в обоих кодеках.
// EXPECT: [SAM186-E03]
#include "fn/json.hpp"
#include "fn/option.hpp"
#include "fn/detail/json_writer.hpp"
#include "fn/strbuf.hpp"

#include <cstdint>

struct Sam186E47NestedOpt {
  fn::Option<fn::Option<int32_t>> maybe;
};

void Sam186E47Trigger() {
  fn::StrBuf<64> sb;
  fn::JsonWriter<fn::StrBuf<64>> w(sb);
  Sam186E47NestedOpt v{};
  fn::json::Write(w, v);
}
