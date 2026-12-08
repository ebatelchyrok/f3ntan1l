# Канон имён SAM-63 §4.2 + реестр миграции GetX (рабочий документ)

> Статус SAM-63: дубли `X()/GetX()` удалены, вызовы мигрированы
> (`starter_script`, `sam68_tinker_farm`, `sam68_ward_tri`, `b2_probe`,
> `example_umbrella`, `tinker_brain`, `layered_reference`, остальные плагины
> `plugins/*.cpp`, комменты `combo/types/farm`, `Team` вместо
> `GetTeamNum`, доки/тесты на `Pos()`); свип мигрированных пар —
> ноль совпадений (машиной: гейт G13 в `tools/refgate/refgate.py`,
> выполняется в `just refgate-check`). Намеренно оставленные `Get*` без
> пары `X` (см. «НЕ трогать») — не дубли и под свип не подпадают.

Канон: чтение состояния — существительное (`Health()`, `Mana()`, `Pos()`),
предикат — `Is/Has/Can`, действие — глагол. `GetX()` удаляется одним
мажорным переходом; правило сосуществования действует в пределах одного
класса (гейт G13 проверяет отсутствие удалённых имён как определений
и вызовов в скоупе `sdk/include/{dota,fn,sdk}` + `plugins/`).

## Пары к миграции (GetX удаляется, вызовы → X)

Все пары ниже — доказанные делегаты (`X() { return GetX(); }`), семантика
идентична; исключение `AttackRange` помечено отдельно.

- `CObject`: `GetHandle` → `Id` (вызовов: 0 — только удалить определение).
- `CEntity`: `GetIndex`→`Index`, `GetKind`→`Kind`, `GetUnitName`→`Name`,
  `GetClassName`→`ClassName`, `GetTeamNum`→`Team`, `GetHealth`→`Health`,
  `GetMaxHealth`→`MaxHealth`, `GetAbsOrigin`→`Pos`.
  Внутренние пользователи в том же классе тоже мигрируют
  (`IsSameTeam/IsEnemy/IsAlly`, `IsHero*`, `HealthPct`, `MissingHealth`,
  `Dist2D/DistanceTo/IsInRange`, `Heroes_InRadius`-вызов в 3115).
- `CAbility`: `GetLevel`→`Level`, `GetCooldown`→`Cooldown`,
  `GetCurrentCharges`→`Charges`, `GetManaCost`→`ManaCost`,
  `GetCastRange`→`CastRange`, `GetCastPoint`→`CastPoint`
  (внутренние: `IsLearned`, `HasCharge`, `CanUpgrade`-путь в core_entities,
  `entities:3267`).
- `CItem`: `GetCurrentCharges`→`Charges`.
- `CNPC`: `GetMana`→`Mana`, `GetMaxMana`→`MaxMana`, `GetMoveSpeed`→`MoveSpeed`,
  `GetAttackRange`→`AttackRange` (**смена типа `int32→Distance` — каждый
  вызов переписывается вручную**: `static_cast<float>(X)` →
  `X.units`, сравнения — напрямую).
- `CModifier`: `GetAuraOwner`→`AuraOwner` (определение в 3049/3054).
- `CAbilityBase` (core_entities.hpp:189): `GetCurrentCharges`→`Charges`
  (внутренний `HasCharge` в 202).
- `core_objects.hpp:465/468`: `GetPlayerCount`→`NumPlayers`
  (вызовы: только тесты 1431, 2105).
- `GameRules` (query.hpp, раунд 1): `GetGameMode`→`Mode` (вызовов вне
  определения: 0 — только удалить определение).

## Неймспейсные пары (не дубли §4.2, правило — внутри класса)

- `Heroes::GetLocal()` vs `World::LocalHero()` — разные скоупы, не
  сосуществование в одном классе: канон обоих мест сохраняется
  (`Heroes::GetLocal` — канон скоупа `Heroes`, совпадает с вербом
  `Heroes_GetLocal`; `World::LocalHero` — канон скоупа `World`).
- `GameRules::GetGameTime/GetDOTATime/GetPing/GetTick` — без пары-существительного,
  grandfathered (не дубли, под G13 не подпадают).

## НЕ трогать (не дубли, несмотря на похожие имена)

- `CAbility::Name()` (локализованный `Option<string_view>`) vs `GetName()`
  (внутреннее имя) — разная семантика. То же для `CItem` (наследник).
- `CItem::GetCost` vs `ItemCost` (второй = max со стоимостью магазина).
- `CEntity::GetOwner` (нет пары `Owner`), `CModifier::GetDuration/GetDieTime/
  GetRemainingTime/GetStackCount/GetName` (пар `Duration/DieTime/...` нет;
  `Remaining/FullDuration` — другие имена и типы).
