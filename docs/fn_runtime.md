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
| `fn/variant.hpp` | `Variant` + `Overload` (см. отклонения †; вне T1-суммы гейта до переноса в exec) | нет |

### T2 exec+math — асинхронность/математика; не аллоцирует на операцию

| Заголовок | Понятие |
|---|---|
| `fn/exec.hpp` | сендеры P2300-подмножества, `SyncWait`, планировщики GameTick/WorkerPool |
| `fn/parallel.hpp` | `par::` bulk/for/map-reduce/`BestBy`/`par_find`/`par_minmax` поверх Jobs ABI |
| `fn/task.hpp` | `JoinHandle`, `Scope`, `spawn` (structured concurrency) |
| `fn/speculate.hpp` | `speculate(policy, variants...)` — детерминированный выбор первого (SAM-60) |
| `fn/math.hpp` | CRT-free `Sqrt/Sin/Cos/Atan2/Hypot` (constexpr-полиномы, без CrtApi-вербов и без `<cmath>` в COFF; `InitCrt` не нужен) + `WrapPi/AngleLerp`; `Clamp/Lerp/Min/Max` — то же определение из `fn/algo.hpp` (реэкспорт через include, без дублирования); точность задокументирована в шапке, эталон — Suite 86 |
| `fn/reflect.hpp` | Отражение полей агрегатов без макросов (SAM-113): `Reflectable`, `FieldCount`, `FieldName`, `Tie`, `ForEachField` (см. §7) | нет |

## 2. Отклонения (в рантайме, против буквы §5.3 — осознанно)

- `variant.hpp` публичен, хотя §5.3 оставляет Variant только внутри exec:
  потребители — тесты и тестовый плагин (`TargetAdvice`); перенос внутрь exec
  до появления потребителя в сендерах сломает их вслепую. Перенос — когда exec
  реально потребует Variant.
- `str.hpp` не ужа́т: `Split/Join/JsonWriter` живут здесь, хотя §5.2 выводит
  их в хост/`detail`. Причина: единственный потребитель — тесты; переносу нужен
  несуществующий test→host include-край. Вывод — вместе с ним.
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
| Отражение полей агрегатов | Boost.PFR | Чистый C++20 без макросов: проба агрегатной инициализации + structured bindings + разбор `__FUNCSIG__` (см. §7) | MSVC-first, тир T1, лимит 64 поля; потребители — Ф6 (Config, hot reload, инспекторы) |
| `Defer` | Go `defer` | RAII-класс + CTAD, без макроса | Макросы пользователю запрещены (гигиена поверхности) |
| `Sleeper`/`Deadline` | game-loop cooldowns / deadline-aware scheduling (§6.1, §6.6) | Game-time гейт + wall-дедлайн над `CrtApi` | Два часовых домена игры нельзя смешивать молча |
| `ScratchVec`/арена | bump/frame-арены | LIFO + watermark хоста, graceful `Result` | Квота тика, свип при unload — owner-модель хоста |
| `StableSort`/хип | libc++-алгоритмы | In-place, stable, `noexcept`-условный | Аллокациям в T1 здесь не место |

Заимствование ради моды без сценария — не включается (см. §3).

## 7. Jobs: причина отказа spawn/lane_submit (SAM-121)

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

```cpp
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

Статус числовых целей §5.3 в SAM-61: НЕ ВЫПОЛНЕНО — критерий этим раундом не
закрыт (открыт, см. follow-up ниже). Дизайн-цели (§5.3): T0 ≤ 25 КБ,
T0+T1 ≤ 70 КБ, весь `fn::` ≤ 120 КБ. Факт (точные антирост-пины
`just fn-budget-check`: T0 = 98802 Б ≈ 97 КБ, T1 = 115023 Б ≈ 112 КБ,
весь `fn/` = 536817 Б ≈ 524 КБ — без слака, измерено на merged-дереве:
удаление зонтиков и атомарный `LoadCrt` (SAM-61) плюс `CrtApi`
Log/Crash-вербы и `PanicReport`-шов (SAM-85), CRT-free `math.hpp` и
`persist.hpp` (SAM-86); один `exec.hpp` — ~218 КБ, T0 раздут корутинной
машинерией `Option`/`Result` под exec — shared cost с задачами гл. 6).
Пины приняты осознанно как антирост-мера — запрет дальнейшего роста,
а не согласие с превышением дизайн-целей; сами цели не меняются
(зафиксировано по итогам ревью владельца 2026-12-06/10 — REQUEST_CHANGES,
PR #13). Миграция `dota/`-потребителей с зонтика выполнена в этом раунде
(зонтики удалены полностью, см. §2); для самих целей нужны вывод
`str`-утилит и `Variant`/`temporal` (§2) плюс решение по `exec` (~218 КБ
в `all`) — то есть не в одну задачу (follow-up: вывод `str`/`Variant`/
`temporal`, судьба `exec` в `fn/`). Зелёный `just fn-budget-check`
фиксирует отсутствие роста от измеренного факта и граф включений по тирам
(включая транзитивное замыкание и `variant`-исключение, см. §2),
а не соответствие дизайн-целям; до follow-up гейт держит точные
антирост-пины; `verify` плюс аудит `.obj` ловят externals вне whitelist.

## 7. `fn::reflect` — поля агрегатов без макросов (SAM-113)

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
