# Ты — независимый ревьюер. Раунд 1. Стадия разведки: код НЕ править, вердикт по существу — позже.

Задача SAM-70: [URGENT] Эффективный CI/CD: реальная сборка и тесты на PR, аудит externals, артефакты и релизы
Целевая ветка PR: `dev`. Дифф большой — читать его целиком не нужно и вредно: прочитай ровно столько, сколько нужно ТЕБЕ для уверенного вердикта.

## Срочно: CI репозитория не проверяет реальную сборку и тесты — агентные PR висят без верификации

Заказ владельца (2026-12-06): парная задача к [SAM-69](https://linear.app/samariums/issue/SAM-69/urgent-effektivnyj-cicd-cheki-na-pr-bystryj-i-tyazhyolyj-kontury) (MashallahGram) — сделать эффективный CI/CD для f3ntan1l, чтобы поллер, авторевью и авто-мердж опирались на настоящие проверки.

### Диагноз

1. **Реальные build/test команды в CI не прописаны** (состояние инфраструктуры на 2026-12-06, зафиксировано владельцем при настройке поллера). При этом все агентные задачи набора требуют гейтов «сборка + существующие сьюты зелёны» — а сьютов в репозитории \~10,6 тыс. строк тестов (аудит 2026-12-04): проверять есть что, проверять некому.
2. Поллер ведёт PR через фазы CI-ожидания и автофикса по логам упавших проверок — при пустом или формальном CI эта машина работает вслепую: ни зелёный, ни красный сигнал ничего не значит.
3. Специфичные для платформы проверки существуют как ручные процедуры в задачах (аудит `.obj` на externals вне whitelist, гейты кодогена [SAM-62](https://linear.app/samariums/issue/SAM-62/78-kodogen-do-konca-gameir-tipy-i-pryamoj-dostup-k-polyam-speshly), детерминизм [SAM-60](https://linear.app/samariums/issue/SAM-60/58-rayon-sloj-i-snapshoty-par-query-fork-join-speculate-determinizm)) — им место в CI, а не в комментариях.

### Что сделать

**Инвентаризация (первым шагом, в отчёт задачи):** что реально собирается и тестируется локально — CMake-пресеты/конфиги репозитория, состав тестовых сьютов, команды, которыми владелец/агенты собирают проект на Windows-машине; расхождения «локально собирается — в CI нет» перечислить явно.

**CI — на каждый PR:**

* Windows-раннер (`windows-latest` или обоснованная альтернатива), MSVC + CMake по пресетам репозитория, версии тулчейна запинены и названы в отчёте.
* Контур: configure → build (core/loader + заголовки SDK как потребительский TU) → полный прогон существующих тестовых сьютов. Чеки появляются на PR и завершаются правдиво: зелёные на чистом изменении, красные на сломанной сборке/тесте (проверить оба исхода на тестовом PR).
* Аудит `.obj` на externals вне whitelist — отдельным чеком (процедура уже описана в задачах набора).
* Кэширование: кэш объектов/зависимостей Actions cache с ключом от хэшей конфигов; замерить cold vs warm, цифры — в отчёт. `concurrency` cancel-in-progress по PR.

**Тяжёлый контур (лейбл / nightly / dispatch):** расширенные гейты по мере готовности — parity/no-handwritten проверки кодогена ([SAM-62](https://linear.app/samariums/issue/SAM-62/78-kodogen-do-konca-gameir-tipy-i-pryamoj-dostup-k-polyam-speshly)), детерминизм бит-в-бит ([SAM-60](https://linear.app/samariums/issue/SAM-60/58-rayon-sloj-i-snapshoty-par-query-fork-join-speculate-determinizm)), CI-гейты запрещённых практик ([SAM-66](https://linear.app/samariums/issue/SAM-66/r3-hudshie-praktiki-referensov-pod-zapret-ci-gejty-i-reestr-golovnyh)). Эта задача закладывает точки подключения (отдельный workflow/джобы), сами гейты приедут своими задачами — стыковку зафиксировать комментарием в [SAM-66](https://linear.app/samariums/issue/SAM-66/r3-hudshie-praktiki-referensov-pod-zapret-ci-gejty-i-reestr-golovnyh).

**CD:** артефакты сборки (бинарники core/loader + заголовки SDK) на каждый мердж в dev-ветку; на тег — релизный пакет с версией и changelog из коммитов. Никаких секретов в репозитории сверх стандартного GITHUB_TOKEN.

### Критерии приёмки

* Тестовый PR: чеки видны, зелёные на чистом изменении и красные на намеренно сломанном тесте/сборке.
* Поллер на своём же PR видит чеки (не пустой CI) — зафиксировать в отчёте.
* Отчёт: инвентаризация команд, состав контуров и триггеров, время и billed-минуты cold/warm.
* Существующие проверки и тесты не ослаблять и не удалять; изменения в тестах ради CI — только с явным обоснованием в PR.

### Правила

Ponytail full: минимальные средства GitHub Actions, переиспользовать пресеты и скрипты репозитория, без сторонних CI-сервисов. Архитектура платформы не пересматривается. Done ставит только владелец.

## Комментарии к задаче
### samariums · 2026-12-06
Ревью владельца (Muse, 2026-12-06, PR #5): REQUEST_CHANGES (уже была Todo). Блокеры: (1) Нет зелёного полного прогона собственного CI — obj-audit check падает; приёмка «тестовый PR зелёный на чистом / красный на сломанном» не выполнена, этот PR и есть тестовый. Разобрать: аудит нашёл реальные externals вне whitelist или сломан сам чек. (2) В теле PR нет приёмочных свидетельств: замеров cold/warm sccache и green/red прогонов. (3) Supply-chain непоследовательность: buck2 запинен по SHA256, а actions/checkout@v4, cache@v4 и др. — по тегам; sccache через choco без чексуммы; cue ставится сетевым go install без верификации. (4) bzl/dota_rules.bzl: инвариант «_coff — один исходник» только в комментарии, нужен assert/гейт.

---

Задача SAM-63: [8/8] Нативный DX без фасадов: слои low/core/high, контроль не кастрирован, эталонные скрипты любой сложности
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

Финальная фаза набора: разработка COFF-скрипта ощущается как нативная разработка кода Dota 2. Дизайн — главы 1, 4 и 10 целевого документа ([SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn)). Закрывает эпик.

## Работа

1. **Гигиена поверхности (§4.1).** Из публичных классов уходит всё сырое: `Get(Hash32)`, `ReadField/WriteClientField`, `ReadBlob`, `Raw/RawSchema`, `VCall/CallVFunc`, `*Abi`-структуры в колбэках. Всё это переезжает в `dota::detail::raw(...)` за capability `kCapRaw` (без неё verb-указатели занулены существующим механизмом фильтрации; заголовок `detail/raw.hpp` не включается транзитивно из публичных). Колбэки получают доменные структуры событий. Гейт-линтер: в публичных заголовках запрещены суффикс `Abi`, тип `Hash32`, `void*` вне `detail/`.
2. **Одно каноническое имя (§4.2).** Чтение состояния — существительное (`Mana()`, `Health()`), предикат — `Is/Has/Can`, действие — глагол. Дубли `GetX()` удаляются одним мажорным переходом; линтер запрещает сосуществование `X()` и `GetX()` в одном классе.
3. `umbrella_parity.hpp` **— распустить (§4.3).** Паритет — тест и документ, не заголовок: нужные авторам функции переносятся в канонические доменные места (радиус-запросы — в query, humanizer — в сервис ордеров), чек-лист переезжает в `tools/check/` как верифицируемый список покрытия (пункт Umbrella-API → наш метод или «осознанно не делаем»).
4. **Контроль без кастрации.** Полный контроль автора сохраняется осознанно: `detail::` даёт сырой доступ за capability; сендеры/пул не прячут affinity, приоритеты и бюджеты — они типизированы и настраиваемы; ни одного «магического» пути, который нельзя обойти документированным способом. Полуинициализированные сущности — тип, а не сноска (§4.4): событие создания приходит в фазе `Spawning`, полный доступ — с `onSpawned`, аксессоры возвращают `Option` при отсутствии данных.
5. **Эталонные скрипты — финальный экзамен SDK.** Все эталоны из \[1/8\] реализуются полностью и живут в примерах репозитория: (а) комбо Lion из главы 10 — как есть, без упрощений; (б) farm/last-hit помощник; (в) map-awareness с backpressure-подписками; (г) тяжёлый par-скоринг угроз по снапшоту. Требования к каждому: только публичный SDK (без `detail::`, кроме явно оговорённых мест), ноль строк-имён игры, ноль ручных перечислений сущностей, асинхронность — сендерами/корутинами, параллелизм — `.par()`/scope. Не пишется эталон — это баг SDK, а не эталона: чинится SDK в этой задаче, эталон не упрощается.
6. **Документация автора плагина** (`docs/plugin-authoring.md`) переписывается под итоговый API по эталонам: быстрый старт = эталон (а) целиком с разбором.

## Критерии приёмки (gate эпика)

* Все 4 эталона собираются и проходят MockWorld-тесты; линтеры поверхности зелёны.
* Чек-лист паритета в `tools/check/`: ни одного пункта «есть у них, нет у нас» без решения.
* Gap-карта \[1/8\] закрыта построчно: каждый разрыв — PR этого набора или «осознанно не делаем» от владельца.
* Комментарий в эпике: итоговая сводка набора (что стало идеалом, что осталось на живую проверку владельца).

## Правила для автономного агента (общие для всех задач набора)

* Источник правды по дизайну — целевой документ SDK (777 строк, 13 глав), целиком залитый комментариями в [SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn), файл в репозитории владельца: `docs/` проекта и разборы референсов Umbrella / Melonity / Octarine (wrapper-master) / VScript. Перед работой прочитать релевантные главы целиком, не по оглавлению.
* Архитектура платформы НЕ пересматривается и альтернативы не предлагаются: C++-плагины → COFF → host loader/core → `CoreApiTable`; COFF-контракт как данность: без исключений, без RTTI, без TLS, whitelist externals, квота хипа 16 MiB на модуль, capability-фильтрация таблицы, hot reload. Игровой поток один; сырой ABI и хуки — host-only.
* Дисциплина кода — ponytail (full): наименьшее изменение, полностью решающее задачу; лестница YAGNI → stdlib/`fn::` → существующий механизм платформы → минимум кода. Никаких костылей и заглушек, возвращающих правдоподобные значения: платформа чего-то не умеет — тип это показывает (`Option` / `Result<_, NotProven>` / отсутствие capability).
* Перед работой проверить скиллы в `~/skills/` и следовать подходящим; если скилла под подзадачу нет — искать через мета-скиллы (find-skills / universal-skill-finder), проверять найденное перед установкой.
* Каждый PR: сборка + существующие сьюты зелёны, аудит `.obj` на externals вне whitelist, новые публичные методы — с тестами на MockWorld. Done ставит только владелец; итог задачи — PR + комментарий в issue с тем, что сделано, какими гейтами проверено и что осталось.
* Живая игра агенту недоступна: всё, что требует live-проверки, оформляется как MockWorld/офлайн-гейт + явный пункт «нужна живая проверка владельца» в комментарии, а не как тихая заглушка.

## Комментарии к задаче
### samariums · 2026-12-05
Поправка владельца (2026-12-06): фасадная модель SDK отменена. В начало описания добавлена обязательная поправка: три равноправных публичных слоя (low-level первоклассный и открытый, core — тонкий и прозрачный, high — opt-in сахар), никаких capability-стен вокруг сырого доступа и никаких толстых генерируемых обёрток, прячущих внутренности. При противоречии между поправкой и остальным текстом задачи действует поправка.

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер. PR f3ntan1l #5: clean, head 1354991, НО ревью бота — CHANGES_REQUESTED, CI-чеков 0 (собственный CI полного зелёного прогона не показал, obj-audit падает, нет свидетельств green/red и cold/warm, экшены не запинены по SHA). В Todo.

## План автора (PLAN.md)
# SAM-70 — план (служебный, в коммит не входит)

- [x] Инвентаризация: чем собирается/тестируется локально, состав сьютов,
      команды, расхождения «локально — в CI»
- [x] Fast-контур PR: `.github/workflows/ci.yml`
      (build-test + отдельный job obj-audit)
- [x] Consumer-TU SDK: `tests/sdk_consumer.cpp` + цель в `tests/BUCK`
- [x] Проверка: перечитать diff, YAML-синтаксис глазами,
      пины SHA и ключи кэша сверить с cd.yml/ci-heavy.yml
- [x] Блокер obj-audit: разбор «реальные externals vs сломан чек»,
      минимальный фикс `tools/ci/obj_audit.py` (точное покрытие по
      plugins/*.cpp вместо гейта количества строк)
- [x] Приёмочные свидетельства: чеки PR #5 прочитаны через API
      (оба красные на шаге Install sccache, ~19 с); cold/warm и billed-минуты
      снять не с чего — ран зелёного прогона не было; харденинг ретрая
      setup-sccache без ослабления checksum-гейта
- [ ] Отчёт: файлы, тулчейн, что не проверено (нет shell: сборка/тесты
      уедут в Actions после открытия PR поллером)

Инвентарь (для отчёта): CMake-пресетов нет — сборка Buck2
(`just build` → `//host:fentanyl_host //plugins:all_plugins_dll
//plugins:all_plugins_coff //tests/...`); сьюты — `just test`
(fentanyl_sdk_tests) + `just hooks-smoke` (4 smoke-бинаря);
`just verify` — гигиена + полный //... + аудит + тесты.
В CI сейчас: cd.yml (dev-артефакты, теги-релизы) и ci-heavy.yml
(лейбл/nightly/dispatch). Fast-контура на PR нет — это и есть разрыв.

---

Ревью владельца (Muse, 2026-12-06, PR #12): REQUEST_CHANGES, задача возвращена в Todo. Блокеры: (1) PR dirty; сборка и тесты не запускались вообще — нужен зелёный CI. (2) Пересечение эталонных скриптов с SAM-62 (#11, layered_reference) — порядок мержа зафиксировать, конфликты разрулить. (3) По диффу подтвердить: umbrella_parity.hpp — шим совместимости, а не фасад; low:: — строго 1:1 над вербами без скрытой логики.

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер. PR f3ntan1l #12: dirty, ревью бота — CHANGES_REQUESTED, сборка/тесты не запускались, пересечение эталонов с SAM-62. В Todo.

## План автора (PLAN.md)
# PLAN.md — SAM-63 (служебный, в коммит не попадает)

## Статус входа (проверено чтением кода, без сборки)
- low.hpp — первоклассный low 1:1, без скрытой логики и capability-стен.
- umbrella_parity.hpp — шим только из инклюдов, ноль инклюдеров в дереве.
- GetX/X-дублей нет (только комментарии); ReadField/VCall публичны — так
  велит поправка владельца (API ничего не прячет).
- 8 эталонов sam63_* (+low) в plugins/, включены в tests TU (DOTA_SCRIPT
  нейтрализован), исполняются в RunSuite40Sam63.
- docs/plugin-authoring.md переписан под 3 слоя; parity_coverage.md: 0 открытых.
- layered_reference.cpp (SAM-62) — отдельный файл/класс/сьют, пересечений нет.

## Остаток (эта попытка)
1. Stale-ссылка на umbrella как дом: `tools/codegen-rs/src/orders.rs:13`
   (док) и `:263` (шаблон `issue_hpp`), продукт
   `sdk/include/dota/generated/orders_issue.gen.hpp:11-13`.
   SubmitTagged определён в `dota/orders.hpp:304`. Править парой
   шаблон+продукт, иначе `just orders-check` покраснеет.
2. ASCII-only в generated-комментарии (файл сейчас чистый ASCII).
3. Проверка поиском: ноль `umbrella_parity`-инклюдов, ноль GetX-определений,
   поля OrderEvent/SoAEntityView и вербы low:: на месте.
4. Итоговый отчёт (без сборки: машина слабая, CI — после PR поллера).

## Выполнено
- [x] Аудит поверхности и план
- [x] Правка orders.rs (док + шаблон) и orders_issue.gen.hpp (продукт)
- [ ] Отчёт


## Состав PR (git diff --stat против `dev`)
```
 .../scripts/verify_sdk_production.py               |  177 +-
 .github/actions/setup-buck2/action.yml             |   57 +
 .github/actions/setup-sccache/action.yml           |   57 +
 .github/workflows/cd.yml                           |  163 ++
 .github/workflows/ci-heavy.yml                     |  254 ++
 .github/workflows/ci-pr.yml                        |  250 ++
 .github/workflows/ci.yml                           |  195 ++
 TASK.md                                            |   42 -
 bzl/dota_rules.bzl                                 |   19 +-
 sdk/include/fn/exec.hpp                            | 2568 +++++++++++++++++++-
 tests/BUCK                                         |   12 +
 tests/sdk_consumer.cpp                             |    8 +
 tools/ci/obj_audit.py                              |  147 ++
 tools/codegen-rs/BUCK                              |   28 +-
 tools/codegen-rs/buck-build.ps1                    |   22 +-
 15 files changed, 3833 insertions(+), 166 deletions(-)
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

```

## Что сделать
Составь список файлов, которые тебе реально нужны для вердикта по этой задаче. Формат — только строки вида:
`NEED: <путь>` — файл целиком, или `NEED: <папка/>` — все файлы папки.
- Проси всё, где есть исполняемая логика, конфиги, workflows, миграции, и всё, что задача прямо называет.
- Смело пропускай: сгенерированный код, пачки данных и ассетов, чистые переименования, вендорщину (third_party), если задача её не трогает, тесты-фикстуры без логики.
- Сомневаешься — проси: цена лишнего файла ниже цены пропущенного бага.
- Если по составу и задаче вердикт очевиден без чтения кода — можно сразу вердикт в обычном формате ревью: первая строка `VERDICT: APPROVE` или `VERDICT: REQUEST_CHANGES`, дальше находки.
Без прозы: только строки NEED и/или вердикт-блок.