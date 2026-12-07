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

Легенда: ✅ ЕСТЬ · 🟡 ЧАСТИЧНО · ❌ НЕТ. Каждое утверждение — с доказательством
`файл:строка`. Поиск «0 совпадений» означает ripgrep по указанному дереву.

## 1. Слои и GameIR (гл. 2)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-L-01 | GameIR как единый вход генераторов (§2.1) | ❌ НЕТ | Поиск `GameIR\|game_ir` по `sdk/include` + `tools/codegen-rs/src` — 0 совпадений. Генераторы читают дампы напрямую: `tools/codegen-rs/src/main.rs`, `specials.rs`, `convars.rs`, `concommands.rs` | Нет версионируемого IR-артефакта schema+KV+events+protobuf+patterns; IR-diff патча игры невозможен |
| G-L-02 | L0 частично генерируется (verb'ы чтения полей/событий из IR, §2.2) | 🟡 ЧАСТИЧНО | `bridge_def.hpp` — единый X-macro реестр (как требует дизайн); schema-verb'ы ручные: `Schema_ReadField`, `Schema_WriteClientField`, `Schema_GetContainerSize` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:26)) | Ни один verb не генерируется из данных; добавление поля = ручная правка реестра |
| G-L-03 | L1: enum'ы/ID генерируются, «ни одной ручной строки» (§2.2) | 🟡 ЧАСТИЧНО | `generated/domain_ids.gen.hpp` (`LionFingerOfDeath`, `Modifier_LionFingerOfDeath`), `generated/game_database.gen.hpp` (KV-разбор Lion: `abilities` + `BuffId` + linked-флаги) | Ручные дубли поверх IR: `Special_Damage` как deprecated-дубль `DamageValue` ([lion.gen.hpp](sdk/include/dota/generated/abilities/lion.gen.hpp:21)); строковые входы verb'ов живы (`NPC_GetAbility(npc, name)`, `NPC_GetItem(npc, name)` [bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:102)) |
| G-L-04 | Три публичных слоя разделены (§2.2 + поправка) | ✅ ЕСТЬ (SAM-63) | Сырое вынесено из доменных классов: `dota::detail::raw` ([raw.hpp](sdk/include/dota/detail/raw.hpp:1): `Get/Set/ReadBlob/UtlVector/ResolveRaw/VCall/CallVFunc`), host-only резолв — [entities.hpp](sdk/include/dota/entities.hpp:83) (`detail::DirectRawPtr`, не метод доменного типа); публичных `Raw()/VCall()/CallVFunc()/Get(Hash32)/ReadBlob()/WriteClientField()` у `CObject` больше нет. Слои именованы: low ([low.hpp](sdk/include/dota/low.hpp:1)), core (тонкие типы), high (opt-in сахар). Low-only эталоны: `plugins/sam63_lion_combo_low.cpp`, `sam63_farm_assist_low.cpp`, `sam63_map_aware_low.cpp`, `sam63_threat_par_low.cpp` | Закрыт набором [8/8] (SAM-63, раунд 1) |
| G-L-05 | Гейты кодогена: parity / no-handwritten / verb-coverage / IR-diff (§2.4) | 🟡 ЧАСТИЧНО | `justfile`/`REPO-MAP.md`: `codegen-rs-parity/check`, `wrapper-coverage-check`, `vscript-coverage-check`, `fn-budget-check` существуют как рецепты | Нет no-handwritten-entities линтера (ручные `Special_Damage`-дубли и строковые входы компилируются молча), нет verb-coverage гейта (публичный метод без verb-покрытия собирается), нет IR-diff (нет IR — см. G-L-01) |

