// SAM-184: Option<T&> binds a mutable lvalue only; a temporary is a compile
// error with a hint, not a dangling reference.
// EXPECT: [SAM184-E41]
#include "fn/option.hpp"

void Sam184E41() {
    fn::Option<int&> o(42);
}
