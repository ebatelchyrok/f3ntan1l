# fn:: — справочник API для авторов плагинов

Микро-STL без CRT: ноль исключений/RTTI/аллокаций вне политик, Direct DLL +
CRT-free COFF `.obj` из одного исходника. Состав по тирам, бюджеты и
заимствования — [fn_runtime.md](fn_runtime.md); запреты — §14
[plugin-authoring.md](plugin-authoring.md), решения — §17 там же.
Примеры использования — [cookbook.md](cookbook.md), компилируемые пробы —
`tests/doc_cookbook.cpp`.

Правило выбора: нужен контейнер — T1 с политикой в типе; нужен
параллелизм/таймер — T2/гейт; остальное — T0. Чего в fn:: нет и не будет
(Swiss-мапа, ranges-адаптеры, `Generator`, своя Arena, Span2D,
`Lazy<T,F>`, `EHandle<T>`) — см. fn_runtime.md §3 и design §6.

## T0 core — без аллокаций вообще

| Заголовок | Что даёт плагину | Ключевые символы |
|---|---|---|
| `fn/crt.hpp` | таблица хоста, ассёрты, лог/паника | `CrtApi`, `InitCrt`, `FN_ASSERT`, `fn::Log`, `fn::Crash` |
| `fn/mem.hpp` | политики аллокаторов | `QuotaPolicy`, `ScratchPolicy`, `FrameAlloc/Free` |
| `fn/option.hpp` | отсутствие значения без nullptr | `Option<T>`, `Map/Filter/AndThen/OrElse`, `OkOr`, `co_await` |
| `fn/result.hpp` | типизированная ошибка без исключений | `Result<T,E>`, `Map/MapErr/Tap`, `OkOption/ErrOption`, `co_await` |
| `fn/span.hpp` | невладеющий вид | `ArrayView<T>` |
| `fn/fn.hpp` | делегат без кучи (32 Б SBO) | `Fn<R(Args...)>`, `FnRef<R(Args...)>` |
| `fn/defer.hpp` | скоуп-гард без макроса | `Defer` (CTAD) |
| `fn/enum_flags.hpp` | битовые флаги enum | `EnumFlags<E>` |
| `fn/hash.hpp` | хэши имён (ключи — только FNV) | `Fnv1a32/64`, `FnHash`, `HexEncode/Decode` |
| `fn/bits.hpp` | битовые операции без `<bit>` | `PopCount/CLZ/CTZ/Rotl/Rotr` |
| `fn/stop_token.hpp` | кооперативная отмена | `StopSource`, `StopToken` |
| `fn/time.hpp` | wall-часы поверх `CrtApi` | `Deadline`, `NowSeconds`, `HasClock` |
| `fn/units.hpp` | единицы вместо `float` | `Quantity<Dim,Rep>`, `Distance`, `Duration`, `Speed`, `Angle`, `Hp`, `Mana`, `Gold`, `Xp`, `Charges`, `Percent`, `Level`, литералы `600_u`, `2_s`, `150_ms`, `3_ticks`, `90_deg` |
| `fn/opaque.hpp` | непрозрачные индексы без смешивания | `Opaque<T,Tag>` |
| `fn/refined.hpp` | значения с предикатом и проверкой | `Refined<T,Pred>`, `Range<Lo,Hi>`, `RefineFault` |
| `fn/flags.hpp` | битовые флаги только своего enum | `Flags<E>`, `EnumMask` |
| `fn/manifest.hpp` | манифест плагина и права K-08 | `Manifest`, `CheckManifest`, `caps::kCap*`, `CapName` |

## T1 контейнеры и текст — аллокации только через политику в типе

| Заголовок | Что даёт плагину | Ключевые символы |
|---|---|---|
| `fn/vec.hpp` | вектор с политикой | `Vec<T,N,Policy>`, `SmallVec` (Quota), `TempVec` (Scratch), `Spare/Commit/FillFrom` |
| `fn/flat_map.hpp` | хэш-таблица без std | `FlatMap<K,V,Policy>`, `TryEmplace`, `Erase` |
| `fn/fixed.hpp` | фиксированные наборы без роста | `FixedSet/Map/Stack/Queue<N>`, `ForEach`, `EraseIf` |
| `fn/ring_buffer.hpp` | кольцо (только trivial-типы) | `RingBuffer<T,Cap>`, `CopyTo` |
| `fn/bitset.hpp` | битовый набор | `FixedBitset<N>` |
| `fn/strbuf.hpp` | строки без CRT | `StrBuf<N>`, `Format`, `FormatFloat`, `Truncated()` |
| `fn/str.hpp` | вью-операции над текстом | `Trim/Split/Join`, `ParseInt/Float` (`JsonWriter` — не публичный, `fn/detail/json_writer.hpp`) |
| `fn/algo.hpp` | алгоритмы над span | `Sort/StableSort`, `Clamp/Lerp/Min/Max`, `find/count/reverse/rotate` |
| `fn/algo.hpp` (SAM-184) | жадные конвейеры поверх span | `Filter/Map/Take/Skip`, `MinBy/MaxBy/SumBy`, `PartialSort/Rotate/GroupBy`, `Fold` |
| `fn/rand.hpp` | детерминированный ГСЧ | `Pcg32`, `Range/Shuffle/NextFloat`, `Fork` |
| `fn/scratch.hpp` | арена тика (LIFO) | `ScratchAllocSpan`, `ScratchVec`, watermark хоста |
| `fn/scratch_kv.hpp` | KV-парсинг без аллокаций | `KvNode`, `ParseKvOrJson`, `AsInt/AsFloat` |
| `fn/sleeper.hpp` | кулдауны игрового времени | `Sleeper`, `Interval`, `TryAcquire`, `Every` |
| `fn/variant.hpp` | сумма типов + матч (untiered) | `Variant`, `Match/MatchExact`, `Overload`, `Otherwise` |
| `fn/persist.hpp` | KV-ключи и Store (constexpr) | `PersistKey`, `Store<K,V>`, `Put/Get/Remove` |
| `fn/reflect.hpp` | поля агрегата без макросов (≤64) | `Reflectable`, `FieldCount/FieldName`, `Tie`, `ForEachField` |
| `fn/temporal.hpp` | состояние-таймеры опросом (untiered) | `Edge`, `Latch`, `Hysteresis`, `StableFor`, `Confirm` |
| `fn/compat.hpp` | переносимость MSVC/Clang (untiered) | `kHas*`, `Assume`, `InConsteval`, `SelfValue`, `ToUnderlying`, `BitCast`, `Unreachable` |
| `fn/test.hpp` | тесты плагина без макросов (untiered, T2) | `Suite/Case/MakeCase/Ctx`, `Expect/ExpectEq/ExpectNear/ExpectThat`, `InRange`, `Run/Summary` |
| `fn/bench.hpp` | микробенчи в формат шлюза (untiered, T2) | `Case/Options/Result`, `RunOne`, `WriteGatewayJson`, `IsRegression`, `SetClockForTests` |
| `fn/log.hpp` | структурные логи без макросов (untiered) | `Info/Warn/Error/Debug`, `Value/Field/Record`, `Site`, `Throttle/Allow`, `SetModuleLevel`, `InstallSink` |

