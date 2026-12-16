// SAM-183: Now<T> нельзя хранить в полях — вид протухает в конце тика.
// Ловится и во вложенном агрегате (brace-зонды detail_live поверх идеи
// fn::reflect, работают и без конструктора по умолчанию).
// EXPECT: [SAM183-E01]
#include "dota/entities.hpp"
#include "dota/live.hpp"

struct Sam183AimCache {
  dota::Now<dota::CHero> target;
  int retries = 0;
};

struct Sam183NestedState {
  Sam183AimCache aim;
};

void Sam183E42Field() { dota::RequireTickLocal<Sam183NestedState>(); }
