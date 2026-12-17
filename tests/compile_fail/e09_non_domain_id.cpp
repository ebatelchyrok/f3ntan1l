// SAM-114: произвольный тип там, где нужен идентификатор домена.
// EXPECT: [SAM114-E09]
// EXPECT: [E1209]
#include "dota/human_errors.hpp"

void Sam114E09() { dota::RequireDomainId<const char *>(); }