## T2 exec и математика — асинхронность без блокировок

| Заголовок | Что даёт плагину | Ключевые символы |
|---|---|---|
| `fn/exec.hpp` | сендеры P2300-подмножества | `Just/Then/WhenAll/WhenAny`, `SyncWait`, `GameTick()/WorkerPool()`, `WithStop`, `split` |
| `fn/parallel.hpp` | дата-параллелизм поверх Jobs ABI | `par::par_for/par_map/par_reduce/par_find/par_any`, `BestBy` |
| `fn/parallel.hpp` (SAM-184) | канонические имена поверх тех же вербов | `par::Map/Reduce/Sort`, `Grain{n}`-подсказка, детерминизм по результату |
| `fn/task.hpp` | structured concurrency | `spawn`, `JoinHandle`, `Scope`, `Join/JoinAll` (не на main) |
| `fn/speculate.hpp` | детерминированный выбор первого | `speculate(policy, variants...)`, `SnapshotView` (move-only) |
| `fn/math.hpp` | CRT-free математика (constexpr-полиномы) | `Sqrt/Sin/Cos/Atan2/Hypot`, `WrapPi`, `AngleLerp` |
| `fn/frame_arena.hpp` | арена кадра корутин | кадры `dota::Task`, квота модуля |
| `fn/match.hpp` | ветвление по `Option`/`Result` | `Match(opt, on_some, on_none)`, `Match(res, on_ok, on_err)` |
| `fn/views.hpp` | проекции без аллокаций | `FilterView/MapView/TakeView/ZipView` |

## R9: синхронизация, знающая о пуле (untiered, `fn/sync.hpp` + `fn/sync_send.hpp`)

Блокирующего ожидания на игровом потоке нет как сигнатуры:
`Mutex::Lock` без тега воркера не компилируется. `TryLock/TrySend` — везде;
`Channel::Recv`, `Event/CountdownLatch::Wait` — sender на планировщике получателя;
`AtomicCell` — lock-free CAS; `Once` — однократный init.

## Мини-шпаргалка ошибок

- Пусто/не готово — `fn::Option` (`HasValue()/Value()/ValueOr`), не `E{}`/0.
- Отказ с причиной — `fn::Result<T,E>` (`IsOk/IsErr`, `Value/Error`,
  `MapErr`), мосты `OkOption/ErrOption`; специализируйте
  `fn::ErrorTraits<E>`.
- Ресурс до конца скоупа — `fn::Defer` (CTAD), отмена — `StopSource/Token`,
  ожидание условия — `co_await WaitUntil(pred, timeout)` в `dota::Task`.

## T1-типы (план SDK, волна 4)

| Тип | Заголовок | Назначение |
| --- | --- | --- |
| `fn::FixedString<N>` | `fn/fixed_string.hpp` | Строка как NTTP (`template <fn::FixedString S>`), `Fnv32()`, конкатенация |
| `fn::FnRef<R(Args...)>` | `fn/fn_ref.hpp` | Невладеющая ссылка на вызываемое, 2 указателя, без аллокаций. Не хранить дольше вызываемого |
| `fn::EnumMap<E,T>` / `fn::EnumSet<E>` | `fn/enum_map.hpp` | Массив/множество по enum; размер из `E::kCount` или явный `N` |
| `fn::Span2D<T>` | `fn/span2d.hpp` | 2D-вид row-major над буфером, `At()` с проверкой границ, `Sub()` |
| `fn::PriorityQueue<T,Less,D>` | `fn/priority_queue.hpp` | d-арная куча (по умолчанию D=4) поверх `fn::Vec` |
| `fn::Interner` | `fn/interner.hpp` | Строка в `uint32_t` один раз; id 0 = «нет» |

Проверки: `tests/fn_t1_probe.cpp` (static_assert + `Run()`). Не сделано из пункта: `WeakRef<T>` (нужен генерационный handle хоста), `StaticMap`, сильные типы `DomainHash`/`SchemaHash`.
