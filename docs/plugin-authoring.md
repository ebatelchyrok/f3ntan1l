# Fentanyl SDK — руководство автора плагинов

Цель: писать плагины Dota 2 на C++20, не зная внутренних `m_fl...`-полей, RVA и устройства Source 2. SDK даёт типизированные доменные объекты, кодогенерируемые ID и безопасные обёртки. Всё, что нужно, уже в `#include <dota/script.hpp>`.

> Статус: SDK активно развивается. Часть live-функций (DX11 overlay, engine-backed ConVar, `.vents_c` map payload) помечена как UNVERIFIED/BLOCKED — см. раздел «Ограничения».

## 1. Быстрый старт — эталон (а): комбо Lion целиком

Три равноправных слоя (SAM-63, поправка владельца): **low** (`dota/low.hpp` —
прямой типизированный доступ: поля get/set, вербы 1:1, хэндлы, оффсеты,
сырые события, `low::EmitOrder`; ничего не прячет), **core** (тонкие доменные
типы: `CHero/CNPC/CAbility/...` — каждая строка разворачивается в low),
**high** (opt-in сахар: `combo/farm/map_aware/threat/dx` — каждая операция
разложима в low, см. комментарий `Low-level эквивалент` в каждом заголовке).
Эталон ниже — core-стиль; ту же логику можно написать целиком на low или
смесью в той же строке — без борьбы с API.

```cpp
#include <dota/omni.hpp>

using namespace dota;

class Sam63LionCombo {
  combo::Sequencer seq_; // POD, живёт в плагине (HotState-compatible)
  Handle cur_target_{};

public:
  void OnUpdate() {
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive())
      return;
    if (auto lion = me.As<heroes::Lion>()) {
      auto enemies =
          ::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant().ExcludeIllusions();
      auto target = enemies.ClosestTo(me);
      if (!target.HasValue())
        return;

      // Пул в порядке приоритета автора: Voodoo -> Impale -> Finger.
      CAbility pool[3] = {
          lion->Voodoo().RawAbility(),
          lion->Impale().RawAbility(),
          lion->FingerOfDeath().RawAbility(),
      };
      // Start — один раз на цель: каждый тик перепланировал бы комбо и вечно
      // стрелял первым шагом, не доходя до Finger.
      if (!seq_.Active() || cur_target_ != target->Id()) {
        seq_.Start(*lion, *target, std::span<const CAbility>(pool, 3));
        cur_target_ = target->Id();
      }
      seq_.Tick(*lion); // один шаг в тик: re-validate + re-aim + cast point
    }
  }
};

DOTA_SCRIPT(Sam63LionCombo)
```

Разбор:

1. `::dota::Heroes::GetLocal()` — локальный герой; `As<heroes::Lion>()` — пусто,
   если вы не на Lion (ноль строк-имён: `HeroId`/`AbilityId` из кодогена).
2. `::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant().ExcludeIllusions()` —
   выборка без ручных перечислений сущностей; `ClosestTo(me)` — цель.
3. Пул — порядок автора; `combo::PlanCombo` внутри `Start` держит ману и
   `JudgeOn`, считает `t_land` по cast point; `Tick` валидирует шаг заново,
   целится предиктом и жмёт `CastOn/CastPosition/CastNoTarget` с приоритетом
   `ComboCast` (Linken — через `combat::TryPopLinkens`).
4. Low-эквивалент шага: `OrderEvent` + `low::EmitOrder` (см. комментарий в
   `plugins/sam63_lion_combo.cpp`); core здесь — обозримая обёртка над ним.

### QoL-стиль: литералы, `As<T>`, natvis

- Единицы — только литералами (`1200_u`, `0.5_s`, `80_ms`, `40_pct`, `200_hp`): конструкторы `Distance{...}`/`Duration{...}` в плагинах не пишите.
- Геройская форма — `if (auto lion = me.As<heroes::Lion>())`: `As<T>` возвращает `fn::Option<T>`, `ValueOr` с пустым героем — прошлый стиль.
- Отладчик: `sdk/fentanyl.natvis` показывает единицы (`150 u`, `1.5 s`), ID-enum'ы по имени, `fn::Option`/`Result`/`Vec`/`StrBuf` — содержимым. Подключите файл рядом с PDB/vcxproj; регенерация — `just gen`, проверка — `just gen-check`.

Остальные эталоны — в `plugins/`: `sam63_farm_assist.cpp` (б, last-hit),
`sam63_map_aware.cpp` (в, backpressure-подписки), `sam63_threat_par.cpp`
(г, par-скоринг по снапшоту). Паритет с Umbrella — в
`tools/check/parity_coverage.md`.

Сборка: положите `.cpp` в `plugins/`, затем `just build` (собирает все плагины) или `just build-plugins`.
В примерах ниже предполагается `using namespace dota;` (или явные `dota::`/`fn::`/`human::`).
Для каждого файла Buck генерирует два таргета:

- `my_plugin_dll` — Direct DLL;
- `my_plugin_obj` — CRT-free COFF `.obj`.

Для hero-only скрипта:

```cpp
class MyHeroScript {
public:
  void OnUpdate(heroes::Lina me); // by value, как во всех plugins/*.cpp
};
DOTA_HERO_SCRIPT(MyHeroScript, heroes::Lina)
```

## 2. Модель мира

Все сущности — **8-байтовые value-типы** (`Handle`) без vtable:

| Тип | Что это |
|---|---|
| `CEntity` | базовая сущность: index, kind, team, health, position, owner |
| `CNPC` | юнит: мана, броня, резисты, способности, предметы, модификаторы |
| `CHero` | герой: уровень, ульт, таланты, фасеты, респаун, `human::` API |
| `CAbility` | способность/активная часть предмета |
| `CItem` | предмет: слот, цена, рецепт, заряды, sell/drop |
| `CModifier` | бафф/дебафф: длительность, стаки, кастер, аура |
| `CTree`, `CRune`, `CWard`, `CPhysicalItem`, `CThinker`, `CCourier` | объекты мира |

Проверка валидности — `if (unit)`. Копирование дешёвое; сохранять обёртки между тиками можно, но сама сущность может исчезнуть (`!unit`).

### Типизированные ID

```cpp
ItemId::Blink
AbilityId::LionFingerOfDeath
BuffId::Modifier_Stunned
HeroId::Lina
UnitClassId::Creep
schema::FieldId::m_eMoveType
```

Все значения — compile-time FNV-1a; строковых доменных вызовов нет.

### Единицы

`Distance`, `Duration`, `Damage`, `Mana`, `Health`, `Gold`, `AngleDeg` + литералы:

```cpp
1200_u   // Distance
0.5_s    // Duration
80_ms
200_hp
```

## 3. Жизненный цикл и события

Хост вызывает только те методы, которые вы объявили (AutoWire):

