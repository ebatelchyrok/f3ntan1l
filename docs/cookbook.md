# Fentanyl SDK — кулинарная книга

Короткие рецепты для типовых плагинов. Все примеры — рабочие эскизы под канон:
`fn::`-only, DIRECT+COFF, Zero-Hardcode, без исключений/RTTI/std-контейнеров,
без синтаксических макросов. Предполагается `using namespace dota;`.

## 0. Каркас

```cpp
#include <dota/script.hpp>

class MyPlugin {
public:
  bool OnLoad() {
    auto tab = Menu::Create("MyPlugin", "Main", "General");
    auto group = tab.CreateGroup("State");
    enabled_ = group.Switch("Enabled", true);
    return true;
  }

  void OnUnload() {
    combo_.Cancel(); // отмена корутины + host-sweep подписок
  }

  void OnUpdate() {
    if (!script::Playing())
      return;
    if (!enabled_.Get())
      return;
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;
    Tick(me);
  }

private:
  CMenuSwitch enabled_{};
  fn::StopSource stop_{};
  Task<void> combo_{};
  void Tick(CHero me);
};

DOTA_SCRIPT(MyPlugin)
```

`Menu::Create(tab, section, page)` возвращает `CMenuTab`, дальше
`CreateGroup` + `Switch`/`Slider`/`Combo`. `OnUpdate`/`OnDraw`/`OnUnload`
подписывает AutoWire, хост снимает всё по owner-token при выгрузке.

## 1. Ластхит и денай

```cpp
void Tick(CHero me) {
  if (auto plan = farm::BestLastHit(me)) {
    if (plan->wait.seconds <= 0.0f) {
      me.Attack(plan->creep); // добить
      return;
    }
    // иначе ждём: plan->wait — OptimalAttackWaitTime,
    // plan->after_tower — добивание после удара башни
  }

  // Денай союзного крипа ниже 15% HP в радиусе атаки.
  const Distance range = me.AttackRange();
  for (CNPC creep : ::dota::Entities::LaneCreeps().AlliesOf(me).Alive()) {
    if (creep.HealthPct() < 0.15f &&
        me.DistanceTo(creep).units <= range.units) {
      me.Attack(creep);
      break;
    }
  }
}
```

`farm::BestLastHit` уважает `CanKillWithAttack` /
`CanLastHitAfterTowerHit`. Приказы только после проверки готовности.

## 2. Комбо с ультимейтом

```cpp
class Combo {
  targeting::TargetLock lock_{};

public:
  void Tick(CHero me) {
    auto pick = targeting::BestTarget(me, targeting::HuntRole::Damage, lock_);
    if (!pick.HasValue())
      return;
    CNPC target = pick->target;

    if (auto ult = me.Ultimate()) {
      auto can = ult.CanCast(me, target); // fn::Result<bool, CastError>
      if (can.IsOk() && can.Value())
        ult.CastTarget(target, Enum::OrderPriority::ComboCast);
    }

    CAbility pool[4]{};
    size_t n = 0;
    for (CAbility ab : me.AbilitiesStream()) {
      if (n >= 4)
        break;
      if (ab && ab.Ready())
        pool[n++] = ab;
    }
    if (auto plan = combo::PlanCombo(me, target, {pool, n})) {
      if (plan->kills)
        combo::CommitCombo(me, *plan); // Linken-pop внутри Commit
    }
  }
};
```

`PlanCombo` — жадный план до 8 шагов, `CommitCombo` снимает Linkens первым
кастом при `CastFail::Linken`.

## 3. Эвейд / ретрит

```cpp
void Tick(CHero me) {
  auto verdict = threat::ShouldRetreat(me);
  if (!verdict.retreat)
    return;

  if (verdict.save.HasValue() && verdict.save->Ready())
    verdict.save->CastTarget(me, Enum::OrderPriority::ComboCast);

  auto danger = map_aware::PathDanger(me.Pos().ValueOr(Vector{}),
                                      World::AlliedFountainPos(me));
  me.MoveTo(danger.safest);
}
```

