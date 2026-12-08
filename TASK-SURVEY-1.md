# Ты — независимый ревьюер. Раунд 1. Стадия разведки: код НЕ править, вердикт по существу — позже.

Задача SAM-61: [6/8] fn:: CRT/STL — полный набор для любых скриптов, по критерию включения, без перегруза
Целевая ветка PR: `dev`. Дифф большой — читать его целиком не нужно и вредно: прочитай ровно столько, сколько нужно ТЕБЕ для уверенного вердикта.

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

## Комментарии к задаче
### samariums · 2026-12-06
Ревью владельца (Muse, 2026-12-06, PR #13): REQUEST_CHANGES (уже была Todo). Формальный APPROVE бота поллера этим ревью superseded. Блокеры: (1) PR dirty. (2) Сборка не гонялась при снятии зонтичных инклюдов с 9 заголовков и массовой замене std::→fn:: — нужен зелёный CI. (3) Пины бюджетов подняты (T0 92112→96256, all →300118) вместо дизайн-целей T0 ≤25КБ / весь fn ≤120КБ (факт ~94КБ/~293КБ) — anti-growth pin принимать осознанно, не молча. (4) BoundNanoTime() теперь −1.0 вместо 0.0 при отсутствии часов — проверить всех потребителей, не только fn::NowSeconds. (5) speculate.hpp: SnapshotView forward-declared как struct — сверить class-key с реальным объявлением (MSVC C4099).

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер. PR f3ntan1l #13: dirty — мерж невозможен, несмотря на APPROVE бота (он расходится с ревью Muse). Блокеры: сборка не гонялась после снятия зонтичных инклюдов, бюджеты подняты вместо дизайн-целей (~94КБ при цели T0 ≤25КБ), BoundNanoTime −1.0 вместо 0.0. Rebase + фиксы. В Todo.

--- merge: ниже оба варианта плана автора (HEAD — раунд §4.1 кодом,
origin/dev — раунд orders.rs); оба сохранены, актуальный — HEAD ---
---

### samariums · 2026-12-07
## Ревью владельца (Muse, 2026-12-07, PR #12 → dev, head 15e53afd): REQUEST_CHANGES, в Todo

Блокеры 2026-12-06 закрыты (dirty разрешён, umbrella_parity — шим 26 строк, low:: в основном честный 1:1, 8 эталонов). Новые блокеры: (1) кодоген расходится с файлом — `items.rs:368` эмитит `WorldPos cur = owner.Pos();` при Pos()->Option, `items.gen.hpp:22` поправлен руками; регенерация вернёт некомпилируемый код. (2) Gap-карта не закрыта: в sdk_ideal_gap.md только G-S-03 ✅, итога в SAM-55 нет. (3) §4.1 узаконен allowlist'ом, сырьё публично в CObject. (4) Эталон тянет detail::PhysicalDamageMultiplier, асинхронности сендерами нет, backpressure — polling. (5) docs/plugin-authoring.md — некомпилируемые примеры; шим обещает дома без инклюдов. (6) Убрать TASK-SURVEY-*.md из корня dev. Пп.1 и мусор чинятся малым фикс-PR; CI 0 чеков.

## План автора (PLAN.md) — SAM-63, актуальный (HEAD, раунд §4.1 кодом)
# SAM-63 — план (служебный, в коммит не попадает)

Раунд без shell: сборка/тесты запрещены правилами, shell сломан — только
чтение/поиск/точечные правки. Проверки — сверкой с кодом поиском.

## Блокеры ревью 2026-12-07 — разбор (поиск по дереву, без сборки)

- [x] (1) Кодоген `items.rs:368` vs `items.gen.hpp:22` — В ДЕРЕВЕ УЖЕ СИНХРОННО:
      оба места `Vec3 cur = owner.Pos().ValueOr(Vec3{});`. Поиск
      `owner.Pos()` без `ValueOr` — 0 совпадений. Правок не нужно.
- [ ] (2) Gap-карта: только G-S-03 ✅, итога в SAM-55 нет — карта принадлежит
      аудиту [1/8] (SAM-56), строки других задач правит владелец; здесь только
      честно не трогаем чужое. В отчёт.
- [ ] (3) §4.1: сырьё публично в CObject (`entities.hpp`: `Get(Hash32)`,
      `Read/ReadField/WriteClientField`, `ReadBlob`, `Raw/RawSchema`,
      `VCall/CallVFunc` — часть за `DOTA_BACKEND_DIRECT`). Удаление вслепую
      ломает тесты (`WriteClientField` 5279/10277, `ReadBlob` 5367 в
      `fentanyl_sdk_tests.cpp`) и плагины — нужен CI-раунд. Здесь: убрать
      слово «фасад» из SAM-63-комментариев (поправка владельца), код не трогать.
- [x] (4) Эталоны: поиск `detail::` по `plugins/sam63_*.cpp` — только коммент
      «ноль detail::» в `sam63_farm_assist_low.cpp`; все эталоны — `low::`/
      публичный SDK. `low::PhysicalDamageMultiplier` есть (обёртка над
      канонической `detail::`-формулой, гейт G10math). Async/senders +
      backpressure-цепочки (`.buffer().subscribe`, `let_value`, фазы) в SDK
      отсутствуют (G-E-01/G-P-01 — строки других задач); эталоны честно
      используют caller-buffer + seen-set + `fn::par` — в отчёт как остаток.
- [ ] (5) `docs/plugin-authoring.md` — чиню сверенные нестыковки (ниже).
      «Шим обещает дома без инклюдов»: авторы включают `<dota/omni.hpp>`
      (эталоны) или `<dota/script.hpp>` (тянет `omni.hpp`, script.hpp:220) —
      оба самодостаточны; include-what-you-use проверить только в CI.
- [ ] (6) Убрать `TASK-SURVEY-*.md` из корня — НЕЧЕМ: shell сломан
      (bubblewrap), unsandboxed запрещён, delete-инструмента нет. Список путей
      для поллера — в отчёте.

## Раунд 2 (этот): §4.1 кодом + доки

- [x] `sdk/include/dota/detail/raw.hpp` — НОВЫЙ: `dota::detail::raw::Get/Set/ReadBlob/UtlVector/ResolveRaw/VCall/CallVFunc`; не включается транзитивно.
- [x] `entities.hpp`: из CObject удалены Raw/RawSchema/VCall/CallVFunc/Get(Hash32)/SetClient/WriteClientField/ReadBlob/UtlVector; TryRead/Read/ReadField/ReadEnum переподключены на detail-хелперы напрямую; добавлен `ModuleScope()`.
- [x] `core_entities.hpp`: 2 backend-ветки инлайнят Schema_ResolveRawPtr-контракт.
- [x] `script_surface.gen.hpp` + `tools/codegen-rs/src/schema.rs`: `fields::Write` → `low::SetField(Id, ModuleScope, kHash)` (+ include low.hpp).
- [x] `tests/fentanyl_sdk_tests.cpp`: 4 точки на `fields::Write`/`detail::raw::*` + include raw.hpp.
- [x] `docs/cookbook.md`: пример блобов на `detail::raw` (старый `if (auto blob = ...)` не компилировался).
- [x] `docs/plugin-authoring.md`: меню 

## Состав PR (git diff --stat против `dev`)
```
 TASK-CONFLICT-1.md                                |   18 -
 TASK-REVIEW-3-1.md                                | 3010 ---------------------
 TASK-REVIEW-3-2.md                                |  730 -----
 TASK-SURVEY-1.md                                  |  185 ++
 TASK-SURVEY-3.md                                  |  183 +-
 TASK-SURVEY-4.md                                  |  241 ++
 TASK-SURVEY-5.md                                  |  265 ++
 TASK-SURVEY-6.md                                  |  267 ++
 docs/cookbook.md                                  |   13 +-
 docs/plugin-authoring.md                          |  170 +-
 docs/sdk_ideal_gap.md                             |    2 +-
 plugins/b2_probe.cpp                              |    4 +-
 plugins/clean_mod_example.cpp                     |    6 +-
 plugins/easy_script.cpp                           |    2 +-
 plugins/example_umbrella.cpp                      |    4 +-
 plugins/first_script.cpp                          |    2 +-
 plugins/hud_augmenter.cpp                         |    2 +-
 plugins/industrial_showcase.cpp                   |   10 +-
 plugins/layered_reference.cpp                     |    9 +-
 plugins/safe_auto_farmer.cpp                      |   18 +-
 plugins/sam63_farm_assist.cpp                     |   35 +
 plugins/sam63_farm_assist_low.cpp                 |   83 +
 plugins/sam63_lion_combo.cpp                      |   53 +
 plugins/sam63_lion_combo_low.cpp                  |  193 ++
 plugins/sam63_map_aware.cpp                       |   93 +
 plugins/sam63_map_aware_low.cpp                   |   80 +
 plugins/sam63_threat_par.cpp                      |   70 +
 plugins/sam63_threat_par_low.cpp                  |   94 +
 plugins/sam68_stacker.cpp                         |    9 +-
 plugins/sam68_tinker_farm.cpp                     |   14 +-
 plugins/sam68_ward_tri.cpp                        |    4 +-
 plugins/starter_script.cpp                        |    2 +-
 plugins/tinker_brain.cpp                          |  153 +-
 plugins/tinker_typed_controller.cpp               |    2 +-
 plugins/universal_guardian.cpp                    |    2 +-
 sdk/include/dota/arena_soa.hpp                    |    7 +-
 sdk/include/dota/automation.hpp                   |   18 +-
 sdk/include/dota/channel_state.hpp                |    7 +-
 sdk/include/dota/clash.hpp                        |   91 +-
 sdk/include/dota/combat.hpp                       |   25 +-
 sdk/include/dota/combo.hpp                        |   23 +-
 sdk/include/dota/context.hpp                      |    3 +-
 sdk/include/dota/core_entities.hpp                |  244 +-
 sdk/include/dota/core_objects.hpp                 |   16 +-
 sdk/include/dota/damage.hpp                       |   14 +-
 sdk/include/dota/detail/raw.hpp                   |  131 +
 sdk/include/dota/dx.hpp                           |   43 +-
 sdk/include/dota/dx_combo.hpp                     |    2 +-
 sdk/include/dota/engine_io.hpp                    |  163 +-
 sdk/include/dota/entities.hpp                     |  446 ++-
 sdk/include/dota/farm.hpp                         |   15 +-
 sdk/include/dota/generated/items/items.gen.hpp    |    2 +-
 sdk/include/dota/generated/orders_issue.gen.hpp   |    6 +-
 sdk/include/dota/generated/script_surface.gen.hpp |    6 +-
 sdk/include/dota/hud_ui.hpp                       |    2 +-
 sdk/include/dota/human.hpp                        |   52 +-
 sdk/include/dota/low.hpp                          |  385 +++
 sdk/include/dota/map_aware.hpp                    |   33 +-
 sdk/include/dota/match_objects.hpp                |    2 +-
 sdk/include/dota/menu_and_callbacks.hpp           |   82 +
 sdk/include/dota/monitors.hpp                     |  121 +-
 sdk/include/dota/nav_anim.hpp                     |    2 +-
 sdk/include/dota/omni.hpp                         |    2 +-
 sdk/include/dota/orders.hpp                       |  128 +-
 sdk/include/dota/play.hpp                         |   16 +-
 sdk/include/dota/player_economy.hpp               |   45 +-
 sdk/include/dota/prediction.hpp                   |   31 +-
 sdk/include/dota/query.hpp                        |   63 +-
 sdk/include/dota/save_select.hpp                  |    6 +-
 sdk/include/dota/script.hpp                       |   18 +-
 sdk/include/dota/services.hpp                     |  148 +
 sdk/include/dota/tactical_intelligence.hpp        |   55 +-
 sdk/include/dota/targeting.hpp                    |    4 +-
 sdk/include/dota/threat.hpp                       |   19 +-
 sdk/include/dota/traits.hpp                       |    7 +-
 sdk/include/dota/types.hpp                        |   10 +-
 sdk/include/dota/umbrella_parity.hpp              | 1213 +--------
 sdk/include/dota/vscript_entities.hpp             |    6 +-
 sdk/include/dota/vscript_global.hpp               |    2 +-
 sdk/include/dota/world_objects.hpp                |  208 +-
 tests/fentanyl_sdk_tests.cpp                      |  390 ++-
 tests/test_omni_plugin.cpp                        |   16 +-
 tools/check/canon_names.md                        |  124 +
 tools/check/parity_coverage.md                    |   39 +
 tools/codegen-rs/src/items.rs                     |    2 +-
 tools/codegen-rs/src/orders.rs                    |    4 +-
 tools/codegen-rs/src/schema.rs                    |    6 +-
 tools/refgate/allowlist.txt                       |   31 +-
 tools/refgate/negatives/g11-abi.bad.hpp           |    8 +
 tools/refgate/negatives/g12-umbrella.bad.hpp      |    3 +
 tools/refgate/negatives/g13-getx.bad.hpp          |    5 +
 tools/refgate/refgate.py                          |   68 +
 92 files changed, 4956 insertions(+), 5690 deletions(-)
--- конец HEAD-плана; ниже dev-вариант плана (orders.rs) ---
## План автора (PLAN.md, dev-вариант orders.rs — архив HEAD)
# PLAN.md — SAM-63 (служебный, в коммит не попадает)

---
## План автора (SAM-61, из origin/dev — уже принятый труд, сохранён)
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


## Состав PR (git diff --stat против `dev`)
```
--- начало сводного stat: ниже HEAD-вариант (79 файлов, архив), затем dev-вариант (50 файлов, сохранён) ---
 TASK-CONFLICT-1.md                              |   18 -
 TASK-REVIEW-3-1.md                              | 3010 -----------------------
 TASK-REVIEW-3-2.md                              |  730 ------
 TASK-SURVEY-3.md                                |  183 +-
 TASK-SURVEY-4.md                                |  241 ++
 TASK-SURVEY-5.md                                |  265 ++
 TASK-SURVEY-6.md                                |  267 ++
 docs/plugin-authoring.md                        |   94 +-
 plugins/b2_probe.cpp                            |    4 +-
 plugins/clean_mod_example.cpp                   |    6 +-
 plugins/easy_script.cpp                         |    2 +-
 plugins/example_umbrella.cpp                    |    4 +-
 plugins/first_script.cpp                        |    2 +-
 plugins/hud_augmenter.cpp                       |    2 +-
 plugins/industrial_showcase.cpp                 |   10 +-
 plugins/safe_auto_farmer.cpp                    |   18 +-
 plugins/sam63_farm_assist.cpp                   |   35 +
 plugins/sam63_farm_assist_low.cpp               |   57 +
 plugins/sam63_lion_combo.cpp                    |   53 +
 plugins/sam63_lion_combo_low.cpp                |  115 +
 plugins/sam63_map_aware.cpp                     |   66 +
 plugins/sam63_map_aware_low.cpp                 |   79 +
 plugins/sam63_threat_par.cpp                    |   70 +
 plugins/sam63_threat_par_low.cpp                |   94 +
 plugins/sam68_stacker.cpp                       |    9 +-
 plugins/sam68_tinker_farm.cpp                   |   14 +-
 plugins/sam68_ward_tri.cpp                      |    4 +-
 plugins/starter_script.cpp                      |    2 +-
 plugins/tinker_brain.cpp                        |  153 +-
 plugins/tinker_typed_controller.cpp             |    2 +-
 plugins/universal_guardian.cpp                  |    2 +-
 sdk/include/dota/arena_soa.hpp                  |    7 +-
 sdk/include/dota/automation.hpp                 |   18 +-
 sdk/include/dota/channel_state.hpp              |    7 +-
 sdk/include/dota/clash.hpp                      |   91 +-
 sdk/include/dota/combat.hpp                     |   25 +-
 sdk/include/dota/combo.hpp                      |   23 +-
 sdk/include/dota/context.hpp                    |    3 +-
 sdk/include/dota/core_entities.hpp              |  226 +-
 sdk/include/dota/core_objects.hpp               |   16 +-
 sdk/include/dota/damage.hpp                     |   14 +-
 sdk/include/dota/dx.hpp                         |   43 +-
 sdk/include/dota/dx_combo.hpp                   |    2 +-
 sdk/include/dota/engine_io.hpp                  |  163 +-
 sdk/include/dota/entities.hpp                   |  256 +-
 sdk/include/dota/farm.hpp                       |   15 +-
 sdk/include/dota/generated/items/items.gen.hpp  |    2 +-
 sdk/include/dota/generated/orders_issue.gen.hpp |    6 +-
 sdk/include/dota/hud_ui.hpp                     |    2 +-
 sdk/include/dota/human.hpp                      |   52 +-
 sdk/include/dota/low.hpp                        |  301 +++
 sdk/include/dota/map_aware.hpp                  |   33 +-
 sdk/include/dota/match_objects.hpp              |    2 +-
 sdk/include/dota/monitors.hpp                   |  121 +-
 sdk/include/dota/nav_anim.hpp                   |    2 +-
 sdk/include/dota/omni.hpp                       |    2 +-
 sdk/include/dota/orders.hpp                     |  128 +-
 sdk/include/dota/play.hpp                       |   16 +-
 sdk/include/dota/player_economy.hpp             |   45 +-
 sdk/include/dota/prediction.hpp                 |   31 +-
 sdk/include/dota/query.hpp                      |   61 +-
 sdk/include/dota/save_select.hpp                |    6 +-
 sdk/include/dota/script.hpp                     |    8 +-
 sdk/include/dota/services.hpp                   |  148 ++
 sdk/include/dota/tactical_intelligence.hpp      |   55 +-
 sdk/include/dota/targeting.hpp                  |    4 +-
 sdk/include/dota/threat.hpp                     |   19 +-
 sdk/include/dota/traits.hpp                     |    7 +-
 sdk/include/dota/types.hpp                      |    2 +-
 sdk/include/dota/umbrella_parity.hpp            | 1213 +--------
 sdk/include/dota/vscript_entities.hpp           |    6 +-
 sdk/include/dota/vscript_global.hpp             |    2 +-
 sdk/include/dota/world_objects.hpp              |  208 +-
 tests/fentanyl_sdk_tests.cpp                    |  371 ++-
 tests/test_omni_plugin.cpp                      |   16 +-
 tools/check/canon_names.md                      |  105 +
 tools/check/parity_coverage.md                  |   28 +
 tools/codegen-rs/src/items.rs                   |    2 +-
 tools/codegen-rs/src/orders.rs                  |    4 +-
 79 files changed, 4014 insertions(+), 5514 deletions(-)
--- конец dev-варианта плана ---
--- конец HEAD-варианта stat; ниже dev-вариант (origin/dev, 50 файлов, сохранён) ---
 TASK-CONFLICT-1.md                                 |  19 +
 TASK-SURVEY-1.md                                   | 234 ++++++-------
 TASK-SURVEY-2.md                                   | 293 +++++++---------
 TASK-SURVEY-3.md                                   | 384 +++++++--------------
 TASK-SURVEY-4.md                                   | 305 ++++++++--------
 TASK-SURVEY-5.md                                   | 331 ++++++++----------
 TASK-SURVEY-6.md                                   | 340 +++++++++---------
 docs/fn_runtime.md                                 | 179 ++++++++++
 justfile                                           | 100 ++++--
 plugins/sam68_stacker.cpp                          |   2 +-
 plugins/tinker_brain.cpp                           |  62 ++--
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
 sdk/include/dota/omni.hpp                          |  25 +-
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
 sdk/include/fn/exec.hpp                            |   4 +-
 sdk/include/fn/ext.hpp                             |  22 +-
 sdk/include/fn/fixed.hpp                           |   1 -
 sdk/include/fn/fn.hpp                              |   1 +
 sdk/include/fn/math.hpp                            |  39 +++
 sdk/include/fn/parallel.hpp                        |   2 +-
 sdk/include/fn/rand.hpp                            |   2 -
 sdk/include/fn/scratch.hpp                         |   2 +-
 sdk/include/fn/speculate.hpp                       |   9 +-
 sdk/include/fn/str.hpp                             |   2 +-
 sdk/include/fn/task.hpp                            |   4 +-
 sdk/include/fn/time.hpp                            |  74 ++++
 sdk/include/nx/core_stl.hpp                        |   9 +-
 tests/fentanyl_sdk_tests.cpp                       |  65 +++-
 50 files changed, 1406 insertions(+), 1233 deletions(-)
--- конец dev-варианта stat ---

```

## Что сделать
Составь список файлов, которые тебе реально нужны для вердикта по этой задаче. Формат — только строки вида:
`NEED: <путь>` — файл целиком, или `NEED: <папка/>` — все файлы папки.
- Проси всё, где есть исполняемая логика, конфиги, workflows, миграции, и всё, что задача прямо называет.
- Смело пропускай: сгенерированный код, пачки данных и ассетов, чистые переименования, вендорщину (third_party), если задача её не трогает, тесты-фикстуры без логики.
- Сомневаешься — проси: цена лишнего файла ниже цены пропущенного бага.
- Если по составу и задаче вердикт очевиден без чтения кода — можно сразу вердикт в обычном формате ревью: первая строка `VERDICT: APPROVE` или `VERDICT: REQUEST_CHANGES`, дальше находки.
Без прозы: только строки NEED и/или вердикт-блок.