```cpp
bool OnLoad();
void OnUnload();
void OnUpdate();            // или OnUpdate(float dt)
void OnUpdateEx(float dt);
void OnFrame();
void OnDraw();
void OnGameEnd();

void OnEntityCreate(CEntity);
void OnEntityDestroy(CEntity);
void OnEntityHurt(const EntityHurtEvent&);
void OnEntityKilled(const EntityKilledEvent&);
void OnNpcSpawned(CNPC);
void OnNpcDying(CNPC);
void OnModifierCreate(CNPC, CModifier);
void OnModifierDestroy(CNPC, CModifier);
void OnModifierUpdate(CNPC, CModifier);
void OnUnitInventoryUpdated(CNPC);
void OnTeleportChanged(const monitors::TeleportInfo&, bool started);
void OnRoshanChanged(const monitors::RoshanStatus&);
void OnFocusFire(const monitors::FocusFireAlert&);
void OnFoWCampActivity(monitors::CCamp, CHero, Vector);
void OnLinearProjectileCreate(const monitors::LinearProjectileEvent&);
void OnLinearProjectileDestroy(uint32_t handle_id);
void OnTrackingProjectile(const TrackingProjectile&);
void OnAttackStart(const AttackRecord&);
void OnUnitAnimation(const UnitAnimationState&); // домен §4.1 (Abi — только wire на границе)
void OnUnitAnimationEnd(const UnitAnimationState&);
void OnParticleCreate(const ParticleCreateEvent&);
void OnGameStateChange(Enum::GameState old_st, Enum::GameState new_st);
void OnGameEventEx(const events::GameEventView&); // typed payload views — см. §7
void OnChat(const ChatLineEvent&);
void OnKeyEvent(const KeyEvent&);
```

Правила:

- `OnUpdate`/`OnDraw`/`OnFrame` — **main/render thread**; здесь можно `Order_Submit`, `Menu_*`, `Ui_*`, `Render_*`.
- Worker-задачи (`fn::par`, `fn::spawn`) **не должны** трогать orders/UI/menu/render; только собирать данные, commit — на main tick.
- `OnUnload` обязан быть безопасным: SDK отписывает hooks/menu/net, отменяет jobs по owner-token, но ваши `HotState`-указатели не должны ссылаться на код модуля.
- Спавн (§4.4, тип `dota::SpawnPhase`, а не сноска): `OnEntityCreate`
  приходит в фазе `Spawning` — часть полей ещё пуста, чтения, способные
  отсутствовать, возвращают `fn::Option` (`low::GetField`, `TryRead`, `As<T>`,
  `Pos`/`Health`/`Mana`). Полный доступ — только с onSpawned: `OnNpcSpawned`
  (там сущность уже валидна, `if (unit)` достаточно) либо курсорная подписка
  `events::ListenAs<payload::NpcSpawned::View>`.

## 4. Запросы к миру

```cpp
CHero me = script::Me();
if (!me) return;

for (CHero enemy : ::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant()) {
  // ...
}

for (CNPC creep : ::dota::Entities::LaneCreeps().InRadiusOf(me, 900_u)) {
  // ...
}

auto towers  = ::dota::Entities::Towers();
auto runes   = dota::ctx::g.Runes();
auto camps   = Camps::AllStream();
// Pos() возвращает fn::Option<Vector>: пусто, пока поля позиции нет (см. «Спавн» в §3).
// Деревья/варды — ручной остаток волны: dota::q + Live<>/Snap<> с GameCtx,
// трекер — docs/sam216_manual_remainder.md.
```

Доступны `::dota::Entities::Heroes/Creeps/LaneCreeps/NeutralCreeps/Towers/Buildings/Couriers`, `dota::ctx::g.Runes()/Items()`, `Camps::AllStream()`; объекты без контекстной выборки (варды и др.) — ручной остаток волны, трекер — `docs/sam216_manual_remainder.md`.

`UnitStream` поддерживает range-for, `Size/Empty`, `EnemiesOf/Allies/Alive/NotDormant/ExcludeIllusions/InRadiusOf`.
Для больших выборок используйте **caller-buffer** варианты (`*Into`, `*Stream`, `ArrayView`) — они не используют общий `static`-буфер.

### Позиция, видимость, путь

```cpp
Distance d = me.DistanceTo(target);
// Позиции — fn::Option<Vector>: разворачиваем до вызова (пусто == нет данных).
const Vector here = me.Pos().ValueOr(Vector{});
const Vector there = target.Pos().ValueOr(Vector{});
bool visible = World::IsPointVisible(there, me.Team());
bool los     = World::HasLineOfSight(here, there);
auto path    = GridNav::BuildPath(here, there);
```

## 5. Способности, предметы, модификаторы

```cpp
// Типизированная способность (класс сгенерирован).
// Result-вердикт живёт на CAbility: RawAbility() — та же способность,
// тонкая обёртка 1:1 над вербами (см. поправку о слоях в §1).
auto finger = me.GetAbility<abilities::LionFingerOfDeath>();
if (finger) {
  auto can = finger.RawAbility().CanCast(target);
  if (can.IsOk() && can.Value())
    finger.CastOn(target);
}

// Ультимейт любого героя (здесь уже CAbility)
if (auto ult = me.Ultimate()) {
  auto can = ult.CanCast(target);
  if (can.IsOk() && can.Value())
    ult.CastTarget(target);
}

// Предмет (Item<T> возвращает fn::Option — доступ через ->)
if (auto hex = me.Item(ItemId::Sheepstick)) {
  auto can = hex->RawAbility().CanCast(target);
  if (can.IsOk() && can.Value())
    hex->CastOn(target);
}

// Модификатор
if (me.Has<modifiers::Modifier_Stunned>()) {
  // ...
}
```

Типизированные special-значения:

```cpp
Damage dmg = finger.DamageValue();     // или Special_Damage() как deprecated alias
Duration cd = finger.Cooldown();         // живое оставшееся КД (база CAbilityBase)
Distance range = finger.CastRange();     // живая дальность (база CAbilityBase)
Distance splash = finger.SplashRadius(); // спешл из KV (сгенерирован)
```

`CAbility::CanCast(target)` возвращает `fn::Result<bool, CastError>`; проверяйте `IsOk()`/`Value()`.
Для оценки урона/убийства используйте `damage::EvalDamage`, `damage::TimeToKill`, `play::Fight`.

### Таланты, фасеты, роли

```cpp
auto talents = me.Talents();           // std::span<const AbilityId>
auto t10     = me.TalentAt(10);        // fn::Option<CHero::TalentBranch> (.left/.right — пара тира)
auto facets  = me.Facets();            // std::span<const db::HeroFacetSpec> (name-only спеки)
// Roles()/Complexity() — только на сгенерированном классе героя, не на CHero:
if (auto lina = me.As<heroes::Lina>()) {
  HeroRoles roles = lina->Roles();     // флаги HeroRole из таблиц VPK
  int complexity = lina->Complexity(); // 0..3
  (void)roles;
}
```

### Предметы и рецепты

```cpp
if (auto blink = me.Item(ItemId::BlinkDagger)) {
  Gold cost = blink.Cost();
  auto recipes = blink.Recipes();      // db::RecipeSpec: components[], consumed_mask, recipe_cost
}
```

## 6. Человеческий API (Match/Team/Player)

```cpp
// Match/Objective — только статика (конструктор удалён): human::Match::Id().
uint64_t id = human::Match::Id();
Duration t  = human::Match::Time();

human::Team radiant = human::Match::Radiant();
int score = radiant.Score();
// Players() требует caller-буфер; value-вариант — PlayersValue().
for (dota::CPlayer cp : radiant.PlayersValue()) {
  human::Player p(cp);
  int kills = p.Kills();
  int deaths = p.Deaths();
  Gold gold = p.Gold();
  CHero hero = p.Hero();
}

auto r = human::Objective::Next();  // руна/Рошан/Торментор и т.п.
if (r) { Duration in = r->in; }
```

