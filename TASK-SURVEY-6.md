# Ты — независимый ревьюер. Раунд 6. Стадия разведки: код НЕ править, вердикт по существу — позже.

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

## Находки прошлых раундов
### Раунд 1
Ревьюер сам выбрал, что читать: 41 из 47 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/1
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/low.hpp:28 — не мигрирован на гранулярные инклуды: всё ещё `#include "fn/core_stl.hpp"` (теперь tombstone с `#error`), а `sdk/include/dota/omni.hpp:21` тянет `low.hpp` транзитивно, поэтому ломаются все потребители omni (плагины `sam68_stacker`/`tinker_brain`, `dota/fentanyl.hpp`, `dota/script.hpp`, тесты) и гейт `just fn-budget-check` (ветка `umbrellaUsers` в justfile:579); `docs/fn_runtime.md` §2 утверждает, что все `dota/`-потребители мигрированы, но `low.hpp` в списке нет.
[major] sdk/include/dota/human.hpp:43 — новый `#include "dota/umbrella_parity.hpp"` нарушает refgate G12 (ноль инклюдов шима, allowlist пуст, `tools/refgate/allowlist.txt:20-22`) и создаёт цикл `human.hpp → umbrella_parity.hpp → human.hpp`; по SAM-63 §4.3 включать надо канонические дома напрямую, а не шим.
[major] sdk/include/dota/tactical_intelligence.hpp:9 — новый `#include "dota/umbrella_parity.hpp"` нарушает refgate G12 (allowlist без G12-исключений) — гейт краснеет; включать канонические дома напрямую.
[major] TASK-CONFLICT-1.md:1 (и TASK-SURVEY-3.md, TASK-SURVEY-4.md, TASK-SURVEY-5.md, TASK-SURVEY-6.md) — служебные survey/conflict-файлы в diff PR; по плану они не должны коммититься, PR dirty — удалить из diff (`git rm` / убрать коммит) до мерджа.
[minor] justfile:527 (и docs/fn_runtime.md:164) — пины бюджетов `T0 ≤ 96256 Б ≈94 КБ / весь fn ≤ 300118 Б ≈293 КБ` вместо дизайн-целей `§5.3: T0 ≤25 КБ, весь fn ≤120 КБ`: задокументировано как осознанный антирост-пин, дизайн-цели формально не выполнены (follow-up: вывод `str`/`variant`).
[minor] docs/fn_runtime.md:82 — утверждение, что `umbrella_parity.hpp` включает гранулярные заголовки напрямую, устарело: шим не содержит ни одного `fn/`-инклуда (только дома `dota/*`).
[minor] plugins/tinker_brain.cpp:414 (и остальные места) — `std::hypot(dx,dy)` заменена на `fn::Sqrt(dx*dx+dy*dy)`: при больших координатах квадрат float переполняется в inf (у `hypot` такого нет); на игровых координатах не воспроизводится, семантика изменена молча.
[minor] justfile:523 — гейт `fn-budget-check` проверяет транзитивное замыкание только внутри `fn/`, а границу T2→`dota/` (только `abi_autogen.hpp` + `units.hpp` из `docs/fn_runtime.md` §1) машинно не проверяет.

### Раунд 2
Ревьюер сам выбрал, что читать: 32 из 48 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/2
VERDICT: REQUEST_CHANGES
[major] TASK-SURVEY-1.md:1, TASK-SURVEY-3.md:1, TASK-SURVEY-4.md:1, TASK-SURVEY-5.md:1, TASK-SURVEY-6.md:1 — служебные survey/prompt-файлы по-прежнему в diff PR против `dev` (234/163/145/160/180 строк изменений, TASK-CONFLICT-1.md при этом убран); по плану и находке раунда 1 они не должны коммититься — удалить из коммита (`git rm` + коммит), PR остаётся dirty-лишним.
[minor] justfile:528 — пины `T0 ≤ 96256 Б ≈ 94 КБ / весь fn ≤ 300118 Б ≈ 293 КБ` вместо дизайн-целей `T0 ≤ 25 КБ / весь fn ≤ 120 КБ`: задокументировано как осознанный антирост-пин (justfile:515-522, docs/fn_runtime.md:165-179), дизайн-цели формально не выполнены (follow-up: вывод `str`/`variant`) — не блокер.
[minor] plugins/tinker_brain.cpp:414 — `fn::Sqrt(dx*dx+dy*dy)` вместо `std::hypot(dx,dy)`: при больших координатах квадрат float переполняется в inf (у `hypot` такого нет); на игровых координатах не воспроизводится, семантика изменена молча.

