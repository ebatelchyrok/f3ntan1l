// SAM-173: тип ячейки колонки Armor — float, чтение как int не компилируется.
// EXPECT: [SAM173-E01]
#include "dota/columns.hpp"

void Sam173E39() {
  constexpr bool ok =
      dota::CheckColumnValue<dota::Column<&dota::Unit::Armor>, int>::kOk;
  (void)ok;
}
