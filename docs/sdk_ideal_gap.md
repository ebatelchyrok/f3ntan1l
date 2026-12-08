# SDK-идеал: gap-аудит против целевого дизайна (SAM-56, задача [1/8])

Дата аудита: 2026-12-06. База: HEAD рабочего дерева `SAM-56`
(целевой дизайн — [SDK-DESIGN-RU.md](SDK-DESIGN-RU.md), главы 1–10;
исходные разборы Umbrella / Melonity / Octarine / VScript — по тексту дизайна).

## 0. Рамка: поправка владельца от 2026-12-06 (отменяет фасадную модель)

Ниже слова «фасад» в цитатах дизайна читаются как отменённые. Целевая модель —
три равноправных публичных слоя, и весь аудит ведётся в её терминах:

1. **Low-level (L0)** — первоклассный: прямые типизированные verb'ы 1:1,
   чтение/запись полей схемы, хэндлы и их внутренности, offset'ы и константы
   из данных кодогена, сырые структуры событий/сообщений, прямой order emission.
   Никаких capability-стен вокруг сырого доступа внутри песочницы плагина
   (COFF-контракт и безопасность хоста сохраняются).
2. **Core** — тонкие прозрачные доменные типы и методы: каждый метод —
   обозримая обёртка над low-level (видно, во что разворачивается; ноль скрытых
   аллокаций, скрытого состояния и магии), сильные типы и генерируемые данные
   (enum'ы, ID, аксессоры полей как прямые get/set, спешлы как типизированные данные).
3. **High (opt-in)** — сахар поверх (query-цепочки, комбо-примитивы, симуляция,
   humanizer): никогда не единственный путь; каждая операция разложима, документация
   показывает её low-level эквивалент.

Следствие для аудита: сгенерированные per-ability/per-hero классы
(`sdk/include/dota/generated/abilities/lion.gen.hpp`,
`sdk/include/dota/generated/heroes/lion.gen.hpp`) засчитываются как **core**,
а не как запрещённые «толстые обёртки» — они прозрачны (inline над verb'ами),
данных, и автор всегда может спуститься на verb'ы в той же строке.
Претензия дизайна к ним сохраняется только там, где они нарушают П10
(заглушки с правдоподобными нулями — см. G-T-02).

Критерий приёмки по слоям (проверяется тремя спеками
`docs/sdk_ideal_examples/lion_{lowlevel,core,mixed}.spec.cpp`):
эталон Lion пишется (а) целиком на low-level, (б) целиком на core,
(в) смесью. Сегодня не собирается ни один вариант — каждый блокер ниже
привязан к теме задачи набора [2/8]–[8/8] (числовые номера ставит поллер:
в этом чекауте текстов sibling-задач нет, поиск `SAM-5*` по `docs/`
находит только `REPO-MAP.md`).

Легенда: ✅ ЕСТЬ · 🟡 ЧАСТИЧНО · ❌ НЕТ · ➡️ ВНЕ SCOPE SAM-63 (в тему [8/8] не входит; трекер эпика — указанный набор по §11, критерии приёмки — в строке; эпик-статус «не делаем» этим PR НЕ заявляется — он требует зафиксированного решения владельца, см. §13). Каждое утверждение — с доказательством
`файл:строка`. Поиск «0 совпадений» означает ripgrep по указанному дереву.

## 1. Слои и GameIR (гл. 2)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-L-01 | GameIR как единый вход генераторов (§2.1) | 🟡 ЧАСТИЧНО | GameIR-артефакт есть: `tools/codegen-cue/game_ir.cue` + экспорт `gameIR` (`justfile:272`) + гейт `gameir` в `codegen-rs-check`; protobuf-структуры генерируются из GameIR (`protobuf_messages.gen.hpp:5`, `gcmsgs.rs`) | Версионируемый IR есть; IR-diff патча игры гейтом не проверен |
| G-L-02 | L0 частично генерируется (verb'ы чтения полей/событий из IR, §2.2) | 🟡 ЧАСТИЧНО | `bridge_def.hpp` — единый X-macro реестр (как требует дизайн); schema-verb'ы регистрируются вручную, доменные данные (ID, спешлы, события, protobuf) генерируются из GameIR/cue | Ни один verb чтения не генерируется из данных; добавление поля = ручная правка реестра |
| G-L-03 | L1: enum'ы/ID генерируются, «ни одной ручной строки» (§2.2) | 🟡 ЧАСТИЧНО | `generated/domain_ids.gen.hpp` (`LionFingerOfDeath`, `Modifier_LionFingerOfDeath`), `generated/game_database.gen.hpp` (KV-разбор Lion: `abilities` + `BuffId` + linked-флаги) | Ручные дубли поверх IR: `Special_Damage` как deprecated-дубль `DamageValue` ([lion.gen.hpp](sdk/include/dota/generated/abilities/lion.gen.hpp:21)); строковые входы verb'ов живы (`NPC_GetAbility(npc, name)`, `NPC_GetItem(npc, name)` [bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:102)) |
| G-L-04 | Три публичных слоя разделены (§2.2 + поправка) | ✅ ЕСТЬ (SAM-63) | Сырое вынесено из доменных классов: `dota::detail::raw` ([raw.hpp](sdk/include/dota/detail/raw.hpp:1): `Get/Set/ReadBlob/UtlVector/ResolveRaw/VCall/CallVFunc`), host-only резолв — [entities.hpp](sdk/include/dota/entities.hpp:83) (`detail::DirectRawPtr`, не метод доменного типа); публичных `Raw()/VCall()/CallVFunc()/Get(Hash32)/ReadBlob()/WriteClientField()` у `CObject` больше нет. Слои именованы: low ([low.hpp](sdk/include/dota/low.hpp:1)), core (тонкие типы), high (opt-in сахар). Low-only эталоны: `plugins/sam63_lion_combo_low.cpp`, `sam63_farm_assist_low.cpp`, `sam63_map_aware_low.cpp`, `sam63_threat_par_low.cpp` | Закрыт набором [8/8] (SAM-63, раунд 1) |
| G-L-05 | Гейты кодогена: parity / no-handwritten / verb-coverage / IR-diff (§2.4) | 🟡 ЧАСТИЧНО | `just codegen-rs-check`: cue + parity + percent-parity + gen-config + no-handwritten + frozen-headers + gameir + verb-coverage + gcmsg; плюс `wrapper-coverage-check`, `vscript-coverage-check`, `fn-budget-check` | Есть всё, кроме IR-diff патча игры (см. G-L-01) |

## 2. Типизация (гл. 3)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-T-01 | Strong units, `Seconds`/`Radians` — непрозрачные (§3.1) | 🟡 ЧАСТИЧНО | `struct Seconds`/`struct Radians` — сильные типы ([types.hpp](sdk/include/dota/types.hpp:60), [types.hpp](sdk/include/dota/types.hpp:85)); `Distance`/`Duration`/`Damage` — структуры (`.units` в `starter_script.cpp:58`; `Duration{...}` в `core_entities.hpp:180`) | `Degrees→Radians` дороги нет; правило «verb'ы принимают только свой тип пространства» не выражено |
| G-T-02 | Спешлы — генерируемые типизированные аксессоры (§3.2) | 🟡 ЧАСТИЧНО | `SplashRadiusScepter(int lvl)` → `ReadSpecial<Distance>(SpecialKey::…, lvl)` ([lion.gen.hpp](sdk/include/dota/generated/abilities/lion.gen.hpp:19)); `me.GetAbility<abilities::LionFingerOfDeath>()`, `heroes/lion.gen.hpp:15` | Форма — `ReadSpecial<T>(SpecialKey)` с ключом-enum'ом, а не `Specials().Radius(level)`; семантические теги (`radius→Distance`) применены, но рядом — **заглушки с правдоподобными нулями** (нарушение П10): `HealAmount → 0.0f`, `StunDuration → Duration{0.0f}`, `TargetCount → 0` ([lion.gen.hpp](sdk/include/dota/generated/abilities/lion.gen.hpp:36)); строковый `GetLevelSpecialValueFor` жив в `Data_EvalAbilitySpecial(ab, key_hash, …)` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:55)) |
| G-T-03 | События/net-сообщения — структуры + подписка по типу (§3.3) | 🟡 ЧАСТИЧНО | Типизированные payload-view + `fire::<Event>::Fire`, 276 событий в `game_event_payloads.gen.hpp`; подписки — push-колбэки доменного типа + курсорные `events::Listen/ListenAs` (per-subscriber курсор, без дупов, caller-буфер); эталон (в) — push `OnTeleportChanged` + `EventBuffer` с drain-подпиской | Цепочки `events.on<T>().buffer().subscribe` как синтаксиса нет (есть примитивы: курсор + `EventBuffer`/`KeyedEventBuffer`); исходящие `Events_PostGame(name, entity, n, f)` нетипизированы (int+float) |
| G-T-04 | Ордера: `OrderTag`, `OrderBuilder`, стадии, без boolean-trap (§3.4) | 🟡 ЧАСТИЧНО | Транспорт с тегом есть на уровне ABI: `Orders_SubmitTagged(TaggedOrderAbi)` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:558)); `PrepareOrderEvent`/`InterceptContext<OrderPayload>`, `OnPrepareUnitOrders` ([script.hpp](sdk/include/dota/script.hpp:37)) | `OrderTag`/`OrderBuilder`/`OrderReceipt` есть (`orders.hpp:37,78,137`; `SubmitWithTag` → `Result<OrderReceipt, OrderError>`); `ExpectedState`/`OrderStage` отсутствуют (поиск — 0). Boolean-trap перегрузки живы ради совместимости (`CastNoTarget/CastPosition(queue, push, execute_fast, …)`), сырой `Order_Submit` остаётся слоем L0 |

## 3. Поверхность и `detail::` (гл. 4, через поправку)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-S-01 | Сырое отделено от доменного (§4.1) | ✅ ЕСТЬ (SAM-63) | Сырых методов у доменных типов нет (см. G-L-04). Колбэки принимают домен: `EntityHurtEvent/EntityKilledEvent`, `UnitAnimationState`, `TrackedParticle`, `SoundEvent`, `KeyEvent`, `events::GameEventView` ([script.hpp](sdk/include/dota/script.hpp:21)); `*Abi` — только wire-формат, декодируется на границе AutoWire ([menu_and_callbacks.hpp](sdk/include/dota/menu_and_callbacks.hpp:883)); requires(Abi)-ветки и Abi-строки в авторских доках удалены, allowlist G11 — 0 записей (любой новый Abi-колбэк роняет гейт) | Закрыт набором [8/8] (SAM-63, раунд ревью-1) |
| G-S-02 | Одно каноническое имя (§4.2) | ✅ ЕСТЬ (SAM-63) | Мажорное переименование выполнено: дубли `X()/GetX()` удалены, вызовы мигрированы (`starter_script`, эталоны, доки — на `Pos()`/`Health()`/`AttackRange()`); гейт G13 запрещает возврат имён (`refgate.py:275`); `Special_Damage` — deprecated-дубль под G1a, без парных имён — «НЕ трогать» (`canon_names.md`) | Закрыт набором [8/8] |
| G-S-03 | `umbrella_parity.hpp` → чек-лист в `tools/check/` (§4.3) | ✅ ЕСТЬ | Шим — только инклюды домов ([umbrella_parity.hpp](sdk/include/dota/umbrella_parity.hpp:1)); чек-лист — [tools/check/parity_coverage.md](tools/check/parity_coverage.md) с колонкой «Проверено» (гейт G12 + `just test`); запрет инклюдов — гейт G12 в `tools/refgate/refgate.py` (allowlist пуст) | Закрыто набором [8/8]: роспуск + машиночитаемый гейт; живая проверка не требуется |
| G-S-04 | Жизненный цикл без сносок: фаза Spawning vs полный доступ (§4.4) | ✅ ЕСТЬ (SAM-63) | Фаза — тип `dota::SpawnPhase` (`Spawning`/`Spawned`, `phase.hpp`) **и** параметр доставки: AutoWire завайривает двухаргументные `OnEntityCreate(CEntity, SpawnPhase)` = `Spawning`, `OnNpcSpawned(CNPC, SpawnPhase)` = `Spawned` (`menu_and_callbacks.hpp::AutoWireCallbacks`; одноаргументные формы сохранены для совместимости); `OnEntityCreate` = `Spawning` (Option-чтения: `Pos`/`Health`/`Mana`, `low::GetField`, `TryRead`), onSpawned = `OnNpcSpawned` + курсорная `events::ListenAs<payload::NpcSpawned::View>`; формы пинит Suite 40(f) (`fentanyl_sdk_tests.cpp::RunSuite40Sam63`), узкие типы доставки — гейт G7 | Закрыт набором [8/8] (SAM-63, раунд ревью-3) |

## 4. Рантайм `fn::` (гл. 5)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-F-01 | Монолит `core_stl.hpp` разобран на тиры T0/T1/T2 с бюджетами (§5.3) | 🟡 ЧАСТИЧНО | Тиры enforced: `just fn-budget-check` (tier-зависимости, запрет facade-include для conformant-заголовков); гранулярные заголовки рядом (`span/option/result/defer/hash/bits/stop_token/flat_map/ring_buffer/rand/algo/exec/parallel/task/str/strbuf/variant/...`); `core_stl.hpp` — агрегатор с планом миграции на granular | Бюджетов в КБ и запрета транзитивного реэкспорта нет; агрегатор тянется отовсюду |
| G-F-02 | Критерий включения §5.2 применён (JsonWriter/str-split в host) | 🟡 ЧАСТИЧНО | `fn/str.hpp`, `strbuf.hpp`, `variant.hpp` лежат в плагинном рантайме; аудит состава под критерий не проводился в этой задаче | Требуется поштучный разбор (каждый заголовок — под 4 пункта критерия); здесь только зафиксировано |

## 5. Асинхронность и параллелизм (гл. 6)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-J-01 | Пул + Jobs ABI v2: 5 verb'ов + 8 новых (§6.1) | ✅ ЕСТЬ | Есть 5: `Jobs_ParallelFor` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:185)), `Jobs_EnqueueAsync`, `Jobs_EnqueueMainTick`, `Jobs_CancelByOwner`, `Jobs_IsMainThread` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:495)). Поиск `Jobs_Spawn\|Jobs_Join2\|Jobs_PoolInfo\|SnapshotAcquire\|LaneSubmit\|Jobs_YieldNow\|TickRemaining` по `bridge_def.hpp`+`exec.hpp`+`parallel.hpp`+`task.hpp` — устарело: все verb'ы в реестре (`bridge_def.hpp:826-836`): PoolInfo/Spawn/Join2/ScopeEnter/YieldNow/TickRemainingNs/SnapshotAcquire/SnapshotRelease/LaneSubmit; SDK-обвязка: `jobs::pool_info` (`jobs.hpp:23`), `fn::par::Scope` поверх ScopeEnter/Exit (`task.hpp:296`), `SnapshotView` поверх Acquire/Release (`snapshot.hpp:51`) | Закрыт; внутренности планировщика (Chase-Lev/парковка) — host-only по архитектуре |
| G-E-01 | Senders: 3 канала, `let_*`/`upon_*`, `starts_on`/`on`, `split`, variadic `when_all`, `timeout`-адаптер, `retry`, сквозной StopToken, schedulers-типы с affinity (§6.2) | 🟡 ЧАСТИЧНО | Есть: `ThenSender/ThenClosure` (*then*-конвейер), бинарный `WhenAll` (`WhenAllState<R1,R2>`), `ContinuesOn` (3 исхода `Value/Error/Stopped` — [exec.hpp](sdk/include/fn/exec.hpp:324)), `SyncWait` + `SyncWaitTimeout` ([exec.hpp](sdk/include/fn/exec.hpp:1213)), `WorkerPool()`/`GameTick()` планировщики ([exec.hpp](sdk/include/fn/exec.hpp:26)). Ошибка — фиксированный `ExecError` ([exec.hpp](sdk/include/fn/exec.hpp:18)), а не типизированный `E` | Есть: `let_value` (`exec.hpp:2619`), `upon_error` (2299), `starts_on`/`StartsOn` (3650), `On(sched, sender)` (3673), `split` (4321), variadic `when_all`/`when_any` (4096), `timeout()` (DeadlineExceeded, `exec.hpp:26`), `retry` (3848), StopToken (Scope/Task), `WrongThread`+`Affinity` (`exec.hpp:27,57`), `PhaseScheduler`/`LaneScheduler`/`SnapshotScheduler` (`phase.hpp:182`, `exec.hpp:124`, `snapshot.hpp:190`); эталоны (а/б/в/г) потребляют `Just`/`Then`/Scope/`EventBuffer` | Остаток: типизированная ошибка `E` (`ExecError` фиксирован) + host-проверка affinity ([2/8]) |
| G-C-01 | Три мира слиты в exec (§6.3) | ➡️ [5/8] | Три мира сосуществуют: `fn::Scope/JoinHandle` + `TaskScope` + `ActionPlanner` ([task_scope.hpp](sdk/include/dota/task_scope.hpp:53), очередь действий 204), корутины `dota::Task` + `WaitTicks/WaitSeconds` + `co_await` ([async.hpp](sdk/include/dota/async.hpp:528)), отдельный `dota::rx` (`rx.hpp` в списке заголовков) | Решение — PR набора [5/8] (вне scope SAM-63 [8/8]; §11): `Scope/JoinHandle` выражен через exec-каналы; `ActionPlanner` удалён (очередь — планировщик как сендер); `dota::Task` — синтаксис над сендерами со сквозным StopToken; `dota::rx` — адаптеры над exec-подписками. В scope SAM-63 [8/8] не входит; эпик-решение — за владельцем в PR набора [5/8] |
| G-P-01 | Фазы тика, снапшот, lanes, backpressure (М1–М5, §6.7) | 🟡 ЧАСТИЧНО | Есть: `GameTickScheduler` ([exec.hpp](sdk/include/fn/exec.hpp:44)), `TaskScope` (structured scope), `Humanizer_*` verb'ы (гейт ордеров — [bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:566)), `Orders_SubmitTagged` + `Orders_ClaimUnit` (арбитраж — [bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:560)) | Нет (поиск — 0): `TickPhase/PhaseScheduler`, `SnapshotView`/`World::Snapshot`, `Jobs_Snapshot*`, `speculate`, `Lane::*/on_lane`, `buffer()/Overflow::/coalesce_by`. Query без `.par()`: только последовательный `UnitStream` с капом `MaxCap = 64` ([query.hpp](sdk/include/dota/query.hpp:13)) — кап как лимит результата, а не размер батча |

## 6. Математика (гл. 7)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-M-01 | `dota::math`: geometry kit, `Option`-семантика (§7.1) | ➡️ [6/8] | `namespace math` / `namespace sim` в `sdk/include` — 0 совпадений. `projectile_intercept/angle_lerp/Trajectory` — 0 (совпадают только имена KV-спешлов, напр. `DamageDistributionDuration` в [meepo.gen.hpp](sdk/include/dota/generated/abilities/meepo.gen.hpp:109)) | Решение — PR набора [6/8] (вне scope SAM-63 [8/8]; §11; GridNav-часть уже есть — см. G-M-03): `dota::math` с `Segment2/Circle/AABB2/Polygon/Ray2`, `closest_point/distance/intersects/ray_circle/point_in_polygon`, `SkillshotShape`, `projectile_intercept → Option<Vec2>`; предикт — формулы платформы, а не только verb `NPC_PredictPos`. В scope SAM-63 [8/8] не входит; эпик-решение — за владельцем в PR набора [6/8] |
| G-M-02 | Кривые/траектории, матрицы, статистика (§7.2/7.3/7.5) | ➡️ [6/8] | Файла `fn/math.hpp` нет; `time_to_face` — 0 совпадений | Решение — PR набора [6/8] (вне scope SAM-63 [8/8]; §11): `lerp/smoothstep/ease_*` в `fn::math`, `Trajectory/position_at`, `Mat4`, `Ema/WindowStats/DamageDistribution`, `time_to_face`. В scope SAM-63 [8/8] не входит; эпик-решение — за владельцем в PR набора [6/8] |
| G-M-03 | Spatial grid + SoA-batch публичные (§7.4/7.6) | 🟡 ЧАСТИЧНО | Есть: `CountInRadius2D` ([simd_soa.hpp](sdk/include/dota/simd_soa.hpp:59)), `Spatial_BestCircle/Rect/VectorAoE` verb'ы ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:163)), `GridNav_*` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:172)) | Нет публичного `SpatialGrid` на снапшоте, нет `Columns()`/batch-примитивов; радиус-запросы — линейный обход (`UnitStream::InRadius` — `Where` по всем, [query.hpp](sdk/include/dota/query.hpp:66)) |

## 7. Симуляция (гл. 8)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-SIM-01 | `sim::World`: снапшот→fork→what-if, Sim-1/2/3, confidence, детерминизм, бюджет (§8.2–8.4) | ➡️ [7/8] | `SimLevel/SimConfidence/sim::World/from_snapshot` — 0 совпадений. Есть предшественники: `Sim_Capture/InjectAction/Step/Evaluate` verb'ы ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:179)), `NPC_PredictPos`, трекеры `prediction.hpp` + `HealthPred_*` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:461)), эвристики `combat.hpp` (`HighestThreat`, `EffectiveHP`, `EstimatedAttackDamageTo`) и `play.hpp` (combo-план) | Решение — PR набора [7/8] (вне scope SAM-63 [8/8]; симуляция после [6/8] по §11): `sim::World` со снапшот→fork→what-if, Sim-1/2/3, `confidence()`, `SimBudget`, `advance(horizon)`, `issue/cast` на модели, перепроверка `ExpectedState`/`StaleSnapshot`, `PredictionFeed`; `Sim_Evaluate` — composable-модель на аренах. В scope SAM-63 [8/8] не входит; эпик-решение — за владельцем в PR набора [7/8] |

## 8. Эталон главы 10 (комбо Lion) — построчный разбор

Идеал (дизайн §10): следит за врагами → параллельно считает угрозы по снапшоту →
симулирует убийство → выдаёт ордер в фазе Orders. Три записываемых варианта —
`docs/sdk_ideal_examples/lion_{lowlevel,core,mixed}.spec.cpp`
(намеренно `.spec.cpp` в `docs/`: `plugins/*.cpp` собирается glob'ом —
см. `plugins/BUCK:1`, `justfile:89` — некондиционный пример там сломал бы build;
плюс `#error`-гвард `SAM56_SPEC_GATE` внутри каждого файла, так что защита
держится содержимым, а не только расположением).
Вариант `mixed` ближе всего к тексту главы 10.

| Строка эталона | Статус сегодня | Блокер |
|---|---|---|
| `ctx.events().on<PlayerRespawned>().on(Phase<TickPhase::Think>()).buffer(8, …).subscribe(…)` | ❌ | G-T-03 (нет подписки по типу), G-P-01 (нет фаз, нет backpressure) |
| `snap = World::Snapshot()` | ❌ | G-P-01 (нет `SnapshotView`, снапшота тика) |
| `snap.Heroes().par().enemies_of(…).alive().exclude_illusions().in_radius_of(…).filter(…).collect()` | ❌ частично | `World::Heroes().EnemiesOf().Alive()` ✅ ([starter_script.cpp](plugins/starter_script.cpp:61)); `.par()/.collect()`-sender ❌ (G-P-01); `exclude_illusions/in_radius_of(Distance)` — имён нет (G-S-02) |
| `scope.spawn(sender \| continues_on(…) \| let_value(…))` | ❌ | `let_value` ❌ (G-E-01); `Scope::spawn` sender'а — см. G-C-01 |
| `upon_error`, `continues_on(Phase<Orders>())`, `then(…)` | ❌/🟡 | `then/continues_on(GameTick)` ✅; `upon_error`, фазы ❌ (G-E-01, G-P-01) |
| `exec::speculate(variants, first_satisfying) \| timeout(12_ms, GameTick())` | ❌ | М3 + `timeout`-адаптер (G-P-01, G-E-01) |
| `sim::World::from_snapshot(snap, Circle, SimLevel::Combat)`, `w->cast(finger, foe)`, `w->advance(…)`, `w->alive/confidence()` | ❌ | G-SIM-01 целиком |
| `finger.CastRange() + 150_u`, `finger.CastPoint() + 0.25_s`, `Distance/Speed/Seconds` | 🟡 | `CastRange/CastPoint` ✅ ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:137)); `150_u`/`0.25_s` литералы и `Speed` — см. G-T-01 |
| `finger.CastTarget(target, ExpectedState{…}) → Result<_, CastError>` | 🟡 | `CastError/CheckCast/CanCast` ✅ ([entities.hpp](sdk/include/dota/entities.hpp:1115)); `ExpectedState/StaleSnapshot` ❌ (G-T-04, G-SIM-01) |
| `Humanizer::Confirm(tag)`, `OrderTag` | ❌/🟡 | `Humanizer_*` verb'ы ✅; `Confirm/OrderTag` ❌ (G-T-04) |
| Ни одной строки-имени, ни одного сырого verb'а у автора (П2/П3) | ❌ | `NPC_GetAbility(npc, name)`, `Data_FindAbilityVData(ability_name)` принимают строки ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:53)) — G-L-03 |

