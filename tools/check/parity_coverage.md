# Паритет Umbrella API → наш SDK (SAM-63 §4.3, проверяемый чек-лист)

Источник: `sdk/include/dota/umbrella_parity.hpp` (шим совместимости).
Правило: новых сущностей в шим не добавлять; канон — ниже.

| Umbrella-пункт | Наш метод (канон) | Решение |
|---|---|---|
| trackers::ActiveParticlesInto/Stream, FindParticle(s) | `dota/monitors.hpp` + `dota/world_objects.hpp` | покрыто |
| trackers::RecentDamage/UnitAnimation/IsAnimating | `dota/monitors.hpp`, `HealthPrediction` | покрыто |
| orders::SubmitTagged/IssueTagged/Claim/Release/UnitLeaseGuard | `dota/orders.hpp` | покрыто |
| orders::IsUnderManualOverride/IsUnitClaimedByOther | `dota/orders.hpp` | покрыто |
| Humanizer::IsInServerCameraBounds/GetServerCameraPos/GetServerCursorPos/IsSafeTarget/IsSafeToCastOrder/OrdersCanBeCastedThisTick | `dota/human.hpp` + `dota/services.hpp` | покрыто |
| Camps::AllInto/AllStream/InRadiusInto/InRadiusStream/NearestUnclear, CCampBox | `dota/query.hpp` (ObjectStream) + `dota/world_objects.hpp` | покрыто |
| CustomEntities::GetSpiritBear/GetTempestDouble/GetVengeIllusion/GetTetheredUnit/GetMeepoIndex | `dota/world_objects.hpp` + `dota/monitors.hpp` | покрыто |
| lane::WavesInto/WavesStream/PredictClash/MirrorPos | `dota/monitors.hpp` + `dota/clash.hpp` | покрыто |
| CBottle/CPowerTreads/CVambrace/CTierToken/CDrunkenBrawler/CTower + As* | generated `abilities/heroes/items` + `dota/core_entities.hpp` | покрыто |
| NPC::*/Hero::*/Ability::*/Item::*/Player::* плоские обёртки | методы `CNPC/CHero/CAbility/CItem/Players` напрямую | покрыто |
| `*All()/Waves()/Choices()/GetSelectedUnits()` на shared static span | `*Into(out)` / `*Stream()` варианты рядом | осознанно не делаем (racy под `fn::par`; старые помечены deprecated) |

Открытых пунктов «есть у них, нет у нас» без решения: 0.
