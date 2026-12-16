// SAM-188: ToUnderlying принимает только enum.
// EXPECT: [SAM188-E06]
#include "fn/compat.hpp"

void Sam188E49() { (void)fn::compat::ToUnderlying(42); }
