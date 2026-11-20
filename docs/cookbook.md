# Fentanyl SDK — кулинарная книга

Короткие рецепты для типовых плагинов. Все примеры — эскизы: подставьте свои условия, меню и приоритеты. Предполагается `using namespace dota;`.

## 0. Каркас

```cpp
#include <dota/script.hpp>

class MyPlugin {
public:
  bool OnLoad() {
    auto tab = Menu::Create("MyPlugin", "Main", "General");
    enabled_ = tab.Switch("Enabled", true);
    return true;
  }

  void OnUnload() {}

  void OnUpdate(float dt) {
    if (!enabled_.Get()) return;
    CHero me = script::Me();
    if (!me) return;
    Tick(me, dt);
  }

private:
  CMenuWidget<bool> enabled_{};
  void Tick(CHero me, float dt);
};

DOTA_SCRIPT(MyPlugin)
```

## 1. Ластхит и денай

```cpp
void Tick(CHero me, float) {
  if (auto plan = farm::BestLastHit(me)) {
    if (plan->wait.seconds <= 0.0f) {
      plan->creep.Attack();           // добить
      return;
    }
    // можно подождать; plan->after_tower — добивание после башни
  }

  // денай союзного крипа
  for (CNPC creep : World::LaneCreeps().AlliesOf(me).Alive()) {
    if (creep.HealthPct() < 0.15f && me.IsInRange(creep, me.AttackRange())) {
      creep.Attack();
      break;
    }
  }
}
```

## 2. Комбо с ультимейтом

```cpp
void Tick(CHero me, float) {
  auto target = targeting::BestTarget(me, targeting::HuntRole::Damage, lock_);
  if (!target) return;

  if (auto ult = me.Ultimate()) {
    auto can = ult.CanCast(target->target);
    if (can.IsOk() && can.Value()) {
      ult.CastOn(target->target);
      return;
    }
  }

  if (auto plan = combo::PlanCombo(me, target->target, me.Abilities())) {
    if (plan->kills)
      combo::CommitCombo(me, *plan);
  }
}
```

`PlanCombo` уважает ману/КД/каст-поинт, `CommitCombo` снимает Linkens при необходимости.

## 3. Эвейд / ретрит

```cpp
void Tick(CHero me, float) {
  auto verdict = threat::ShouldRetreat(me);
  if (!verdict.retreat) return;

  if (verdict.save)
    verdict.save->CastOn(me);          // BKB/Cyclone/Glimmer и т.п.

  auto danger = map_aware::PathDanger(me.GetAbsOrigin(), World::AlliedFountainPos(me));
  me.MoveTo(danger.safest);
}
```

## 4. Руны и варды

```cpp
void Tick(CHero me, float) {
  for (CRune rune : World::Runes()) {
    if (rune.IsBounty() && me.DistanceTo(rune) < 600_u) {
      rune.PickUp();
    }
  }

  if (auto spot = map_aware::WardSpot(me.GetAbsOrigin(), /*sentry=*/false)) {
    // поднести вард и поставить (пример: предмет в слоте)
    if (auto ward = me.Item<items::ObserverWard>())
      ward.CastAt(*spot);
  }
}
```

## 5. Покупка и сборка

```cpp
void Tick(CHero me, float) {
  const ItemId build[] = {ItemId::Blink, ItemId::BlackKingBar};
  auto step = build::NextBuy(me, build);
  if (step.can_purchase && step.buy_now != ItemId{}) {
    Shop::Purchase(step.buy_now, me);
  }
}
```

`build::BuildCost(ItemId::Blink)` учитывает рецепты и альтернативы.

## 6. UI-страница

### Retained menu

```cpp
bool OnLoad() {
  auto tab = Menu::Create("MyPlugin", "Combat", "Targeting");
  auto mode = tab.Combo("Mode", {"Nearest", "Lowest HP", "Highest Threat"});
  auto radius = tab.SliderDistance("Search", 600_u, 1800_u, 1200_u);
  return true;
}
```

### Immediate overlay

```cpp
void OnDraw() {
  if (auto w = ui::Window("My Plugin")) {
    ui::Text("Targeting");
    ui::Checkbox("Enabled", enabled_);
    ui::SliderFloat("Radius", &radius_, 300.0f, 2000.0f);
    if (ui::Button("Reset").pressed)
      radius_ = 1200.0f;
  }
}
```

Не вызывайте `Ui_*` вне `OnDraw`/`OnFrame`; вне кадра — no-op.

## 7. Типизированные события