Проверено и закрыто (не в находках): `sdk/include/dota/low.hpp:28` теперь `#include "fn/option.hpp"` (не tombstone `fn/core_stl.hpp`), `dota/omni.hpp:21` тянет его без зонтика; `sdk/include/dota/human.hpp:43` теперь `dota/services.hpp` и `sdk/include/dota/tactical_intelligence.hpp:9` теперь `dota/world_objects.hpp` — обоих `#include "dota/umbrella_parity.hpp"` нет, цикла `human ↔ umbrella_parity` и нарушения refgate G12 нет; `docs/fn_runtime.md:82-88` исправлена — `low.hpp` в списке мигрированных, про `umbrella_parity.hpp` сказано верно (ноль `fn/`-инклюдов); гейт T2→`dota/` машинно проверяется точным allowlist (`justfile:584-588`).

### Часть 2/2
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/omni.hpp:90 — `namespace nx = ::fn` стоит ПОСЛЕ всех инклудов, а не-зависимые юзы `nx::` идут РАНЬШЕ: `sdk/include/dota/arena_soa.hpp:88` (`inline nx::TempVec<CHero,16> EnemyHeroes()` — omni тянет его на строке 3) и `sdk/include/dota/generated/heroes/arc_warden.gen.hpp:152` (`nx::Option<ArcWarden> ActiveClone()`), т.е. любой TU через omni не компилируется (раньше alias жил в `fn/core_stl.hpp` и был виден до юзов; новые гранулярные инклуды в `entities.hpp`/`query.hpp` alias не дают, а поиск по `sdk/include` находит единственное определение — это omni:90). MSVC-терпимость к зависимым `nx::Option<BuffT>` тут не спасает: оба места не-зависимы, ошибка C2653 гарантирована, зелёного CI быть не может.
[major] TASK-SURVEY-1.md:1, TASK-SURVEY-3.md:1, TASK-SURVEY-4.md:1, TASK-SURVEY-5.md:1, TASK-SURVEY-6.md:1 — служебные survey-файлы по-прежнему в diff PR (переименовано/изменено против dev, не удалены); закрытие находки раунда 1 не произошло, PR dirty — удалить из diff до мерджа.
[minor] justfile:528 / docs/fn_runtime.md:168 — пины `T0 ≤ 96256 Б, весь fn ≤ 300118 Б` вместо дизайн-целей §5.3 (`T0 ≤ 25 КБ, весь fn ≤ 120 КБ`): осознанный антирост-пин, задокументирован как принятый владельцем, но формально цели не выполнены

### Раунд 3
Ревьюер сам выбрал, что читать: 35 из 49 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/2
VERDICT: REQUEST_CHANGES
[major] TASK-SURVEY-1.md:1, TASK-SURVEY-2.md:1, TASK-SURVEY-3.md:1, TASK-SURVEY-4.md:1, TASK-SURVEY-5.md:1, TASK-SURVEY-6.md:1 — служебные survey/prompt-файлы по-прежнему в diff PR против dev (234/293/163/145/160/180 строк изменений, TASK-CONFLICT-1.md при этом убран); по плану и находке раунда 1 они не должны коммититься — удалить из коммита (git rm + коммит), PR остаётся dirty-лишним.
[minor] justfile:527 / docs/fn_runtime.md:167-179 — пины T0 ≤ 96256 Б ≈94 КБ / весь fn ≤ 300118 Б ≈293 КБ вместо дизайн-целей §5.3 (T0 ≤25 КБ / весь fn ≤120 КБ): осознанный антирост-пин, задокументирован как принятый владельцем, но формально цели не выполнены (follow-up: вывод str/variant).
[minor] plugins/tinker_brain.cpp:414 — fn::Sqrt(dx*dx+dy*dy) вместо std::hypot(dx,dy): при больших координатах квадрат float переполняется в inf (у hypot такого нет); на игровых координатах не воспроизводится, семантика изменена молча.