`threat::ShouldRetreat` смотрит `IncomingDamage`, врагов рядом 1200,
башню и HP. `PathDanger` возвращает `{score, safest}`.

## 4. Руны и варды

```cpp
void Tick(CHero me) {
  for (Live<CRune> h : ctx::g.Runes()) {
    auto view = h.Now(ctx::g);
    if (!view)
      continue;
    const CRune &rune = view->Value(ctx::g);
    if (!rune.IsBounty())
      continue;
    if (me.DistanceTo(rune).units > 600.0f)
      continue;
    me.PickUpRune(rune);
  }

  // WardSpot — эвристика без ABI-базы вард-спотов (UNVERIFIED):
  // кольцо сэмплов вокруг zone, фильтр IsTraversable + HasLineOfSight.
  if (auto spot = map_aware::WardSpot(me.Pos().ValueOr(Vector{}), false)) {
    if (auto ward = me.Item(ItemId::ObserverWard)) {
      if (ward->CanCastAt(*spot))
        script::CastAtIfReady(*ward, *spot);
    }
  }
}
```

Без строковых доменных вызовов: предметы только через
`ItemId`/`me.Item<T>()`, руны через `ctx::g.Runes()` + `Live<CRune>::Now`.

## 5. Покупка и сборка

```cpp
void Tick(CHero me) {
  static constexpr ItemId kBuild[] = {ItemId::Blink, ItemId::BlackKingBar};
  auto step = build::NextBuy(me, {kBuild, 2});
  if (step.can_purchase && step.buy_now != ItemId{}) {
    if (Shop::CanPurchase(step.buy_now, me))
      Shop::Purchase(step.buy_now, me);
  }
}
```

`build::BuildCost(ItemId::Blink)` считает рекурсивно по `db::RecipesFor`
с глубиной до 4. `NPC_IsInRangeOfShop` уже учтён в `BuyStep::in_shop_range`.

## 6. UI-страница

### Retained menu

```cpp
bool OnLoad() {
  auto tab = Menu::Create("MyPlugin", "Combat", "Targeting");
  auto group = tab.CreateGroup("Search");
  mode_ = group.Combo("Mode", {"Nearest", "Lowest HP", "Highest Threat"}, 0);
  radius_ = group.SliderDistance("Search", 600_u, 1800_u, 1200_u);
  return true;
}

// ...
CMenuCombo<int32_t> mode_{};
CMenuSliderFloat radius_{};
```

Чтение каждый тик: `mode_.Get()`, `radius_.Get()`. Запись из плагина
не предусмотрена, значение меняет пользователь, персист — `Config::Save`.

### Immediate overlay

```cpp
void OnDraw() {
  // Состояние оверлея (в плагине обычно поля класса, здесь локально).
  bool enabled_flag_ = true;
  float radius_tmp_ = 1200.0f;
  if (auto win = ui::Window("My Plugin")) {
    ui::Text("Targeting");
    ui::Checkbox("Enabled", enabled_flag_);
    ui::SliderFloat("Radius", &radius_tmp_, 300.0f, 2000.0f);
    if (ui::Button("Reset").pressed)
      radius_tmp_ = 1200.0f;
  }
}
```

`UiResponse{changed, pressed, hovered, active}`. `Ui_*` вне `OnDraw`/`OnFrame`
— no-op, вызывать только внутри кадра.

## 7. Типизированные события

```cpp
void OnGameEventEx(const events::GameEventView &v) {
  switch (v.Id()) {
  case game_events::GameEventId::DotaPlayerKill: {
    auto kill = v.As<events::payload::DotaPlayerKill::View>();
    if (auto victim = kill.VictimUserid())
      Log::Info("kill detected");
    break;
  }
  case game_events::GameEventId::DotaRunePickup: {
    auto rune = v.As<events::payload::DotaRunePickup::View>();
    if (auto runeHash = rune.Rune())
      Log::Info("rune picked");
    break;
  }
  default:
    break;
  }
}
```