Вывод: эталон **не собирается**; упрощать его запрещено задачей — каждый блокер
выше поименован и привязан. Ближайший собираемый родственник — стиль
[starter_script.cpp](plugins/starter_script.cpp:45) (последовательный query +
`CastIfReady` + greedy combo-план из `play.hpp`).

## 9. Три дополнительных сценария (спецификации идеального API)

### С1. Farm / last-hit помощник с предиктом и очередью ордеров (средняя сложность)

Идеал (core + opt-in high; low-level эквивалент — `Order_Submit` +
`NPC_PredictPos` + `HealthPred_PredictHP` напрямую):

```cpp
// Подписка — по типу события (G-T-03).
events.on<CreepSpawned>().subscribe([&](const CreepSpawned& e) {
  farmWatch.track(e.creep, e.waveId);
});

// Каждый Think: свой урон по каждому своему крипу в окне добивания.
auto plan = farmWatch.bestLastHit(
    me, sim::DamageAt(MeAttackDamage(me)),   // G-SIM-01: Sim-1 оценка
    lookahead = TimeToImpact(me));           // G-M-02: время полёта атаки
if (plan && plan->confidence != SimConfidence::Degraded)
  queue.orders().attack(plan->creep).holdIf(plan->allyDenies).submit();
// submit() — один OrderBuilder (G-T-04); очередь — планировщик как сендер (G-C-01).
```

