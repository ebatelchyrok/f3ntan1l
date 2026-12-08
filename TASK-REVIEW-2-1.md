# Ты — независимый ревьюер. Раунд 2. Код НЕ править.

Задача SAM-61: [6/8] fn:: CRT/STL — полный набор для любых скриптов, по критерию включения, без перегруза (ревью, часть 1/1)
Целевая ветка этого PR: `dev` (diff посчитан против неё).

## ⚠ ПОПРАВКА ВЛАДЕЛЬЦА (2026-12-06, обязательна, отменяет противоречащие места ниже)

**Никаких «фасадов» как идеологии SDK.** Владелец прямо отверг фасадный подход: толстые сгенерированные классы-обёртки, прячущие внутренности и сводящие разработку к уровню игрушки, — запрещены как целевая модель. Ниже по тексту слова «фасад/фасады» читать как отменённые; где задача строилась на них — действует эта поправка.

**Целевая модель — компромисс low-level ↔ нормальная разработка, три равноправных публичных слоя:**

1. **Low-level слой — первоклассный, не escape-hatch.** Прямой типизированный доступ ко всему: поля схемы (чтение/запись), verb'ы тонкой обёрткой 1:1, хэндлы и их внутренности, offset'ы и константы из GameIR, сырые структуры событий/сообщений, прямой order emission. Никаких capability-стен и «detail:: за замком» для автора плагина внутри его песочницы: COFF-контракт и безопасность хоста остаются, но API ничего не прячет. Автор может сделать вручную всё, что делает любой верхний слой.
2. **Core-слой нормальной разработки.** Тонкие прозрачные доменные типы и методы: каждый метод — обозримая обёртка над low-level (видно, во что разворачивается; ноль скрытых аллокаций, скрытого состояния и магии), сильные типы и генерируемые данные (enum'ы, ID, аксессоры полей как прямые get/set, спешлы как типизированные данные). Это удобство, а не опека: автор всегда может спуститься слоем ниже в той же строке логики.
3. **High-level помощники — строго opt-in.** Query-цепочки, комбо-примитивы, симуляция, humanizer и т.п. — сахар поверх, никогда не единственный путь. Любая операция верхнего слоя обязана быть разложимой: документация показывает её low-level эквивалент.

**Критерий приёмки по слоям:** эталонный скрипт можно написать (а) целиком на low-level, (б) целиком на core, (в) смесью — без костылей и без борьбы с API в каждом случае.

---

## Цель

Собственный проброшенный CRT/STL (`fn::`) доводится до состояния «автору скрипта любой сложности не нужно изобретать базовые вещи и не нужно тащить чужой STL в COFF». Дизайн — глава 5 целевого документа ([SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn)). Расширяет [SAM-39](https://linear.app/samariums/issue/SAM-39/sdk-fn-v2-granulyarnost-vmesto-monolita-core-stlhpp).

## Жёсткая рамка: критерий включения (§5.2)

Вещь попадает в `fn::` v2, только если выполняется ВСЁ: (1) нужна в горячем пути плагина или в ABI-контракте (возвращается из verb'ов, входит в сигнатуры SDK); (2) её нельзя получить из SDK-типов (второй вектор при живом `dota::Vec3` запрещён); (3) не требует исключений, RTTI, TLS, глобальных конструкторов и не тянет CRT сверх whitelist `CrtApi`; (4) детерминированно укладывается в квоту модуля, ресурсы — только в owner-модели хоста (свип при unload). Не проходит — выводится: `JsonWriter` и широкое форматирование/парсинг строк — в тулчейн/хост и `detail`-утилиты; `Variant/Tuple` общего назначения — только там, где нужны внутри exec.

## Работа

1. **Разбор монолита.** `core_stl.hpp` (134 КБ / 3528 строк) разбирается на гранулярные заголовки по одному понятию, три тира (§5.3): T0 core (option/result/span/fn/defer/enum_flags/hash/bits/stop_token/time) всегда; T1 containers+algo по надобности; T2 exec+math. Агрегаторов-монолитов нет; включение одного заголовка не тянет транзитивно больше своего тира.
2. **Бюджеты с гейтом.** T0 ≤ 25 КБ исходника суммарно, T0+T1 ≤ 70 КБ, весь `fn::` v2 ≤ 120 КБ; CI считает размер и граф включений — перешагнувший заголовок = fail. Отдельный гейт: инстанцирования не порождают externals вне whitelist (существующий аудит `.obj`).
3. **Добор недостающего — по сценариям, не по фантазии.** Сначала список сценариев скриптов/автоматизаций (из эталонов \[1/8\] и глав 6–8): что каждый реально дёргает из рантайма. Кандидаты на добор сверять со списком: комбинаторы `Option`/`Result` (`map/and_then/filter/unwrap_or_else`, стиль Rust), итераторные адаптеры над span (`enumerate/zip/chain/windows/chunks` — ленивые, без аллокаций), `SmallVec`, `RingBuffer`, `FixedMap/Set/Queue/Stack`, `BitSet`, сортировки и алгоритмы над span, `Pcg32` + распределения, скалярная математика (clamp/lerp/ease/интерполяции), время и дедлайны, `defer`/scope-guards, форматирование уровня `FormatStr` из `CrtApi`, диагностика для разработки (assert с сообщением, лог-обёртка, профилировочные счётчики тика). Каждый кандидат: проходит критерий — в набор с тестом; не проходит — в список осознанных исключений в `docs/fn_runtime.md` с причиной.
4. **Заимствования оформлять честно.** В `docs/fn_runtime.md`: таблица «механизм → откуда (Rust/P2300/rayon/Go/…) → наша форма в COFF-ограничениях → почему именно так». Заимствование ради моды без сценария — не включать.
5. **Аллокационная дисциплина — контракт тиров.** T0 не аллоцирует вообще; T1 — только через политики Quota/Scratch/Fixed; T2 не аллоцирует на операцию. Политики видны в типах (`Vec` с политикой), а не в комментариях.

## Критерии приёмки

* Монолита нет; бюджеты и граф включений гейтятся в CI и зелёны.
* `docs/fn_runtime.md`: полный состав по тирам, таблица заимствований, список осознанных исключений.
* Каждый заголовок T0/T1 — с юнит-тестами; эталонные плагины \[1/8\] не используют ничего вне `fn::` + SDK для базовой работы.

## Правила для автономного агента (общие для всех задач набора)

* Источник правды по дизайну — целевой документ SDK (777 строк, 13 глав), целиком залитый комментариями в [SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn), файл в репозитории владельца: `docs/` проекта и разборы референсов Umbrella / Melonity / Octarine (wrapper-master) / VScript. Перед работой прочитать релевантные главы целиком, не по оглавлению.
* Архитектура платформы НЕ пересматривается и альтернативы не предлагаются: C++-плагины → COFF → host loader/core → `CoreApiTable`; COFF-контракт как данность: без исключений, без RTTI, без TLS, whitelist externals, квота хипа 16 MiB на модуль, capability-фильтрация таблицы, hot reload. Игровой поток один; сырой ABI и хуки — host-only.
* Дисциплина кода — ponytail (full): наименьшее изменение, полностью решающее задачу; лестница YAGNI → stdlib/`fn::` → существующий механизм платформы → минимум кода. Никаких костылей и заглушек, возвращающих правдоподобные значения: платформа чего-то не умеет — тип это показывает (`Option` / `Result<_, NotProven>` / отсутствие capability).
* Перед работой проверить скиллы в `~/skills/` и следовать подходящим; если скилла под подзадачу нет — искать через мета-скиллы (find-skills / universal-skill-finder), проверять найденное перед установкой.
* Каждый PR: сборка + существующие сьюты зелёны, аудит `.obj` на externals вне whitelist, новые публичные методы — с тестами на MockWorld. Done ставит только владелец; итог задачи — PR + комментарий в issue с тем, что сделано, какими гейтами проверено и что осталось.
* Живая игра агенту недоступна: всё, что требует live-проверки, оформляется как MockWorld/офлайн-гейт + явный пункт «нужна живая проверка владельца» в комментарии, а не как тихая заглушка.

## Комментарии к задаче (включая поправки владельца — сверять diff и с ними)
### samariums · 2026-12-06
Ревью владельца (Muse, 2026-12-06, PR #13): REQUEST_CHANGES (уже была Todo). Формальный APPROVE бота поллера этим ревью superseded. Блокеры: (1) PR dirty. (2) Сборка не гонялась при снятии зонтичных инклюдов с 9 заголовков и массовой замене std::→fn:: — нужен зелёный CI. (3) Пины бюджетов подняты (T0 92112→96256, all →300118) вместо дизайн-целей T0 ≤25КБ / весь fn ≤120КБ (факт ~94КБ/~293КБ) — anti-growth pin принимать осознанно, не молча. (4) BoundNanoTime() теперь −1.0 вместо 0.0 при отсутствии часов — проверить всех потребителей, не только fn::NowSeconds. (5) speculate.hpp: SnapshotView forward-declared как struct — сверить class-key с реальным объявлением (MSVC C4099).

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер. PR f3ntan1l #13: dirty — мерж невозможен, несмотря на APPROVE бота (он расходится с ревью Muse). Блокеры: сборка не гонялась после снятия зонтичных инклюдов, бюджеты подняты вместо дизайн-целей (~94КБ при цели T0 ≤25КБ), BoundNanoTime −1.0 вместо 0.0. Rebase + фиксы. В Todo.


## Находки прошлых раундов
### Раунд 1
Ревьюер сам выбрал, что читать: 24 из 50 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/1
VERDICT: REQUEST_CHANGES
[critical] sdk/include/fn/exec.hpp:4203 — `using VariantT = ::fn::Variant<Vs...>` (и `value_type` на 4268) используют `fn::Variant` без `#include "fn/variant.hpp"` (инклуды 3–8: crt/option/parallel/result); после демонтажа зонтиков гранулярный `exec.hpp` не самодостаточен, а в `dota/omni.hpp:62` он идёт раньше `fn/variant.hpp:85` — TU через omni/гранулярно ломаются на lookup `::fn::Variant`, а гейт `justfile:554-583` это не ловит (зависимость без инклуда); из-за этого же неверно `docs/fn_runtime.md:92-94` («ни один tiered-заголовок его не включает»).
[major] docs/fn_runtime.md:167 — бюджеты §5.3 не выполнены: T0 ≈94 КБ при цели ≤25 КБ, весь `fn/` ≈293 КБ при цели ≤120 КБ; пины `justfile:541-543` (96256/300118) — антирост, а не дизайн-цели, гейт зелёный как антирост, но критерий из работы не закрыт (вне follow-up `str`/`Variant` прогон до целей не доводится).
[minor] sdk/include/dota/omni.hpp:61 — «полная гранулярная поверхность» неполна: `fn/math.hpp` (и прямой `fn/time.hpp`) в списке нет (time лишь транзитивно через `fn/fn.hpp:78`), потребители через omni без прямого инклуда math не получают.
[minor] plugins/tinker_brain.cpp:415 — `std::hypot` + `#include <cmath>` остались (аналогично 430, 577, 688, 860; `plugins/sam68_stacker.cpp:84`), в `fn/math.hpp` нет `Hypot` — коффи-миграция скалярной математики неполна (хост даёт `hypotf` как Math-ext, поэтому это не externals-fail, а пробел покрытия `fn::`).

Проверь по текущему diff, что эти находки закрыты. НЕ поднимай заново то, что уже исправлено. REQUEST_CHANGES — только за по-прежнему открытые или новые critical/major.

## Diff этого PR (против базовой ветки)
```
 TASK-SURVEY-1.md                                   | 220 +++++-------
 TASK-SURVEY-2.md                                   | 293 +++++++---------
 TASK-SURVEY-3.md                                   | 384 +++++++--------------
 TASK-SURVEY-4.md                                   | 305 ++++++++--------
 TASK-SURVEY-5.md                                   | 331 ++++++++----------
 TASK-SURVEY-6.md                                   | 340 +++++++++---------
 docs/fn_runtime.md                                 | 186 ++++++++++
 justfile                                           | 103 ++++--
 plugins/sam68_stacker.cpp                          |   4 +-
 plugins/tinker_brain.cpp                           |  67 ++--
 sdk/include/dota/arena_soa.hpp                     |   2 +-
 sdk/include/dota/async.hpp                         |   3 +-
 sdk/include/dota/awareness.hpp                     |   2 +-
 sdk/include/dota/combat.hpp                        |   2 +-
 sdk/include/dota/detail/runtime_bind.hpp           |  18 +-
 sdk/include/dota/engine_io.hpp                     |   1 +
 sdk/include/dota/entities.hpp                      |  10 +-
 sdk/include/dota/entity_map.hpp                    |   4 +-
 sdk/include/dota/events.hpp                        |   1 +
 .../dota/generated/game_event_payloads.gen.hpp     |   4 +-
 sdk/include/dota/human.hpp                         |   4 +-
 sdk/include/dota/low.hpp                           |   2 +-
 sdk/include/dota/match_objects.hpp                 |   2 +
 sdk/include/dota/menu_and_callbacks.hpp            |   1 +
 sdk/include/dota/omni.hpp                          |  27 +-
 sdk/include/dota/par_query.hpp                     |   3 +-
 sdk/include/dota/phase.hpp                         |   2 +-
 sdk/include/dota/snapshot.hpp                      |   2 +-
 sdk/include/dota/tactical_intelligence.hpp         |   3 +-
 sdk/include/dota/units.hpp                         |   5 +-
 sdk/include/dota/vscript_global.hpp                |   1 +
 sdk/include/fn/algo.hpp                            |   2 +-
 sdk/include/fn/bitset.hpp                          |   2 +-
 sdk/include/fn/core_stl.hpp                        |  50 +--
 sdk/include/fn/crt.hpp                             |   3 +
 sdk/include/fn/exec.hpp                            |   5 +-
 sdk/include/fn/ext.hpp                             |  22 +-
 sdk/include/fn/fixed.hpp                           |   1 -
 sdk/include/fn/fn.hpp                              |   1 +
 sdk/include/fn/math.hpp                            |  53 +++
 sdk/include/fn/parallel.hpp                        |   2 +-
 sdk/include/fn/rand.hpp                            |   2 -
 sdk/include/fn/scratch.hpp                         |   2 +-
 sdk/include/fn/speculate.hpp                       |   9 +-
 sdk/include/fn/str.hpp                             |   2 +-
 sdk/include/fn/task.hpp                            |   4 +-
 sdk/include/fn/time.hpp                            |  74 ++++
 sdk/include/nx/core_stl.hpp                        |   9 +-
 tests/fentanyl_sdk_tests.cpp                       |  68 +++-
 49 files changed, 1405 insertions(+), 1238 deletions(-)

diff --git a/docs/fn_runtime.md b/docs/fn_runtime.md
new file mode 100644
index 00000000..02af1f3c
--- /dev/null
+++ b/docs/fn_runtime.md
@@ -0,0 +1,186 @@
+# fn:: runtime v2 — состав, тиры, заимствования, исключения
+
+Источник: `SDK-DESIGN-RU.md` гл. 5 (критерий включения §5.2, тиры §5.3).
+Статус SAM-61: монолит-контент разобран (SAM-39), зонтичные включения из
+гранулярных заголовков убраны, `fn/ext.hpp`, `fn/core_stl.hpp` и
+`nx/core_stl.hpp` удалены (tombstones), остались `fn/time.hpp` +
+`fn/math.hpp`. Зонтиков больше нет: все `dota/`-потребители включают
+гранулярные заголовки напрямую, `dota/omni.hpp` перечисляет полную
+гранулярную поверхность (проверяет `just fn-budget-check`).
+
+## 1. Состав по тирам
+
+Правило: заголовок включает только свой тир или ниже; `fn/crt.hpp` +
+`fn/mem.hpp` — фундамент, разрешены всем. Проверка: `just fn-budget-check`.
+Граница с `dota/`: T2 (`exec`/`parallel`/`task`/`speculate`) вправе включать
+только `dota/detail/abi_autogen.hpp` (Jobs ABI) и `dota/units.hpp` (`Duration`
+таймаутов; собственный `<cmath>` `units.hpp` убран — остался только через
+`dota/types.hpp` с Vec-математикой хоста). Сам `fn::`-код `<cmath>` не
+вызывает никогда: скалярная математика — только через `fn/math.hpp`
+(гейт банит прямые `<cmath>`/`<cstdio>`/`<algorithm>` в `fn/`, `.obj`-аудит
+ловит externals); полный вывод `Duration` в лёгкий `dota/detail`-тип —
+follow-up, требующий прогона сборки.
+
+### T0 core — всегда; не аллоцирует вообще
+
+| Заголовок | Понятие | Аллокации |
+|---|---|---|
+| `fn/crt.hpp` | `CrtApi` (Quota/Scratch/Time/Format/Math/Panic), `FN_ASSERT`, `InitCrt` | нет |
+| `fn/mem.hpp` | `QuotaPolicy`, `ScratchPolicy`, coro-frame alloc | точка входа политик |
+| `fn/option.hpp` | `Option<T>` + `Map/Filter/AndThen/OrElse/Tap`, `Tuple` (для exec), `Ok/Err`, `co_await` | нет |
+| `fn/result.hpp` | `Result<T,E>` + `Map/MapErr/AndThen/OrElse/Tap/TapErr`, `co_await` | нет |
+| `fn/span.hpp` | `ArrayView<T>` (ptr+size, trivially copyable) | нет |
+| `fn/fn.hpp` | `Fn<R(Args...)>` (SBO-делегат 32 байта) + тонкий реэкспорт T0 | нет |
+| `fn/defer.hpp` | `Defer` (scope guard, CTAD) | нет |
+| `fn/enum_flags.hpp` | `EnumFlags<E>` | нет |
+| `fn/hash.hpp` | FNV-1a 32/64, `HashValue`, `HexEncode/HexDecode` | нет |
+| `fn/bits.hpp` | `PopCount/CLZ/CTZ/Rotl/Rotr` | нет |
+| `fn/stop_token.hpp` | `StopSource`/`StopToken` (POD-указатель) | нет |
+| `fn/time.hpp` | `Deadline` (wall-clock), `NowSeconds()`/`HasClock()` (часы требуют `InitCrt`+`NanoTime`, иначе `FN_ASSERT`; `Remaining` знаковый, без клампа) | нет |
+
+### T1 containers+algo — по надобности; аллокации только через политики типов
+
+| Заголовок | Понятие | Политика |
+|---|---|---|
+| `fn/vec.hpp` | `Vec<T,N,Policy>`, `SmallVec` (=Quota), `TempVec` (=Scratch) | в типе |
+| `fn/flat_map.hpp` | `FlatMap<K,V,Policy>` (open addressing) | в типе |
+| `fn/fixed.hpp` | `FixedSet/Map/Stack/Queue<N>` (без роста, fail — `false`/`nullptr`) | нет |
+| `fn/ring_buffer.hpp` | `RingBuffer<T,Cap>` | нет |
+| `fn/bitset.hpp` | `FixedBitset<N>` | нет |
+| `fn/strbuf.hpp` | `FormatFloat`, `StrBuf<N>`, `Str`, `Format` над `CrtApi::FormatStr` | Quota/нет |
+| `fn/str.hpp` | Trim/Split/Join/Parse*/case (views, без аллокаций) | нет |
+| `fn/algo.hpp` | sort/find/transform/heap/partition/`Clamp/Lerp` над span (stable) | нет |
+| `fn/rand.hpp` | `Pcg32`, `Range/Shuffle/NextFloat` | нет |
+| `fn/scratch.hpp` | `ScratchAllocSpan`, `ScratchVec` (арена тика, LIFO) | арена хоста |
+| `fn/scratch_kv.hpp` | `KvNode` (парсинг KV без аллокаций) | нет |
+| `fn/sleeper.hpp` | `Sleeper`/`Interval`, `FN_ONCE_EVERY` (game-time) | нет |
+| `fn/variant.hpp` | `Variant` + `Overload` (см. отклонения †; вне T1-суммы гейта до переноса в exec) | нет |
+
+### T2 exec+math — асинхронность/математика; не аллоцирует на операцию
+
+| Заголовок | Понятие |
+|---|---|
+| `fn/exec.hpp` | сендеры P2300-подмножества, `SyncWait`, планировщики GameTick/WorkerPool |
+| `fn/parallel.hpp` | `par::` bulk/for/map-reduce/`BestBy`/`par_find`/`par_minmax` поверх Jobs ABI |
+| `fn/task.hpp` | `JoinHandle`, `Scope`, `spawn` (structured concurrency) |
+| `fn/speculate.hpp` | `speculate(policy, variants...)` — детерминированный выбор первого (SAM-60) |
+| `fn/math.hpp` | `Sqrt/Sin/Cos/Atan2` 1:1 над CrtApi + `Hypot` (overflow-safe, собран над `Sqrt` без нового Crt-верба; без `<cmath>` в COFF; требуют `InitCrt`, иначе `FN_ASSERT`) |
+
+## 2. Отклонения (в рантайме, против буквы §5.3 — осознанно)
+
+- `variant.hpp` публичен, хотя §5.3 оставляет Variant только внутри exec:
+  потребители — тесты и тестовый плагин (`TargetAdvice`); перенос внутрь exec
+  до появления потребителя в сендерах сломает их вслепую. Перенос — когда exec
+  реально потребует Variant.
+- `str.hpp` не ужа́т: `Split/Join/JsonWriter` живут здесь, хотя §5.2 выводит
+  их в хост/`detail`. Причина: единственный потребитель — тесты; переносу нужен
+  несуществующий test→host include-край. Вывод — вместе с ним.
+- `fn/core_stl.hpp` и `nx/core_stl.hpp` — удалены (tombstones с `#error`,
+  как `fn/ext.hpp`); compat-зонтика больше нет. Все `dota/`-потребители
+  (`snapshot.hpp`, `phase.hpp`, `entities.hpp`, `async.hpp`, `combat.hpp`,
+  `human.hpp`, `par_query.hpp`, `arena_soa.hpp`, `entity_map.hpp`,
+  `tactical_intelligence.hpp`, `awareness.hpp`, `low.hpp`,
+  `generated/game_event_payloads.gen.hpp`) включают гранулярные заголовки
+  напрямую; плюс `events.hpp` + `fn/fn.hpp`, `vscript_global.hpp` /
+  `menu_and_callbacks.hpp` / `engine_io.hpp` + `fn/strbuf.hpp`.
+  `dota/omni.hpp` перечисляет полную гранулярную поверхность.
+  `umbrella_parity.hpp` в списке нет: это include-only шим поверх домов
+  `dota/*` (ноль `fn/`-инклюдов), а не потребитель гранулярных заголовков;
+  зонтики `fn/core_stl.hpp` / `nx/core_stl.hpp` / `fn/ext.hpp` запрещены
+  гейтом `just fn-budget-check`, инклюды самого шима `umbrella_parity.hpp` —
+  refgate G12 (`just refgate-check`).
+- † `fn/variant.hpp` вне тирового учёта гейта до переноса в exec: единственный
+  tiered-включатель — `fn/exec.hpp` (WhenAny-`Variant`, самодостаточность
+  гранулярного заголовка — порядок в `dota/omni.hpp` больше не важен);
+  остальные включают его напрямую (`dota/omni.hpp:86`; зонтик
+  `core_stl.hpp` — tombstone), поэтому транзитивное tier-замыкание гейта явно
+  исключает untiered-ребро `variant`, а T0/T1-суммы его не считают; попадание
+  в T1-сумму потребовало бы перезакрепления пина вслепую — отложено до
+  переноса. `$all`-сумма гейта при этом намеренно покрывает все `fn/*.hpp`,
+  включая `variant.hpp` и `core_stl.hpp` (антирост-пин общего размера,
+  не тировый бюджет).
+
+## 3. Осознанные исключения (не входят — по критерию §5.2)
+
+| Кандидат | Почему не входит |
+|---|---|
+| Адаптеры span (`enumerate/zip/chain/windows/chunks`) | Ни один сценарий эталонов/гл. 6–8 не требует ленивых view: цикл по span + `par::` покрывают; удобство без сценария — не критерий |
+| Ease-кривые/интерполяции | Сценария нет (humanizer — в L3/сахар SMT-других задач); `Clamp/Lerp` в `algo.hpp` покрывают гейны/бленды |
+| Распределения сверх `Range/Shuffle/NextFloat` (Bernoulli/normal/exp) | Компонуются в одну строку на месте; сценария под именованный примитив нет |
+| Лог-обёртка | В `CrtApi` нет `Log`-верба — sink отсутствует, обёртке не на чем стоять |
+| Профилировочные счётчики тика | Та же причина: считать некуда отдавать без транспорта хоста |
+| Широкое форматирование/парсинг (`printf/scanf/iostream`-уровень) | Вне whitelist CRT; покрыто `StrBuf::Format` + `FormatFloat` |
+| `<cmath>/<cstdio>/<algorithm>` в COFF напрямую | Ловится аудитом `.obj` (externals вне whitelist); замены: `fn/math.hpp`, `StrBuf`, `fn/algo.hpp` |
+| Исключения/RTTI/TLS/global-конструкторы | Запрещены COFF-контрактом как класс |
+
+## 4. Заимствования — честно
+
+| Механизм | Откуда | Наша форма в COFF-ограничениях | Почему так |
+|---|---|---|---|
+| `Option/Result` + комбинаторы | Rust | Значения (без `std::optional`), `noexcept`, `co_await` вместо `?` | `?` нет без исключений; await — нулевой оверхед в корутинах задач |
+| `Fn` SBO-делегат | `std::function` | 32-байтный inline-буфер, без кучи/RTTI | Куча запрещена квотой тика, RTTI — контрактом |
+| `FlatMap` | robin_hood/F14 | Упрощённый open addressing + tombstones, политика в типе | Полный SwissTable не влезает в бюджет тира |
+| `Pcg32` | семейство PCG (O'Neill) | Только генератор + равномерные индексы/шаффл | Минимум под детерминированные роллы; без `<random>` (тянет CRT) |
+| Сендеры/адаптеры | P2300/`std::execution` | Подмножество без исключений/RTTI/TLS, `ExecError` вместо `exception_ptr` | Полный P2300 требует типовой инфраструктуры с аллокациями |
+| `StopToken` | P2300 `stop_token` | POD-указатель на `atomic<bool>` владельца | Токен копируется в джобы; владение — только у источника плагина |
+| `Defer` | Go `defer` | RAII-класс + CTAD, без макроса | Макросы пользователю запрещены (гигиена поверхности) |
+| `Sleeper`/`Deadline` | game-loop cooldowns / deadline-aware scheduling (§6.1, §6.6) | Game-time гейт + wall-дедлайн над `CrtApi` | Два часовых домена игры нельзя смешивать молча |
+| `ScratchVec`/арена | bump/frame-арены | LIFO + watermark хоста, graceful `Result` | Квота тика, свип при unload — owner-модель хоста |
+| `StableSort`/хип | libc++-алгоритмы | In-place, stable, `noexcept`-условный | Аллокациям в T1 здесь не место |
+
+Заимствование ради моды без сценария — не включается (см. §3).
+
+## 5. Слои: low-level ↔ core ↔ high-level (поправка владельца 2026-12-06)
+
+- **Low-level (первоклассный):** прямые вызовы `CrtApi` (`InitCrt` + таблица через `fn::CrtApiTable()`),
+  ручные `QuotaAlloc`-буферы, сырые verb'ы. Ничего не спрятано: любой метод core
+  разворачивается в видимую low-level последовательность.
+- **Core (нормальная разработка):** заголовки §1 — тонкие прозрачные типы,
+  ноль скрытых аллокаций/состояния.
+- **High-level (строго opt-in):** `exec`/`parallel`/`task`/`speculate`,
+  query-цепочки `dota::`. Каждая операция имеет low-level эквивалент (примеры
+  ниже) — сахар никогда не единственный путь.
+
+Тройной пример — гейт кулдауна + нормализация направления (один смысл,
+три записи; так пишется эталонный скрипт в любом из слоёв):
+
+```cpp
+// (a) целиком low-level: сырые часы + таблица CRT, ручная арифметика.
+const fn::CrtApi* crt = fn::CrtApiTable();
+float now = crt->GameTime();
+if (now >= next_at_) {
+  next_at_ = now + 0.5f;
+  float len = crt->Sqrt(dx * dx + dy * dy);
+  if (len >= 1.0f) { dx /= len; dy /= len; }
+}
+// (б) целиком core: те же операции именованными типами.
+if (gate_.TryAcquire(0.5f)) {
+  float len = fn::Sqrt(dx * dx + dy * dy);
+  if (len >= 1.0f) { dx /= len; dy /= len; }
+}
+// (в) смесь: доменный запрос + core-гейт в одной строке логики
+// (имена — из эталона sam68_stacker: Camps, Sleeper-гейт, MoveTo).
+if (auto camp = Camps::NearestUnclear(me.GetAbsOrigin());
+    camp && gate_.TryAcquire(StackerTuning::kOrderGap))
+  me.MoveTo(camp->Center(), Enum::OrderPriority::StandardCast);
+```
+
+## 6. Бюджеты и гейты
+
+Статус числовых целей §5.3 в SAM-61: НЕ ВЫПОЛНЕНО — критерий этим раундом не
+закрыт (открыт, см. follow-up ниже). Дизайн-цели (§5.3): T0 ≤ 25 КБ,
+T0+T1 ≤ 70 КБ, весь `fn::` ≤ 120 КБ. Факт (антирост-пины
+`just fn-budget-check`, T0 ≤ 96256 Б ≈ 94 КБ, весь `fn/` ≤ 300118 Б ≈ 293 КБ;
+T0 раздут корутинной машинерией `Option`/`Result` под exec — shared cost
+с задачами гл. 6). Поднятие пинов (T0 92112→96256, all →300118) принято
+осознанно как антирост-мера — запрет дальнейшего роста, а не согласие
+с превышением дизайн-целей; сами цели не меняются (зафиксировано по итогам
+ревью владельца 2026-12-06 — REQUEST_CHANGES, PR #13). Миграция
+`dota/`-потребителей с зонтика выполнена в этом раунде (зонтики удалены,
+см. §2); для самих целей остался только вывод `str`-утилит и `Variant`
+(§2) — то есть не в одну задачу (follow-up: вывод `str`/`Variant`).
+Зелёный `just fn-budget-check` фиксирует отсутствие роста от измеренного
+факта и граф включений по тирам (включая транзитивное замыкание и
+`variant`-исключение, см. §2), а не соответствие дизайн-целям; до follow-up
+гейт держит антирост-пины (включая `time.hpp`/`math.hpp` SAM-61); `verify`
+плюс аудит `.obj` ловят externals вне whitelist.
diff --git a/justfile b/justfile
index a0df6e20..7b217999 100644
--- a/justfile
+++ b/justfile
@@ -222,6 +222,8 @@ test:
 verify:
     $ErrorActionPreference = 'Stop'
     python .agents/skills/fentanyl-sdk-engineering/scripts/verify_sdk_production.py
+    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
+    just fn-budget-check
     exit $LASTEXITCODE
 
 
@@ -505,51 +507,106 @@ vscript-coverage-check:
     Write-Host ("ok vscript coverage: {0} facade rows implemented" -f $fac.Count) -ForegroundColor Green
     exit 0
 
-# fn:: granularity budgets (SAM-39, SDK-DESIGN-RU.md ch. 5.3): tier source
-# totals must not grow, and conformant headers may only include the same or
-# a lower tier (foundation crt/mem always allowed). Pinned 2026-12-04;
-# design end-state targets are T0 <= 25KB, T0+T1 <= 70KB, all <= 120KB
-# (after str slimming, variant relocation, consumer migration). Grandfathered
-# umbrellas (core_stl.hpp facade, ext.hpp, str.hpp and other legacy
-# facade-consumers) are exempt by name until migrated.
+# fn:: granularity budgets (SAM-39/SAM-61, SDK-DESIGN-RU.md ch. 5.3): tier
+# source totals must not grow, and every tiered header may only include the
+# same or a lower tier (foundation crt/mem always allowed), proven over the
+# TRANSITIVE closure: including a header must not pull more than its tier,
+# directly or indirectly. SAM-61 removed all exemptions: no tiered header
+# includes an umbrella; ext.hpp is deleted. $all intentionally pins the TOTAL
+# fn/ source size (every fn/*.hpp: tiered plus the tombstones and
+# untiered variant.hpp) as an anti-growth
+# pin, not a tier budget — "variant вне тирового учёта" (docs/fn_runtime.md
+# §2) covers the T0/T1 sums (tiered-only); the transitive tier-closure check
+# exempts the untiered variant edge (sole tiered includer: fn/exec.hpp).
+# Umbrella edges are banned repo-wide: no sdk header may include
+# fn/core_stl.hpp or nx/core_stl.hpp (both are tombstones, like ext.hpp);
+# dota/omni.hpp lists the full granular surface explicitly.
+# Direct <cmath>/<cstdio>/<algorithm>/<random>/<iostream> in fn/ headers is
+# banned (round 2): scalar math via fn/math.hpp, strings via fn/strbuf.hpp,
+# algorithms via fn/algo.hpp; the fn T2 dota/ edge stays abi_autogen.hpp
+# (Jobs ABI) + units.hpp (Duration timeouts), enforced by the T2 dota/ edge
+# check below (exact per-header allowlist, not just a prefix).
+# Pins: T0 92112 + time.hpp (1818B measured) + churn slack = 96256;
+# T1 unchanged (no T1 additions); all 296022 + time.hpp + math.hpp (1056B
+# measured) + churn slack = 300118. Design end-state targets are T0 <= 25KB,
+# T0+T1 <= 70KB, all <= 120KB (needs str slimming, variant relocation,
+# consumer migration — tracked in docs/fn_runtime.md §2/§6, not this task).
+# Conscious acceptance (owner review 2026-12-06, PR #13): ratchet pins stay
+# until that follow-up lands; design-target pins now would fail the gate
+# against measured facts (~94KB T0 / ~293KB all).
+# The check prints actuals: re-pin exact numbers from CI output if red.
 # just fn-budget-check
 [script("pwsh", "-NoLogo", "-NoProfile", "-File")]
 fn-budget-check:
     $ErrorActionPreference = 'Stop'
-    $t0max = 92112
+    $t0max = 96256
     $t1max = 108851
-    $allmax = 296022
-    $t0 = @('crt','mem','option','result','span','fn','defer','enum_flags','hash','bits','stop_token')
+    $allmax = 300118
+    $t0 = @('crt','mem','option','result','span','fn','defer','enum_flags','hash','bits','stop_token','time')
     $t1 = @('vec','flat_map','strbuf','ring_buffer','scratch_kv','fixed','bitset','algo','rand','sleeper','str','scratch')
-    $t2 = @('exec','parallel','task')
+    $t2 = @('exec','parallel','task','speculate','math')
     $tier = @{}
     foreach ($h in $t0) { $tier[$h] = 0 }
     foreach ($h in $t1) { $tier[$h] = 1 }
     foreach ($h in $t2) { $tier[$h] = 2 }
     $tier['crt'] = -1; $tier['mem'] = -1
-    $exempt = @('core_stl','ext','str','fixed','algo','rand','parallel','task','scratch','bitset')
     $s0 = 0; $s1 = 0
-    foreach ($h in ($t0 + $t1)) {
+    $deps = @{}
+    foreach ($h in ($t0 + $t1 + $t2)) {
+        $deps[$h] = @(Select-String -Path "sdk/include/fn/$h.hpp" -Pattern '#include "fn/([a-z_]+)\.hpp"' | ForEach-Object { $_.Matches.Groups[1].Value } | Select-Object -Unique)
+    }
+    foreach ($h in ($t0 + $t1 + $t2)) {
         $f = "sdk/include/fn/$h.hpp"
         if (-not (Test-Path $f)) { Write-Error "fn-budget-check FAIL: missing sdk/include/fn/$h.hpp"; exit 1 }
         $s = (Get-Item $f).Length
-        if ($tier[$h] -le 0) { $s0 += $s } else { $s1 += $s }
-        $coreStl = Select-String -Path $f -Pattern '#include "fn/(core_stl|ext)\.hpp"' | Select-Object -First 1
-        if ($coreStl -and $exempt -notcontains $h) { Write-Error "fn-budget-check FAIL: conformant $h.hpp must not include the facade ($($coreStl.Line.Trim()))"; exit 1 }
-        $inc = Select-String -Path $f -Pattern '#include "fn/([a-z_]+)\.hpp"' | ForEach-Object { $_.Matches.Groups[1].Value } | Select-Object -Unique
-        foreach ($d in $inc) {
-            if ($d -eq 'core_stl' -or $d -eq 'ext') { continue }
-            if ($exempt -contains $h) { continue }
-            if (-not $tier.ContainsKey($d)) { Write-Error "fn-budget-check FAIL: $h.hpp includes untiered fn/$d.hpp"; exit 1 }
-            if ($tier[$d] -gt $tier[$h]) { Write-Error "fn-budget-check FAIL: tier $($tier[$h]) file $h.hpp includes higher-tier fn/$d.hpp"; exit 1 }
+        if ($tier[$h] -le 0) { $s0 += $s } elseif ($tier[$h] -eq 1) { $s1 += $s }
+        $umbrella = Select-String -Path $f -Pattern '#include "fn/(core_stl|ext)\.hpp"' | Select-Object -First 1
+        if ($umbrella) { Write-Error "fn-budget-check FAIL: tiered $h.hpp must not include an umbrella ($($umbrella.Line.Trim()))"; exit 1 }
+        $sysBad = Select-String -Path $f -Pattern '#include <(cmath|cstdio|algorithm|random|iostream)>' | Select-Object -First 1
+        if ($sysBad) { Write-Error "fn-budget-check FAIL: tiered $h.hpp must not include <$($sysBad.Matches.Groups[1].Value)> directly (use fn/math.hpp, fn/strbuf.hpp, fn/algo.hpp)"; exit 1 }
+        $seen = @{}
+        $queue = [System.Collections.Generic.List[string]]::new()
+        $queue.Add($h)
+        $qi = 0
+        while ($qi -lt $queue.Count) {
+            $cur = $queue[$qi]; $qi++
+            if ($seen.ContainsKey($cur)) { continue }
+            $seen[$cur] = $true
+            if ($deps.ContainsKey($cur)) {
+                foreach ($d in $deps[$cur]) { if (-not $seen.ContainsKey($d)) { $queue.Add($d) } }
+            }
+        }
+        $seen.Remove($h)
+        foreach ($d in $seen.Keys) {
+            if ($d -eq 'core_stl' -or $d -eq 'ext' -or $d -eq 'variant') { continue }
+            if (-not $tier.ContainsKey($d)) { Write-Error "fn-budget-check FAIL: $h.hpp pulls untiered fn/$d.hpp transitively"; exit 1 }
+            if ($tier[$d] -gt $tier[$h]) { Write-Error "fn-budget-check FAIL: tier $($tier[$h]) file $h.hpp pulls higher-tier fn/$d.hpp transitively"; exit 1 }
         }
     }
+    $tombstoned = @('sdk/include/fn/core_stl.hpp', 'sdk/include/nx/core_stl.hpp', 'sdk/include/fn/ext.hpp')
+    foreach ($t in $tombstoned) {
+        if (-not (Test-Path $t)) { Write-Error "fn-budget-check FAIL: missing tombstone $t"; exit 1 }
+        $tombErr = Select-String -Path $t -Pattern '#error' | Select-Object -First 1
+        if (-not $tombErr) { Write-Error "fn-budget-check FAIL: $t must stay a tombstone (#error, no re-exports)"; exit 1 }
+        $tombInc = Select-String -Path $t -Pattern '#include "fn/[a-z_]+\.hpp"' | Select-Object -First 1
+        if ($tombInc) { Write-Error "fn-budget-check FAIL: tombstone $t must not include fn/ headers ($($tombInc.Line.Trim()))"; exit 1 }
+    }
+    $umbrellaUsers = @(Get-ChildItem sdk/include -Filter *.hpp -Recurse | Select-String -Pattern '#include\s+"(fn|nx)/core_stl\.hpp"')
+    if ($umbrellaUsers.Count -ne 0) { Write-Error ("fn-budget-check FAIL: umbrella include banned, use granular fn/ headers: " + $umbrellaUsers[0].Path + ":" + $umbrellaUsers[0].LineNumber + " " + $umbrellaUsers[0].Line.Trim()); exit 1 }
+    $omniUmbrella = Select-String -Path 'sdk/include/dota/omni.hpp' -Pattern '#include "(fn/core_stl|nx/core_stl|fn/ext)\.hpp"' | Select-Object -First 1
+    if ($omniUmbrella) { Write-Error "fn-budget-check FAIL: dota/omni.hpp must use granular fn/ headers, not an umbrella ($($omniUmbrella.Line.Trim()))"; exit 1 }
+    $t2dota = @{ exec = @('dota/detail/abi_autogen.hpp', 'dota/units.hpp'); parallel = @('dota/detail/abi_autogen.hpp'); task = @('dota/detail/abi_autogen.hpp', 'dota/units.hpp'); speculate = @(); math = @() }
+    foreach ($h in $t2) {
+        $got = @(Select-String -Path "sdk/include/fn/$h.hpp" -Pattern '#include "(dota/[^"]+)"' | ForEach-Object { $_.Matches.Groups[1].Value } | Select-Object -Unique | Sort-Object)
+        $want = @($t2dota[$h] | Sort-Object)
+        if (Compare-Object $got $want) { Write-Error ("fn-budget-check FAIL: T2 $h.hpp dota/ edge must stay [" + ($want -join ', ') + "] (got [" + ($got -join ', ') + "])"); exit 1 }
+    }
     $all = (Get-ChildItem sdk/include/fn/*.hpp | Measure-Object Length -Sum).Sum
     Write-Host ("fn tiers: T0={0} (max {1}), T1={2} (max {3}), all={4} (max {5})" -f $s0, $t0max, $s1, $t1max, $all, $allmax)
     if ($s0 -gt $t0max) { Write-Error 'fn-budget-check FAIL: T0 source total grew'; exit 1 }
     if ($s1 -gt $t1max) { Write-Error 'fn-budget-check FAIL: T1 source total grew'; exit 1 }
     if ($all -gt $allmax) { Write-Error 'fn-budget-check FAIL: fn/ source total grew'; exit 1 }
-    Write-Host "ok fn budgets hold (T0+T1 tiers, include graph acyclic by tier)" -ForegroundColor Green
+    Write-Host "ok fn budgets hold (all tiers, include graph acyclic by tier)" -ForegroundColor Green
     exit 0
 
 
diff --git a/plugins/sam68_stacker.cpp b/plugins/sam68_stacker.cpp
index 94ab4724..a006f4f4 100644
--- a/plugins/sam68_stacker.cpp
+++ b/plugins/sam68_stacker.cpp
@@ -19,7 +19,7 @@
 
 #include <dota/omni.hpp>
 
-#include <cmath>
+#include <fn/math.hpp>
 
 using namespace dota;
 using namespace dota::literals;
@@ -81,7 +81,7 @@ public:
             if (!gate_.TryAcquire(StackerTuning::kOrderGap)) return;
             const Vector me_pos = me.Pos().ValueOr(Vector{});
             Vector dir{center.x - me_pos.x, center.y - me_pos.y, 0.0f};
-            const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
+            const float len = fn::Hypot(dir.x, dir.y);
             if (len < 1.0f) {
                 dir = Vector{1.0f, 0.0f, 0.0f};
             } else {
diff --git a/plugins/tinker_brain.cpp b/plugins/tinker_brain.cpp
index 4d123244..f88b588a 100644
--- a/plugins/tinker_brain.cpp
+++ b/plugins/tinker_brain.cpp
@@ -1,10 +1,11 @@
 #include <dota/omni.hpp>
 #include <sdk/tinker_services.hpp>
 
-#include <algorithm>
+#include <fn/algo.hpp>
+#include <fn/math.hpp>
+#include <fn/strbuf.hpp>
+
 #include <array>
-#include <cmath>
-#include <cstdio>
 
 using namespace dota;
 using namespace dota::literals;
@@ -219,7 +220,7 @@ private:
             m += (gain > 0.0f) ? gain : TinkerBrainPolicy::kArcaneManaFallback.value;
         }
         if (auto sr = me.Item<items::SoulRing>(); sr && CanUseItem(me, *sr)) {
-            int32_t max_hp = (std::max)(1, me.MaxHealth().ValueOr(0));
+            int32_t max_hp = (fn::Max)(1, me.MaxHealth().ValueOr(0));
             if (static_cast<float>(me.Health().ValueOr(0)) >= static_cast<float>(max_hp) * TinkerBrainPolicy::kSoulRingMinHpFrac) {
                 m += TinkerBrainPolicy::kSoulRingMana.value;
             }
@@ -232,13 +233,13 @@ private:
         if (lvl < 1) return 0.0f;
         float per_robot = march_.DamagePerRobot();
         if (per_robot <= 0.0f) {
-            per_robot = TinkerBrainPolicy::kMarchTableDmg[std::clamp(lvl - 1, 0, 3)];
+            per_robot = TinkerBrainPolicy::kMarchTableDmg[fn::Clamp(lvl - 1, 0, 3)];
         }
         return per_robot * TinkerBrainPolicy::kMarchRobotsPerCast * (1.0f + me.SpellAmplification());
     }
 
     float RearmChannelTime() const noexcept {
-        int32_t lvl = std::clamp(rearm_.Level(), 1, 3);
+        int32_t lvl = fn::Clamp(rearm_.Level(), 1, 3);
         return kRearmChannel[lvl - 1];
     }
 
@@ -360,7 +361,7 @@ private:
         float kc = keen_.ManaCost()  > 0.0f ? keen_.ManaCost().value  : TinkerBrainPolicy::kKeenCostFallback.value;
         float mc = march_.ManaCost() > 0.0f ? march_.ManaCost().value : TinkerBrainPolicy::kMarchCostFallback.value;
         float rc = rearm_.ManaCost() > 0.0f ? rearm_.ManaCost().value : TinkerBrainPolicy::kRearmCostFallback.value;
-        float chain = CanCastSpell(me, march_) ? mc : (std::max)(ui_escape_mana_.Get() + rc, rc + mc);
+        float chain = CanCastSpell(me, march_) ? mc : (fn::Max)(ui_escape_mana_.Get() + rc, rc + mc);
         float short_mana = chain - (me.Mana().ValueOr(0.0f) - kc);
 
         if (short_mana > 0.0f) {
@@ -410,13 +411,13 @@ private:
         float maxr = kMarchCastRange - TinkerBrainPolicy::kMarchRangeBuffer.units;
         AngleDeg theta{(w_arm_ == 2) ? kWXArmB : kWXArmA};
         float dx = aim.x - me_pos.x, dy = aim.y - me_pos.y;
-        float dl = std::hypot(dx, dy);
+        float dl = fn::Hypot(dx, dy);
         if (dl <= 1.0f) return aim;
 
         float rad = theta.AsRadians().value();
-        float ct = std::cos(rad), st = std::sin(rad);
+        float ct = fn::Cos(rad), st = fn::Sin(rad);
         float ux = dx / dl, uy = dy / dl;
-        float d  = (std::min)(maxr, dl);
+        float d  = (fn::Min)(maxr, dl);
         return {me_pos.x + (ux * ct - uy * st) * d, me_pos.y + (ux * st + uy * ct) * d, aim.z};
     }
 
@@ -425,13 +426,13 @@ private:
         Vec3 aim = ss.aim;
         float ux = ss.paired ? (ss.partner_center.x - aim.x) : (aim.x - me_pos.x);
         float uy = ss.paired ? (ss.partner_center.y - aim.y) : (aim.y - me_pos.y);
-        float ul = std::hypot(ux, uy);
+        float ul = fn::Hypot(ux, uy);
         if (ul < 1.0f) { ux = 1.0f; uy = 0.0f; } else { ux /= ul; uy /= ul; }
 
         AngleDeg spin{90.0f * static_cast<float>(cast_idx)};
         float rad = spin.AsRadians().value();
-        float rx = ux * std::cos(rad) - uy * std::sin(rad);
-        float ry = ux * std::sin(rad) + uy * std::cos(rad);
+        float rx = ux * fn::Cos(rad) - uy * fn::Sin(rad);
+        float ry = ux * fn::Sin(rad) + uy * fn::Cos(rad);
         return {me_pos.x + rx * kMultiWOffset, me_pos.y + ry * kMultiWOffset, aim.z};
     }
 
@@ -440,8 +441,8 @@ private:
         if (!bottle || !CanUseItem(me, *bottle) || bottle->Charges() <= 0) return;
 
         bool at_fountain = me.Pos().ValueOr(Vector{}).Dist2D(srv_->FriendlyFountainPos()) < TinkerBrainPolicy::kFountainOuterRadius.units;
-        float max_hp     = static_cast<float>((std::max)(1, me.MaxHealth().ValueOr(0)));
-        float max_mana   = (std::max)(1.0f, me.MaxMana().ValueOr(0.0f));
+        float max_hp     = static_cast<float>((fn::Max)(1, me.MaxHealth().ValueOr(0)));
+        float max_mana   = (fn::Max)(1.0f, me.MaxMana().ValueOr(0.0f));
 
         if (at_fountain) {
             if (me.Mana().ValueOr(0.0f) < max_mana - TinkerBrainPolicy::kFountainRefillEps ||
@@ -475,7 +476,7 @@ private:
                 return;
             }
         }
-        float max_hp = static_cast<float>((std::max)(1, me.MaxHealth().ValueOr(0)));
+        float max_hp = static_cast<float>((fn::Max)(1, me.MaxHealth().ValueOr(0)));
         if (fsm_ == FSMState::Engage &&
             deficit >= TinkerBrainPolicy::kSoulRingMana.value &&
             static_cast<float>(me.Health().ValueOr(0)) >= max_hp * TinkerBrainPolicy::kSoulRingMinHpFrac) {
@@ -486,7 +487,7 @@ private:
     }
 
     bool HandlePanic(heroes::Tinker me, float now_t) {
-        float max_hp = static_cast<float>((std::max)(1, me.MaxHealth().ValueOr(0)));
+        float max_hp = static_cast<float>((fn::Max)(1, me.MaxHealth().ValueOr(0)));
         float frac = static_cast<float>(me.Health().ValueOr(0)) / max_hp;
 
         if (frac < kPanicHp) {
@@ -572,12 +573,12 @@ private:
         if (spot_.stand_spot.paired) {
             float ux = spot_.stand_spot.partner_center.x - spot_.center.x;
             float uy = spot_.stand_spot.partner_center.y - spot_.center.y;
-            float ul = (std::max)(1.0f, std::hypot(ux, uy));
+            float ul = (fn::Max)(1.0f, fn::Hypot(ux, uy));
             ux /= ul; uy /= ul;
             const Vector me_pos = me.Pos().ValueOr(Vector{});
             float ox = me_pos.x - aim.x, oy = me_pos.y - aim.y;
-            float along = std::abs(ox * ux + oy * uy);
-            float perp  = std::abs(-ox * uy + oy * ux);
+            float along = fn::Abs(ox * ux + oy * uy);
+            float perp  = fn::Abs(-ox * uy + oy * ux);
             engage_ok = (d <= kArriveDist) || (along <= kBoxAlong && perp <= kBoxPerp);
         } else {
             engage_ok = (d <= kArriveDist) || (me.Pos().ValueOr(Vector{}).Dist2D(aim) <= kEngageCoverDist);
@@ -634,12 +635,12 @@ private:
         const Vector me_pos_w = me.Pos().ValueOr(Vector{});
         float dref = me_pos_w.Dist2D(spot_.stand_spot.aim);
 
-        if (std::abs(me_pos_w.x - wg_prev_hero_.x) + std::abs(me_pos_w.y - wg_prev_hero_.y) > TinkerBrainPolicy::kWaveJitterEps.units) {
+        if (fn::Abs(me_pos_w.x - wg_prev_hero_.x) + fn::Abs(me_pos_w.y - wg_prev_hero_.y) > TinkerBrainPolicy::kWaveJitterEps.units) {
             wg_samples_ = 0;
             wg_close_ema_ = 0.0f;
         } else if (now_t > wg_prev_t_ && wg_prev_t_ > 0.0f) {
             float rate = (wg_prev_dref_ - dref) / (now_t - wg_prev_t_);
-            if (std::abs(rate) <= TinkerBrainPolicy::kSpeedClamp) {
+            if (fn::Abs(rate) <= TinkerBrainPolicy::kSpeedClamp) {
                 wg_close_ema_ = (wg_samples_ > 0)
                     ? (wg_close_ema_ * TinkerBrainPolicy::kEmaKeep + rate * TinkerBrainPolicy::kEmaNew)
                     : rate;
@@ -683,7 +684,7 @@ private:
             if (srv_->ChannelThreatNear(me.Pos().ValueOr(Vector{}), &threat_pos)) {
                 const Vector me_pos_t = me.Pos().ValueOr(Vector{});
                 float dx = me_pos_t.x - threat_pos.x, dy = me_pos_t.y - threat_pos.y;
-                float dl = (std::max)(1.0f, std::hypot(dx, dy));
+                float dl = (fn::Max)(1.0f, fn::Hypot(dx, dy));
                 float step = TinkerBrainPolicy::kThreatRetreatDist.units;
                 orders_->SubmitMoveTo(me, {me_pos_t.x + dx / dl * step, me_pos_t.y + dy / dl * step, me_pos_t.z}, Enum::OrderPriority::StandardCast);
                 return;
@@ -749,7 +750,7 @@ private:
 
         uint8_t budget = MarchesForTier(spot_.Tier());
         if (spot_.stand_spot.paired) {
-            budget = (std::max)(budget, MarchesForTier(spot_.PartnerTier()));
+            budget = (fn::Max)(budget, MarchesForTier(spot_.PartnerTier()));
             if (spot_.stand_spot.is_clip_pair) budget += TinkerBrainPolicy::kClipPairBonusCasts;
         }
         if (march_casts_ >= budget) {
@@ -804,7 +805,7 @@ private:
             }
         }
 
-        uint8_t wbudget = (std::min)({spot_.shove_casts, static_cast<uint8_t>(ui_wave_max_w_.Get()), uint8_t{2}});
+        uint8_t wbudget = (fn::Min)((fn::Min)(spot_.shove_casts, static_cast<uint8_t>(ui_wave_max_w_.Get())), uint8_t{2});
         if (march_casts_ >= wbudget) {
             EngageReplan();
             return;
@@ -855,7 +856,7 @@ private:
 
         Vec3 fpos = srv_->FriendlyFountainPos();
         float dx = fpos.x - spot_.center.x, dy = fpos.y - spot_.center.y;
-        float dl = (std::max)(1.0f, std::hypot(dx, dy));
+        float dl = (fn::Max)(1.0f, fn::Hypot(dx, dy));
         float flee = TinkerBrainPolicy::kStackFleeDist.units;
         orders_->SubmitMoveTo(me, {spot_.center.x + dx / dl * flee, spot_.center.y + dy / dl * flee, me.Pos().ValueOr(Vector{}).z}, Enum::OrderPriority::Refill);
     }
@@ -865,8 +866,8 @@ private:
         float dist_fountain = me.Pos().ValueOr(Vector{}).Dist2D(fpos);
         bool in_fountain = dist_fountain < TinkerBrainPolicy::kFountainInnerRadius.units;
 
-        float max_hp   = static_cast<float>((std::max)(1, me.MaxHealth().ValueOr(0)));
-        float max_mana = (std::max)(1.0f, me.MaxMana().ValueOr(0.0f));
+        float max_hp   = static_cast<float>((fn::Max)(1, me.MaxHealth().ValueOr(0)));
+        float max_mana = (fn::Max)(1.0f, me.MaxMana().ValueOr(0.0f));
 
         if (in_fountain) {
             if (!CanCastSpell(me, keen_) && fountain_rearms_ < TinkerBrainPolicy::kMaxFountainRearms) {
@@ -875,7 +876,7 @@ private:
                     return;
                 }
             }
-            float mthresh = (std::min)(max_mana, (std::max)(max_mana * kRefillFrac, ui_escape_mana_.Get()));
+            float mthresh = (fn::Min)(max_mana, (fn::Max)(max_mana * kRefillFrac, ui_escape_mana_.Get()));
             if (static_cast<float>(me.Health().ValueOr(0)) >= max_hp * kRefillFrac && me.Mana().ValueOr(0.0f) >= mthresh) {
                 fountain_rearms_ = 0;
                 fsm_ = FSMState::Decide;
@@ -925,10 +926,10 @@ private:
         }
         if (auto scr = Draw::WorldToScreen(me.Pos().ValueOr(Vector{}))) {
             static constexpr std::array<const char*, 4> kStateNames = {"DECIDE", "MOVE", "ENGAGE", "RETURN"};
-            char buf[64];
-            std::snprintf(buf, sizeof(buf), "TINKER [%s] | MP: %.0f",
-                          kStateNames[static_cast<size_t>(fsm_)], me.Mana().ValueOr(0.0f));
-            Draw::Text(*scr, buf, Color::TinkerText(), TinkerBrainPolicy::kOverlayFontSize);
+            fn::StrBuf<64> sb;
+            sb << "TINKER [" << kStateNames[static_cast<size_t>(fsm_)] << "] | MP: ";
+            sb.AppendFloatFmt(me.Mana().ValueOr(0.0f), 0);
+            Draw::Text(*scr, sb.View(), Color::TinkerText(), TinkerBrainPolicy::kOverlayFontSize);
         }
     }
 };
diff --git a/sdk/include/dota/detail/runtime_bind.hpp b/sdk/include/dota/detail/runtime_bind.hpp
index 47ee0314..3469f682 100644
--- a/sdk/include/dota/detail/runtime_bind.hpp
+++ b/sdk/include/dota/detail/runtime_bind.hpp
@@ -2,7 +2,7 @@
 
 #include "dota/detail/abi_autogen.hpp"
 #include "sdk/foundation.hpp"
-#include "fn/core_stl.hpp"
+#include "fn/crt.hpp"
 
 namespace dota::detail {
 
@@ -10,7 +10,21 @@ inline ::sdk::HostRuntimeTable g_BoundHostRt{};
 inline ::fn::CrtApi            g_BoundFnCrt{};
 
 inline double BoundNanoTime() noexcept {
-    return (g_Api && g_Api->Clock_GetRealTime) ? static_cast<double>(g_Api->Clock_GetRealTime()) : 0.0;
+    // Negative when the host clock is unavailable (mirrors
+    // exec::detail::ExecNowSec): callers must not mistake "no clock" for the
+    // epoch. Consumer audit (SAM-61, all direct NanoTime readers):
+    // fn/time.hpp HasClock() probes `>= 0.0`, NowSeconds() FN_ASSERTs on a
+    // negative reading (loud abort, never silent 0.0); fn/exec.hpp
+    // ExecNowSec() is the only other reader and passes -1.0 through — every
+    // one of its consumers holds it: SyncWaitTimeout/SyncWait,
+    // JoinHandle::Join, Scope::JoinAll guard `t0 >= 0.0` (unbounded spin
+    // without a clock); IsExpired maps now < 0 to "cannot know, never expire";
+    // TickQuantum::OverBudget maps either stamp < 0 to false; with_deadline /
+    // timeout seeds map now < 0 to deadline -1.0 (none). No other NanoTime
+    // consumers exist. Out of this contract: dota/spaces.hpp Clocks::Real()
+    // reads Clock_GetRealTime directly with its own 0.0f fallback and has no
+    // in-tree callers, so the -1.0 switch does not reach it.
+    return (g_Api && g_Api->Clock_GetRealTime) ? static_cast<double>(g_Api->Clock_GetRealTime()) : -1.0;
 }
 
 inline float BoundGameTime() noexcept {
diff --git a/sdk/include/dota/omni.hpp b/sdk/include/dota/omni.hpp
index 6b8be0ee..2e4116c2 100644
--- a/sdk/include/dota/omni.hpp
+++ b/sdk/include/dota/omni.hpp
@@ -60,10 +60,33 @@
 #include "dota/world_objects.hpp"
 #include "fn/span.hpp"
 #include "fn/exec.hpp"
-#include "fn/ext.hpp"
+#include "fn/algo.hpp"
+#include "fn/bitset.hpp"
+#include "fn/fixed.hpp"
+#include "fn/rand.hpp"
+#include "fn/scratch.hpp"
+#include "fn/str.hpp"
 #include "fn/parallel.hpp"
 #include "fn/speculate.hpp"
 #include "fn/stop_token.hpp"
 #include "fn/task.hpp"
-#include "nx/core_stl.hpp"
+// Granular fn/ surface (SAM-61): the exact former core_stl.hpp umbrella
+// content, listed explicitly — no umbrella edge (umbrellas removed in
+// round 1: fn/core_stl.hpp, nx/core_stl.hpp and fn/ext.hpp are tombstones).
+// dota/omni.hpp stays a dota-level convenience aggregate, enforced by
+// fn-budget-check (umbrella-include ban plus tier closure).
+#include "fn/fn.hpp"
+#include "fn/vec.hpp"
+#include "fn/flat_map.hpp"
+#include "fn/strbuf.hpp"
+#include "fn/sleeper.hpp"
+#include "fn/ring_buffer.hpp"
+#include "fn/scratch_kv.hpp"
+#include "fn/variant.hpp"
+#include "fn/math.hpp"
+#include "fn/time.hpp"
 #include "sdk/foundation.hpp"
+
+// NOTE: the backward-compat alias `namespace nx = ::fn` (AGENTS.md) lives in
+// dota/entities.hpp — the common root of all nx:: users — so it precedes
+// every use even for direct includes bypassing this aggregate.
diff --git a/sdk/include/fn/exec.hpp b/sdk/include/fn/exec.hpp
index 8c95e5f6..6629d2c7 100644
--- a/sdk/include/fn/exec.hpp
+++ b/sdk/include/fn/exec.hpp
@@ -2,8 +2,11 @@
 
 #include "dota/detail/abi_autogen.hpp"
 #include "dota/units.hpp"
-#include "fn/core_stl.hpp"
+#include "fn/crt.hpp"
+#include "fn/option.hpp"
 #include "fn/parallel.hpp"
+#include "fn/result.hpp"
+#include "fn/variant.hpp"
 
 #include <atomic>
 #include <cstddef>
diff --git a/sdk/include/fn/fn.hpp b/sdk/include/fn/fn.hpp
index 10bc5709..bc979e05 100644
--- a/sdk/include/fn/fn.hpp
+++ b/sdk/include/fn/fn.hpp
@@ -10,6 +10,7 @@
 #include "fn/hash.hpp"
 #include "fn/bits.hpp"
 #include "fn/stop_token.hpp"
+#include "fn/time.hpp"
 
 namespace fn {
 
diff --git a/sdk/include/fn/math.hpp b/sdk/include/fn/math.hpp
new file mode 100644
index 00000000..db468991
--- /dev/null
+++ b/sdk/include/fn/math.hpp
@@ -0,0 +1,53 @@
+#pragma once
+
+// fn:: scalar math 1:1 over the CrtApi whitelist (no <cmath> in COFF:
+// <cmath> lowers to host-CRT calls on some configs, which the .obj audit
+// rejects as externals outside the whitelist). Thin wrappers, no hidden
+// state — the low-level layer is the CrtApi table call itself.
+//
+// Binding contract: InitCrt with the Math verb required; unbound calls
+// FN_ASSERT (no COFF math imports outside the whitelist; fn_runtime.md §1).
+
+#include "fn/crt.hpp"
+
+namespace fn {
+
+inline float Sqrt(float v) noexcept {
+  FN_ASSERT(detail::g_Crt && detail::g_Crt->Sqrt,
+            "fn::CrtApi::Sqrt not initialized");
+  return detail::g_Crt->Sqrt(v);
+}
+
+inline float Sin(float v) noexcept {
+  FN_ASSERT(detail::g_Crt && detail::g_Crt->Sin,
+            "fn::CrtApi::Sin not initialized");
+  return detail::g_Crt->Sin(v);
+}
+
+inline float Cos(float v) noexcept {
+  FN_ASSERT(detail::g_Crt && detail::g_Crt->Cos,
+            "fn::CrtApi::Cos not initialized");
+  return detail::g_Crt->Cos(v);
+}
+
+inline float Atan2(float y, float x) noexcept {
+  FN_ASSERT(detail::g_Crt && detail::g_Crt->Atan2,
+            "fn::CrtApi::Atan2 not initialized");
+  return detail::g_Crt->Atan2(y, x);
+}
+
+// Overflow-safe hypotenuse composed over the Sqrt verb (CrtApi has no Hypot
+// verb, and <cmath> is banned in COFF): scaled so x*x can never overflow —
+// hypotf-equivalent for finite inputs, unlike Sqrt(x*x + y*y).
+inline float Hypot(float x, float y) noexcept {
+  FN_ASSERT(detail::g_Crt && detail::g_Crt->Sqrt,
+            "fn::CrtApi::Sqrt not initialized");
+  float ax = x < 0.0f ? -x : x;
+  float ay = y < 0.0f ? -y : y;
+  float m = ax > ay ? ax : ay;
+  if (m == 0.0f) return 0.0f;
+  float r = (ax < ay ? ax : ay) / m;
+  return m * detail::g_Crt->Sqrt(1.0f + r * r);
+}
+
+} // namespace fn
diff --git a/sdk/include/fn/time.hpp b/sdk/include/fn/time.hpp
new file mode 100644
index 00000000..facdd2a9
--- /dev/null
+++ b/sdk/include/fn/time.hpp
@@ -0,0 +1,74 @@
+#pragma once
+
+// fn:: one-shot deadlines over the CrtApi wall clock (no <chrono>, no TLS,
+// no allocations). Sleeper (fn/sleeper.hpp) is the game-time cooldown gate
+// ("every N sec"); Deadline is the timeout/budget check ("until T").
+// Wall seconds come from CrtApi::NanoTime; game-time deadlines live in
+// Sleeper, never here.
+//
+// Clock contract: wall-clock reads require InitCrt with NanoTime. HasClock()
+// probes availability (verb bound AND the host clock behind it answers >= 0.0);
+// NowSeconds()/After()/Expired()/Remaining() FN_ASSERT without it
+// (same loud contract as fn/math — a silent 0.0 would turn After(60) on a
+// dead clock into At(60), which never expires). At/ExpiredAt/RemainingAt are
+// pure constexpr and need no host. ExecNowSec instead returns a -1.0 sentinel
+// (its call sites spin unbounded without a clock); time.hpp has no fallback.
+
+#include "fn/crt.hpp"
+
+namespace fn {
+
+// True when a usable wall clock is available: the CrtApi table with a
+// NanoTime verb is bound AND the host clock behind it answers >= 0.0
+// (BoundNanoTime() returns -1.0 when Clock_GetRealTime is absent, which is
+// "no clock", never the epoch).
+inline bool HasClock() noexcept {
+  if (!detail::g_Crt || !detail::g_Crt->NanoTime)
+    return false;
+  return detail::g_Crt->NanoTime() >= 0.0;
+}
+
+// Host wall-clock seconds. Aborts when the table, the NanoTime verb, or the
+// host clock behind it is absent (missing clock != epoch).
+inline double NowSeconds() noexcept {
+  FN_ASSERT(detail::g_Crt && detail::g_Crt->NanoTime,
+            "fn::CrtApi::NanoTime not initialized");
+  const double now = detail::g_Crt->NanoTime();
+  FN_ASSERT(now >= 0.0, "fn::CrtApi::NanoTime unavailable");
+  return now;
+}
+
+// One-shot deadline: poll Expired()/Remaining() in the hot loop. At() is
+// pure constexpr (unit-testable without a host); only After() reads the clock.
+class Deadline {
+  double at_ = 0.0;
+
+  constexpr explicit Deadline(double at) noexcept : at_(at) {}
+
+public:
+  constexpr Deadline() noexcept = default;
+
+  static Deadline After(double seconds) noexcept {
+    return Deadline(NowSeconds() + seconds);
+  }
+  static constexpr Deadline At(double at_seconds) noexcept {
+    return Deadline(at_seconds);
+  }
+
+  constexpr bool ExpiredAt(double now) const noexcept { return now >= at_; }
+  // Signed: negative after expiry (overshoot == lateness, no clamp).
+  constexpr double RemainingAt(double now) const noexcept {
+    return at_ - now;
+  }
+
+  bool Expired() const noexcept { return ExpiredAt(NowSeconds()); }
+  double Remaining() const noexcept { return RemainingAt(NowSeconds()); }
+};
+
+static_assert(Deadline::At(10.0).RemainingAt(4.0) == 6.0,
+              "fn::Deadline remaining math");
+static_assert(!Deadline::At(10.0).ExpiredAt(9.9) &&
+                  Deadline::At(10.0).ExpiredAt(10.0),
+              "fn::Deadline expiry boundary is inclusive");
+
+} // namespace fn

```

## План автора (PLAN.md)
# SAM-61 — план (служебный, в коммит не попадает)

Контекст: ветка содержит коммиты прошлой попытки (PR #13); ревью владельца
2026-12-06 — REQUEST_CHANGES, 5 блокеров. Shell недоступен (bubblewrap сломан)
и сборка/тесты локально запрещены правилами — проверка только чтением кода,
зелёный CI даст поллер после PR.

- [x] 1. Прочитать поправку владельца (слои low-level/core/opt-in), ponytail-скилл.
- [x] 2. Блокер (5) speculate.hpp class-key: forward `struct SnapshotView`
      == реальному `struct SnapshotView` (dota/snapshot.hpp:51) — C4099 нет,
      правок не нужно.
- [x] 3. Блокер (4) BoundNanoTime −1.0: полный аудит потребителей.
      NanoTime-читатели: time.hpp HasClock/NowSeconds, exec.hpp ExecNowSec.
      Потребители ExecNowSec: SyncWaitTimeout/SyncWait, JoinHandle::Join,
      Scope::JoinAll (t0>=0), IsExpired, OverBudget/TickOverBudget,
      with_deadline/timeout-сиды. Все держат −1.0. Отдельно: dota/spaces.hpp
      Clocks::Real читает сырой верб напрямую (свой 0.0f-фолбэк,
      внутри дерева вызовов нет) — вне blast radius.
- [ ] 4. Правка: дополнить аудит-комментарий в runtime_bind.hpp полным
      списком потребителей (сейчас перечислены только 3 спин-сайта).
- [ ] 5. Правка: docs/fn_runtime.md §6 — убрать вводящее «подтверждено ревью»,
      пины — антирост-мера, зафиксированная по итогам REQUEST_CHANGES.
- [ ] 6. Блокеры (1)(2): dirty-PR/rebase и зелёный CI — за поллером
      (мне запрещены git-операции и локальная сборка); итог — комментарий
      для поллера в финальном отчёте.


## Что проверять (по AGENTS.md репозитория и по задаче)
- Соответствие задаче, её комментариям и плану: сделано именно то, что просили; каждый шаг плана отражён в diff; нет лишних изменений сверх плана и тронутых запретных зон. Поправки владельца в комментариях имеют приоритет над описанием.
- Если PR меняет GitHub workflows: сверь триггеры с целевой веткой PR выше. Workflow с `on.pull_request.branches`, не включающим целевую ветку, НИКОГДА не запустится на этом PR — это major, даже если сам YAML идеален. То же — paths-фильтры, не покрывающие изменённые файлы.
- Баги: логика, граничные случаи, off-by-one, гонки, утечки ресурсов, необработанные ошибки, неверные предположения о данных.
- Безопасность: инъекции, секреты в коде, ослабленные проверки, небезопасные вызовы.
- Качество: следуй скиллу ponytail-review из ~/skills/ — переусложнение, мёртвый код, дубли, абстракции ради абстракций — это находки.
- Стиль и конвенции проекта из AGENTS.md.

## Формат ответа — строго
Первая строка: `VERDICT: APPROVE` или `VERDICT: REQUEST_CHANGES`
REQUEST_CHANGES — только если есть находки уровня critical или major (реальный баг, дыра, нарушение задачи/архитектуры). Minor и стиль — в APPROVE списком.
Если проблема не в самом коде, а в отсутствии доказательства, которое агент на этой машине получить НЕ может (скриншоты или кадры симулятора, проверка на живом устройстве, живая игра, ручной прогон) — это НЕ major и НЕ повод для REQUEST_CHANGES: оформи отдельной строкой `[owner-check] что именно должен проверить владелец` — поллер передаст это владельцу, а вердикт по таким пунктам не блокируется.
Дальше — находки, по одной на строку: `[critical|major|minor] файл:строка — что не так и почему это баг/риск`. Если находок нет — строка `Находок нет.`
Ты ничего не исправляешь и не пишешь в файлы — только этот текст.