`GameEventExAbi` руками не разбираем: Abi — wire-формат кольца, его декодирует
граница AutoWire (`menu_and_callbacks.hpp`); авторский колбэк принимает готовый
`events::GameEventView` (тот же объект, что отдаёт polling через
`events::CopyRecent`/`ForEachRecent`).

Строки из ABI — только `Hash32`, имена резолвить через `GameLocalizer`,
указатели не хранить.

## 8. Схемные поля: enum, массивы, строки, blob-оверлеи

```cpp
// Enum-поле: приходит как schema_enum, вложенные движковые enum тоже.
if (auto mv = npc.ReadEnum<schema::FieldId::m_eMoveType>()) {
  (void)*mv;
}

// Inline FIELD_ARRAY: индекс, префикс в caller-буфер, владеющий SmallVec.
float cd[15]{};
obj.ReadArrayInto<schema::FieldArrayId::m_flGlyphCooldowns>(cd);
if (auto one = obj.ArrayAt<schema::FieldArrayId::m_flGlyphCooldowns>(3)) {
  (void)*one;
}

// Inline char[N] (m_sz/m_isz/...): копия NUL-terminated без CRT/heap.
char name[64]{};
obj.ReadStringInto<schema::FieldArrayId::m_iszPlayerName>(name, sizeof(name));

// Указательные строки (CUtlSymbolLarge/CUtlString/KeyValues): только uintptr_t,
// дереференс остаётся на стороне движка.
uintptr_t ptr = obj.StringPointer<schema::FieldId::m_sModelName>();

// BLOB > 8 байт: точный размер из дампа + грубый kind. Блобы — сырой слой:
// публичные классы их не отдают, только dota::detail::raw (SAM-63 §4.1).
#include <dota/detail/raw.hpp>
auto blob = dota::detail::raw::ReadBlob<schema::blob::m_hAuraUnits>(
    obj.Id(), obj.ModuleScope());
(void)blob;
if (auto vec = dota::detail::raw::UtlVector<schema::blob::m_hAuraUnits>(
        obj.Id(), obj.ModuleScope()))
  (void)vec->size;
```

Тип и число элементов каждого массива пиннятся `static_assert`, дрейф дампа
ломает сборку, а не тихо читает мусор.

## 9. Параллельный скоринг

```cpp
fn::SmallVec<CHero, 16> enemies;
for (CHero h : ::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant()) {
  if (enemies.Size() < 16)
    enemies.Push(h);
}

float score[16]{};
Jobs::ParallelFor(static_cast<uint32_t>(enemies.Size()), [&](uint32_t i) {
  // Только чтение: порядок/касты запрещены внутри worker.
  score[i] = damage::EvalDamage(me, me.Ultimate(), enemies[i]).dealt.value;
});

size_t best = 0;
for (size_t i = 1; i < enemies.Size(); ++i) {
  if (score[i] > score[best])
    best = i;
}

if (enemies.Size() > 0 &&
    score[best] >= static_cast<float>(enemies[best].Hp().ValueOr(0))) {
  if (auto ult = me.Ultimate())
    script::CastIfReady(ult, enemies[best]);
}
```

Правило: worker читает ABI, `Cast*/Order_Submit` — только на main после
`ParallelFor`. Сортировка без аллокаций: `Vec::StableMergeSort` /
`Vec::InplaceMerge`.

## 10. Hot reload state

```cpp
struct FarmState {
  uint32_t last_hit_count = 0;
  float last_mode = 0.0f;
};

dota::HotState<FarmState> g_state{"myplugin.farm"};

bool OnLoad() {
  ++g_state->last_hit_count; // переживает reload через HotState_GetOrCreate
  return true;
}
```

