// SAM-187: контексты живут на стеке вызова или в кадре корутины —
// копирование запрещено (copy удалён), хранение в поле невозможно.
// EXPECT: deleted function
#include "dota/context.hpp"

void Sam187CtxNoCopy() {
  dota::ctx::GameCtx a;
  dota::ctx::GameCtx b = a;
}