`CItem::Name()/Description()/IconId()`, `CHero::Name()/Description()`, `CAbility::Name()/Description()` возвращают `fn::Option<std::string_view>`/`fn::Option<Hash32>` с fallback на internal-имя.

Идентичность игрока (Team/SteamID64/bot/HLTV) — отдельный POD-рекорд:

```cpp
dota::CPlayer p = dota::Players::ById(0);
dota::PlayerInfoAbi me = p.Info();                  // или dota::Players::Info(0)
if (me.has_identity) {
  uint32_t name_hash = me.name_hash;               // Hash(display name)
  uint64_t steam_id  = me.xuid;                    // SteamID64
} else {
  // Хост знает только экономику/команду: name_hash/xuid/userid НЕ выдуманы.
  dota::Enum::TeamNum team = me.team;
}
```

`has_identity == false` — штатный fallback (identity-источник недоступен), а не ошибка.
`userid` пока всегда `-1`: верифицированного источника connection-slot в host нет.

Сетевые метрики канала:

```cpp
dota::NetChannelStatsAbi st = dota::Net::GetChannelStats();
if (st.valid) { float ms = st.avg_latency_ms; float loss = st.avg_loss; }
```

Live-источника netchannel в текущей сборке нет: live возвращает `valid == false`
(нули), MockWorld — детерминированный синтетический снимок с `valid == true`.

## 7. Типизированные game events

```cpp
void OnGameEventEx(const events::GameEventView& v) {
  if (v.Id() == events::GameEventId::DotaPlayerKill) {
    auto kill = events::From<events::payload::DotaPlayerKill::View>(v);
    if (auto victim = kill.VictimUserid())
      Log::Info("victim userid");
    if (auto killer = kill.Killer1Userid())
      Log::Info("killer userid");
  }
}
```

Для polling: `events::CopyRecent(span)`, `events::ForEachRecent(fn::Fn<void(events::GameEventView)>)`.
Типы ключей: String→`Hash32`, Bool/Byte/Short/Long/Player→int, Float→float.
Если ключа нет — `fn::Option` пуст; не полагайтесь на конкретное событие в каждом патче.

Подписки без повторов — курсор на подписчика (начинайте с `0`):

```cpp
uint64_t cursor = 0;  // состояние подписки, храните в плагине
void OnUpdate(float) {
  events::Listen(events::GameEventId::DotaPlayerKill, cursor,
                 [&](events::GameEventView v) {
    auto kill = events::From<events::payload::DotaPlayerKill::View>(v);
    // ...
  });
}
```

Каждый вызов отдаёт только события новее курсора и двигает его; два
подписчика с разными курсорами не отбирают события друг у друга. То же через
сырой `events::ListenSince(span, cursor)` — буфер ваш (стек), без TLS.

Типизированные посты — билдеры из `dota/generated/game_event_fire.gen.hpp`
(уже в umbrella, COFF-safe): одно поле на ключ, неуказанные пропускаются.

```cpp
events::fire::DotaPlayerKill::Fire({
    .Bounty = fn::Option<int64_t>{250},
    .VictimUserid = fn::Option<int64_t>{7},
});
```

Пары View/Params на событие всегда согласованы: расхождение ключ-состава
одного артефакта без регенерации второго ломает сборку, а не матч.

## 8. UI

### Retained menu (работает и в COFF)

```cpp
class MyPlugin {
  CMenuSwitch enabled_{};
  CMenuSliderFloat radius_{};

public:
  bool OnLoad() {
    // Menu::Create возвращает CMenuTab; виджеты живут в CMenuGroup.
    // Хэндлы — члены класса: локалки OnLoad не дожили бы до OnUpdate.
    CMenuTab tab = Menu::Create("MyPlugin", "Main", "General");
    CMenuGroup group = tab.CreateGroup("General");
    enabled_ = group.Switch("Enabled", true);
    radius_ = group.SliderDistance("Radius", 900_u, 1200_u, 1200_u);
    return true;
  }

  void OnUpdate(float) {
    if (enabled_.Get()) { /* ... radius_.Get() ... */ }
  }
};
```

Поддерживаются `Switch`, `Slider`, `SliderFloat`, `Combo`, `MultiSelect`, `PriorityList`, `ColorPicker`, `KeyBind`, `Text`, `Button`.
Настройки сохраняются через `Config::Save("default")` / `Config::Load("default")`.

### Immediate `dota::ui` (COFF-safe)

```cpp
class MyPluginUi {
  bool enabled_ = false;
  float radius_ = 1200.0f;

public:
  void OnDraw() {
    if (auto w = ui::Window("My Plugin")) {
      ui::Text("Hello");
      if (ui::Button("Go").pressed) { /* ... */ }
      ui::Checkbox("Enabled", enabled_);
      ui::SliderFloat("Radius", &radius_, 100.0f, 2000.0f);
      if (ui::TreeNode("Advanced")) {
        ui::Text("...");
        ui::TreePop();
      }
    }
  }
};
```

`ui::Window/Child/Tree/StyleColor/StyleVar/Table` — RAII. Не вызывайте `Ui_*` вне `OnDraw`/`OnFrame`; вне кадра это no-op.

### Host ImGui

Host-DLL владеет ImGui v1.93.0 и DX11/headless backend. Внешний loader может вызвать:

```cpp
FentanylImGui_Init(swapchain, hwnd);
FentanylImGui_NewFrame();
FentanylDraw();          // публикует OnDraw
FentanylImGui_Render();
FentanylImGui_WndProc(hwnd, msg, w, l);
FentanylImGui_Shutdown();
```

Live DXGI Present/WndProc путь в репозитории не проверялся end-to-end — см. ограничения.

## 9. Async / parallel

### Data-parallel

```cpp
std::array<float, 64> scores{};
auto Evaluate = [](const CNPC &e) { return e.CurrentHealth(); };
fn::par::par_for(enemies.Size(), [&](size_t i) {
  scores[i] = Evaluate(enemies[i]); // только чтение, disjoint slots
});
```

`par_map`, `par_reduce` (ordered, deterministic), `par_find` (min index), `par_any`.
Не мутируйте общие объекты из worker-потока; результат применяйте на main tick.
Правило SAM-84: сущности (`CEntity`/`CNPC`/`CHero`/спешлы, чтения schema-полей) —
только из игрового потока, нарушение ловит `dota::jobs::assert_main_thread`
(FN_ASSERT хоста). С воркера читайте колонки `SnapshotView`.
Для коротких критических секций — `fn::SpinLock` (= `fn::Mutex`, без CRT),
однократная инициализация — `fn::Once`; backoff уступают пулу через хост-верб
`Jobs_YieldNow`. Канонический возврат результата в игровой поток через корутину:

