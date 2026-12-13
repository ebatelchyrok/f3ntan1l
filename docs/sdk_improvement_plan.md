# План улучшения API/SDK и STL/CRT Fentanyl

ID находок даны с префиксом направления: `C-` это fn-контейнеры, `V-` это fn-словарные типы и корутины, `CRT-` это CRT-слой и загрузчик, `ABI-` это мост, `D-` это доменный dota::, `B-` это сборка, гейты и тесты. Пункты, которые совпадают в нескольких направлениях, сведены в один. В скобках указаны все исходные ID.

---

## 1. TL;DR

1. **Инварианты AGENTS.md заявлены, но не проверяются, и часть из них уже нарушена.** CI нет. `just verify` не запускает refgate, fn-budget и codegen-гейты (B-F1). `kCurrentApiVersion` не менялся с первого коммита, хотя в X-реестр с тех пор вносили правки 10 коммитов (B-F7). Обёртки сущностей занимают 16 байт, а не 8 (D-F04). Запрещённые §5 макросы лежат в `fn/sleeper.hpp`, `dota/profiler.hpp` и `sdk/foundation.hpp` (V-F-10, D-F10, B-F6).
2. **Плагин может повредить хост.** Хост вызывает `_aligned_free` для чужого указателя (CRT-01). Unwind-запись первой функции образа отбрасывается (CRT-02). Страницы `.data` остаются RWX (CRT-03). Маска capability расходится с реестром, а verb'ы самоповышения прав доступны всем (ABI-04). Реестр сервисов хранит висячие указатели на выгруженные модули (ABI-05).
3. **Порядок выгрузки нарушает гарантии RAII.** SDK вызывает `delete obj` раньше, чем снимаются хуки (ABI-03). В DLL-бэкенде нет sweep перед `FreeLibrary`, а подписки сверх 128 молча теряются (D-F08). Хост тихо подчищает утёкшие подписки, и тесты нарушений не видят (B-F10).
4. **Корутинная модель `fn::Option/Result` молча теряет логику.** `co_await WaitTicks` внутри `Result` компилируется, тело корутины обрезается, вызывающий получает Ok (V-F-01). Ошибки подменяются правдоподобными нулями `E{}`, например `CastError::Ready` или `OrderError::NoBridge` (V-F-02).
5. **В микро-STL есть UB, которое ловится тестом за минуту, но тестов нет.** Это самоалиасинг в `Vec::Push`, `borrowed_range` у владеющего `Vec`, watermark `ScratchVec`, взятый после аллокации, UB в `StrBuf << NaN`, побайтовый хэш ключей при сравнении через `==`. Юнит-тестов fn без хоста и санитайзеров нет (B-F4).
6. **Доменный API даёт правдоподобные, но неверные значения.** `CanUpgrade` сравнивает с `Level() < 4` (D-F05). У всех 2557 абилок `kIsDisable=false` (D-F06). Из-за нулевых fallback'ов плагины держат свои копии таблиц Dota (D-F07). Сильные типы применены непоследовательно: `GameTime` ↔ float, `EngineTime==EngineTime` не компилируется (D-F01..F03).
7. **Дублирование увеличивает каждую правку вдвое.** Есть две реализации вектора (`sdk::Vector`), две CRT-таблицы, три аллокатора фреймов корутин, две сортировки O(n²), два форматтера float, два аудитора `.obj` (C++ и Python). Порядок работ: сначала удалить дубликаты, потом чинить.

---

## 2. Сначала исправить (P0: баги, UB, безопасность хоста, сломанные инварианты)

Почти всё здесь стоит S. Порядок внутри блоков совпадает с порядком внедрения.

### 2.1 Безопасность хоста и загрузчика

| # | Что сделать | Доказательство | Эффект / цена |
|---|---|---|---|
| P0-1 | `QuotaFreeForEnv`: для неизвестного ptr вызывать `RecordAnomaly` и `return`, не доходя до `_aligned_free`. В `QuotaAllocForEnv` добавить `if (al & (al-1)) return nullptr;` | host/src/schema_bridge_tick.cpp:938-969, 898-899, 923 (CRT-01) | high / S |
| P0-2 | Убрать фильтр `BeginAddress == 0` в построении `.pdata` и оставить `Begin < End && End <= exec_size`. Другой вариант: 16 байт `int3` в начале exec-группы | host/src/coff_loader.cpp:1025-1028, 1209-1217, 1304-1306 (CRT-02) | high / S |
| P0-3 | Резервировать образ как `PAGE_READWRITE`, после релокаций выставлять exec→RX, ro→R, rw→RW. Удалить неверный комментарий про heap и W^X | coff_loader.cpp:1053-1055, 1265-1267, 1285 (CRT-03) | medium / S |
| P0-4 | Маску capability хранить данными в реестре: колонка в том же `DOTA_SDK_API_TABLE(X)`, `BuildModuleApiCopy` генерируется циклом. `Permission_SetTier` и `Crt_SetQuotaLimitBytes` убрать из таблицы плагина (tombstone), управлять ими только через экспорт хоста. `Hook_Publish` в host-owned topic'и отклонять | coff_caps.hpp:18-20; coff_loader.cpp:665-870; bridge_def.hpp:386, 672, 757-788, 813; world_economy_trace.inl:879-884; abi_core.cpp:386-389; abi_services.cpp:1359-1393 (ABI-04) | high / S |
| P0-5 | Сервисы: запоминать владельца при `Service_Register*`, вызывать `EraseServicesInRange(base, base+size)` во всех трёх путях выгрузки. В конец таблицы дописать `Service_Unregister` и `Service_Epoch` | abi_services.cpp:1396-1406; abi_core.cpp:284-290; coff_loader.cpp:900-910 (ABI-05) | high / S |
| P0-6 | Ввести одну функцию `AdmitPlugin(cb, env) -> fn::Result<void, AdmitError>` (version, instance, OnUnload, имя) и вызывать её из COFF, LoadLibrary и manual-map | coff_loader.cpp:1393-1422 vs 1596-1612; manual_map.cpp:897-916 (ABI-02) | medium / S |