- `CNPC`: `GetHealthRegen/HealthBarOffset/HullRadius/Base*/Aggression*` —
  пар нет. `GetSecondaryCharges` (`CItem`), `GetOwnerNPC` (`CAbility`) —
  пар нет. `GetHandle`-аналог `HandleRaw` — пара отсутствует, оставить.
- `CHero::GetCurrentLevel/GetAbilityPoints/GetFacetID`, `CPlayer::*` — пар нет.
- `Charges` vs `GetCurrentCharges` считаются дублями (три класса), а
  `NumPlayers/GetPlayerCount` и `AuraOwner/GetAuraOwner` — тоже.

## Протокол миграции (выполнен в дереве, под CI)

На каждую пару: (1) поиск `\.GetX\(\)` по `sdk plugins tests host` —
список исчерпывающий; (2) правки; (3) повторный поиск — ноль совпадений;
(4) счётчик `\.X\(\)` вырос ровно на число перенесённых. Опечатка ловится
шагом 4 (недобор). Затем тело GetX переносится в X, GetX удаляется.
Машинное продолжение протокола — гейт G13 (`just refgate-check`):
удалённое имя не должно появиться ни как определение, ни как вызов.

## Плоские неймспейсы umbrella (удаляются вместе с роспуском)

Вызовы только в тестах: `Bottle::GetRuneType` (4021) → `AsBottle().RuneType()`,
`PowerTreads::GetStat` (4030) → `AsPowerTreads().Stat()`,
`Tower::GetAttackTarget` (4076, 4082) → `AsTower().AttackTarget()`,
`NPC::HasScepter/HasShard` (4091–4092) → методы, `Player::Local` (4103) →
`Players::Local`, `GetPlayerCount` (1431, 2105) → `NumPlayers`.
`Prop<string>` (тесты 9518, 9523) → `TryRead<FieldId>`; `Get<Handle>(Hash)`
(9524) → `low::GetField` / `TryRead`.

## Роспуск umbrella (выполнено — шим только инклюды)

- `trackers` → `monitors.hpp`; `orders` (SubmitTagged/Lease) → `orders.hpp`;
  `Humanizer` → `human.hpp`; `Camps`+`Camp`-алиас → `world_objects.hpp`;
  `CustomEntities` → `world_objects.hpp`; `lane` → `clash.hpp`;
  `CBottle/CPowerTreads/CVambrace/CTierToken/CDrunkenBrawler/CTower` + `As*`
  (объявления уже в классах `entities.hpp`) → `core_entities.hpp`;
  `Engine::SetQuickBuy` → `engine_io.hpp` (`Engine`), `Panorama::` →
  туда же (мерж неймспейсов, сигнатуры не пересекаются);
  `Render`-добавки → `services.hpp` (`Render`), `MiniMap/Chat/GameLocalizer` →
  `engine_io.hpp`, `Particle::` → `services.hpp`.
- После переноса `umbrella_parity.hpp` — только инклюды домов + пометка
  шима; `farm/channel_state/threat/tactical_intelligence` инклюдят дома
  напрямую; `human/dx/map_aware/context` — дроп инклюда (символов оттуда
  не используют; `dx` получает `Chat/MiniMap` через `engine_io.hpp`).
- Гейт G12: запрет `#include.*umbrella_parity` во всём скоупе
  (`sdk/include/{dota,fn,sdk}`, `plugins/`); stale-записи G2/G8a по
  `umbrella_parity.hpp` из `tools/refgate/allowlist.txt` удалены,
  allowlist по этому файлу пуст (см. `tools/check/parity_coverage.md`).

## Low-варианты эталонов (сделано)

Вербы 1:1 в `low.hpp`: `LocalHero`, `HeroesInRadiusInto`, `AbilitiesInto`,
`UnitAlive/UnitDormant/UnitTeam/UnitPos/UnitHealth`, `NpcMana/NpcMaxMana`,
`NpcArmor`, `HullRadius`, `HasState`, `HasModifier`, `ItemById`,
`PredictPos`, `AbilityReady/IsCastable/Cost/Range/CastPoint`, `CreepsInto`,
`Traversable` (GridNav), `PredictHp` (HealthPred), `Offset/OffsetByHash`,
`GetField/SetField`, `EmitOrder/EmitAbilityOrder`, `SnapshotNow`.
Плагины: `sam63_lion_combo_low`, `sam63_farm_assist_low`,
`sam63_map_aware_low`, `sam63_threat_par_low` — только `low::` + `fn::par`
(+ кодоген-ID и канонический мат-хелпер `low::PhysicalDamageMultiplier`
обёрткой над канонической `detail::`-формулой, гейт G10math).
Тесты: `RunSuite40Sam63` в `tests/fentanyl_sdk_tests.cpp` (8 блоков:
core (а/б/в/г) + low (а/б/в/г) на MockWorld, ордера через `MockPopOrders`,
оракулы — те же SDK-вызовы, что потребляет эталон, а не копии его логики).
