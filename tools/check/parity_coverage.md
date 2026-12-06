# Паритет Umbrella API → наш SDK (SAM-63 §4.3, проверяемый чек-лист)

Правило: новых сущностей в шим не добавлять; шим — только инклюды домов
(`sdk/include/dota/umbrella_parity.hpp`). Канон — ниже, реализация живёт
в указанных домах.

| Umbrella-пункт | Наш дом (канон) | Решение |
|---|---|---|
| trackers::ActiveParticlesInto/Stream, FindParticle(s) | `dota/monitors.hpp` (`dota::trackers`) | покрыто |
| trackers::RecentDamage/UnitAnimation/IsAnimating | `dota/monitors.hpp` (`dota::trackers`) | покрыто |
| orders::SubmitTagged/IssueTagged/Claim/Release/UnitLeaseGuard | `dota/orders.hpp` | покрыто |
| orders::IsUnderManualOverride/IsUnitClaimedByOther | `dota/orders.hpp` | покрыто |
| Humanizer::IsInServerCameraBounds/GetServerCameraPos/GetServerCursorPos/IsSafeTarget/IsSafeToCastOrder/OrdersCanBeCastedThisTick | `dota/human.hpp` (`dota::Humanizer`) | покрыто |
| Camps::AllInto/AllStream/InRadiusInto/InRadiusStream/NearestUnclear, CCampBox, Camp | `dota/world_objects.hpp` | покрыто |
| CustomEntities::GetSpiritBear/GetTempestDouble/GetVengeIllusion/GetTetheredUnit/GetMeepoIndex | `dota/world_objects.hpp` (перегрузки с `CEntity`; базовые — в `dota/query.hpp`) | покрыто |
| lane::WavesInto/WavesStream/PredictClash/MirrorPos | `dota/clash.hpp` | покрыто |
| CBottle/CPowerTreads/CVambrace/CTierToken/CDrunkenBrawler/CTower + As* | `dota/core_entities.hpp` | покрыто |
| NPC::*/Hero::*/Ability::*/Item::*/Player::* плоские обёртки | методы `CNPC/CHero/CAbility/CItem/Players` напрямую; тонкие алиасы — в `dota/core_entities.hpp` (`NPC/Hero/Ability/Item`), `namespace Player` — в `dota/player_economy.hpp` | покрыто |
| Engine::SetQuickBuy | `dota/engine_io.hpp` (`dota::Engine`) | покрыто |
| Panorama Enum-перегрузки | `dota/engine_io.hpp` (`dota::Panorama`) | покрыто |
| MiniMap/Chat/GameLocalizer/Localizer | `dota/engine_io.hpp` | покрыто |
| Render-экстры/ClipGuard/AlphaGuard, Particle | `dota/services.hpp` | покрыто |
| `*All()/Waves()/Choices()/GetSelectedUnits()` на shared static span | `*Into(out)` / `*Stream()` варианты рядом | осознанно не делаем (racy под `fn::par`; старые помечены deprecated) |

Открытых пунктов «есть у них, нет у нас» без решений: 0.
Гейт: `#include.*umbrella_parity` разрешён только шиму и grandfather-файлам;
`farm/channel_state/threat/tactical_intelligence` инклюдят дома напрямую,
`human/dx/map_aware/context/omni` шим не тянут.
