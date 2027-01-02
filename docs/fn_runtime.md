# fn:: runtime v2 — состав, тиры, заимствования, исключения

Источник: `SDK-DESIGN-RU.md` гл. 5 (критерий включения §5.2, тиры §5.3).
Статус SAM-61: монолит-контент разобран (SAM-39), зонтичные включения из
гранулярных заголовков убраны, `fn/ext.hpp`, `fn/core_stl.hpp` и
`nx/core_stl.hpp` удалены полностью (файлы стёрты, воскрешение банит
`just fn-budget-check`), остались `fn/time.hpp` +
`fn/math.hpp`. Зонтиков больше нет: все `dota/`-потребители включают
гранулярные заголовки напрямую, `dota/omni.hpp` перечисляет полную
гранулярную поверхность (проверяет `just fn-budget-check`).

## 1. Состав по тирам

Правило: заголовок включает только свой тир или ниже; `fn/crt.hpp` +
`fn/mem.hpp` — фундамент, разрешены всем. Проверка: `just fn-budget-check`.
Граница с `dota/`: T2 (`exec`/`parallel`/`task`/`speculate`) вправе включать
только `dota/detail/abi_autogen.hpp` (Jobs ABI) и `dota/units.hpp` (`Duration`
таймаутов; собственный `<cmath>` `units.hpp` убран — остался только через
`dota/types.hpp` с Vec-математикой хоста). Сам `fn::`-код `<cmath>` не
вызывает никогда: скалярная математика — только через `fn/math.hpp`
(гейт банит прямые `<cmath>`/`<cstdio>`/`<algorithm>` в `fn/`, `.obj`-аудит
ловит externals); полный вывод `Duration` в лёгкий `dota/detail`-тип —
follow-up, требующий прогона сборки.

### T0 core — всегда; не аллоцирует вообще

| Заголовок | Понятие | Аллокации |
|---|---|---|
| `fn/crt.hpp` | `CrtApi` (Quota/Scratch/Time/Format/Math/Panic/Log), `FN_ASSERT`, `fn::Crash`, `fn::Log`/`LogLevel` (уровни 0..3 как `Log_Write`; форматирование — в `StrBuf`, шип — в хост; без таблицы — silent no-op), `InitCrt` (таблица — atomic: ребинд из тестов при живых воркерах без гонки) | нет |
| `fn/mem.hpp` | `QuotaPolicy`, `ScratchPolicy`, coro-frame alloc | точка входа политик |
| `fn/option.hpp` | `Option<T>` + `Map/Filter/AndThen/OrElse/Tap`, `Tuple` (для exec), `Ok/Err`, `co_await` | нет |
| `fn/result.hpp` | `Result<T,E>` + `Map/MapErr/AndThen/OrElse/Tap/TapErr`, `co_await` | нет |
| `fn/span.hpp` | `ArrayView<T>` (ptr+size, trivially copyable) | нет |
| `fn/fn.hpp` | `Fn<R(Args...)>` (SBO-делегат 32 байта) + тонкий реэкспорт T0 | нет |
| `fn/defer.hpp` | `Defer` (scope guard, CTAD) | нет |
| `fn/enum_flags.hpp` | `EnumFlags<E>` | нет |
| `fn/hash.hpp` | FNV-1a 32/64, `HashValue`, `HexEncode/HexDecode` | нет |
| `fn/bits.hpp` | `PopCount/CLZ/CTZ/Rotl/Rotr` | нет |
| `fn/stop_token.hpp` | `StopSource`/`StopToken` (POD-указатель) | нет |
| `fn/time.hpp` | `Deadline` (wall-clock), `NowSeconds()`/`HasClock()` (часы требуют `InitCrt`+`NanoTime`, иначе `FN_ASSERT`; `Remaining` знаковый, без клампа) | нет |

### T1 containers+algo — по надобности; аллокации только через политики типов

| Заголовок | Понятие | Политика |
|---|---|---|
| `fn/vec.hpp` | `Vec<T,N,Policy>`, `SmallVec` (=Quota), `TempVec` (=Scratch) | в типе |
| `fn/flat_map.hpp` | `FlatMap<K,V,Policy>` (open addressing) | в типе |
| `fn/fixed.hpp` | `FixedSet/Map/Stack/Queue<N>` (без роста, fail — `false`/`nullptr`) | нет |
| `fn/ring_buffer.hpp` | `RingBuffer<T,Cap>` | нет |
| `fn/bitset.hpp` | `FixedBitset<N>` | нет |
| `fn/strbuf.hpp` | `FormatFloat`, `StrBuf<N>`, `Str`, `Format` над `CrtApi::FormatStr` | Quota/нет |
| `fn/str.hpp` | Trim/Split/Join/Parse*/case (views, без аллокаций) | нет |
| `fn/algo.hpp` | sort/find/transform/heap/partition/`Clamp/Lerp` над span (stable) | нет |
| `fn/rand.hpp` | `Pcg32`, `Range/Shuffle/NextFloat` | нет |
| `fn/scratch.hpp` | `ScratchAllocSpan`, `ScratchVec` (арена тика, LIFO) | арена хоста |
| `fn/scratch_kv.hpp` | `KvNode` (парсинг KV без аллокаций) | нет |
| `fn/sleeper.hpp` | `Sleeper`/`Interval` (game-time) | нет |
| `fn/slot_map.hpp` | `Handle<Tag>`, `SlotMap<T,N>` (поколенческие ручки, §11) | нет |
| `fn/small_string.hpp` | `SmallString<N>` (строка на стеке, §11) | нет |
| `fn/format.hpp` | `Formattable`, `FormatTo`/`Format` (проверка типов, §11) | нет |
| `fn/lru_cache.hpp` | `LruCache<K,V,N>` (вытеснение LRU, §11) | нет |
| `fn/variant.hpp` | `Variant` + `Overload` (см. отклонения †; вне T1-суммы гейта до переноса в exec) | нет |

### T2 exec+math — асинхронность/математика; не аллоцирует на операцию

| Заголовок | Понятие |
|---|---|
| `fn/exec.hpp` | сендеры P2300-подмножества, `SyncWait`, планировщики GameTick/WorkerPool |
| `fn/parallel.hpp` | `par::` bulk/for/map-reduce/`BestBy`/`par_find`/`par_minmax` поверх Jobs ABI |
| `fn/task.hpp` | `JoinHandle`, `Scope`, `spawn` (structured concurrency) |
| `fn/speculate.hpp` | `speculate(policy, variants...)` — детерминированный выбор первого (SAM-60) |
| `fn/math.hpp` | CRT-free `Sqrt/Sin/Cos/Atan2/Hypot` (constexpr-полиномы, без CrtApi-вербов и без `<cmath>` в COFF; `InitCrt` не нужен) + `WrapPi/AngleLerp`; `Clamp/Lerp/Min/Max` — то же определение из `fn/algo.hpp` (реэкспорт через include, без дублирования); точность задокументирована в шапке, эталон — Suite 86 |
| `fn/reflect.hpp` | Отражение полей агрегатов без макросов (SAM-113): `Reflectable`, `FieldCount`, `FieldName`, `Tie`, `ForEachField` (см. §8) | нет |

