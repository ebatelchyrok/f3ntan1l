// SAM-114: вид на чужое хранение как состояние плагина.
// EXPECT: [SAM114-E16]
// EXPECT: [E1215]
#include "dota/human_errors.hpp"

void Sam114E16() { dota::RequirePluginState<fn::Span<int>>(); }
