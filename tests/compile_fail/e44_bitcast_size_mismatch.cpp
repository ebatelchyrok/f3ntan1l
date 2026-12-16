// SAM-188: BitCast между типами разного размера запрещён.
// EXPECT: [SAM188-E01]
#include "fn/compat.hpp"

void Sam188E44() { (void)fn::compat::BitCast<uint64_t>(1); }