Мешает сегодня: нет типизированных `events.on<T>` (G-T-03); нет Sim-1 как
композабельной функции (только verb `NPC_PredictPos` + `HealthPred_*`);
атака — boolean-trap перегрузки (G-T-04); очередь ордеров — `ActionPlanner`,
отделённый от exec (G-C-01).

### С2. Map-awareness: трекинг проджектайлов/курьеров + реакции с backpressure (средняя)

Идеал:

```cpp
events.on<ProjectileLaunched>()
    .on(GameTick())
    .buffer(64, Overflow::DropOldest)        // G-P-01/М5: backpressure
    .coalesce_by([](auto& e){ return e.source; })
    .subscribe([&](const ProjectileLaunched& e) {
      auto dodgeWindow = sim::Intercept(e);  // G-M-01: Option<Vec2>
      if (dodgeWindow && threatToCaravan(e, courier_))
        Orders::Submit(OrderBuilder{UnitOrder::MoveTo, courier_, safePoint(e)});
    });
```

Мешает сегодня: подписка — push-колбэк `OnLinearProjectileCreate` без политик
переполнения ([script.hpp](sdk/include/dota/script.hpp:31)); `coalesce_by/buffer`
отсутствуют (G-P-01); `projectile_intercept → Option<Vec2>` отсутствует (G-M-01);
ордер — только `Order_Submit(OrderEvent&, priority, ttl_ms)` (G-T-04).

