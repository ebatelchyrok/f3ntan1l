// SAM-177: у heroes::Lion есть только его способности (FingerOfDeath) и
// предметы через Item<items::Blink>; чужой способности Blink у типа нет.
// EXPECT: [SAM177-E01]
#include "dota/heroes/lion.hpp"
#include "dota/item_aliases.hpp"

void Sam177E41() noexcept {
  ::dota::heroes::Lion lion{};
  // Рабочая поверхность задачи: свои способности и Item<> компилируются.
  (void)lion.FingerOfDeath();
  (void)lion.Item<::dota::items::Blink>();
  // Способности не героя у типа нет: static_assert обязан упасть здесь.
  static_assert(requires { lion.Blink(); },
                "[SAM177-E01] heroes::Lion has no Blink ability");
}
