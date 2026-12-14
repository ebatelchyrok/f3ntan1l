# Лёгкий старт: скрипт за 10 минут (без реверса)

> Для человека, который никогда не открывал IDA и не знает, что такое Schema.
> Весь словарный запас — ниже. Всё остальное пишет кодогенератор.

## 1. Скелет (копипаста)

```cpp
#include <dota/script.hpp>
using namespace dota;

class MyScript {
public:
  bool OnLoad() { return true; }
  void OnUnload() {}
  void OnUpdate() {
    if (!dx::InGame()) return;
    CHero me = dx::MyHero();
    if (!dx::Ready(me)) return;
    if (dx::TryLastHit(me)) return;   // деньги
  }
  void OnDraw() {}
};
DOTA_SCRIPT(MyScript)
```

Полный живой пример: [easy_script.cpp](../plugins/easy_script.cpp).
Сборка: `just build-plugins`. В игре открой страницу меню `easy/`.

## 2. Читать мир — 5 функций

| Хочу | Код |
|---|---|
| Я жив и могу действовать | `dx::Ready(me)` |
| HP/MP % | `dx::HpPct(me)`, `dx::MpPct(me)` |
| Дистанция | `dx::Dist2D(me, target)`, `dx::InRange(me, target, 1200.0f)` |
| Враги рядом | `for (CHero e : dx::Enemies(me, 900.0f))` |
| Сколько врагов | `dx::EnemiesNear(me, 1200.0f)` |
| Крип под ластхит | `if (auto c = dx::BestLastHit(me)) ...` |

`1200.0f == 1200\_u`, `0.5f == 0.5\_s` — float принимает везде в `dx::`.
Строгие `Distance/Duration` принимают и обычные числа: `1200.0f == 1200_u`.

## 3. Делать — 7 функций

| Хочу | Код |
|---|---|
| Добить крипа | `dx::TryLastHit(me)` |
| Ударить / пойти / стоять | `dx::TryAttack(me, target)`, `dx::TryMoveTo(me, pos)`, `dx::TryHold(me)` |
| Каст по цели | `dx::TryCastOn(spell, target)` или `dx::TryCastOn(me, AbilityId::TinkerLaser, target)` |
| Каст в точку / без цели | `dx::TryCastAt(spell, pos)`, `dx::TryCastNoTarget(spell)` |
| Первый готовый нюк | `dx::TryNuke(me, target)` |
| Предмет по ID | `dx::TryItemOn(me, ItemId::Blink, target)` |
| Купить / сказать / пинг | `dx::TryBuy(ItemId::Blink)`, `dx::Say("gl hf")`, `dx::Ping(pos)` |

Всё возвращает `bool`: `true` — приказ ушёл, `false` — на кулдауне / нет маны / далеко.
Причины "почему нет" — через точный запрос: `spell.CanCast(target) -> Result<bool, CastError>`.

## 4. Настройки в 2 строки

```cpp
dx::Toggle enabled_{"my/enabled", true};
dx::Slider radius_{"my/radius", 900.0f, 100.0f, 1500.0f};
// ...
if (!enabled_.Get()) return;
for (auto e : dx::Enemies(me, radius_.Get())) ...
```

Хост сам отрисует виджеты, сохранит значения, переживёт hot-reload.
Двуязычные подписи: `dx::Tr("Включено", "Enabled")` — русский/английский из языка клиента.

Не пиши виджеты руками: опиши их в `tools/codegen-cue/manifest_<name>.cue`
и сгенерируй (`just gen-config <name>` → `sdk/include/dota/generated/<name>_config.gen.hpp`
со структурой `dota::script::config::<Name>Config`). CUE-валидация ловит
опечатки, неверные диапазоны и чужие `page/` до компиляции; пример —
`plugins/easy_script.cpp` + `manifest_easy.cue`.

`Config::Save("my")` в `OnUnload` — и профиль переживёт перезапуск.

## 5. Правила, которые нельзя ломать (но они не мешают)

