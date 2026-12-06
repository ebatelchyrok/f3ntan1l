# Ты — независимый ревьюер. Раунд 2. Стадия разведки: код НЕ править, вердикт по существу — позже.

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

`fn::exec` — единая модель асинхронности уровня C++26 `std::execution` (P2300), реализуемая в COFF-контракте (без исключений/RTTI/TLS). Дизайн — главы 6.2 и 6.6 (+ 6.7-М1/М5) целевого документа ([SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn)). Расширяет [SAM-37](https://linear.app/samariums/issue/SAM-37/sdk-senders-polnaya-model-fnexec-i-sliyanie-tryoh-mirov-konkurentnosti).

## Работа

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
Ревью владельца (Muse, 2026-12-06, PR #15): REQUEST_CHANGES, задача возвращена в Todo. Блокеры: (1) AnySenderOp освобождает op-state через ExecFree(inner, 0, 0), inner_kind никогда не присваивается — битый учёт квоты/не тот пул. (2) StartDetached гарантированно течёт: Block::Destroy никто не вызывает, owner глушится (void)owner. (3) AnyBox::Forward::GetEnv() возвращает EmptyEnv вместо env источника — через AnySender теряются stop-token/deadline/owner. (4) SplitShared::result пишется вне spinlock. (5) +3307 строк и ноль тестов — нужны тесты. Плюс: зелёного CI нет.

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер. PR f3ntan1l #15: clean, head f379f16, НО последнее ревью бота — CHANGES_REQUESTED, CI 0. Блокеры: AnySenderOp освобождает с size=0 / inner_kind не присваивается, StartDetached течёт, AnySender теряет Env (stop-token/deadline), тестов нет. В Todo на доработку.

## Находки прошлых раундов
### Раунд 1
### Часть 1/2
VERDICT: REQUEST_CHANGES
[major] sdk/include/fn/exec.hpp:182 — §1 задачи требует typed `sender<T,E>` (доменные `CastError`/`OrderError` на проводе); код фиксирует wire-error как только `ExecError`, доменные ошибки схлопываются в `Failed` через `ToExecError` — отклонение от задачи, нужен Owner decision или реализация.
[major] тесты/CI — локальная сборка и зелёный CI не подтверждены в diff (автор проверял только чтением; песочница сборки недоступна): по AGENTS.md «сборка + сьюты зелёны» остаются открытым гейтом.
[minor] критерии приёмки «аудит .obj на externals + замер инстанцирований exec в PR» в этом diff отсутствуют (PLAN откладывает пунктом в комментарий PR) — без них приёмка формально не закрыта.
[minor] sdk/include/fn/exec.hpp:25 — host-side affinity-check §5 и `Jobs_TickRemainingNs` §6/`Jobs_YieldNow` §3 отсутствуют (отложены на [2/8], deps допускает MockWorld; гэп задокументирован) — по приёмке тест бюджета есть только на фейк-шедулере, без хостового пути.
[minor] sdk/include/fn/exec.hpp:1704 — `WhenAll` ограничен 8 non-void arms (Tuple-ёмкость) при формулировке «variadic без потолка 4» — ок по высоте, но потолок есть; задокументирован, краш на compile-time.
[minor] sdk/include/fn/exec.hpp:4107 — `Split`/`WhenAny` отвергают void-цепочки (static_assert) — требование multicast для void не покрыто; workaround (Then-tag) документирован.
[minor] sdk/include/fn/exec.hpp:4775 — `AnySender::Connect` только `&&`: lvalue-сендер не коннектится (у остальных сендеров есть `const&`-перегрузка).

Проверка блокеров раунда 1 (все закрыты в diff): `AnySenderOp::FreeInner` с `inner_bytes/align/kind` (exec.hpp:4661) + `inner_kind` присваивается из `vt->connect` (exec.hpp:4691); `StartDetached` — refcount `Release` + `ExecFree` + `env.owner` (exec.hpp:4821); `AnyBox::Forward::GetEnv` — снапшот `env` из `out.get_env` (exec.hpp:4542); `SplitShared::result` пишется под spinlock с снапшотом до `Unlock` (exec.hpp:4192). `StartsOn(sched, sender)` добавлена (exec.hpp:3377), тесты на строках 3577/3590 `fentanyl_sdk_tests.cpp` компилируемо вызовут её. Suite 6/6b/6c существуют (строки 2909/3190/3415), сводка матрицы каждый адаптер × канал присутствует; `TaskScope/ActionPlanner` в diff не тронуты; слова-фасады нет, low-level эквиваленты указаны по адаптерам — поправка владельца соблюдена.

### Часть 2/2
VERDICT: APPROVE
[minor] sdk/include/fn/exec.hpp:47,72,101,133,181 — Draw-sender ban on order emission («не могут выдавать ордера по типу», п.5 задачи) не реализован типом: `kCanEmitOrders` — чисто информативная константа, зависящая от внешний PhaseGate (SAM-60); в этом PR ни один вызов её не потребляет (нужен потребитель/статический gate, либо явный перенос в задачу SAM-60).
[minor] sdk/include/fn/exec.hpp:1-5200 — Аудит `.obj` (whitelist externals) и замер инстанцирований exec в эталонном плагине отсутствуют; это гейт приёмки («измерен и в PR»), нужен как артефакт/комментарий PR.
[minor] Блокеры PR #15 в дереве исправлены и подтверждены чтением: AnySenderOp

Проверь по текущему diff, что эти находки закрыты. НЕ поднимай заново то, что уже исправлено. REQUEST_CHANGES — только за по-прежнему открытые или новые critical/major.

## План автора (PLAN.md)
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