### С3. Тяжёлый просчёт: параллельный скоринг угроз по всем героям на снапшоте каждый тик (высокая)

Идеал (low-level эквивалент — `Jobs_ParallelFor` вручную + ручной батчинг):

```cpp
auto snap = World::Snapshot();                        // G-P-01
auto scores = snap.Heroes().par()                     // один .par(), G-P-01
  .enemies_of(me).alive()
  .map([&](CHero h){ return Threat{h, sim::DpsAgainst(h, me, SimLevel::Combat)}; })
  .reduce_max_by(&Threat::value);                     // ordered, детерминирован
// Ручное перемещение (CRT-free, без std::move): static_cast к rvalue-ссылке.
auto owned = static_cast<decltype(scores) &&>(scores);
scope.spawn(owned
  | continues_on(Phase<TickPhase::Think>()) | then(useScores));
```

Мешает сегодня: нет снапшота и `.par()` (G-P-01) — единственный путь
`Jobs_ParallelFor(count, fn, ctx)` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:185))
с ручной нарезкой и без контроля чтения живого мира с воркера;
нет `reduce_max_by`/ordered-редукции (G-P-01); `sim::DpsAgainst` нет (G-SIM-01);
детерминизм 1-vs-6 воркеров не гейтится (G-L-05).

## 10. Сверка с референсами (таблица гл. 9)