```cpp
// Пул считает, игровой тик забирает: commit — только на main tick.
// Скоринг и применение — код автора (объявления ради компилируемости).
struct Snap {}; // снимок мира автора: воркер только читает
float EvalSnapshot(const Snap& snap); // скоринг автора
void ApplyOnTick(float v); // применение на игровом потоке
Snap snap{}; // контекст автора
auto h = fn::spawn([snap] { return EvalSnapshot(snap); }); // pool
t.Spawn([h = std::move(h)]() mutable {                  // game thread
  if (auto r = h.TryJoin())   // Option<Result<T>>: пусто = ещё не готово
    if (r->IsOk())            // Err = отменено/упало: коммитить нечего
      ApplyOnTick(std::move(r->Value()));
});
// или senders-пайплайн: Just() | ContinuesOn(WorkerPool()) | Then(work)
//   | ContinuesOn(GameTick()) | Then(done) — await из dota::Task.
```
При выгрузке висящие задачи отменяются `Jobs_CancelByOwner` + sweep'ом трекера
в OnUnload-пути; `Join/JoinAll` — только вне main thread.

### Structured async

```cpp
auto h = fn::spawn([] { /* background */ return 42; });
// ... позже, НЕ на main thread:
auto r = h.Join(50_ms);
```

`fn::JoinHandle`, `fn::Scope`, `fn::spawn`, `fn::StopSource/StopToken`.
`Join/JoinAll` нельзя на main thread; `GameTick`-sender требует работающий tick pump.
При unload `OnUnload`/owner-token отменяет задачи; не держите в `HotState` указатели на код/задачи.

### Ошибки и таймауты

`fn::Result<T, E>`, `fn::Option<T>`; `SyncWaitTimeout(sender, Duration)`; `ExecError::Timeout`.
Старый `SyncWait` ограничен и deprecated.

### Отказ spawn/lane_submit: `RejectReason` (SAM-121)

`Jobs_Spawn`/`Jobs_LaneSubmit` возвращают `kInvalidJob` (0) при отказе —
причину отдаёт верб `Jobs_LastRejectReason() -> uint8_t` (`dota::RejectReason`:
`None`/`Busy`/`Expired`/`NoPool`/`BadDesc`). Значение — на поток вызывающего
(хост хранит его в своём TLS; `thread_local` в COFF запрещён, читать — только
через верб). Слои как обычно: low-level — прямое чтение
`CoreApiTable->Jobs_LastRejectReason` с проверкой на `nullptr` (без верба,
старый хост — считать `None`, плагин работает без изменений);
`dota::jobs::ll::last_reject_reason()`; core — `dota::jobs::last_reject_reason()`
(та же развёртка, ноль скрытого состояния). `Busy` — превышен лимит задач в
очереди на owner и полосу (конфиг хоста, вес плагина задаёт владелец хоста);
`Expired` — дедлайн задачи уже прошёл (задача не ставилась и не исполнялась).

## 10. COFF: что можно и нельзя

`.obj`/`.coff` — **без CRT/STL**:

- Разрешено: `fn::Vec`, `SmallVec`, `StrBuf`, `FlatMap`, `RingBuffer`, `Option`, `Result`, `Variant`, `Defer`, `ArrayView`, `fn::par`, `dota::`/`sdk::` заголовки. Из `std` — только header-only без externals: `<type_traits> <utility> <limits> <cstddef> <cstdint> <span> <array> <string_view> <atomic> <optional> <tuple> <iterator> <ranges> <coroutine> <memory> <initializer_list> <cstring> <new>` (полный перечень того, что уже включают `fn/*.hpp`; всё остальное — через аудит externals, см. ниже).
- Запрещено: `std::vector/string/function/unordered_map`, `new/delete` без shim, исключения, RTTI, `dynamic_cast`, `typeid`, `thread_local`, `static` с нетривиальным конструктором, `__CxxFrameHandler4`, `<cmath> <cstdio> <algorithm> <random> <iostream>` в COFF-коде (замены: `fn/math.hpp`, `StrBuf`, `fn/algo.hpp`, `fn/rand.hpp`).
- Нет TLS: не используйте `thread_local`; SDK-хелперы, возвращающие `span`, используют caller-buffer варианты.
- Плагин получает **свой** `CoreApiTable` с capability-маской и quota; `kCurrentApiVersion` проверяется.
- `.CRT$XCU` не исполняется: никакой динамической инициализации. Глобалы — только `constexpr`/`constinit` без побочных эффектов (ненулевой `.CRT$XCU` аудит отклонит). Состояние тика — в членах объекта плагина, между перезагрузками — в `HotState<T>`/`Storage::Set/Get`.
- Строки/имена — только `Hash32`/`FNV`, не держите `const char*` из чужих таблиц.

Если COFF-модуль не загружается: проверьте `verify`/`CoffAuditBuffer`, whitelist внешних символов, TLS/exception-секции, quota.

### Пакет `.f3p`, манифест и права (SAM-175, plan_v3 K-03/K-08/K-18)

Голый COFF — только образ. Пользователю поставляется пакет `.f3p` (zip с
фиксированной структурой): `plugin.obj`, `.f3n.manifest`, `meta/`, `sig`
обязательны; `rules/`, `tables/`, `locale/`, `assets/`, `CHANGELOG.md` —
по желанию. Сборка и проверка — библиотекой `tools/f3p.py` (`pack`/`verify`/
`unpack`; CLI `f3n pack` — волна 4). Проверка идёт в порядке: версия формата
первой (неизвестная — `F3P_01`), затем структура (`F3P_02`), хеши файлов и
пакета (`F3P_03`), имена прав (`F3P_04`), форма манифеста (`F3P_05`).

Совместимость пакета (SAM-237, `tools/formats.py`): версия формата одна на
весь выпуск; пакет из будущего отклоняется до установки с текстом, что
делать (обновить f3ntan1l или взять сборку под свою версию) и как
откатиться (установленный плагин не тронут). Переупаковка старого пакета в
текущий формат — `migrate`: проверка; пакет текущего формата уже актуален
(без перезаписи и бэкапа), пакет из будущего отклоняется до установки.

Манифест — один `constexpr` на все формы плагина; хост читает два `uint64`
без выполнения кода:

```cpp
#include <fn/manifest.hpp>

inline constexpr fn::Manifest kPluginManifest{
    "my-plugin", {1, 0, 0}, fn::kModeAny, "Net>=29.1",
    dota::coff::kCapDraw | dota::coff::kCapServices, // нужно
    dota::coff::kCapServices,                        // из них необязательно
    ""};
DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = kPluginManifest.caps_required;
DOTA_EXPORT_ATTR const uint64_t DotaPluginCapsOptional =
    kPluginManifest.caps_optional;
```

`caps_optional` — подмножество `caps_required`: права, без которых плагин
работает в сокращённом режиме (пользователь вправе их не выдать). Чужой бит
или `optional` вне `required` — ошибка загрузки `E1019` с текстом, а не
тихий игнор. Проверка при импорте: глагол без выданного права даёт `nullptr`
и причину `E1007` с именем права (проверяйте верб на `nullptr` в `OnLoad`:
обязательное право — `return false`, необязательное — сокращённый режим).
Открытие handle сервисов (`Service_Register`/`Service_Query`, в т.ч.
версионные) требует `kCapServices`.

Карточка прав (показывается пользователю при установке):

