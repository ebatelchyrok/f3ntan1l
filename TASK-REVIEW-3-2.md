# Ты — независимый ревьюер. Раунд 3. Код НЕ править.

Задача SAM-57: [2/8] Хост-пул: work stealing, 4–10 потоков, приоритеты, Jobs ABI v2 (ревью, часть 2/2)
Целевая ветка этого PR: `dev` (diff посчитан против неё).

## ⚠ ПОПРАВКА ВЛАДЕЛЬЦА (2026-12-06, обязательна, отменяет противоречащие места ниже)

**Никаких «фасадов» как идеологии SDK.** Владелец прямо отверг фасадный подход: толстые сгенерированные классы-обёртки, прячущие внутренности и сводящие разработку к уровню игрушки, — запрещены как целевая модель. Ниже по тексту слова «фасад/фасады» читать как отменённые; где задача строилась на них — действует эта поправка.

**Целевая модель — компромисс low-level ↔ нормальная разработка, три равноправных публичных слоя:**

1. **Low-level слой — первоклассный, не escape-hatch.** Прямой типизированный доступ ко всему: поля схемы (чтение/запись), verb'ы тонкой обёрткой 1:1, хэндлы и их внутренности, offset'ы и константы из GameIR, сырые структуры событий/сообщений, прямой order emission. Никаких capability-стен и «detail:: за замком» для автора плагина внутри его песочницы: COFF-контракт и безопасность хоста остаются, но API ничего не прячет. Автор может сделать вручную всё, что делает любой верхний слой.
2. **Core-слой нормальной разработки.** Тонкие прозрачные доменные типы и методы: каждый метод — обозримая обёртка над low-level (видно, во что разворачивается; ноль скрытых аллокаций, скрытого состояния и магии), сильные типы и генерируемые данные (enum'ы, ID, аксессоры полей как прямые get/set, спешлы как типизированные данные). Это удобство, а не опека: автор всегда может спуститься слоем ниже в той же строке логики.
3. **High-level помощники — строго opt-in.** Query-цепочки, комбо-примитивы, симуляция, humanizer и т.п. — сахар поверх, никогда не единственный путь. Любая операция верхнего слоя обязана быть разложимой: документация показывает её low-level эквивалент.

**Критерий приёмки по слоям:** эталонный скрипт можно написать (а) целиком на low-level, (б) целиком на core, (в) смесью — без костылей и без борьбы с API в каждом случае.

---

## Цель

Главная хост-библиотека поднимает единый work-stealing пул, через который работает весь параллелизм плагинов. Дизайн — глава 6.1 (+ 6.4, 6.7-М4) целевого документа ([SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn)). Расширяет [SAM-36](https://linear.app/samariums/issue/SAM-36/sdk-work-stealing-pul-i-jobs-abi-5-13-verbov).

## Работа

1. **Пул в хосте.** N воркеров настраивается хостом в диапазоне **4–10** (по умолчанию `min(hw_concurrency - 1, 8)`, но не ниже 4 и не выше 10; игровой поток в пул не входит). У каждого воркера — Chase-Lev deque: владелец push/pop с одного конца (LIFO — кэш-локальность, глубина fork-join), воры steal с противоположного (FIFO — крадётся самая крупная задача). Глобальная MPMC injector-очередь для задач извне пула (игровой поток, колбэки событий, другие модули). Выбор жертвы — random victim до K попыток, затем парковка на condvar с work-announcement, без спин-ожидания и thundering herd.
2. **Задача** — type-erased узел фиксированного размера: fn-ptr + inline-буфер состояния до 64 байт, owner-токен модуля, **приоритет**, stop-токен, дедлайн. Сверх буфера — аллокация из пула узлов хоста, не из квоты плагина. Через Jobs ABI ходят только opaque handle + thunk модуля; C++-объекты границу COFF не пересекают.
3. **Приоритеты / полосы (М4).** Три полосы: `Lane::Critical` (результат нужен в этом тике), `Lane::Default`, `Lane::Background` (исполняется только при пустых остальных, первая жертва отмены). Полоса — поле task_desc и свойство сендера в задачах \[3/8\]/\[5/8\].
4. **Jobs ABI v2:** к существующим 5 verb'ам добавить `Jobs_PoolInfo`, `Jobs_Spawn`, `Jobs_Join2` (rayon join: ожидающий воркер сам ворует и исполняет), `Jobs_ScopeEnter/ScopeExit` (structured scope модуля), `Jobs_YieldNow`, `Jobs_NowNs/Jobs_TickRemainingNs`, `Jobs_SnapshotAcquire/Release` (интерфейс; наполнение снапшота — задача \[5/8\]), `Jobs_LaneSubmit`. Итого Jobs-группа 13 verb'ов, capability `kCapJobs`. Открытый вопрос Р5 дизайна (отдельный `JobsApiTable*` vs рост `CoreApiTable`) решить до написания verb'ов и зафиксировать решением в комментарии issue.
5. **Гранулярность.** `Jobs_ParallelFor` остаётся быстрым путём: хост режет диапазоны адаптивно (стартовая эвристика по стоимости/числу сущностей), вор при краже диапазона делит его пополам (splitting); плагин задаёт только `min_batch`-подсказку.
6. **Unload/reload (6.4, Р7).** Reload = `request_stop` по owner-scope → дренирование задач модуля с таймаутом → unload. Диагностика in-flight: при таймауте хост называет scope и задачи, которые не остановились; «reload иногда просто не работает» без диагностики — не приёмка. После unload учёт задач модуля у хоста = 0.

## Критерии приёмки

* Бенчмарк-сьют пула: масштабирование SoA-батчей на 1/4/6/10 воркерах (кривая в PR), overhead spawn на задачу измерен.
* Тест: reload под нагрузкой пула не падает и не зависает; после unload задач модуля не остаётся.
* Тест полос: Background-задача не задерживает Critical при занятом пуле.
* Все 13 Jobs-verb'ов покрыты MockWorld-тестами; capability-фильтрация работает (без `kCapJobs` указатели занулены).

## Правила для автономного агента (общие для всех задач набора)

* Источник правды по дизайну — целевой документ SDK (777 строк, 13 глав), целиком залитый комментариями в [SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn), файл в репозитории владельца: `docs/` проекта и разборы референсов Umbrella / Melonity / Octarine (wrapper-master) / VScript. Перед работой прочитать релевантные главы целиком, не по оглавлению.
* Архитектура платформы НЕ пересматривается и альтернативы не предлагаются: C++-плагины → COFF → host loader/core → `CoreApiTable`; COFF-контракт как данность: без исключений, без RTTI, без TLS, whitelist externals, квота хипа 16 MiB на модуль, capability-фильтрация таблицы, hot reload. Игровой поток один; сырой ABI и хуки — host-only.
* Дисциплина кода — ponytail (full): наименьшее изменение, полностью решающее задачу; лестница YAGNI → stdlib/`fn::` → существующий механизм платформы → минимум кода. Никаких костылей и заглушек, возвращающих правдоподобные значения: платформа чего-то не умеет — тип это показывает (`Option` / `Result<_, NotProven>` / отсутствие capability).
* Перед работой проверить скиллы в `~/skills/` и следовать подходящим; если скилла под подзадачу нет — искать через мета-скиллы (find-skills / universal-skill-finder), проверять найденное перед установкой.
* Каждый PR: сборка + существующие сьюты зелёны, аудит `.obj` на externals вне whitelist, новые публичные методы — с тестами на MockWorld. Done ставит только владелец; итог задачи — PR + комментарий в issue с тем, что сделано, какими гейтами проверено и что осталось.
* Живая игра агенту недоступна: всё, что требует live-проверки, оформляется как MockWorld/офлайн-гейт + явный пункт «нужна живая проверка владельца» в комментарии, а не как тихая заглушка.

## Комментарии к задаче (включая поправки владельца — сверять diff и с ними)
### samariums · 2026-12-06
Ревью владельца (Muse, 2026-12-06, PR #18): REQUEST_CHANGES, задача возвращена в Todo. Блокеры: (1) Chase-Lev deque — буфер buf_ неатомарный, Steal/PushBottom/CountOwned дают data race/UB; слоты должны быть std::atomic<JobNode*> (relaxed). (2) ScopeExit после таймаута 10с отпускает живые задачи с ctx в память плагина — UAF при reload; нужен жёсткий отказ в unload до дренирования или quarantine. (3) ~Scope()/JoinAll — скрытый блок до 10с в деструкторе, противоречит соседнему dota::jobs::Scope. Плюс: зелёного CI у PR нет.

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер (поручение Олега: успешное — в мерж, остальное — в Todo). PR f3ntan1l #18: mergeable_state=clean, head cc64d60, НО последнее ревью бота — CHANGES_REQUESTED, CI-чеков 0. Блокеры ревью Muse: Chase-Lev deque (неатомарный буфер, data race/UB), ScopeExit после 10с отпускает живые задачи → UAF при reload. В мерж не идёт, доработать.


## Находки прошлых раундов
### Раунд 1
### Часть 1/3
VERDICT: REQUEST_CHANGES
[major] host/src/schema_bridge_internal.hpp:2099 — CancelByOwner дренирует задачи owner бессрочно (DrainOwner(timeout=0)) и пишет диагностику in-flight (LogInflightLocked, строка 2120) только после успешного дренирования: зависший owner без scope навсегда блокирует reload/unload без таймаута и без именования scope и задач, что прямо противоречит §6.4 Р7 (дренирование с таймаутом + диагностика). ScopeExit карантинит, owner-путь — нет.

### Часть 2/3
VERDICT: REQUEST_CHANGES
[major] host/src/schema_bridge_internal.hpp:2099 — CancelByOwner дренирует с timeout_ns=0 (бесконечно), а LogInflightLocked вызывается только после успешного дренирования (host/src/schema_bridge_internal.hpp:2119-2120), поэтому зависший reload висит молча навсегда без диагностики; требование «дренирование с таймаутом + именование scope/задач при таймауте» (§6.4, п.6) не выполнено на пути `UnloadAll → CancelJobsByOwner → CancelByOwner` (host/src/schema_bridge_tick.cpp:1010).
[minor] sdk/include/dota/detail/bridge_def.hpp:186 — сырой Jobs_ParallelFor не принимает `min_batch`-подсказку из п.5 (hint живёт только в `fn::par` поверх батчингом), плагин на low-level не может её задать.
[minor] tests/fentanyl_sdk_tests.cpp:12135 — кривая 1/4/6/10 и overhead только печатаются в stdout теста; артефакта с кривой в diff нет, пункт приёмки «кривая в PR» по diff не проверяется.
[minor] host/src/schema_bridge_internal.hpp:2193 — Shutdown принудительно CreditDone всем live-батчам: вызывающий ParallelFor может вернуться и разрушить стековый RangeBatch, пока воркеры ещё исполняют разрезы на нём (UAF-окно teardown-пути).

### Часть 3/3
VERDICT: APPROVE

Всё три блокера прошлого ревью в дереве исправлены: [schema_bridge_internal.hpp](/home/muse/worktrees/SAM-57/host/src/schema_bridge_internal.hpp:581) slots `atomic<JobNode*>`, `CountOwned/CountScope` — атомарные load'ы, `ScopeExit` возвращает `false` с карантином (тест 8b), деструкторы `dota::jobs::Scope` и `fn::par::Scope` хост не трогают. Две ошибки компиляции автора (static_assert 104, in-place `JobScope`) тоже внесены. Критических и major-находок не нашёл, по существу пул соответствует задаче: Chase-Lev LIFO/FIFO, MPMC injector с тремя полосами, random victim + condvar без спина, `kCapJobs` глушит все 16 verb'ов. Остальное — minor и стиль:
[minor] tests/fentanyl_sdk_tests.cpp:12193 — assert `sdt < kRounds` (<1 нс/оп) зависит от скорости стенда, флакий в CI по построению
[minor] tests/fentanyl_sdk_tests.cpp:12050 — тест полос структурно хрупок (нить 40×50мс vs Critical); возможен flake на загруженной машине
[minor] host/src/dllmain.cpp:125 — `FentanylJobsSetWorkerCountForTest` (N=1) экспортирован в продовый бинарь рядом с продовым SetWorkerCount; тестовый крюк в релизе
[minor] host/src/schema_bridge_internal.hpp:2268 — `PoolInfo` как сайд-эффект стартует пул (`EnsureStartedLocked`), чтение состояния создаёт потоки
[minor] host/src/schema_bridge_internal.hpp:2367 — `ScopeExit` на неизвестный scope возвращает

### Раунд 2
Ревьюер сам выбрал, что читать: 16 из 16 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/2
VERDICT: REQUEST_CHANGES
[major] host/src/schema_bridge_internal.hpp:1241 — `TargetWorkerCountLocked()` возвращает `configured_workers_` только при 4–10, поэтому тестовый бейзлайн N=1 из `SetWorkerCountForTest()` молча подменяется `DefaultWorkerCount()` (≥4): пункт приёмки «кривая на 1/4/6/10» не выполним, а тест бенча `CHECK(pi.worker_count == n)` при N=1 обязан упасть.

### Часть 2/2
VERDICT: REQUEST_CHANGES
[major] [schema_bridge_internal.hpp:1241](/home/muse/worktrees/SAM-57/host/src/schema_bridge_internal.hpp:1241) + [schema_bridge_internal.hpp:1265](/home/muse/worktrees/SAM-57/host/src/schema_bridge_internal.hpp:1265) — `TargetWorkerCountLocked` игнорирует configured 1–3, поэтому `SetWorkerCountForTest(1)` не даёт N=1, бейзлайн 1/4/6/10 стартует не с 1 и тест падает на проверке числа воркеров.
[minor] [fentanyl_sdk_tests.cpp:12051](/home/muse/worktrees/SAM-57/tests/fentanyl_sdk_tests.cpp:12051) — тест полос остаётся структурно хрупким (40 фоновых задач по 50 мс против Critical); возможны флаки на загруженном стенде.
[minor] [dllmain.cpp:125](/home/muse/worktrees/SAM-57/host/src/dllmain.cpp:125) — тестовый крюк `FentanylJobsSetWorkerCountForTest` экспортирован в продовый бинарь без build-условности.
[minor] [schema_bridge_internal.hpp:2324](/home/muse/worktrees/SAM-57/host/src/schema_bridge_internal.hpp:2324) — `PoolInfo` стартует пул через `EnsureStartedLocked`, чтение состояния создаёт потоки.
[minor] [schema_bridge_internal.hpp:2423](/home/muse/worktrees/SAM-57/host/src/schema_bridge_internal.hpp:2423) — `ScopeExit` на неизвестный scope возвращает true, скрывая чужие/устаревшие id.

Проверь по текущему diff, что эти находки закрыты. НЕ поднимай заново то, что уже исправлено. REQUEST_CHANGES — только за по-прежнему открытые или новые critical/major.

## Diff этого PR (против базовой ветки)
```
 TASK-SURVEY-2.md                        |  138 +++
 docs/SDK-DESIGN-RU.md                   |    3 +-
 host/include/host_core.hpp              |   23 +-
 host/src/coff_loader.cpp                |   55 +-
 host/src/dllmain.cpp                    |   16 +
 host/src/schema_bridge.cpp              |    3 +
 host/src/schema_bridge_abi_services.cpp |   65 +-
 host/src/schema_bridge_internal.hpp     | 1664 +++++++++++++++++++++++++++----
 host/src/schema_bridge_tick.cpp         |    9 +-
 sdk/include/dota/detail/abi_autogen.hpp |    5 +-
 sdk/include/dota/detail/bridge_def.hpp  |   27 +-
 sdk/include/dota/jobs.hpp               |  265 +++++
 sdk/include/dota/jobs_abi.hpp           |   68 ++
 sdk/include/dota/snapshot.hpp           |   16 +-
 sdk/include/fn/parallel.hpp             |   33 +-
 sdk/include/fn/task.hpp                 |   39 +-
 tests/fentanyl_sdk_tests.cpp            |  536 ++++++++++
 17 files changed, 2716 insertions(+), 249 deletions(-)

diff --git a/tests/fentanyl_sdk_tests.cpp b/tests/fentanyl_sdk_tests.cpp
index 43a16ce2..0675a945 100644
--- a/tests/fentanyl_sdk_tests.cpp
+++ b/tests/fentanyl_sdk_tests.cpp
@@ -38,6 +38,9 @@ struct HostBindings {
   uint64_t (*GetRenderCallCount)() = nullptr;
   void (*ResetRenderTelemetry)() = nullptr;
   uint64_t (*GetMainTickJobDrainCount)() = nullptr;
+  bool (*JobsSetWorkerCount)(uint32_t n) = nullptr;
+  bool (*JobsSetWorkerCountForTest)(uint32_t n) = nullptr;
+  void (*JobsRestartPool)() = nullptr;
 
   void (*MockReset)() = nullptr;
   void (*MockSetTime)(float game_time, float dota_time, int32_t game_state,
@@ -225,6 +228,11 @@ bool LoadHostBindings(const std::filesystem::path &host_dll_path,
                   h.ResetRenderTelemetry) &&
          BindProc(h.module, "FentanylGetMainTickJobDrainCount",
                   h.GetMainTickJobDrainCount) &&
+         BindProc(h.module, "FentanylJobsSetWorkerCount",
+                  h.JobsSetWorkerCount) &&
+         BindProc(h.module, "FentanylJobsSetWorkerCountForTest",
+                  h.JobsSetWorkerCountForTest) &&
+         BindProc(h.module, "FentanylJobsRestartPool", h.JobsRestartPool) &&
          BindProc(h.module, "FentanylMockReset", h.MockReset) &&
          BindProc(h.module, "FentanylMockSetTime", h.MockSetTime) &&
          BindProc(h.module, "FentanylMockSpawnUnit", h.MockSpawnUnit) &&
@@ -11746,6 +11754,533 @@ bool RunSuite40(const HostBindings &host,
   return true;
 }
 
+// ==================== SUITE 57: SAM-57 Jobs ABI v2 ====================
+// Хост-пул: work stealing, 4–10 воркеров, полосы, 14 логических вербов
+// (17 указателей), capability-фильтр kCapJobs.
+
+namespace suite57 {
+
+struct CountCtx {
+  std::atomic<int> *out = nullptr;
+};
+
+void CountThunk(void *ctx) noexcept {
+  auto *c = static_cast<CountCtx *>(ctx);
+  c->out->fetch_add(1, std::memory_order_acq_rel);
+}
+
+std::atomic<int> g_inline_seen{-1};
+
+void InlineThunk(void *p) noexcept {
+  int v = 0;
+  std::memcpy(&v, p, sizeof(v));
+  g_inline_seen.store(v, std::memory_order_release);
+}
+
+struct NestedCtx {
+  const dota::detail::CoreApiTable *api = nullptr;
+  std::atomic<int> *done = nullptr;
+};
+
+void NestedInnerThunk(void *ctx) noexcept {
+  static_cast<std::atomic<int> *>(ctx)->fetch_add(1, std::memory_order_acq_rel);
+}
+
+void NestedOuterThunk(void *ctx) noexcept {
+  auto *c = static_cast<NestedCtx *>(ctx);
+  dota::JobsTaskDesc d{};
+  d.fn = &NestedInnerThunk;
+  d.ctx = c->done;
+  d.owner_token = 0x57EEULL;
+  const uint64_t a = c->api->Jobs_Spawn(&d);
+  const uint64_t b = c->api->Jobs_Spawn(&d);
+  c->api->Jobs_Join2(a, b); // воркер-путь Join2: helping вместо ожидания
+}
+
+std::atomic<int> g_yield_seen{-2};
+
+void YieldThunk(void *ctx) noexcept {
+  (void)ctx;
+  const bool stop = dota::detail::g_Api && dota::detail::g_Api->Jobs_YieldNow &&
+                    dota::detail::g_Api->Jobs_YieldNow();
+  g_yield_seen.store(stop ? 1 : 0, std::memory_order_release);
+}
+
+struct SeqCtx {
+  std::atomic<int> *seq = nullptr;
+  int *out = nullptr;
+};
+
+void SeqThunk(void *ctx) noexcept {
+  auto *c = static_cast<SeqCtx *>(ctx);
+  *c->out = c->seq->fetch_add(1, std::memory_order_acq_rel);
+}
+
+std::atomic<int> g_bg_done{0};
+
+void BgSleepThunk(void *ctx) noexcept {
+  Sleep(static_cast<DWORD>(*static_cast<const int *>(ctx)));
+  g_bg_done.fetch_add(1, std::memory_order_acq_rel);
+}
+
+struct SumCtx {
+  std::atomic<int64_t> *sum = nullptr;
+};
+
+void SumItemThunk(void *ctx, uint32_t idx) noexcept {
+  static_cast<SumCtx *>(ctx)->sum->fetch_add(static_cast<int64_t>(idx),
+                                             std::memory_order_relaxed);
+}
+
+// SoA-батч (§12): один слот выхода на индекс, plain store без атомарного
+// RMW — меряем масштабирование батчей, а не contention одного атомика.
+struct SoACtx {
+  uint64_t *out = nullptr;
+};
+
+void SoAWriteThunk(void *ctx, uint32_t idx) noexcept {
+  static_cast<SoACtx *>(ctx)->out[idx] = static_cast<uint64_t>(idx);
+}
+
+// Некооперативная задача для карантин-ветки ScopeExit (§8b): висит на gate,
+// stop-флаг хоста игнорирует — ScopeExit обязан вернуть false (таймаут).
+struct GateCtx {
+  std::atomic<int> *gate = nullptr; // 0 = висеть, 1 = отпустить
+  std::atomic<int> *started = nullptr;
+  std::atomic<int> *done = nullptr;
+};
+
+void GateThunk(void *ctx) noexcept {
+  auto *c = static_cast<GateCtx *>(ctx);
+  c->started->fetch_add(1, std::memory_order_acq_rel);
+  while (c->gate->load(std::memory_order_acquire) == 0)
+    Sleep(1);
+  c->done->fetch_add(1, std::memory_order_acq_rel);
+}
+
+bool WaitEq(const std::atomic<int> &f, int want, uint64_t timeout_ms) {
+  const uint64_t t0 = GetTickCount64();
+  while (f.load(std::memory_order_acquire) != want) {
+    if (GetTickCount64() - t0 > timeout_ms)
+      return false;
+    Sleep(1);
+  }
+  return true;
+}
+
+} // namespace suite57
+
+bool RunSuite57_JobsV2(const HostBindings &host,
+                       const dota::detail::CoreApiTable *api,
+                       const std::filesystem::path &test_obj) {
+  using namespace suite57;
+  std::printf("[Suite 57] SAM-57 host pool: work stealing, lanes, Jobs ABI "
+              "v2...\n");
+
+  // 1. Все 14 логических вербов (17 указателей) на месте при полном caps
+  // (round-1: +Jobs_ParallelForEx с min_batch-подсказкой п.5).
+  CHECK(api->Jobs_ParallelFor != nullptr);
+  CHECK(api->Jobs_ParallelForEx != nullptr);
+  CHECK(api->Jobs_EnqueueAsync != nullptr);
+  CHECK(api->Jobs_EnqueueMainTick != nullptr);
+  CHECK(api->Jobs_CancelByOwner != nullptr);
+  CHECK(api->Jobs_IsMainThread != nullptr);
+  CHECK(api->Jobs_PoolInfo != nullptr);
+  CHECK(api->Jobs_Spawn != nullptr);
+  CHECK(api->Jobs_Join2 != nullptr);
+  CHECK(api->Jobs_ScopeEnter != nullptr);
+  CHECK(api->Jobs_ScopeExit != nullptr);
+  CHECK(api->Jobs_YieldNow != nullptr);
+  CHECK(api->Jobs_NowNs != nullptr);
+  CHECK(api->Jobs_TickRemainingNs != nullptr);
+  CHECK(api->Jobs_SnapshotAcquire != nullptr);
+  CHECK(api->Jobs_SnapshotRelease != nullptr);
+  CHECK(api->Jobs_LaneSubmit != nullptr);
+
+  // 2. PoolInfo: 4–10 воркеров, игровой поток вне пула.
+  {
+    dota::JobsPoolInfo pi{};
+    api->Jobs_PoolInfo(&pi);
+    CHECK(pi.worker_count >= 4 && pi.worker_count <= 10);
+    CHECK(pi.is_main_thread == 1);
+    CHECK(pi.is_worker_thread == 0);
+    CHECK(pi.worker_index == dota::kNoWorker);
+    std::printf("[Suite 57] pool workers=%u\n", pi.worker_count);
+  }
+
+  // 3. Spawn + Join2 (сторонний поток), inline-state 64Б.
+  {
+    std::atomic<int> done{0};
+    CountCtx ctx{&done};
+    dota::JobsTaskDesc d{};
+    d.fn = &CountThunk;
+    d.ctx = &ctx;
+    d.owner_token = 0x5701ULL;
+    const uint64_t ha = api->Jobs_Spawn(&d);
+    const uint64_t hb = api->Jobs_Spawn(&d);
+    CHECK(ha != 0 && hb != 0 && ha != hb);
+    api->Jobs_Join2(ha, hb);
+    CHECK(done.load(std::memory_order_acquire) == 2);
+    api->Jobs_Join2(0, 0); // пустые handle — no-op
+
+    g_inline_seen.store(-1, std::memory_order_release);
+    dota::JobsTaskDesc di{};
+    di.fn = &InlineThunk;
+    di.owner_token = 0x5701ULL;
+    const int want = 0x12345678;
+    std::memcpy(di.state, &want, sizeof(want));
+    di.state_size = sizeof(want);
+    const uint64_t hi = api->Jobs_Spawn(&di);
+    CHECK(hi != 0);
+    api->Jobs_Join2(hi, 0);
+    CHECK(WaitEq(g_inline_seen, want, 10000));
+  }
+
+  // 4. Join2 с воркера: helping, без дедлока.
+  {
+    std::atomic<int> done{0};
+    NestedCtx ctx{api, &done};
+    dota::JobsTaskDesc d{};
+    d.fn = &NestedOuterThunk;
+    d.ctx = &ctx;
+    d.owner_token = 0x57EEULL;
+    const uint64_t h = api->Jobs_Spawn(&d);
+    CHECK(h != 0);
+    api->Jobs_Join2(h, 0);
+    CHECK(done.load(std::memory_order_acquire) == 2);
+  }
+
+  // 5. YieldNow: без флага — false; с поднятым stop — true.
+  {
+    g_yield_seen.store(-2, std::memory_order_release);
+    dota::JobsTaskDesc d{};
+    d.fn = &YieldThunk;
+    d.ctx = nullptr;
+    d.owner_token = 0x5705ULL;
+    api->Jobs_Join2(api->Jobs_Spawn(&d), 0);
+    CHECK(WaitEq(g_yield_seen, 0, 10000));
+
+    volatile uint32_t stop = 1;
+    d.fn = &YieldThunk;
+    d.stop_flag = &stop;
+    g_yield_seen.store(-2, std::memory_order_release);
+    api->Jobs_Join2(api->Jobs_Spawn(&d), 0);
+    CHECK(WaitEq(g_yield_seen, 1, 10000));
+  }
+
+  // 6. Часы: монотонность + остаток бюджета тика.
+  {
+    host.Tick(5701, 0.033f);
+    const uint64_t t1 = api->Jobs_NowNs();
+    const uint64_t t2 = api->Jobs_NowNs();
+    CHECK(t1 != 0 && t2 >= t1);
+    const uint64_t rem = api->Jobs_TickRemainingNs();
+    CHECK(rem <= 34000000ULL);
+  }
+
+  // 7. Снапшот-реестр (интерфейс М2): acquire/release, 0 — no-op.
+  {
+    const uint64_t s1 = api->Jobs_SnapshotAcquire(5701);
+    const uint64_t s2 = api->Jobs_SnapshotAcquire(0);
+    CHECK(s1 != 0 && s2 != 0 && s1 != s2);
+    api->Jobs_SnapshotRelease(s1);
+    api->Jobs_SnapshotRelease(s2);
+    api->Jobs_SnapshotRelease(0);
+    api->Jobs_SnapshotRelease(s1); // повторный release — no-op
+  }
+
+  // 8. ScopeEnter/Exit: вход, привязка задач, идемпотентный выход.
+  {
+    const uint64_t scope = api->Jobs_ScopeEnter(0x5708ULL);
+    CHECK(scope != 0);
+    CHECK(api->Jobs_ScopeEnter(0) == 0);
+    std::atomic<int> done{0};
+    CountCtx ctx{&done};
+    dota::JobsTaskDesc d{};
+    d.fn = &CountThunk;
+    d.ctx = &ctx;
+    d.owner_token = 0x5708ULL;
+    api->Jobs_Join2(api->Jobs_Spawn(&d), 0);
+    CHECK(done.load(std::memory_order_acquire) == 1);
+    CHECK(api->Jobs_ScopeExit(scope)); // дренирован — true
+    CHECK(api->Jobs_ScopeExit(scope)); // идемпотентно — true
+    CHECK(api->Jobs_ScopeExit(0));
+    CHECK(api->Jobs_ScopeExit(0xDEADULL));
+  }
+
+  // 8b. Карантин ScopeExit: зависшая некооперативная задача → false
+  // (таймаут хоста); unload после false запрещён, повторный Exit после
+  // завершения задачи и CancelByOwner добивают scope.
+  {
+    const uint64_t scope = api->Jobs_ScopeEnter(0x5708ULL);
+    CHECK(scope != 0);
+    std::atomic<int> gate{0};
+    std::atomic<int> started{0};
+    std::atomic<int> tdone{0};
+    GateCtx gctx{&gate, &started, &tdone};
+    dota::JobsTaskDesc d{};
+    d.fn = &GateThunk;
+    d.ctx = &gctx;
+    d.owner_token = 0x5708ULL;
+    const uint64_t h = api->Jobs_Spawn(&d);
+    CHECK(h != 0);
+    CHECK(WaitEq(started, 1, 10000)); // задача точно исполняется, не в очереди
+    CHECK(!api->Jobs_ScopeExit(scope)); // карантин: задача жива (~10с)
+    gate.store(1, std::memory_order_release);
+    api->Jobs_Join2(h, 0);
+    CHECK(tdone.load(std::memory_order_acquire) == 1);
+    CHECK(api->Jobs_ScopeExit(scope)); // дренирован — true
+    CHECK(api->Jobs_ScopeExit(scope)); // идемпотентно — true
+    api->Jobs_CancelByOwner(0x5708ULL); // добивает остатки учёта owner
+    dota::JobsPoolInfo pi{};
+    api->Jobs_PoolInfo(&pi);
+    CHECK(pi.queued_total == 0 && pi.active_total == 0);
+  }
+
+  // 9. LaneSubmit: невалидная полоса — 0; Critical обгоняет Background.
+  {
+    dota::JobsTaskDesc d{};
+    d.fn = &CountThunk;
+    d.owner_token = 0x5709ULL;
+    CHECK(api->Jobs_LaneSubmit(3, &d) == 0);
+    CHECK(api->Jobs_LaneSubmit(9, &d) == 0);
+    d.lane = 3;
+    CHECK(api->Jobs_Spawn(&d) == 0); // невалидная полоса: отказ, как LaneSubmit
+    d.lane = static_cast<uint8_t>(dota::Lane::Default);
+
+    // Бэклог Background намеренно больше максимума воркеров (16 > 10), чтобы
+    // Critical обгонял занятую очередь, но без лишних секунд wall-time: 40×50мс
+    // на загруженном стенде лишь растягивают прогон, порядок полос строгий
+    // (Critical первый глобально) и от объёма бэклога не зависит.
+    const int kBg = 16;
+    const int kBgMs = 20;
+    g_bg_done.store(0, std::memory_order_release);
+    std::atomic<int> seq{0};
+    int seq_crit = -1, seq_probe = -1;
+    SeqCtx cctx{&seq, &seq_crit}, pctx{&seq, &seq_probe};
+    dota::JobsTaskDesc db{};
+    db.fn = &BgSleepThunk;
+    db.ctx = const_cast<int *>(&kBgMs);
+    db.owner_token = 0x5709ULL;
+    db.lane = static_cast<uint8_t>(dota::Lane::Background);
+    uint64_t bg[kBg];
+    for (int i = 0; i < kBg; ++i) {
+      bg[i] = api->Jobs_LaneSubmit(static_cast<uint8_t>(dota::Lane::Background), &db);
+      CHECK(bg[i] != 0);
+    }
+    dota::JobsTaskDesc dc{};
+    dc.fn = &SeqThunk;
+    dc.ctx = &cctx;
+    dc.owner_token = 0x5709ULL;
+    const uint64_t hcrit = api->Jobs_LaneSubmit(
+        static_cast<uint8_t>(dota::Lane::Critical), &dc);
+    dota::JobsTaskDesc dp{};
+    dp.fn = &SeqThunk;
+    dp.ctx = &pctx;
+    dp.owner_token = 0x5709ULL;
+    const uint64_t hprobe = api->Jobs_LaneSubmit(
+        static_cast<uint8_t>(dota::Lane::Background), &dp);
+    CHECK(hcrit != 0 && hprobe != 0);
+    api->Jobs_Join2(hcrit, hprobe);
+    CHECK(seq_crit >= 0 && seq_probe >= 0 && seq_crit < seq_probe);
+    for (int i = 0; i < kBg; ++i)
+      api->Jobs_Join2(bg[i], 0);
+    CHECK(g_bg_done.load(std::memory_order_acquire) == kBg);
+  }
+
+  // 10. ParallelFor со splitting: точная сумма на 100k (порядок не важен).
+  {
+    std::atomic<int64_t> sum{0};
+    SumCtx ctx{&sum};
+    api->Jobs_ParallelFor(100000, &SumItemThunk, &ctx);
+    CHECK(sum.load(std::memory_order_acquire) == 4999950000LL);
+  }
+
+  // 10b. Jobs_ParallelForEx: min_batch-подсказка п.5 — та же точная сумма,
+  // верб присутствует, грубый hint не ломает учёт (батч тот же быстрый путь).
+  {
+    CHECK(api->Jobs_ParallelForEx != nullptr);
+    std::atomic<int64_t> sum{0};
+    SumCtx ctx{&sum};
+    api->Jobs_ParallelForEx(100000, &SumItemThunk, &ctx, 8192);
+    CHECK(sum.load(std::memory_order_acquire) == 4999950000LL);
+    sum.store(0, std::memory_order_release);
+    api->Jobs_ParallelForEx(100000, &SumItemThunk, &ctx, 0); // 0 = эвристика
+    CHECK(sum.load(std::memory_order_acquire) == 4999950000LL);
+  }
+
+  // 11. Reload под нагрузкой: CancelByOwner возвращается, учёт — нули.
+  {
+    constexpr uint64_t kOwner = 0x5711ULL;
+    const int kTasks = 32;
+    const int kMs = 30;
+    for (int i = 0; i < kTasks; ++i) {
+      dota::JobsTaskDesc d{};
+      d.fn = &BgSleepThunk;
+      d.ctx = const_cast<int *>(&kMs);
+      d.owner_token = kOwner;
+      CHECK(api->Jobs_Spawn(&d) != 0);
+    }
+    std::atomic<int> cancel_done{0};
+    std::thread canceller([api, &cancel_done]() noexcept {
+      api->Jobs_CancelByOwner(kOwner);
+      cancel_done.store(1, std::memory_order_release);
+    });
+    CHECK(WaitEq(cancel_done, 1, 30000));
+    canceller.join();
+    bool idle = false;
+    const uint64_t t0 = GetTickCount64();
+    while (GetTickCount64() - t0 < 5000) {
+      dota::JobsPoolInfo pi{};
+      api->Jobs_PoolInfo(&pi);
+      if (pi.queued_total == 0 && pi.active_total == 0) {
+        idle = true;
+        break;
+      }
+      Sleep(5);
+    }
+    CHECK(idle);
+    // 11b. Реальный reload под нагрузкой: выгрузка/перезагрузка модуля после
+    // дренирования, пул снова отдаёт вербы с корректным числом воркеров.
+    host.UnloadAll();
+    CHECK(host.LoadPluginEx(test_obj.c_str(), dota::coff::kCapAll, 0));
+    {
+      dota::JobsPoolInfo pi{};
+      api->Jobs_PoolInfo(&pi);
+      CHECK(pi.worker_count >= 4 && pi.worker_count <= 10);
+    }
+  }
+
+  // 11c. Карантин CancelByOwner: зависший owner без scope — дренирование
+  // с таймаутом (§6.4 Р7), а не вечное молчание: верб возвращается несмотря
+  // на живую задачу (диагностика in-flight — в дебаг-канале хоста),
+  // повторный CancelByOwner после завершения добивает учёт.
+  {
+    constexpr uint64_t kOwnerQ = 0x5713ULL;
+    std::atomic<int> gate{0};
+    std::atomic<int> started{0};
+    std::atomic<int> tdone{0};
+    GateCtx gctx{&gate, &started, &tdone};
+    dota::JobsTaskDesc d{};
+    d.fn = &GateThunk;
+    d.ctx = &gctx;
+    d.owner_token = kOwnerQ;
+    const uint64_t h = api->Jobs_Spawn(&d);
+    CHECK(h != 0);
+    CHECK(WaitEq(started, 1, 10000)); // задача исполняется, не в очереди
+    std::atomic<int> cancel_done{0};
+    std::thread canceller([api, &cancel_done]() noexcept {
+      api->Jobs_CancelByOwner(kOwnerQ); // таймаут ~10с, задача жива
+      cancel_done.store(1, std::memory_order_release);
+    });
+    CHECK(WaitEq(cancel_done, 1, 45000)); // вернулся, а не висит вечно
+    gate.store(1, std::memory_order_release);
+    canceller.join();
+    api->Jobs_Join2(h, 0);
+    CHECK(tdone.load(std::memory_order_acquire) == 1);
+    api->Jobs_CancelByOwner(kOwnerQ); // добивает карантинный учёт owner
+    dota::JobsPoolInfo pi{};
+    api->Jobs_PoolInfo(&pi);
+    CHECK(pi.queued_total == 0 && pi.active_total == 0);
+  }
+
+  // 12. Бенч: кривая SoA-батчей на 1/4/6/10 воркерах + overhead spawn.
+  // Продовый диапазон — 4–10 (SetWorkerCount вне его возвращает false);
+  // N=1 — бейзлайн через тестовый крюк ForTest. Пул перезапускается между
+  // точками (FentanylJobsRestartPool, строго в покое: §11 выше дождался
+  // idle, каждая точка синхронна — Join/ParallelFor ждут). Нагрузка —
+  // SoA-батч: plain store по слоту на индекс + редукция на вызывающем
+  // (без contention одного атомика).
+  {
+    host.JobsRestartPool();
+    CHECK(!host.JobsSetWorkerCount(0));  // ниже 4–10: отказ, не кламп
+    CHECK(!host.JobsSetWorkerCount(1));  // бейзлайн — только через ForTest
+    CHECK(!host.JobsSetWorkerCount(3));  // ниже 4–10: отказ, не кламп
+    CHECK(!host.JobsSetWorkerCount(11)); // выше 10: отказ
+    CHECK(host.JobsSetWorkerCount(6));   // валидный диапазон — true
+    const uint32_t kNs[] = {1, 4, 6, 10};
+    std::printf("[Suite 57] bench: SoA curve (workers -> parallel_for_200k ms)\n");
+    // Кривая — артефакт приёмки: каждая точка проверяется на корректность
+    // (сумма), а сводная строка `curve workers=... ms=...` — машиночитаемый
+    // артефакт для diff/CI-грепа. Временных CHECK'ов намеренно нет: пороги
+    // по wall-clock флакуют на загруженном стенде.
+    uint64_t curve_ms[4]{};
+    for (size_t pi_n = 0; pi_n < 4; ++pi_n) {
+      const uint32_t n = kNs[pi_n];
+      host.JobsRestartPool();
+      CHECK(host.JobsSetWorkerCountForTest(n));
+      dota::JobsPoolInfo pi{};
+      api->Jobs_PoolInfo(&pi); // стартует пул с N
+      CHECK(pi.worker_count == n);
+      constexpr uint32_t kCount = 200000;
+      std::vector<uint64_t> soa(kCount, 0);
+      SoACtx soa_ctx{soa.data()};
+      const uint64_t t0 = GetTickCount64();
+      api->Jobs_ParallelFor(kCount, &SoAWriteThunk, &soa_ctx);
+      const uint64_t dt = GetTickCount64() - t0;
+      uint64_t sum = 0;
+      for (uint32_t i = 0; i < kCount; ++i)
+        sum += soa[i];
+      CHECK(sum == 19999900000ULL);
+      curve_ms[pi_n] = dt;
+      std::printf("[Suite 57] bench: workers=%u parallel_for_200k=%llums\n",
+                  n, static_cast<unsigned long long>(dt));
+    }
+    std::printf("[Suite 57] curve workers=1,4,6,10 ms=%llu,%llu,%llu,%llu\n",
+                static_cast<unsigned long long>(curve_ms[0]),
+                static_cast<unsigned long long>(curve_ms[1]),
+                static_cast<unsigned long long>(curve_ms[2]),
+                static_cast<unsigned long long>(curve_ms[3]));
+
+    std::atomic<int> done{0};
+    CountCtx cctx{&done};
+    dota::JobsTaskDesc d{};
+    d.fn = &CountThunk;
+    d.ctx = &cctx;
+    d.owner_token = 0x5712ULL;
+    const int kRounds = 1000;
+    const uint64_t s0 = GetTickCount64();
+    for (int i = 0; i < kRounds; ++i)
+      api->Jobs_Join2(api->Jobs_Spawn(&d), 0);
+    const uint64_t sdt = GetTickCount64() - s0;
+    CHECK(done.load(std::memory_order_acquire) == kRounds);
+    std::printf("[Suite 57] bench: %d x spawn+join2 = %llums (%.1fus/op)\n",
+                kRounds, static_cast<unsigned long long>(sdt),
+                static_cast<double>(sdt) * 1000.0 / kRounds);
+    // Санитарный порог, а не замер: ловит патологию (>10мс/оп), но не флакует
+    // на загруженной CI-машине, где 1мс/оп не гарантирована стендом.
+    CHECK(sdt < 10 * static_cast<uint64_t>(kRounds));
+  }
+
+  // 13. Capability-фильтр: без kCapJobs все Jobs-указатели занулены.
+  {
+    host.UnloadAll();
+    const uint64_t kNoJobs = dota::coff::kCapAll & ~dota::coff::kCapJobs;
+    CHECK(host.LoadPluginEx(test_obj.c_str(), kNoJobs, 0));
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_ParallelFor") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_ParallelForEx") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_EnqueueAsync") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_CancelByOwner") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_PoolInfo") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_Spawn") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_Join2") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_ScopeEnter") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_ScopeExit") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_YieldNow") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_NowNs") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_TickRemainingNs") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_SnapshotAcquire") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_SnapshotRelease") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_LaneSubmit") == nullptr);
+    CHECK(host.CoffGetApiProc(test_obj.c_str(), "Jobs_IsMainThread") == nullptr);
+    host.UnloadAll();
+  }
+
+  host.MockReset();
+  std::printf("[Suite 57] PASSED\n");
+  return true;
+}
+
 } // namespace
 } // namespace
 
@@ -11848,6 +12383,7 @@ int main(int argc, char **argv) {
   ok = ok && RunSuite38(host, api);
   ok = ok && RunSuite39(host, api);
   ok = ok && RunSuite40(host, api);
+  ok = ok && RunSuite57_JobsV2(host, api, paths.test_obj);
 
   host.ShutdownHost();
   FreeLibrary(host.module);

```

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


## Что проверять (по AGENTS.md репозитория и по задаче)
- Соответствие задаче, её комментариям и плану: сделано именно то, что просили; каждый шаг плана отражён в diff; нет лишних изменений сверх плана и тронутых запретных зон. Поправки владельца в комментариях имеют приоритет над описанием.
- Если PR меняет GitHub workflows: сверь триггеры с целевой веткой PR выше. Workflow с `on.pull_request.branches`, не включающим целевую ветку, НИКОГДА не запустится на этом PR — это major, даже если сам YAML идеален. То же — paths-фильтры, не покрывающие изменённые файлы.
- Баги: логика, граничные случаи, off-by-one, гонки, утечки ресурсов, необработанные ошибки, неверные предположения о данных.
- Безопасность: инъекции, секреты в коде, ослабленные проверки, небезопасные вызовы.
- Качество: следуй скиллу ponytail-review из ~/skills/ — переусложнение, мёртвый код, дубли, абстракции ради абстракций — это находки.
- Стиль и конвенции проекта из AGENTS.md.

## Формат ответа — строго
Первая строка: `VERDICT: APPROVE` или `VERDICT: REQUEST_CHANGES`
REQUEST_CHANGES — только если есть находки уровня critical или major (реальный баг, дыра, нарушение задачи/архитектуры). Minor и стиль — в APPROVE списком.
Если проблема не в самом коде, а в отсутствии доказательства, которое агент на этой машине получить НЕ может (скриншоты или кадры симулятора, проверка на живом устройстве, живая игра, ручной прогон) — это НЕ major и НЕ повод для REQUEST_CHANGES: оформи отдельной строкой `[owner-check] что именно должен проверить владелец` — поллер передаст это владельцу, а вердикт по таким пунктам не блокируется.
Дальше — находки, по одной на строку: `[critical|major|minor] файл:строка — что не так и почему это баг/риск`. Если находок нет — строка `Находок нет.`
Ты ничего не исправляешь и не пишешь в файлы — только этот текст.