## 2. Типизация (гл. 3)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-T-01 | Strong units, `Seconds`/`Radians` — непрозрачные (§3.1) | 🟡 ЧАСТИЧНО | `using Seconds = float; using Radians = float;` ([types.hpp](sdk/include/dota/types.hpp:52)) — дословно то состояние, которое дизайн велит исправить. При этом `Distance`/`Duration`/`Damage` — структуры (доказательство: `Distance{radius_.Get()}`, `.units` в [starter_script.cpp](plugins/starter_script.cpp:58); `Duration{...}` в [core_entities.hpp](sdk/include/dota/core_entities.hpp:180)) | `Distance + Seconds` компилируется; `Degrees→Radians` дороги нет; правило «verb'ы принимают только свой тип пространства» не выражено |
| G-T-02 | Спешлы — генерируемые типизированные аксессоры (§3.2) | 🟡 ЧАСТИЧНО | `SplashRadiusScepter(int lvl)` → `ReadSpecial<Distance>(SpecialKey::…, lvl)` ([lion.gen.hpp](sdk/include/dota/generated/abilities/lion.gen.hpp:19)); `me.GetAbility<abilities::LionFingerOfDeath>()`, `heroes/lion.gen.hpp:15` | Форма — `ReadSpecial<T>(SpecialKey)` с ключом-enum'ом, а не `Specials().Radius(level)`; семантические теги (`radius→Distance`) применены, но рядом — **заглушки с правдоподобными нулями** (нарушение П10): `HealAmount → 0.0f`, `StunDuration → Duration{0.0f}`, `TargetCount → 0` ([lion.gen.hpp](sdk/include/dota/generated/abilities/lion.gen.hpp:36)); строковый `GetLevelSpecialValueFor` жив в `Data_EvalAbilitySpecial(ab, key_hash, …)` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:55)) |
| G-T-03 | События/net-сообщения — структуры + подписка по типу (§3.3) | 🟡 ЧАСТИЧНО | Типизированные payload-view: `GameEventView`, `PayloadView::From(view.Raw())`, `fire::<Event>::Fire({…})` ([script.hpp](sdk/include/dota/script.hpp:56), [events.hpp](sdk/include/dota/events.hpp:174)); 276 событий в `game_event_payloads.gen.hpp` | Подписка — не по типу, а методами `OnGameEvent(const GameEventAbi&)` ([script.hpp](sdk/include/dota/script.hpp:55)) и топиками-строками `OnGameEvent = Hash64Str("OnGameEvent")` ([menu_and_callbacks.hpp](sdk/include/dota/menu_and_callbacks.hpp:279)); `events.on<T>().buffer().subscribe` отсутствует (поиск `events.on<` — 0). Исходящие `Events_PostGame(name, entity, n, f)` нетипизированы (int+float) ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:697)) |
| G-T-04 | Ордера: `OrderTag`, `OrderBuilder`, стадии, без boolean-trap (§3.4) | 🟡 ЧАСТИЧНО | Транспорт с тегом есть на уровне ABI: `Orders_SubmitTagged(TaggedOrderAbi)` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:558)); `PrepareOrderEvent`/`InterceptContext<OrderPayload>`, `OnPrepareUnitOrders` ([script.hpp](sdk/include/dota/script.hpp:37)) | Нет `OrderTag`/`OrderBuilder`/`OrderReceipt`/`ExpectedState`/`OrderStage` (поиск по `sdk/include` + `tools/codegen-rs/src` — 0). Boolean-trap жив: `CastTarget(target, queue, push, execute_fast)` — три перегрузки ([entities.hpp](sdk/include/dota/entities.hpp:1216)); `SubmitUnitOrder(…, queue, false, …)` ([entities.hpp](sdk/include/dota/entities.hpp:2258)). `Order_Submit(OrderEvent&, priority, ttl)` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:158)) — не билдер |

