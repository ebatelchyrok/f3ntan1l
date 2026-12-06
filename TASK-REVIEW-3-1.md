# Ты — независимый ревьюер. Раунд 3. Код НЕ править.

Задача SAM-57: [2/8] Хост-пул: work stealing, 4–10 потоков, приоритеты, Jobs ABI v2 (ревью, часть 1/2)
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

diff --git a/host/include/host_core.hpp b/host/include/host_core.hpp
index 15dc883a..2a930941 100644
--- a/host/include/host_core.hpp
+++ b/host/include/host_core.hpp
@@ -172,7 +172,7 @@ void MockSetConVarFloat(uint32_t cvar_hash, float val);
 size_t MockPopOrders(dota::OrderEvent *out_orders, size_t max_count);
 void MockUpdateUnit(uint64_t handle_raw, const dota::HeroInfo *info);
 void MockSetActionCooldown(uint64_t action_raw, float cd_rem, float cd_max);
-void CancelJobsByOwner(uint64_t owner_token) noexcept;
+bool CancelJobsByOwner(uint64_t owner_token) noexcept;
 // Quota/ownership primitives shared with the COFF controlled loader.
 // CoffEnvironment is fully defined via coff_env.hpp (included above).
 void *QuotaAllocForEnv(CoffEnvironment *env, size_t size,
@@ -348,6 +348,10 @@ class ModuleManager {
   std::vector<ManualMapModule> manual_modules_;
   bool hot_reload_enabled_ = false;
   uint64_t last_poll_ms_ = 0;
+  // Карантин unload (§6.4 Р7): module_id → тик следующей попытки reload.
+  // Пока задачи owner живы, повторный опрос не должен снова вставать в
+  // 10-секундное дренирование на каждой итерации.
+  std::unordered_map<uint64_t, uint64_t> quarantine_retry_ms_;
 
 public:
   bool LoadPlugin(const std::wstring &path);
@@ -372,8 +376,10 @@ public:
   // Hot reload: watch loaded modules and re-resolve them on change.
   void EnableHotReload(bool enable);
   // Force-reload one module now (also used for DLLs via unload+load).
-  // Returns false when plugin code is on the stack (caller retries later)
-  // or when the reload fails (old generation already unloaded).
+  // Returns false when plugin code is on the stack (caller retries later),
+  // when the reload fails (old generation already unloaded), or on
+  // quarantine (§6.4 Р7: owner tasks still live — old generation stays
+  // loaded, caller retries after they drain).
   bool ReloadPlugin(const std::wstring &path);
   // Reload every watched module whose file changed. Returns reload count.
   // Debounced: re-stats at most every 200 ms.
@@ -398,7 +404,7 @@ public:
 private:
   void UnloadManualLocked();
   bool ReloadCoffAt(size_t index);
-  void UnloadCoffAt(size_t index);
+  bool UnloadCoffAt(size_t index);
 };
 
 class SchemaBridge {
@@ -532,6 +538,15 @@ FENTANYL_HOST_API void FentanylDraw();
 FENTANYL_HOST_API uint64_t FentanylGetRenderCallCount();
 FENTANYL_HOST_API void FentanylResetRenderTelemetry();
 FENTANYL_HOST_API uint64_t FentanylGetMainTickJobDrainCount();
+// --- Jobs pool config (host-only, бенч-кривая SAM-57 §12) ---
+// Без CoreApiTable и без bump версии: настройка N воркеров (4–10) до старта
+// пула и перезапуск пула для бенч-прогонов. SetWorkerCount после старта —
+// false без эффекта (как HostJobSystem::SetWorkerCount); N<4/N>10 — тоже
+// false. Бенч-базлайн N=1 — только через ForTest-крюк ниже.
+// Тестовый крюк, вне бенчей не использовать.
+FENTANYL_HOST_API bool FentanylJobsSetWorkerCount(uint32_t n);
+FENTANYL_HOST_API bool FentanylJobsSetWorkerCountForTest(uint32_t n);
+FENTANYL_HOST_API void FentanylJobsRestartPool();
 
 // --- Engine interface resolver (host-only, additive exports) ---
 // No CoreApiTable entry and no kCurrentApiVersion bump: resolution is host
diff --git a/host/src/coff_loader.cpp b/host/src/coff_loader.cpp
index 6db4502c..a6dbae30 100644
--- a/host/src/coff_loader.cpp
+++ b/host/src/coff_loader.cpp
@@ -831,9 +831,22 @@ void BuildModuleApiCopy(CoffEnvironment &env) noexcept {
   }
   if ((caps & kCapJobs) == 0) {
     api->Jobs_ParallelFor = nullptr;
+    api->Jobs_ParallelForEx = nullptr;
     api->Jobs_EnqueueAsync = nullptr;
     api->Jobs_EnqueueMainTick = nullptr;
     api->Jobs_CancelByOwner = nullptr;
+    api->Jobs_PoolInfo = nullptr;
+    api->Jobs_Spawn = nullptr;
+    api->Jobs_Join2 = nullptr;
+    api->Jobs_IsMainThread = nullptr;
+    api->Jobs_ScopeEnter = nullptr;
+    api->Jobs_ScopeExit = nullptr;
+    api->Jobs_YieldNow = nullptr;
+    api->Jobs_NowNs = nullptr;
+    api->Jobs_TickRemainingNs = nullptr;
+    api->Jobs_SnapshotAcquire = nullptr;
+    api->Jobs_SnapshotRelease = nullptr;
+    api->Jobs_LaneSubmit = nullptr;
     api->Planner_SubmitIntent = nullptr;
     api->Planner_IsScopePreempted = nullptr;
     api->Planner_ReleaseScope = nullptr;
@@ -1618,9 +1631,12 @@ bool ModuleManager::LoadPluginEx(const std::wstring &path, uint64_t caps,
   return false;
 }
 
-void ModuleManager::UnloadCoffAt(size_t index) {
+// true = модуль выгружен; false = карантин (§6.4 Р7): задачи owner живы,
+// образ и память плагина не тронуты, модуль остаётся загруженным —
+// повторный unload/reload после завершения задач добьёт дренирование.
+bool ModuleManager::UnloadCoffAt(size_t index) {
   if (index >= coff_modules_.size())
-    return;
+    return true;
   CoffModule &mod = *coff_modules_[index];
   {
     PluginDispatchGuard guard(&mod.env);
@@ -1628,12 +1644,15 @@ void ModuleManager::UnloadCoffAt(size_t index) {
       CallOnUnloadSEH(mod.image.callbacks.OnUnload,
                       mod.image.callbacks.instance, &mod.env);
   }
-  CancelJobsByOwner(mod.env.owner_token.load(std::memory_order_relaxed));
+  if (!CancelJobsByOwner(mod.env.owner_token.load(std::memory_order_relaxed)))
+    return false; // карантин: выгружать образ из-под живых задач — UAF
+  quarantine_retry_ms_.erase(mod.env.module_id);
   ClearCoffOwnership(&mod.env);
   SweepQuotaForModule(&mod.env);
   FreeMappedImage(mod.image);
   mod.env.api.reset();
   mod.loaded = false;
+  return true;
 }
 
 bool ModuleManager::ReloadCoffAt(size_t index) {
@@ -1665,7 +1684,14 @@ bool ModuleManager::ReloadCoffAt(size_t index) {
   if (!read_ok || bytes_read != raw.size())
     return false;
 
-  UnloadCoffAt(index);
+  if (!UnloadCoffAt(index)) {
+    // Карантин: старое поколение остаётся активным до дренирования.
+    // Откладываем повторную попытку, чтобы опрос не вставал в дренирование
+    // на каждой итерации (§6.4 Р7).
+    quarantine_retry_ms_[module_id] = GetTickCount64() + 30'000ULL;
+    return false;
+  }
+  quarantine_retry_ms_.erase(module_id);
 
   // Reload in place into the already-stable CoffModule: quota records and the
   // private API copy must keep pointing at this exact CoffEnvironment.
@@ -1742,6 +1768,12 @@ int ModuleManager::PollHotReload() {
   int changed = 0;
   for (size_t i = 0; i < coff_modules_.size();) {
     if (coff_modules_[i]->loaded && coff_modules_[i]->env.watched) {
+      const auto qr = quarantine_retry_ms_.find(
+          coff_modules_[i]->env.module_id);
+      if (qr != quarantine_retry_ms_.end() && now < qr->second) {
+        ++i; // карантин §6.4 Р7: следующая попытка — по таймеру выше
+        continue;
+      }
       FileSnap snap = SnapshotFile(coff_modules_[i]->env.path);
       if (SnapChanged(snap, coff_modules_[i]->env)) {
         if (ReloadCoffAt(i)) {
@@ -1749,6 +1781,10 @@ int ModuleManager::PollHotReload() {
           ++i;
           continue;
         }
+        if (i < coff_modules_.size() && coff_modules_[i]->loaded) {
+          ++i; // карантин: слот жив, повтор — по таймеру quarantine_retry_ms_
+          continue;
+        }
         // Reload failed: slot erased, do not advance.
         continue;
       }
@@ -1881,9 +1917,14 @@ bool ModuleManager::IsMenuWidgetTrackedElsewhere(uint64_t self_module_id,
 void ModuleManager::UnloadAll() {
   std::lock_guard<std::recursive_mutex> lock(mtx_);
   UnloadManualLocked();
-  for (size_t i = 0; i < coff_modules_.size(); ++i)
-    UnloadCoffAt(i);
-  coff_modules_.clear();
+  // Карантин (§6.4 Р7): модули с живыми задачами остаются загруженными,
+  // стираются только чисто выгруженные.
+  for (size_t i = 0; i < coff_modules_.size();) {
+    if (UnloadCoffAt(i))
+      coff_modules_.erase(coff_modules_.begin() + static_cast<ptrdiff_t>(i));
+    else
+      ++i;
+  }
 
   for (auto &d : dll_modules_) {
     if (d.callbacks.OnUnload) {
diff --git a/host/src/dllmain.cpp b/host/src/dllmain.cpp
index f58e5f95..49d23efa 100644
--- a/host/src/dllmain.cpp
+++ b/host/src/dllmain.cpp
@@ -1,6 +1,7 @@
 #include "builtin/registry.hpp"
 #include "engine_bridge.hpp"
 #include "host_core.hpp"
+#include "schema_bridge_internal.hpp"
 
 #include <cstdio>
 #include <cstring>
@@ -117,6 +118,21 @@ FENTANYL_HOST_API uint64_t FentanylGetMainTickJobDrainCount() {
   return host::GetMainTickJobDrainCount();
 }
 
+FENTANYL_HOST_API bool FentanylJobsSetWorkerCount(uint32_t n) {
+  return host::g_JobSystem.SetWorkerCount(n);
+}
+
+FENTANYL_HOST_API bool FentanylJobsSetWorkerCountForTest(uint32_t n) {
+  return host::g_JobSystem.SetWorkerCountForTest(n);
+}
+
+FENTANYL_HOST_API void FentanylJobsRestartPool() {
+  // Только quiescent-вызов (бенчи): стековые RangeBatch живых вызывающих
+  // teardown-путь отпускает лишь после join воркеров, а при detach — вообще
+  // не трогает (force-CreditDone чужого стека — UAF). Рестарт — строго в покое.
+  host::g_JobSystem.Shutdown(false, false);
+}
+
 FENTANYL_HOST_API int FentanylEngineInterfaceResolve(uint32_t interface_id,
                                                      void **out_ptr,
                                                      const char **out_version) {
diff --git a/host/src/schema_bridge.cpp b/host/src/schema_bridge.cpp
index ed0f31c6..293fdc31 100644
--- a/host/src/schema_bridge.cpp
+++ b/host/src/schema_bridge.cpp
@@ -430,6 +430,9 @@ thread_local bool tl_InWorkerThread = false;
 // into the batch so CancelByOwner can wait for attributable slices.
 // 0 = unattributed (direct ParallelFor call from an unowned thread).
 thread_local uint64_t tl_CurrentOwner = 0;
+// SAM-57: индекс воркера пула (-1 вне пула) и исполняемый узел (YieldNow).
+thread_local int tl_WorkerIndex = -1;
+thread_local JobNode *tl_CurrentNode = nullptr;
 
 std::atomic<bool> g_InDllDetach{false};
 std::atomic<bool> g_HostProcessTerminating{false};
diff --git a/host/src/schema_bridge_abi_services.cpp b/host/src/schema_bridge_abi_services.cpp
index 1b9a0999..dd91b747 100644
--- a/host/src/schema_bridge_abi_services.cpp
+++ b/host/src/schema_bridge_abi_services.cpp
@@ -333,6 +333,11 @@ void Jobs_ParallelFor(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
   host::g_JobSystem.ParallelFor(count, fn, ctx);
 }
 
+void Jobs_ParallelForEx(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
+                         void *ctx, uint32_t min_batch) {
+  host::g_JobSystem.ParallelFor(count, fn, ctx, min_batch);
+}
+
 void Jobs_EnqueueAsync(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
   if (owner_token != 0) {
     if (auto *env = host::ResolveCallerCoffEnv())
@@ -354,7 +359,9 @@ void Jobs_CancelByOwner(uint64_t owner_token) {
   LARGE_INTEGER qpf{}, t0{};
   QueryPerformanceFrequency(&qpf);
   QueryPerformanceCounter(&t0);
-  host::g_JobSystem.CancelByOwner(owner_token);
+  // Верб намеренно void (ABI стабилен): карантин виден в диагностике ниже,
+  // unload-путь хоста опрашивает bool напрямую через CancelJobsByOwner.
+  const bool drained = host::g_JobSystem.CancelByOwner(owner_token);
   LARGE_INTEGER t1{};
   QueryPerformanceCounter(&t1);
   const uint64_t elapsed_us =
@@ -363,9 +370,11 @@ void Jobs_CancelByOwner(uint64_t owner_token) {
                          : 0ULL;
   char msg[192]{};
   std::snprintf(msg, sizeof(msg),
-                "[Fentanyl] CancelByOwner owner=0x%llX elapsed_us=%llu\n",
+                "[Fentanyl] CancelByOwner owner=0x%llX elapsed_us=%llu "
+                "quarantined=%d\n",
                 static_cast<unsigned long long>(owner_token),
-                static_cast<unsigned long long>(elapsed_us));
+                static_cast<unsigned long long>(elapsed_us),
+                drained ? 0 : 1);
   OutputDebugStringA(msg);
   dota::FlightRecordEntry rec{};
   rec.tick = host::g_Runtime.tick_count;
@@ -378,6 +387,56 @@ void Jobs_CancelByOwner(uint64_t owner_token) {
 
 bool Jobs_IsMainThread() { return host::g_JobSystem.IsMainThread(); }
 
+// ---- SAM-57: Jobs ABI v2 (§6.1, §6.7-М4). Тонкие обёртки: COFF-контракт
+// (без исключений/RTTI/TLS) держится здесь, учёт и исполнение — в пуле хоста.
+void Jobs_PoolInfo(dota::JobsPoolInfo *out) {
+  host::g_JobSystem.PoolInfo(out);
+}
+
+uint64_t Jobs_Spawn(const dota::JobsTaskDesc *desc) {
+  if (desc && desc->owner_token != 0) {
+    if (auto *env = host::ResolveCallerCoffEnv())
+      env->owner_token.store(desc->owner_token, std::memory_order_relaxed);
+  }
+  return host::g_JobSystem.Spawn(desc);
+}
+
+void Jobs_Join2(uint64_t a, uint64_t b) {
+  host::g_JobSystem.Join2(a, b);
+}
+
+uint64_t Jobs_ScopeEnter(uint64_t owner_token) {
+  return host::g_JobSystem.ScopeEnter(owner_token);
+}
+
+bool Jobs_ScopeExit(uint64_t scope_id) {
+  return host::g_JobSystem.ScopeExit(scope_id);
+}
+
+bool Jobs_YieldNow() { return host::g_JobSystem.YieldNow(); }
+
+uint64_t Jobs_NowNs() { return host::g_JobSystem.NowNs(); }
+
+uint64_t Jobs_TickRemainingNs() {
+  return host::g_JobSystem.TickRemainingNs();
+}
+
+uint64_t Jobs_SnapshotAcquire(uint32_t tick) {
+  return host::g_JobSystem.SnapshotAcquire(tick);
+}
+
+void Jobs_SnapshotRelease(uint64_t snap_handle) {
+  host::g_JobSystem.SnapshotRelease(snap_handle);
+}
+
+uint64_t Jobs_LaneSubmit(uint8_t lane, const dota::JobsTaskDesc *desc) {
+  if (desc && desc->owner_token != 0) {
+    if (auto *env = host::ResolveCallerCoffEnv())
+      env->owner_token.store(desc->owner_token, std::memory_order_relaxed);
+  }
+  return host::g_JobSystem.LaneSubmit(lane, desc);
+}
+
 int32_t Render_LoadFont(std::string_view /*name*/, uint32_t /*flags*/,
                         int32_t /*weight*/) {
   return 1;
diff --git a/host/src/schema_bridge_internal.hpp b/host/src/schema_bridge_internal.hpp
index 958fd009..ea35f4d8 100644
--- a/host/src/schema_bridge_internal.hpp
+++ b/host/src/schema_bridge_internal.hpp
@@ -10,9 +10,12 @@
 #error "schema_bridge_internal.hpp is host-only (DOTA_HOST_BUILD)."
 #endif
 
+#include "dota/jobs_abi.hpp"
 #include "host_core.hpp"
+#include <algorithm>
 #include <array>
 #include <atomic>
+#include <chrono>
 #include <condition_variable>
 #include <cstddef>
 #include <cstdint>
@@ -23,6 +26,7 @@
 #include <malloc.h>
 #include <memory>
 #include <mutex>
+#include <random>
 #include <span>
 #include <string>
 #include <string_view>
@@ -511,27 +515,187 @@ struct IndustrialState {
   size_t recorder_count = 0;
 };
 
-// moved verbatim: schema_bridge.cpp:888-922
-struct ParallelBatch {
+// SAM-57: work-stealing pool primitives (§6.1, §6.7-М4).
+// Type-erased узел задачи фиксированного размера: fn + ctx либо inline-state
+// (до 64 байт, копируется хостом), owner-токен, полоса, stop-флаг, дедлайн.
+// Узлы живут в пуле хоста (freelist + new fallback), никогда в квоте плагина;
+// границу COFF пересекают только opaque handle + thunk модуля.
+struct RangeBatch;
+
+struct JobNode {
+  enum class Kind : uint8_t { Single = 0, Range = 1 };
+  Kind kind = Kind::Single;
+  void (*fn)(void *ctx) = nullptr;
+  void *ctx = nullptr;
+  uint8_t inline_state[64]{};
+  uint8_t inline_size = 0;
+  const volatile uint32_t *stop_flag = nullptr;
+  uint64_t owner_token = 0;
+  uint64_t scope_id = 0; // scope Jobs_ScopeEnter владельца, 0 = вне scope
+  uint64_t wait_id = 0;  // запись ожидания Jobs_Spawn/Join2, 0 = fire-and-forget
+  uint32_t deadline_tick = 0; // 0 = без дедлайна (тики хоста)
+  uint8_t lane = 1;           // dota::Lane как uint8_t (0=Critical…)
+  // Kind::Range: полуинтервал [range_lo, range_hi), батч для учёта.
+  void (*range_fn)(void *ctx, uint32_t idx) = nullptr;
+  void *range_ctx = nullptr;
+  uint32_t range_lo = 0;
+  uint32_t range_hi = 0;
+  RangeBatch *batch = nullptr;
+  uint64_t enqueue_ns = 0; // возраст для диагностики in-flight
+};
+
+// Диапазонный батч Jobs_ParallelFor: стартовый grain — по числу сущностей,
+// далее split пополам при краже (см. HostJobSystem::RunRange). Каждый индекс
+// зачитывается ровно один раз: исполнением либо сбросом при отмене.
+struct RangeBatch {
   void (*fn)(void *ctx, uint32_t idx) = nullptr;
   void *ctx = nullptr;
   uint32_t count = 0;
   uint32_t grain = 1;
-  std::atomic<uint32_t> next_idx{0};
-  uint32_t active_or_pending_workers = 0;
+  // Пол stealing-сплита из min_batch-подсказки плагина (п.5): вор не делит
+  // интервал мельче min_batch. Стартовую нарезку не грубит — крупные батчи
+  // всё равно раздаются многим ворам, мельче hint не дробимся.
+  uint32_t min_batch = 0;
+  uint64_t owner_token = 0;
+  std::atomic<uint32_t> done{0};
+  std::mutex mtx;
   std::condition_variable done_cv;
-  // Owner snapshot taken from tl_CurrentOwner at ParallelFor entry.
-  // 0 = unattributed: CancelByOwner waits for such slices conservatively.
+  bool finished = false; // под mtx
+  void CreditDone(uint32_t n) {
+    const uint32_t prev = done.fetch_add(n, std::memory_order_acq_rel);
+    if (prev + n >= count) {
+      std::lock_guard<std::mutex> lock(mtx);
+      if (!finished) {
+        finished = true;
+        done_cv.notify_all();
+      }
+    }
+  }
+};
+
+// Bounded Chase-Lev deque (single owner, multi thieves), без роста:
+// PushBottom/PopBottom — владелец (LIFO), Steal — воры (FIFO, CAS по top).
+// Переполнение PushBottom возвращает false — вызывающий маршрутизирует узел
+// в injector. Пустой PopBottom/Steal — nullptr (гонка CAS тоже nullptr).
+// Слоты buf_ — atomic (relaxed): владелец пишет слот конкурентно с чтением
+// воров; упорядоченность даёт пара top_/bottom_ (классика Chase-Lev).
+class ChaseLevDeque {
+  static constexpr int64_t kCap = 2048;
+  static constexpr int64_t kMask = kCap - 1;
+  std::array<std::atomic<JobNode *>, 2048> buf_{};
+  alignas(64) std::atomic<int64_t> top_{0};
+  alignas(64) std::atomic<int64_t> bottom_{0};
+
+public:
+  bool PushBottom(JobNode *n) {
+    const int64_t b = bottom_.load(std::memory_order_relaxed);
+    const int64_t t = top_.load(std::memory_order_acquire);
+    if (b - t >= kCap)
+      return false;
+    buf_[static_cast<size_t>(b & kMask)].store(n, std::memory_order_relaxed);
+    bottom_.store(b + 1, std::memory_order_release);
+    return true;
+  }
+  JobNode *PopBottom() {
+    int64_t b = bottom_.load(std::memory_order_relaxed) - 1;
+    bottom_.store(b, std::memory_order_seq_cst);
+    const int64_t t = top_.load(std::memory_order_seq_cst);
+    if (t <= b) {
+      JobNode *n = buf_[static_cast<size_t>(b & kMask)].load(std::memory_order_relaxed);
+      if (t == b) {
+        int64_t expect = t;
+        if (!top_.compare_exchange_strong(expect, t + 1,
+                                          std::memory_order_seq_cst,
+                                          std::memory_order_relaxed)) {
+          n = nullptr;
+        }
+        bottom_.store(t + 1, std::memory_order_relaxed);
+      }
+      return n;
+    }
+    bottom_.store(t, std::memory_order_relaxed);
+    return nullptr;
+  }
+  JobNode *Steal() {
+    int64_t t = top_.load(std::memory_order_acquire);
+    const int64_t b = bottom_.load(std::memory_order_acquire);
+    if (t >= b)
+      return nullptr;
+    JobNode *n = buf_[static_cast<size_t>(t & kMask)].load(std::memory_order_relaxed);
+    if (!top_.compare_exchange_strong(t, t + 1, std::memory_order_seq_cst,
+                                      std::memory_order_relaxed)) {
+      return nullptr;
+    }
+    return n;
+  }
+  // Диагностический gauge (может врать под гонкой; точен в покое).
+  int64_t SizeApprox() const {
+    const int64_t d = bottom_.load(std::memory_order_relaxed) -
+                      top_.load(std::memory_order_relaxed);
+    return d > 0 ? d : 0;
+  }
+  // Подсчёт чужих узлов для диагностики (указатели валидны всегда: узлы из
+  // пула хоста, освобождение — только возврат в freelist, не free).
+  size_t CountOwned(uint64_t owner) const {
+    const int64_t t = top_.load(std::memory_order_acquire);
+    const int64_t b = bottom_.load(std::memory_order_acquire);
+    size_t n = 0;
+    for (int64_t i = t; i < b; ++i) {
+      JobNode *node =
+          buf_[static_cast<size_t>(i & kMask)].load(std::memory_order_relaxed);
+      if (node && node->owner_token == owner)
+        ++n;
+    }
+    return n;
+  }
+  // Подсчёт scope-узлов для покоя ScopeExit. Вызывается под mtx_ дренировщика:
+  // повторное использование узла (FreeNode/Evict*) требует mtx_, поэтому поля
+  // узла стабильны во время сканирования; снятый, но ещё не завершённый узел
+  // даёт консервативный «не покой» и сходится по завершении.
+  size_t CountScope(uint64_t scope) const {
+    if (scope == 0)
+      return 0;
+    const int64_t t = top_.load(std::memory_order_acquire);
+    const int64_t b = bottom_.load(std::memory_order_acquire);
+    size_t n = 0;
+    for (int64_t i = t; i < b; ++i) {
+      JobNode *node =
+          buf_[static_cast<size_t>(i & kMask)].load(std::memory_order_relaxed);
+      if (node && node->scope_id == scope)
+        ++n;
+    }
+    return n;
+  }
+};
+
+// Запись ожидания Jobs_Spawn/Jobs_Join2 (host heap, не квота плагина).
+// Несоединённые записи подбирает ScopeExit/CancelByOwner/Shutdown.
+struct JobWait {
+  std::atomic<bool> done{false};
+  std::mutex mtx;
+  std::condition_variable cv;
   uint64_t owner_token = 0;
+  uint64_t scope_id = 0;
+  void MarkDone() {
+    if (!done.exchange(true, std::memory_order_acq_rel)) {
+      std::lock_guard<std::mutex> lock(mtx);
+      cv.notify_all();
+    }
+  }
 };
 
-struct AsyncJobItem {
-  enum class Kind : uint8_t { Single = 0, ParallelSlice = 1 };
-  Kind kind = Kind::Single;
+// Structured scope модуля (Jobs_ScopeEnter/Exit): stop_requested — мягкий
+// (кооперативный, виден в Jobs_YieldNow), счётчик active — жёсткий учёт.
+struct JobScope {
+  uint64_t id = 0;
   uint64_t owner_token = 0;
-  void (*fn)(void *ctx) = nullptr;
-  void *ctx = nullptr;
-  ParallelBatch *batch = nullptr;
+  std::atomic<uint32_t> stop_requested{0};
+  std::atomic<uint32_t> active{0};
+};
+
+struct SnapEntry {
+  uint32_t tick = 0;
+  uint32_t refs = 0; // интерфейс §6.7-М2; наполнение данными — задача [5/8]
 };
 
 struct MainTickJobItem {
@@ -544,8 +708,21 @@ struct MainTickJobItem {
 struct ActiveJobExec {
   std::thread::id tid{};
   uint64_t owner_token = 0;
-  // True for ParallelFor slices (owner may be 0 = unattributed).
+  uint64_t scope_id = 0;
+  // True для ParallelFor-срезов и помощи Join2 (owner может быть 0).
   bool parallel_slice = false;
+  uint8_t lane = 1;
+  void (*fn)(void *ctx) = nullptr;
+  uint64_t enqueue_ns = 0;
+  // Точный ключ Single-узла (уникален на пул); 0 — нет узла (main-tick,
+  // ParallelFor-срезы вызывающего, Range-срезы). Снятие по wait_id вместо
+  // кортежа, а без узла — по расширенному кортежу (tid, fn, enqueue_ns,
+  // owner, scope, lane, slice): два одинаковых Single на одном потоке
+  // (вложенный Join2-helping) в пределах одного тика SteadyNs больше не
+  // снимают чужую запись; классы записей без узла (main-tick/helper/Range)
+  // и чужие owner/scope больше не пересекаются. Ключ диагностический:
+  // остаточное окно — один поток и один тик SteadyNs.
+  uint64_t wait_id = 0;
 };
 
 // moved verbatim: schema_bridge.cpp:1471-1477
@@ -741,6 +918,9 @@ extern thread_local uint8_t *tl_WorkerScratchPtr;
 extern thread_local size_t tl_WorkerOffset;
 extern thread_local bool tl_InWorkerThread;
 extern thread_local uint64_t tl_CurrentOwner;
+// SAM-57: индекс воркера пула (-1 вне пула) и исполняемый узел (YieldNow).
+extern thread_local int tl_WorkerIndex;
+extern thread_local JobNode *tl_CurrentNode;
 extern HostJobSystem g_JobSystem;
 extern std::mutex g_DynSchemaMtx;
 extern std::unordered_map<const void *, DynamicClassMeta> g_DynClassCache;
@@ -983,14 +1163,52 @@ void UninterceptNetForModule(
 // Method bodies see the externs/declarations above.
 // moved verbatim: schema_bridge.cpp:924-1405
 class HostJobSystem {
-  std::mutex mtx_;
+  // SAM-57: work-stealing пул (§6.1): 4–10 воркеров (игровой поток вне пула),
+  // у каждого Chase-Lev deque (owner LIFO / steal FIFO), глобальный MPMC
+  // injector с тремя полосами, парковка на condvar без спина и thundering
+  // herd (notify_one при инъекции, notify_all при fork).
+  static constexpr uint32_t kMinWorkers = 4;
+  static constexpr uint32_t kMaxWorkers = 10;
+  static constexpr int kStealTries = 4;
+  static constexpr uint64_t kScopeDrainTimeoutNs = 10'000'000'000ULL;
+  // Таймаут owner-дренирования (§6.4 Р7): тот же бюджет, что у scope —
+  // зависший owner без scope не блокирует reload/unload навсегда.
+  static constexpr uint64_t kOwnerDrainTimeoutNs = 10'000'000'000ULL;
+  static constexpr uint64_t kDrainDiagThresholdNs = 500'000'000ULL;
+  // Потолок waits_: сверх него SubmitDesc подбирает завершённые (done) записи,
+  // оставленные fire-and-forget без Join2. In-flight записи не трогаем.
+  static constexpr size_t kMaxWaits = 4096;
+
+  mutable std::mutex mtx_;
   std::condition_variable work_cv_;
   std::condition_variable cancel_cv_;
   std::vector<std::thread> workers_;
-  std::deque<AsyncJobItem> async_queue_;
+  std::vector<std::unique_ptr<ChaseLevDeque>> deques_;
+  // MPMC injector: индекс = dota::Lane (0=Critical, 1=Default, 2=Background).
+  std::array<std::deque<JobNode *>, 3> injector_;
+  uint32_t parked_ = 0; // под mtx_: сколько воркеров спит на work_cv_
   std::deque<MainTickJobItem> main_tick_queue_;
   std::vector<ActiveJobExec> active_execs_;
+  std::unordered_map<uint64_t, std::shared_ptr<JobWait>> waits_;
+  std::unordered_map<uint64_t, JobScope> scopes_; // scope_id -> scope
+  // owner -> стек scope (вершина — текущий; задачи владельца приписываются ей)
+  std::unordered_map<uint64_t, std::vector<uint64_t>> owner_scopes_;
+  std::unordered_map<uint64_t, SnapEntry> snaps_;
+  std::unordered_map<uint64_t, bool> cancelled_owners_; // жёсткая отмена: drop
+  // Scope на выходе (ScopeExit): queued-узлы scope в деках воркеров сбрасываются
+  // при взятии (drop, как cancelled_owners_), injector-узлы выселяет EvictScope.
+  std::unordered_set<uint64_t> exiting_scopes_;
+  std::vector<JobNode *> node_free_; // пул узлов хоста (не квота плагина)
+  std::unordered_set<RangeBatch *> live_batches_; // force-finish в Shutdown
   uint64_t next_main_seq_ = 1;
+  uint64_t next_job_id_ = 1;
+  uint64_t next_scope_id_ = 1;
+  uint64_t next_snap_id_ = 1;
+  // 0 = default; иначе SetWorkerCount (4–10) или SetWorkerCountForTest (1–10).
+  uint32_t configured_workers_ = 0;
+  std::atomic<uint32_t> pool_tick_{0};
+  std::atomic<uint64_t> tick_start_ns_{0};
+  std::atomic<uint64_t> tick_budget_ns_{33333333ULL};
   std::atomic<uint64_t> main_tick_drained_count_{0};
   // Latch of the thread that drives DrainMainTickJobs (the game/main
   // thread). Refreshed on every drain; also latched by the first thread
@@ -1005,6 +1223,59 @@ class HostJobSystem {
     std::array<uint8_t, kWorkerScratchCap> data{};
   };
 
+  static uint64_t SteadyNs() noexcept {
+    return static_cast<uint64_t>(
+        std::chrono::duration_cast<std::chrono::nanoseconds>(
+            std::chrono::steady_clock::now().time_since_epoch())
+            .count());
+  }
+
+  // SAM-57: default min(hw-1, 8), но не ниже 4 и не выше 10.
+  static uint32_t DefaultWorkerCount() noexcept {
+    const uint32_t hw = std::thread::hardware_concurrency();
+    uint32_t base = hw == 0 ? 6u : (hw > 1u ? hw - 1u : 1u);
+    if (base > 8u)
+      base = 8u;
+    return (std::clamp)(base, kMinWorkers, kMaxWorkers);
+  }
+
+  uint32_t TargetWorkerCountLocked() const noexcept {
+    // 1 – kMaxWorkers: продовый SetWorkerCount пропускает только 4–10, а
+    // тестовый крюк SetWorkerCountForTest — 1–10, поэтому configured 1–3
+    // означает бенч-базлайн (§12) и обязан учитываться, а не подменяться
+    // дефолтом. 0 = не настроено → DefaultWorkerCount().
+    if (configured_workers_ >= 1 && configured_workers_ <= kMaxWorkers) {
+      return configured_workers_;
+    }
+    return DefaultWorkerCount();
+  }
+
+  // Хост-конфигурация N до старта (4–10; дефолт DefaultWorkerCount 4–10).
+  // Вне диапазона — false без эффекта. N=1 — только бенч-базлайн §12 через
+  // тестовый крюк SetWorkerCountForTest; продовый хост на N<4 не
+  // конфигурируется. После старта — false, без эффекта.
+  bool SetWorkerCount(uint32_t n) {
+    std::lock_guard<std::mutex> lock(mtx_);
+    if (started_)
+      return false;
+    if (n < kMinWorkers || n > kMaxWorkers)
+      return false;
+    configured_workers_ = n;
+    return true;
+  }
+
+  // Тестовый крюк для бенч-базлайна N=1 (§12): 1–10, вне тестов не
+  // использовать. После старта — false, без эффекта.
+  bool SetWorkerCountForTest(uint32_t n) {
+    std::lock_guard<std::mutex> lock(mtx_);
+    if (started_)
+      return false;
+    if (n < 1 || n > kMaxWorkers)
+      return false;
+    configured_workers_ = n;
+    return true;
+  }
+
   void EnsureStartedLocked() {
     if (!main_tid_set_) {
       main_tid_ = std::this_thread::get_id();
@@ -1019,106 +1290,399 @@ class HostJobSystem {
                            reinterpret_cast<LPCWSTR>(&GetSchemaBridge), &mod)) {
       self_module_ = mod;
     }
-    uint32_t hw = std::thread::hardware_concurrency();
-    uint32_t n = (std::clamp)(hw > 0 ? hw - 1u : 1u, 1u, 8u);
+    const uint32_t n = TargetWorkerCountLocked();
     started_ = true;
     workers_.reserve(n);
+    deques_.reserve(n);
     for (uint32_t i = 0; i < n; ++i) {
-      workers_.emplace_back([this]() { WorkerLoop(); });
+      deques_.emplace_back(new ChaseLevDeque());
+      workers_.emplace_back([this, i]() { WorkerLoop(i); });
     }
   }
 
-  void EraseActiveExecLocked(std::thread::id tid, uint64_t owner_token,
-                             bool parallel_slice) {
+  JobNode *AllocNode() {
+    std::lock_guard<std::mutex> lock(mtx_);
+    if (!node_free_.empty()) {
+      JobNode *n = node_free_.back();
+      node_free_.pop_back();
+      return n;
+    }
+    return new (std::nothrow) JobNode();
+  }
+
+  // Сброс узла — строго под mtx_: CountOwned/CountScope дренировщика читают
+  // owner_token/scope_id узлов в деках под тем же mtx_; сброс до лока —
+  // формальная гонка (скан мог увидеть полуобнулённый узел). Повторное
+  // использование узла из freelist тоже требует mtx_ (AllocNode), поэтому
+  // инвариант «поля узла стабильны вне mtx_» держится.
+  void FreeNode(JobNode *n) {
+    if (!n)
+      return;
+    std::lock_guard<std::mutex> lock(mtx_);
+    *n = JobNode{};
+    if (node_free_.size() < 4096) {
+      node_free_.push_back(n);
+    } else {
+      delete n;
+    }
+  }
+
+  // Без учёта (только Shutdown: батчи/ожидания мёртвых стеков трогать нельзя).
+  void AbandonNode(JobNode *n) {
+    if (!n)
+      return;
+    *n = JobNode{};
+    node_free_.push_back(n);
+  }
+
+  void PushActiveExec(const ActiveJobExec &e) {
+    std::lock_guard<std::mutex> lock(mtx_);
+    active_execs_.push_back(e);
+  }
+
+  void EraseActiveExec(const ActiveJobExec &e) {
+    std::lock_guard<std::mutex> lock(mtx_);
     for (size_t i = active_execs_.size(); i > 0; --i) {
-      if (active_execs_[i - 1].tid == tid &&
-          active_execs_[i - 1].owner_token == owner_token &&
-          active_execs_[i - 1].parallel_slice == parallel_slice) {
+      const ActiveJobExec &c = active_execs_[i - 1];
+      const bool match =
+          (e.wait_id != 0)
+              ? (c.tid == e.tid && c.wait_id == e.wait_id)
+              : (c.tid == e.tid && c.fn == e.fn &&
+                 c.enqueue_ns == e.enqueue_ns &&
+                 c.owner_token == e.owner_token &&
+                 c.scope_id == e.scope_id && c.lane == e.lane &&
+                 c.parallel_slice == e.parallel_slice);
+      if (match) {
         active_execs_.erase(active_execs_.begin() +
                             static_cast<ptrdiff_t>(i - 1));
+        cancel_cv_.notify_all();
+        return;
+      }
+    }
+  }
+
+  // Вершина scope-стека владельца (под mtx_).
+  uint64_t TopScopeLocked(uint64_t owner) const {
+    if (owner == 0)
+      return 0;
+    auto it = owner_scopes_.find(owner);
+    if (it == owner_scopes_.end() || it->second.empty())
+      return 0;
+    return it->second.back();
+  }
+
+  bool IsCancelledLocked(uint64_t owner) const {
+    return owner != 0 && cancelled_owners_.find(owner) != cancelled_owners_.end();
+  }
+
+  bool IsScopeExitingLocked(uint64_t scope) const {
+    return scope != 0 && exiting_scopes_.find(scope) != exiting_scopes_.end();
+  }
+
+  // Полосы: Critical(0) > Default(1) > Background(2). Background идёт только
+  // при пустых остальных (проверяется порядком обхода).
+  JobNode *InjectorPopLocked() {
+    for (size_t lane = 0; lane < 3; ++lane) {
+      auto &q = injector_[lane];
+      if (!q.empty()) {
+        JobNode *n = q.front();
+        q.pop_front();
+        return n;
+      }
+    }
+    return nullptr;
+  }
+
+  JobNode *InjectorPop() {
+    std::lock_guard<std::mutex> lock(mtx_);
+    return InjectorPopLocked();
+  }
+
+  // Только Critical-полоса injector (§6.7-М4: Critical первый глобально).
+  // Воркер/помощник опрашивают её до собственного deque, иначе Default-бэклог
+  // воркера задерживает чужой Critical, а приоритет действует лишь внутри
+  // injector. Пустой Critical — nullptr без побочных эффектов.
+  JobNode *InjectorPopCritical() {
+    std::lock_guard<std::mutex> lock(mtx_);
+    auto &q = injector_[0];
+    if (q.empty())
+      return nullptr;
+    JobNode *n = q.front();
+    q.pop_front();
+    return n;
+  }
+
+  // Random victim, до kStealTries попыток (steal FIFO — крадётся самая
+  // крупная/старая задача). Возвращает nullptr при пустом пуле.
+  JobNode *TrySteal(uint32_t self, std::mt19937 &rng) {
+    const size_t n = deques_.size();
+    if (n <= 1)
+      return nullptr;
+    std::uniform_int_distribution<size_t> pick(0, n - 1);
+    for (int k = 0; k < kStealTries; ++k) {
+      const size_t victim = pick(rng);
+      if (victim == self)
+        continue;
+      if (JobNode *stolen = deques_[victim]->Steal())
+        return stolen;
+    }
+    return nullptr;
+  }
+
+  // Подтверждает scope узла (под mtx_): счётчик active scope растёт, узел не
+  // теряется для ScopeExit; scope закрытого/неизвестного scope сбрасывается в 0.
+  void RetainScopeLocked(JobNode *n) {
+    if (n->scope_id == 0)
+      return;
+    auto it = scopes_.find(n->scope_id);
+    if (it != scopes_.end())
+      it->second.active.fetch_add(1, std::memory_order_relaxed);
+    else
+      n->scope_id = 0;
+  }
+
+  // Приписывает узел вершине scope-стека владельца (под mtx_): счётчик active
+  // scope растёт атомарно с постановкой, узел не теряется для ScopeExit.
+  void AttachScopeLocked(JobNode *n) {
+    n->scope_id = TopScopeLocked(n->owner_token);
+    RetainScopeLocked(n);
+  }
+
+  // Маршрутизация узла: Default с воркера — в свой дек (LIFO-локальность),
+  // Critical/Background и всё извне пула — в injector (точный порядок полос).
+  // PushBottom потокобезопасен сам по себе; injector и побудка — под mtx_.
+  // wake_all — каскад при fork (RunRange): работа сразу видна всем спящим.
+  void RouteNode(JobNode *n, bool wake_all = false) {
+    bool to_deque = false;
+    if (n->lane == 1 && tl_WorkerIndex >= 0 &&
+        static_cast<size_t>(tl_WorkerIndex) < deques_.size()) {
+      to_deque = deques_[static_cast<size_t>(tl_WorkerIndex)]->PushBottom(n);
+    }
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      if (!to_deque)
+        injector_[n->lane > 2 ? 1 : n->lane].push_back(n);
+      // Work-announcement: без thundering herd, кроме каскада при fork.
+      if (parked_ > 0) {
+        if (wake_all)
+          work_cv_.notify_all();
+        else
+          work_cv_.notify_one();
+      }
+    }
+  }
+
+  // Scope приписывается по вершине стека владельца на момент submit'а.
+  void SubmitNode(JobNode *n) {
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      AttachScopeLocked(n);
+    }
+    RouteNode(n);
+  }
+
+  // Учёт завершения Single-узла: ожидание Join2 + счётчик scope + будильники.
+  // Вызывается под mtx_.
+  void CompleteSingleLocked(JobNode *n) {
+    if (n->wait_id != 0) {
+      auto it = waits_.find(n->wait_id);
+      if (it != waits_.end())
+        it->second->MarkDone();
+    }
+    if (n->scope_id != 0) {
+      auto it = scopes_.find(n->scope_id);
+      if (it != scopes_.end())
+        it->second.active.fetch_sub(1, std::memory_order_acq_rel);
+    }
+    cancel_cv_.notify_all();
+  }
+
+  // Сброс узла (жёсткая отмена владельца): выполнение пропускается, учёт
+  // (JoinWait/batch/scope) проводится как за выполненный.
+  void DropNode(JobNode *n) {
+    if (!n)
+      return;
+    if (n->kind == JobNode::Kind::Range && n->batch) {
+      const uint32_t len =
+          n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
+      n->batch->CreditDone(len);
+    }
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      CompleteSingleLocked(n);
+    }
+    FreeNode(n);
+  }
+
+  // Исполнение диапазона с adaptive splitting: большой интервал делится
+  // пополам (остаток — в свой дек / injector), выполняется своя половина.
+  void RunRange(JobNode *n) {
+    RangeBatch *batch = n->batch;
+    if (!batch) {
+      std::lock_guard<std::mutex> lock(mtx_);
+      CompleteSingleLocked(n);
+      return;
+    }
+    uint32_t lo = n->range_lo;
+    uint32_t hi = n->range_hi;
+    uint32_t split_min = batch->grain * 4u + 1u;
+    if (batch->min_batch > split_min)
+      split_min = batch->min_batch;
+    while (hi - lo > split_min) {
+      const uint32_t mid = lo + (hi - lo) / 2u;
+      JobNode *rest = AllocNode();
+      if (!rest)
         break;
+      *rest = JobNode{};
+      rest->kind = JobNode::Kind::Range;
+      rest->range_fn = n->range_fn;
+      rest->range_ctx = n->range_ctx;
+      rest->range_lo = mid;
+      rest->range_hi = hi;
+      rest->batch = batch;
+      rest->owner_token = n->owner_token;
+      rest->scope_id = n->scope_id;
+      rest->lane = n->lane;
+      rest->deadline_tick = n->deadline_tick;
+      rest->enqueue_ns = n->enqueue_ns;
+      {
+        std::lock_guard<std::mutex> lock(mtx_);
+        RetainScopeLocked(rest); // остаток наследует scope делимого интервала
+      }
+      RouteNode(rest, true); // каскад при fork: работа сразу видна всем спящим
+      hi = mid;
+    }
+    for (uint32_t i = lo; i < hi; ++i) {
+      InvokeJobParItemSEH(n->range_fn, n->range_ctx, i);
+      tl_WorkerOffset = 0;
+    }
+    batch->CreditDone(hi - lo);
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      if (n->scope_id != 0) {
+        auto it = scopes_.find(n->scope_id);
+        if (it != scopes_.end())
+          it->second.active.fetch_sub(1, std::memory_order_acq_rel);
+      }
+      cancel_cv_.notify_all();
+    }
+  }
+
+  void RunNode(JobNode *n) {
+    if (!n)
+      return;
+    bool hard_cancelled = false;
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      hard_cancelled = IsCancelledLocked(n->owner_token) ||
+                       IsScopeExitingLocked(n->scope_id);
+      // Мягкий stop scope (как в Jobs_YieldNow): задача с поднятым флагом до
+      // старта не исполняется — сбрасывается с точным учётом, а не
+      // выполняется полностью.
+      if (!hard_cancelled && n->scope_id != 0) {
+        auto it = scopes_.find(n->scope_id);
+        if (it != scopes_.end() &&
+            it->second.stop_requested.load(std::memory_order_acquire) != 0)
+          hard_cancelled = true;
       }
     }
+    // Кооперативные границы (зеркало Jobs_YieldNow): stop уже поднят или
+    // дедлайн прошёл до старта — не исполняем.
+    if (!hard_cancelled && n->stop_flag && *n->stop_flag != 0)
+      hard_cancelled = true;
+    if (!hard_cancelled && n->deadline_tick != 0 &&
+        pool_tick_.load(std::memory_order_acquire) > n->deadline_tick)
+      hard_cancelled = true;
+    if (hard_cancelled) {
+      DropNode(n);
+      return;
+    }
+    ActiveJobExec exec{};
+    exec.tid = std::this_thread::get_id();
+    exec.owner_token = n->owner_token;
+    exec.scope_id = n->scope_id;
+    exec.parallel_slice = (n->kind == JobNode::Kind::Range);
+    exec.lane = n->lane;
+    exec.fn = (n->kind == JobNode::Kind::Range) ? nullptr : n->fn;
+    exec.enqueue_ns = n->enqueue_ns;
+    exec.wait_id = n->wait_id; // точный ключ снятия (Range: 0 → кортеж)
+    PushActiveExec(exec);
+
+    JobNode *prev_node = tl_CurrentNode;
+    const uint64_t prev_owner = tl_CurrentOwner;
+    tl_CurrentNode = n;
+    tl_CurrentOwner = n->owner_token;
+    tl_WorkerOffset = 0;
+    if (n->kind == JobNode::Kind::Single) {
+      if (n->fn) {
+        void *arg = (n->inline_size != 0) ? static_cast<void *>(n->inline_state)
+                                         : n->ctx;
+        InvokeJobVoidSEH(n->fn, arg);
+      }
+      tl_WorkerOffset = 0;
+      {
+        std::lock_guard<std::mutex> lock(mtx_);
+        CompleteSingleLocked(n);
+      }
+    } else {
+      RunRange(n);
+    }
+    tl_CurrentNode = prev_node;
+    tl_CurrentOwner = prev_owner;
+    EraseActiveExec(exec);
+    FreeNode(n);
   }
 
-  void WorkerLoop() {
+  void WorkerLoop(uint32_t self) {
     auto scratch = std::make_unique<WorkerScratchBlock>();
     tl_WorkerScratchPtr = scratch->data.data();
     tl_WorkerOffset = 0;
     tl_InWorkerThread = true;
+    tl_WorkerIndex = static_cast<int>(self);
+    std::mt19937 rng(self * 2654435761u + 0x9E3779B9u);
 
     for (;;) {
-      AsyncJobItem item{};
+      // §6.7-М4: Critical глобально первый — даже перед собственным Default.
+      if (JobNode *n = InjectorPopCritical()) {
+        RunNode(n);
+        continue;
+      }
+      if (JobNode *n = deques_[self]->PopBottom()) { // owner LIFO
+        RunNode(n);
+        continue;
+      }
+      if (JobNode *n = TrySteal(self, rng)) { // воры FIFO
+        RunNode(n);
+        continue;
+      }
+      if (JobNode *n = InjectorPop()) { // внешний мир, порядок полос
+        RunNode(n);
+        continue;
+      }
+      // Парковка: финальный свип уже сделан выше (pop/steal/injector), ждём
+      // work-announcement без спина. Предикат перепроверяет дек и injector
+      // под mtx_, поэтому потерянных побудок нет.
       {
         std::unique_lock<std::mutex> lock(mtx_);
-        work_cv_.wait(lock, [this]() {
+        if (stopping_.load(std::memory_order_acquire))
+          break;
+        if (!injector_[0].empty() || !injector_[1].empty() ||
+            !injector_[2].empty() || deques_[self]->SizeApprox() > 0)
+          continue;
+        ++parked_;
+        work_cv_.wait(lock, [this, self]() {
           return stopping_.load(std::memory_order_acquire) ||
-                 !async_queue_.empty();
+                 !injector_[0].empty() || !injector_[1].empty() ||
+                 !injector_[2].empty() || deques_[self]->SizeApprox() > 0;
         });
-        if (stopping_.load(std::memory_order_acquire) && async_queue_.empty()) {
-          break;
-        }
-        item = async_queue_.front();
-        async_queue_.pop_front();
-        if (item.kind == AsyncJobItem::Kind::Single) {
-          active_execs_.push_back(
-              {std::this_thread::get_id(), item.owner_token, false});
-        } else if (item.kind == AsyncJobItem::Kind::ParallelSlice &&
-                   item.batch) {
-          // Track parallel slices like Single jobs so CancelByOwner waits
-          // for them. The batch outlives this entry: the ParallelFor caller
-          // stays blocked until active_or_pending_workers reaches zero.
-          active_execs_.push_back(
-              {std::this_thread::get_id(), item.batch->owner_token, true});
-        }
-      }
-
-      tl_WorkerOffset = 0;
-      if (item.kind == AsyncJobItem::Kind::Single) {
-        if (item.fn) {
-          tl_CurrentOwner = item.owner_token;
-          InvokeJobVoidSEH(item.fn, item.ctx);
-          tl_CurrentOwner = 0;
-        }
-        tl_WorkerOffset = 0;
-        {
-          std::lock_guard<std::mutex> lock(mtx_);
-          EraseActiveExecLocked(std::this_thread::get_id(), item.owner_token,
-                                false);
-          cancel_cv_.notify_all();
-        }
-      } else if (item.kind == AsyncJobItem::Kind::ParallelSlice && item.batch) {
-        ParallelBatch *batch = item.batch;
-        for (;;) {
-          uint32_t beg = batch->next_idx.fetch_add(batch->grain,
-                                                   std::memory_order_relaxed);
-          if (beg >= batch->count)
-            break;
-          uint32_t end = (std::min)(batch->count, beg + batch->grain);
-          for (uint32_t i = beg; i < end; ++i) {
-            InvokeJobParItemSEH(batch->fn, batch->ctx, i);
-            tl_WorkerOffset = 0;
-          }
-        }
-        tl_WorkerOffset = 0;
-        {
-          std::lock_guard<std::mutex> lock(mtx_);
-          EraseActiveExecLocked(std::this_thread::get_id(), batch->owner_token,
-                                true);
-          if (batch->active_or_pending_workers > 0) {
-            --batch->active_or_pending_workers;
-          }
-          if (batch->active_or_pending_workers == 0) {
-            batch->done_cv.notify_all();
-          }
-          cancel_cv_.notify_all();
-        }
+        --parked_;
       }
     }
 
     tl_WorkerScratchPtr = nullptr;
     tl_WorkerOffset = 0;
     tl_InWorkerThread = false;
+    tl_WorkerIndex = -1;
   }
 
 public:
@@ -1127,8 +1691,11 @@ public:
              g_HostProcessTerminating.load(std::memory_order_acquire));
   }
 
+  // min_batch (п.5, Jobs_ParallelForEx): пол разреза при stealing-сплите —
+  // вор не делит интервал мельче min_batch. 0 = эвристика хоста (как раньше,
+  // путь Jobs_ParallelFor без изменений).
   void ParallelFor(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
-                   void *ctx) {
+                   void *ctx, uint32_t min_batch = 0) {
     if (!fn || count == 0)
       return;
     if (tl_InWorkerThread || count == 1 ||
@@ -1141,7 +1708,7 @@ public:
       return;
     }
 
-    ParallelBatch batch{};
+    RangeBatch batch{};
     batch.fn = fn;
     batch.ctx = ctx;
     batch.count = count;
@@ -1150,89 +1717,114 @@ public:
     // plugin ParallelFor calls from inside a job are attributable.
     // Direct calls from unowned threads stay 0 (unattributed).
     batch.owner_token = tl_CurrentOwner;
-    uint32_t queued_helpers = 0;
     {
       std::lock_guard<std::mutex> lock(mtx_);
       EnsureStartedLocked();
-      uint32_t n_workers = static_cast<uint32_t>(workers_.size());
+      const uint32_t n_workers = static_cast<uint32_t>(workers_.size());
       if (n_workers > 0 && !stopping_.load(std::memory_order_acquire)) {
+        // Стартовый grain по числу сущностей (§6.1): воры делят дальше сами.
         batch.grain = (std::max)(1u, count / ((n_workers + 1u) * 4u));
-        uint32_t max_tasks = (count + batch.grain - 1u) / batch.grain;
-        queued_helpers =
-            (std::min)(n_workers, max_tasks > 1u ? max_tasks - 1u : 0u);
-        batch.active_or_pending_workers = queued_helpers;
-        for (uint32_t w = 0; w < queued_helpers; ++w) {
-          AsyncJobItem item{};
-          item.kind = AsyncJobItem::Kind::ParallelSlice;
-          item.owner_token = batch.owner_token;
-          item.batch = &batch;
-          async_queue_.push_front(item);
-        }
+        batch.min_batch = min_batch;
       }
+      live_batches_.insert(&batch);
     }
-    if (queued_helpers > 0) {
-      work_cv_.notify_all();
+    // Начальная нарезка крупными чанками в injector (Default); воры и
+    // помогающий вызывающий делят их пополам при краже/взятии.
+    const uint32_t chunk = batch.grain * 4u + 1u;
+    for (uint32_t lo = 0; lo < count; lo += chunk) {
+      JobNode *n = AllocNode();
+      if (!n) {
+        // Пул узлов исчерпан (практически недостижимо): остаток — инлайн,
+        // учёт — напрямую, без потери индексов.
+        for (uint32_t i = lo; i < count; ++i)
+          InvokeJobParItemSEH(fn, ctx, i);
+        batch.CreditDone(count - lo);
+        break;
+      }
+      *n = JobNode{};
+      n->kind = JobNode::Kind::Range;
+      n->range_fn = fn;
+      n->range_ctx = ctx;
+      n->range_lo = lo;
+      n->range_hi = (std::min)(count, lo + chunk);
+      n->batch = &batch;
+      n->owner_token = batch.owner_token;
+      n->lane = 1;
+      n->enqueue_ns = SteadyNs();
+      SubmitNode(n);
+    }
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      work_cv_.notify_all(); // каскад при fork
     }
 
+    // Помогающий вызывающий: исполняет чужую работу вместо ожидания, как в
+    // rayon join. Регистрируемся в active, чтобы CancelByOwner видел и нас
+    // (иначе срез вызывающего невидим для дренирования при unload).
+    ActiveJobExec help_exec{};
+    help_exec.tid = std::this_thread::get_id();
+    help_exec.owner_token = batch.owner_token;
+    help_exec.parallel_slice = true;
+    help_exec.lane = 1;
+    help_exec.fn = nullptr;
+    help_exec.enqueue_ns = SteadyNs();
+    PushActiveExec(help_exec);
     for (;;) {
-      uint32_t beg =
-          batch.next_idx.fetch_add(batch.grain, std::memory_order_relaxed);
-      if (beg >= count)
+      bool finished = false;
+      {
+        std::lock_guard<std::mutex> lock(batch.mtx);
+        finished = batch.finished;
+      }
+      if (finished)
         break;
-      uint32_t end = (std::min)(count, beg + batch.grain);
-      for (uint32_t i = beg; i < end; ++i) {
-        InvokeJobParItemSEH(fn, ctx, i);
+      if (JobNode *n = HelpOnce()) {
+        RunNode(n);
+        continue;
       }
+      std::unique_lock<std::mutex> lock(batch.mtx);
+      batch.done_cv.wait_for(lock, std::chrono::milliseconds(1),
+                             [&batch]() { return batch.finished; });
     }
-
-    if (queued_helpers > 0) {
-      std::unique_lock<std::mutex> lock(mtx_);
-      for (auto it = async_queue_.begin(); it != async_queue_.end();) {
-        if (it->kind == AsyncJobItem::Kind::ParallelSlice &&
-            it->batch == &batch) {
-          it = async_queue_.erase(it);
-          if (batch.active_or_pending_workers > 0) {
-            --batch.active_or_pending_workers;
-          }
-        } else {
-          ++it;
-        }
-      }
-      batch.done_cv.wait(
-          lock, [&batch]() { return batch.active_or_pending_workers == 0; });
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      live_batches_.erase(&batch);
     }
+    EraseActiveExec(help_exec);
   }
 
+  // Старый путь Jobs_EnqueueAsync поверх Spawn: полоса Default, без inline-state.
   void EnqueueAsync(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
     if (!fn || g_InDllDetach.load(std::memory_order_acquire))
       return;
     // Decide under the lock, invoke outside it: running plugin code while
     // holding mtx_ would serialize the pool and risk lock-order inversion
     // with jobs that re-enter the job system.
-    bool run_inline = false;
+    bool pool_empty = false;
     {
       std::lock_guard<std::mutex> lock(mtx_);
       if (stopping_.load(std::memory_order_acquire))
         return;
       EnsureStartedLocked();
-      if (workers_.empty()) {
-        run_inline = true;
-      } else {
-        AsyncJobItem item{};
-        item.kind = AsyncJobItem::Kind::Single;
-        item.owner_token = owner_token;
-        item.fn = fn;
-        item.ctx = ctx;
-        async_queue_.push_back(item);
-      }
+      pool_empty = workers_.empty();
     }
-    if (run_inline) {
+    JobNode *n = pool_empty ? nullptr : AllocNode();
+    if (!n) {
+      // Пул не стартовал (detach/shutdown): инлайн, как раньше.
+      JobNode *prev_node = tl_CurrentNode;
+      tl_CurrentNode = nullptr;
       tl_CurrentOwner = owner_token;
       InvokeJobVoidSEH(fn, ctx);
       tl_CurrentOwner = 0;
-    } else {
-      work_cv_.notify_one();
+      tl_CurrentNode = prev_node;
+      return;
     }
+    *n = JobNode{};
+    n->fn = fn;
+    n->ctx = ctx;
+    n->owner_token = owner_token;
+    n->lane = 1;
+    n->enqueue_ns = SteadyNs();
+    SubmitNode(n);
   }
 
   void EnqueueMainTick(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
@@ -1249,32 +1841,44 @@ public:
     main_tick_queue_.push_back(item);
   }
 
-  // Evicts queued work owned by owner_token. Erasing a queued
-  // ParallelSlice also retires its pending-worker slot so the owning
-  // ParallelFor's done_cv accounting stays exact. Returns evicted count.
-  size_t EraseQueuedOwnedLocked(uint64_t owner_token) {
+  // Общий цикл выселения из injector (под mtx_): предикат выбирает узлы
+  // (owner vs scope). Учёт — как за выполненные (batch/scope/wait), сброс —
+  // вручную в freelist (FreeNode лочит mtx_, мы уже под ним).
+  // Background-полоса первая (первая жертва отмены, §6.7-М4), затем остальные.
+  template <typename Pred> size_t EvictIfLocked(Pred &&match) {
     size_t erased = 0;
-    for (auto it = async_queue_.begin(); it != async_queue_.end();) {
-      const bool owned_single = it->kind == AsyncJobItem::Kind::Single &&
-                                it->owner_token == owner_token;
-      const bool owned_slice = it->kind == AsyncJobItem::Kind::ParallelSlice &&
-                               it->batch &&
-                               it->batch->owner_token == owner_token;
-      if (owned_single || owned_slice) {
-        if (owned_slice) {
-          if (it->batch->active_or_pending_workers > 0) {
-            --it->batch->active_or_pending_workers;
-          }
-          if (it->batch->active_or_pending_workers == 0) {
-            it->batch->done_cv.notify_all();
+    for (size_t lane = 2; lane < 3; --lane) {
+      auto &q = injector_[lane];
+      for (auto it = q.begin(); it != q.end();) {
+        if (match(*it)) {
+          JobNode *n = *it;
+          it = q.erase(it);
+          if (n->kind == JobNode::Kind::Range && n->batch) {
+            const uint32_t len =
+                n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
+            n->batch->CreditDone(len);
           }
+          CompleteSingleLocked(n);
+          *n = JobNode{};
+          node_free_.push_back(n);
+          ++erased;
+        } else {
+          ++it;
         }
-        it = async_queue_.erase(it);
-        ++erased;
-      } else {
-        ++it;
       }
+      if (lane == 0)
+        break;
     }
+    return erased;
+  }
+
+  // Evicts queued work owned by owner_token. Erasing a queued
+  // ParallelSlice also retires its pending-worker slot so the owning
+  // ParallelFor's done_cv accounting stays exact. Returns evicted count.
+  size_t EvictOwnedLocked(uint64_t owner_token) {
+    size_t erased = EvictIfLocked([owner_token](const JobNode *n) {
+      return n->owner_token == owner_token;
+    });
     auto mt_new_end =
         std::remove_if(main_tick_queue_.begin(), main_tick_queue_.end(),
                        [owner_token](const MainTickJobItem &j) {
@@ -1286,14 +1890,13 @@ public:
     return erased;
   }
 
-  // True while owner_token still has in-flight work visible to a thread
-  // other than self_tid: active Singles of the owner, active slices
-  // attributed to the owner, or unattributed (owner 0) active slices.
-  // Unattributed slices are stack-bound synchronous ParallelFor work that
-  // must finish before any module unload, so they are waited on
-  // conservatively.
-  bool HasOwnedInflightLocked(uint64_t owner_token,
-                              const std::thread::id &self_tid) const {
+  // True, пока у owner_token есть активная работа, видимая не только потоку
+  // self_tid: активные Singles владельца + активные срезы, приписанные
+  // владельцу, + неприписанные (owner 0) срезы. Неприписанные — стековый
+  // синхронный ParallelFor, обязанный завершиться до unload: ждём
+  // консервативно (наследие прежней семантики).
+  bool HasOwnedActiveLocked(uint64_t owner_token,
+                            const std::thread::id &self_tid) const {
     for (const auto &act : active_execs_) {
       if (act.tid == self_tid)
         continue;
@@ -1307,54 +1910,250 @@ public:
     return false;
   }
 
-  bool HasOwnedQueuedLocked(uint64_t owner_token) const {
-    for (const auto &j : async_queue_) {
-      if (j.kind == AsyncJobItem::Kind::Single && j.owner_token == owner_token)
+  bool HasOwnedInjectorLocked(uint64_t owner_token) const {
+    for (const auto &q : injector_) {
+      for (const JobNode *n : q) {
+        if (n && n->owner_token == owner_token)
+          return true;
+      }
+    }
+    return false;
+  }
+
+  bool HasOwnedScopeActiveLocked(uint64_t scope_id,
+                                 const std::thread::id &self_tid) const {
+    if (scope_id == 0)
+      return false;
+    for (const auto &act : active_execs_) {
+      if (act.tid == self_tid)
+        continue;
+      if (act.scope_id == scope_id)
         return true;
-      if (j.kind == AsyncJobItem::Kind::ParallelSlice && j.batch &&
-          j.batch->owner_token == owner_token)
+    }
+    return false;
+  }
+
+  // Жёсткий учёт scope: active растёт в RetainScopeLocked (submit/сплит) и
+  // падает в CompleteSingleLocked (finish/drop/evict) — всё под mtx_, поэтому
+  // active==0 означает «нет неудавленных узлов scope» даже между приписыванием
+  // scope и постановкой в очередь (это окно сканы очередей не видят).
+  // Собственные active_execs_ вызывающего вычитаются: дренировщик внутри
+  // своей же задачи сходится, как HasOwned*Locked (исключают self_tid), —
+  // иначе ScopeExit из собственной задачи всегда уходил бы в карантин.
+  bool ScopeQuietLocked(uint64_t scope_id,
+                        const std::thread::id &self_tid) const {
+    if (scope_id == 0)
+      return true;
+    uint32_t self_n = 0;
+    for (const auto &act : active_execs_) {
+      if (act.tid == self_tid && act.scope_id == scope_id)
+        ++self_n;
+    }
+    auto it = scopes_.find(scope_id);
+    const uint32_t active =
+        (it != scopes_.end())
+            ? it->second.active.load(std::memory_order_acquire)
+            : 0;
+    return active <= self_n &&
+           !HasOwnedScopeActiveLocked(scope_id, self_tid) &&
+           !HasOwnedScopeQueuedLocked(scope_id);
+  }
+
+  // Покой scope: injector + деки воркеров. Деки сканируются под mtx_
+  // дренировщика (повторное использование узла требует mtx_), снятый, но ещё
+  // не завершённый узел даёт консервативный «не покой».
+  bool HasOwnedScopeQueuedLocked(uint64_t scope_id) const {
+    if (scope_id == 0)
+      return false;
+    for (const auto &q : injector_) {
+      for (const JobNode *n : q) {
+        if (n && n->scope_id == scope_id)
+          return true;
+      }
+    }
+    for (const auto &dq : deques_) {
+      if (dq && dq->CountScope(scope_id) != 0)
         return true;
     }
-    for (const auto &j : main_tick_queue_) {
-      if (j.owner_token == owner_token)
+    return false;
+  }
+
+  // Покой owner в деках: узлы владельца, поданные с воркера (Default),
+  // лежат в ChaseLevDeque, а не в injector.
+  bool HasOwnedDequeLocked(uint64_t owner_token) const {
+    if (owner_token == 0)
+      return false;
+    for (const auto &dq : deques_) {
+      if (dq && dq->CountOwned(owner_token) != 0)
         return true;
     }
     return false;
   }
 
-  void CancelByOwner(uint64_t owner_token) {
-    // Run-to-completion by design: evict queued work, then wait for active
-    // work. The loop closes the enqueue-after-cancel race: a job that
-    // enqueues follow-up work for the same owner while we wait is picked up
-    // by the next pass instead of leaking past OnUnload. No timeout return:
-    // callers must not unload a module with live jobs.
+  // Диагностика in-flight (§6.4 Р7): при зависшем дренировании хост называет
+  // scope и задачи, которые не остановились, — вместо немого «reload иногда
+  // просто не работает». Строка в дебаг-канал + запись FlightRecorder.
+  // Вызывается под mtx_.
+  void LogInflightLocked(uint64_t owner_token, uint64_t scope_id) {
+    char msg[256]{};
+    std::snprintf(msg, sizeof(msg),
+                  "[Fentanyl] Jobs drain stuck: owner=0x%llX scope=0x%llX "
+                  "workers=%zu parked=%u\n",
+                  static_cast<unsigned long long>(owner_token),
+                  static_cast<unsigned long long>(scope_id), workers_.size(),
+                  parked_);
+    OutputDebugStringA(msg);
+    size_t shown = 0;
+    for (const auto &act : active_execs_) {
+      if (shown >= 16)
+        break;
+      if ((owner_token != 0 && act.owner_token != owner_token) ||
+          (scope_id != 0 && act.scope_id != scope_id))
+        continue;
+      char line[256]{};
+      std::snprintf(
+          line, sizeof(line),
+          "[Fentanyl]   active fn=%p owner=0x%llX scope=0x%llX lane=%u "
+          "slice=%d age_ns=%llu\n",
+          act.fn, static_cast<unsigned long long>(act.owner_token),
+          static_cast<unsigned long long>(act.scope_id), act.lane,
+          act.parallel_slice ? 1 : 0,
+          static_cast<unsigned long long>(SteadyNs() - act.enqueue_ns));
+      OutputDebugStringA(line);
+      ++shown;
+    }
+    for (const auto &dq : deques_) {
+      const int64_t approx = dq->SizeApprox();
+      if (approx == 0)
+        continue;
+      char line[160]{};
+      std::snprintf(line, sizeof(line),
+                    "[Fentanyl]   deque approx=%lld queued (owner=0x%llX: %zu)\n",
+                    static_cast<long long>(approx),
+                    static_cast<unsigned long long>(owner_token),
+                    owner_token != 0 ? dq->CountOwned(owner_token)
+                                     : static_cast<size_t>(0));
+      OutputDebugStringA(line);
+    }
+    dota::FlightRecordEntry rec{};
+    rec.tick = pool_tick_.load(std::memory_order_relaxed);
+    rec.game_time = 0.0f;
+    rec.category = 2; // Preempt: owner-scoped drain on the unload path
+    rec.tag_hash = static_cast<uint32_t>(owner_token ^ (owner_token >> 32) ^
+                                         scope_id ^ (scope_id >> 32));
+    RecordInternalLocked(rec);
+  }
+
+  // Выселяет только узлы scope из injector (ScopeExit не трогает чужую работу
+  // владельца). Узлы scope в деках воркеров сбрасываются при взятии через
+  // exiting_scopes_-флаг (RunNode -> DropNode), как cancelled_owners_ для owner.
+  void EvictScopeLocked(uint64_t scope_id) {
+    (void)EvictIfLocked(
+        [scope_id](const JobNode *n) { return n->scope_id == scope_id; });
+  }
+
+  // Общий дренирующий цикл: выселение + ожидание active + двойная проверка
+  // покоя (закрывает enqueue-after-cancel гонку, как раньше). timeout_ns=0 —
+  // бесконечно. Узлы в деках сбрасываются воркерами при взятии
+  // (cancelled_owners_/exiting_scopes_-флаги), каждое завершение будит
+  // cancel_cv_, цикл сходится.
+  // Возвращает true, если покой наступил до таймаута. scope_only=true —
+  // режим ScopeExit: чужую работу владельца не трогаем.
+  bool DrainOwner(uint64_t owner_token, uint64_t scope_id, uint64_t timeout_ns,
+                  bool scope_only = false) {
     const auto self_tid = std::this_thread::get_id();
-    uint64_t erased_total = 0;
-    uint32_t passes = 0;
+    const uint64_t t0 = SteadyNs();
+    uint32_t quiet_passes = 0;
     for (;;) {
-      ++passes;
-      size_t erased = 0;
-      {
-        std::lock_guard<std::mutex> lock(mtx_);
-        erased = EraseQueuedOwnedLocked(owner_token);
-        erased_total += erased;
-      }
       {
         std::unique_lock<std::mutex> lock(mtx_);
-        cancel_cv_.wait(lock, [&]() {
-          if (g_HostProcessTerminating.load(std::memory_order_acquire))
+        if (scope_only)
+          EvictScopeLocked(scope_id);
+        else
+          EvictOwnedLocked(owner_token);
+        const bool owner_quiet =
+            scope_only || (!HasOwnedActiveLocked(owner_token, self_tid) &&
+                           !HasOwnedInjectorLocked(owner_token) &&
+                           !HasOwnedDequeLocked(owner_token));
+        const bool done =
+            owner_quiet && ScopeQuietLocked(scope_id, self_tid);
+        if (done) {
+          if (++quiet_passes >= 2)
             return true;
-          return !HasOwnedInflightLocked(owner_token, self_tid);
+        } else {
+          quiet_passes = 0;
+        }
+        if (timeout_ns != 0 && SteadyNs() - t0 > timeout_ns)
+          return false;
+        cancel_cv_.wait_for(lock, std::chrono::milliseconds(5), [&]() {
+          const bool q =
+              scope_only || (!HasOwnedActiveLocked(owner_token, self_tid) &&
+                             !HasOwnedInjectorLocked(owner_token) &&
+                             !HasOwnedDequeLocked(owner_token));
+          return g_HostProcessTerminating.load(std::memory_order_acquire) ||
+                 (q && ScopeQuietLocked(scope_id, self_tid));
         });
+        if (g_HostProcessTerminating.load(std::memory_order_acquire))
+          return true;
       }
-      if (g_HostProcessTerminating.load(std::memory_order_acquire))
-        break;
-      {
-        std::lock_guard<std::mutex> lock(mtx_);
-        if (erased == 0 && !HasOwnedQueuedLocked(owner_token) &&
-            !HasOwnedInflightLocked(owner_token, self_tid))
-          break;
+    }
+  }
+
+  // true = owner дренирован, учёт зачищен, unload разрешён. false =
+  // карантин: таймаут вышел, а задачи с ctx в памяти плагина ещё живы —
+  // stop уже запрошен, флаги/скоупы/ожидания оставлены как есть, память
+  // плагина освобождать и выгружать модуль нельзя (добьёт повторный
+  // CancelByOwner после завершения задач). Диагностика in-flight — при
+  // таймауте (§6.4 Р7), а не только после успешного дренирования.
+  bool CancelByOwner(uint64_t owner_token) {
+    // Reload = request_stop по owner-scope → дренирование → unload (§6.4 Р7).
+    // Run-to-completion для активной работы; queued-работа сбрасывается с
+    // точным учётом.
+    const uint64_t t0 = SteadyNs();
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      auto it = owner_scopes_.find(owner_token);
+      if (it != owner_scopes_.end()) {
+        for (uint64_t scope : it->second) {
+          auto s = scopes_.find(scope);
+          if (s != scopes_.end())
+            s->second.stop_requested.store(1, std::memory_order_release);
+        }
+      }
+      cancelled_owners_[owner_token] = true;
+      if (parked_ > 0)
+        work_cv_.notify_all();
+    }
+    // Дренирование с таймаутом (§6.4 Р7): зависший owner без scope больше
+    // не блокирует reload/unload навсегда и молча.
+    const bool ok = DrainOwner(owner_token, 0, kOwnerDrainTimeoutNs, false);
+    if (g_HostProcessTerminating.load(std::memory_order_acquire))
+      return true;
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      if (!ok) {
+        LogInflightLocked(owner_token, 0);
+        cancel_cv_.notify_all();
+        return false; // карантин: cancelled_owners_/скоупы живы, unload запрещён
+      }
+      for (auto it = waits_.begin(); it != waits_.end();) {
+        if (it->second->owner_token == owner_token)
+          it = waits_.erase(it);
+        else
+          ++it;
       }
+      auto os = owner_scopes_.find(owner_token);
+      if (os != owner_scopes_.end()) {
+        for (uint64_t scope : os->second) {
+          scopes_.erase(scope);
+          exiting_scopes_.erase(scope);
+        }
+        owner_scopes_.erase(os);
+      }
+      cancelled_owners_.erase(owner_token);
+      if (SteadyNs() - t0 > kDrainDiagThresholdNs)
+        LogInflightLocked(owner_token, 0);
+      return true;
     }
   }
 
@@ -1377,6 +2176,7 @@ public:
     }
     for (;;) {
       MainTickJobItem job{};
+      ActiveJobExec exec{};
       {
         std::lock_guard<std::mutex> lock(mtx_);
         if (main_tick_queue_.empty() ||
@@ -1385,23 +2185,26 @@ public:
         }
         job = main_tick_queue_.front();
         main_tick_queue_.pop_front();
-        active_execs_.push_back(
-            {std::this_thread::get_id(), job.owner_token, false});
+        exec.tid = std::this_thread::get_id();
+        exec.owner_token = job.owner_token;
+        exec.parallel_slice = false;
+        exec.lane = 1;
+        exec.fn = job.fn;
+        exec.enqueue_ns = SteadyNs();
+        active_execs_.push_back(exec);
       }
 
+      // Main-tick задачи — не узлы пула: YieldNow внутри них — false.
+      JobNode *prev_node = tl_CurrentNode;
+      tl_CurrentNode = nullptr;
       if (job.fn) {
         tl_CurrentOwner = job.owner_token;
         InvokeJobVoidSEH(job.fn, job.ctx);
         tl_CurrentOwner = 0;
       }
+      tl_CurrentNode = prev_node;
       main_tick_drained_count_.fetch_add(1, std::memory_order_relaxed);
-
-      {
-        std::lock_guard<std::mutex> lock(mtx_);
-        EraseActiveExecLocked(std::this_thread::get_id(), job.owner_token,
-                              false);
-        cancel_cv_.notify_all();
-      }
+      EraseActiveExec(exec);
     }
   }
 
@@ -1421,20 +2224,19 @@ public:
     {
       std::lock_guard<std::mutex> lock(mtx_);
       stopping_.store(true, std::memory_order_release);
-      for (auto &item : async_queue_) {
-        if (item.kind == AsyncJobItem::Kind::ParallelSlice && item.batch) {
-          if (item.batch->active_or_pending_workers > 0) {
-            --item.batch->active_or_pending_workers;
-          }
-          if (item.batch->active_or_pending_workers == 0) {
-            item.batch->done_cv.notify_all();
-          }
-        }
-      }
-      async_queue_.clear();
-      main_tick_queue_.clear();
+      // Teardown-путь: стековые RangeBatch живых вызывающих здесь НЕ трогаем.
+      // CreditDone до join воркеров — UAF: вызывающий ParallelFor вернулся бы
+      // и разрушил стековый батч, пока воркеры ещё исполняют разрезы на нём.
+      // Донесение учёта — только после join (ниже), когда ни один поток
+      // срезы больше не исполняет.
+      // Ожидающие Join2 отпускаем: записи — host heap (не стеки), пометка
+      // выполненными безопасна в любой момент teardown.
+      for (auto &kv : waits_)
+        kv.second->MarkDone();
       to_join = std::move(workers_);
       workers_.clear();
+      // Деки не трогаем: воркеры (включая detached) могут дочитывать их при
+      // выходе; деки живут до деструктора HostJobSystem.
       started_ = false;
       mod_to_free = self_module_;
       self_module_ = nullptr;
@@ -1448,6 +2250,56 @@ public:
         if (t.joinable())
           t.join();
       }
+      // Воркеры остановлены (join выше): ни один поток срезы больше не
+      // исполняет, поэтому остатки Range донести до живых стековых батчей
+      // безопасно, а Single-записи бросаем без учёта, как раньше (батчей и
+      // ожиданий мёртвых стеков больше нет: join дождался всех исполнителей).
+      // Деки пересоздаём при следующем EnsureStartedLocked: join гарантирует,
+      // что воркеры их больше не читают (detach-путь выше деки сохраняет).
+      {
+        std::lock_guard<std::mutex> lock(mtx_);
+        for (auto &dq : deques_) {
+          while (JobNode *n = dq->PopBottom()) {
+            if (n->kind == JobNode::Kind::Range && n->batch) {
+              const uint32_t len =
+                  n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
+              n->batch->CreditDone(len);
+            }
+            AbandonNode(n);
+          }
+        }
+        deques_.clear();
+        for (auto &q : injector_) {
+          for (JobNode *n : q) {
+            if (n->kind == JobNode::Kind::Range && n->batch) {
+              const uint32_t len =
+                  n->range_hi > n->range_lo ? n->range_hi - n->range_lo : 0;
+              n->batch->CreditDone(len);
+            }
+            AbandonNode(n);
+          }
+          q.clear();
+        }
+        // Живые вызывающие ParallelFor ждут на done_cv своих стековых батчей:
+        // все индексы либо исполнены, либо донесены выше — отпускаем явно.
+        // Воркеров уже нет, batch* касается только сам вызывающий.
+        for (RangeBatch *batch : live_batches_) {
+          if (!batch)
+            continue;
+          std::lock_guard<std::mutex> block(batch->mtx);
+          batch->finished = true;
+          batch->done_cv.notify_all();
+        }
+        live_batches_.clear();
+        main_tick_queue_.clear();
+        waits_.clear();
+        scopes_.clear();
+        owner_scopes_.clear();
+        snaps_.clear();
+        cancelled_owners_.clear();
+        exiting_scopes_.clear();
+        active_execs_.clear();
+      }
       if (mod_to_free) {
         FreeLibrary(mod_to_free);
       }
@@ -1460,6 +2312,364 @@ public:
     }
   }
 
+  // ---- SAM-57: Jobs ABI v2 (§6.1, §6.4, §6.7-М4) ----
+
+  uint32_t WorkerCount() const {
+    std::lock_guard<std::mutex> lock(mtx_);
+    return static_cast<uint32_t>(workers_.size());
+  }
+
+  void PoolInfo(dota::JobsPoolInfo *out) {
+    if (!out)
+      return;
+    dota::JobsPoolInfo info{};
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      EnsureStartedLocked();
+      info.worker_count = static_cast<uint32_t>(workers_.size());
+      info.queued_total = 0;
+      for (const auto &q : injector_)
+        info.queued_total += static_cast<uint32_t>(q.size());
+      for (const auto &dq : deques_) {
+        const int64_t approx = dq->SizeApprox();
+        if (approx > 0)
+          info.queued_total += static_cast<uint32_t>(approx);
+      }
+      info.active_total = static_cast<uint32_t>(active_execs_.size());
+    }
+    info.worker_index = (tl_WorkerIndex >= 0)
+                            ? static_cast<uint32_t>(tl_WorkerIndex)
+                            : dota::kNoWorker;
+    info.is_worker_thread = (tl_WorkerIndex >= 0) ? 1 : 0;
+    info.is_main_thread = IsMainThread() ? 1 : 0;
+    *out = info;
+  }
+
+  void BeginTick(uint32_t tick, float frame_dt) {
+    pool_tick_.store(tick, std::memory_order_release);
+    tick_start_ns_.store(SteadyNs(), std::memory_order_release);
+    uint64_t budget = 33333333ULL;
+    if (frame_dt > 0.0f && frame_dt < 1.0f)
+      budget = static_cast<uint64_t>(static_cast<double>(frame_dt) * 1e9);
+    tick_budget_ns_.store(budget, std::memory_order_release);
+  }
+
+  uint64_t NowNs() noexcept { return SteadyNs(); }
+
+  uint64_t TickRemainingNs() noexcept {
+    const uint64_t start = tick_start_ns_.load(std::memory_order_acquire);
+    if (start == 0)
+      return tick_budget_ns_.load(std::memory_order_acquire);
+    const uint64_t budget = tick_budget_ns_.load(std::memory_order_acquire);
+    const uint64_t now = SteadyNs();
+    if (now - start >= budget)
+      return 0;
+    return budget - (now - start);
+  }
+
+  uint64_t SnapshotAcquire(uint32_t tick) {
+    std::lock_guard<std::mutex> lock(mtx_);
+    const uint32_t t = tick != 0 ? tick : pool_tick_.load(std::memory_order_acquire);
+    if (next_snap_id_ == 0)
+      next_snap_id_ = 1;
+    const uint64_t id = next_snap_id_++;
+    snaps_[id] = SnapEntry{t, 1};
+    return id;
+  }
+
+  void SnapshotRelease(uint64_t snap_handle) {
+    if (snap_handle == 0)
+      return;
+    std::lock_guard<std::mutex> lock(mtx_);
+    auto it = snaps_.find(snap_handle);
+    if (it == snaps_.end())
+      return;
+    if (it->second.refs > 1) {
+      --it->second.refs;
+    } else {
+      snaps_.erase(it);
+    }
+  }
+
+  uint64_t ScopeEnter(uint64_t owner_token) {
+    if (owner_token == 0 ||
+        g_InDllDetach.load(std::memory_order_acquire))
+      return 0;
+    std::lock_guard<std::mutex> lock(mtx_);
+    if (stopping_.load(std::memory_order_acquire))
+      return 0;
+    EnsureStartedLocked();
+    if (next_scope_id_ == 0)
+      next_scope_id_ = 1;
+    const uint64_t id = next_scope_id_++;
+    // JobScope некопируем (атомики): запись конструируется на месте.
+    JobScope &slot = scopes_[id];
+    slot.id = id;
+    slot.owner_token = owner_token;
+    slot.stop_requested.store(0, std::memory_order_relaxed);
+    slot.active.store(0, std::memory_order_relaxed);
+    owner_scopes_[owner_token].push_back(id);
+    return id;
+  }
+
+  // true = scope дренирован и закрыт. false = карантин: таймаут вышел, а
+  // задачи с ctx в памяти плагина ещё живы — scope, счётчики и ожидания
+  // оставлены как есть (stop уже запрошен), unload/reload обязан дождаться
+  // CancelByOwner, освобождать память плагина и выгружать модуль нельзя.
+  bool ScopeExit(uint64_t scope_id) {
+    if (scope_id == 0)
+      return true;
+    uint64_t owner = 0;
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      auto it = scopes_.find(scope_id);
+      if (it == scopes_.end())
+        return true; // идемпотентно: повторный выход или чужой scope
+      owner = it->second.owner_token;
+      it->second.stop_requested.store(1, std::memory_order_release);
+      // Деки воркеров невидимы выселению: queued-узлы scope в них сбрасываются
+      // при взятии (RunNode видит флаг), поэтому флаг ставим до дренирования.
+      exiting_scopes_.insert(scope_id);
+      if (parked_ > 0)
+        work_cv_.notify_all();
+    }
+    // Дренирование с таймаутом (§6.4 Р7): ждём кооперативного завершения.
+    // Карантин вместо освобождения: возврат при живых задачах — это UAF при
+    // reload, поэтому неуспех не стирает scope, а запрещает unload.
+    const bool ok = DrainOwner(owner, scope_id, kScopeDrainTimeoutNs, true);
+    if (!ok) {
+      std::lock_guard<std::mutex> lock(mtx_);
+      LogInflightLocked(owner, scope_id);
+      cancel_cv_.notify_all();
+      return false; // карантин: флаг exiting_scopes_ остаётся, unload добьёт
+    }
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      for (auto it = waits_.begin(); it != waits_.end();) {
+        if (it->second->scope_id == scope_id)
+          it = waits_.erase(it);
+        else
+          ++it;
+      }
+      exiting_scopes_.erase(scope_id);
+      scopes_.erase(scope_id);
+      auto os = owner_scopes_.find(owner);
+      if (os != owner_scopes_.end()) {
+        auto &stack = os->second;
+        stack.erase(std::remove(stack.begin(), stack.end(), scope_id),
+                    stack.end());
+        if (stack.empty())
+          owner_scopes_.erase(os);
+      }
+      cancel_cv_.notify_all();
+    }
+    return true;
+  }
+
+  std::shared_ptr<JobWait> FindWaitLocked(uint64_t id) {
+    if (id == 0)
+      return nullptr;
+    auto it = waits_.find(id);
+    return it != waits_.end() ? it->second : nullptr;
+  }
+
+  // Неблокирующая попытка взять чужую работу (для helping: Join2, YieldNow,
+  // помогающий вызывающий ParallelFor). Critical первый глобально (§6.7-М4).
+  JobNode *HelpOnce() {
+    if (JobNode *n = InjectorPopCritical())
+      return n;
+    if (tl_WorkerIndex >= 0 &&
+        static_cast<size_t>(tl_WorkerIndex) < deques_.size()) {
+      if (JobNode *n = deques_[static_cast<size_t>(tl_WorkerIndex)]->PopBottom())
+        return n;
+      std::mt19937 rng(static_cast<uint32_t>(
+          SteadyNs() + static_cast<uint64_t>(tl_WorkerIndex) * 0x9E3779B9ULL));
+      if (JobNode *n =
+              TrySteal(static_cast<uint32_t>(tl_WorkerIndex), rng))
+        return n;
+    } else if (!deques_.empty()) {
+      std::mt19937 rng(static_cast<uint32_t>(
+          SteadyNs() ^ (static_cast<uint64_t>(
+                            std::hash<std::thread::id>{}(std::this_thread::get_id())) &
+                        0xFFFFFFFFULL)));
+      std::uniform_int_distribution<size_t> pick(0, deques_.size() - 1);
+      for (int k = 0; k < kStealTries; ++k) {
+        if (JobNode *n = deques_[pick(rng)]->Steal())
+          return n;
+      }
+    }
+    return InjectorPop();
+  }
+
+  uint64_t SubmitDesc(const dota::JobsTaskDesc *desc, uint8_t lane) {
+    if (!desc || !desc->fn || lane > 2 || desc->state_size > 64)
+      return 0;
+    if (g_InDllDetach.load(std::memory_order_acquire))
+      return 0;
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      if (stopping_.load(std::memory_order_acquire))
+        return 0;
+      EnsureStartedLocked();
+      if (workers_.empty()) {
+        // Пул недоступен: честный отказ (0 = не запущено), не тихий дроп
+        // с handle, за которым ничего нет.
+        return 0;
+      }
+    }
+    JobNode *n = AllocNode();
+    if (!n)
+      return 0;
+    *n = JobNode{};
+    n->fn = desc->fn;
+    if (desc->state_size != 0) {
+      std::memcpy(n->inline_state, desc->state, desc->state_size);
+      n->inline_size = desc->state_size;
+      n->ctx = nullptr;
+    } else {
+      n->ctx = desc->ctx;
+    }
+    n->stop_flag = desc->stop_flag;
+    n->owner_token = desc->owner_token;
+    n->deadline_tick = desc->deadline_tick;
+    n->lane = lane;
+    n->enqueue_ns = SteadyNs();
+    // Всё под одним локом: wait-запись, приписывание scope и постановка в
+    // очередь атомарны относительно CancelByOwner/ScopeExit — handle не может
+    // потерять свой узел между созданием и постановкой.
+    uint64_t id = 0;
+    bool to_deque = false;
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      if (stopping_.load(std::memory_order_acquire)) {
+        *n = JobNode{};
+        if (node_free_.size() < 4096)
+          node_free_.push_back(n);
+        else
+          delete n;
+        return 0;
+      }
+      if (next_job_id_ == 0)
+        next_job_id_ = 1;
+      id = next_job_id_++;
+      auto wait = std::make_shared<JobWait>();
+      wait->owner_token = desc->owner_token;
+      waits_[id] = wait;
+      n->wait_id = id;
+      AttachScopeLocked(n);
+      if (n->scope_id != 0)
+        wait->scope_id = n->scope_id;
+      // Fire-and-forget без Join2 оставлял запись в waits_ до ScopeExit/
+      // CancelByOwner — в долгой сессии таблица росла без bounds. Чистим
+      // завершённые (done) при переполнении: in-flight не трогаем.
+      if (waits_.size() > kMaxWaits) {
+        for (auto it = waits_.begin(); it != waits_.end();) {
+          if (it->second->done.load(std::memory_order_acquire))
+            it = waits_.erase(it);
+          else
+            ++it;
+        }
+      }
+      if (n->lane == 1 && tl_WorkerIndex >= 0 &&
+          static_cast<size_t>(tl_WorkerIndex) < deques_.size()) {
+        to_deque = deques_[static_cast<size_t>(tl_WorkerIndex)]->PushBottom(n);
+      }
+      if (!to_deque)
+        injector_[n->lane > 2 ? 1 : n->lane].push_back(n);
+      if (parked_ > 0)
+        work_cv_.notify_one();
+    }
+    return id;
+  }
+
+  // Невалидная полоса — честный отказ (0), как LaneSubmit: тихого маппинга
+  // в Default нет, SubmitDesc отклоняет lane>2.
+  uint64_t Spawn(const dota::JobsTaskDesc *desc) {
+    if (!desc || desc->lane > 2)
+      return 0;
+    return SubmitDesc(desc, desc->lane);
+  }
+
+  // Полоса — явный параметр (побеждает desc->lane); Spawn читает desc->lane.
+  uint64_t LaneSubmit(uint8_t lane, const dota::JobsTaskDesc *desc) {
+    if (lane > 2)
+      return 0;
+    return SubmitDesc(desc, lane);
+  }
+
+  // Rayon join: ожидающий воркер сам ворует и исполняет чужую работу, пока
+  // пара не завершится; не-воркер ждёт блокирующе. 0 = пустой handle (no-op).
+  void Join2(uint64_t a, uint64_t b) {
+    std::shared_ptr<JobWait> wa;
+    std::shared_ptr<JobWait> wb;
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      wa = FindWaitLocked(a);
+      wb = (b != a) ? FindWaitLocked(b) : wa;
+    }
+    if (!wa && !wb)
+      return;
+    if (tl_WorkerIndex >= 0) {
+      for (;;) {
+        const bool da = !wa || wa->done.load(std::memory_order_acquire);
+        const bool db = !wb || wb->done.load(std::memory_order_acquire);
+        if (da && db)
+          break;
+        if (JobNode *n = HelpOnce()) {
+          RunNode(n);
+          continue;
+        }
+        std::shared_ptr<JobWait> pend = !da ? wa : wb;
+        if (pend) {
+          std::unique_lock<std::mutex> lock(pend->mtx);
+          pend->cv.wait_for(lock, std::chrono::milliseconds(1),
+                            [&pend]() {
+                              return pend->done.load(std::memory_order_acquire);
+                            });
+        }
+      }
+    } else {
+      for (const auto &w : {wa, wb}) {
+        if (!w)
+          continue;
+        std::unique_lock<std::mutex> lock(w->mtx);
+        w->cv.wait(lock,
+                   [&w]() { return w->done.load(std::memory_order_acquire); });
+      }
+    }
+    {
+      std::lock_guard<std::mutex> lock(mtx_);
+      if (a != 0)
+        waits_.erase(a);
+      if (b != 0 && b != a)
+        waits_.erase(b);
+    }
+  }
+
+  // Кооперативная уступка внутри длинной задачи: исполняет один чужой узел
+  // (если есть) и проверяет stop/дедлайн. Возвращает true, когда плагину пора
+  // сворачиваться. Вне задачи пула — false.
+  bool YieldNow() {
+    JobNode *n = tl_CurrentNode;
+    if (!n)
+      return false;
+    if (JobNode *other = HelpOnce())
+      RunNode(other);
+    if (n->stop_flag && *n->stop_flag != 0)
+      return true;
+    if (n->deadline_tick != 0 &&
+        pool_tick_.load(std::memory_order_acquire) > n->deadline_tick)
+      return true;
+    if (n->scope_id != 0) {
+      std::lock_guard<std::mutex> lock(mtx_);
+      auto it = scopes_.find(n->scope_id);
+      if (it != scopes_.end() &&
+          it->second.stop_requested.load(std::memory_order_acquire) != 0)
+        return true;
+    }
+    return false;
+  }
+
   uint64_t MainTickDrainCount() const noexcept {
     return main_tick_drained_count_.load(std::memory_order_relaxed);
   }
@@ -1726,12 +2936,26 @@ dota::EvalMetrics Sim_Evaluate(const void *buf_8kb, dota::Handle /*target*/,
                                const dota::RiskProfile &prof); // L7516
 void Jobs_ParallelFor(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
                       void *ctx); // L7528
+void Jobs_ParallelForEx(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
+                         void *ctx, uint32_t min_batch); // SAM-57 round-1
 void Jobs_EnqueueAsync(void (*fn)(void *ctx), void *ctx,
                        uint64_t owner_token); // L7533
 void Jobs_EnqueueMainTick(void (*fn)(void *ctx), void *ctx,
                           uint64_t owner_token); // L7541
 void Jobs_CancelByOwner(uint64_t owner_token);   // L7550
 bool Jobs_IsMainThread();                        // L7576
+// SAM-57: Jobs ABI v2 (реализация в schema_bridge_abi_services.cpp).
+void Jobs_PoolInfo(dota::JobsPoolInfo *out);
+uint64_t Jobs_Spawn(const dota::JobsTaskDesc *desc);
+void Jobs_Join2(uint64_t a, uint64_t b);
+uint64_t Jobs_ScopeEnter(uint64_t owner_token);
+bool Jobs_ScopeExit(uint64_t scope_id);
+bool Jobs_YieldNow();
+uint64_t Jobs_NowNs();
+uint64_t Jobs_TickRemainingNs();
+uint64_t Jobs_SnapshotAcquire(uint32_t tick);
+void Jobs_SnapshotRelease(uint64_t snap_handle);
+uint64_t Jobs_LaneSubmit(uint8_t lane, const dota::JobsTaskDesc *desc);
 int32_t Render_LoadFont(std::string_view /*name*/, uint32_t /*flags*/,
                         int32_t /*weight*/);                  // L7578
 dota::Vec2 Render_ScreenSize();                               // L7583
diff --git a/host/src/schema_bridge_tick.cpp b/host/src/schema_bridge_tick.cpp
index c8161094..fb566651 100644
--- a/host/src/schema_bridge_tick.cpp
+++ b/host/src/schema_bridge_tick.cpp
@@ -135,6 +135,8 @@ void SchemaBridge::Shutdown() {
 }
 
 void SchemaBridge::BeginTick(uint32_t tick_count, float frame_dt) {
+  // SAM-57: тик пула (бюджет тика для Jobs_TickRemainingNs, метка снапшотов).
+  g_JobSystem.BeginTick(tick_count, frame_dt);
   // Lazy engine interface resolution: the only production trigger. Never in
   // DllMain, so a missing module / faulting CreateInterface cannot break
   // attach; failures are retried with a coarse tick backoff.
@@ -1005,9 +1007,12 @@ void SweepQuotaForModule(CoffEnvironment *env) noexcept {
     _aligned_free(p);
 }
 
-void CancelJobsByOwner(uint64_t owner_token) noexcept {
+// true = owner дренирован, модуль можно выгружать; false = карантин
+// (§6.4 Р7): задачи живы, память плагина и образ трогать нельзя.
+bool CancelJobsByOwner(uint64_t owner_token) noexcept {
   if (owner_token != 0)
-    g_JobSystem.CancelByOwner(owner_token);
+    return g_JobSystem.CancelByOwner(owner_token);
+  return true;
 }
 
 // Erase every widget created by module_id in ids (callbacks cleared first
diff --git a/sdk/include/dota/detail/abi_autogen.hpp b/sdk/include/dota/detail/abi_autogen.hpp
index ee551ba6..2b858ba6 100644
--- a/sdk/include/dota/detail/abi_autogen.hpp
+++ b/sdk/include/dota/detail/abi_autogen.hpp
@@ -6,7 +6,10 @@
 
 namespace dota::detail {
 
-inline constexpr uint32_t kCurrentApiVersion = 0x0010'0000u;
+// SAM-57: Jobs ABI v2 — новые вербы append-only (AGENTS.md §4: расширение
+// таблицы только с инкрементом версии).
+// Round-1: +Jobs_ParallelForEx (min_batch-подсказка п.5) → 0x0013.
+inline constexpr uint32_t kCurrentApiVersion = 0x0013'0000u;
 
 struct CoreApiTable {
   uint32_t version = kCurrentApiVersion;
diff --git a/sdk/include/dota/detail/bridge_def.hpp b/sdk/include/dota/detail/bridge_def.hpp
index 11db0b01..c73b9f9e 100644
--- a/sdk/include/dota/detail/bridge_def.hpp
+++ b/sdk/include/dota/detail/bridge_def.hpp
@@ -1,5 +1,6 @@
 #pragma once
 
+#include "dota/jobs_abi.hpp"
 #include "dota/player_resource_abi.hpp"
 
 // Single-Source X-Macro IDL declaring the unified ABI between Host DLL and
@@ -812,4 +813,28 @@
   X(void *, Resource_Acquire, (dota::Hash32 resource_hash))                    \
   X(int32_t, Particle_CreateByHash,                                            \
     (dota::Hash32 path_hash, dota::Enum::ParticleAttachment attach,            \
-     dota::Handle ent))
+     dota::Handle ent))                                                       \
+                                                                              \
+  /* Jobs ABI v2 (SAM-57, §6.1/§6.7-М4): 5 существующих + 8 новых групп        \
+   * (13 логических вербов, 16 указателей; пары через слэш — одна группа) +   \
+   * Jobs_ParallelForEx (итого 14/17; round-1: min_batch-подсказка п.5 поверх  \
+   * того же быстрого пути; старый Jobs_ParallelFor — min_batch=0). Решение   \
+   * открытого вопроса Р5: рост CoreApiTable append-only, отдельного          \
+   * JobsApiTable* нет — одна точка входа плагина, пофункционная фильтрация  \
+   * kCapJobs уже есть, версия одна (kCurrentApiVersion). Только append:      \
+   * порядок и состав выше не менять, новые вербы — в конец Jobs-группы. */   \
+  X(void, Jobs_PoolInfo, (dota::JobsPoolInfo * out))                          \
+  X(uint64_t, Jobs_Spawn, (const dota::JobsTaskDesc *desc))                   \
+  X(void, Jobs_Join2, (uint64_t a, uint64_t b))                                \
+  X(uint64_t, Jobs_ScopeEnter, (uint64_t owner_token))                        \
+  X(bool, Jobs_ScopeExit, (uint64_t scope_id))                                 \
+  X(bool, Jobs_YieldNow, ())                                                  \
+  X(uint64_t, Jobs_NowNs, ())                                                 \
+  X(uint64_t, Jobs_TickRemainingNs, ())                                       \
+  X(uint64_t, Jobs_SnapshotAcquire, (uint32_t tick))                          \
+  X(void, Jobs_SnapshotRelease, (uint64_t snap_handle))                       \
+  X(uint64_t, Jobs_LaneSubmit,                                                \
+    (uint8_t lane, const dota::JobsTaskDesc *desc))                            \
+  X(void, Jobs_ParallelForEx,                                                 \
+    (uint32_t count, void (*fn)(void *ctx, uint32_t idx), void *ctx,           \
+     uint32_t min_batch))
diff --git a/sdk/include/dota/jobs.hpp b/sdk/include/dota/jobs.hpp
new file mode 100644
index 00000000..8dd1c8be
--- /dev/null
+++ b/sdk/include/dota/jobs.hpp
@@ -0,0 +1,265 @@
+#pragma once
+
+// SAM-57: Jobs ABI v2 — три равноправных слоя, без фасадов.
+//
+// Поправка владельца: никаких толстых фасадов. Каждый слой ниже — полный:
+// эталонный скрипт пишется (а) целиком на low-level, (б) целиком на core,
+// (в) смесью — без костылей.
+//
+// Слой 1 — low-level (`dota::jobs::ll`): прямые типизированные вызовы вербов
+// 1:1, хэндлы и их внутренности открыты (dota::JobsTaskDesc, dota::Lane,
+// dota::JobsPoolInfo из <dota/jobs_abi.hpp>).
+// Слой 2 — core (`dota::jobs`): тонкие прозрачные типы над тем же ABI
+// (видно, во что разворачивается; ноль скрытых аллокаций и состояния).
+// Слой 3 — opt-in (`dota::jobs::opt`): сахар поверх; каждая операция снабжена
+// low-level эквивалентом в комментарии.
+
+#include "dota/detail/abi_autogen.hpp"
+#include "dota/jobs_abi.hpp"
+
+namespace dota::jobs::ll {
+
+// Тонкая 1:1 обёртка: верб есть — вызываем, нет — честный fallback (false/0).
+inline bool pool_info(JobsPoolInfo* out) noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_PoolInfo || !out)
+        return false;
+    detail::g_Api->Jobs_PoolInfo(out);
+    return true;
+}
+
+inline JobHandle spawn(const JobsTaskDesc& desc) noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_Spawn)
+        return kInvalidJob;
+    return detail::g_Api->Jobs_Spawn(&desc);
+}
+
+inline void join2(JobHandle a, JobHandle b) noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_Join2)
+        return;
+    detail::g_Api->Jobs_Join2(a, b);
+}
+
+inline ScopeId scope_enter(uint64_t owner_token) noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_ScopeEnter)
+        return kInvalidScope;
+    return detail::g_Api->Jobs_ScopeEnter(owner_token);
+}
+
+// true = scope дренирован и закрыт; false = карантин хоста (задачи живы):
+// память плагина освобождать и выгружать модуль нельзя, добьёт CancelByOwner.
+// Пула/верба нет → true: дренировать нечего (задач без пула не существует),
+// карантин возможен только когда верб есть и вернул false.
+inline bool scope_exit(ScopeId scope) noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_ScopeExit)
+        return true;
+    return detail::g_Api->Jobs_ScopeExit(scope);
+}
+
+// Сырой ParallelFor с min_batch-подсказкой (п.5): вор хоста не делит интервал
+// мельче min_batch; 0 = эвристика хоста. Без верба Ex — честный fallback на
+// старый Jobs_ParallelFor (подсказка игнорируется, семантика та же).
+inline void parallel_for_ex(uint32_t count, void (*fn)(void* ctx, uint32_t idx),
+                            void* ctx, uint32_t min_batch) noexcept {
+    if (!detail::g_Api)
+        return;
+    if (detail::g_Api->Jobs_ParallelForEx) {
+        detail::g_Api->Jobs_ParallelForEx(count, fn, ctx, min_batch);
+        return;
+    }
+    if (detail::g_Api->Jobs_ParallelFor)
+        detail::g_Api->Jobs_ParallelFor(count, fn, ctx);
+}
+
+inline bool yield_now() noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_YieldNow)
+        return false;
+    return detail::g_Api->Jobs_YieldNow();
+}
+
+inline uint64_t now_ns() noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_NowNs)
+        return 0;
+    return detail::g_Api->Jobs_NowNs();
+}
+
+inline uint64_t tick_remaining_ns() noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_TickRemainingNs)
+        return 0;
+    return detail::g_Api->Jobs_TickRemainingNs();
+}
+
+inline SnapHandle snapshot_acquire(uint32_t tick) noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_SnapshotAcquire)
+        return kInvalidSnap;
+    return detail::g_Api->Jobs_SnapshotAcquire(tick);
+}
+
+inline void snapshot_release(SnapHandle snap) noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_SnapshotRelease)
+        return;
+    detail::g_Api->Jobs_SnapshotRelease(snap);
+}
+
+// LaneSubmit: полоса — явный параметр (единственный источник правды),
+// desc.lane игнорируется хостом. Spawn, наоборот, читает desc.lane.
+inline JobHandle lane_submit(Lane lane, const JobsTaskDesc& desc) noexcept {
+    if (!detail::g_Api || !detail::g_Api->Jobs_LaneSubmit)
+        return kInvalidJob;
+    return detail::g_Api->Jobs_LaneSubmit(static_cast<uint8_t>(lane), &desc);
+}
+
+} // namespace dota::jobs::ll
+
+namespace dota::jobs {
+
+// Core: те же вербы, тот же ABI-под. TaskDesc — JobsTaskDesc с именованными
+// конструкторами (развёртка видна: каждое поле задаётся явно, как в struct).
+struct TaskDesc : JobsTaskDesc {
+    // Задача на внешнем ctx (памятью владеет модуль).
+    static TaskDesc Single(void (*fn)(void*), void* ctx,
+                           uint64_t owner) noexcept {
+        TaskDesc d{};
+        d.fn = fn;
+        d.ctx = ctx;
+        d.owner_token = owner;
+        d.lane = static_cast<uint8_t>(Lane::Default);
+        return d;
+    }
+    // Задача с inline-состоянием (до 64 байт; хост копирует в узел, ctx не нужен).
+    // Low-level эквивалент: заполнить state/state_size вручную.
+    static TaskDesc Inline(void (*fn)(void*), const void* bytes, uint8_t size,
+                           uint64_t owner) noexcept {
+        TaskDesc d{};
+        d.fn = fn;
+        d.ctx = nullptr;
+        d.owner_token = owner;
+        d.lane = static_cast<uint8_t>(Lane::Default);
+        if (bytes && size > 0 && size <= 64) {
+            d.state_size = size;
+            for (uint8_t i = 0; i < size; ++i)
+                d.state[i] = static_cast<const uint8_t*>(bytes)[i];
+        } else if (size > 64) {
+            // Не молчим: хост отклонит state_size > 64 (вернёт kInvalidJob),
+            // поэтому помечаем дескриптор невалидным сразу.
+            d.fn = nullptr;
+        }
+        return d;
+    }
+
+    TaskDesc& OnLane(Lane lane) noexcept {
+        this->lane = static_cast<uint8_t>(lane);
+        return *this;
+    }
+    TaskDesc& WithDeadline(uint32_t tick) noexcept {
+        this->deadline_tick = tick;
+        return *this;
+    }
+    TaskDesc& WithStop(const volatile uint32_t* flag) noexcept {
+        this->stop_flag = flag;
+        return *this;
+    }
+};
+
+inline constexpr Lane kCritical = Lane::Critical;
+inline constexpr Lane kDefault = Lane::Default;
+inline constexpr Lane kBackground = Lane::Background;
+
+// Core-ожидание пары (видно: прямой Jobs_Join2; 0 = пустой handle).
+inline void wait(JobHandle a, JobHandle b) noexcept {
+    ll::join2(a, b);
+}
+
+// Core-scope: явные Enter/Exit, никакой магии в деструкторе — выход всегда
+// виден в коде (scope.Exit()). Незакрытый scope подбирает CancelByOwner.
+// Exit возвращает false при карантине: задачи живы, unload запрещён.
+struct Scope {
+    ScopeId id = kInvalidScope;
+
+    // [[nodiscard]]: забытый Exit() оставляет host-запись до CancelByOwner.
+    [[nodiscard]] static Scope Enter(uint64_t owner) noexcept {
+        Scope s{};
+        s.id = ll::scope_enter(owner);
+        return s;
+    }
+    bool Exit() noexcept {
+        if (id == kInvalidScope)
+            return true;
+        if (!ll::scope_exit(id))
+            return false; // карантин: id сохранён для повтора
+        id = kInvalidScope;
+        return true;
+    }
+};
+
+// Core-тонкие обёртки над ll (критерий слоёв (б) поправки владельца):
+// эталонный скрипт пишется целиком на core без спуска в low-level.
+// Развёртка каждой — прямой вызов одноимённого ll-верба, ноль скрытого
+// состояния (видно, во что разворачивается).
+inline bool pool_info(JobsPoolInfo& out) noexcept {
+    return ll::pool_info(&out);
+}
+
+inline bool yield_now() noexcept {
+    return ll::yield_now();
+}
+
+inline uint64_t now_ns() noexcept {
+    return ll::now_ns();
+}
+
+inline uint64_t tick_remaining_ns() noexcept {
+    return ll::tick_remaining_ns();
+}
+
+inline SnapHandle snapshot_acquire(uint32_t tick) noexcept {
+    return ll::snapshot_acquire(tick);
+}
+
+inline void snapshot_release(SnapHandle snap) noexcept {
+    ll::snapshot_release(snap);
+}
+
+// Полоса — явный параметр (единственный источник правды), как ll.
+inline JobHandle lane_submit(Lane lane, const JobsTaskDesc& desc) noexcept {
+    return ll::lane_submit(lane, desc);
+}
+
+} // namespace dota::jobs
+
+namespace dota::jobs::opt {
+
+// Opt-in сахар. Low-level эквивалент каждого — в комментарии (требование слоёв).
+
+// Критичная задача (результат нужен в этом тике).
+// Эквивалент: TaskDesc::Single(fn, ctx, owner).OnLane(Lane::Critical) + ll::spawn.
+inline JobHandle critical(void (*fn)(void*), void* ctx,
+                          uint64_t owner) noexcept {
+    TaskDesc d = TaskDesc::Single(fn, ctx, owner).OnLane(Lane::Critical);
+    return ll::spawn(d);
+}
+
+// Фоновая задача (идёт при пустых остальных, первая жертва отмены).
+// Эквивалент: TaskDesc::Single(fn, ctx, owner).OnLane(Lane::Background) + ll::spawn.
+inline JobHandle background(void (*fn)(void*), void* ctx,
+                            uint64_t owner) noexcept {
+    TaskDesc d = TaskDesc::Single(fn, ctx, owner).OnLane(Lane::Background);
+    return ll::spawn(d);
+}
+
+// Уступка внутри длинной задачи: выполнить чужое + проверить stop/дедлайн.
+// Эквивалент: if (ll::yield_now()) return; // сворачиваемся
+inline bool yield_if_needed() noexcept {
+    return ll::yield_now();
+}
+
+// Structured scope вокруг f: вход, работа, дренированный выход.
+// Эквивалент: auto s = Scope::Enter(owner); f(s); s.Exit();
+// Возвращает false при карантине (задачи живы, unload запрещён).
+template <typename Fn>
+inline bool with_scope(uint64_t owner, Fn& f) noexcept {
+    Scope s = Scope::Enter(owner);
+    f(s);
+    return s.Exit();
+}
+
+} // namespace dota::jobs::opt
diff --git a/sdk/include/dota/jobs_abi.hpp b/sdk/include/dota/jobs_abi.hpp
new file mode 100644
index 00000000..293ac21f
--- /dev/null
+++ b/sdk/include/dota/jobs_abi.hpp
@@ -0,0 +1,68 @@
+#pragma once
+
+// SAM-57: Jobs ABI v2 — POD-типы группы Jobs (CoreApiTable, capability kCapJobs).
+//
+// COFF-контракт: только POD, без исключений/RTTI/STL, без thread_local.
+// Через границу COFF ходят только opaque handle (uint64_t) + thunk модуля
+// (fn_ptr + ctx); C++-объекты границу не пересекают.
+//
+// Решение открытого вопроса Р5 дизайна (§6.1): новые вербы растут в
+// CoreApiTable append-only (см. комментарий у Jobs-группы в bridge_def.hpp),
+// отдельного JobsApiTable* нет: одна точка входа плагина, пофункционная
+// capability-фильтрация уже есть, версионирование — одним kCurrentApiVersion.
+
+#include <cstddef>
+#include <cstdint>
+
+namespace dota {
+
+// Полосы приоритета пула (§6.7 М4). Значение — поле task_desc и свойство
+// сендера; хост обслуживает Critical первой, Background — только при пустых
+// остальных (первая жертва отмены).
+enum class Lane : uint8_t { Critical = 0, Default = 1, Background = 2 };
+
+using JobHandle = uint64_t;   // 0 = пустой handle (no-op для Jobs_Join2)
+using SnapHandle = uint64_t;  // 0 = пустой handle
+using ScopeId = uint64_t;     // 0 = нет scope
+
+inline constexpr JobHandle kInvalidJob = 0;
+inline constexpr SnapHandle kInvalidSnap = 0;
+inline constexpr ScopeId kInvalidScope = 0;
+
+// Снимок состояния пула для Jobs_PoolInfo.
+struct JobsPoolInfo {
+  uint32_t worker_count = 0;   // N воркеров пула (4–10, игровой поток не входит)
+  uint32_t worker_index = 0;   // индекс текущего воркера; kNoWorker вне пула
+  uint32_t queued_total = 0;   // задач в очередях (все полосы + деки)
+  uint32_t active_total = 0;   // задач исполняется прямо сейчас
+  uint8_t is_worker_thread = 0;
+  uint8_t is_main_thread = 0;
+  uint8_t reserved[2]{};
+};
+
+inline constexpr uint32_t kNoWorker = 0xFFFFFFFFu;
+
+// Описание задачи для Jobs_Spawn / Jobs_LaneSubmit. Фиксированный размер:
+// состояние модуля — либо inline (state[0..state_size), копируется хостом в
+// узел и передаётся в fn), либо внешнее (ctx, памятью владеет модуль).
+// state_size > 64 хост отклоняет (возвращает kInvalidJob).
+struct JobsTaskDesc {
+  void (*fn)(void* ctx) = nullptr;
+  void* ctx = nullptr;
+  // Модульный флаг отмены (nullable): хост опрашивает как atomic<uint32_t>,
+  // ненулевое значение = requested stop. Проверяется на границах задач и в
+  // Jobs_YieldNow; исполняющийся verb-вызов отмена не прерывает.
+  const volatile uint32_t* stop_flag = nullptr;
+  uint64_t owner_token = 0;   // owner-scope модуля (unload/reload, учёт)
+  uint32_t deadline_tick = 0; // 0 = без дедлайна (тик хоста GameRules_GetTick)
+  // Дефолт — Default(1): zero-init через {} не даёт Critical. Сырой memset(0)
+  // по-прежнему означает Critical(0) — низкоуровневый код задаёт полосу явно.
+  uint8_t lane = 1;           // dota::Lane как uint8_t (Critical=0 …)
+  uint8_t state_size = 0;     // 0..64
+  uint8_t reserved[2]{};
+  uint8_t state[64]{};
+};
+
+static_assert(sizeof(JobsTaskDesc) == 104, "JobsTaskDesc must stay 104 bytes");
+
+} // namespace dota
diff --git a/sdk/include/dota/snapshot.hpp b/sdk/include/dota/snapshot.hpp
index d718ba35..9bf3f2bc 100644
--- a/sdk/include/dota/snapshot.hpp
+++ b/sdk/include/dota/snapshot.hpp
@@ -53,6 +53,8 @@ struct SnapshotView {
     SoAEntityView cols{};
     bool has_tick = false;
 
+    uint64_t host_snap_ = 0; // SAM-57: ручка Jobs_SnapshotAcquire (0 = верба нет)
+
     bool IsValid() const noexcept { return has_tick; }
     size_t Size() const noexcept { return cols.count; }
     uint32_t Tick() const noexcept { return tick; }
@@ -67,8 +69,13 @@ struct SnapshotView {
     }
 
     void Release() noexcept {
-        // Точка подключения Jobs_SnapshotRelease, когда хост его заведёт:
-        // сейчас снимаем SDK-регистрацию и инвалидируем вид.
+        // SAM-57: Jobs_SnapshotRelease, когда верб есть; иначе только
+        // SDK-регистрация. Инвалидация вида — в обоих случаях.
+        if (host_snap_ != 0) {
+            if (detail::g_Api && detail::g_Api->Jobs_SnapshotRelease)
+                detail::g_Api->Jobs_SnapshotRelease(host_snap_);
+            host_snap_ = 0;
+        }
         if (owns_) {
             owns_ = false;
             detail_snapshot::ActiveSnapshots().fetch_sub(
@@ -90,6 +97,9 @@ namespace World {
 
 // Захват снапшота в начале тика. Только читаемые SoA-колонки, не весь мир.
 // Регистрирует снапшот как живой (см. SnapshotAcquire); пара — Release().
+// SAM-57: при наличии верба дополнительно берётся host-ручка
+// Jobs_SnapshotAcquire (интерфейс; наполнение — задача [5/8]); SDK-счётчик
+// живых снапшотов движется в обоих случаях (на нём стоят тесты).
 inline SnapshotView Snapshot() noexcept {
     SnapshotView snap;
     if (!detail::g_Api)
@@ -103,6 +113,8 @@ inline SnapshotView Snapshot() noexcept {
     snap.cols = detail::g_Api->World_GetSoAView();
     snap.has_tick = true;
     snap.owns_ = true;
+    if (detail::g_Api->Jobs_SnapshotAcquire)
+        snap.host_snap_ = detail::g_Api->Jobs_SnapshotAcquire(snap.tick);
     detail_snapshot::ActiveSnapshots().fetch_add(1,
                                                  std::memory_order_acq_rel);
     return snap;
diff --git a/sdk/include/fn/parallel.hpp b/sdk/include/fn/parallel.hpp
index ed3d756a..95f060d2 100644
--- a/sdk/include/fn/parallel.hpp
+++ b/sdk/include/fn/parallel.hpp
@@ -388,11 +388,36 @@ inline auto join(FnA&& a, FnB&& b) noexcept {
     using RetB = typename CtxT::RetB;
 
     CtxT ctx{a, b};
-    // Точка подключения Jobs_Join2: когда хост заведёт верб парного join,
-    // обе лямбды уедут в него напрямую вместо эмуляции через ParallelFor(2).
-    if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_ParallelFor) {
+    auto* api = ::dota::detail::g_Api;
+    // SAM-57: Jobs_Join2 — две ветви уходят двумя Spawn, ожидание — Join2
+    // с helping (ожидающий воркер ворует чужую работу). Low-level эквивалент:
+    // Jobs_Spawn(descA) + Jobs_Spawn(descB) + Jobs_Join2(ha, hb).
+    if (api && api->Jobs_Spawn && api->Jobs_Join2) {
+        // Join-ветви — обычный Default: join не тик-критичен и не должен
+        // конкурировать с Critical-полосой (полоса задаётся явно, не дефолтом).
+        dota::JobsTaskDesc da{};
+        da.fn = +[](void* p) { CtxT::Run(p, 0u); };
+        da.ctx = &ctx;
+        da.owner_token = ::dota::detail::g_PluginOwnerToken;
+        da.lane = static_cast<uint8_t>(dota::Lane::Default);
+        dota::JobsTaskDesc db = da;
+        db.fn = +[](void* p) { CtxT::Run(p, 1u); };
+        const uint64_t ha = api->Jobs_Spawn(&da);
+        const uint64_t hb = api->Jobs_Spawn(&db);
+        if (ha != 0 && hb != 0) {
+            api->Jobs_Join2(ha, hb);
+        } else {
+            // Пул недоступен: честный инлайн вместо потерянных ветвей.
+            if (ha == 0)
+                CtxT::Run(&ctx, 0u);
+            if (hb == 0)
+                CtxT::Run(&ctx, 1u);
+            if (ha != 0 || hb != 0)
+                api->Jobs_Join2(ha, hb);
+        }
+    } else if (api && api->Jobs_ParallelFor) {
         void (*thunk)(void*, uint32_t) = &CtxT::Run;
-        ::dota::detail::g_Api->Jobs_ParallelFor(2u, thunk, &ctx);
+        api->Jobs_ParallelFor(2u, thunk, &ctx);
     } else {
         CtxT::Run(&ctx, 0u);
         CtxT::Run(&ctx, 1u);
diff --git a/sdk/include/fn/task.hpp b/sdk/include/fn/task.hpp
index 5813404d..db465e08 100644
--- a/sdk/include/fn/task.hpp
+++ b/sdk/include/fn/task.hpp
@@ -250,15 +250,29 @@ namespace par {
 // outside senders. All scope.Spawn(...) senders are joined (or cancelled) on
 // scope exit, so no task outlives the owner token — compatible with unload.
 // Joining blocks: call from a worker/thread, never from the game thread
-// (AssertNotMainThread trips otherwise). Host Jobs_ScopeEnter/Exit verbs do
-// not exist yet — owner linkage is the plugin owner token via exec senders.
+// (AssertNotMainThread trips otherwise). Host Jobs_ScopeEnter/Exit verbs link
+// the scope to the owner token when present (SAM-57).
 class Scope {
 public:
-    explicit Scope(uint64_t owner) noexcept : owner_(owner) {}
+    // SAM-57: structured scope поверх Jobs_ScopeEnter/Exit: хост гарантирует,
+    // что unload/reload ждёт или отменяет все задачи scope. Без вербов —
+    // прежний fn::Scope + owner-токен (совместимость).
+    explicit Scope(uint64_t owner) noexcept : owner_(owner) {
+        if (auto* api = ::dota::detail::g_Api; api && api->Jobs_ScopeEnter)
+            scope_ = api->Jobs_ScopeEnter(owner);
+    }
 
     Scope(const Scope&) = delete;
     Scope& operator=(const Scope&) = delete;
 
+    // Деструктор НЕ трогает хост: Jobs_ScopeExit дренирует до таймаута хоста
+    // (10с), скрытый блок в noexcept-деструкторе запрещён — контракт
+    // «never blocks», как у dota::jobs::Scope без магии в деструкторе.
+    // Незакрытый scope подбирает CancelByOwner при unload (host стирает
+    // запись scope и стек owner_scopes_); результат карантина (false) и
+    // повторный выход — только через явный JoinAll.
+    ~Scope() noexcept = default;
+
     template <typename Sender>
     requires exec::detail::IsSender<std::remove_cvref_t<Sender>>
     bool Spawn(Sender&& sender) noexcept {
@@ -268,17 +282,34 @@ public:
     void CancelAll() noexcept { inner_.CancelAll(); }
     bool PollReady() const noexcept { return inner_.PollReady(); }
 
+    // false = карантин хоста (задачи scope живы): unload запрещён, повторный
+    // JoinAll или CancelByOwner при unload добьёт scope.
     bool JoinAll(dota::Duration timeout) noexcept {
         AssertNotMainThread("fn::par::Scope::JoinAll must not run on main thread");
-        return inner_.JoinAll(timeout);
+        const bool ok = inner_.JoinAll(timeout);
+        const bool host_ok = ExitHostScope(); // дренирует scope хоста (до 10с)
+        return ok && host_ok;
     }
 
     bool JoinAll() noexcept { return JoinAll(dota::Duration{30.0f}); }
 
     uint64_t Owner() const noexcept { return owner_; }
+    uint64_t HostScope() const noexcept { return scope_; }
 
 private:
+    bool ExitHostScope() noexcept {
+        if (scope_ == 0)
+            return true;
+        bool ok = true;
+        if (auto* api = ::dota::detail::g_Api; api && api->Jobs_ScopeExit)
+            ok = api->Jobs_ScopeExit(scope_);
+        if (ok)
+            scope_ = 0; // карантин: scope_ сохранён для повтора
+        return ok;
+    }
+
     uint64_t owner_ = 0;
+    uint64_t scope_ = 0;
     ::fn::Scope inner_{};
 };
 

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
