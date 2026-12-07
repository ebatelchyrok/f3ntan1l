# Ты — независимый ревьюер. Раунд 6. Стадия разведки: код НЕ править, вердикт по существу — позже.

Задача SAM-61: [6/8] fn:: CRT/STL — полный набор для любых скриптов, по критерию включения, без перегруза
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

### SAM-61 [6/8] — fn:: CRT/STL (эта задача)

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
### samariums · 2026-12-06
Ревью владельца (Muse, 2026-12-06, PR #13): REQUEST_CHANGES (уже была Todo). Формальный APPROVE бота поллера этим ревью superseded. Блокеры: (1) PR dirty. (2) Сборка не гонялась при снятии зонтичных инклюдов с 9 заголовков и массовой замене std::→fn:: — нужен зелёный CI. (3) Пины бюджетов подняты (T0 92112→96256, all →300118) вместо дизайн-целей T0 ≤25КБ / весь fn ≤120КБ (факт ~94КБ/~293КБ) — anti-growth pin принимать осознанно, не молча. (4) BoundNanoTime() теперь −1.0 вместо 0.0 при отсутствии часов — проверить всех потребителей, не только fn::NowSeconds. (5) speculate.hpp: SnapshotView forward-declared как struct — сверить class-key с реальным объявлением (MSVC C4099).

### samariums · 2026-12-05
Поправка владельца (2026-12-06): фасадная модель SDK отменена. В начало описания добавлена обязательная поправка: три равноправных публичных слоя (low-level первоклассный и открытый, core — тонкий и прозрачный, high — opt-in сахар), никаких capability-стен вокруг сырого доступа и никаких толстых генерируемых обёрток, прячущих внутренности. При противоречии между поправкой и остальным текстом задачи действует поправка.

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер. PR f3ntan1l #13: dirty — мерж невозможен, несмотря на APPROVE бота (он расходится с ревью Muse). Блокеры: сборка не гонялась после снятия зонтичных инклюдов, бюджеты подняты вместо дизайн-целей (~94КБ при цели T0 ≤25КБ), BoundNanoTime −1.0 вместо 0.0. Rebase + фиксы. В Todo.

## Находки прошлых раундов
### Раунд 1
VERDICT: REQUEST_CHANGES
[critical] tests/fentanyl_sdk_tests.cpp:12056 — дублирующее определение RunSuite40 (первое на 11892): компилятор-редефинишн, весь тест-раннер не соберётся; второй Suite 40 надо переименовать (напр. RunSuite41) и зарегистрировать в main.
[major] justfile:523 — пины бюджетов подняты до T0 96256 Б и all 300118 Б вместо дизайн-целей задачи T0 ≤25 КБ / весь fn ≤120 КБ; гейт зелёный только потому что порог переписан, критерий приёмки «бюджеты гейтятся и зелёны» не выполнен.
[major] TASK-CONFLICT-1.md:1 — служебный файл разрешения конфликта закоммичен в PR; PR остаётся dirty-лишним и мусорит в ветке.
[major] sdk/include/fn/core_stl.hpp:29 — зонтик core_stl сохранён и продолжает тянуть T0+T1+variant одним включением, а sdk/include/dota/snapshot.hpp:16 тянет его транзитивно; критерию «агрегаторов-монолитов нет, включение одного заголовка не тянет больше своего тира» не соответствует.

### Раунд 3
Ревьюер сам выбрал, что читать: 54 из 88 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/2
VERDICT: REQUEST_CHANGES
[major] TASK-CONFLICT-2.md:1 — служебный файл поллера «разрешение конфликтов» закоммичен в PR (тот же класс находки, что TASK-CONFLICT-1.md в раунде 1, не закрыт, а повторён); сервисные файлы не являются пунктом задачи и мусорят в ветке.
[major] TASK-REVIEW-2.md:1 — служебный файл ревьюера (1551 строка: промпт раунда 2 + дамп diff раунда 1) закоммичен в PR; тот же класс нарушения, плюс раздувает diff и бюджеты review. Оба файла надо удалить из коммита (git rm + коммит), без них кодовый diff по сути закрывает находки раунда 1.
[minor] docs/fn_runtime.md:88-93 — устарело: «ни один tiered-заголовок не включает variant (только зонтик core_stl.hpp)» — core_stl теперь tombstone; реальный включатель variant — `dota/omni.hpp:86`. Доку поправить одной строкой.
[minor] tests/fentanyl_sdk_tests.cpp:12832 — `CHECK(fn::NowSeconds() > 0.0)` хрупкий: упадёт, если тестовый хост вернёт 0.0 из Clock_GetRealTime; безопаснее `>= 0.0` либо проверка только `HasClock()` + `After`/`Remaining`.

Проверено и закрыто (не в REQUEST_CHANGES): дубликат RunSuite40 переименован в RunSuite42, все четыре сьюты зарегистрированы в main (tests/fentanyl_sdk_tests.cpp:12624,12792,13478-13481); зонтики `fn/core_stl.hpp`, `fn/ext.hpp`, `nx/core_stl.hpp` — tombstones с `#error`, `snapshot.hpp` теперь берёт `fn/crt.hpp`, `omni.hpp` — гранулярный, гейт банит umbrella-инклюды и транзитивное замыкание по тирам (justfile:497-588); пины бюджетов осознанно приняты как антирост-мера с явной оговоркой в docs/fn_runtime.md §6 и justfile (не молча); BoundNanoTime=-1.0 — аудит потребителей честный: читатели только `fn/time.hpp` (FN_ASSERT≥0) и `fn/exec.hpp:1761` ExecNowSec (сентинел -1.0, гарды); `speculate.hpp:31` forward `struct SnapshotView` совпадает с `snapshot.hpp:51`; `fn/math.hpp`/`fn/time.hpp` — тонкие прозрачные обёртки над CrtApi (low-level слой первоклассный: `fn::CrtApiTable()`), секция §5 доки даёт тройной пример low-level/core/смесь.

### Часть 2/2
VERDICT: REQUEST_CHANGES
[major] TASK-CONFLICT-2.md:1 — служебный файл поллера закоммичен в PR (рецидив находки раунда 1 про TASK-CONFLICT-1.md): мусор в ветке, удалить из diff.
[major] TASK-REVIEW-2.md:1 — служебный отчёт ревью (1551 строка текста промпта) закоммичен в PR: удалить из diff.
[minor] justfile:527 — пины T0 96256/all 300118 по-прежнему выше дизайн-целей T0 ≤25 КБ / весь fn ≤120 КБ; принято осознанно как антирост-пин, дизайн-цели и follow-up зафиксированы в docs/fn_runtime.md §6 — не блокер.
[minor] sdk/include/fn/time.hpp:21 — HasClock() проверяет только ненулевой verb, но не доступность часов: при отсутствии Clock_GetRealTime BoundNanoTime() вернёт -1, HasClock()==true, а NowSeconds() уйдёт в FN_ASSERT; зонд врёт в этом краевом случае (прод-потребителей пока нет).

### Раунд 4
Ревьюер сам выбрал, что читать: 51 из 62 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/1
VERDICT: REQUEST_CHANGES
[major] TASK-SURVEY-3.md:1 — служебный промпт ревьюера раунда 3 закоммичен в ветке (в текущем diff, ~195 строк изменений); тот же класс находок, что TASK-CONFLICT-1/2 и TASK-REVIEW-2 в раундах 1–3, — удалить из коммита (`git rm` + коммит), без него мусор из ветки уходит.
[minor] sdk/include/fn/time.hpp:21 — HasClock() по-прежнему пробует только ненулевой verb, без доступности часов под ним: при отсутствии Clock_GetRealTime BoundNanoTime() вернёт −1, HasClock()==true, а NowSeconds() уйдёт в FN_ASSERT; зонд врёт в этом краевом случае (прод-потребителей пока нет, major не поднимаю — в раунде 3 это был minor).
[minor] justfile:527 — пины T0 96256/all 300118 выше дизайн-целей T0 ≤25 КБ / весь fn:: ≤120 КБ; принято осознанно как антирост-пин, дизайн-цели и follow-up зафиксированы в docs/fn_runtime.md §6 — не блокер.

Проверено и закрыто (не в REQUEST_CHANGES): RunSuite42 существует и зарегистрирован в main, дубликата RunSuite40 нет (tests/fentanyl_sdk_tests.cpp:12624,12792,13480-13481); TASK-CONFLICT-1.md, TASK-CONFLICT-2.md, TASK-REVIEW-2.md, TASK-REVIEW-3-1.md (3010), TASK-REVIEW-3-2.md (730) из diff убраны; зонтики `fn/core_stl.hpp`, `fn/ext.hpp`, `nx/core_stl.hpp` — tombstones с `#error` (sdk/include/fn/core_stl.hpp:11), umbrella-инклюдов в реальном коде не осталось; `NowSeconds()` теперь `>= 0.0` (tests/fentanyl_sdk_tests.cpp:12832); дока §2 про variant исправлена (единственный включатель — `dota/omni.hpp`); `fn::Min/Max/Clamp/Abs` и `StrBuf::AppendFloatFmt` существуют (sdk/include/fn/algo.hpp:120-132, sdk/include/fn/strbuf.hpp:122) — uso в плагинах корректно; прямых `<cmath>/<cstdio>/<algorithm>` в `fn/` нет; `math.hpp`/`time.hpp` — тонкие 1:1 обёртки над `CrtApi` (low-level слой первоклассный через `fn::CrtApiTable()`); `PLAN.md` в diff нет.

Примечание: TASK-SURVEY-4.md и TASK-REVIEW-4-1.md на диске — файлы текущего раунда поллера, в diff их нет, как и PLAN.md; находкой не считаю.

### Раунд 5
Ревьюер сам выбрал, что читать: 29 из 63 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/2
VERDICT: REQUEST_CHANGES
[major] TASK-SURVEY-3.md:1 — служебный промпт ревьюера раунда 3 по-прежнему в diff PR (195 +- строк, SAM-57→SAM-61 перезапись вместо git rm): тот же класс находок, что TASK-CONFLICT-1/2 и TASK-REVIEW-2/3-1/3-2 в раундах 1–4, — удалить из коммита (git rm + коммит), без него мусор из ветки уходит.
[major] TASK-SURVEY-4.md:1 — новый служебный файл поллера в diff PR (192 ++, весь промпт раунда 4-1): тот же класс, что строка выше, — удалить из коммита (git rm + коммит), не коммитить.
[minor] justfile:527 — пины T0 96256/all 300118 по-прежнему выше дизайн-целей T0 ≤25 КБ / весь fn:: ≤120 КБ; принято осознанно как антирост-пин, дизайн-цели и follow-up зафиксированы в docs/fn_runtime.md §6 — не блокер.

Проверено и закрыто (не в REQUEST_CHANGES): HasClock() теперь пробует доступность часов (sdk/include/fn/time.hpp:25-28 — NanoTime() >= 0.0, зонд не врёт при отсутствии Clock_GetRealTime); NowSeconds() теперь >= 0.0 (tests/fentanyl_sdk_tests.cpp:12832); RunSuite42 существует и зарегистрирован в main, дубликата RunSuite40 нет (tests/fentanyl_sdk_tests.cpp:12792,13481); зонтики fn/core_stl.hpp (sdk/include/fn/core_stl.hpp:11), fn/ext.hpp, nx/core_stl.hpp — tombstones с #error; дока §2 про variant исправлена (docs/fn_runtime.md:88-94, единственный включатель dota/omni.hpp); PLAN.md в diff нет; TASK-CONFLICT-1.md, TASK-REVIEW-3-1.md, TASK-REVIEW-3-2.md из diff убраны.

### Часть 2/2
VERDICT: REQUEST_CHANGES
[major] TASK-SURVEY-3.md:1 — служебный промпт ревьюера раунда 3 закоммичен в ветке (в текущем diff против `dev`, 195 строк изменений); тот же класс находок, что TASK-CONFLICT-1/2, TASK-REVIEW-2/3 и TASK-SURVEY-3 в раундах 1–4, — удалить из коммита (`git rm` + коммит), без него мусор из ветки уходит.
[major] TASK-SURVEY-4.md:1 — служебный промпт ревьюера раунда 4 закоммичен в ветке (в текущем diff против `dev`, 192 строки `++`); тот же класс находок, рецидив после раунда 4 — удалить из коммита (`git rm` + коммит).
[minor] justfile:527 — пины T0 96256/all 300118 выше дизайн-целей T0 ≤25 КБ / весь fn:: ≤120 КБ; принято осознанно как антирост-пин с оговоркой (justfile:514-521), дизайн-цели и follow-up зафиксированы в docs/fn_runtime.md §6 — не блокер.

Проверено и закрыто (не в REQUEST_CHANGES): `HasClock()` теперь пробует доступность часов, а не только verb — `detail::g_Crt->NanoTime() >= 0.0` (sdk/include/fn/time.hpp:25-28), minor раундов 3–4 закрыт; `NowSeconds()` — `>= 0.0` (tests/fentanyl_sdk_tests.cpp:12832); `RunSuite42` существует и зарегистрирован в main (tests/fentanyl_sdk_tests.cpp:12792,13481); TASK-CONFLICT-1.md, TASK-REVIEW-3-1.md, TASK-REVIEW-3-2.md из diff убраны (файлов нет); TASK-REVIEW-4-1.md и PLAN.md в diff нет; зонтики `fn/core_stl.hpp`, `fn/ext.hpp`, `nx/core_stl.hpp` — tombstones с `#error` (sdk/include/fn/core_stl.hpp:11); `fn/math.hpp` — тонкие 1:1 обёртки над `CrtApi` с FN_ASSERT-контрактом (sdk/in

Ревью владельца (Muse, 2026-12-06, PR #12): REQUEST_CHANGES, задача возвращена в Todo. Блокеры: (1) PR dirty; сборка и тесты не запускались вообще — нужен зелёный CI. (2) Пересечение эталонных скриптов с SAM-62 (#11, layered_reference) — порядок мержа зафиксировать, конфликты разрулить. (3) По диффу подтвердить: umbrella_parity.hpp — шим совместимости, а не фасад; low:: — строго 1:1 над вербами без скрытой логики.

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер. PR f3ntan1l #12: dirty, ревью бота — CHANGES_REQUESTED, сборка/тесты не запускались, пересечение эталонов с SAM-62. В Todo.

## Находки прошлых раундов
### Раунд 1
### Часть 1/3
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/entities.hpp:3245 — `GetCastPoint()` удалён канон-миграцией (теперь `CastPoint()`), вызов не обновлён; `CAbility::DeliveryDelay` не соберётся и ломает любой TU, включающий `entities.hpp`.
[major] sdk/include/dota/entities.hpp:514 — `Team()` и `GetTeamNum()` сосуществуют; §4.2 запрещает пару `X()/GetX()` в одном классе, а `tools/check/canon_names.md` ложно фиксирует миграцию как завершённую.
[major] plugins/sam63_farm_assist.cpp:24 — игнорируется `plan->wait` от `farm::BestLastHit`: при `wait>0` эталон всё равно бьёт немедленно и промахивается, комментарий в стр. 23 прямо признаёт несоблюдённый `wait`.
[major] plugins/sam63_threat_par.cpp:34 — `scores_/tagged_` вычисляются `fn::par::par_for`, но никогда не читаются; решение берётся только из `threat::ShouldRetreat`, эталон (г) не является рабочим тяжёлым par-скорингом угроз.
[major] plugins/sam63_map_aware.cpp:28 — backpressure-цикл `for(...){(void)tps[i];}` — пустышка: курсор ни на что не влияет, подписки не обрабатываются, требование эталона (в) не выполнено.
[major] tests/fentanyl_sdk_tests.cpp:11730 — `RunSuite40Sam63` не исполняет `OnUpdate` эталонов, а вручную повторяет цепочки и обходит гарды (`field.score<3`, `wait`, скоры); gate «эталоны проходят MockWorld-тесты» не доказан.
[major] TASK-CONFLICT-1.md:1 — инструкция поллера по merge-конфликту закоммичены в корень репозитория; файл должен исчезнуть, а не ехать в PR.
[minor] sdk/include/dota/low.hpp:16 — каноничный low-эквивалент `GetField<float>(h,"m_flMana")` строковым литералом не соберётся: фактическая сигнатура — `(Handle,Hash32,Hash32)` (то же для `IsA`).

### Часть 2/3
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/entities.hpp:1114 — `Range(){return Distance{CastRange().units};}`: CastRange() возвращает float, у float нет поля units — не компилируется.
[critical] sdk/include/dota/low.hpp:37 — `Offset(string_view,string_view,string_view)` вызывает Schema_ResolveOffset (const char*,const char*,const char*) — string_view не конвертируется в const char*, не компилируется; обещан 1:1, факт — битый вызов.
[critical] tests/fentanyl_sdk_tests.cpp:11825 — RunSuite40Sam63 не имеет `return true;` и закрывающей `}`: дальше идёт определение RunSuite40Sam65 внутри тела — файл не собирается.
[major] sdk/include/dota/entities.hpp:514 — Team() делегирует GetTeamNum(), оба живут в одном классе: канон §4.2 (одно имя, X вместо GetX) и собственный canon_names.md:18-20 нарушены, утверждение о нулевом свипе ложно.
[major] sdk/include/dota/entities.hpp:566 — core-аксессоры (Health/Mana/Pos/…) возвращают дефолты (0/пустой Vector), а не Option при полуинициализированной сущности: требование §4.4 не выполнено, закрыто только комментарием в low.hpp.
[major] sdk/include/dota/umbrella_parity.hpp:27 — §4.3 не сделан: тела trackers/orders/Humanizer/Camps остаются в шиме, канонические дома пусты (ActiveParticlesInto есть только в шиме), распуска нет, условия ревью #3 не выполнено.
[major] tool

### Раунд 2
### Часть 1/6
VERDICT: REQUEST_CHANGES
[critical] plugins/safe_auto_farmer.cpp:422 — `nuke.ability.CastRange().units`: `INuke::ability` это `CAbility` ([traits.hpp](/home/muse/worktrees/SAM-63/sdk/include/dota/traits.hpp:11)), а `CAbility::CastRange()` возвращает `float` ([entities.hpp](/home/muse/worktrees/SAM-63/sdk/include/dota/entities.hpp:1059)) — у `float` нет поля `units`, TU не соберётся; это новая ошибка миграции `GetCastRange()` → `CastRange().units` в этом diff.
[critical] sdk/include/dota/tactical_intelligence.hpp:1123 — `ab.CastRange().units`: `ab` объявлен как `const CAbility&` (стр. 1100), тот же `float`-`CastRange()` — не компилируется (`.units` есть только у `CAbilityBase::CastRange()`, возвращающего `Distance`).
[major] tests/fentanyl_sdk_tests.cpp:11582 — `RunSuite40Sam63` по-прежнему не исполняет `OnUpdate` эталонов: в тестах нет ни одного обращения к `Sam63*` классам, сьют вручную повторяет цепочки (`World::LocalHero` → `As<Lion>` → `Sequencer`, `BestLastHit`, `PathDanger`, par-скоринг) и штатные гарды, поэтому gate «все 4 эталона проходят MockWorld-тесты» не доказан — находка раунда 1 не закрыта.

### Часть 2/6
VERDICT: REQUEST_CHANGES
[major] tests/fentanyl_sdk_tests.cpp:11582 — RunSuite40Sam63 по-прежнему не исполняет Sam63*::OnUpdate, а вручную повторяет цепочки эталонов, поэтому гейт «эталоны проходят MockWorld-тесты» не доказан; проверки (c)/(d) пусты (пустой хвост телепортов проходит тривиально, `verdict.retreat || par_retreat` не доказывает влияние скоринг-вывода, low::EmitOrder выдаётся безусловно).
[major] sdk/include/dota/entities.hpp:562 — §4.4 не закрыт: Health()/Mana()/Pos() по-прежнему возвращают 0/пустой вектор при отсутствии данных (признано комментарием на стр. 595–597), а TryHealth()/TryMana()/TryPos() — второе имя, а не канонический Option-аксессор из задачи.
[minor] sdk/include/dota/core_entities.hpp:753 — плоские алиасы Bottle::GetRuneType/PowerTreads::GetStat/NPC::GetPhysicalArmor и др. дублируют канонные RuneType()/Stat()/GetPhysicalArmor() вторым именем с префиксом Get, вопреки духу §4.2 (одно имя) и поправке владельца о запрете фасадов.
[minor] plugins/sam63_threat_par_low.cpp:70 — «отход» ведёт в Vec3{here.x*2.0f, ...} — зеркалирование собственной позиции через начало координат, а не к фонтану/безопасной точке, поэтому low-эталон (г) не является рабочей декомпозицией core-решения.

### Часть 3/6
VERDICT: REQUEST_CHANGES
[major] tests/fentanyl_sdk_tests.cpp:11582 — RunSuite40Sam63 по-прежнему не исполняет коды эталонов Sam63*::OnUpdate, а вручную повторяет цепочки (LocalHero/As/Sequencer/BestLastHit/PathDanger/par_for), гарды и ветки wait/курсора обходятся копии логики; гейт «эталоны проходят MockWorld-тесты» не доказан.
[major] sdk/include/dota/entities.hpp:598 — Health()/MaxHealth()/Pos()/Mana() по-прежнему возвращают дефолты (0/нулевой вектор) при полуинициализированной сущности, а Option отдаётся лишь в opt-in TryHealth/TryPos/TryMana; требование §4.4 «аксессоры возвращают Option при отсутствии д

### Раунд 3
Ревьюер сам выбрал, что читать: 33 из 65 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/2
VERDICT: REQUEST_CHANGES
[major] sdk/include/dota/entities.hpp:562 — §4.4 по-прежнему не закрыт: Health()/MaxHealth()/Pos() возвращают 0/нулевой вектор при отсутствии данных, а Option отдаётся лишь во втором имени TryHealth()/TryPos() (стр. 598–626, TryMana у CNPC аналогично); канонический аксессуар по задаче должен возвращать Option, а не держать hot-path-дефолт с opt-in обёрткой.
[major] plugins/sam63_lion_combo_low.cpp:1 — low-эталон (а-low) прямо признаёт упрощение: реализован только один родовой шаг «первое готовое заклинание», а не полное комбо Lion Voodoo→Impale→Finger; плюс все касты идут CastTarget (стр. 62), хотя Impale — Point/AoE и требует CastPosition (как делает core Sequencer), то есть эталон пишется целиком на low только костылём вопреки критерию приёмки и запрету упрощений.
[major] plugins/sam63_threat_par_low.cpp:56 — шаг Ньютона для sqrt заведомо неверен: при g=r*0.5 после одной итерации получается ≈0.25r+1 вместо sqrt(r) (многократное завышение дистанции), порог tagged_>0.5 на таком скоринге бессмысленен; low-эталон (г) не является рабочей декомпозицией core par-скоринга, а лишь иллюстрацией с сломанной математикой.

### Часть 2/2
VERDICT: APPROVE

[minor] sdk/include/dota/entities.hpp:562,570,609 — Health()/MaxHealth()/Pos() и CNPC::Mana() по-прежнему возвращают 0/пустой вектор при отсутствии данных (признано комментарием 595–597), а §4.4 требует «аксессоры возвращают Option при отсутствии данных»; Option отдаётся лишь вторым именем TryHealth/TryMaxHealth/TryPos/TryMana (598–626, 1556) + low::GetField. Фаза Spawning/OnNpcSpawned в diff не изменилась.
[minor] sdk/include/dota/core_entities.hpp:753,764-772,789-790,795 — плоские Get-алиасы как второе имя канона (NPC::GetItemById/GetAbilityById/GetModifierById поверх методов CNPC, Ability::GetOwnerNPC поверх CAbility::GetOwnerNPC, Item::GetCost поверх CItem::GetCost) — против духа §4.2 «одно имя», хотя буквального пара X()/GetX() в одном классе нет; Bottle::GetRuneType/PowerTreads::GetStat/Tower::GetAttackTarget/NPC::HasScepter/HasShard/Player::Local из прошлой находки закрыты (только RuneType()/Stat()/AttackTarget()/методы/Players::Local).

### Раунд 4
Ревьюер сам выбрал, что читать: 38 из 67 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/3
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/script.hpp:235, sdk/include/dota/query.hpp:415,427, sdk/include/dota/arena_soa.hpp:117, sdk/include/dota/channel_state.hpp:68, sdk/include/dota/context.hpp:221, sdk/include/dota/clash.hpp:47, sdk/include/dota/map_aware.hpp:189 — миграция §4.4 на `fn::Option` (`Health()/Pos()/Mana()` возвращают `Option`, без конверсии в значение) неполная: внутренние заголовки SDK по-прежнему передают `me.Pos()`/`target.Pos()` как `Vector`/`WorldPos` без `.ValueOr(...)`; `fn::Option` не конвертируется в `T`, дерево не соберётся (канон в entities.hpp:564,606,1526 закрыт — сломаны именно места вызовов).
[critical] plugins/sam63_threat_par.cpp:29-30, plugins/sam63_map_aware.cpp:36,45 — эталоны (в)/(г) сами не компилируются после смены сигнатур: `static_cast<float>(me.Health())`, `const Vector here = me.Pos()` при `Option`-типах; gate «все 4 эталона собираются» не выполнен.
[major] plugins/sam63_lion_combo_low.cpp:8-10,62 — находка раунда 3 не закрыта: файл сам признаёт упрощение («показан один шаг», полный пул — работа core) и все касты идут `CastTarget`, хотя Impale — Point/AoE и требует `CastPosition`; критерий «эталон целиком на low без костылей» не доказан.
[major] plugins/sam63_threat_par_low.cpp:49-53 — находка раунда 3 не закрыта: «sqrt-free» шаг Ньютона `g=r*0.5; g=0.5*(g+r/g)` после одной итерации даёт ≈0.25r+1 вместо sqrt(r), скоринг завышает дистанцию на порядки и порог `tagged_>0.5` бессмысленен; low-эталон (г) не является рабочей декомпозицией core-решения.
[minor] sdk/include/dota/core_entities.hpp:767-790 — плоские `Get`-алиасы как второе имя канона (`NPC::GetItemById/GetAbilityById/GetModifierById`, `Ability::GetOwnerNPC`, `Item::GetCost`) по-прежнему живут; §4.4 в entities.hpp закрыт (`Health()/Pos()/Mana()` — `Option`, `TryHealth/TryPos/TryMana` удалены).

### Часть 2/3
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/traits.hpp:176 — `float mana = Mana();` не соберётся: `Mana()` теперь `fn::Option<float>` (entities.hpp:1527), у Option нет конверсии в float; нужен `Mana().ValueOr(...)` — миграция §4.4 недоделана в SDK-шапке.
[critical] plugins/sam63_threat_par.cpp:29-30 — `static_cast<float>(me.Health())` и `const Vector here = me.Pos();` не соберутся: `Health()/Pos()` возвращают `Option`, эталон (г) сломан канон-миграцией.
[critical] plugins/sam63_map_aware.cpp:36,45 — `const Vector here = me.Pos();` не соберётся (Option<Vector> в Vector), эталон (в) сломан миграцией §4.4.
[critical] tests/fentanyl_sdk_tests.cpp:11759 — `const Vector here = me.Pos();` в RunSuite40Sam63 не соберётся, гейт «эталоны проходят MockWorld-тесты» не доказан.
[critical] plugins/tinker_brain.cpp:223,447,456,480,489,874,884 — `static_cast<float>(me.Health())` и `me.Mana()` как скаляры не соберутся после возврата Option; то же в plugins/b2_probe.cpp:73,105, plugins/sam68_tinker_farm.cpp:155, plugins/safe_auto

Проверь по текущему diff, что эти находки закрыты. НЕ поднимай заново то, что уже исправлено. REQUEST_CHANGES — только за по-прежнему открытые или новые critical/major.

## План автора (PLAN.md)
# PLAN.md — SAM-61 (служебный, в коммит не включать)

## Статус
Продолжение прошлой попытки (PR #13, REQUEST_CHANGES от 2026-12-06).
Shell сломан (bubblewrap), поэтому вместо `git log`/сборки — проверка чтением кода.

## Шаг 1. Разбор блокеров ревью — DONE
- [x] (1) PR dirty — процессное, за поллером (rebase/merge), не код.
- [x] (2) Сборка после снятия зонтичных инклюдов — локально запрещена правилами;
      статически проверено: tiered `fn/` без umbrella-инклюдов, `omni.hpp`
      гранулярный, мигрировавшие `match_objects.hpp`/`orders.hpp`/`par_query.hpp`/
      `snapshot.hpp` самодостаточны по именуемым `fn::`-символам. Зелёный CI —
      за GitHub Actions после PR.
- [x] (3) Пины бюджетов — приняты осознанно; добавлено явное предложение
      в `docs/fn_runtime.md` §6 (антирост, не согласие с превышением).
- [x] (4) `BoundNanoTime() = -1.0` — аудит всех прямых читателей `NanoTime`:
      только `fn/time.hpp:29` (assert ≥ 0, громкий abort) и `fn/exec.hpp:1099`
      (3 spin-сайта гардят `t0 >= 0.0`); комментарий в `runtime_bind.hpp`
      уточнён перечислением сайтов.
- [x] (5) `speculate.hpp` forward-declares `struct SnapshotView` — совпадает
      с `struct SnapshotView` в `dota/snapshot.hpp:51`, C4099 нет. Без правок.

## Шаг 2. Добор fn:: по критерию включения — DONE (проверка, без добора)
Состав `fn/` по тирам, заимствования (§4), исключения (§3), слои (§5) —
в `docs/fn_runtime.md`. Новых сценариев из эталонов [1/8] / гл. 6–8,
требующих новых примитивов, чтением не выявлено; раздув набора запрещён
критерием §5.2. Новых заголовков не добавлялось.

## Шаг 3. Слои low-level ↔ core ↔ opt-in high-level — DONE (проверка)
Тройной пример в `docs/fn_runtime.md` §5; `math.hpp`/`time.hpp` — тонкие
обёртки над `CrtApi`; `speculate.hpp` документирует low-level эквивалент.
Без правок.

## Шаг 4. Верификация — чтением кода (сборка/тесты — CI после PR)
- [x] Нет tiered-инклюдов `core_stl`/`ext` в `fn/`; нет прямых
      `<cmath>/<cstdio>/<algorithm>` в `fn/`; нет запрещённых `std::`-типов
      (только views/traits).
- [x] `units.hpp` без `<cmath>`; `DOTA_SCRATCH_TLS` = `static`, не TLS.
- [ ] Нужна живая проверка владельца: зелёный CI (build + `fn-budget-check`
      + аудит `.obj` + сьюты, incl. suites 16/time/math/speculate).

# SAM-63 — план (2026-12-06, продолжение; shell мёртв: только правки, CI у поллера)

Контекст: поправка владельца отменяет фасады и kCapRaw-стены; три публичных
слоя low/core/high. umbrella_parity.hpp — шим (не трогать структуру).
SAM-62 уже в дереве (orders L0/L1/L2, units, types) — эти файлы не трогать.

Что уже сделано прошлой попыткой (не переделывать):
- low.hpp (публичный low 1:1), omni включает low + combo/farm/map_aware/threat
- 4 эталона в plugins/sam63_*.cpp, docs/plugin-authoring.md, parity_coverage.md
- Канон-имена в классах (GetX-дубли удалены), OnEntityCreate/OnNpcSpawned есть

Остаток (проверено чтением кода, без сборки):
1. [x] Разбор: GetX() удалены, но 5 вызовов в плагинах сломаны (красный CI):
   starter_script:113, sam68_tinker_farm:138, sam68_ward_tri:62+77,
   b2_probe:73+105; плюс example_umbrella:101 GetUnitName; плюс stale-комменты
   combo.hpp:5-7, types.hpp:363-366, farm.hpp:10.
2. [x] Миграция п.1: GetAbsOrigin→Pos, GetTeamNum→Team, GetUnitName→Name
   (семантика 1:1, те же вербы). Stale-комменты → канон. Финальный свип
   GetX по sdk/plugins/tests/host — ноль совпадений.
3. [x] RunSuite40 в tests/fentanyl_sdk_tests.cpp + вызов в main:
   (a) Lion: LocalHero→As<Lion>→EnemiesOf-цепочка→ClosestTo→pool→Sequencer
       Start/Tick(Fired,Waiting)→MockPopOrders≥1, issuer==me.
   (b) Farm: BestLastHit→creep match→AttackTarget→1 ордер AttackTarget.
   (c) Map-aware: TeleportsInto+курсор→PathDanger детерминирован→
       low::EmitOrder→MoveToPosition loopback.
   (d) Threat: SnapshotNow(has_tick,count)→par_for скоринг детерминирован→
       ранение→ShouldRetreat→EscapeMove loopback.
   Все символы сверены с заголовками и моком (SoA, MockAddAction,
   MockUpdateUnit, MockSetActionCooldown, HasOrder/PopAllOrders).
4. [x] Док: короткий Spawning-нюанс (§4.4) в plugin-authoring.md; статус
   в tools/check/canon_names.md (миграция выполнена).
5. [ ] НЕ делать (сознательно): detail/raw.hpp+kCapRaw (отменено поправкой),
   роспуск umbrella-секций (шим подтверждён ревью), правки файлов SAM-62,
   новые OBJ-plumbing/гейты (нетранзитивный риск без сборки).
   Открытые пункты: живой-проверки быть не может — в отчёте пункт
   «нужна живая проверка владельца» для поведения эталонов в игре.


## Состав PR (git diff --stat против `dev`)
```
### SAM-61 (эта ветка, HEAD):
 TASK-CONFLICT-1.md                                 |   18 -
 TASK-REVIEW-3-1.md                                 | 3010 --------------------
 TASK-REVIEW-3-2.md                                 |  730 -----
 TASK-SURVEY-3.md                                   |  195 +-
 TASK-SURVEY-4.md                                   |  192 ++
 TASK-SURVEY-5.md                                   |  206 ++
 docs/fn_runtime.md                                 |  175 ++
 justfile                                           |   93 +-
 plugins/sam68_stacker.cpp                          |    4 +-
 plugins/tinker_brain.cpp                           |   67 +-
 sdk/include/dota/arena_soa.hpp                     |    2 +-
 sdk/include/dota/async.hpp                         |    2 +-
 sdk/include/dota/awareness.hpp                     |    2 +-
 sdk/include/dota/combat.hpp                        |    2 +-
 sdk/include/dota/detail/runtime_bind.hpp           |   12 +-
 sdk/include/dota/engine_io.hpp                     |    1 +
 sdk/include/dota/entities.hpp                      |    4 +-
 sdk/include/dota/entity_map.hpp                    |    4 +-
 sdk/include/dota/events.hpp                        |    1 +
 .../dota/generated/game_event_payloads.gen.hpp     |    4 +-
 sdk/include/dota/human.hpp                         |    3 +-
 sdk/include/dota/match_objects.hpp                 |    2 +
 sdk/include/dota/menu_and_callbacks.hpp            |    1 +
 sdk/include/dota/omni.hpp                          |   24 +-
 sdk/include/dota/par_query.hpp                     |    3 +-
 sdk/include/dota/phase.hpp                         |    2 +-
 sdk/include/dota/snapshot.hpp                      |    2 +-
 sdk/include/dota/tactical_intelligence.hpp         |    3 +-
 sdk/include/dota/umbrella_parity.hpp               |    3 +-
 sdk/include/dota/units.hpp                         |    5 +-
 sdk/include/dota/vscript_global.hpp                |    1 +
 sdk/include/fn/algo.hpp                            |    2 +-
 sdk/include/fn/bitset.hpp                          |    2 +-
 sdk/include/fn/core_stl.hpp                        |   50 +-
 sdk/include/fn/crt.hpp                             |    3 +
 sdk/include/fn/exec.hpp                            |    4 +-
 sdk/include/fn/ext.hpp                             |   22 +-
 sdk/include/fn/fixed.hpp                           |    1 -
 sdk/include/fn/fn.hpp                              |    1 +
 sdk/include/fn/math.hpp                            |   39 +
 sdk/include/fn/parallel.hpp                        |    2 +-
 sdk/include/fn/rand.hpp                            |    2 -
 sdk/include/fn/scratch.hpp                         |    2 +-
 sdk/include/fn/speculate.hpp                       |    9 +-
 sdk/include/fn/str.hpp                             |    2 +-
 sdk/include/fn/task.hpp                            |    4 +-
 sdk/include/fn/time.hpp                            |   74 +
 sdk/include/nx/core_stl.hpp                        |    9 +-
 tests/fentanyl_sdk_tests.cpp                       |   65 +-
 49 files changed, 1075 insertions(+), 3991 deletions(-)
### SAM-63 + SAM-57 (origin/dev):
 TASK-CONFLICT-2.md                             |   19 +
 TASK-SURVEY-3.md                               |  183 +++-
 TASK-SURVEY-4.md                               |  241 +++++
 TASK-SURVEY-5.md                               |  265 ++++++
 docs/plugin-authoring.md                       |   94 +-
 plugins/b2_probe.cpp                           |    4 +-
 plugins/clean_mod_example.cpp                  |    6 +-
 plugins/easy_script.cpp                        |    2 +-
 plugins/example_umbrella.cpp                   |    4 +-
 plugins/first_script.cpp                       |    2 +-
 plugins/hud_augmenter.cpp                      |    2 +-
 plugins/industrial_showcase.cpp                |   10 +-
 plugins/safe_auto_farmer.cpp                   |   18 +-
 plugins/sam63_farm_assist.cpp                  |   35 +
 plugins/sam63_farm_assist_low.cpp              |   57 ++
 plugins/sam63_lion_combo.cpp                   |   53 ++
 plugins/sam63_lion_combo_low.cpp               |  115 +++
 plugins/sam63_map_aware.cpp                    |   66 ++
 plugins/sam63_map_aware_low.cpp                |   79 ++
 plugins/sam63_threat_par.cpp                   |   70 ++
 plugins/sam63_threat_par_low.cpp               |   94 ++
 plugins/sam68_stacker.cpp                      |    9 +-
 plugins/sam68_tinker_farm.cpp                  |   14 +-
 plugins/sam68_ward_tri.cpp                     |    4 +-
 plugins/starter_script.cpp                     |    2 +-
 plugins/tinker_brain.cpp                       |  153 +--
 plugins/tinker_typed_controller.cpp            |    2 +-
 plugins/universal_guardian.cpp                 |    2 +-
 sdk/include/dota/arena_soa.hpp                 |    7 +-
 sdk/include/dota/automation.hpp                |   18 +-
 sdk/include/dota/channel_state.hpp             |    7 +-
 sdk/include/dota/clash.hpp                     |   91 +-
 sdk/include/dota/combat.hpp                    |   25 +-
 sdk/include/dota/combo.hpp                     |   23 +-
 sdk/include/dota/context.hpp                   |    3 +-
 sdk/include/dota/core_entities.hpp             |  268 +++++-
 sdk/include/dota/core_objects.hpp              |   16 +-
 sdk/include/dota/damage.hpp                    |   14 +-
 sdk/include/dota/dx.hpp                        |   43 +-
 sdk/include/dota/dx_combo.hpp                  |    2 +-
 sdk/include/dota/engine_io.hpp                 |  163 +++-
 sdk/include/dota/entities.hpp                  |  256 ++---
 sdk/include/dota/farm.hpp                      |   15 +-
 sdk/include/dota/generated/items/items.gen.hpp |    2 +-
 sdk/include/dota/hud_ui.hpp                    |    2 +-
 sdk/include/dota/human.hpp                     |   52 +-
 sdk/include/dota/low.hpp                       |  301 ++++++
 sdk/include/dota/map_aware.hpp                 |   33 +-
 sdk/include/dota/match_objects.hpp             |    2 +-
 sdk/include/dota/monitors.hpp                  |  121 ++-
 sdk/include/dota/nav_anim.hpp                  |    2 +-
 sdk/include/dota/omni.hpp                      |    2 +-
 sdk/include/dota/orders.hpp                    |  128 ++-
 sdk/include/dota/play.hpp                      |   16 +-
 sdk/include/dota/player_economy.hpp            |   45 +-
 sdk/include/dota/prediction.hpp                |   31 +-
 sdk/include/dota/query.hpp                     |   61 +-
 sdk/include/dota/save_select.hpp               |    6 +-
 sdk/include/dota/script.hpp                    |    8 +-
 sdk/include/dota/services.hpp                  |  148 +++
 sdk/include/dota/tactical_intelligence.hpp     |   55 +-
 sdk/include/dota/targeting.hpp                 |    4 +-
 sdk/include/dota/threat.hpp                    |   19 +-
 sdk/include/dota/traits.hpp                    |    7 +-
 sdk/include/dota/types.hpp                     |    2 +-
 sdk/include/dota/umbrella_parity.hpp           | 1213 +-----------------------
 sdk/include/dota/vscript_entities.hpp          |    6 +-
 sdk/include/dota/vscript_global.hpp            |    2 +-
 sdk/include/dota/world_objects.hpp             |  208 +++-
 tests/fentanyl_sdk_tests.cpp                   |  371 +++++++-
 tests/test_omni_plugin.cpp                     |   16 +-
 tools/check/canon_names.md                     |  105 ++
 tools/check/parity_coverage.md                 |   28 +
 tools/codegen-rs/src/items.rs                  |    2 +-
 74 files changed, 3803 insertions(+), 1751 deletions(-)

```

## Что сделать
Составь список файлов, которые тебе реально нужны для вердикта по этой задаче. Формат — только строки вида:
`NEED: <путь>` — файл целиком, или `NEED: <папка/>` — все файлы папки.
- Проси всё, где есть исполняемая логика, конфиги, workflows, миграции, и всё, что задача прямо называет.
- Смело пропускай: сгенерированный код, пачки данных и ассетов, чистые переименования, вендорщину (third_party), если задача её не трогает, тесты-фикстуры без логики.
- Сомневаешься — проси: цена лишнего файла ниже цены пропущенного бага.
- Если по составу и задаче вердикт очевиден без чтения кода — можно сразу вердикт в обычном формате ревью: первая строка `VERDICT: APPROVE` или `VERDICT: REQUEST_CHANGES`, дальше находки.
Без прозы: только строки NEED и/или вердикт-блок.