## 3. Поверхность и `detail::` (гл. 4, через поправку)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-S-01 | Сырое отделено от доменного (§4.1) | ✅ ЕСТЬ (SAM-63) | Сырых методов у доменных типов нет (см. G-L-04). Колбэки принимают домен: `EntityHurtEvent/EntityKilledEvent`, `UnitAnimationState`, `TrackedParticle`, `SoundEvent`, `KeyEvent`, `events::GameEventView` ([script.hpp](sdk/include/dota/script.hpp:21)); `*Abi` — только wire-формат, декодируется на границе AutoWire ([menu_and_callbacks.hpp](sdk/include/dota/menu_and_callbacks.hpp:861)); allowlist G11 очищен от grandfather-записей ([allowlist.txt](tools/refgate/allowlist.txt:67)) | Закрыт набором [8/8] (SAM-63, раунд 1) |
| G-S-02 | Одно каноническое имя (§4.2) | 🟡 ЧАСТИЧНО | Дубли зафиксированы кодом: `Special_Damage` vs `DamageValue` ([lion.gen.hpp](sdk/include/dota/generated/abilities/lion.gen.hpp:21)), `GetX()`-стиль (`GetTeamNum`, `GetAbsOrigin`, `GetMana`) рядом с существительными (`IsAlive`, `DistanceTo`) | Нет линтера `X()/GetX()`; мажорного переименования не было |
| G-S-03 | `umbrella_parity.hpp` → чек-лист в `tools/check/` (§4.3) | ✅ ЕСТЬ | Шим — только инклюды домов ([umbrella_parity.hpp](sdk/include/dota/umbrella_parity.hpp:1)); чек-лист — [tools/check/parity_coverage.md](tools/check/parity_coverage.md) с колонкой «Проверено» (гейт G12 + `just test`); запрет инклюдов — гейт G12 в `tools/refgate/refgate.py` (allowlist пуст) | Закрыто набором [8/8]: роспуск + машиночитаемый гейт; живая проверка не требуется |
| G-S-04 | Жизненный цикл без сносок: фаза Spawning vs полный доступ (§4.4) | ❌ НЕТ | События создания: `OnEntityCreate(CEntity)`, `OnNpcSpawned(CNPC)` ([script.hpp](sdk/include/dota/script.hpp:22)); фаз/типов `Spawning` нет, аксессоры полей возвращают fallback-нули, а не `Option` (см. `ReadSchemaField<T>(…, 0.0f)`-стиль в [world_objects.hpp](sdk/include/dota/world_objects.hpp:396)) | Автор не может отличить «поля ещё нет» от «поле равно нулю» |

## 4. Рантайм `fn::` (гл. 5)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-F-01 | Монолит `core_stl.hpp` разобран на тиры T0/T1/T2 с бюджетами (§5.3) | ❌ НЕТ | `sdk/include/fn/core_stl.hpp` существует и тянется отовсюду: `umbrella_parity.hpp:10`, `combat.hpp:5`, `omni.hpp:64` (`nx/core_stl.hpp`), `entities.hpp:13`, `async.hpp:4`, `human.hpp:42`, `arena_soa.hpp:5`, `detail/runtime_bind.hpp:5`, `generated/game_event_payloads.gen.hpp:15`. Гранулярные заголовки рядом есть (`fn/span.hpp`, `option.hpp`, `result.hpp`, `defer.hpp`, `hash.hpp`, `bits.hpp`, `stop_token.hpp`, `flat_map.hpp`, `ring_buffer.hpp`, `rand.hpp`, `algo.hpp`, `exec.hpp`, `parallel.hpp`, `task.hpp`, `fn.hpp`, `str.hpp`, `strbuf.hpp`, `crt.hpp`, `mem.hpp`, `scratch.hpp`, `variant.hpp`, `enum_flags.hpp`, `sleeper.hpp`, `scratch_kv.hpp`) | Разбиения на тиры и бюджетов 25/70/120 КБ нет; агрегатор тянет транзитивно весь состав (реэкспортная модель вместо «один заголовок — одно понятие») |
| G-F-02 | Критерий включения §5.2 применён (JsonWriter/str-split в host) | 🟡 ЧАСТИЧНО | `fn/str.hpp`, `strbuf.hpp`, `variant.hpp` лежат в плагинном рантайме; аудит состава под критерий не проводился в этой задаче | Требуется поштучный разбор (каждый заголовок — под 4 пункта критерия); здесь только зафиксировано |

