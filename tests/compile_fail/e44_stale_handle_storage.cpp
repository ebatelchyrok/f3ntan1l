// SAM-183: сырые ручки без поколения (CHero/CNPC/... и Option<...> на них)
// нельзя хранить в полях — после переиспользования индекса они молча
// алиасят чужую сущность. Хранить — dota::Live<T>.
// EXPECT: [SAM183-E03]
#include "dota/entities.hpp"
#include "dota/live.hpp"

struct Sam183StaleState {
  dota::CHero cached;
  fn::Option<dota::CNPC> target;
};

void Sam183E44Stale() { dota::RequireLiveStorage<Sam183StaleState>(); }