Проверено и закрыто (не в находках): sdk/include/dota/low.hpp:28 — fn/option.hpp, не tombstone fn/core_stl.hpp; sdk/include/dota/human.hpp:43 — dota/services.hpp и sdk/include/dota/tactical_intelligence.hpp:9 — dota/world_objects.hpp, #include dota/umbrella_parity.hpp нет, refgate G12 чист; sdk/include/dota/omni.hpp:89-91 — alias убран из omni, namespace nx = ::fn живёт в sdk/include/dota/entities.hpp:21 (общий корень), query.hpp:4 и arena_soa.hpp:3-5 идут через entities.hpp, core_entities.hpp:3 тоже — оба не-зависимых юза (arena_soa.hpp:88 nx::TempVec, arc_warden.gen.hpp ActiveClone nx::Option через core_entities→entities) теперь видны до юза; fn/time.hpp:25-28 — HasClock пробует >=0.0, NowSeconds FN_ASSERT >=0.0 (kv. зонда нет), docs/fn_runtime.md §2/§6 про variant/пины исправлены, fn/core_stl.hpp:11 — tombstone #error.

### Часть 2/2
VERDICT: REQUEST_CHANGES
[major] TASK-SURVEY-1.md:1, TASK-SURVEY-2.md:1, TASK-SURVEY-3.md:1, TASK-SURVEY-4.md:1, TASK-SURVEY-5.md:1, TASK-SURVEY-6.md:1 — служебные survey/prompt-файлы по-прежнему в diff PR против `dev` (234/293/163/145/160/180 строк изменений, TASK-SURVEY-6.md при этом ещё и перезаписан промптом SAM-61); по плану и находкам раундов 1–2 они не должны коммититься — удалить из diff (`git rm` + коммит), PR остаётся dirty-лишним.
[minor] justfile:528 / docs/fn_runtime.md:168 — пины `T0 ≤ 96256 Б, весь fn ≤ 300118 Б` вместо дизайн-целей §5.3 (`T0 ≤ 25 КБ, весь fn ≤ 120 КБ`): осознанный антирост-пин, задокументирован как принятый владельцем, но формально цели не выполнены (follow-up: вывод `str`/`variant`) — не блокер.
Проверено и закрыто (не в находках): critical раунда 2 закрыт — `namespace nx = ::fn` теперь один в `sdk/include/dota/entities.hpp:21` (в `omni.hpp` alias нет, только NOTE:89-91); цепочки: `arena_soa.hpp:88` идёт через `query.hpp:4`→`entities.hpp`, `arc_warden.gen.hpp:152` — через собственный `core_entities.hpp:3`→`entities.hpp`, оба юза после alias; п

### Раунд 4
Ревьюер сам выбрал, что читать: 13 из 49 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/1
VERDICT: REQUEST_CHANGES
[major] TASK-SURVEY-1.md:1,TASK-SURVEY-2.md:1,TASK-SURVEY-3.md:1,TASK-SURVEY-4.md:1,TASK-SURVEY-5.md:1,TASK-SURVEY-6.md:1 — служебные survey/prompt-файлы по-прежнему в diff PR против dev (234/293/163/145/160/180 строк изменений, TASK-SURVEY-3.md ещё и перезаписан промптом SAM-61); по плану и находкам раундов 1–3 они не должны коммититься — удалить из diff (`git rm` + коммит), PR остаётся dirty-лишним.
[minor] justfile:527/docs/fn_runtime.md:168 — пины T0 ≤ 96256 Б, весь fn ≤ 300118 Б вместо дизайн-целей §5.3 (T0 ≤ 25 КБ, весь fn ≤ 120 КБ): осознанный антирост-пин, задокументирован как принятый владельцем, но формально цели не выполнены (follow-up: вывод str/variant) — не блокер.
[minor] plugins/tinker_brain.cpp:414 — fn::Sqrt(dx*dx+dy*dy) вместо std::hypot(dx,dy): при больших координатах квадрат float переполняется в inf (у hypot такого нет); на игровых координатах не воспроизводится, семантика изменена молча.
Проверено и закрыто (не в находках): critical раунда 2 закрыт — `namespace nx = ::fn` один в `sdk/include/dota/entities.hpp:21` (в `omni.hpp` alias нет, только NOTE:89-91); кол-во раунда 1 без изменений и без `fn/Sqrt` в CrtApi; `BoundNanoTime!=0` — `fn/time.hpp:HasClock` пробует `>=0.0`, `NowSeconds` `FN_ASSERT>=0.0`; `speculate.hpp:34` `struct SnapshotView` == `dota/snapshot.hpp:51` `struct` — class-key совпадает, C4099 нет; `dota/low.hpp` на `fn/option.hpp`, `human.hpp`/`tactical_intelligence.hpp` без `umbrella_parity.hpp` — refgate G12 чист.