## 5. Асинхронность и параллелизм (гл. 6)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-J-01 | Пул + Jobs ABI v2: 5 verb'ов + 8 новых (§6.1) | 🟡 ЧАСТИЧНО | Есть 5: `Jobs_ParallelFor` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:185)), `Jobs_EnqueueAsync`, `Jobs_EnqueueMainTick`, `Jobs_CancelByOwner`, `Jobs_IsMainThread` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:495)). Поиск `Jobs_Spawn\|Jobs_Join2\|Jobs_PoolInfo\|SnapshotAcquire\|LaneSubmit\|Jobs_YieldNow\|TickRemaining` по `bridge_def.hpp`+`exec.hpp`+`parallel.hpp`+`task.hpp` — 0 совпадений | Нет `PoolInfo/Spawn/Join2/ScopeEnter/ScopeExit/YieldNow/NowNs/TickRemainingNs/SnapshotAcquire/SnapshotRelease/LaneSubmit`; `ParallelFor` — единственный параллельный примитив; Chase-Lev/парковка/owner-scope — host-only, из SDK не видно и не проверено в этой задаче |
| G-E-01 | Senders: 3 канала, `let_*`/`upon_*`, `starts_on`/`on`, `split`, variadic `when_all`, `timeout`-адаптер, `retry`, сквозной StopToken, schedulers-типы с affinity (§6.2) | 🟡 ЧАСТИЧНО | Есть: `ThenSender/ThenClosure` (*then*-конвейер), бинарный `WhenAll` (`WhenAllState<R1,R2>`), `ContinuesOn` (3 исхода `Value/Error/Stopped` — [exec.hpp](sdk/include/fn/exec.hpp:324)), `SyncWait` + `SyncWaitTimeout` ([exec.hpp](sdk/include/fn/exec.hpp:1213)), `WorkerPool()`/`GameTick()` планировщики ([exec.hpp](sdk/include/fn/exec.hpp:26)). Ошибка — фиксированный `ExecError` ([exec.hpp](sdk/include/fn/exec.hpp:18)), а не типизированный `E` | Нет (поиск — 0): `let_value/let_error/let_stopped`, `upon_error/upon_stopped/stopped_as_*`, `starts_on/on`, `split`, variadic `when_all/when_any`, `timeout`-адаптер, `retry`, StopToken в env, `WrongThread`/affinity-типов, `PhaseScheduler/LaneScheduler/SnapshotScheduler` |
| G-C-01 | Три мира слиты в exec (§6.3) | ❌ НЕТ | Три мира сосуществуют: `fn::Scope/JoinHandle` + `TaskScope` + `ActionPlanner` ([task_scope.hpp](sdk/include/dota/task_scope.hpp:53), очередь действий 204), корутины `dota::Task` + `WaitTicks/WaitSeconds` + `co_await` ([async.hpp](sdk/include/dota/async.hpp:528)), отдельный `dota::rx` (`rx.hpp` в списке заголовков) | `Scope` не выражен через exec, `ActionPlanner` не удалён, корутины — отдельная машина, а не синтаксис над сендерами |
| G-P-01 | Фазы тика, снапшот, lanes, backpressure (М1–М5, §6.7) | 🟡 ЧАСТИЧНО | Есть: `GameTickScheduler` ([exec.hpp](sdk/include/fn/exec.hpp:44)), `TaskScope` (structured scope), `Humanizer_*` verb'ы (гейт ордеров — [bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:566)), `Orders_SubmitTagged` + `Orders_ClaimUnit` (арбитраж — [bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:560)) | Нет (поиск — 0): `TickPhase/PhaseScheduler`, `SnapshotView`/`World::Snapshot`, `Jobs_Snapshot*`, `speculate`, `Lane::*/on_lane`, `buffer()/Overflow::/coalesce_by`. Query без `.par()`: только последовательный `UnitStream` с капом `MaxCap = 64` ([query.hpp](sdk/include/dota/query.hpp:13)) — кап как лимит результата, а не размер батча |