### 2.2 Жизненный цикл: выгрузка и RAII

```cpp
// sdk: menu_and_callbacks.hpp:1638-1649 — новый порядок OnUnload
CleanupPluginHooks(); CleanupMenuCallbacks(); CleanupPluginNetInterceptors();
api->Jobs_CancelByOwner(owner);
obj->OnUnload();
delete obj;
```

| # | Что | Доказательство | Эффект / цена |
|---|---|---|---|
| P0-7 | Переставить порядок OnUnload, как в эскизе выше | menu_and_callbacks.hpp:1638-1649 (ABI-03) | medium / S |
| P0-8 | При переполнении 128 записей `TrackHook` сразу делать `Hook_Unsubscribe(id)` и возвращать 0 под `FN_ASSERT`. Для DLL брать диапазон через `GetModuleInformation` и перед `FreeLibrary` вызывать `UnsubscribeInRange`, а также sweep меню и net | menu_and_callbacks.hpp:53-71, 97-104; coff_loader.cpp:1708-1714, 1888-1894 vs :1462 (D-F08) | high / S |
| P0-9 | `UnsubscribeInRange` вызывать **до** `HeapDestroy`. Функция возвращает `size_t` снятых подписок, хост пишет его в `leaked_subs` с WARN. Тестовый экспорт `FentanylDebug_LastUnloadLeaks()` | coff_loader.cpp:1453-1469; manual_map.cpp:839-842; schema_bridge.cpp:728-739 (B-F10) | medium / S |
| P0-10 | Hot-reload: сначала `AuditBuffer(raw)`, потом выгрузка. Если загрузка не удалась, слот не стирать, а оставить `loaded=false, watched` | coff_loader.cpp:1639-1690, 914, 1752-1754 (ABI-10) | medium / S |

### 2.3 Корутины и молчаливая потеря логики

```cpp
// fn/result.hpp, fn/option.hpp — корутины строго синхронные
template <class A> requires (!IsFnOption<std::remove_cvref_t<A>> &&
                             !IsFnResult<std::remove_cvref_t<A>> &&
                             !IsFnErrValue<std::remove_cvref_t<A>>)
void await_transform(A&&) = delete; // "fn::Option/Result coroutines are synchronous; use dota::Task"
// FromCoro: ветка Unsettled -> PanicAbort, а не Ok / E{}
```

| # | Что | Доказательство | Эффект / цена |
|---|---|---|---|
| P0-11 | Сделать `await_transform` удалённым для любых awaitable, кроме Option/Result. В `FromCoro` при `Unsettled` вызывать panic. Добавить негативную фикстуру в `tools/refgate/negatives/` | result.hpp:411-417, 445-447, 822-828, 846-848; option.hpp:79-122; async.hpp:304-313 (V-F-01) | high / S |
| P0-12 | Точка кастомизации `fn::ErrorTraits<E>{ EmptyOption(); OutOfMemory(); }`. Если специализации нет, это ошибка компиляции. Добавить `Option::OkOr(E)` и `OkOrElse(F)`. В `CastError` и `OrderError` добавить явные `EmptyOption` и `Internal` | result.hpp:137-146, 299-310; cast_types.hpp:44-45; orders.hpp:106-107 (V-F-02, П10) | medium / S |
| P0-13 | `CanUpgrade`: сравнивать с `Level() < MaxLevel()`, где MaxLevel берётся из schema `m_iMaxLevel`, а при отсутствии из `db::FindAbility(kId)->max_level`. `IsRanged` определять только по AttackCapability | core_entities.hpp:162-174; game_database.gen.hpp:93, 2244, 2515; entities.hpp:2437-2440 (D-F05) | high / S |

### 2.4 UB в fn:: (дешёвые точечные фиксы)

| # | Что | Доказательство | Эффект / цена |
|---|---|---|---|
| P0-14 | Ввести `Vec::GrowAndEmplace`: выделить `next`, сконструировать `next[size_]` из args, затем перенести старые элементы и освободить буфер | vec.hpp:38-47, 131-138 (C-F-01, B-F4) | medium / S |
| P0-15 | Удалить `enable_borrowed_range<fn::Vec>`. Добавить `static_assert(!borrowed_range<Vec<int>>)` | vec.hpp:20, 407-410; arena_soa.hpp:88; query.hpp:305 (C-F-02) | medium / S |
| P0-16 | `ScratchVec`: вызывать `SaveWatermark` **до** первого `Arena_Alloc`. Тест: `UsedBytes()` до и после совпадают | scratch.hpp:57-59, 129-139; tests:5372-5381 (C-F-03) | medium / S |
| P0-17 | `operator<<(float/double)` направить в `AppendFloatFmt`. `AppendFloat` удалить или сделать обёрткой. NaN/inf печатать как `nan`/`inf`. `FormatFloat` считать в double, знак ставить только при ненулевом результате | strbuf.hpp:27-63, 127-145, 173-174 (C-F-07, CRT-09) | medium / S |
| P0-18 | Хэш ключей: для не-integral/enum `K` требовать `has_unique_object_representations_v<K>` или ADL-хук `FnHash(const K&)`. Для float нормализовать −0. Это касается и `FlatMap::HashKey`, и `fn::HashValue`, и `FixedSet`/`FixedMap` | flat_map.hpp:30-44, 81, 266; hash.hpp:63-78; fixed.hpp:42-58 (C-F-09, V-F-11, B-F4) | medium / S |
| P0-19 | `PanicAbort`: заменить `for(;;){}` на `__debugbreak(); __fastfail(FAST_FAIL_FATAL_APP_EXIT);`. Пометить `CrtApi::Panic` как `[[noreturn]]` | crt.hpp:26, 32-37; runtime_bind.hpp:67 (CRT-06, C-F-06) | low / S |