* **Никаких строк имён:** `AbilityId::TinkerLaser`, `ItemId::Blink`, `BuffId::Modifier_Stunned` — подскажет автодополнение. Строки типа `GetAbility("tinker_laser")` запрещены и не соберутся — так задумано, чтобы патч не ломал скрипт молча.
* **Никаких `std::vector/string`, `throw`, `new`:** только `fn::Vec/fn::StrBuf/fn::Option`, `if (auto x = ...)`. В DLL-режиме компилятор пропустит, в COFF — упадёт аудит. Пиши сразу на `fn::`.
* **Нативный стиль для своего героя:** `DOTA_HERO_SCRIPT(MyScript, heroes::Tinker)` даёт `OnUpdate(heroes::Tinker me)` — дальше `me.Laser()`, `me.March().CanCastAt(pos)`, `me.Rearm().CanTrigger()`. В обычном `DOTA_SCRIPT`: `if (auto t = dx::LocalAs<heroes::Tinker>()) t->Laser()...` или `me.As<heroes::Tinker>()`.
* **Предикт и геометрия из коробки:** `dx::LeadTarget(target, 0.5f)`, `dx::AimWithCastPoint(spell, target)`, `dx::ClosestPointOnSegment(a, b, p)`, `dx::ClampToRange(from, to, max)` — доджеры и хуки без ручной математики (`CNPC::PredictPos` уже внутри).
* **Анти-флуд ордеров:** `dx::OrderGate gate_; dx::TryMoveToGated(me, gate_, pos)` — дубли в пределах 10 юнитов / 0.1с отбрасываются (боль Umbrella №6 решена один раз, а не в каждом скрипте).
* **События вместо опроса:** сложные реакции — через `OnPrepareUnitOrders(PrepareOrderEvent&)`, `OnParticleCreate/Update/Destroy`, `OnLinearProjectileCreate/Destroy`, `OnModifierCreate/Destroy`, `OnUnitAnimation` (см. `script.hpp`: методы вызываются только если ты их объявил). Опрос (`trackers::`, `World::`) — для простых скриптов.
* **Единые данные на всём:** у каждой способности/предмета есть `DamageDealt()`, `AoERadius()`, `EffectDuration()` (кодоген; ноль если ключу неоткуда взяться) + точные `LaserDamage()`, `SplashRadius()`... для прецизионных расчётов. Один и тот же код работает на любом герое без ветвлений.
* **Никаких `m_fl...` полей и RVA:** `me.GetHealth()`, `dx::HpPct(me)`, `spell.CastRange()` вместо `ReadField`. Сырые `Hash32/Schema` — внутренности хоста, в скриптах не нужны.
* **Один тик — одно решение:** `if (TryLastHit) return; if (TryNuke) return;` Не спамь приказами каждый кадр.

## 6. Что дальше (тот же уровень, глубже)

Варды и руны: `dx::TryWard(me, pos)` ставит обсервер на ближайший VPK-спот с живым `GroundZ`, `dx::HasWard(me, true)` — сентри, `dx::SecondsToRune()` — секунд до руны (0 = уже видно).

Комбо на несколько тиков — `combo::Sequencer seq; seq.Start(me, target, pool); if (seq.Tick(me) != combo::SeqState::Idle) return;` (один шаг в тик, добой Linken, реаим в момент каста, `Done/Aborted/Waiting`).

Всё ниже — тот же типизированный API, просто больше инструментов: типизированные `me.Item<items::Blink>()`, `me.GetAbility<abilities::TinkerLaser>()`, `UnitStream::Filter/MinBy`, `combo::PlanCombo/CommitCombo`, `farm::BestLastHit/SafeFarmSpot`, `fn::Option/Result + Match`, `Jobs_*`, `Hook_Subscribe` для своих трекеров. Отдельных «уровней» нет: новичок и эксперт пишут на одном API.

## 7. Если патч сломал скрипт

1. `just dump` (с живой Dota) → `just regen` → `just verify`.
2. Не правишь `generated/*.gen.hpp` руками — правишь вход генератора (`tools/codegen-cue`, `tools/codegen-rs`) и запускаешь `just gen`, либо сообщаешь мейнтейнеру; старые «замороженные» заголовки перегенерации не имеют.
3. `special_key_diff.txt`, `schema-check`, `patterns-check` подскажут, что переименовали.

Живой чек-лист: `just test` (headless) + 2 минуты в демо-режиме Dota с `easy_script`.

## 8. Дальше: скаффолд, сценарии, страницы API (SAM-130)

* Новый плагин из шаблона: `just new-plugin <имя>` (тест прилагается).
* Сценарии MockWorld одной строкой: `tests/scenario_dsl.hpp`.
* Что делает каждый метод API, во что разворачивается и сколько стоит, —
  в `docs/api/` (генератор `tools/api_docs.py`, гейт `just docs-check`).
