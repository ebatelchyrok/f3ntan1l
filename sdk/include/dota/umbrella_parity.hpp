#pragma once

// DEPRECATED-шим: новых инклюдов сюда нет (держит гейт G12,
// см. tools/check/parity_coverage.md); физическое удаление файла —
// решение владельца (ломает существующие инклюды).
// Тонкий including-шим совместимости (SAM-63 §4.3): роспуск завершён —
// паритет живут в канонических домах + машиночитаемый чек-лист
// tools/check/parity_coverage.md (гейт G12); физическое удаление файла —
// решение владельца (ломает существующие инклюды), здесь зафиксирован
// как шим, а не фасад: новой логики нет, только инклюды.
// Канонические дома (реализация живёт там, сюда нового не добавлять):
//   trackers          -> dota/monitors.hpp
//   orders::*         -> dota/orders.hpp (+ generated/orders_issue.gen.hpp)
//   Humanizer         -> dota/human.hpp
//   CCampBox/Camps/  -> dota/world_objects.hpp
//     Camp/CustomEntities
//   lane              -> dota/clash.hpp
//   CBottle/.../      -> dota/core_entities.hpp
//     CTower + As* + тонкие алиасы (не фасады: прозрачные обёртки над вербами)
//   Player (алиас)    -> dota/player_economy.hpp (+ тело Stream в query.hpp)
//   Engine::SetQuickBuy,
//   Panorama-enum,       -> dota/engine_io.hpp
//   MiniMap/Chat/
//   GameLocalizer
//   Render-экстры,    -> dota/services.hpp
//   Particle
// Новых сущностей сюда не добавлять; новые авторы идут в канонические места.
// Проверяемый чек-лист: tools/check/parity_coverage.md.

#include "dota/clash.hpp"
#include "dota/core_entities.hpp"
#include "dota/engine_io.hpp"
#include "dota/human.hpp"
#include "dota/monitors.hpp"
#include "dota/orders.hpp"
#include "dota/player_economy.hpp"
#include "dota/query.hpp"
#include "dota/services.hpp"
#include "dota/world_objects.hpp"