## 2. Отклонения (в рантайме, против буквы §5.3 — осознанно)

- `variant.hpp` публичен, хотя §5.3 оставляет Variant только внутри exec:
  потребители — тесты и тестовый плагин (`TargetAdvice`); перенос внутрь exec
  до появления потребителя в сендерах сломает их вслепую. Перенос — когда exec
  реально потребует Variant.
- `str.hpp` не ужа́т: `Split/Join` живут здесь, хотя §5.2 выводит их в
  хост/`detail`. Причина: переносу нужен несуществующий test→host include-край.
  `JsonWriter` из публичного `str.hpp` уже вынесен — он в
  `fn/detail/json_writer.hpp` (detail/, вне публичного API: не в `dota/omni.hpp`
  и не в `fn_reference.md`; его включают только внутренние сериализаторы
  `json/kv/bt/chart/bench/estimate` и тесты).
- `fn/core_stl.hpp` и `nx/core_stl.hpp` — удалены полностью (файлы стёрты,
  как `fn/ext.hpp`); compat-зонтика больше нет. Все `dota/`-потребители
  (`snapshot.hpp`, `phase.hpp`, `entities.hpp`, `async.hpp`, `combat.hpp`,
  `human.hpp`, `par_query.hpp`, `arena_soa.hpp`, `entity_map.hpp`,
  `tactical_intelligence.hpp`, `awareness.hpp`, `low.hpp`,
  `generated/game_event_payloads.gen.hpp`) включают гранулярные заголовки
  напрямую; плюс `events.hpp` + `fn/fn.hpp`, `vscript_global.hpp` /
  `menu_and_callbacks.hpp` / `engine_io.hpp` + `fn/strbuf.hpp`.
  `dota/omni.hpp` перечисляет полную гранулярную поверхность.
  `umbrella_parity.hpp` в списке нет: это include-only шим поверх домов
  `dota/*` (ноль `fn/`-инклюдов), а не потребитель гранулярных заголовков;
  зонтики `fn/core_stl.hpp` / `nx/core_stl.hpp` / `fn/ext.hpp` запрещены
  гейтом `just fn-budget-check`, инклюды самого шима `umbrella_parity.hpp` —
  refgate G12 (`just refgate-check`).
- † `fn/variant.hpp` вне тирового учёта гейта до переноса в exec: единственный
  tiered-включатель — `fn/exec.hpp` (WhenAny-`Variant`, самодостаточность
  гранулярного заголовка — порядок в `dota/omni.hpp` больше не важен);
  остальные включают его напрямую (`dota/omni.hpp:88`), поэтому
  транзитивное tier-замыкание гейта явно исключает untiered-ребро `variant`,
  а T0/T1-суммы его не считают; попадание в T1-сумму потребовало бы
  перезакрепления пина вслепую — отложено до переноса. `$all`-сумма гейта
  при этом намеренно покрывает все `fn/*.hpp`, включая untiered
  `variant.hpp` и `temporal.hpp` (антирост-пин общего размера,
  не тировый бюджет).
- ‡ `fn/temporal.hpp` вне тирового учёта гейта: пришёл из SAM-75 (часть B),
  включает `dota/units.hpp` (ребро уровня T2) и собирается только через
  `dota/omni.hpp`, ни один tiered-заголовок его не тянет. Тирование —
  вместе с переносом `variant` (follow-up §6).

## 3. Осознанные исключения (не входят — по критерию §5.2)

| Кандидат | Почему не входит |
|---|---|
| Адаптеры span (`enumerate/zip/chain/windows/chunks`) | Ни один сценарий эталонов/гл. 6–8 не требует ленивых view: цикл по span + `par::` покрывают; удобство без сценария — не критерий |
| Ease-кривые/интерполяции | Сценария нет (humanizer — в L3/сахар SMT-других задач); `Clamp/Lerp` в `algo.hpp` покрывают гейны/бленды |
| Распределения сверх `Range/Shuffle/NextFloat` (Bernoulli/normal/exp) | Компонуются в одну строку на месте; сценария под именованный примитив нет |
| Отдельный лог-транспорт сверх `CrtApi::Log` | `fn::Log` уже шипит в `Log_Write` через `BoundLogEmit`; второй транспорт — дублирование без сценария |
| Профилировочные счётчики тика | Та же причина: считать некуда отдавать без транспорта хоста |
| Широкое форматирование/парсинг (`printf/scanf/iostream`-уровень) | Вне whitelist CRT; покрыто `StrBuf::Format` + `FormatFloat` |
| `<cmath>/<cstdio>/<algorithm>` в COFF напрямую | Ловится аудитом `.obj` (externals вне whitelist); замены: `fn/math.hpp`, `StrBuf`, `fn/algo.hpp` |
| Исключения/RTTI/TLS/global-конструкторы | Запрещены COFF-контрактом как класс |

## 4. Заимствования — честно