`HotState<T>` требует trivially copyable `T` без указателей/хуков.
Ключ — `Hash64Str`, тип-тег проверяет размер/align при ребинде.

## 11. Безопасный OnUnload

```cpp
class MyPlugin {
  fn::StopSource stop_{};
  Task<void> combo_{};
  ScopedHook hurt_watch_{};

public:
  bool OnLoad() {
    combo_.SetStopToken(stop_.token()); // Step() свернёт задачу в Cancel по stop
    return true;
  }

  void OnUnload() {
    stop_.request_stop(); // кооперативный сигнал задачам, опрашивающим stop-токен
    combo_.Cancel(); // бросок кадра + abandon pending-диспатча (см. Task::Step/Cancel)
    hurt_watch_.Release(); // RAII и так отпишет; явно для порядка
    // Не трогать UI/orders из фоновых задач после request_stop.
  }
};
```

SDK сам отписывает `Hook_Subscribe`, menu-callbacks, net-перехваты и отменяет
jobs по owner-token, но собственные скоупы нужно отменять явно. Ручной хук
вне AutoWire — только `dota::ScopedHook` членом класса.

## 12. Проверка перед релизом

```powershell
just build
just test
just verify
just codegen-rs-check
```

`just verify` проверяет COFF-аудит (whitelist, отсутствие TLS /
`__CxxFrameHandler4`), hygiene и тесты.

## 13. Первый скрипт за пять минут

Стартуйте с `plugins/starter_script.cpp`: скопируйте файл, переименуйте класс,
`just build`. Пять шагов внутри одного `OnUpdate`:

1. `script::Playing()` + `script::Me()` — гейт матча и локальный герой.
2. `::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant()` — выбор цели.
3. `script::CastIfReady(*me.Item<items::Sheepstick>(), target)` — каст без
   обречённых приказов: `false` вместо приказа, который не исполнится.
4. `combo::PlanCombo` / `combo::CommitCombo` — жадный typed-план до 8 шагов,
   Linken-pop обрабатывает `Commit`.
5. `UI::Var` + `dota::HotState` + `Config::Save("starter")` — конфиг переживает
   тик, HotState переживает хот-релоад хоста (хранилище `HotState_GetOrCreate`,
   отдельных вызовов перезагрузки из плагина нет).

Чистый C++20 без макросов: `fn::Defer` через CTAD для скоуп-гардов, ранний
`return` на пустых `fn::Option`/`fn::Result`, `operator|` для конвейеров.
Никаких `FN_TRY`/`FN_DEFER`: их нет в SDK и вводить их запрещено.

## 14. RAII-подписки: ручные хуки без утечек

`On*`-методы подписывает AutoWire. Предпочтительный путь автора для урона —
доменный колбэк `void OnEntityHurt(const EntityHurtEvent &)` (подписывает
AutoWire, §4.1; Abi внутрь не проникает). Ручной `Hook_Subscribe` вне AutoWire
берите в `dota::ScopedHook`: деструктор отписывается ровно один раз, пустой
хендл — no-op, повторная отписка безопасна (хост стирает id по совпадению,
отсутствие id ничего не удаляет).

```cpp
#include <dota/scoped_subs.hpp>

class MyPlugin {
  dota::ScopedHook hurt_watch_;

public:
  bool OnLoad() {
    auto cb = [](void *, const void *p, size_t n) -> dota::Enum::Flow {
      if (p && n >= sizeof(dota::EntityHurtEventAbi)) {
        const auto *ev = static_cast<const dota::EntityHurtEventAbi *>(p);
        (void)ev;
      }
      return dota::Enum::Flow::Continue;
    };
    // Ручной путь вне AutoWire; штатный авторский путь — доменный колбэк
    // `OnEntityHurt(const EntityHurtEvent &)` (см. начало §14).
    hurt_watch_ = dota::ScopedHook(dota::Topic::OnEntityHurt, cb);
    return hurt_watch_.HasValue();
  }

  // OnUnload не нужен для hurt_watch_: член разрушается при выгрузке,
  // хост дополнительно сметает все подписки плагина.
};
```