| Право | Простыми словами | По умолчанию |
|---|---|---|
| `kCapOrders` | отдавать ордеры своему герою и своим юнитам | да |
| `kCapDraw` | рисовать в оверлее | да |
| `kCapFiles` | свои файлы в папке плагина | да |
| `kCapServices` | экспортировать сервисы другим плагинам | нет |
| `kCapNet` | сеть | да (наследие; отдельно спрашивается) |
| `kCapUserOrders` | видеть и менять ордеры пользователя | нет |
| `kCapIntercept` | ставить мидлвари на чужие глаголы и события (подписки сверх своих тиков/отрисовки, публикация событий) | нет (свои тики/отрисовка идут без него) |
| `kCapOverride` | перебивать действия других плагинов | нет |
| `kCapRaw` | сырая память и хуки движка (эксперт, `dota::raw`) | нет, только dev |

Доверие к пакетам — три уровня: подпись ключом проекта, подпись известным
автору ключом, только хеш (предупреждение + явное согласие). Подписи —
настоящий ed25519 (`tools/f3n_keys.py`, stdlib): `f3n keygen` создаёт ключ,
`f3n pack --sign-key` подписывает, `verify` даёт `catalog`/`local` только при
проверенной подписи из ключницы; без неё пакет `unsigned`, а заявленные
`key_id` показываются как НЕПРОВЕРЕННЫЕ (`unverified_signatures`):
самопровозглашённый ключ проекту не верит, перепакованная подделка
опознаётся как unsigned. Отозванный ключ отклоняется (`F3P_05`).
Установка — `f3n install/update/rollback`, каталог — статический индекс
(`docs/catalog.md`): из каталога только подписанные, локальные без подписи —
с `--allow-unsigned`. JSON-карточка прав
сверяется с экспортами образа (`DotaPluginCaps`/`DotaPluginCapsOptional`):
заниженная карточка — отказ `F3P_05`. Хост грузит распакованный `plugin.obj`
(как голый COFF) — установщик распаковывает `.f3p` перед загрузкой. Цепочка
«pack → verify → unpack → LoadPluginEx → tick/draw → unload» выполняется
целиком командой `python tools/f3p.py --roundtrip --obj <plugin.obj>
--host-dll <host.dll>` (шаг `just test` в CI): карточка прав выводится из
самого образа, распакованные байты сверяются с исходными, затем грузится
именно распакованная копия. Пакетные инварианты без хоста покрывает
`tools/f3p.py --self-test` (коды ошибок, байт-идентичность, сверка прав образа
и JSON), отказ в праве и сокращённый режим при необязательном праве — сьют
SAM-175 (проверяет и import gate, и сырое поле копии таблицы). Хеш защищает
от повреждения пакета, подпись говорит, кто его собрал. Честная граница:
подпись и изоляция защищают от сбоев и подмены, но не от злого кода внутри
подписанного пакета — поэтому права показываются всегда, даже для подписанных.

## 11. Hot reload, config, storage

```cpp
struct MyState { int counter = 0; };
dota::HotState<MyState> state{"myplugin.state"};

bool OnLoad() { state->counter++; return true; }
```

`HotState<T>` переживает reload, если `T` trivially copyable и не содержит указателей/хуков.
`Config::Save/Load(profile)` сохраняет menu-виджеты; `Storage::Set/Get` — произвольные бинарные данные.
`OnUnload` должен очистить всё, что не RAII: jobs, menu-колбэки, net-перехваты, панорамы.

Hot reload: `FentanylSetHotReload(true)`, `FentanylPollHotReload()`, `FentanylReloadPlugin(path)`.
При изменении `.obj`/`.coff` host выполняет транзакцию K-10 из шести шагов (шаг — запись `CoreEvent::Reload` в журнале ядра; шаги журналются по завершении); `python3 tools/f3n_watch.py --src <build.obj> --dest <watch.obj>` держит watch-путь свежим. Состояние — `dota::reload::StashStateVersioned`/`RestoreMigrated` (`fn::Migrator` между версиями схемы, несовместимая ветвь — `DecideBranchFate` → пересчёт с той же основы; класс с `kStateVersion`, но без `cfg`, сташится автоматически). Откат: сбой до выгрузки старого поколения (чтение, парсинг, аудит, staging-проба map/entry/манифестов) оставляет его нетронутым; сбой загрузки нового образа после выгрузки перезагружает старое поколение inplace из сохранённых в памяти байтов со снапшотом state-блоба (журнал `Rollback`), слот при этом никогда не стирается. Первый тик нового поколения — trial с приглушёнными ордер-вербами (`Switch` — при промоушене в `Running`, `Trial` — когда мьют снят). Несовместимое состояние (`kNoRoute`/`kFieldMismatch` с именем поля) отказывает entry: хост откатывается вместо старта с нулей. Состояние при этом не теряется: блоб принадлежит хосту, а не выгруженному образу.

## 12. Встроенные модули хоста (built-in)

Помимо плагинов у хоста есть **встроенные модули** — обычный исходник, слинкованный в
`fentanyl_host.dll` (`host/src/builtin/*.cpp`). Это не плагин и не COFF: нет PE-образа,
нет `LoadLibrary`, нет регистрации и нет hot reload — состав фиксирован на этапе
компиляции в `host/src/builtin/registry.hpp` (`kDescriptors`).

Добавление модуля: новый `.cpp` с четырьмя точками входа (`init/tick/draw/unload`, все
`noexcept`) и одна строка в `kDescriptors`. Порядок строк — порядок tick/draw, выгрузка
идёт в обратном порядке. Функции берутся по адресу на этапе линковки, имена служат
только для диагностики.

Жизненный цикл (вызывает `host/src/dllmain.cpp`):

| Точка | Момент |
|---|---|
| `InitializeAll` | `DLL_PROCESS_ATTACH`, до первого тика; под loader lock |
| `TickAll` | каждый игровой тик, после `SchemaBridge::BeginTick` |
| `DrawAll` | каждый кадр, после публикации `OnDraw` (рисует поверх плагинов) |
| `ShutdownAll` | `FentanylShutdownHost()` и `DLL_PROCESS_DETACH`; идемпотентно |

Ограничения для кода builtin:

- `init` не грузит модули, не создаёт потоки и не блокируется; вернув `false`, модуль
  остаётся неактивным и больше не получает tick/draw/unload.
- Ни один колбэк (`init/tick/draw/unload`) не вызывает API реестра
  (`InitializeAll/TickAll/DrawAll/ShutdownAll/IsInitialized/GetRegistryStats`):
  диспетчеризация держит нерекурсивный мьютекс, повторный захват — дедлок.
- Ошибка инициализации не фатальна: хост пишет диагностику в `OutputDebugStringA` и
  продолжает работу, а отказавший модуль просто остаётся неактивным.
- Attach/detach идут под loader lock: не вызывайте `LoadLibrary` и другие ожидания
  loader lock из колбэков; detach-путь `ShutdownAll` — best-effort и не должен ждать
  другой поток, который уже держит мьютекс реестра.

Встроенные модули не видны плагинам, не участвуют в COFF-аудите и квотах — это
внутренний механизм хоста, а не публичный ABI.

## 13. Диагностика и проверка

- `Log::Info/Warn/Error` (host-only строки в лог).
- `Recorder_Log`/`Recorder_GetRecent` — flight recorder.
- `Profiler`/`ScopedZone`.
- `just build`, `just test`, `just verify` (COFF audit + hygiene + tests).
- `python .agents/skills/fentanyl-sdk-engineering/scripts/verify_sdk_production.py`.
- `just codegen-rs-check` (cue + rust render + parity, детерминизм кодогена).

