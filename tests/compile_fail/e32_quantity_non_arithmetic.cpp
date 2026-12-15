// SAM-166: fn::Quantity хранит только арифметику, структура запрещена.
// EXPECT: [SAM166-E02]
#include "fn/units.hpp"

struct Sam166NotArithmetic {};

void Sam166E32() { (void)fn::Quantity<fn::LengthDim, Sam166NotArithmetic>{}; }