## 6. Математика (гл. 7)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-M-01 | `dota::math`: geometry kit, `Option`-семантика (§7.1) | ❌ НЕТ | `namespace math` / `namespace sim` в `sdk/include` — 0 совпадений. `projectile_intercept/angle_lerp/Trajectory` — 0 (совпадают только имена KV-спешлов, напр. `DamageDistributionDuration` в [meepo.gen.hpp](sdk/include/dota/generated/abilities/meepo.gen.hpp:109)) | Нет `Segment2/Circle/AABB2/Polygon/Ray2`, `closest_point/distance/intersects/ray_circle/point_in_polygon`, `SkillshotShape`; предикт — один verb `NPC_PredictPos` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:98)) + трекеры, а не формулы платформы |
| G-M-02 | Кривые/траектории, матрицы, статистика (§7.2/7.3/7.5) | ❌ НЕТ | Файла `fn/math.hpp` нет; `time_to_face` — 0 совпадений | Нет `lerp/smoothstep/ease_*` в `fn::math`, нет `Trajectory/position_at`, `Mat4`, `Ema/WindowStats/DamageDistribution` |
| G-M-03 | Spatial grid + SoA-batch публичные (§7.4/7.6) | 🟡 ЧАСТИЧНО | Есть: `CountInRadius2D` ([simd_soa.hpp](sdk/include/dota/simd_soa.hpp:59)), `Spatial_BestCircle/Rect/VectorAoE` verb'ы ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:163)), `GridNav_*` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:172)) | Нет публичного `SpatialGrid` на снапшоте, нет `Columns()`/batch-примитивов; радиус-запросы — линейный обход (`UnitStream::InRadius` — `Where` по всем, [query.hpp](sdk/include/dota/query.hpp:66)) |

## 7. Симуляция (гл. 8)

| ID | Пункт дизайна | Статус | Доказательство | Разрыв |
|---|---|---|---|---|
| G-SIM-01 | `sim::World`: снапшот→fork→what-if, Sim-1/2/3, confidence, детерминизм, бюджет (§8.2–8.4) | ❌ НЕТ | `SimLevel/SimConfidence/sim::World/from_snapshot` — 0 совпадений. Есть предшественники: `Sim_Capture/InjectAction/Step/Evaluate` verb'ы ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:179)), `NPC_PredictPos`, трекеры `prediction.hpp` + `HealthPred_*` ([bridge_def.hpp](sdk/include/dota/detail/bridge_def.hpp:461)), эвристики `combat.hpp` (`HighestThreat`, `EffectiveHP`, `EstimatedAttackDamageTo`) и `play.hpp` (combo-план) | Нет fork'а мира, `issue/cast` на модели, `advance(horizon)`, `confidence()`, `SimBudget`, перепроверки `ExpectedState`/`StaleSnapshot`, `PredictionFeed`; `Sim_Evaluate` — непрозрачный verb, а не composable-модель на аренах |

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
[3/8]. **GameIR + генераторы L2/L3-механики + гейты** → G-L-01, G-L-02, G-L-03, G-T-02, G-T-03 (фаза 1).
[4/8]. **Пул и Jobs ABI v2** → G-J-01 (фаза 2).
[5/8]. **Единый exec + слияние трёх миров + бюджеты тика** → G-E-01, G-C-01 (фазы 3–4).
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

## 13. Построчные решения раунда SAM-63 (2026-12-07)

Каждый разрыв §1–§9 — закрыт здесь, привязан к набору [2/8]–[8/8] (§11)
или осознанно не делается. Закрытые в SAM-63 строки помечены в таблицах выше.

