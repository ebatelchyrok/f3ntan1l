// SAM-183: Live<T>/Now<T> только для ручек сущностей (конструктор из
// dota::Handle + Id + IsLive). CTree/CRune/CWard/CProjectile уже ручки;
// снимки без entity-Handle (CThinker/CPlayer/CPhysicalItem/трекинг) живут
// по значению и в Live не нуждаются.
// EXPECT: [SAM183-E02]
#include "dota/live.hpp"
#include "dota/world_objects.hpp"

void Sam183E43HandleOnly() {
  dota::Live<dota::CThinker> t;
  (void)t;
}
