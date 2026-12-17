// SAM-192: dota::Live<T> в состоянии на тик запрещено на этапе компиляции.
// EXPECT: [SAM192-E01]
#include "dota/entities.hpp"
#include "dota/scopes.hpp"

struct Sam192PerTickLive {
  dota::PerTick<dota::Live<dota::CHero>> cache;
};

void Sam192E32() { (void)sizeof(Sam192PerTickLive); }