Правила:

- Храните хендл членом класса, не локальной переменной тика.
- Перепривязка через move-присваивание сначала отписывает старый id.
- `Leak()` — только если осознанно отдаёте id на host-sweep выгрузки.
- Пакетные перехваты — `dota::ScopedNetTap<Msg>` / `ScopedNetRecv<Msg>`:
  тот же RAII поверх `Net_InterceptPacket` / `Net_UninterceptPacket`.
- `EntityHurtEventAbi` в примере выше — wire-формат на границе подписки, не
  авторский API: в обычных плагинах урон — через `OnEntityHurt(EntityHurtEvent)`.
- Коллбэки меню — `dota::ScopedMenuCallback`: деструктор гасит колбэк
  виджета и снимает трекинг, пустой хендл — no-op.

## 15. Ошибки без макросов: fn::Result / fn::Option

`CAbility::CanCast(caster, target)` возвращает
`fn::Result<bool, CastError>` с типизированной причиной отказа.
Типизированные обёртки (`CTargetedUnitAbility`, `ItemOf<ItemId::Sheepstick>`, ...)
дают bool-проверку на месте: `CanCastOn(target)` / `CanCastAt(pos)`.
Лукап: `Item<T>()` возвращает `fn::Option<T>`,
`FindAbility()` — `fn::Option<CAbility>`, `GetAbility<T>()` — обёртку
напрямую (пуста, если способности нет). Паттерн один: ранний возврат +
`IsOk()`/`HasValue()`, затем `Value()`/`operator*`.
Никаких исключений, никакого `FN_TRY`.

```cpp
// using namespace dota;

void TryHex(CHero me, CNPC target) {
  // 1. Предмет может отсутствовать: пустой Option — норма, не ошибка.
  auto hex = me.Item(ItemId::Sheepstick);
  if (!hex.HasValue())
    return;
  // 2. Готовность — bool-вердикт: дальность, живость цели, мана, кулдаун.
  if (!hex->CanCastOn(target))
    return;
  // 3. Только здесь приказ: цель и заклинание проверены.
  hex->CastOn(target, Enum::OrderPriority::ComboCast);
}

void TryHexVerbose(CHero me, CNPC target) {
  // Тот же путь, но с типизированной причиной отказа.
  auto hex = me.Item(ItemId::Sheepstick);
  if (!hex.HasValue())
    return;
  fn::Result<bool, CastError> can =
      hex->RawAbility().CanCast(me, target);
  if (!can.IsOk()) {
    // can.Error(): NotLearned / OnCooldown / NoMana / Silenced ...
    return;
  }
  if (!can.Value())
    return;
  hex->CastOn(target, Enum::OrderPriority::ComboCast);
}

void Tick(CHero me, CNPC target) {
  // GetAbility<T>() возвращает обёртку напрямую: пуста, если способности нет.
  auto finger = me.GetAbility<abilities::LionFingerOfDeath>();
  if (!finger)
    return;
  if (finger.CanCastOn(target))
    finger.CastOn(target);
}
```

Детали:

- `IsOk()` / `IsErr()`, `Value()` / `Error()` — явные, silent-0 нет.
- `ValueOr(fallback)` — когда fallback действительно осмыслен.
- `Map` / `MapErr` — чистая трансформация без разворачивания.
- `OkOption()` / `ErrOption()` — мост Result -> Option.
- `co_await` на `fn::Option` / `fn::Result` — композиция без исключений.

## 16. Конфиги: UI::Var, Config, Storage

Три слоя, от простого к сложному:

