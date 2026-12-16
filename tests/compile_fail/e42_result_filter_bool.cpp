// SAM-184: Result::Filter needs a bool(const T&) predicate; returning the
// value itself instead of a comparison is a compile error with a hint.
// EXPECT: [SAM184-E02]
#include "fn/result.hpp"

void Sam184E42() {
    fn::Result<int, const char*> r = fn::Ok(3);
    auto r2 = r.Filter([](const int& v) { return v; }, [](const int& v) { return "neg"; });
    (void)r2;
}
