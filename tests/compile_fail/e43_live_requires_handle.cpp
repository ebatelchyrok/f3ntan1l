// SAM-183: Live<T>/Now<T> только для ручек сущностей (конструктор из
// dota::Handle + Id + IsLive). Abi-снимки (CTree/CRune/CWard/CThinker)
// живут по значению и в Live не нуждаются.
// EXPECT: [SAM183-E02]
#include "dota/live.hpp"
#include "dota/world_objects.hpp"

void Sam183E43HandleOnly() {
  dota::Live<dota::CTree> t;
  (void)t;
}