```cpp
// using namespace dota;

class MyPlugin {
  // 1. Retained-виджет: хост хранит значение, чтение каждый тик.
  // UI::Var только читается через Get(); записи из плагина нет —
  // значение меняет пользователь, персист — через Config::Save.
  UI::Var<bool> enabled_{"myplugin/enabled", true};
  UI::Var<float> radius_{"myplugin/radius", 900.0f, 100.0f, 1200.0f};

  // 2. POD-снапшот для Storage: только тривиально копируемые поля.
  struct SavedTune {
    float radius = 900.0f;
    uint32_t version = 1;
  };

  Distance TuneRadius() const noexcept {
    SavedTune tune{};
    if (Config::Read(Hash("myplugin.tune"), tune))
      return Distance{tune.radius};
    return Distance{radius_.Get()};
  }

public:
  bool OnLoad() {
    Config::Load("myplugin");
    return true;
  }

  void OnUnload() {
    // Профиль меню + сырой снапшот: переживают перезапуск.
    SavedTune tune{radius_.Get(), 1};
    Config::Write(Hash("myplugin.tune"), tune);
    Config::Save("myplugin");
  }
};
```

Правила:

- Ключи — `Hash("...")`, строковых доменных вызовов нет.
- `Config::Read/Write` — только POD через `Storage::GetT/SetT`.
- `Config::Save/Load(profile)` — профили retained-меню.
- `HotState<T>` — reload-persistent состояние тика, тоже только POD без
  указателей (см. `plugins/starter_script.cpp`).

## 17. Lua/VScript: что лучше, что недоступно

Мы — клиентский SDK (чтение мира, приказы, отрисовка). Серверные акты Lua
намеренно недоступны: применение урона (серверный ApplyDamage; CNPC::ApplyDamage — только прогноз), спавн энтити, `AddNewModifier` /
`LinkLuaModifier`, `PauseGame`, запись ConVar — только Elevated+ и не для cheat-protected (иначе тихий no-op), серверные
`FireGameEvent`/`CustomGameEventManager`. Боту они не нужны; граница
зафиксирована, чтобы не обещать лишнего.

Частые Lua-идиомы и наши эквиваленты:

```cpp
// FindUnitsInRadius с произвольным фильтром -> предикат, типизировано.
auto low = dx::EnemiesIf(me, 1200_u, [](const CHero &h) noexcept {
  return h.CurrentHealth() < 400;
});
// GetSpecialValueFor("damage") -> именованный типизированный акцессор,
// талант/септэр/шард применяются хостом автоматически (лучше, чем в Lua,
// где бонусы талантов дописывают вручную).
auto laguna = me.GetAbility<abilities::LionFingerOfDeath>(); // контекст: способность Lion
Damage d = laguna.DamageValue();
// Timers:CreateTimer -> poll-модель без колбэков и утечек.
script::Every tick{0.25_s};
if (tick.Due()) { /* ... */ }
// RandomInt/RandomFloat -> детерминированный fn::Pcg32 (одинаковый сид —
// одинаковая последовательность на любом бэкенде, COFF-safe, без глобалов).
fn::Pcg32 rng{0xC10Cu};
uint32_t r = rng.Range(1u, 101u); // полуинтервал [lo, hi): 1..100 как Lua RandomInt(1,100)
// ListenToGameEvent -> типизированные вью + локальные мониторы/подписки
// (см. OnGameEventEx, Hook_Subscribe, разделы 7 и 11).
// Say в чат -> dx::Say(Enum::ChatChannel::All, "...") с типизированным каналом.
```

Строго лучше, чем в Lua:

- Special-значения: compile-time тип (`Damage`/`Distance`/`Duration`) +
  автоуровень + автоталант/септэр/шард в `Data_EvalAbilitySpecial`.
- Детерминизм: `fn::Pcg32`, byte-stable рендеры кодогена, пины `just verify`.
- Tick-модель: `script::Every`, `fn::Sleeper`, `Jobs_*` вместо колбэков.
- Fail-closed: нет поля/энума в дампе — реген падает, а не читает 0.
- События: 276 типизированных `GameEventId` + payload-вью вместо таблиц.