### 2.5 Параллелизм

| # | Что | Доказательство | Эффект / цена |
|---|---|---|---|
| P0-20 | `MapReduce`/`par_reduce`: каждый батч стартует с первого элемента, `init` применяется один раз. Тест: init=7, n=200, min_batch=8, результат пула совпадает с последовательным | parallel.hpp:67, 91, 264-289, 455-475, 797 (V-F-06) | medium / S |
| P0-21 | `par::scope` не возвращается, пока хоть одно тело выполняется. Таймаут действует только на ещё не стартовавшие тела, возврат `Result<void, ScopeError>`. `owner_` либо задействовать, либо удалить | task.hpp:15-17, 238-244, 257, 278, 285-295; exec.hpp:1340-1344 (V-F-07) | medium / M |
| P0-22 | `speculate`: заводить собственные `StopSource stops[kN]` на стеке. Перед каждой волной проверять `snap.IsExpired()`. `SnapshotView` сделать move-only | speculate.hpp:73-104, 139-147, 275-280; snapshot.hpp:44-86 (V-F-09) | medium / S |

### 2.6 Инварианты AGENTS.md

| # | Что | Доказательство | Эффект / цена |
|---|---|---|---|
| P0-23 | Удалить `FN_ONCE_EVERY`/`NX_ONCE_EVERY`/`FN_CAT` (вызовов нет), замена: член `fn::Interval`. В `Sleeper`/`Every` зажимать interval ≤ 0 до одного тика и делать Reset при откате времени. Перевести на один источник времени (`GameTime`) | sleeper.hpp:17-37, 45-74; script.hpp:228, 239-252 (V-F-10, D-F09, D-F10, B-F6) | medium / S |
| P0-24 | Fingerprint ABI через существующий X-реестр, без новых макросов (эскиз ниже) | abi_autogen.hpp:9; bridge_def.hpp, 10 коммитов без bump (B-F7, ABI-01) | high / S |
| P0-25 | `CObject`: удалить `mod_`, module scope передавать параметром schema-verb'ов (G-L-04). Добавить `static_assert` на 8 байт и тривиальное копирование для всех обёрток, включая generated. Удалить мёртвую ветку `sz >= sizeof(CEntity)` | entities.hpp:120-123, 141; menu_and_callbacks.hpp:963, 979; tick.cpp:813-818 (D-F04) | high / M |

```cpp
// detail/abi_fingerprint.hpp — строится тем же DOTA_SDK_API_TABLE(X)
#define X(ret, name, args) #ret #name #args "\n"
inline constexpr std::string_view kApiTableText = DOTA_SDK_API_TABLE(X);
#undef X
inline constexpr uint64_t kApiTableFingerprint = fn::Fnv1a64(kApiTableText);
inline constexpr struct { uint32_t ver; uint64_t hash; } kApiPin{0x0011'0000u, 0x...ull};
static_assert(kApiPin.ver == kCurrentApiVersion && kApiTableFingerprint == kApiPin.hash,
  "DOTA_SDK_API_TABLE changed: bump kCurrentApiVersion and update kApiPin");
```

`X` здесь — уже разрешённый локальный параметр реестра, нового пользовательского макроса это не вводит. В файле с fingerprint допускается `#define X/#undef X`; G11 должен держать такое исключение в allowlist.

---

## 3. Дорожная карта

### P1: каркас гейтов и удаление дубликатов (после P0, 2–4 недели)

