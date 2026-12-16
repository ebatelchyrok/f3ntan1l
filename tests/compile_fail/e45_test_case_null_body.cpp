// SAM-188: кейс с пустым телом — молча пропущенная проверка, не собирается.
// EXPECT: [SAM188-E02]
#include "fn/test.hpp"

void Sam188E45() {
  constexpr auto kBad = fn::test::MakeCase<nullptr>("bad");
  (void)kBad;
}
