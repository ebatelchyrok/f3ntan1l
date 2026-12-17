// SAM-114: единица без .units/.seconds для Slider.
// EXPECT: [SAM114-E20]
// EXPECT: [E1219]
#include "dota/human_errors.hpp"

void Sam114E20() { dota::RequireSliderUnit<long long>(); }