«Есть у них, нет у нас» → решение (задача набора / осознанно не делаем).
«Есть у нас лучше» опущено (не предмет gap-карты).

| Ось (гл. 9) | Разрыв «у них есть — у нас нет» | Решение |
|---|---|---|
| Типизация на границе | Octarine: per-ability именованные методы (`GetBaseAOERadiusForLevel`) | Задача набора по спешлам (G-T-02): есть `ReadSpecial<T>`, не хватает именованных аксессоров без `SpecialKey` |
| Типизация на границе | Umbrella/Melonity: строковые `GetAbility("name")` как фича | Осознанно не делаем: П3 запрещает строки; строковые входы verb'ов — закрыть (G-L-03) |
| Модель сущностей | Umbrella: хардкод `GetSpiritBear/GetMeepoIndex/Bottle/PowerTreads` | Осознанно не делаем как код: только данными IR (П2). Verb'ы `CustomEntities_GetSpiritBear…`, `Item_GetBottleRuneType/GetPowerTreadsStat` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:573)) держать как данные, расширять через роли/теги (G-L-03) |
| Ошибки | Ни у кого нет ошибок-типов; у нас частично есть (`CastError`, `Result`) | Задача набора по доменным ошибкам: `OrderError/ExecError/SimError`, `set_error(E)` (G-T-04, G-E-01) |
| Async | Octarine: Promise на границах + TaskManager | Осознанно не делаем как Promise: единый exec (G-E-01, G-C-01) |
| Parallel | Ни у кого нет | Задача набора по пулу/query/scope (G-J-01, G-P-01) — делать с нуля |
| Игровой поток | Umbrella: сноски «must be called from game thread» | Осознанно не делаем как сноски: affinity — тип планировщика (G-E-01) |
| Симуляция | Ни у кого нет (Melonity — deprecated-обрубок) | Задача набора по симуляции (G-SIM-01) |
| Математика | Umbrella: богатые Vector/Color/GridNav; Melonity `GetTimeToFace`; Octarine Vector3/Pathfinder | Задача набора по `dota::math` (G-M-01–G-M-03); GridNav-часть уже есть |
| Рантайм | Octarine: JS stdlib + GC/Map | Осознанно не делаем: value-хэндлы без GC (П5); рантайм — `fn::` v2 по бюджету (G-F-01) |
| VScript/Lua surface | Нативный VScript API Valve | Осознанно не делаем построчного паритета: VScript — источник данных кодогена (`source2-dump/vscript-api`, PARTIAL — см. SDK-DESIGN-RU §13), а не surface для копирования |

