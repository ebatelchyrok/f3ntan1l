// SAM-183: Now<T> нельзя хранить в полях — вид протухает в конце тика.
// Ловится прямой Now, Option<Now> (не агрегат — отдельной строкой IsNowTick),
// Now в std::array-члене и во вложенном агрегате.
// EXPECT: [SAM183-E01]
#include "dota/entities.hpp"
#include "dota/live.hpp"

#include <array>

struct Sam183AimCache {
  dota::Now<dota::CHero> target;
  int retries = 0;
};

struct Sam183NestedState {
  Sam183AimCache aim;
};

struct Sam183OptionState {
  fn::Option<dota::Now<dota::CHero>> view;
  int retries = 0;
};

struct Sam183ArrayState {
  std::array<dota::Now<dota::CHero>, 2> slots;
};

void Sam183E42Field() {
  dota::RequireTickLocal<Sam183NestedState>();
  dota::RequireTickLocal<Sam183OptionState>();
  dota::RequireTickLocal<Sam183ArrayState>();
  dota::RequireTickLocal<dota::Now<dota::CHero>[2]>();
}