```cpp
void OnGameEvent(const GameEventExAbi& ev) {
  switch (static_cast<GameEventId>(ev.name)) {
    case GameEventId::DotaPlayerKill: {
      auto v = events::payload::DotaPlayerKill::View::From(&ev);
      if (auto victim = v.VictimUserid())
        Log::Info("kill detected");
      break;
    }
    case GameEventId::DotaRunePickup: {
      auto v = events::payload::DotaRunePickup::View::From(&ev);
      if (auto rune = v.Rune())
        Log::Info("rune picked");
      break;
    }
    default: break;
  }
}
```

## 8. Схемные поля: enum-ы, массивы, строки, blob-оверлеи

```cpp
// Enum-поле: значение приходит как typed schema_enum (nested engine enums тоже).
if (auto move = npc.ReadEnum<schema::FieldId::m_eMoveType>())
  Log::Info("mover strategy");

// Скалярный typedef (GameTime_t/HeroID_t/...): identity без ложного enum-каста.
static_assert(schema::FieldAliasTrait<schema::FieldId::m_flCreateTime>::kIsScalarAlias);

// Inline FIELD_ARRAY: индекс, префикс в span и владеющий SmallVec.
float cd[15]{};
obj.ReadArrayInto<schema::FieldArrayId::m_flGlyphCooldowns>(cd);
if (auto one = obj.ArrayAt<schema::FieldArrayId::m_flGlyphCooldowns>(3)) { /* ... */ }
auto all = obj.ReadArray<schema::FieldArrayId::m_flGlyphCooldowns>();

// Inline char[N] строка (m_sz/m_isz/...): копия NUL-terminated, без CRT/heap.
char name[64]{};
obj.ReadStringInto<schema::FieldArrayId::m_iszPlayerName>(name, sizeof(name));

// Указательные engine-строки (CUtlSymbolLarge/CUtlString/KeyValues): только
// uintptr_t-указатель, дереференс остаётся на стороне движка.
auto ptr = obj.StringPointer<schema::FieldId::m_iszPrivateVScripts>();

// kCapacity у StringFieldTrait:
//   kInline == true  -> размер authored char[N] (включая NUL): это и scratch,
//                       и граница копирования в ReadStringInto().
//   kInline == false -> максимальный blob-размер носителя из дампа; только
//                       информация, НЕ длина строки и НЕ гарантия хранения.

// BLOB > 8 байт: точный размер из дампа + грубый kind.
auto blob = obj.ReadBlob<schema::blob::m_hAuraUnits>();
if (auto vec = obj.UtlVector<schema::blob::m_hAuraUnits>())
  (void)vec->size;  // число элементов CUtlVector
```

Тип и число элементов каждого массива пиннятся `static_assert`, поэтому дрейф дампа
ломает сборку, а не тихо читает мусор.

## 9. Параллельный скоринг

```cpp
fn::SmallVec<CHero, 16> enemies;
for (CHero h : World::Heroes().EnemiesOf(me).Alive())
  enemies.Push(h);

std::array<float, 16> score{};
fn::par::par_for(enemies.Size(), [&](size_t i) {
  score[i] = damage::EvalDamage(me, me.Ultimate(), enemies[i]).dealt.value;
});

size_t best = 0;
for (size_t i = 1; i < enemies.Size(); ++i)
  if (score[i] > score[best]) best = i;

if (enemies.Size() && score[best] >= enemies[best].GetHealth())
  me.Ultimate().CastOn(enemies[best]);
```

В worker-коде только чтение; `CastOn`/`Order_Submit` — после `par_for` на main.

## 10. Hot reload state

```cpp
struct FarmState {
  int last_hit_count = 0;
  float last_mode = 0.0f;
};

fn::HotState<FarmState> g_state{"myplugin.farm"};

bool OnLoad() {
  ++g_state->last_hit_count;   // переживает reload
  return true;
}
```

`HotState<T>` требует trivially copyable `T` без указателей/хуков.

## 11. Безопасный OnUnload

```cpp
void OnUnload() {
  // 1. остановить свои задачи
  scope_.CancelAll();
  // 2. отписать собственные хуки, если не RAII
  for (uint64_t id : my_hook_ids_) Hook_Unsubscribe(id);
  my_hook_ids_.Clear();
  // 3. не трогать UI/orders из фоновых задач
}
```

SDK сам отписывает `Hook_Subscribe`, menu-callbacks, net-перехваты и отменяет jobs по owner-token; но собственные указатели/состояния нужно обнулить.

## 12. Проверка перед релизом

```powershell
just build
just test
just verify
just schema-check
just patterns-check
```

`just verify` проверяет COFF-аудит (whitelist, отсутствие TLS/`__CxxFrameHandler4`), hygiene и тесты.