| ID | Решение |
|---|---|
| G-L-04 | ✅ Закрыт в SAM-63 (строка обновлена выше) |
| G-S-01 | ✅ Закрыт в SAM-63 (строка обновлена выше) |
| G-S-03 | ✅ Был и остаётся закрыт |
| G-S-04 | 🟡 Частично закрыт в SAM-63: «нет данных — пусто, а не 0» проведено в core (`Pos/Health/Mana` → `fn::Option`) и low (`UnitPos/UnitHealth/NpcMana/NpcMaxMana` → `fn::Option`, [low.hpp](sdk/include/dota/low.hpp:273); `SnapshotNow` различает «среза нет» по `has_tick`). Остаток — фазы Spawning/полный доступ (`onSpawned`) → набор [8/8] |
| G-E-01 | 🟡 Частично закрыт: сендеры/планировщики/буферы есть (`Just/Then/LetValue/LetError/UponError/Timeout/Retry/Split/WhenAll/WhenAny/StartsOn/On/ContinuesOn/SyncWait` [exec.hpp](sdk/include/fn/exec.hpp:1770); `EventBuffer` + `Overflow::CoalesceByKey` [exec.hpp](sdk/include/fn/exec.hpp:5189); `LaneScheduler/SnapshotScheduler` [exec.hpp](sdk/include/fn/exec.hpp:121), `PhaseScheduler` [phase.hpp](sdk/include/dota/phase.hpp:167)); эталоны (в)/(г) их потребляют. Остаток — типизированная ошибка `E`/`set_error(E)` → набор [5/8] |
| G-P-01 | 🟡 Частично закрыт: `SnapshotView` [snapshot.hpp](sdk/include/dota/snapshot.hpp:51), `UnitStream::par()` → `ParQuery` + `collect_sender()` [par_query.hpp](sdk/include/dota/par_query.hpp:715), backpressure-буферы (см. G-E-01) — эталон (г) на них. Остаток — `speculate`/lane-интеграция → набор [6/8] |
| G-T-03 | 🟡 Частично закрыт: типизированные payload-view + посты `fire::<Event>::Fire` есть; подписки — push-колбэки + курсорные `events::Listen/ListenAs` ([events.hpp](sdk/include/dota/events.hpp:279)). Остаток — цепочка `events.on<T>().buffer().subscribe` → набор [3/8] |
| G-C-01 | 🟡 Остаток — слияние `Scope/ActionPlanner`/корутин на exec → набор [5/8] |
| G-L-01, G-L-02, G-L-05, G-T-01, G-T-02, G-T-04, G-S-02 | По §11: наборы [2/8] (типы/гигиена), [3/8] (GameIR/генераторы/гейты), [8/8] (ордера end-to-end). Мажорного переименования `GetX()` в SAM-63 осознанно нет (G-S-02 — source-compat) |
| G-J-01 | Набор [4/8] (пул и Jobs ABI v2) |
| G-F-01, G-F-02 | Набор [5/8] вопросом (разбор `core_stl` по тирам) / поштучный аудит состава |
| G-M-01, G-M-02, G-M-03 | Набор [6/8] (математика; GridNav-часть уже есть) |
| G-SIM-01 | Набор [7/8] (симуляция) |
| Эталон Lion: «асинхронности нет» | Осознанно: комбо шагает синхронно по тикам (Sequencer); асинхронность набора — эталоны (в) сендер-конвейер и (г) `.par()`/сендер |
| `_low`-эталоны на `fn::par::par_for` / `SnapshotNow` | Осознанно: для low-слоя `fn::par` — канонический примитив ([par_query.hpp](sdk/include/dota/par_query.hpp:14)) |

## 14. Итоговая сводка (эпик SAM-55)

После раунда 1 закрыты: G-L-04, G-S-01, G-S-03; частично: G-S-04, G-E-01, G-P-01, G-T-03, G-C-01.
Открытые разрывы распределены по наборам [2/8]–[8/8] (§11, §13 выше) — ни один
не остался без решения «PR набора / осознанно не делаем». Блокеры владельца:
§4.1 (сырьё в `detail`, доменные колбэки), gap-построчность и эталоны (в)/(г) —
закрыты в SAM-63; `TASK-SURVEY-*.md` — вынести из diff (владелец, п.6).

