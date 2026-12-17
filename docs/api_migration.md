# API migration: контексты вместо статиков (SAM-198, план v3 B3-2)

Старое → новое для кодмода (`f3n migrate`). Удаление старых имён — в В3-24;
до этого старые формы работают, новые формы предпочтительны. Линтер
`tools/check/api_names.py` (рецепт `just api-names-check`, шаг CI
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
| `World::LocalHero()` / `World::Me()` | `g.Me()` | `GameCtx` из колбэка |
| `World::Heroes()` / `Creeps()` / `Towers()` / `Buildings()` / `OfClass()` / `ControllableUnits()` | `g.Heroes()` / `g.Units()` / `g.Creeps()` / `dota::q::*` | Старое уже `[[deprecated]]`, удаление в В3-24 |
| `World::Trees()` / `Runes()` / `Wards()` / `DroppedItems()` / `Thinkers()` / `Couriers()` / `Watchers()` / `LotusPools()` / `WisdomShrines()` / `TwinGates()` / `Tormentors()` | `g.Items()` / `g.Runes()` / `dota::q::*` | То же |
| `World::Snapshot()` / `SnapshotAcquire()` | получение — пока статик; чтение — `g.SnapHeroes(snap)` / `SnapUnits` / `SnapCreeps` / `SnapItems` / `SnapRunes` | Снимок строит запрос, дальше — методы контекста |
| `World::SoA()` / `World::EnemyHeroes()` | `dota::q::Heroes()` / `g.Heroes()` | Удаление в В3-24 |
| `Clocks::Game()` | `dota::ctx::Time()` / `GameRules::GetGameTime()` сегодня → `g.Now()` в В3-24 | Игровое время; метод контекста пока не заведён |
| `Clocks::Engine()` / `Clocks::Real()` | `GameRules::GetEngineTime()` / вербы часов пула | Разные часы не смешиваются |
| `FrameArena::AllocSpan<T>()` / `Reset()` / `UsedBytes()` | `dota::ScratchScope` RAII сегодня → `g.Tick().Alloc<T>()` в В3-24 | Арена тика; метод контекста пока не заведён |
| `Watchdog::SetBudgetUs()` | ничего (удалено понятием) | Уже `[[deprecated]]`; бюджет и так игнорируется хостом |
| `Watchdog::LastElapsedUs()` | профайлер / оверлей | Наблюдение, не квота |
| `OrderError::BudgetExhausted`, `OrderGatePolicy::min_budget` | ничего | `B3-24-REMOVE`; лимит частоты — в `Humanizer` |

## Приказы

| Старое | Новое | Примечание |
|---|---|---|
| `orders::OrderBuilder{...}` + `orders::Submit(b)` | `orders::draft::Move/Cast*(...)...Submit()` или глаголы `Live<T>` / `g.Orders()` | `OrderBuilder` — `B3-24-REMOVE` |
| `(void)co_await orders::SubmitAsync(b)` | `co_await ... .Started()` / `.Done()` на `Ticket` | `SubmitAsync` — `[[deprecated]]`, удаление в В3-24 |
| `draft::D.SubmitAsync()` | `draft::D.Submit()` | То же |

## Имена сущностей (A-25)

| Старое | Новое | Примечание |
|---|---|---|
| `GetOwner()` | `Owner()` | `CEntity` |
| `GetAbility()` / `GetCaster()` / `GetParent()` | `Ability()` / `Caster()` / `Parent()` | `CModifier` |
| `GetName()` | `Name()` | `CModifier` (у остальных уже есть) |
| `IsReady()` | `Ready()` | `CAbility`; `IsReady` остаётся до В3-24 |
| `Health()` / `MaxHealth()` | `Hp()` / `MaxHp()` | Уже есть; `Health` — долг до В3-24 |
| `GetX()` (прочие геттеры) | `X()` | По одному понятию одно имя; см. линтёр |
| `sdk::` / `nx::` квалификации | `dota::` / `fn::` | `nx::` остаётся тонким алиасом |
| `Mod::`, `legacy::`, `fn::on` | `BuffId` / `HasBuff<>` / `dota::Status` | Удалены; линтёр запрещает (`dota::buffs` — канонический сгенерированный неймспейс, разрешён) |
| `GetItem("...")` / `GetAbility("...")` / `GetModifier("...")` / `Special("...")` | `ItemId` / `AbilityId` / `BuffId` / `SpecialKey` (compile-time `FNV-1a`) | Zero-Magic-Strings; линтёр запрещает |
