# Паритет Umbrella API → наш SDK (SAM-63 §4.3, проверяемый чек-лист)

Правило: новых сущностей в шим не добавлять; шим — только инклюды домов
(`sdk/include/dota/umbrella_parity.hpp`). Канон — ниже, реализация живёт
в указанных домах. Каждая строка проверяется двумя машиночитаемыми точками:
`just refgate-check` (гейты G1–G10, G13 — отсутствие удалённого; G12 —
запрет инклюдов шима вне самого шима) и `just test` (полный бинарь
`//tests:fentanyl_sdk_tests`, включая RunSuite40Sam62/63).

| Umbrella-пункт | Наш дом (канон) | Проверено | Решение |
|---|---|---|---|
| trackers::ActiveParticlesInto/Stream, FindParticle(s) | `dota/monitors.hpp` (`dota::trackers`) | дом: `sdk/include/dota/monitors.hpp`; гейт G12 | покрыто |
| trackers::RecentDamage/UnitAnimation/IsAnimating | `dota/monitors.hpp` (`dota::trackers`) | дом: `sdk/include/dota/monitors.hpp`; гейт G12 | покрыто |
| orders::SubmitTagged/IssueTagged/Claim/Release/UnitLeaseGuard | `dota/orders.hpp` | дом: `sdk/include/dota/orders.hpp`; гейт G12 | покрыто |
| orders::IsUnderManualOverride/IsUnitClaimedByOther | `dota/orders.hpp` | дом: `sdk/include/dota/orders.hpp`; гейт G12 | покрыто |
| Humanizer::IsInServerCameraBounds/GetServerCameraPos/GetServerCursorPos/IsSafeTarget/IsSafeToCastOrder/OrdersCanBeCastedThisTick | `dota/human.hpp` (`dota::Humanizer`) | дом: `sdk/include/dota/human.hpp`; гейт G12 | покрыто |
| Camps::AllInto/AllStream/InRadiusInto/InRadiusStream/NearestUnclear, CCampBox, Camp | `dota/world_objects.hpp` | дом: `sdk/include/dota/world_objects.hpp`; гейт G12 | покрыто |
| CustomEntities::GetSpiritBear/GetTempestDouble/GetVengeIllusion/GetTetheredUnit/GetMeepoIndex | `dota/world_objects.hpp` (перегрузки с `CEntity`; базовые — в `dota/query.hpp`) | дом: `sdk/include/dota/world_objects.hpp`; гейт G12 | покрыто |
| lane::WavesInto/WavesStream/PredictClash/MirrorPos | `dota/clash.hpp` | дом: `sdk/include/dota/clash.hpp`; гейт G12 | покрыто |
| CBottle/CPowerTreads/CVambrace/CTierToken/CDrunkenBrawler/CTower + As* | `dota/core_entities.hpp` | дом: `sdk/include/dota/core_entities.hpp`; гейт G12 | покрыто |
| NPC::*/Hero::*/Ability::*/Item::* плоские обёртки | методы `CNPC/CHero/CAbility/CItem` напрямую; тонкие алиасы — в `dota/core_entities.hpp` (`NPC/Hero/Ability/Item`) | дом: `sdk/include/dota/core_entities.hpp`, `sdk/include/dota/entities.hpp`; гейт G12 | покрыто |
| Player::* плоский фасад | тонкий алиас над `Players::*` в `dota/player_economy.hpp` (совместимость, новых алиасов не добавлять) | дом: `sdk/include/dota/player_economy.hpp`; гейт G12 | покрыто (алиас) |
| Engine::SetQuickBuy | `dota/engine_io.hpp` (`dota::Engine`) | дом: `sdk/include/dota/engine_io.hpp`; гейт G12 | покрыто |
| Panorama Enum-перегрузки | `dota/engine_io.hpp` (`dota::Panorama`) | дом: `sdk/include/dota/engine_io.hpp`; гейт G12 | покрыто |
| MiniMap/Chat/GameLocalizer/Localizer | `dota/engine_io.hpp` | дом: `sdk/include/dota/engine_io.hpp`; гейт G12 | покрыто |
| Render-экстры/ClipGuard/AlphaGuard, Particle | `dota/services.hpp` | дом: `sdk/include/dota/services.hpp`; гейт G12 | покрыто |
| `*All()/Waves()/Choices()/GetSelectedUnits()` на shared static span | `*Into(out)` / `*Stream()` варианты рядом | гейт G4 (span) + deprecated-метки в домах | осознанно не делаем (racy под `fn::par`; старые помечены deprecated) |

Открытых пунктов «есть у них, нет у нас» без решений: 0.
Гейт G12 (`tools/refgate/refgate.py`): `#include.*umbrella_parity` запрещён
во всех файлах скоупа (`sdk/include/{dota,fn,sdk}`, `plugins/`); шим
(`sdk/include/dota/umbrella_parity.hpp`) сам себя не инклюдит, allowlist
пуст — ноль инклюдеров проверяется машиной, а не декларацией.
Порядок мержа SAM-62 → SAM-63: #11 (layered_reference) первая, эта ветка
поверх; конфликты разрулены в диффе (пулы `layered_reference.cpp` vs
`sam63_*.cpp` не пересекаются, вызовы SAM-62 мигрированы под канон §4.2,
сьюты RunSuite40Sam62 + RunSuite40Sam63 идут рядом в `just test`).
Зелёный CI — после пуша PR поллера (локальная сборка запрещена правилами
раунда; сьюты проведены в `tests/fentanyl_sdk_tests.cpp::main`).
