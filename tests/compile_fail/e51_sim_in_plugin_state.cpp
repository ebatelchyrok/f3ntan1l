// SAM-190: Sim<T> живёт только внутри ветви — хранить в полях запрещено
// (dota::RequireSimLocal; то же ограничение зонда, что у E01/E03:
// не-агрегаты проверяйте попольно).
// EXPECT: [SAM190-E15]
#include "dota/entities.hpp"
#include "dota/value_kinds.hpp"

void Sam190E51SimState() {
  dota::RequireSimLocal<dota::Sim<dota::CHero>>();
  dota::RequireSimLocal<fn::Option<dota::Sim<dota::CHero>>>();
}