### Раунд 5
Ревьюер сам выбрал, что читать: 19 из 49 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/1
VERDICT: REQUEST_CHANGES
[major] TASK-SURVEY-1.md:1, TASK-SURVEY-2.md:1, TASK-SURVEY-3.md:1, TASK-SURVEY-4.md:1, TASK-SURVEY-5.md:1, TASK-SURVEY-6.md:1 — служебные survey/prompt-файлы по-прежнему в diff против dev (234/293/163/145/160/180 строк изменений, TASK-SURVEY-3.md перезаписан промптом SAM-61, TASK-SURVEY-6.md — промптом раунда 6); по плану и находкам раундов 1–4 они не должны коммититься — удалить из diff (`git rm` + коммит), PR остаётся dirty-лишним.
[minor] justfile:528 / docs/fn_runtime.md:168 — пины `T0 ≤ 96256 Б, весь fn ≤ 300118 Б` вместо дизайн-целей §5.3 (`T0 ≤ 25 КБ, весь fn ≤ 120 КБ`): осознанный антирост-пин, задокументирован как принятый владельцем, но формально цели не выполнены (follow-up: вывод `str`/`variant`) — не блокер.
[minor] plugins/sam68_stacker.cpp:22 — добавлен `#include <fn/math.hpp>`, но в файле `fn::Sqrt`/`fn::Sin`/`fn::Cos` не вызываются (длина — `std::hypot`); мёртвый инклуд.

Проверено и закрыто (не в находках): critical раунда 2 закрыт — `namespace nx = ::fn` один в `sdk/include/dota/entities.hpp:21` (в `omni.hpp` alias нет, только NOTE:89-91); `sdk/include/dota/low.hpp:28` — `fn/option.hpp`; `human.hpp:36,44-45` — `dota/engine_io.hpp` + `fn/option.hpp`/`fn/result.hpp` без `umbrella_parity.hpp`; `tactical_intelligence.hpp:10-11` — `fn/option.hpp`/`fn/vec.hpp` без шима — refgate G12 чист; `fn/time.hpp:25-38` — `HasClock` пробует `>= 0.0`, `NowSeconds` `FN_ASSERT >= 0.0`; `speculate.hpp:34` `struct SnapshotView` == `snapshot.hpp:51` `struct` — class-key совпадает, C4099 нет; `fn/core_stl.hpp:11` и `nx/core_stl.hpp:10` — tombstones с `#error`; minor `tinker_brain` закрыт — `MarchCrossTarget` на `std::hypot` (415), `fn::Sqrt(dx*dx+dy*dy)` в дереве нет.

Проверь по текущему diff, что эти находки закрыты. НЕ поднимай заново то, что уже исправлено. REQUEST_CHANGES — только за по-прежнему открытые или новые critical/major.

## План автора (PLAN.md)
# PLAN.md — SAM-61 (служебный, в коммит не включать)