## 18. Посчитать на воркере, применить на игровом потоке (Channel)

```cpp
#include <fn/sync_send.hpp>

struct PushState {
  fn::Channel<uint32_t, 8> decisions_; // член плагина: живёт дольше задач
};

// Скоринг и выдача — код автора (объявления ради компилируемости примера).
float EvalLane(uint32_t i);       // только чтение мира, без кастов
void CastPush(uint32_t decision); // ордера — только на игровом потоке

// Воркер: тяжёлый скоринг без доступа к кастам.
void ScoreThunk(void* ctx) noexcept {
  auto* st = static_cast<PushState*>(ctx);
  uint32_t best = 0;
  float best_score = 0.0f;
  for (uint32_t i = 0; i < 8; ++i) {
    const float s = EvalLane(i); // только чтение мира
    if (s > best_score) { best_score = s; best = i; }
  }
  // Latest-wins с верхней границей: решение устаревает за один тик, поэтому
  // зависший потребитель — это дроп, а не вечный спин (без bound воркер
  // сжёг бы слот пула). TrySend не ждёт по контракту.
  for (uint32_t spin = 0; spin < 64; ++spin) {
    if (st->decisions_.TrySend(best)) return;
    _mm_pause(); // кольцо полно: тик ещё не забрал
  }
  // Кольцо так и не освободилось — решение протухло, дропаем молча:
  // следующий тик посчитает заново по свежему миру.
}

// Игровой поток: тик забирает готовое решение и кастует.
dota::Task<void> ApplyDecisions(PushState& st) {
  for (;;) {
    const auto r = co_await st.decisions_.Recv(); // sender, не блокировка
    if (r.IsErr()) co_return;                     // канал закрыт
    CastPush(r.Value());                          // ордера — только здесь
  }
}
```

Правила: `TrySend` не ждёт (при переполнении — `false`, решение можно
пересчитать в следующем вызове; повторные пробы — только с верхней
границей и дропом, вечный спин на воркере запрещён); `Recv` — sender на
`GameTickScheduler`, игровой поток не блокируется; `Close()` в `OnUnload`
будит ждущих `stopped`. Мьютекс здесь не нужен: очередь сама
синхронизирует передачу.

## 19. Прерывание каста / удержание ченнелинга

```cpp
// using namespace dota;

void Tick(CHero me, CNPC target) {
  auto ult = me.Ultimate();
  if (!ult)
    return;
  switch (channel::GateChannel(me, ult)) {
  case channel::ChannelVerdict::Free: {
    // Ченнелинг не начат и зона безопасна — можно стартовать.
    auto can = ult.CanCast(me, target); // fn::Result<bool, CastError>
    if (can.IsOk() && can.Value())
      ult.CastTarget(target, Enum::OrderPriority::ComboCast);
    break;
  }
  case channel::ChannelVerdict::Cast:
    // Активно ченнелим в безопасности — держим, ничего не трогаем.
    break;
  case channel::ChannelVerdict::Wait:
    // Фаза каста в безопасности либо стартовать рано — ждём следующий тик.
    break;
  case channel::ChannelVerdict::Cancel:
    // Стан/хекс/сало, враги вплотную на лоу-HP, смерть — рвём каст.
    me.Stop(Enum::OrderPriority::ComboCast);
    break;
  }
}
```

Контракт вердикта (`dota/channel_state.hpp`): `Free` — каста нет и
безопасно; `Wait` — фаза каста в безопасности либо стартовать рано
(держать, не отменять); `Cast` — ченнелим в безопасности (держать);
`Cancel` — ченнелим/стартуем, но надо рвать (хард-контроль, небезопасная
зона, `!me`/`!IsAlive`). Реакция-буфер `extra` по умолчанию `0.15_s`
переходит в дистанцию через текущую скорость. Ноль ABI, ноль аллокаций.

