# Ты — независимый ревьюер. Раунд 2. Стадия разведки: код НЕ править, вердикт по существу — позже.

Задача SAM-57: [2/8] Хост-пул: work stealing, 4–10 потоков, приоритеты, Jobs ABI v2
Задача SAM-58: [3/8] fn::exec — полная P2300-модель: три канала, let/upon, split, stop-token, schedulers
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

### SAM-57 [2/8] — Хост-пул

Главная хост-библиотека поднимает единый work-stealing пул, через который работает весь параллелизм плагинов. Дизайн — глава 6.1 (+ 6.4, 6.7-М4) целевого документа ([SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn)). Расширяет [SAM-36](https://linear.app/samariums/issue/SAM-36/sdk-work-stealing-pul-i-jobs-abi-5-13-verbov).

### SAM-58 [3/8] — fn::exec

`fn::exec` — единая модель асинхронности уровня C++26 `std::execution` (P2300), реализуемая в COFF-контракте (без исключений/RTTI/TLS). Дизайн — главы 6.2 и 6.6 (+ 6.7-М1/М5) целевого документа ([SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn)). Расширяет [SAM-37](https://linear.app/samariums/issue/SAM-37/sdk-senders-polnaya-model-fnexec-i-sliyanie-tryoh-mirov-konkurentnosti).

## Работа

### SAM-57 [2/8] — Пул в хосте

1. **Пул в хосте.** N воркеров настраивается хостом в диапазоне **4–10** (по умолчанию `min(hw_concurrency - 1, 8)`, но не ниже 4 и не выше 10; игровой поток в пул не входит). У каждого воркера — Chase-Lev deque: владелец push/pop с одного конца (LIFO — кэш-локальность, глубина fork-join), воры steal с противоположного (FIFO — крадётся самая крупная задача). Глобальная MPMC injector-очередь для задач извне пула (игровой поток, колбэки событий, другие модули). Выбор жертвы — random victim до K попыток, затем парковка на condvar с work-announcement, без спин-ожидания и thundering herd.
2. **Задача** — type-erased узел фиксированного размера: fn-ptr + inline-буфер состояния до 64 байт, owner-токен модуля, **приоритет**, stop-токен, дедлайн. Сверх буфера — аллокация из пула узлов хоста, не из квоты плагина. Через Jobs ABI ходят только opaque handle + thunk модуля; C++-объекты границу COFF не пересекают.
3. **Приоритеты / полосы (М4).** Три полосы: `Lane::Critical` (результат нужен в этом тике), `Lane::Default`, `Lane::Background` (исполняется только при пустых остальных, первая жертва отмены). Полоса — поле task_desc и свойство сендера в задачах \[3/8\]/\[5/8\].
4. **Jobs ABI v2:** к существующим 5 verb'ам добавить `Jobs_PoolInfo`, `Jobs_Spawn`, `Jobs_Join2` (rayon join: ожидающий воркер сам ворует и исполняет), `Jobs_ScopeEnter/ScopeExit` (structured scope модуля), `Jobs_YieldNow`, `Jobs_NowNs/Jobs_TickRemainingNs`, `Jobs_SnapshotAcquire/Release` (интерфейс; наполнение снапшота — задача \[5/8\]), `Jobs_LaneSubmit`. Итого Jobs-группа 13 verb'ов, capability `kCapJobs`. Открытый вопрос Р5 дизайна (отдельный `JobsApiTable*` vs рост `CoreApiTable`) решить до написания verb'ов и зафиксировать решением в комментарии issue.
5. **Гранулярность.** `Jobs_ParallelFor` остаётся быстрым путём: хост режет диапазоны адаптивно (стартовая эвристика по стоимости/числу сущностей), вор при краже диапазона делит его пополам (splitting); плагин задаёт только `min_batch`-подсказку.
6. **Unload/reload (6.4, Р7).** Reload = `request_stop` по owner-scope → дренирование задач модуля с таймаутом → unload. Диагностика in-flight: при таймауте хост называет scope и задачи, которые не остановились; «reload иногда просто не работает» без диагностики — не приёмка. После unload учёт задач модуля у хоста = 0.

### SAM-58 [3/8] — fn::exec

1. **Три канала завершения — обязательно.** Receiver получает ровно одно из `set_value(...)` / `set_error(E)` / `set_stopped()`. Ошибка типизирована параметром сендера (`sender<T, E>`), не обязательно `ExecError`: доменные сендеры несут `CastError`/`OrderError`. `Result`-завёртка — только на терминальных адаптерах.
2. **Состав** (к существующим Just/Schedule/ContinuesOn/Then/Bulk добавить): фабрики `just_error`, `just_stopped`, `read_env`; адаптеры `upon_error`, `upon_stopped`, `let_value`, `let_error`, `let_stopped`, `starts_on`, `on(sched, sender)`, `when_all` **variadic без потолка 4**, `when_any`, `split` (multicast, результат шарится), `stopped_as_error`, `stopped_as_optional`, `timeout(Seconds, sched)` как адаптер, `retry(policy)` только для idempotent. Терминалы: `sync_wait`, `sync_wait_timeout`, `start_detached(s, owner)`.
3. **StopToken — сквозной.** Часть env каждого сендера (`get_stop_token(receiver.env)`): каждый адаптер пробрасывает вниз; планировщики проверяют перед стартом задачи и на `Jobs_YieldNow`; отмена кооперативная и честная (не проверяющая токен задача доводится до конца, результат уходит в `set_stopped`). Источник по умолчанию — owner-scope модуля: unload/reload дёргает `request_stop` на всех scope — это единственный обещанный платформой механизм отмены.
4. **Operation state без аллокаций.** `connect` возвращает op-state по значению; цепочка собирается в единый тип на этапе connect; inline-буфер для мелких цепочек; quota-аллокация — только при явном `split`/боксе; никакого `std::function` на шаг. `AnySender<T,E>` — явный инструмент type-erasure на границах, не скрытая цена (риск Р1 дизайна: бюджет инстанцирований в COFF измеряется, а не предполагается).
5. **Schedulers как типы** с affinity в типе: `GameTickScheduler`, `WorkerPoolScheduler`, `LaneScheduler<Lane>`, `PhaseScheduler<Phase>` (фазы тика М1: PreUpdate/Think/Orders/PostOrders/Draw), `SnapshotScheduler`. Хост проверяет affinity при enqueue: сендер игрового потока на воркере = `set_error(ExecError::WrongThread)` в debug, не UB. Draw-сендеры не могут выдавать ордера по типу.
6. **Бюджеты тика (6.6).** Мягкий бюджет модуля на игровом потоке (по умолчанию 2 мс/тик на continuations); сендер, не влезающий в остаток, **переносится на следующий тик**, а не прорывает бюджет. Дедлайн и `timeout` — один механизм (`Jobs_TickRemainingNs` + проверки на границах адаптеров). Открытый вопрос Р6 (глобальный бюджет всех плагинов + деление) — предложить политику хоста в комментарии issue до реализации.
7. **Event backpressure (М5)** как часть модели доставки: подписка объявляет `.on(scheduler)`, `.buffer(N, Overflow::DropOldest|CoalesceBy<Key>|Fail)`; высокочастотные события сливаются по ключу сущности.

## Зависимости

Пул и Jobs ABI v2 — задача \[2/8\]. До неё допустима работа против MockWorld-реализации verb'ов.

## Критерии приёмки

### SAM-57 [2/8]

* Бенчмарк-сьют пула: масштабирование SoA-батчей на 1/4/6/10 воркерах (кривая в PR), overhead spawn на задачу измерен.
* Тест: reload под нагрузкой пула не падает и не зависает; после unload задач модуля не остаётся.
* Тест полос: Background-задача не задерживает Critical при занятом пуле.
* Все 13 Jobs-verb'ов покрыты MockWorld-тестами; capability-фильтрация работает (без `kCapJobs` указатели занулены).

### SAM-58 [3/8]

* Сьют композиции: каждый адаптер × каждый канал завершения (value/error/stopped) — тесты зелёны.
* Тест отмены: stop на scope останавливает цепочки детерминированно; тест бюджета: очередь GameTick-сендеров под синтетической перегрузкой не прорывает бюджет тика.
* Аудит `.obj`: ни одного exception-external; размер инстанцирований exec в эталонном плагине измерен и в PR.
* `dota::TaskScope/ActionPlanner` НЕ трогать здесь — их слияние делается в \[4/8\] поверх готового exec.

## Правила для автономного агента (общие для всех задач набора)

* Источник правды по дизайну — целевой документ SDK (777 строк, 13 глав), целиком залитый комментариями в [SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn), файл в репозитории владельца: `docs/` проекта и разборы референсов Umbrella / Melonity / Octarine (wrapper-master) / VScript. Перед работой прочитать релевантные главы целиком, не по оглавлению.
* Архитектура платформы НЕ пересматривается и альтернативы не предлагаются: C++-плагины → COFF → host loader/core → `CoreApiTable`; COFF-контракт как данность: без исключений, без RTTI, без TLS, whitelist externals, квота хипа 16 MiB на модуль, capability-фильтрация таблицы, hot reload. Игровой поток один; сырой ABI и хуки — host-only.
* Дисциплина кода — ponytail (full): наименьшее изменение, полностью решающее задачу; лестница YAGNI → stdlib/`fn::` → существующий механизм платформы → минимум кода. Никаких костылей и заглушек, возвращающих правдоподобные значения: платформа чего-то не умеет — тип это показывает (`Option` / `Result<_, NotProven>` / отсутствие capability).
* Перед работой проверить скиллы в `~/skills/` и следовать подходящим; если скилла под подзадачу нет — искать через мета-скиллы (find-skills / universal-skill-finder), проверять найденное перед установкой.
* Каждый PR: сборка + существующие сьюты зелёны, аудит `.obj` на externals вне whitelist, новые публичные методы — с тестами на MockWorld. Done ставит только владелец; итог задачи — PR + комментарий в issue с тем, что сделано, какими гейтами проверено и что осталось.
* Живая игра агенту недоступна: всё, что требует live-проверки, оформляется как MockWorld/офлайн-гейт + явный пункт «нужна живая проверка владельца» в комментарии, а не как тихая заглушка.

## Комментарии к задаче
### samariums · 2026-12-06
Ревью владельца (Muse, 2026-12-06, PR #18): REQUEST_CHANGES, задача возвращена в Todo. Блокеры: (1) Chase-Lev deque — буфер buf_ неатомарный, Steal/PushBottom/CountOwned дают data race/UB; слоты должны быть std::atomic<JobNode*> (relaxed). (2) ScopeExit после таймаута 10с отпускает живые задачи с ctx в память плагина — UAF при reload; нужен жёсткий отказ в unload до дренирования или quarantine. (3) ~Scope()/JoinAll — скрытый блок до 10с в деструкторе, противоречит соседнему dota::jobs::Scope. Плюс: зелёного CI у PR нет.

Ревью владельца (Muse, 2026-12-06, PR #15): REQUEST_CHANGES, задача возвращена в Todo. Блокеры: (1) AnySenderOp освобождает op-state через ExecFree(inner, 0, 0), inner_kind никогда не присваивается — битый учёт квоты/не тот пул. (2) StartDetached гарантированно течёт: Block::Destroy никто не вызывает, owner глушится (void)owner. (3) AnyBox::Forward::GetEnv() возвращает EmptyEnv вместо env источника — через AnySender теряются stop-token/deadline/owner. (4) SplitShared::result пишется вне spinlock. (5) +3307 строк и ноль тестов — нужны тесты. Плюс: зелёного CI нет.

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер (поручение Олега: успешное — в мерж, остальное — в Todo). PR f3ntan1l #18: mergeable_state=clean, head cc64d60, НО последнее ревью бота — CHANGES_REQUESTED, CI-чеков 0. Блокеры ревью Muse: Chase-Lev deque (неатомарный буфер, data race/UB), ScopeExit после 10с отпускает живые задачи → UAF при reload. В мерж не идёт, доработать.

Проверка 2026-12-06 вечер. PR f3ntan1l #15: clean, head f379f16, НО последнее ревью бота — CHANGES_REQUESTED, CI 0. Блокеры: AnySenderOp освобождает с size=0 / inner_kind не присваивается, StartDetached течёт, AnySender теряет Env (stop-token/deadline), тестов нет. В Todo на доработку.

## Находки прошлых раундов
### Раунд 1
### Часть 1/3 (SAM-57)
VERDICT: REQUEST_CHANGES
[major] host/src/schema_bridge_internal.hpp:2099 — CancelByOwner дренирует задачи owner бессрочно (DrainOwner(timeout=0)) и пишет диагностику in-flight (LogInflightLocked, строка 2120) только после успешного дренирования: зависший owner без scope навсегда блокирует reload/unload без таймаута и без именования scope и задач, что прямо противоречит §6.4 Р7 (дренирование с таймаутом + диагностика). ScopeExit карантинит, owner-путь — нет.

### Часть 2/3 (SAM-57)
VERDICT: REQUEST_CHANGES
[major] host/src/schema_bridge_internal.hpp:2099 — CancelByOwner дренирует с timeout_ns=0 (бесконечно), а LogInflightLocked вызывается только после успешного дренирования (host/src/schema_bridge_internal.hpp:2119-2120), поэтому зависший reload висит молча навсегда без диагностики; требование «дренирование с таймаутом + именование scope/задач при таймауте» (§6.4, п.6) не выполнено на пути `UnloadAll → CancelJobsByOwner → CancelByOwner` (host/src/schema_bridge_tick.cpp:1010).
[minor] sdk/include/dota/detail/bridge_def.hpp:186 — сырой Jobs_ParallelFor не принимает `min_batch`-подсказку из п.5 (hint живёт только в `fn::par` поверх батчингом), плагин на low-level не может её задать.
[minor] tests/fentanyl_sdk_tests.cpp:12135 — кривая 1/4/6/10 и overhead только печатаются в stdout теста; артефакта с кривой в diff нет, пункт приёмки «кривая в PR» по diff не проверяется.
[minor] host/src/schema_bridge_internal.hpp:2193 — Shutdown принудительно CreditDone всем live-батчам: вызывающий ParallelFor может вернуться и разрушить стековый RangeBatch, пока воркеры ещё исполняют разрезы на нём (UAF-окно teardown-пути).

### Часть 3/3 (SAM-57)
VERDICT: APPROVE

Всё три блокера прошлого ревью в дереве исправлены: [schema_bridge_internal.hpp](/home/muse/worktrees/SAM-57/host/src/schema_bridge_internal.hpp:581) slots `atomic<JobNode*>`, `CountOwned/CountScope` — атомарные load'ы, `ScopeExit` возвращает `false` с карантином (тест 8b), деструкторы `dota::jobs::Scope` и `fn::par::Scope` хост не трогают. Две ошибки компиляции автора (static_assert 104, in-place `JobScope`) тоже внесены. Критических и major-находок не нашёл, по существу пул соответствует задаче: Chase-Lev LIFO/FIFO, MPMC injector с тремя полосами, random victim + condvar без спина, `kCapJobs` глушит все 16 verb'ов. Остальное — minor и стиль:
[minor] tests/fentanyl_sdk_tests.cpp:12193 — assert `sdt < kRounds` (<1 нс/оп) зависит от скорости стенда, флакий в CI по построению
[minor] tests/fentanyl_sdk_tests.cpp:12050 — тест полос структурно хрупок (нить 40×50мс vs Critical); возможен flake на загруженной машине
[minor] host/src/dllmain.cpp:125 — `FentanylJobsSetWorkerCountForTest` (N=1) экспортирован в продовый бинарь рядом с продовым SetWorkerCount; тестовый крюк в релизе
[minor] host/src/schema_bridge_internal.hpp:2268 — `PoolInfo` как сайд-эффект стартует пул (`EnsureStartedLocked`), чтение состояния создаёт потоки
[minor] host/src/schema_bridge_internal.hpp:2367 — `ScopeExit` на неизвестный scope возвращает

### Часть 1/2 (SAM-58)
VERDICT: REQUEST_CHANGES
[major] sdk/include/fn/exec.hpp:182 — §1 задачи требует typed `sender<T,E>` (доменные `CastError`/`OrderError` на проводе); код фиксирует wire-error как только `ExecError`, доменные ошибки схлопываются в `Failed` через `ToExecError` — отклонение от задачи, нужен Owner decision или реализация.
[major] тесты/CI — локальная сборка и зелёный CI не подтверждены в diff (автор проверял только чтением; песочница сборки недоступна): по AGENTS.md «сборка + сьюты зелёны» остаются открытым гейтом.
[minor] критерии приёмки «аудит .obj на externals + замер инстанцирований exec в PR» в этом diff отсутствуют (PLAN откладывает пунктом в комментарий PR) — без них приёмка формально не закрыта.
[minor] sdk/include/fn/exec.hpp:25 — host-side affinity-check §5 и `Jobs_TickRemainingNs` §6/`Jobs_YieldNow` §3 отсутствуют (отложены на [2/8], deps допускает MockWorld; гэп задокументирован) — по приёмке тест бюджета есть только на фейк-шедулере, без хостового пути.
[minor] sdk/include/fn/exec.hpp:1704 — `WhenAll` ограничен 8 non-void arms (Tuple-ёмкость) при формулировке «variadic без потолка 4» — ок по высоте, но потолок есть; задокументирован, краш на compile-time.
[minor] sdk/include/fn/exec.hpp:4107 — `Split`/`WhenAny` отвергают void-цепочки (static_assert) — требование multicast для void не покрыто; workaround (Then-tag) документирован.
[minor] sdk/include/fn/exec.hpp:4775 — `AnySender::Connect` только `&&`: lvalue-сендер не коннектится (у остальных сендеров есть `const&`-перегрузка).

Проверка блокеров раунда 1 (все закрыты в diff): `AnySenderOp::FreeInner` с `inner_bytes/align/kind` (exec.hpp:4661) + `inner_kind` присваивается из `vt->connect` (exec.hpp:4691); `StartDetached` — refcount `Release` + `ExecFree` + `env.owner` (exec.hpp:4821); `AnyBox::Forward::GetEnv` — снапшот `env` из `out.get_env` (exec.hpp:4542); `SplitShared::result` пишется под spinlock с снапшотом до `Unlock` (exec.hpp:4192). `StartsOn(sched, sender)` добавлена (exec.hpp:3377), тесты на строках 3577/3590 `fentanyl_sdk_tests.cpp` компилируемо вызовут её. Suite 6/6b/6c существуют (строки 2909/3190/3415), сводка матрицы каждый адаптер × канал присутствует; `TaskScope/ActionPlanner` в diff не тронуты; слова-фасады нет, low-level эквиваленты указаны по адаптерам — поправка владельца соблюдена.

### Часть 2/2 (SAM-58)
VERDICT: APPROVE
[minor] sdk/include/fn/exec.hpp:47,72,101,133,181 — Draw-sender ban on order emission («не могут выдавать ордера по типу», п.5 задачи) не реализован типом: `kCanEmitOrders` — чисто информативная константа, зависящая от внешний PhaseGate (SAM-60); в этом PR ни один вызов её не потребляет (нужен потребитель/статический gate, либо явный перенос в задачу SAM-60).
[minor] sdk/include/fn/exec.hpp:1-5200 — Аудит `.obj` (whitelist externals) и замер инстанцирований exec в эталонном плагине отсутствуют; это гейт приёмки («измерен и в PR»), нужен как артефакт/комментарий PR.
[minor] Блокеры PR #15 в дереве исправлены и подтверждены чтением: AnySenderOp

Проверь по текущему diff, что эти находки закрыты. НЕ поднимай заново то, что уже исправлено. REQUEST_CHANGES — только за по-прежнему открытые или новые critical/major.

## План автора (PLAN.md)
# PLAN.md — SAM-57 [2/8] хост-пул (служебный, в коммит не попадет)

## Статус ветки
Продолжение прошлой попытки. Ревью владельца (PR #18, REQUEST_CHANGES):
блокеры (1) неатомарный buf_ в Chase-Lev deque, (2) ScopeExit отпускает
живые задачи после таймаута (UAF), (3) скрытый блок в ~Scope()/JoinAll.
Проверка кода: все три уже исправлены в дереве (atomic<JobNode*> слоты,
карантин ScopeExit=false, ~Scope не блокирует). CI-чеков 0 — дерево,
видимо, ни разу не собиралось.

## Найдено при инспекции (ошибки компиляции — вероятная причина отсутствия CI)
1. `sdk/include/dota/jobs_abi.hpp:66` — `static_assert(sizeof == 96)`,
   фактический размер JobsTaskDesc = 104 (8+8+8+8+4+1+1+2+64).
   Править assert на 104 (inline-буфер 64 по задаче, ужимать структуру нельзя).
2. `host/src/schema_bridge_internal.hpp:2348` — `scopes_[id] = scope;`
   копирует JobScope с std::atomic (deleted copy, C2280). Править на
   конструирование записи на месте (ссылка + store 0).

## Шаги
- [x] Инспекция: пул, deque, ScopeExit, слои jobs.hpp, тесты suite57, фильтры kCapJobs
- [x] Фикс static_assert 96 -> 104
- [x] Фикс ScopeEnter: in-place JobScope
- [x] Контрольный просмотр diff-регионов (сборка/тесты — только в GitHub Actions)

# PLAN.md — SAM-58 [3/8] fn::exec (служебный, в коммит не входит)

## Обследование (выполнено)
- `sdk/include/fn/exec.hpp` (~5200 строк): три канала, фабрики
  (just/just_error/just_stopped/read_env), адаптеры (Then/Bulk/ContinuesOn/
  UponError/UponStopped/LetValue/LetError/LetStopped/StartsOn/On/WhenAll-variadic/
  WhenAny/Split/StoppedAsError/StoppedAsOptional/Timeout/Retry/AsIdempotent),
  терминалы (SyncWait/SyncWaitTimeout/AsyncSlot/StartDetached/AnySender),
  StopToken (WithStop, DefaultStopSource), schedulers (GameTick/WorkerPool/
  Lane/Snapshot + PhaseScheduler в `dota/phase.hpp`), TickQuantum-бюджет,
  EventBuffer/KeyedEventBuffer. Low-level эквиваленты задокументированы
  у каждого адаптера (требование поправки владельца о разложимости).
- 4 блокера ревью PR #15 в дереве уже исправлены: AnySenderOp хранит
  inner_bytes/align/kind; StartDetached — refcount-освобождение Block;
  Forward::GetEnv возвращает env источника; SplitShared пишет result под lock.
- Тесты есть: Suite 6/6b/6c в `tests/fentanyl_sdk_tests.cpp`, вызваны из main
  (строки ~12184-12186). Ноль TODO/FIXME в exec.hpp, слова «facade» нет.
- `dota::TaskScope/ActionPlanner` не трогаю (запретная зона [4/8]).

## Найденный дефект (блокер сборки CI)
- Тесты Suite 6c вызывают `StartsOn(sched, sender)` (2 места: строки 3577,
  3590) — порядок P2300 и соседнего `On(sched, sender)`. В заголовке была
  только форма `StartsOn(sender, sched)` + closure. Без второй перегрузки
  это жёсткая ошибка компиляции (constraint IsSender не выполнен для
  шедулера) — вероятная причина «зелёного CI нет».

## Правка
- [x] Добавить в `sdk/include/fn/exec.hpp` перегрузку
  `StartsOn(Sched sched, Sender&& s)` (зеркало существующей, тот же
  `StartsOnSender`; неоднозначности нет — перегрузки различаются
  позицией IsSender-аргумента).

## Проверено чтением кода (сборка/тесты — только в CI, машина слабая)
- Все имена/арности, используемые Suite 6/6b/6c, сверены с объявлениями.
- `kNeedsMainTick`: SyncOffMain/SyncWait вызываются только для цепочек
  без main-tick; GameTick-цепочки идут через AsyncSlot + host.Tick.
- SplitSender копируемый; quota-баланс (`Crt_GetQuotaUsedBytes() == 0`)
  asserted в конце каждого сьюта.

## Осталось (не моё: поллер/CI/владелец)
- Открыть PR (поллер), дождаться зелёного GitHub Actions.
- Аудит .obj на externals + замер инстанцирований exec в эталонном
  плагине — пунктом в комментарий PR.
- Живая проверка владельца (MockWorld-гейты есть, live недоступна).


## Состав PR (git diff --stat против `dev`)
```
# SAM-57 [2/8] — хост-пул
 docs/SDK-DESIGN-RU.md                   |    3 +-
 host/include/host_core.hpp              |   23 +-
 host/src/coff_loader.cpp                |   55 +-
 host/src/dllmain.cpp                    |   16 +
 host/src/schema_bridge.cpp              |    3 +
 host/src/schema_bridge_abi_services.cpp |   65 +-
 host/src/schema_bridge_internal.hpp     | 1660 +++++++++++++++++++++++++++----
 host/src/schema_bridge_tick.cpp         |    9 +-
 sdk/include/dota/detail/abi_autogen.hpp |    5 +-
 sdk/include/dota/detail/bridge_def.hpp  |   27 +-
 sdk/include/dota/jobs.hpp               |  265 +++++
 sdk/include/dota/jobs_abi.hpp           |   68 ++
 sdk/include/dota/snapshot.hpp           |   16 +-
 sdk/include/fn/parallel.hpp             |   33 +-
 sdk/include/fn/task.hpp                 |   39 +-
 tests/fentanyl_sdk_tests.cpp            |  532 ++++++++++
 16 files changed, 2570 insertions(+), 249 deletions(-)
# SAM-58 [3/8] — fn::exec
 sdk/include/dota/phase.hpp   |    5 +
 sdk/include/fn/exec.hpp      | 4350 +++++++++++++++++++++++++++++++++++++++++-
 tests/fentanyl_sdk_tests.cpp |  557 ++++++
 3 files changed, 4835 insertions(+), 77 deletions(-)

```

## Что сделать
Составь список файлов, которые тебе реально нужны для вердикта по этой задаче. Формат — только строки вида:
`NEED: <путь>` — файл целиком, или `NEED: <папка/>` — все файлы папки.
- Проси всё, где есть исполняемая логика, конфиги, workflows, миграции, и всё, что задача прямо называет.
- Смело пропускай: сгенерированный код, пачки данных и ассетов, чистые переименования, вендорщину (third_party), если задача её не трогает, тесты-фикстуры без логики.
- Сомневаешься — проси: цена лишнего файла ниже цены пропущенного бага.
- Если по составу и задаче вердикт очевиден без чтения кода — можно сразу вердикт в обычном формате ревью: первая строка `VERDICT: APPROVE` или `VERDICT: REQUEST_CHANGES`, дальше находки.
Без прозы: только строки NEED и/или вердикт-блок.