#### Трек «Сборка, гейты, тесты» (идёт первым, на него опираются остальные треки)
| ID | Что | Доказательство | Эффект / цена | Зависит от |
|---|---|---|---|---|
| P1-B1 | `just ci-light`: refgate + fn-budget + гигиена. `just ci-heavy`: ci-light + сборка + COFF-аудит + тесты + codegen-rs-check + orders/convars/concommands + coverage. `verify = ci-heavy`. Self-hosted Windows runner: light на каждый push, heavy на PR в master | justfile:222-226, 307, 376, 418, 439, 484, 528, 559, 587, 621; porting-friction.md:8; pain-registry.md:158-162 (B-F1) | high / M | — |
| P1-B2 | refgate **G11**: function-like `#define` в `sdk/include/{dota,fn,sdk}` и `plugins/` вне allowlist (`DOTA_SDK_API_TABLE`, `DOTA_GEN_API_FIELD`, `FN_ASSERT`, экспортные атрибуты, `DOTA_SCRIPT`/`DOTA_DECLARE_PLUGIN`). **G12**: `try{`, `catch(`, `throw`, `typeid`, `dynamic_cast`. Обоим нужны негативные фикстуры. Дублирующий regex в verify удалить | refgate.py:32-37, 208-260; verify:103-118, 377 (B-F6, D-F10) | medium / S | P0-23, P1-D4 |
| P1-B3 | Таблица сьютов `struct Suite{name, run}` прогоняет все сьюты (без `&&`), печатает сводку pass/fail/skip, поддерживает `--filter`/`--list`. SKIP без `--allow-skip` считается FAIL | tests:164-170, 11777-11850, 8382-8385 (B-F3, П1-8) | medium / M | — |
| P1-B4 | Раннер принимает `--artifacts <json>` из `buck2 build --show-full-json-output`. `FindArtifactFallback` удалить, отсутствие артефакта считается FAIL. verify и `just test` используют одну функцию запуска | verify:28-35, 438-450; tests:330-361, 400-418, 11788-11815 (B-F2) | medium / S | P1-B3 |
| P1-B5 | `//sdk:fn` (glob `include/fn/**`) и `//tests:fn_unit` без хоста: `fn::InitCrt(&kMallocCrt)`, тип `Tracked` со счётчиками ctor/move/dtor, варианты `/fsanitize=address` и COFF-флаги. Дифференциальный property-тест против `std::vector`/`unordered_map`, только в tests | bzl/BUCK без fsanitize (B-F4) | high / M | P1-B9 |
| P1-B6 | Тесты контракта моста: (1) golden-файл порядка имён реестра; (2) для каждого cap-бита проверка, что строки этого бита равны nullptr; (3) неверная `cb.api_version` отклоняется всеми тремя загрузчиками; (4) после выгрузки провайдера `Service_Query == nullptr` | tests:8899, 2543-2603 (ABI-13) | medium / S | P0-4, P0-5, P0-6, P0-24 |
| P1-B7 | Один аудитор `.obj`: Python вызывает `FentanylCoffAuditBuffer` через ctypes или `//tools:coff_audit.exe`. Белый список вынести в `coff_externals.inc` с `// clang-format off`. Негативные фикстуры: throw/try, `_Init_thread_header`, `__declspec(thread)`, /GS, LoadLibraryA, паника в первой функции, `alignas(64)`, weak external, RWX `.data`, двойной QuotaFree, `new(std::nothrow)`. Load/Unload всех `all_plugins_coff` | verify:227-229, 248-344; coff_loader.cpp:131-133, 149-306 (CRT-15, B-F11) | medium / M | P0-1..3 |
| P1-B8 | Матрица заголовков `dota_header_matrix()`: каждый `.hpp` в своём TU собирается под DLL- и COFF-флагами с `/W4 /WX /permissive-`. Тест-exe собирать с `DOTA_DLL_PREPROCESSOR_FLAGS`. Явные инстанцирования fn в COFF-TU | ~27 из 505 заголовков не компилируются нигде (scoped_subs.hpp и др.); tests/BUCK:17-25 (B-F5) | medium / M | P1-B1 |
| P1-B9 | `sdk/BUCK`: удалить мёртвые `nx_stl`/`fentanyl_stl`. Разделить на `fentanyl_sdk_core` для COFF (без internal-sdk) и `fentanyl_sdk_direct` | sdk/BUCK:3-11, 30; dota_rules.bzl:58-60 (B-F12) | low / S | — |

#### Трек «fn:: контейнеры»
| ID | Что | Доказательство | Эффект / цена | Зависит от |
|---|---|---|---|---|
| P1-C1 | **Удалить** `sdk::Vector`/`QuotaAllocator`/`FrameScratchAllocator`, оставить `template<class T,size_t N=16,class P=fn::QuotaPolicy> using Vector = fn::Vec<T,N,P>;`. Тест :847-851 переписать | foundation.hpp:54-127, 197-200, 267-272 (C-F-12, D-F11) | low / S | P1-C3 (RemoveSwap) |
| P1-C2 | `Vec::Sort` заменить вызовом `fn::Sort(AsMutSpan(), cmp)`. В `algo`: при n > 64 использовать буфер `ScratchAllocSpan<T>(n/2)` и слияние за O(n log n), иначе SymMerge. У `inline_buf_` убрать `{}` | vec.hpp:20-21, 237-311; algo.hpp:56-112; parallel.hpp:572-594 (C-F-13, V-F-13) | low / S | — |
| P1-C3 | Добавить в `Vec`: `Data()`, `Capacity()`, `Erase(i)`, `RemoveSwap(i)`, `Insert`, `Resize`, `Extend(span)`, конвертирующий `explicit Vec(const Vec<T,N2,P2>&)`. Параметры `Filter/Map/Take<OutN=16, OutP=ScratchPolicy>` | vec.hpp:62-76, 158-165, 229, 333, 342 (C-F-11) | low / S | — |