## 14. Анти-паттерны («как не надо» — запреты AGENTS.md)

Нарушение любого пункта ломает COFF-аудит, `just verify` или refgate-гейты
CI. В скобках — раздел AGENTS.md.

1. **Не** хардкодьте RVA/смещения полей/индексы vtable (`0x...`, `+ 0x10`,
   сырые сдвиги указателей) (§2). Адреса — только через PE-паттерны и
   кэшируемый `SchemaSystem_001` (`Hash32 -> offset`).
2. **Не** вводите магические числа механики и строковые доменные вызовы
   (`GetItem("...")`, `GetAbility("...")`, `GetModifier("...")`,
   `Special("...")`) (§2). Сущности — только compile-time FNV-1a enum-ID
   (`ItemId`, `AbilityId`, `BuffId`, `HeroId`), числа — типизированные
   литералы (`1200_u`, `0.5_s`) и `static constexpr` конфиги.
3. **Не** тащите `std::`-контейнеры с дефолтным аллокатором
   (`std::vector/string/unordered_map/function`), исключения
   (`throw`/`try`/`catch`), RTTI (`dynamic_cast`/`typeid`) в `sdk/include`
   и `plugins` (§3). Замены: `fn::Vec/SmallVec/StrBuf/FlatMap/RingBuffer/
   Option/Result`, `fn::Defer`, `co_await`, `operator|`, `fn::Variant +
   Match`. Новому коду — только `dota::`/`fn::`, `sdk::`/`nx::` — legacy.
4. **Не** вводите синтаксические пользовательские макросы
   (`FN_TRY`, `FN_LET`, `FN_DEFER`, скоуп-гарды) (§5). Разрешены только
   ABI-реестр `DOTA_SDK_API_TABLE(X)`, экспортные/TLS атрибуты и
   `FN_ASSERT`.
5. **Не** вызывайте `Order_Submit`/`Ui_*`/`Menu_*`/`Render_*` из
   worker-потока (§3 приказано выше: orders/UI только на main/render
   thread); worker собирает данные, коммит — на main tick.
6. **Не** храните `std::span`/`const char*` после вызова query — используйте
   `Into`/value и caller-buffer варианты (общий `static`-буфер
   перезатирается).
7. **Не** джойните задачи на main thread; `Join` — только вне main
   (иначе спин игрового потока, ловится `FN_ASSERT`).
8. **Не** используйте `thread_local` в COFF/плагинах (нет TLS);
   per-thread состояние — через вербы (`Jobs_LastRejectReason`) и env.
9. **Не** заводите динамическую инициализацию (глобалы с нетривиальным
   ctor, function-local `static` с сайд-эффектом): `.CRT$XCU` не исполняется,
   состояние тика — в членах плагина, между reload — `HotState<T>`/Storage.
10. **Не** нарушайте правило 8 байт: обёртки сущностей — тривиально
    копируемые value-типы без vtable (§4); сильные единицы сравниваются
    только однотипно (`Distance <=> Distance`), `operator==(T)` — `= default`
    при наличии `friend operator==(T, float)`.
11. **Не** расширяйте ABI в обход реестра: только append-only в конец
    `DOTA_SDK_API_TABLE(X)` в `dota/detail/bridge_def.hpp` + инкремент
    `kCurrentApiVersion` (§4).
12. **Не** полагайтесь на live DXGI/ConVar/`.vents_c` данные без проверки:
    часть помечена UNVERIFIED/BLOCKED (см. «Ограничения» ниже).

## 15. Шпаргалка

| Задача | API |
|---|---|
| локальный герой | `script::Me()` |
| враги рядом | `::dota::Entities::Heroes().EnemiesOf(me).InRadiusOf(me, r)` |
| крипы/башни | `::dota::Entities::LaneCreeps()`, `::dota::Entities::Towers()` |
| руны | `dota::ctx::g.Runes()` |
| варды/деревья | ручной остаток волны (см. §4 выше) |
| способность | `me.GetAbility<abilities::X>()`, `me.Ultimate()` |
| предмет | `me.Item(ItemId::X)`, `CItem::Cost()` |
| каст | `ability.CanCast(t)`, `ability.CastOn(t)` |
| урон/убийство | `damage::EvalDamage`, `damage::TimeToKill`, `play::Fight` |
| ластхит/фарм | `farm::BestLastHit`, `farm::SafeFarmSpot` |
| комбо | `combo::PlanCombo`, `combo::CommitCombo` |
| угроза/ретрит | `threat::EvalThreat`, `threat::ShouldRetreat` |
| таргетинг | `targeting::BestTarget` |
| сейв/диспел | `save_select::BestSaveFor`, `save_select::BestDispel` |
| канал | `channel::GateChannel` |
| карта | `map_aware::PathDanger`, `map_aware::WardSpot`, `map_aware::NextObjective` |
| команды | `me.MoveTo`, `me.Attack`, `me.Stop` |
| магазин | `Shop::CanPurchase`, `Shop::Purchase`, `human::Player::Buyback` |
| меню | `Menu::Create`, `Config::Save/Load` |
| UI | `dota::ui::Window/Text/Button/...` |
| события | `On*`, `events::payload::<Event>::View` |
| параллельно | `fn::par::par_for/par_reduce/par_find` |
| hot reload | `fn::HotState<T>`, `FentanylSetHotReload` |

## 16. Opt-in сахар: pred / temporal / draft (SAM-75)

Строго opt-in high-слой: каждая строка разложима до core/low эквивалента в
той же строке логики; low/core не кастрируются. Состояние — только явными
членами скрипта (HotState-compatible POD), без `static`, аллокаций,
исключений и новых ABI-вербов. Эталон рядом: `plugins/sam75_sugar_reference.cpp`
(сахар + core-версия той же логики).

Условия и скоринг выражением (`dota/pred.hpp`, `using namespace dota::pred`):

```cpp
auto target = Enemies(me, 1200_u)
    .Where(alive && visible && !magic_immune
           && hp_pct < 40_pct && dist(me) < 900_u)
    .MinBy(dist(me) / 1200_u + hp_pct);
```

`alive/visible/magic_immune/...` — чтение core-методов (`IsAlive`,
`!IsDormant`, `IsMagicImmune`, ...); `hp_pct` — `Percent` через
`Percent::FromRatio(HealthPct())`; сравнения только same-kind
(`hp_pct < 900_u` не компилируется); скор — float, веса пишет автор, `threat`
вне скоупа (per-unit threat-сервиса в SDK нет). Лямбды в `Where/BestBy`
продолжают работать, то же выражение работает в `.par()`-цепочке.

Темпоральное состояние (`fn/temporal.hpp`, часы — те же, что у `fn::Sleeper`):

```cpp
fn::Hysteresis retreat{35_pct, 55_pct}; // член скрипта, не temporary
fn::Edge danger_edge;
fn::Latch<CHero> lock{2.0_s};
bool near = false;         // контекст тика: враг рядом или нет
float hp_pct_of_me = 1.0f; // контекст тика: наше здоровье [0, 1]

if (danger_edge.Rising(near > 0)) { /* фронт, первый вызов молчит */ }
if (retreat.Update(hp_pct_of_me)) { /* отступление без флипа */ }
auto held = lock.Hold(pick, alive && visible); // держать, пока живо и видно
```