## 11. Привязка блокеров к задачам набора [2/8]–[8/8]

Числа ставит поллер/владелец (текстов sibling-задач в чекауте нет); ниже — темы,
по одной на задачу [2/8]–[8/8], порядок — по зависимостям фаз §11 дизайна
(пул раньше exec, снапшоты раньше симуляции):

[2/8]. **Сильные типы + гигиена поверхности** → G-T-01, G-S-01, G-S-02, G-S-03, G-L-04 (фаза 0).
[3/8]. **GameIR + генераторы L2/L3-механики + гейты** → G-L-01, G-L-02, G-L-03, G-L-05, G-T-02, G-T-03 (фаза 1; G-L-05 — гейты кодогена).
[4/8]. **Пул и Jobs ABI v2** → G-J-01 (фаза 2).
[5/8]. **Единый exec + слияние трёх миров + бюджеты тика** → G-E-01, G-C-01 (фазы 3–4); в параллель — **рантайм `fn::`** → G-F-01, G-F-02 (тиры/бюджеты, критерий включения).
[6/8]. **Query/снапшоты/фазы/lanes/backpressure + spatial grid** → G-P-01, G-M-03 (фаза 4); в параллель — **математика** G-M-01, G-M-02 (фаза 5).
[7/8]. **Симуляция** → G-SIM-01 (фаза 6, после темы [6/8]).
[8/8]. **Ордера end-to-end + паритет/документация** → G-T-04, G-S-04, таблица §10 (фаза 7).

Живая игра недоступна агенту: всё, что требует live-проверки (цена снапшота Р3,
точность Sim-2/3 Р4, калибровка threat-скоринга С3, order emission E1/E2 из
`sdk_gap_roadmap.md` П0-1), оформляется MockWorld/офлайн-гейтом в каждой задаче +
пункт «нужна живая проверка владельца».

## 12. Что НЕ менялось в этой задаче