## 20. Поиск цели

```cpp
// using namespace dota;
void TryHex(CHero me, CNPC target); // определено в §13 выше

class Hunter {
  targeting::TargetLock lock_{};

public:
  void Tick(CHero me) {
    // Роль задаёт шкалу скоринга: Damage — добить, Disable — контроль,
    // Save — пил союзника, SplitPush — пуш.
    auto pick = targeting::BestTarget(me, targeting::HuntRole::Damage, lock_);
    if (!pick.HasValue())
      return;
    CNPC target = pick->target; // CHero в CNPC неявно
    if (!target || !target.IsAlive())
      return;
    (void)pick->switched; // true — лок сменился в этом тике
    TryHex(me, target);
  }
};
```

`BestTarget` возвращает `fn::Option<targeting::TargetPick>` (`target`,
`score`, `switched`); пусто — нет видимых живых врагов. Лок липкий:
старая цель держится, пока новая не станет строго лучше на 20% вне
окна 0.35 с — комбо не прыгает между целями каждый тик. `lock_` — член
плагина (POD, HotState-compatible). Сброс при смене плана —
`targeting::Reset(lock_)`. Отдельные кандидаты без лока —
`targeting::ScoreCandidate(me, enemy, role, now)` + `StyleFor(role)`.

## 21. Таймеры и корутины

Три инструмента от простого к сложному, все без колбэков и потоков:

```cpp
// using namespace dota;

// 1. Периодический гейт — член плагина, не временный объект.
class Sentry {
  script::Every scan_{0.25_s}; // период — Duration, часы — GameTime
  fn::Sleeper gate_{};         // то же через fn:: без script.hpp

public:
  void Tick(CHero me) {
    if (scan_.Due()) { /* ... */ }          // раз в 0.25 с
    if (gate_.TryAcquire(0.5_s)) { /* ... */ } // кулдаун 0.5 с
  }
};

// 2. Корутина: шаг в тик + ожидание условия с таймаутом.
// co_await даёт Result: IsErr — отмена/остановка, Value — итог ожидания.
Task<void> WatchStun(CNPC foe) {
  if (auto w = co_await WaitTicks{2}; w.IsErr()) // пропустить 2 тика
    co_return;
  // Лямбда переоценивается каждый тик; таймаут явный: false вместо
  // вечного висения.
  auto stunned = co_await WaitUntil{[&] { return foe.IsStunned(); }, 0.5_s};
  if (stunned.IsErr() || !stunned.Value())
    co_return;
  // ... добить, пока стан
}

// 3. Каст как awaitable: приказ уходит на следующем тике, co_await ждёт
// фазу/КД и возвращает типизированную причину отказа.
Task<void> HexCast(CHero me, CNPC foe) {
  auto hex = me.Item(ItemId::Sheepstick);
  if (!hex.HasValue())
    co_return;
  fn::Result<bool, CastError> r = co_await hex->RawAbility().CastVerified(foe);
  if (r.IsErr()) { /* r.Error(): NotReady / InvalidTarget / ... */ }
}
```

Правила:

- Корутины — только `dota::Task`, никогда `fn::Option`/`Result` как
  корутина (`await_transform` для чужих awaitable удалён — молчаливого
  обрезания тела не будет, будет ошибка компиляции).
- `WaitUntil`/`WaitTicks`/`CastOn`-awaitable — GameTick-аффинны
  (`kNeedsMainTick`): живут и шагаются на игровом потоке, `Join` по ним
  только вне main.
- `OnUnload`: `stop_.request_stop()` + `task_.Cancel()` (см. §11).
  `Join/JoinAll` на main thread запрещены (FN_ASSERT).
- Воркер-пул (`fn::spawn`, `Jobs::ParallelFor`) читает мир/считает,
  но не трогает orders/UI/menu/render — коммит только на main tick
  (см. §9 и §18).