Фабрики ордеров (`orders::draft::`, тот же `OrderBuilder` + `Submit`):

```cpp
orders::draft::CastNoTarget(me, phase)
    .Priority<Enum::OrderPriority::InstantPhase>()
    .Tag(orders::OrderTag{.module = 7, .seq = 1}) // метка автора
    .Ttl(300_ms)
    .Submit();
orders::draft::Move(me, pos).Queue().Submit(); // sync-терминал
```

`Draft<Kind>` содержит только допустимые поля (`CastNoTarget(...).Target(x)`
не компилируется); `Submit` — существующий транспорт
`Orders_SubmitTagged` (именованный async-терминал удалён в В3-24, см. A-26).
Короткие имена `CastTarget/.../Stop` заняты
сгенерированными хелперами, поэтому фабрики — в `orders::draft::`
(прогон кодогена — отдельным шагом владельца).

### Выдача ордеров: `OrderOpts` и методы юнита (SAM-134)

Канонический путь — именованные опции поверх транспорта `Orders_SubmitTagged`:

```cpp
orders::MoveToPosition(me, pos, orders::OrderOpts{.queue = true});
me.AttackTarget(creep, orders::OrderOpts{.prio = Enum::OrderPriority::ComboCast});
me.Hold(orders::OrderOpts{});
```

Дефолты без `OrderOpts` — из IR: `OrbwalkMove` у перемещения, `StandardCast`
у остальных, dedup 50 мс, без очереди; `{.queue = true}` их сохраняет.
Старые позиционные хвосты и `orders::MoveTo` — `[[deprecated]]`, но собираются
(частичный хвост `X(issuer, args, tag)` тоже). Безабилочные ордера — методы
`CNPC` (`MoveTo`, `AttackTarget`, `Hold`, `Stop(OrderOpts)` и другие);
голые `Stop()`/`Taunt()`/`Continue()` — легаси-форма на `Order_Submit`.
Ордера со способностью — только free-хелперы с `CAbility` (касты — в SAM-6).

## 17. Opt-in сахар: выбор по скору / подтверждение / fog-итерация / меню (SAM-76)

Тот же контракт, что у §16: opt-in high-слой, каждая строка разложима в
core/low, состояние — только членами скрипта. Эталон рядом:
`plugins/sam76_sugar_reference.cpp` (сахар + core-версия той же логики).

| Сахар | Во что разворачивается | Когда НЕ использовать |
|---|---|---|
| `fn::MaxOf/MinOf(span, score)` (`fn/algo.hpp`) — argmax/argmin по скору, пустой спан → `nullptr`, NaN скипается, ничья → первый | ручной best-цикл (`starter_script.cpp:59-66`); индексные `MinElement/MaxElement` — только `operator<`, пустой спан у них даёт индекс 0 | скор уже считается `UnitStream::BestBy/MinBy` (не плодить дубль); нужен индекс, а не указатель — индексные версии выше |
| `fn::Confirm` (`fn/temporal.hpp`) — `Arm(window)` + `Poll(verify)` → `Waiting/Ready/Expired`; `Poll` без `Arm` → `Expired` | ручные `{armed, due}`-поля + `now >= due` (`tinker_brain.cpp:248-275`) | async-контекст — там `co_await WaitUntil(pred, t)` (тот же смысл окна); нужен переход по условию, а не подтверждение, — `Edge/StableFor` |
| `awareness::ForSeen(units, max_age, fn)` — fog-итерация, `!is_valid` и возраст старше окна скипаются внутри | ручной `LastSeen` + `is_valid` + `TimeSinceSeen` + окно (`sam68_tinker_farm.cpp:118-127`) | нужен early-out на первом совпадении — ручной цикл (full-scan по построению); политика тумана/весов — внутри `fn`, не в хелпере |
| `dota::MenuSync` — `Follow(dep, master)` один раз + `Refresh()` из колбэка мастера; кап 8, переполнение и нулевые id → `false` | ручной `Disabled()`-fan-out в `SetCallback` (тот же shape, что `example_umbrella.cpp:44-59`) | мастер не bool (`Get()` обязан вернуть `bool`, иначе не скомпилируется); `Refresh()` каждый тик — вербы в хост, дешевле из события; начальное состояние — `SetCallback(..., true)` |

Композиция с соседями: `MaxOf(creeps, pred::hp_pct)` — pred-проекции SAM-75
работают скорами как есть, стримы подключаются через `AsSpan()`
(стрим — в именованную переменную: возврат `MaxOf/MinOf` — указатель внутрь
спана, `AsSpan()` временного стрима даёт висячий указатель);
`Confirm` — опросный близнец `WaitUntil`-сендера (те же часы, то же окно);
`ForSeen` принимает готовую query-цепочку (`EnemiesOf/Alive/...` снаружи).

## 18. Ограничения (важно)

- **Live DX11 Present/WndProc** и реальный ввод/device-loss не проверялись в CI (headless).
- **Engine-backed ConVar** (`ICvar`) — нет паттернов/layout; read-only registry/override, live значения — fallback.
- **`.vents_c` entity payload** зашифрован/сжат неизвестной схемой: rune/camp/lane/objective данные пусты; ward spots — из `ward_locations.txt`.
- **Live GameEventEx** — внешний bridge должен вызывать `Events_PostGameEx`; mock-путь покрыт.
- **Идентичность игроков** (`Player_GetPlayerInfo`): live читает `CBasePlayerController`
  (`m_iszPlayerName`, `m_steamID`, `m_bIsHLTV`) и `C_DOTA_PlayerResource::m_vecPlayerData`
  (`m_iPlayerSteamID`, `m_iPlayerTeam`, `m_bIsBot`); `userid` в host не заполняется (`-1`).
  Если записей нет — `has_identity == false`, поля не синтезируются.
- **Net_GetChannelStats**: нет вызываемого netchannel-источника; live `valid == false`
  (нули), MockWorld — детерминированный синтетический снимок.
- **Manual-map implicit TLS** — индекс мигрируется на dispatch-границах; сторонние `thread_local` в плагинах — ограниченно.
- Legacy `DOTA_SCRATCH_TLS` API и старый `SyncWait` — deprecated, могут быть удалены.
- C1060 на холодной сборке обходится `-j 4` (уже дефолт в `just build`/`verify`).

## 19. Плагин одной структурой: `Plugin<T>` (SAM-126)

Форма §3.1 из `docs/sdk_v4_runtime_and_dx.md`: хост находит колбэки по
сигнатурам через концепты, фаза тика и affinity выражены типом
`Tick<TickPhase::X>`, подписки живут ровно столько, сколько экземпляр.
Заголовок — `dota/plugin.hpp` (уже в `dota/omni.hpp`).