Ни одной правки публичного API: diff — только `docs/sdk_ideal_gap.md` (этот файл)
и `docs/sdk_ideal_examples/*.spec.cpp` (спецификации: лежат вне `plugins/`
и содержат `#error`-гвард — сборка только с `SAM56_SPEC_GATE`, build'ом не собираются).
`PLAN.md` — служебный, в коммит не входит.

## 13. Построчные решения раунда SAM-63 (2026-12-07, правки раунда ревью-1)

Каждый разрыв §1–§9 — разобран здесь в scope ЭТОГО PR (SAM-63 [8/8]):
закрыт в SAM-63, частично закрыт в SAM-63 с именованным остатком, либо
вне scope SAM-63 [8/8] (тема этого PR — слои low/core/high, контроль,
эталоны; фазы тика, exec, математика и симуляция — темы других наборов
по §11; остаток ордерной темы G-T-04 — тоже диспозиция этого PR,
см. строку ниже). Диспозиция каждой строки для scope SAM-63 — решение
этого PR, и scope SAM-63 этим PR исчерпывается; столбец «трекер эпика»
ниже — только маршрутизация по разложению эпика на наборы (§11), а не
заявление эпик-закрытия: эпик-закрытий по чужим темам этот PR не заявляет,
и эпик-статус «осознанно не делаем» этот PR ни по одной строке НЕ заявляет —
он требует зафиксированного решения владельца (делать в наборе-трекере
vs не делать в эпике); до решения владельца ➡️-строки остаются открытыми
на уровне эпика. Закрытые и вынесенные из scope строки помечены
в таблицах выше (➡️ = вне scope SAM-63, эпик-решение — за владельцем).

| ID | Решение |
|---|---|
| G-L-04 | ✅ Закрыт в SAM-63 (строка обновлена выше) |
| G-S-01 | ✅ Закрыт в SAM-63 (строка обновлена выше) |
| G-S-03 | ✅ Был и остаётся закрыт |
| G-S-04 | ✅ Закрыт в SAM-63 (раунд ревью-3): «нет данных — пусто, а не 0» проведено в core (`Pos/Health/Mana` → `fn::Option`) и low (`UnitPos/UnitHealth/NpcMana/NpcMaxMana` → `fn::Option`, [low.hpp](sdk/include/dota/low.hpp:273); `SnapshotNow` различает «среза нет» по `has_tick`); `SpawnPhase` проведён в сигнатуры колбэков — двухаргументные `OnEntityCreate(CEntity, SpawnPhase)`/`OnNpcSpawned(CNPC, SpawnPhase)` завайривает AutoWire (`menu_and_callbacks.hpp`; доки — `script.hpp`, тип — `phase.hpp`), формы пинит Suite 40(f); строка таблицы выше — ✅ |
| G-E-01 | 🟡 Частично закрыт: сендеры/планировщики/буферы есть (`Just/Then/LetValue/LetError/UponError/Timeout/Retry/Split/WhenAll/WhenAny/StartsOn/On/ContinuesOn/SyncWait` [exec.hpp](sdk/include/fn/exec.hpp:1770); `EventBuffer` + `Overflow::CoalesceByKey` [exec.hpp](sdk/include/fn/exec.hpp:5189); `LaneScheduler/SnapshotScheduler` [exec.hpp](sdk/include/fn/exec.hpp:121), `PhaseScheduler` [phase.hpp](sdk/include/dota/phase.hpp:167)); эталоны (в)/(г) их потребляют. Остаток (типизированная ошибка `E`/`set_error(E)`) — вне scope SAM-63 [8/8]; трекер эпика — набор [5/8] (§11), эпик-решение по остатку — за владельцем |
| G-P-01 | 🟡 Частично закрыт: `SnapshotView` [snapshot.hpp](sdk/include/dota/snapshot.hpp:51), `UnitStream::par()` → `ParQuery` + `collect_sender()` [par_query.hpp](sdk/include/dota/par_query.hpp:715), backpressure-буферы (см. G-E-01) — эталон (г) на них. Остаток (`speculate`/lane-интеграция) — вне scope SAM-63 [8/8]; трекер эпика — набор [6/8] (§11), эпик-решение по остатку — за владельцем |
| G-T-03 | 🟡 Частично закрыт: типизированные payload-view + посты `fire::<Event>::Fire` есть; подписки — push-колбэки + курсорные `events::Listen/ListenAs` ([events.hpp](sdk/include/dota/events.hpp:279)). Остаток (цепочка `events.on<T>().buffer().subscribe`) — вне scope SAM-63 [8/8]; трекер эпика — набор [3/8] (§11), эпик-решение по остатку — за владельцем |
| G-C-01 | ➡️ Вне scope SAM-63 [8/8]; трекер эпика — набор [5/8] (§11), критерии приёмки — в строке таблицы выше; эпик-диспозиция (делать там vs не делать) — решением владельца |
| G-S-02 | ✅ Закрыт в SAM-63: мажорное переименование `X()/GetX()` проведено (строка таблицы выше; дубли удалены, вызовы мигрированы, гейт G13 держит) |
| G-L-01, G-L-02, G-L-03, G-L-05, G-T-02 | ➡️ Вне scope SAM-63 [8/8]; трекер эпика — набор [3/8] (§11, фаза 1), критерии приёмки — в строках таблицы выше; эпик-диспозиция (делать там vs не делать) — решением владельца |
| G-T-01 | ➡️ Вне scope SAM-63 [8/8]; трекер эпика — набор [2/8] (§11, фаза 0), критерии приёмки — в строке таблицы выше; эпик-диспозиция (делать там vs не делать) — решением владельца |
| G-T-04 | 🟡 Частично закрыт в SAM-63: `OrderTag`/`OrderBuilder`/`OrderReceipt` + `SubmitWithTag → Result<OrderReceipt, OrderError>` есть (`orders.hpp:37,78,137`); остаток (`ExpectedState`/`OrderStage`, удаление boolean-trap перегрузок, типизация `Events_PostGame`) — вне scope SAM-63 [8/8] (эпик-решение по остатку — за владельцем): boolean-trap перегрузки оставлены ради совместимости (тот же принцип, что ReadField-совместимость, раунд ревью-2), сырой `Order_Submit` — легитимный слой L0 (low первоклассный по поправке); критерии приёмки остатка — в строке таблицы выше (§2, G-T-04) |
| G-J-01 | ✅ Закрыт в SAM-63 (строка таблицы выше: 5 + 8 verb'ов в реестре, SDK-обвязки `jobs::pool_info`/`fn::par::Scope`/`SnapshotView`) |
| G-F-01, G-F-02 | ➡️ Вне scope SAM-63 [8/8]; трекер эпика — набор [5/8] (§11, рантайм `fn::`), критерии приёмки — в строках таблицы выше; эпик-диспозиция (делать там vs не делать) — решением владельца |
| G-M-01, G-M-02, G-M-03 | G-M-01/М-02 ➡️ вне scope SAM-63 [8/8]; трекер эпика — набор [6/8] (§11), критерии приёмки — в строках таблицы выше; эпик-диспозиция — решением владельца. G-M-03 — 🟡 частично закрыт в SAM-63 (GridNav-часть есть), остаток (публичный `SpatialGrid`, batch-примитивы) — вне scope SAM-63 [8/8]; трекер эпика — набор [6/8] (§11), эпик-решение по остатку — за владельцем |
| G-SIM-01 | ➡️ Вне scope SAM-63 [8/8]; трекер эпика — набор [7/8] (§11; симуляция после [6/8]), критерии приёмки — в строке таблицы выше; эпик-диспозиция (делать там vs не делать) — решением владельца |
| Эталон Lion: «асинхронности нет» | Комбо шагает синхронно по тикам (Sequencer — дизайн тикового комбо); параллелизм набора — реален везде: (а) par-отбор кандидатов, (б) par-скоринг крипов, (г) par-отбор + par-скоринг строк снапшота; выдача везде синхронна с игрового потока по закону affinity (раунд ревью-1: серийный скоринг и Just\|Then-театр убраны) |
| `_low`-эталоны: синхронность | Намеренно синхронны (шапки помечены): малый серийный перебор/линейный проход дешевле распараллеливания; параллелизм набора покрывают core-эталоны (б)/(г). `par_for` реально использует `sam63_threat_par_low.cpp`; `sam63_map_aware_low.cpp` сканирует срез последовательно |

## 14. Итоговая сводка (эпик SAM-55)

После раунда 1 закрыты: G-L-04, G-S-01, G-S-02, G-S-03; после раунда ревью-3 закрыт G-S-04; вне scope SAM-63 [8/8] с трекерами эпика (эпик-решение — за владельцем): G-C-01 → [5/8], G-M-01/М-02 → [6/8], G-SIM-01 → [7/8]; частично закрыты в SAM-63 (остатки — вне scope SAM-63, эпик-решение — за владельцем): G-E-01, G-P-01, G-T-03, G-T-04.
Раунд ревью-1/2: каждая строка §1–§9 для scope SAM-63 [8/8] либо закрыта/частично закрыта в SAM-63, либо вне scope SAM-63 (➡️) с именованным набором-трекером и критериями приёмки — §13 выше. По строкам для SAM-63: закрыты G-L-04, G-S-01, G-S-02, G-S-03, G-S-04, G-J-01; частично закрыты G-E-01, G-P-01, G-T-03, G-T-04 (остатки — вне scope SAM-63, эпик-решение — за владельцем); G-M-03 — 🟡 частично (остаток — вне scope SAM-63, эпик-решение — за владельцем); вне scope SAM-63 (эпик-решение — за владельцем) — G-L-01, G-L-02, G-L-03, G-L-05, G-T-01, G-T-02, G-F-01, G-F-02, G-C-01, G-M-01, G-M-02, G-SIM-01. Для приёмки SAM-63 [8/8] каждая строка §1–§9 имеет диспозицию в этом PR (§13 выше); эпик-закрытий и эпик-статусов «не делаем» по чужим темам этот PR не заявляет (они требуют зафиксированного решения владельца), маршрутизация ➡️-строк по эпику — наборы-трекеры §11. Блокеры владельца по строкам SAM-63: §4.1 (сырьё в `detail::raw`, доменные колбэки) — закрыты в SAM-63 (раунд ревью-1: void*-конструктор и DirectRawPtr удалены, ReadBlob → Option; раунд ревью-2: сырые `ReadSchemaField(Hash32)` удалены из `CEntity`/`CModifier`/`CAbilityBase`, строковые `operator[]/Prop/Field` и строковая версия макроса `DOTA_NPC_SCHEMA_READ` удалены, `SchemaFieldRef`/`FieldProxy` удалены из `schema_proxy.hpp`; все вызовы — `world_objects`, `player_economy`, `prediction`, `vscript_entities`, методы `CNPC`, кодоген `buffs.rs`+`buffs.gen.hpp`, тесты P0-2a — мигрированы на типизированный `ReadField(FieldId)` / `low::GetField`; единственный untyped-путь — именованная `schema::blob`-константа в `CurrentOrder` прямым `detail::`-вызовом; отсутствие сырого чтения держит гейт G15 в `tools/refgate` + фича `negatives/g15-raw.bad.hpp`).
Служебный мусор: `TASK-SURVEY-1..6.md`, `TASK-REVIEW-4-1.md`, `TASK-REVIEW-4-2.md`, `TASK-REVIEW-FIX-4.md` физически лежат в корне дерева и потому попадают в diff против dev изменёнными, а не удалёнными. Убрать их из корня dev командой `git rm TASK-SURVEY-*.md TASK-REVIEW-*.md` (из корня репозитория, перед пушем) обязан владелец/автор с рабочим shell — в этой сессии shell недоступен (отказ инфраструктуры bubblewrap; escalated-запуск отклонён политикой — approval prompts off), см. блокер владельца п.6 от 2026-12-07.

