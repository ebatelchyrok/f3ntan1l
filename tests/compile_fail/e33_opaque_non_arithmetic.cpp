// SAM-166: fn::Opaque хранит только арифметику или enum class.
// EXPECT: [SAM166-E20]
#include "fn/opaque.hpp"

struct Sam166OpaqueValue {};
struct Sam166OpaqueTag {};

void Sam166E33() { (void)fn::Opaque<Sam166OpaqueValue, Sam166OpaqueTag>{}; }
