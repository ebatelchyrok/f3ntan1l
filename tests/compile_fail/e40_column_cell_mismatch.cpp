// SAM-173: чтение ячейки колонки Armor как int не компилируется —
// проверка типа обязательна на пути чтения (ColumnCell), а не только
// на голом трейте (см. e39).
// EXPECT: [SAM173-E01]
#include "dota/columns.hpp"

float Sam173E40() {
  dota::SoAEntityView v{};
  return dota::ColumnCell<&dota::Unit::Armor, int>(v, 0);
}