## Статус
Продолжение прошлой попытки (PR #13, REQUEST_CHANGES владельца 2026-12-06).
Shell сломан (bubblewrap), сборка локально запрещена правилами — проверка чтением кода.
Кодовых правок не потребовалось: все 5 блокеров уже закрыты в дереве (проверено ниже).

## Шаг 1. Блокеры ревью — ПРОВЕРЕНО, закрыты в дереве
- [x] (1) PR dirty — процессное, за поллером (rebase/merge), не код.
- [x] (2) Сборка после снятия зонтиков — локально запрещена; статически:
      umbrella-инклюдов в `sdk/include` нет, прямых `<cmath>/<cstdio>/<algorithm>/`
      `<random>/<iostream>` в `fn/` нет. Зелёный CI — за GitHub Actions после PR.
- [x] (3) Пины бюджетов — осознанный антирост, задокументирован:
      `docs/fn_runtime.md` §6 + комментарии `justfile:497-523`. Без правок.
- [x] (4) `BoundNanoTime() = -1.0` — аудит всех читателей `->NanoTime`:
      только `fn/time.hpp` (HasClock пробует `>= 0.0`, NowSeconds `FN_ASSERT >= 0.0`)
      и `fn/exec.hpp:1761` ExecNowSec (сентинел; 3 spin-сайта гардят `t0 >= 0.0`:
      exec SyncWaitTimeout + task JoinHandle::Join + task Scope::JoinAll).
      Других читателей нет. Без правок.
- [x] (5) `speculate.hpp:31` forward `struct SnapshotView` == `struct SnapshotView`
      в `dota/snapshot.hpp:51`, C4099 нет. `par_query.hpp` берёт полный тип
      через `dota/snapshot.hpp:19`. Без правок.

## Шаг 2. Добор fn:: — DONE (проверка, без добора)
Состав/тиры/заимствования/исключения/слои — в `docs/fn_runtime.md` (§1–§5).
Новых сценариев из эталонов [1/8] / гл. 6–8, требующих новых примитивов,
чтением не выявлено; раздув запрещён критерием §5.2. Новых заголовков нет.

## Шаг 3. Слои — DONE (проверка)
`fn::CrtApiTable()` первоклассный (crt.hpp:64); `math.hpp`/`time.hpp` — тонкие
1:1 обёртки с FN_ASSERT; тройной пример low-level/core/смесь — дока §5;
`speculate.hpp:9-12` даёт low-level эквивалент. Без правок.

## Шаг 4. Верификация — чтением кода (сборка/тесты — CI после PR)
- [x] Тесты: HasClock зонд unbound/bound + `NowSeconds() >= 0.0`
      (tests/fentanyl_sdk_tests.cpp:12818-12832); RunSuite42 в файле.
- [x] Tombstones `fn/core_stl.hpp`, `fn/ext.hpp`, `nx/core_stl.hpp` с `#error`.
- [ ] Нужна живая проверка владельца: зелёный CI (build + `fn-budget-check`
      + аудит `.obj` + сьюты). За поллером/Actions.
- [ ] Поллеру: PR dirty + `TASK-SURVEY-*.md` на диске — убрать из diff
      (`git rm`, не коммитить служебное). Не моё: нет shell, удаление чужих
      файлов запрещено.


## Состав PR (git diff --stat против `dev`)
```
 TASK-SURVEY-1.md                                   | 234 ++++++-------
 TASK-SURVEY-2.md                                   | 293 +++++++---------
 TASK-SURVEY-3.md                                   | 384 +++++++--------------
 TASK-SURVEY-4.md                                   | 305 ++++++++--------
 TASK-SURVEY-5.md                                   | 331 ++++++++----------
 TASK-SURVEY-6.md                                   | 180 ++++++++++
 docs/fn_runtime.md                                 | 179 ++++++++++
 justfile                                           | 100 ++++--
 plugins/sam68_stacker.cpp                          |   2 +-
 plugins/tinker_brain.cpp                           |  62 ++--
 sdk/include/dota/arena_soa.hpp                     |   2 +-
 sdk/include/dota/async.hpp                         |   2 +-
 sdk/include/dota/awareness.hpp                     |   2 +-
 sdk/include/dota/combat.hpp                        |   2 +-
 sdk/include/dota/detail/runtime_bind.hpp           |  12 +-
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
 49 files changed, 1404 insertions(+), 1049 deletions(-)

```

## Что сделать
Составь список файлов, которые тебе реально нужны для вердикта по этой задаче. Формат — только строки вида:
`NEED: <путь>` — файл целиком, или `NEED: <папка/>` — все файлы папки.
- Проси всё, где есть исполняемая логика, конфиги, workflows, миграции, и всё, что задача прямо называет.
- Смело пропускай: сгенерированный код, пачки данных и ассетов, чистые переименования, вендорщину (third_party), если задача её не трогает, тесты-фикстуры без логики.
- Сомневаешься — проси: цена лишнего файла ниже цены пропущенного бага.
- Если по составу и задаче вердикт очевиден без чтения кода — можно сразу вердикт в обычном формате ревью: первая строка `VERDICT: APPROVE` или `VERDICT: REQUEST_CHANGES`, дальше находки.
Без прозы: только строки NEED и/или вердикт-блок.