| Механизм | Откуда | Наша форма в COFF-ограничениях | Почему так |
|---|---|---|---|
| `Option/Result` + комбинаторы | Rust | Значения (без `std::optional`), `noexcept`, `co_await` вместо `?` | `?` нет без исключений; await — нулевой оверхед в корутинах задач |
| `Fn` SBO-делегат | `std::function` | 32-байтный inline-буфер, без кучи/RTTI | Куча запрещена квотой тика, RTTI — контрактом |
| `FlatMap` | robin_hood/F14 | Упрощённый open addressing + tombstones, политика в типе | Полный SwissTable не влезает в бюджет тира |
| `Pcg32` | семейство PCG (O'Neill) | Только генератор + равномерные индексы/шаффл | Минимум под детерминированные роллы; без `<random>` (тянет CRT) |
| Сендеры/адаптеры | P2300/`std::execution` | Подмножество без исключений/RTTI/TLS, `ExecError` вместо `exception_ptr` | Полный P2300 требует типовой инфраструктуры с аллокациями |
| `StopToken` | P2300 `stop_token` | POD-указатель на `atomic<bool>` владельца | Токен копируется в джобы; владение — только у источника плагина |
| Отражение полей агрегатов | Boost.PFR | Чистый C++20 без макросов: проба агрегатной инициализации + structured bindings + разбор `__FUNCSIG__` (см. §8) | MSVC-first, тир T1, лимит 64 поля; потребители — Ф6 (Config, hot reload, инспекторы) |
| `Defer` | Go `defer` | RAII-класс + CTAD, без макроса | Макросы пользователю запрещены (гигиена поверхности) |
| `Sleeper`/`Deadline` | game-loop cooldowns / deadline-aware scheduling (§6.1, §6.6) | Game-time гейт + wall-дедлайн над `CrtApi` | Два часовых домена игры нельзя смешивать молча |
| `ScratchVec`/арена | bump/frame-арены | LIFO + watermark хоста, graceful `Result` | Квота тика, свип при unload — owner-модель хоста |
| `StableSort`/хип | libc++-алгоритмы | In-place, stable, `noexcept`-условный | Аллокациям в T1 здесь не место |

Заимствование ради моды без сценария — не включается (см. §3).

## 9. Jobs: причина отказа spawn/lane_submit (SAM-121)

Отказ `Jobs_Spawn`/`Jobs_LaneSubmit` (`kInvalidJob`) объясняется вербом
`Jobs_LastRejectReason() -> uint8_t` (`dota::RejectReason`: `None`/`Busy`/
`Expired`/`NoPool`/`BadDesc`, числовой контракт — `host::SchedReject`).
Значение — на поток вызывающего; новый верб добавлен append-only через
`DOTA_SDK_API_TABLE(X)` с инкрементом `kCurrentApiVersion`, reserved-поля
`JobsPoolInfo` не переиспользованы. Слои (§5): low-level — сырое чтение
`CoreApiTable->Jobs_LastRejectReason` с проверкой на `nullptr` (без верба —
`None`); core — `dota::jobs::ll::last_reject_reason()` и
`dota::jobs::last_reject_reason()` (прямая развёртка в ll, ноль состояния).

## 5. Слои: low-level ↔ core ↔ high-level (поправка владельца 2026-12-06)

- **Low-level (первоклассный):** прямые вызовы `CrtApi` (`InitCrt` + таблица через `fn::CrtApiTable()`),
  ручные `QuotaAlloc`-буферы, сырые verb'ы. Ничего не спрятано: любой метод core
  разворачивается в видимую low-level последовательность.
- **Core (нормальная разработка):** заголовки §1 — тонкие прозрачные типы,
  ноль скрытых аллокаций/состояния.
- **High-level (строго opt-in):** `exec`/`parallel`/`task`/`speculate`,
  query-цепочки `dota::`. Каждая операция имеет low-level эквивалент (примеры
  ниже) — сахар никогда не единственный путь.

Тройной пример — гейт кулдауна + нормализация направления (один смысл,
три записи; так пишется эталонный скрипт в любом из слоёв):

```c++
// (a) целиком low-level: сырые часы + таблица CRT, ручная арифметика.
const fn::CrtApi* crt = fn::CrtApiTable();
float now = crt->GameTime();
if (now >= next_at_) {
  next_at_ = now + 0.5f;
  float len = crt->Sqrt(dx * dx + dy * dy);
  if (len >= 1.0f) { dx /= len; dy /= len; }
}
// (б) целиком core: те же операции именованными типами.
if (gate_.TryAcquire(0.5f)) {
  float len = fn::Sqrt(dx * dx + dy * dy);
  if (len >= 1.0f) { dx /= len; dy /= len; }
}
// (в) смесь: доменный запрос + core-гейт в одной строке логики
// (имена — из эталона sam68_stacker: Camps, Sleeper-гейт, MoveTo).
if (auto camp = Camps::NearestUnclear(me.GetAbsOrigin());
    camp && gate_.TryAcquire(StackerTuning::kOrderGap))
  me.MoveTo(camp->Center(), Enum::OrderPriority::StandardCast);
```

## 6. Бюджеты и гейты

Статус (цель / факт / храповик): цель — дизайн-цели §5.3 (T0 ≤ 25 КБ, T0+T1 ≤ 70 КБ, весь `fn::` ≤ 120 КБ), НЕ ВЫПОЛНЕНЫ; факт на merged-дереве — T0 = 71326 Б ≈ 70 КБ (lean-путь: `*_core` без монадики/co_await), T1 = 176839 Б ≈ 173 КБ, весь `fn/` = 668928 Б ≈ 653 КБ (замер репликой подсчёта `just fn-budget-check`: суммы размеров файлов). Пины — (72024 / 179056 / 672504; T1 и `all` подняты в волне 0 на +2217 / +3576 Б (ещё Enumerate/InvLerp/Remap/Overloaded) ради P0-11/12/14/16: `fn/error_traits.hpp`, `GrowAndEmplace`, ErrorTraits у enum-ошибок; требует санкции владельца в PR), раньше (72024 / 177018 / 669094) НЕ подняты (рост без санкции владельца запрещён, комментарий владельца 2026-12-13): факт ниже пинов (запас T1 — 179 Б, `all` — 166 Б), гейт зелёный. Разбор факта: на HEAD до SAM-122 пины уже отставали (T0 +3261, T1 +292, `all` +3553 — дрейф предыдущих слияний без перепина); дельта SAM-122 — +34096 Б к `all` (`sync.hpp`: Mutex/AtomicCell/Once, `sync_send.hpp`: Channel/Event/CountdownLatch; T0/T1-сумм не касается — файлы untiered, см. §10); дельта SAM-128 — +4120 Б к T1 и +166 Б к `all` (новые заголовки `slot_map` 4558 + `small_string` 2909 + `format` 1161 + `lru_cache` 8145 = 16773 Б, компенсированы ужатием комментариев в 17 заголовках `fn/` ≈ −17,6 КБ; затем точечно возвращены ключевые контрактные комментарии `algo`/`strbuf`/`frame_arena` ≈ +0,9 КБ — всё в пределах неснятых пинов, перепин не делался). Факт измерен на merged-дереве:
удаление зонтиков и атомарный `LoadCrt` (SAM-61) плюс `CrtApi`
Log/Crash-вербы и `PanicReport`-шов (SAM-85), CRT-free `math.hpp` и
`persist.hpp` (SAM-86) плюс `reflect.hpp` (SAM-113, в T1), слияние SAM-119 (наблюдаемость, +25067 Б к `all`, перепин по факту), SAM-128 (F1-контейнеры `slot_map`/`small_string`/`format`/`lru_cache`: +4120 Б к T1 / +166 Б к `all`, уложено в неснятые пины ужатием комментариев, перепин не делался — см. Статус выше); распил SAM-103: тонкий `exec.hpp` + `exec_core`/`exec_sched`/`exec_algo`, монадика и co_await `Option`/`Result` вынесены в `*_ops.hpp` (авто-включение из полных заголовков), T0 считает только `*_core` (решение владельца SAM-103).
Пины приняты осознанно как антирост-мера — запрет дальнейшего роста,
а не согласие с превышением дизайн-целей; сами цели не меняются
(зафиксировано по итогам ревью владельца 2026-12-06/10 — REQUEST_CHANGES,
PR #13). Миграция `dota/`-потребителей с зонтика выполнена в этом раунде
(зонтики удалены полностью, см. §2); для самих целей нужны вывод
`str`-утилит и `Variant`/`temporal` (§2) плюс решение по `exec` (~204 КБ
в `all`) — то есть не в одну задачу (follow-up: вывод `str`/`Variant`/
`temporal`, судьба `exec` в `fn/`). Зелёный `just fn-budget-check`
фиксирует отсутствие роста от измеренного факта и граф включений по тирам
(включая транзитивное замыкание и `variant`-исключение, см. §2),
а не соответствие дизайн-целям; до follow-up гейт держит точные
антирост-пины; `verify` плюс аудит `.obj` ловят externals вне whitelist.
Вторая метрика — `just fn-budget-preprocess`: байты после препроцессора (`clang -E` / `cl /P`, без комментариев) одной TU, подключающей только lean-T0; цель T0 ≤ 25 КБ — [owner-check], не блокер (рецепт обязателен, цифра — нет).

## 7. Дизайн-заметки fn:: (перенесено из заголовков, SAM-103 п.4)

Однострочники в заголовках ссылаются сюда. Код — в `sdk/include/fn/`.

### 7.1. Scope / task (бывшая шапка `fn/task.hpp`)

Structured concurrency поверх существующего Jobs_* ABI: этот Scope и есть
§3 async_scope, записанный примитивами этого дерева.

- async_scope + Jobs_ScopeEnter/Exit: таких глаголов нет в ABI (см.
  fn::par::Scope ниже), поэтому вход в scope — это владение AsyncSlot:
  Entry/Block владеет одним AsyncSlot<T> на спавн-сендер (тело scope),
  а owner-токен плагина, захваченный exec-планировщиками, — это owner-связка
  вместо enter/exit-вызова.
- start_detached(just_from(fn) | continues_on(WorkerPool())): этот пайплайн
  и есть fn::spawn ниже (Just() | ContinuesOn(WorkerPool()) | Then(fn)) с
  AsyncSlot::Start как detached-стартом; Scope::Spawn — тот же detached-старт
  для caller-сендеров, закрытый scope-StopSource (Spawn после stop возвращает
  false, ничего не стартует).
- sync_wait(when_all(...)): JoinAll()/PollReady() — этот барьер поверх живых
  слотов (WhenAll/SyncWaitTimeout покрывают фиксированную арность и
  одиночные сендеры; барьер scope обобщает это на N входов).

Отмена зеркалит async_scope: один общий StopSource, чьи Token() опрашивают
джобы в safe-точках; CancelAll() запрашивает stop и отменяет каждый in-flight
слот, зеркаля stop при выходе из scope.

JoinHandle<T> владеет одним AsyncSlot<T>: спавн любым сендером, затем join()
(ограниченное блокирование) или try_join() (неблокирующий). Scope владеет до
16 type-erased хэндлов: барьеры спавна через JoinAll(), отмена всего через
CancelAll(), деструктор отпускает без блокировки.

Правила, унаследованные от ABI-слоя:

- Join()/JoinAll() нельзя на главном потоке (спин; игровой поток должен
  качать Tick). Нарушения ловятся FN_ASSERT.
- GameTick-сендеры разрешены (дренируются host.Tick), но Join() по ним — только
  вне главного потока при качающем Tick-насосе.
- Cancel() — run-to-completion для уже бегущих джоб: тело добегает, результат
  отбрасывается. Уничтожение Scope с бегущими джобами безопасно (подсчёт ссылок
  AsyncSlot) и никогда не блокируется.
- Без нового ABI, без TLS, без std::thread/mutex в этих заголовках: аллокация —
  через fn::exec-квоты, ожидание — через _mm_pause.

### 7.2. Темпоральные примитивы (бывшая шапка `fn/temporal.hpp`)

`fn/temporal.hpp` — темпоральные примитивы состояния (SAM-75, часть B).
Убирают ручные флаги/таймеры и дребезг порогов из скриптов. Все объекты —
маленькие POD, тривиально копируемые, HotState-совместимые: состояние — только
явным объектом-членом скрипта, никаких static внутри хелперов, никаких
колбэков — только опрос (Update) из тика скрипта.

Часы — те же, что у fn::Sleeper (игровое время хоста через
fn::detail::LoadCrt()->GameTime; 0 при несвязанном CRT). script::Every и
fn::Sleeper не дублируются и не ломаются: это уровень-состояние поверх тех же
часов, не ещё один таймер.

Low-level эквивалент Edge::Rising:

```c++
// bool prev_ — член скрипта; now — GameRules::GetGameTime()
bool Rising(bool v) noexcept {
  const bool edge = v && !prev_;  // первый вызов при v=true: prev_=false
  prev_ = v;                      // => edge=true; семантику первого вызова
  return edge;                    // см. ниже: фронта от начального true НЕТ,
}                                 // объект стартует снятым (armed=false).
```

Вне скоупа (зафиксировано для PR): Debounce и Changed<T> — в тот же заголовок
без раздувания не легли; фронт bool покрывает Edge, удержание — Latch.

### 7.3. Провод wire-ошибок §1 (бывшая дока `fn/exec_core.hpp`)

Error channel (§1: sender<T, E>): каждый exec-сендер объявляет проводную
ошибку как `error_type` (см. IsTypedSender).

- Доменные ошибки — первоклассные на проводе: JustError(E) строит нативный
  sender<void, E>; AnySender<T, E>, AsyncSlot<T, E> и SyncWait* сохраняют E
  из конца в конец (CastError::BadCast приезжает как BadCast, а не Failed).
  Доменные enum удовлетворяют IsWireError (префикс None/Cancelled/Failed
  питает stopped-канал и маппинг контрольных кодов ниже).
- Адаптеры пробрасывают провод E: одно-детные адаптеры (Then/ContinuesOn/
  UponStopped/LetValue/LetStopped/StartsOn/With*/StoppedAs*/Bulk/Timeout/
  Retry/Split/...) объявляют `error_type` от детного провода
  (WireErrorOrExec<Child>), и их ресиверы берут то E — доменный E-сендер идёт
  без изменений; локально произведённые контрольные коды
  (DeadlineExceeded/WrongThread/Cancelled) мапятся на E через ToWireError.
  UponError потребляет детную ошибку через f и говорит детным проводом E
  для своего остаточного канала. Авторские Result<U, E2> внутри Then/Upon*
  мапятся через MapAuthorError (точно, когда E2 — проводное E, деградированно
  до проводного Failed иначе — задокументированная lossy-граница).
- Много-рукие адаптеры требуют один общий провод E: руки WhenAll/WhenAny и
  разворачивающий сендер let_value/let_stopped должны делить детный провод E
  (static_assert на каждом сендере); let_error потребляет детную ошибку через
  f, поэтому его выходной провод — E сендера восстановления. Несовпадение —
  ошибка компиляции по построению (scoped enum не конвертируются), а не тихая
  схлопка.
- ToExecError живёт только внутри MapAuthorError (разворачивание Then/Upon*
  авторских Result<U, E>); он больше не на фабричном/стирающем/терминальном
  пути. ToWireError мапит контрольные коды ExecError на доменный провод
  (Cancelled остаётся Cancelled, остальное деградирует до доменного Failed —
  эти коды могут возникнуть только внутри адаптерных контрольных путей,
  никогда на нативном доменном проводе).

Контракт доменного провода-ошибки: доменный enum делит префикс канала
(None/Cancelled/Failed), чтобы stopped-канал и маппинг ExecError-контроля
имели корректную цель на каждом проводе E.

Control-code mapping ExecError -> провод E: тождество для ExecError; на
доменном проводе Cancelled остаётся Cancelled, а каждый другой контрольный
код деградирует до доменного Failed. Author-error mapping в провод E (§1):
авторский Result<U, E2> из Then/Upon* мапится точно, когда E2 — проводное E,
и деградирует через ExecError-контрольный маппинг иначе (кросс-доменные
авторские коды садятся на проводной Failed — та же lossy-граница, что всегда
давал ToExecError).

### 7.4. Алгоритмы и адаптеры (бывшие доки `fn/exec_algo.hpp`, `fn/exec_core.hpp`)

- N-ary WhenAll: не-void руки вносят ровно один Tuple-слот каждая (void-руки
  поглощаются 2-арным шагом). Ёмкость Tuple (8, общая с Just/Zip) — единственная
  структурная граница, лестницы перегрузок нет. Сырая левая свёртка поверх
  2-арного сендера без сплющивания: одиночный Then на фабрике ниже счищает всё
  левое гнездо через FlattenAll.
- timeout(sec): значение, пришедшее позже дедлайна, становится
  set_error(DeadlineExceeded); error/stopped идут транзитом. Дедлайн и тиковый
  бюджет — один механизм: оба сравниваются с ExecNowSec(). Это кооперативный
  дедлайн, проверяемый на входе канала, а не вытесняющий таймер: сендер, который
  никогда не завершается, никогда не таймаутится (сторожевого потока нет —
  висячие цепочки задокументированный non-goal). Перегрузка (sender, duration,
  sched) применяет тот же дедлайн и переносит доставку на sched (deadline +
  continues_on). Low-level эквивалент: with_deadline(sec) + смапить протухшее
  значение в ошибку.
- retry(policy): переподписывается на копию ребёнка, пока есть попытки. Ребёнок
  обязан быть copy-connectable и kIsIdempotent. Два инлайн-слота операций
  чередуются; синхронная цепочка отказов никогда не рекурсирует: SetError внутри
  Start только записывает повтор, а цикл Start переподписывается после возврата
  из Start той попытки — слот не разрушается под собственным (или дедовым)
  кадром Start. Стоимость памяти — 2x детной операции, без квоты, без кучи.
  Повторяется только error-канал; value/stopped доставляются сразу. Low-level
  эквивалент: на SetError при оставшихся попытках — Connect свежей копии и Start.
- when_any: первое завершение на ЛЮБОМ канале побеждает (value/error/stopped);
  проигравшие отбрасываются. Тип значения — Variant<Vs...>: руки обязаны быть
  не-void (void-руки мапить через Then в тег) и однозначно конвертируемыми
  (тегировать через Then, когда две руки делят тип). Ничьи на одном потоке
  разрешаются в наименьший индекс руки (порядок Start); между потоками гонка
  честная. Low-level эквивалент: atomic won-flag + deliver-first. Руки when_any
  делят один провод E (несовпадение — ошибка компиляции, не тихая схлопка);
  ref-tolerant: заимствующий Connect передаёт `const Ss&...`, которые
  стрипятся к тому же проводу E.
- split(sender): одно исполнение апстрима, много downstream-потребителей.
  Результат общий (копируется на waiter — T обязан быть копируемым). Явная
  квота-бокс: общий контрольный блок плюс одно refcount-состояние waiter на
  потребителя. Ограниченный fan-out (8 waiter; 9-й Start видит
  set_error(Overflow)). Waiter, пришедшие после завершения, реплеятся инлайн.
  Только не-void значения: у void-цепочек уже есть барьеры scope; тегировать
  через Then сначала. Low-level эквивалент: refcounted общий результат +
  per-consumer реплей. Split делит детный провод E со всеми waiter
  (sender<T, E>).
- let_value(f): канал значения -> f(v) -> новый сендер, соединённый ниже по
  течению. f берёт значение (без распаковки tuple: мультивэлью-цепочки передают
  сам Tuple — low-level эквивалент: connect f(v) с downstream-ресивером и
  стартовать инлайн). Error/stopped идут транзитом. Внутреннее op-состояние
  живёт в инлайн ValueSlot: без квоты, без std::function. Пути значения и
  восстановления делят downstream-ресивер, поэтому разворачивающий сендер обязан
  говорить детным проводом E (не тихая схлопка).
- let_error(f): канал ошибки -> f(e) -> новый сендер. Value/stopped не тронуты.
  Сендер восстановления обязан доставить тот же value_type (он соединяется с тем
  же downstream-ресивером) — проверено ниже. let_error потребляет детную ошибку
  через f, поэтому ресивер принимает детный E (какой бы ни был), а выходной
  провод — E сендера восстановления. let_stopped(f): канал stop -> f() ->
  новый сендер; value/error не тронуты.
- starts_on(sched): подписка (Start ребёнка) происходит на sched. Доставка
  остаётся там, где доставляет ребёнок — в пару с continues_on для возврата.
  Low-level эквивалент: sched.Enqueue(запустить детный Start, ctx).
- upon_stopped(f): stopped-канал -> f() -> значение (или Result, развёрнуто).
  Low-level эквивалент: на SetStopped вызвать f и SetValue его результатом.

### 7.5. Планировщики, квант, stop, env (бывшие доки `fn/exec_sched.hpp`, `fn/exec_core.hpp`)

- Domain error vocab (§1: sender<T, E> несёт доменное E, не обязательно
  ExecError). Доменные enum делят префикс канала (None/Cancelled/Failed), чтобы
  stopped-канал и ExecError-контрольный маппинг (detail::ToWireError) имели
  корректную цель на каждом проводе; коды после Failed — доменно-специфичные и
  никогда не схлопываются друг в друга на нативном доменном проводе.
- Scheduler affinity (часть типа планировщика, SAM-58 §5 / дизайн 6.2).
  Host-проверки enqueue (Jobs ABI v2, [2/8]) превращают нарушение в
  set_error(WrongThread); до тех пор это машино-проверяемый словарь.
  Order-emission capability (§5): kCanEmitOrders именует эмиттеры (GameTick,
  dota::PhaseScheduler<Orders>); Draw/Think/pool/snapshot-планировщики именуют
  false. SAM-58 scope — этот словарь плюс статическая проверка ниже; runtime —
  в dota::PhaseGate.
- Pool priority lanes (дизайн M4). Нет глагола Jobs_LaneSubmit ([2/8]), поэтому
  сегодня полоса едет в Env, чтобы хост почтил позже. Низкоуровневый эквивалент:
  Jobs_EnqueueAsync (Critical первым, когда хост почтит kLane).
- Read-only проекция мира для worker-чтений (дизайн M-lite). Affinity Any
  (никогда не трогает живое мутабельное состояние), ордера запрещены типом.
  Сегодня это типизированная точка enqueue, на которой паркуются ридеры.
  Low-level эквивалент: Jobs_EnqueueAsync.
- Tick-фазовые планировщики живут в dota::PhaseScheduler<P> (dota/phase.hpp),
  чтобы маяк фазы стоял рядом с гейтом ордеров; они моделируют IsScheduler
  структурно (Enqueue + kIsMainTick). Phase<P> order emission идёт оттуда;
  PhaseScheduler несёт kCanEmitOrders (= (P == Orders)) рядом с PhaseGate,
  запрещающим Draw на runtime (SAM-60).
- Per-module game-thread quantum (дизайн 6.6): 2 мс/тик по умолчанию. Владеет
  явно модуль (член/HotState-слот) — скрытого глобального состояния нет.
  Тиковый драйвер плагина штампует NextTick() раз в Tick; диспетчер
  планировщика переставляет over-budget продолжения на следующий тик вместо
  продувки бюджета. Low-level эквивалент: сравнить ExecNowSec() с собственной
  меткой перед эмиссией.
- Default stop-source (SAM-58 §3): цепочки без явного WithStop наблюдают этот
  процессный источник, поэтому unload/reload их отменяет. Init-путь плагина
  зовёт ResetDefaultStop(); unload-путь — RequestDefaultStop() (а хост отменяет
  по owner через Jobs_CancelByOwner, покрывая уже поставленные джобы). WithStop
  переопределяет дефолт для поддерева. Один инстанс на программу (inline
  function local); header-only, без TLS, без кучи — COFF-safe. Известный пробел
  (§3): планировщики проверяют stop перед стартом задачи, но per-task
  Jobs_YieldNow stop/deadline-полла пока нет — этот глагол приедет с Jobs ABI v2
  ([2/8]). До тех пор длинные задачи опрашивают Env::stop (или дефолтный токен)
  в собственных safe-точках; непрашивающие задачи всё равно честно отменяются
  на следующей границе адаптера через Redirect*-гварды.
- Receiver environment: течёт terminal -> sender в момент connect (среда P2300).
  Каждый промежуточный ресивер прокидывает downstream-env; With*-адаптеры
  переопределяют одно поле. Пустое env (без явного stop, дедлайна, кванта,
  owner 0) всё равно наблюдает дефолтный stop-источник выше.
- Channel-entry guards (кооперативная честная отмена): задача, никогда не
  опрашивающая токен, всё равно перенаправляет результат в set_stopped на
  следующей границе адаптера. Stop побеждает error; дедлайн перенаправляет
  только канал значения (апстрим-ошибка специфичнее нашей экспирации). Каждый
  State адаптера (и RetryOp, который сам себе state) объявляет `error_type` —
  провод E, на котором говорит адаптер (§1), — поэтому локально произведённый
  DeadlineExceeded мапится на downstream-провод вместо утечки литерала
  ExecError в доменный канал.
- Scheduler dispatch с owner-токеном из Env. Legacy-вход SyncWait — 30 с
  bound; без хостовых часов — без bound. Event backpressure policy (дизайн M5):
  потребляется EventBuffer; рецепт дренирования event-подписки
  (.on().buffer().subscribe) документирован на EventBuffer (§17). Draw-phase
  сендеры не должны эмитить ордера — статически через detail::CanEmitOrders
  (requires-constrained SAM-60 глаголы, явный §5-трансфер) и на runtime через
  dota::PhaseGate (SAM-60); kCanEmitOrders именует способность рядом с гейтом.

### 7.6. Иерархическое колесо таймеров (SAM-112)

`fn::TimerWheel` (T2, header-only, без аллокаций, без исключений/RTTI/TLS;
работает в Direct и COFF): интрузивные узлы живут в op-state awaiter'а,
отмена — отцепление узла за O(1). Две шкалы caller-единиц: тики игры
(`fn::TickWheel`, детерминированная, для логики) и наносекунды
(`fn::NanosWheel`, для дедлайнов; часы подаёт вызывающий — игровое время или
`Jobs_NowNs`). Обе шкалы ведёт `fn::TimerHub`; помпа — один GameTick-диспетч
на тик (`dota::detail_async::EnsureTimerPump`), тик стоит O(сработавших).

| Операция | Стоимость |
|---|---|
| `Schedule` / `Cancel` | O(1) средняя; O(k) худшая при k таймерах в одном слоте |
| Тик (`Advance`) | O(сработавшие + уровни); пустые слоты не трогаются |
| Порядок | по `at_`, равные `at_` — в порядке вставки (детерминизм) |
| Таймеры дальше горизонта | overflow-список, переносятся при обороте |

Правило: таймер — не задача пула. Ожидание никогда не занимает воркер:
`WaitTicks`/`WaitSeconds` паркуют op-state и просыпаются от помпы на игровом
потоке; предикат `WaitUntil` опрашивается раз в тик (предикат нельзя
заколесить), его дедлайн — на колесе. Stop-token отменяет ожидание:
`OnFire` проверяет `Abandoned()` (`stopped`), деструктор op-state отцепляет
невыстреливший узел. Квота `MaxPending` закрывает переполнение fail-closed
(отказ `Schedule` переводит waiter в разовый legacy-опрос, зависания нет).

Места опроса (все): `dota::WaitTicks`/`WaitSeconds`/`WaitDuration` — колесо
(тик/нс шкалы); `dota::WaitUntil` — предикат опросом, дедлайн колесом;
`fn::exec::Timeout` — дедлайн в env без опроса (проверка на границах
адаптеров); `fn::Scope::JoinAll`/`SyncWaitTimeout` — блокирующие (не тик);
`fn::temporal::ConfirmState::Poll` и `Sleeper` — ручной опрос вызывающим;
`dota/task_scope.hpp` — шим под удаление, кода нет.

Отмотка часов: нс-шкала движется только вперёд. Дедлайн штампуется от свежего
игрового времени в момент постановки; если часы отмотаны назад относительно
хаба (`MockReset`, новый матч), waiter идёт в разовый legacy-опрос вместо узла
колеса — зависания нет. Сброс при выгрузке: центральный `OnUnload` после
`Jobs_CancelByOwner` снимает `pump_armed_` — следующий waiter перевзводит
помпу (`WaitTicks` отмотке не подвержен: шкала тиков относительная).

### 7.7. Исполнители (SAM-195, plan v3 R-21)

Корутина знает, где продолжится, через исполнителя, а не через глобальный
пул. Концепт `fn::Executor` (`fn/exec_sched.hpp`): `Enqueue(fn, ctx)` плюс
три статических трейта (`kIsMainTick`, `kCanEmitOrders`, `kAffinity`).
Диспетч идёт через вербы хоста — на новом хосте через `Exec_*`, на старом
(same-major загрузка без манифеста) через legacy-цепочку `Jobs_*` за
версионным гейтом, инлайн — только когда хост не даёт ни одного верба
доставки. Локального пула в плагине нет, тяжёлое планирование (пулы,
кража работы, очереди, таймеры) живёт в хосте
(`host/src/job_scheduler.hpp`, вербы `Jobs_*`).

| Исполнитель | Где продолжает | Верб |
|---|---|---|
| `GameExec` | игровой поток, фаза `Decide` | `Exec_EnqueueGame` (поверх `Jobs_EnqueueMainTick`) |
| `PoolExec` | пул воркеров | `Exec_EnqueuePool` (Spawn-Inherit + `Jobs_EnqueueAsync`-фолбэк внутри) |
| `IdleExec` | фоновая полоса (E-ядра) | `Exec_EnqueueIdle` (LaneSubmit-Background + `Jobs_EnqueueAsync`-фолбэк внутри) |
| `InlineExec` | тут же, без переключения | нет (тесты, ветви) |
| `ReplayExec` | очередь FIFO, `Drain()` вручную | нет (повтор, тесты) |

`g.On<fn::Worker>()` — сахар над переходом на `PoolExec`
(`dota::ctx::detail::SchedFor<fn::Worker>`). Тесты подменяют исполнители на
`InlineExec`/`ReplayExec` без изменения кода плагина: сценарий templated по
исполнителю, `ReplayExec` хранит очередь в caller-owned буфере, поэтому копии
исполнителя делят одно хранилище и дренируются централизованно; гард
реентерабельности `Drain` — в общем слове очереди (старший бит `*size`), виден
всем копиям, `sizeof(ReplayExec) == 24`. `ReplayExec` — однопроизводительный:
ровно один поток пишет (`Enqueue`), дренирует один поток, конкурентных
`Enqueue`/`Drain` нет (слово очереди — не атомик, гонка теряет задачи).

Размер (замер на этом дереве, сумма on-disk байт `#include "..."`-замыкания
из `sdk/include`; прокси компилированного образа — препроцессированный TU
и `.obj` считает Windows CI через gen-budget/bench): в `fn/exec_sched.hpp`
удалены legacy-цепочки `Jobs_*` из `Game/Pool/Idle` — горячий путь каждого
исполнителя на новом хосте это один верб `Exec_*`
(`host/src/exec_dispatch.cpp`), в образе плагина цепочек больше нет. Старые
хосты отбраковывают плагины с манифестом при загрузке
(`DotaPluginAbiRequires`, `AbiGateCheck`: TooNew до `OnLoad`), угол без
манифеста деградирует в инлайн, sender-пути отказывают `WrongThread`.
Байты кода без комментариев и пустых строк, раунд к раунду: `exec_sched`
11253 → 10743 (−510), `exec_core` 98216 → 98161 (−55); сумма on-disk байт
`#include "..."`-замыкания из `sdk/include`: TU только с `fn/exec_sched.hpp` —
18 заголовков / 611482 байт против 39 / 1122145 у полного P2300-стека
`fn/exec.hpp` (executor-only TU не инстанцирует `exec_core`/`exec_algo`).
P2300-комбинаторы (`exec_core`/`exec_algo`) — шаблоны, в хост не переносятся
без explicit instantiation (совместимость SAM-58/59); снапшот и
не-Background полосы верба пока не имеют (волна 3, ABI bump).

## 8. `fn::reflect` — поля агрегатов без макросов (SAM-113)

Фундамент Ф6 (меню из `Config`, persist, hot reload, инспекторы — отдельные
задачи). API: `fn::Reflectable` (концепт), `fn::reflect::FieldCount<T>`,
`fn::reflect::FieldName<T, I>` (вид в сигнатуру компилятора, без аллокаций),
`fn::reflect::Tie(obj)`, `fn::reflect::ForEachField(obj, f)` с
`f(name, field&)`; константная и неконстантная версии. Всё считается на этапе
компиляции, в рантайме — только обращения к полям.

Механика (техника Boost.PFR на чистом C++20, MSVC-first): число полей —
проба агрегатной инициализации типом, приводимым к любому
(`T{{ProbeArg{}...}}` в `requires`), бинарный поиск до 64; доступ —
`TieAsTuple<N>::Get` через structured bindings, специализации 0..64
сгенерированы `tools/gen_reflect_tie.py` и закоммичены (макросы запрещены);
имена — разбор `__FUNCSIG__`/`__PRETTY_FUNCTION__` шаблонной функции,
параметризованной указателем на поле внешнего статического экземпляра.

Лимиты: агрегат без баз и битовых полей, без reference-членов,
default-конструируемый, ≤ 64 полей; поле должно однозначно строиться из
одного пробного аргумента (скаляры, enum, указатели, вложенные агрегаты,
`std::array`/C-массивы, юниты `Distance`/`Duration`, `fn::StrBuf`;
`fn::Option`, `std::optional`, `fn::Vec` — не поддерживаются). Нарушение —
`static_assert` с текстом, что исправить. Битовые поля языком необнаружимы:
их использование ломает сборку внутри `TieAsTuple::Get` без custom-подсказки.

Эталоны: compile-пробы — `tests/reflect_probe.cpp` (0/1/2/63/64 поля, имена,
constexpr-мутация, негативы; цель `reflect_probe`), рантайм — Suite 113,
COFF — проба в `test_omni_plugin.cpp` (аудит Suite 4a, externals нет).

## 10. R9: синхронизация, знающая о пуле (SAM-122)

Правило типов: всё, что может ждать, — sender или `Try*`. Блокирующего
ожидания на игровом потоке нет даже как сигнатуры: `Mutex::Lock` без тега
воркера не компилируется (deleted-сигнатура с подсказкой), `TryLock` —
везде. Файлы untiered (как `variant`/`temporal` до переноса, см. §2):
тирование семейства sync — follow-up вместе с ними.

| Примитив | Где ждёт | Стоимость |
|---|---|---|
| `Mutex::Lock(tag)` | Воркер пула: спин 256 пауз, затем `Jobs_YieldNow` (воркер исполняет чужие задачи). На игровом потоке сигнатуры нет | 1 CAS в быстром пути; счётчик `YieldCount()` — наблюдаемость помощи пулу |
| `Mutex::TryLock` | Не ждёт нигде | 1 CAS |
| `Channel::TrySend` | Не ждёт (`false` при переполнении/после `Close`) | guard-спин на десятки инструкций |
| `Channel::Recv` / `RecvSender` | Как sender на планировщике получателя (по умолчанию `GameTickScheduler`): игровой поток не блокируется, продолжение — следующим тиком | Прямая передача ждущему без кольца; иначе 1 слот кольца |
| `Event::Wait`, `CountdownLatch::Wait` | Как sender (там же) | `Fire`/`CountDown` — один steal списка; ждущие — ровно по одному терминалу |
| `AtomicCell::Load/Store/CAS` | Не ждёт (lock-free CAS-цикл) | ≤8 байт — 1 атомик; 9–16 — `cmpxchg16b`-цикл (seq_cst по построению) |
| `Once::CallOnce` | Ждёт готовности (pause/yield backoff), однократно; только воркер пула | 1 CAS гонки + флаг |
| `Once::TryCallOnce` | Не ждёт никогда (`false` — чужой init в гонке или уже готово) | 1 CAS |

Порядок памяти прокомментирован в заголовках (`fn/sync.hpp`,
`fn/sync_send.hpp`): захват — acquire, публикация — release, счётчик
`YieldCount` — relaxed (наблюдаемость, не синхронизация), широкий
`AtomicCell` — seq_cst (у `cmpxchg16b` полный барьер), край
producer→dispatch переносит хост-очередь планировщика.

Контракты: канал обязан пережить свои op (член плагина); `Send` после
`Close` — `false` (fail-closed); `Close` будит ждущих `stopped`, буфер
дренируется обычным `Recv`; `CountdownLatch(0)` отпущен сразу; `AtomicCell`
3/5/6/7 байт отклоняются static_assert (не нативно-атомарны — дополнить
до 4/8 или до 9+). `ChannelKind` (`Spsc`/`Mpsc`) — контракт вызывающего
для аудита, а не ветвление реализации: очередь одна под guard'ом, топология
типом не навязывается. `TrySend` требует nothrow-копию/перемещение
(по перегрузкам): пользовательский ctor работает вне guard'а, под ним —
только nothrow-перекладка.
Совместимость: `fn::Mutex` SAM-84 был алиасом `SpinLock`
(`lock()/try_lock()/unlock()`); теперь это отдельный класс
(`Lock(WorkerTag)/TryLock()/Unlock()`), миграция — замена типа на
`fn::SpinLock` либо вызовов на новый API. `Mutex::Lock` перепроверяет
поток через `Jobs_IsMainThread` (громкий `FN_ASSERT`, не снимается
в релизе): пронесённый на игровой поток тег вешает не кадр, а аборт.

Эталоны: рантайм — Suite 122 (Mutex 8 воркеров × 100 прогонов + handshake
на детерминированный yield; Channel SPSC порядок × 100 / MPSC без потерь
и дублей × 100 / переполнение / `Close`→`stopped`+drain; Event/CountdownLatch —
все ждущие ровно один раз × 100 (счётчик терминалов на waiter);
`AtomicCell<16>` — 100 прогонов без разрывов (два писателя);
`Once` — ровно один исполнитель × 100), негативы —
`tests/static_typing.cpp` (`Lock()` без тега не компилируется), COFF —
проба в `test_omni_plugin.cpp` (аудит Suite 4a).

## 11. F1: ручки, формат, короткие строки, LRU (SAM-128)

Сверка с SAM-83 (не дублировать сделанное там): в репозитории уже были
`StrBuf`-форматирование (`Fmt`/`FmtString`/`FormatValue`/`FnFormat`,
`FormatFloat`, `operator<<`), `FixedSet/Map/Stack/Queue`, `FlatMap`,
`Vec`, `RingBuffer`, `Bitset`, `algo`, `rand`, `str`. SAM-128 добавляет
только недостающее — по правилу «один заголовок — одно понятие», всё T1.

| Тип | Что уже было (не тронуто) | Что добавлено |
|---|---|---|
| `SlotMap<T,N>` + `Handle<Tag>` | Ничего: поколенческих хранилищ не было | `fn/slot_map.hpp`: ручка = индекс + поколение, `Tag` разводит хранилища типами; полный map — пустой `Option`, устаревшая ручка — пустой `Option` |
| `Format` | `Fmt`/`FmtString` проверяли только число и форму плейсхолдеров; типы аргументов не проверялись; юниты не печатались | `fn/format.hpp`: концепт `Formattable` + `FormatTo`/`Format` со static_assert-подсказкой; `FormatValue` обобщён на любой `FmtSink`; `FnFormat` для юнитов в `dota/units.hpp` с суффиксами |
| `SmallString<N>` | `StrBuf<N>` (вместимость задаётся вызывающим, форматирование через хост-`CrtApi`) | `fn/small_string.hpp`: строка на стеке, усечение с флагом `Truncated()`, зеркальный `StrBuf` API, вход в `FormatTo` |
| `LruCache<K,V,N>` | Ничего: вытесняющих кэшей не было | `fn/lru_cache.hpp`: фиксированный размер, O(1), вытеснение LRU с сигналом, итерация MRU→LRU |

Контракты:

| Тип | Стоимость | Границы |
|---|---|---|
| `SlotMap::Insert/Erase/Get` | O(1): freelist-стек + прямое индексирование | Полный — пустой `Option`; `Erase`/доступ по устаревшей ручке — `false`/пустой `Option`; поколение перескакивает через 0; `Clear` инвалидирует все ручки |
| `Handle<Tag>` | Тривиально копируемый, 8 байт | Ручки разных `Tag` — разные типы, перепутать нельзя (in-TU проба в Suite 128) |
| `Format`/`FormatTo` | Один проход по строке формата, без аллокаций | Нехватка аргумента и неверный тип — ошибка компиляции с подсказкой; переполнение приёмника — `Truncated()`, не рост |
| Суффиксы юнитов | Как float + литерал | `u`, `s`, `u/s`, `deg`, `mp`, `hp`, `dmg`, `%`, `gold`, `x` (те же написания, что в литералах `_u`/`_s`/`_hp`/…; целочисленные игнорируют точность, `{:.N}` переопределяет умолчание) |
| `SmallString<N>` | O(len) на операцию, стек | N−1 usable + NUL; усечение латит `Truncated()` до `Clear()`; self-append безопасен (`memmove`) |
| `LruCache::Get/Put/Remove` | Амортизированный O(1): индекс 2N ячеек + интрузивный MRU-список | `Put` новой записи в полный кэш вытесняет LRU и возвращает `true`; обновление и `Get`/`Remove` — `false`; `Get` продвигает (включая const-версию — ссылки изменяемые); `Contains` только наблюдает |

Эталоны: рантайм — Suite 128 (границы: полная ёмкость, устаревшая ручка,
переиспользование слота, усечение, вытеснение, порядок MRU→LRU, деструкторы
необычных `V`; property-тесты: `SlotMap` × 3000 операций против эталонной
модели, `LruCache` × 3000 против наивной `list`+`unordered_map`, оба на
детерминированном `Pcg32`), негативы — in-TU `static_assert(!Formattable…`
плюс таблица истинности `CountHoles`/`ValidSpecs`, COFF — inclusion через
`dota/omni.hpp` (аудит Suite 4a). `Format("{} {}", x)` и неверный тип
аргумента не компилируются: первое ловит consteval-`FmtString`, второе —
static_assert с подсказкой в `FormatTo`.
