# API migration: контексты вместо статиков (SAM-198, план v3 B3-2)

Старое → новое для кодмода (`f3n migrate`). Волна 3 (SAM-216, В3-24)
выполнена: удалены `World::LocalHero/Me/Me<T>/Heroes/Creeps/LaneCreeps/
NeutralCreeps/Towers/Buildings/Couriers/OfClass/ControllableUnits/Snapshot/
EnemyHeroes()`, `World::Trees/TempTrees/Runes/DroppedItems/Thinkers/Wards/
Watchers/LotusPools/WisdomShrines/TwinGates/Tormentors`, `World::detail_q`,
`World::SoA`, `dota::Clocks::Game/Engine/Real`, `Watchdog::SetBudgetUs`
(вместе с вербом), `CEntity::Health/MaxHealth`, `CEntity::GetOwner`,
`CModifier::GetAbility/GetCaster/GetParent/GetName`, `CAbility::IsReady`,
`orders::SubmitAsync`, `draft::Draft::SubmitAsync` и ручная сборка
`orders::OrderBuilder` в плагинах (отмечены «Удалено в В3-24» ниже);
остался ручной остаток — `FrameArena::` → `dota::ScratchScope`, `IsReady()`
(проверка приёмника вручную: `Slot::IsReady` остаётся) и транспортное ядро
`orders::OrderBuilder` под `Submit`/`Draft`/`Ticket::ToBuilder` (трекер —
`docs/sam216_manual_remainder.md`). Гейт удаления —
`python tools/codemod_sam216.py --check` (рецепт `just codemod-216-check`).
Линтер `tools/check/api_names.py` (рецепт `just api-names-check`, шаг CI
«api naming rules (A-25)») проверяет правила A-25 на `sdk/include/dota`.

## Точки входа плагина

| Старое | Новое | Примечание |
|---|---|---|
| `bool OnLoad()` / `void OnUnload()` | `bool OnLoad(InitCtx&)` / `void OnUnload(InitCtx&)` | Init регистрирует (сервисы, конфиг); мир недоступен |
| `void Think(Tick<Think>)`, `Think(Tick, WorldView&)` | `void Think(GameCtx&)` | Мир через `g`, поля шагает хост |
| `void Orders(Tick<Orders>)`, `Orders(Tick, WorldView&)` | `void Orders(GameCtx&)` | Приказы через `g.Orders()` / глаголы |
| ручные `task.Step()` / `task.Cancel()` в тике и `OnUnload` | поля `dota::Script`, `UnitScripts`, `Every`, `Watch`, `HookSub` + `TickFields`/`StopFields` хоста | Обе формы колбэка сразу запрещены (`static_assert`) |

## Мир вместо статиков

| Старое | Новое | Примечание |
|---|---|---|
| `World::LocalHero()` / `World::Me()` | `::dota::Heroes::GetLocal()` | Удалено в В3-24 (кодмод SAM-216) |
| `World::Heroes()` / `Creeps()` / `Towers()` / `Buildings()` / `OfClass()` / `ControllableUnits()` | `::dota::Entities::Heroes()` / `Units()` / `Creeps()` / `dota::q::*` | Удалено в В3-24 (кодмод SAM-216) |
| `World::Trees()` / `Runes()` / `Wards()` / `DroppedItems()` / `Thinkers()` / `Couriers()` / `Watchers()` / `LotusPools()` / `WisdomShrines()` / `TwinGates()` / `Tormentors()` | `::dota::Entities::Couriers()` / `g.Items()` / `g.Runes()` / `dota::q::*` | `Couriers()` удалён в В3-24; остальное — ручной остаток (трекер `docs/sam216_manual_remainder.md`) |
| `World::Snapshot()` / `SnapshotAcquire()` | `SnapshotAcquire()`; чтение — `g.SnapHeroes(snap)` / `SnapUnits` / `SnapCreeps` / `SnapItems` / `SnapRunes` | `World::Snapshot()` удалён в В3-24 (то же тело) |
| `World::SoA()` / `World::EnemyHeroes()` | `dota::q::Heroes()` / `g.Heroes()` | `EnemyHeroes()` удалён в В3-24 (вызовов не было); `SoA` — ручной остаток |
| `Clocks::Game()` | `dota::ctx::Time()` / `GameRules::GetGameTime()` сегодня → `g.Now()` в В3-24 | Игровое время; метод контекста пока не заведён |
| `Clocks::Engine()` / `Clocks::Real()` | `GameRules::GetEngineTime()` / вербы часов пула | Разные часы не смешиваются |
| `FrameArena::AllocSpan<T>()` / `Reset()` / `UsedBytes()` | `dota::ScratchScope` RAII сегодня → `g.Tick().Alloc<T>()` в В3-24 | Арена тика; метод контекста пока не заведён |
| `Watchdog::SetBudgetUs()` | ничего (удалено понятием) | Уже `[[deprecated]]`; бюджет и так игнорируется хостом |
| `Watchdog::LastElapsedUs()` | профайлер / оверлей | Наблюдение, не квота |
| `OrderError::BudgetExhausted`, `OrderGatePolicy::min_budget` | ничего | `B3-24-REMOVE`; лимит частоты — в `Humanizer` |

## Приказы

| Старое | Новое | Примечание |
|---|---|---|
| `orders::OrderBuilder{...}` + `orders::Submit(b)` | `orders::draft::Move/Cast*(...)...Submit()` или глаголы `Live<T>` / `g.Orders()` | Ручная сборка удалена в В3-24 (плагины переведены); struct — транспортное ядро `Submit`/`Draft`/`Ticket` |
| `(void)co_await orders::SubmitAsync(b)` | `co_await ... .Started()` / `.Done()` на `Ticket` | Удалено в В3-24 |
| `draft::D.SubmitAsync()` | `draft::D.Submit()` | Удалено в В3-24 |

## Имена сущностей (A-25)

| Старое | Новое | Примечание |
|---|---|---|
| `GetOwner()` | `Owner()` | Удалено в В3-24 (`CEntity`) |
| `GetAbility()` / `GetCaster()` / `GetParent()` | `Ability()` / `Caster()` / `Parent()` | Удалено в В3-24 (`CModifier`) |
| `GetName()` | `Name()` | Удалено в В3-24 (`CModifier`; у остальных уже есть) |
| `IsReady()` | `Ready()` | Удалено в В3-24 (`CAbility`/`CItem`); `Slot::IsReady` остаётся |
| `Health()` / `MaxHealth()` | `Hp()` / `MaxHp()` | Удалено в В3-24 (`CEntity`; единственные имена — `Hp()`/`MaxHp()`) |
| `GetX()` (прочие геттеры) | `X()` | По одному понятию одно имя; см. линтёр |
| `sdk::` / `nx::` квалификации | `dota::` / `fn::` | `nx::` остаётся тонким алиасом |
| `Mod::`, `legacy::`, `fn::on` | `BuffId` / `HasBuff<>` / `dota::Status` | Удалены; линтёр запрещает (`dota::buffs` — канонический сгенерированный неймспейс, разрешён) |
| `GetItem("...")` / `GetAbility("...")` / `GetModifier("...")` / `Special("...")` | `ItemId` / `AbilityId` / `BuffId` / `SpecialKey` (compile-time `FNV-1a`) | Zero-Magic-Strings; линтёр запрещает |