#### Трек «CRT-слой»
| ID | Что | Доказательство | Эффект / цена | Зависит от |
|---|---|---|---|---|
| P1-R1 | COFF-флаги: `/Zc:threadSafeInit-`, `-D_USE_STD_VECTOR_ALGORITHMS=0`. Sentinel'ы `__std_*` удалить. `AtexitStub` заменить на per-module список, который выполняется после OnUnload под SEH. Для `_Init_thread_*` выдавать понятное сообщение | coff_loader.cpp:32, 235-257, 297; dota_rules.bzl:18-44 (CRT-05) | medium / S | P1-B7 |
| P1-R2 | `operator new` в COFF: без `inline`. При OOM бросающие перегрузки вызывают `PanicAbort`, а не возвращают nullptr. Добавить nothrow и aligned-nothrow перегрузки. На хосте `CoffOpNewAligned(sz, al)` и `??_U/??_V align_val_t` | abi_autogen.hpp:126-175; coff_loader.cpp:70, 265-284 (CRT-04, ABI-02) | medium / S | P0-19 |
| P1-R3 | Свести CRT-таблицы: из `fn::CrtApi` удалить мёртвые Sin/Cos/Sqrt/Atan2 (через bump реестра). `HostRuntimeTable` сделать алиасом. `IsStdOptional`/`AndThenTraits` перенести, `<optional>` из crt.hpp убрать. **Поле size/version в CrtApi не добавлять**: это структура внутри плагина, а не ABI | crt.hpp:5, 21-24, 39-56; foundation.hpp:17-25; runtime_bind.hpp:44-67 (CRT-08, G-F-01) | low / M | P1-C1 |
| P1-R4 | Один аллокатор фреймов `fn::detail::FrameAlloc/FrameFree` с единым заголовком. Пул занимается через атомарную bitmask (`_InterlockedCompareExchange16`). `BoundScratchAlloc` без `Arena_Alloc` возвращает nullptr, а не память из Quota с kind=Scratch | mem.hpp:58-134; async.hpp:44-138; exec.hpp:918-955; runtime_bind.hpp:35-38 (V-F-05, CRT-13) | medium / M | — |
| P1-R5 | Часы: дописать в конец реестра `X(uint64_t, Clock_GetMonotonicNs, ())`, реализация через QPC без мьютекса. `CrtApi::NanoTime` → `MonotonicNs` (uint64). Общий `detail::SpinUntil(pred, Duration)`: часы опрашиваются раз в 256–1024 итерации, backoff, затем `Jobs_YieldNow` (G-J-01) | abi_core.cpp:76-84; runtime_bind.hpp:12-14, 58; exec.hpp:1091-1099, 1229-1240; task.hpp:94-104, 223-231 (V-F-08, ABI-11) | medium / S | P0-24 |

#### Трек «ABI мост»
| ID | Что | Доказательство | Эффект / цена | Зависит от |
|---|---|---|---|---|
| P1-A1 | Заголовок таблицы `struct ApiHeader{ uint16_t major, minor; uint32_t size; uint64_t layout_hash; }`. Дописывание в конец означает minor++, всё остальное major++. Плагин принимает таблицу при `major==kMajor && size >= sizeof(собранной)`. `template<auto M> bool Has()` проверяет через offsetof | abi_autogen.hpp:9-16; menu_and_callbacks.hpp:1620; coff_loader.cpp:1413 (ABI-01) | medium / M | P0-24, P1-B6 |
| P1-A2 | Механизм tombstone: строка реестра остаётся, хост отвечает `Deprecated<ret>` (лог один раз и значение по умолчанию). SDK-обёртки помечаются `[[deprecated]]`, refgate запрещает новые обращения. Кандидаты: `Mem_Cpy`, `Mem_Set`, `Schema_ResolveOffset`, `Crt_SetQuotaLimitBytes`, строковые близнецы (G-L-03). Порядок ордеров сводится к `Orders_SubmitTagged`. `Sim_*` возвращает `valid=false` | bridge_def.hpp:12, 14, 26, 386; abi_services.cpp:319-329; abi_autogen.hpp:31-120; sdk/traits.hpp:41, 128, 140 (ABI-08) | medium / M | P1-A1 |
| P1-A3 | `MenuWidgetKind` (enum class) и общий `MenuWidgetInitAbi{size, kind, union}` в `dota/abi/menu_abi.hpp`. Хост проверяет `size`, учитывает min/max, а не только def | abi_services.cpp:785-801; menu_and_callbacks.hpp:530-573 (ABI-06) | medium / S | P1-A1 (major) |

#### Трек «fn:: словарные типы и корутины»
| ID | Что | Доказательство | Эффект / цена | Зависит от |
|---|---|---|---|---|
| P1-V1 | `AndThen` через `requires`: callable обязан возвращать `Option<U>`, иначе `static_assert("use Map")`. Живых вызовов нет, поэтому миграция бесплатна | option.hpp:266-297 (V-F-03) | low / S | — |
| P1-V2 | `class [[nodiscard]] Defer`. В `fn::Fn`: `alignas(max_align_t)`, `static_assert(alignof)`, move, вызов через non-const. Добавить `fn::FnRef<R(Args...)>` и перевести на него events.hpp | fn.hpp:22-48; defer.hpp:11-17; events.hpp:204, 299, 312, 329 (V-F-14) | low / S | — |