```cpp
#include <dota/omni.hpp>

using namespace dota;

struct LionCombo {
  fn::Vec<OrderEvent, 4> pending_{}; // очередь фазового гейта, член плагина

  void Think(Tick<TickPhase::Think>, WorldView& w) {
    // ...решение...; ордеров у Think нет — только отложить:
    PhaseGate::SubmitPhased(ev, pending_);
  }
  void Orders(Tick<TickPhase::Orders>, WorldView&) {
    PhaseGate::FlushPhased(pending_); // уход — только при маяке Orders
  }
  void Draw(Tick<TickPhase::Draw>, WorldView&) { /* только отрисовка */ }
  void OnEvent(const EntityHurtEvent& ev) { /* типизированное событие */ }
  bool OnLoad() { return true; }
  void OnUnload() { pending_.Clear(); }
};

inline constexpr auto kPlugin = Plugin<LionCombo>{
    .name = "Lion combo", .lane_weight = 1,
};
DOTA_EXPORT_ATTR bool DotaPluginEntry(const dota::detail::CoreApiTable* api,
                                      dota::PluginCallbacks* out_cb) {
  return PluginEntry(api, out_cb, kPlugin); // инстанцирование, не макрос
}
```

Всё опционально; у `Think`/`Draw`/`Orders` второй параметр (`WorldView&`)
можно опустить. Живой пример — `plugins/sam126_lion_combo.cpp`.

Во что разворачивается:

| Форма | Low-level эквивалент |
|---|---|
| `Think` | та же подписка, но вызов только пока `PhaseBeacon` — `Think` |
| `Orders` | та же подписка, но вызов только пока `PhaseBeacon` — `Orders` |
| `Draw` | подписка `Topic::OnDraw` (ордеров у тика нет — не скомпилируется) |
| `OnEvent(const E&)` | подписка топика события с тем же декодом payload, что `AutoWire`; каталог — все одноаргументные события (`EntityHurt`, `Overhead`, `GameEventView`, ...), чужой `E` — `static_assert` с подсказкой |
| `Tick<Orders>::Orders().Submit(ev)` | прямой `Order_Submit` (маяк уже `Orders`); вне фазы — дроп с диагностикой |
| `Tick::Spawn(fn)` | `Jobs_EnqueueMainTick` с owner-токеном + трекер; висящие освобождаются sweep'ом при выгрузке |
| `Tick::Spawn(task)` | корутина `dota::Task<void>` (§3.1): кадр в квоте, шаг на игровом тике, отмена при выгрузке |
| подписки | `SubscribeTrackedHook` + учёт + `Jobs_CancelByOwner`; `OnUnload`-путь `RegisterPluginImpl` снимает всё гарантированно |

Опечатка в узнаваемом имени (`Think`/`Draw`/`Orders` с чужой сигнатурой,
одиночный `OnEvent` с типом вне каталога) — `static_assert` с ожидаемой
сигнатурой, а не тихое игнорирование. Классические `On*` вяжет тот же
`AutoWire`: старые плагины и смешанная форма (`Think` + `OnEntityHurt`)
работают без правок.

Спуск на low-level: напишите `DotaPluginEntry` руками через
`AutoWireCallbacks` + `SubscribeTrackedHook` (см. `menu_and_callbacks.hpp`) —
путь первоклассный и остаётся рабочим. `DOTA_SCRIPT` для новой формы не
нужен (точку входа порождает инстанцирование `PluginEntry<T>`, не макрос).

Ограничение: отдельного топика фаз у хоста пока нет, поэтому `Orders`
срабатывает на `OnUpdate` с гейтом по маяку; хост должен выставлять маяк и
публиковать тик в фазе `Orders` (owner-check на живой игре).

## 20. Скаффолд, DSL сценариев и гейт API (SAM-130)

* Новый плагин из шаблона §3.1: `just new-plugin <имя>` (создаёт
  `plugins/<имя>.cpp` и сценарий-тест, собирается через glob `plugins/BUCK`).
* Сценарии MockWorld — декларативно: `tests/scenario_dsl.hpp`
  (`Scenario{}.Hero(...).At(...).Mana(...).Enemy(...).Run(Ticks(N)).ExpectOrder(...)`).
* Страницы API генерируются из doc-комментариев заголовков:
  `python tools/api_docs.py --gen` (вывод — `docs/api/`), гейт полноты —
  `just docs-check` (валит сборку, если у публичной функции нет всех четырёх
  полей `What`/`Low-level`/`Cost`/`Thread`).

## 17. Ключевые решения SDK (из дизайн-документов)

Коммитимые доки решений: [sdk_native_api_design.md](sdk_native_api_design.md)
(«нативно, а не скрипт») и [sdk_improvement_plan.md](sdk_improvement_plan.md)
(P0-баги, гейты, дорожная карта). Ниже — то, что автор плагина обязан знать;
детали и статусы — в самих документах.

1. **Три слоя, low первоклассный** (design §1, поправка владельца):
   `dota/low.hpp` — прямые типизированные вербы 1:1, ничего не прячет;
   core — тонкие доменные типы (`CHero/CNPC/...`); high — opt-in сахар
   (`combo/farm/map_aware/pred/temporal`). Каждая строка high разложима
   в low в той же строке логики; сахар — никогда единственный путь.
2. **Зеркало движка, а не строки**: schema-классы — 8-байтные value-view,
   спешлы/ID — compile-time FNV-1a, события — 276 типизированных payload-view.
   Ошибка «не та сущность / каст пассивки / спешла нет / поле чужого класса» —
   ошибка компиляции (пробы — `tests/static_typing.cpp`, ST-12).
3. **Единицы — сильные типы** (`Distance/Duration/Damage/Mana/Health/Gold/
   AngleDeg/Speed`): только литералы (`1200_u`, `0.5_s`), арифметика
   однотипна (`Distance/Duration -> Speed`), `.units/.seconds` в плагинах
   запрещены refgate-правилом.
4. **Ошибки без макросов**: `fn::Result<T,E>` + `fn::Option<T>`, ранний
   возврат + `IsOk()/HasValue()`; `co_await` поверх них вместо `?`;
   `FN_TRY/FN_DEFER` не существует и запрещены (§14 п.4).
5. **Корутины только `dota::Task`** (design PX-02/PX-05): приказ уходит в
   `Cast*` сразу, awaitable `[[nodiscard]]`; молчаливая потеря логики
   (`co_await WaitTicks` внутри `fn::Result`) закрыта удалённым
   `await_transform` + негативной фикстурой (план P0-11).
6. **Fail-closed после патча**: нет поля/энума в дампе — реген падает, а не
   читает 0; `.fnsch`-импорты и hash→name резолв хоста дают RED/GREEN отчёт
   при загрузке вместо правдоподобных нулей (design §3.4, runbook
   [post-patch-runbook.md](post-patch-runbook.md)).
7. **fn:: — микро-STL без CRT** (состав и тиры — [fn_runtime.md](fn_runtime.md),
   справочник — [fn_reference.md](fn_reference.md)): T0 без аллокаций вообще,
   T1 аллоцирует только через политику в типе; чего НЕ добавлять (Swiss-мапа,
   ranges-адаптеры, `Generator`, Arena, Span2D…) — design §6 «Чего НЕ
   добавлять».
8. **Дисциплина improvement-плана** (план §4 «Чего НЕ делать»): дубликаты
   удалять до чинки, ABI только append-only + bump + `kApiPin`, `E{}`/0 как
   «нет данных» запрещены (только `Option`/`ErrorTraits`), тихий sweep хоста —
   не замена RAII плагина.
