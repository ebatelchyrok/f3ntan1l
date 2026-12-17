// SAM-228: sim::World принимает только явные строки (Unit), а не виды
// значений: Live/Now/Snap/Sim без преобразования не компилируются.
// EXPECT: [SAM228-E01]
#include "dota/entities.hpp"
#include "dota/sim.hpp"
#include "dota/value_kinds.hpp"

void Sam228E52SimWorldCtx() {
  dota::sim::World w;
  dota::Live<dota::CHero> live;
  dota::sim::Unit u;
  (void)w.AddUnit(u);
  (void)w.AddUnit(live);
}