#### Трек «Доменный dota:: API»
| ID | Что | Доказательство | Эффект / цена | Зависит от |
|---|---|---|---|---|
| P1-D1 | `Timestamp`: добавить `constexpr bool operator==(const Timestamp&) const = default;`. У `GameTime` ctor от float сделать explicit, `operator float` перевести в `[[deprecated]]`, затем удалить. `Duration` и `GameDur` свести в один тип. Concept-тесты `equality_comparable/totally_ordered/!is_convertible<GameTime,float>` | spaces_types.hpp:44-51, 86-111; units.hpp:43, 59 (D-F01) | medium / S | — |
| P1-D2 | `Health`/`Gold` сравниваются только с точным целым, перегрузка с float удалена. `Mana ± float` убрать. Негативный requires-тест на `Health{} > 0.5f` | units.hpp:141-144, 170-171, 259-260 (D-F02) | low / S | P1-D1 |
| P1-D3 | Генерировать `kIs*` из AbilitySpec (`db::Spec<kId>().is_stun_or_disable`), скрейп в abilities.rs удалить. Generic-алиасы генерировать только при однозначном ключе, не относящемся к scepter/facet. Гейт: доля true больше 0, совпадение с AbilitySpec | abilities.rs:317-323; lion.gen.hpp:35-38, 137; game_database.gen.hpp:3175 (D-F06, G-T-02) | medium / M | P2-B2 |
| P1-D4 | Убрать остальные макросы §5: `DOTA_ZONE_*` заменить на `profiler::ScopedZone z{std::source_location::current()}`, `SDK_ENSURE` на `FN_ASSERT`, `DOTA_NPC_SCHEMA_READ` на шаблон `ReadNpc<T, Member, Id>`, `DOTA_ITEM_COMMON_METHODS` на CRTP `ItemCommon<D>`. `nx::` в `dota/*.hpp` заменить на `fn::` (22 вхождения) | profiler.hpp:65-72; foundation.hpp:46; entities.hpp:2409-2430, 2742; core_entities.hpp:491; query.hpp:24 (D-F10, D-F11) | medium / S | P0-23 |
| P1-D5 | Удалить мёртвые `sdk/dota.hpp, core, rx, async, ui` (0 includer'ов). `foundation.hpp` сократить до `namespace sdk { using namespace ::dota; namespace fn = ::fn; }` | sdk/dota.hpp:35-260 (D-F11) | low / S | P1-C1 |

### P2: эргономика, перф горячего пути, честность данных

| ID | Трек | Что | Доказательство | Эффект / цена | Зависит от |
|---|---|---|---|---|---|
| P2-C1 | контейнеры | Безпаниковый OOM: `MemPolicy::TryAlloc`, `Vec::TryReserve/TryEmplace/TryPush`, `FlatMap::TryInsert -> Result<V*, AllocError>`. `Push` выражается как Try + `FN_ASSERT`. Одна модель OOM вместо трёх | mem.hpp:15-33; scratch.hpp:150-174; fixed.hpp:95, 388 (C-F-06) | medium / M | P0-14 |
| P2-C2 | контейнеры | Поколение арены: дописать в конец `X(uint32_t, Arena_Generation, ())`. Vec с ScratchPolicy и ScratchVec в debug проверяют `gen_`. CI-гейт на `TempVec<` в членах классов в `plugins/`. Добавить запись в pain-registry: «lifetime арены» | scratch.hpp:7-9, 108-117; mem.hpp:28-36; arena_soa.hpp:49-52 (C-F-05) | medium / M | P0-16, P1-A1 |
| P2-C3 | контейнеры | `FlatMap`: move, swap, `TryEmplace(K&&)`, `Erase(Iterator)`, гетерогенный Find. `Fixed*`: begin/end, `ForEach`, `EraseIf`. `static_assert(is_nothrow_move_constructible_v<FlatMap<int,int>>)` | flat_map.hpp:95-97, 192-198; fixed.hpp:66-67, 258-259, 379-380, 469-470 (C-F-10) | low / M | P0-18 |
| P2-C4 | контейнеры | `ParseKvOrJson(sv, max_depth=64) -> Result<const KvNode*, KvError>`, `kids` в ScratchVec, `AsInt/AsFloat` через `ParseInt64/ParseFloat` | scratch_kv.hpp:30-42, 107-147; str.hpp:304, 337 (C-F-08) | low / S | P2-C1 |
| P2-V1 | словарные | Условно тривиальные special members (P0848) у `Option/Result/Variant`. `static_assert(is_trivially_copyable_v<Option<dota::CHero>>)`. Позже: niche для Handle, `sizeof == 8` | option.hpp:172-204; result.hpp:223-259; variant.hpp:304-344 (V-F-04) | low / S | P0-25 |
| P2-V2 | словарные | `Match`: сохранять ссылочный Ret, если все ветки совпадают по типу. Добавить `Match<R>`, строгий `MatchExact` с `ConvertsTo<Ts>`, `fn::Otherwise`, диагностику по индексу | variant.hpp:154, 163, 224-248 (V-F-12) | low / M | — |
| P2-V3 | словарные | `Pcg32`: полный Lemire с отбраковкой, `NextFloat < hi`, `Fork(lane)` для детерминированных подпотоков par | rand.hpp:56-80 (V-F-15) | low / S | — |
| P2-R1 | CRT | `StrBuf::Format`: `static_assert`, что аргументы только скаляры и указатели (S). Затем `fn::AppendFmt(buf, "{} hp", hp)` с consteval-разбором и ADL-хуком `FnFormat` для единиц (M) по согласованию с G-F-02. Флаг `Truncated()`, `static_assert(InlineCap > 0)` | strbuf.hpp:87-158; abi_core.cpp:402-413 (CRT-10, C-F-14) | medium / M | P0-17 |
| P2-R2 | CRT | `ParseFloat`: до 19 значащих цифр в uint64, таблица степеней 10, underflow даёт 0, NaN считается ошибкой | str.hpp:150-213 (CRT-11) | low / S | — |
| P2-R3 | CRT | Квота с заголовком `QuotaHdr{magic,size,env_id}`, атомарный учёт, без `unordered_map`. Это окончательно закрывает CRT-01 | tick.cpp:913-977 (CRT-07) | low / M | P0-1 |
| P2-R4 | CRT | Загрузчик учитывает `IMAGE_SCN_ALIGN_*` (отклонять при > 4096). Аудит обрабатывает `WEAK_EXTERNAL` так же, как маппер | coff_loader.cpp:558-580, 1022-1036, 1116-1161 (CRT-14) | low / S | P1-B7 |
| P2-A1 | ABI | Канал ошибок: дописать `X(dota::ApiStatus, Api_LastStatus, ())` (thread_local). SDK отдаёт `fn::Result<T, ApiErr>` для Net/Order/Service/Menu | abi_core.cpp:296-313; omni_pillars.inl:314, 327, 393; abi_services.cpp:1325-1331 (ABI-09) | medium / M | P1-A1 |
| P2-A2 | ABI | Коллекции через `size_t X(T* out, size_t cap)`: `Heroes_CopyAll`, `GridNav_BuildPathInto`, `Nav_FindSafePathInto`, `ConVar_CopyString`, `Schema_CopyNetTableString`. Старые verb'ы в tombstone. Пока они живы, `FN_ASSERT(Jobs_IsMainThread())` | abi_entities.cpp:610-612; tick.cpp:91, 247; schema_bridge.cpp:295-309 (ABI-07) | medium / M | P1-A2 |
| P2-A3 | ABI | EventBus: неизменяемый per-topic массив с epoch-RCU, Publish без аллокаций, liveness проверяется не на dispatch, а при выгрузке через ожидание epoch (закрывает остаток ABI-03). `EnsureManualMapTls` только при непустом manual-map | schema_bridge.cpp:705-760; coff_loader.cpp:637-647, 1776-1801 (ABI-12, ABI-03) | medium / M | P0-7, P0-9 |
| P2-D1 | dota | Правило: геттер возвращает strong type. `CAbility::Cooldown/ManaCost/CastRange` и `CNPC::Mana/Health` возвращают типы так же, как `CAbilityBase`. Новый тип `Ratio`, `HealthPct` → `HealthRatio()`. Методы, затеняющие имена типов, переименовать | entities.hpp:566, 583, 592-597, 1024-1050, 1520, 1620-1627; core_entities.hpp:179-209 (D-F03, G-S-02) | medium / M | P1-D1 |
| P2-D2 | dota | Политика чтения: `TryX() -> fn::Option<T>` плюс `X()` с цепочкой live → `ReadSpecial` → db, реализованной один раз в `CAbilityBase`. В tinker_brain удалить `k*Fallback`. refgate G6c: в `plugins/` запрещены числовые `static constexpr` таблицы с единицами | tinker_brain.cpp:30-42, 233-236, 297, 359-361; core_entities.hpp:219-226 (D-F07, П10) | medium / M | P2-D1 |
| P2-D3 | dota | `struct CombatTuning { static constexpr Duration kMinAttackInterval…; }` передаётся параметром. Неизвестную скорость брать из `db::FindHero().move_speed`. Гейт G13 на литералы механики в `sdk/include/dota` (кроме generated/detail) с allowlist | combat.hpp:46, 57, 64, 148, 187; channel_state.hpp:67-68; refgate.py:258 (D-F13) | low / M | P1-B2 |

### P3: структурное (время сборки, паритет кодогена)

| ID | Трек | Что | Доказательство | Эффект / цена | Зависит от |
|---|---|---|---|---|---|
| P3-B1 | сборка | Тонкий `script.hpp`: entities, units, query, orders, menu, `DOTA_SCRIPT`. `omni.hpp` подключается опционально. `all_heroes`/`abilities`/`items` umbrella не включаются, герой подключается по месту. Разбить `schema_fields.gen.hpp` (4.8 МБ) по классам. Два PCH (DLL и COFF). Бюджет: preprocessed `first_script.cpp` ≤ 4 МБ, замер `/d1reportTime` | script.hpp:220; omni.hpp:3-70; entities.hpp:5-10; build-optimization.md:29-48; dota_rules.bzl:68-96 (D-F12, B-F9) | medium / L | P1-B8 |
| P3-B2 | сборка | `just gen-parity`: табличный рендер во временный каталог, `git diff --no-index --exit-code`, повторный рендер для проверки детерминизма. IR-снапшоты коммитятся, чтобы не зависеть от VPK (П1-8). Маркер в шапках заменить на `codegen-rs --emit X`, проверять существование пути. Обновить G-T-01 в sdk_ideal_gap.md | justfile:282-302, ~604-609; buffs.rs:436; 348–361 шапка на удалённый генератор; sdk_ideal_gap.md:58 (B-F8, D-F14, G-L-05) | medium / M | P1-B1 |
| P3-C1 | CRT | JsonWriter: битсет глубины 64, `ok()`, double без сужения до float, NaN → `null`. **Только если G-F-02 решит оставить его в плагинном рантайме**, иначе чинить при переносе в host | str.hpp:440-497 (C-F-14, CRT-12, G-F-02) | low / S | решение по G-F-02 |

---

## 4. Чего НЕ делать

- **Не вводить макросы взамен удаляемых.** Не нужны «улучшенный `FN_ONCE_EVERY`», `FN_DEFER`, `FN_TRY`. Замены уже есть: `fn::Interval`, `fn::Defer` (с `[[nodiscard]]`), `co_await` поверх Option/Result, `std::source_location`. Единственное исключение — локальный `X` внутри реестра.
- **Не чинить дубликаты дважды.** `sdk::Vector`, `HostRuntimeTable` и вторую сортировку удалить или заменить алиасом до исправления багов в них. `sdk::` и `nx::` не должны содержать реализаций.
- **Не вставлять и не переставлять строки в середине `DOTA_SDK_API_TABLE`.** Только дописывать в конец, плюс bump, плюс обновление `kApiPin`. Устаревшее помечать tombstone, а не удалять.
- **Не добавлять поле size/version в `fn::CrtApi`.** Это не ABI. ABI-граница — `CoreApiTable`.
- **Не делать корутины Option/Result асинхронными** и не превращать `Unsettled` в Ok или `E{}`. Для ожиданий есть `dota::Task`.
- **Не возвращать `E{}`, 0 или `RawRet{}` как признак отсутствия данных** (П10). Использовать `fn::Option`, `ErrorTraits`, `OkOr`.
- **Не полагаться на страховку хоста** (тихий sweep подписок) как на замену RAII плагина. Утечка должна быть видна в тестах.
- **Не использовать `std::vector`/`std::unordered_map` в `sdk/include` и `plugins`**, даже ради теста. Дифференциальные тесты против std живут только в `tests/fn_unit`.
- **Не исправлять OOM исключениями** и не возвращать nullptr из бросающего `operator new`. Использовать Try*-API или `PanicAbort`/`__fastfail`.
- **Не держать таблицы игровых данных в плагинах** (`k*Fallback`) и магические числа в SDK-эвристиках. Источник — schema или db, тюнинг — через `static constexpr`-структуры.
- **Не открывать internal-sdk в графе зависимостей COFF-цели** и не использовать сырые смещения.
- **Не ремонтировать JsonWriter в fn**, пока G-F-02 не решён.

---

## 5. Метрики готовности

| Область | Критерий: гейт или тест |
|---|---|
| CI | `just ci-light` на каждый push и `just ci-heavy` на PR зелёные. `verify` вызывает `ci-heavy`. Ни один гейт-рецепт не остаётся «сиротой» (проверяется скриптом по justfile) |
| Макросы и исключения | refgate G11/G12 зелёные на дереве, негативные фикстуры краснеют. `grep '#define \w+\('` вне allowlist даёт 0 |
| ABI | `static_assert(kApiTableFingerprint == kApiPin.hash)` проходит. Тест golden порядка реестра. Тест: для каждого cap-бита строки равны nullptr. Подделанная `api_version` отклоняется тремя загрузчиками. После выгрузки провайдера `Service_Query == nullptr` |
| Выгрузка | `FentanylDebug_LastUnloadLeaks() == 0` после каждого lifecycle-сьюта. DLL-плагин с 200 хуками: reload и Publish проходят без AV. Тест на межпоточную выгрузку при спящем callback |
| Загрузчик | Фикстуры: паника в первой функции ловится `__except`. `VirtualQuery(.data)` не EXECUTE. Двойной `QuotaFree` не портит кучу (`HeapValidate`). `alignas(64)` выровнен. weak external даёт одинаковый вердикт у аудита и маппера. Python и C++ аудиторы выдают одинаковые вердикты, потому что источник один |
| fn UB | `//tests:fn_unit` под ASan: `v.Push(v[0])` на границе ёмкости (inline и heap), баланс `Tracked` = 0, `ranges::find(EnemyHeroes(), h)` даёт `dangling`, `ScratchVec(1000)` возвращает `UsedBytes`, `StrBuf << NaN` даёт `"nan"`, `0.29f` даёт `"0.29"`, ключ с паддингом и мусором находится, `FlatMap<struct с паддингом>` без хешера не компилируется |
| Корутины | Негативная фикстура: `co_await WaitTicks` в `fn::Result` не компилируется. Пустой Option в `Result<_, CastError>` без `ErrorTraits` не компилируется. 10 000 Result-корутин без `Arena_Alloc` дают дельту квоты 0 |
| Параллелизм | `par_reduce(init=7)` пул == последовательный. `par::scope` с телом дольше таймаута возвращается после записи в стек. `speculate` два тика подряд не залипает на первом победителе. Двойной Release `SnapshotView` невозможен (move-only) |
| dota:: | `static_assert(sizeof(T)==8 && trivially_copyable && !polymorphic)` для всех обёрток и generated. Concept-тесты единиц. `CanUpgrade` на ульте L3 даёт false. `kIs*` совпадают с AbilitySpec для всех id, доля true больше 0. `Every`/`Sleeper` после 3000 → 0 даёт `Due()==true` |
| Матрица | Каждый из 505 заголовков компилируется отдельным TU в DLL и COFF. Тест-exe собран с `DOTA_BACKEND_DIRECT` |
| Сборка | preprocessed `first_script.cpp` ≤ 4 МБ (гейт). Время и пик памяти cl.exe до и после записаны в build-optimization.md. `-j` можно поднять выше 8 без C1060 |
| Кодоген | `just gen-parity` зелёный для abilities/items/heroes/buffs/schema. Повторный рендер побайтово равен первому. 0 шапок со ссылкой на несуществующий генератор |
| Документы | G-T-01 актуализирован. В pain-registry вместо «SAM-70 hook» стоит ссылка на `ci-heavy`. Добавлен П-класс «lifetime арены» |

---

Ничего не компилировал и не запускал. План собран из подтверждённых верификатором находок, их номера строк не перепроверял. Находку containers F-04 (квота при fallback в ScratchPolicy) исключил, потому что её отбросил верификатор.

Риски. Удаление `borrowed_range` (P0-15) и explicit у `GameTime` (P1-D1) могут сломать компиляцию существующих вызовов, их нужно найти сборкой. Смена сигнатур в ABI-06/P1-A3 и bump в P0-24 требуют одновременной пересборки хоста и всех плагинов.