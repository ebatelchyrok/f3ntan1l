// SAM-166: fn::Flags только для enum class, голый int запрещён.
// EXPECT: [SAM166-E10]
#include "fn/flags.hpp"

void Sam166E30() { fn::Flags<int> f{}; (void)f; }
