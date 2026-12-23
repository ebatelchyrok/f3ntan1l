# SAM-216: ручные остатки кодмода (волна 3, `f3n migrate` потом руками)

Сгенерировано `python3 tools/codemod_sam216.py --report`. Каждая строка: файл:строка,
исходная строка кода и подсказка миграции. Авто-переписываемое и удалённое уже в коде;
это — только не текстовые случаи из задачи (замены требуют GameCtx/контекст).

## plugins/easy_script.cpp:31: dx:: composites

`if (!dx::InGame() || !config_.enabled_.Get()) return;`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:32: dx:: composites

`CHero me = dx::MyHero();`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:33: dx:: composites

`if (!dx::Ready(me)) return;`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:36: dx:: composites

`if (dx::TryLastHit(me)) return;`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:40: dx:: composites

`if (dx::HpPct(me) > 0.45f) {`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:41: dx:: composites

`for (CHero enemy : dx::Enemies(me, radius)) {`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:42: dx:: composites

`if (dx::HpPct(enemy) < config_.harass_hp_pct_.Get()) continue;`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:43: dx:: composites

`if (dx::TryNuke(me, enemy)) return;`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:45: dx:: composites

`if (dx::TryCastOn(*hex, enemy)) return;`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:52: dx:: composites

`if (Players::Local().TotalGold().amount > 2000) dx::TryBuy(ItemId::Blink);`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:57: dx:: composites

`msg << "easy: hp=" << static_cast<int>(dx::HpPct(me) * 100.0f)`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:58: dx:: composites

`<< "% foes=" << static_cast<uint32_t>(dx::EnemiesNear(me, radius));`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:65: dx:: composites

`CHero me = dx::MyHero();`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/easy_script.cpp:66: dx:: composites

`if (!dx::Ready(me)) return;`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/industrial_showcase.cpp:131: Clocks::/FrameArena::

`auto scratch = FrameArena::AllocSpan<WorldPos>(ShowcaseConfig::kMaxScratchTargets);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## plugins/industrial_showcase.cpp:77: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder trigger{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/industrial_showcase.cpp:82: orders::OrderBuilder/SubmitAsync

`(void)co_await orders::SubmitAsync(trigger);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/industrial_showcase.cpp:82: orders::OrderBuilder/SubmitAsync

`(void)co_await orders::SubmitAsync(trigger);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/industrial_showcase.cpp:85: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder step{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/industrial_showcase.cpp:90: orders::OrderBuilder/SubmitAsync

`(void)co_await orders::SubmitAsync(step);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/industrial_showcase.cpp:90: orders::OrderBuilder/SubmitAsync

`(void)co_await orders::SubmitAsync(step);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/layered_reference.cpp:210: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/safe_auto_farmer.cpp:423: IsReady()

`if (nuke.raw_damage_override < FarmTuning::kMinNukeHpThreshold && !nuke.ability.IsReady()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam229_decide.cpp:101: IsReady()

`[](const CAbility &a) noexcept { return a.IsReady(); })) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam239_utility.cpp:201: IsReady()

`[](const CAbility &a) noexcept { return a.IsReady(); })) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam68_ward_tri.cpp:90: IsReady()

`if (!obs || !obs.IsReady()) return;`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam68_ward_tri.cpp:88: dx:: composites

`CItem obs = dx::Item(me, ItemId::WardObserver, true);`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/sam68_ward_tri.cpp:89: dx:: composites

`if (!obs) obs = dx::Item(me, ItemId::WardSentry, true);`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/sam75_sugar_reference.cpp:34: orders::OrderBuilder/SubmitAsync

`.SubmitAsync();`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/sam75_sugar_reference.cpp:115: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/sam75_sugar_reference.cpp:128: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder atk{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/sam76_sugar_reference.cpp:154: IsReady()

`if (dep_cast_ && threat && blink_ && blink_.IsReady()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam76_sugar_reference.cpp:160: IsReady()

`switch (confirm_.Poll([&] { return blink_ && !blink_.IsReady(); })) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam76_sugar_reference.cpp:188: IsReady()

`if (dep_cast_ && threat && blink_ && blink_.IsReady()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam76_sugar_reference.cpp:195: IsReady()

`if (blink_ && !blink_.IsReady()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam76_sugar_reference.cpp:153: dx:: composites

`blink_ = dx::Item(me, ItemId::Blink, true);`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/sam76_sugar_reference.cpp:186: dx:: composites

`blink_ = dx::Item(me, ItemId::Blink, true);`

Подсказка: composite sugar: expand to verbs/queries by hand

## plugins/sam98_industrial_typed.cpp:158: Clocks::/FrameArena::

`auto scratch = FrameArena::AllocSpan<WorldPos>(ShowcaseConfig::kMaxScratchTargets);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## plugins/sam98_industrial_typed.cpp:94: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder trigger{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/sam98_industrial_typed.cpp:102: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder step{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## plugins/sam98_starter_typed.cpp:82: IsReady()

`[](const CAbility &a) { return a.IsReady(); })) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/starter_script.cpp:86: IsReady()

`[](const CAbility &a) { return a.IsReady(); })) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/tinker_typed_controller.cpp:80: IsReady()

`if (auto rearm = me.Rearm(); !me.Laser().IsReady() && rearm.CanTrigger()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/doc_cookbook.cpp:99: IsReady()

`if (ab && ab.IsReady())`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:3108: World::Trees/Runes/Wards/objectives

`CHECK(World::Trees().Size() == 2u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3109: World::Trees/Runes/Wards/objectives

`CHECK(World::TempTrees().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3110: World::Trees/Runes/Wards/objectives

`CHECK(World::Runes().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3111: World::Trees/Runes/Wards/objectives

`CHECK(World::DroppedItems().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3112: World::Trees/Runes/Wards/objectives

`CHECK(World::Thinkers().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3113: World::Trees/Runes/Wards/objectives

`CHECK(World::Wards().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3114: World::Trees/Runes/Wards/objectives

`CHECK(World::LotusPools().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3115: World::Trees/Runes/Wards/objectives

`CHECK(World::WisdomShrines().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3116: World::Trees/Runes/Wards/objectives

`CHECK(World::Tormentors().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3117: World::Trees/Runes/Wards/objectives

`CHECK(World::Watchers().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3118: World::Trees/Runes/Wards/objectives

`CHECK(World::TwinGates().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:8056: World::Trees/Runes/Wards/objectives

`CHECK(ctx::World::Trees().Size() >= 1);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:16446: World::Trees/Runes/Wards/objectives

`dota::SnapshotView live = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:16468: World::Trees/Runes/Wards/objectives

`dota::SnapshotView s2 = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:18365: World::Trees/Runes/Wards/objectives

`const ObjectStream<CTree, 128> trees = World::Trees();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:18374: World::Trees/Runes/Wards/objectives

`const ObjectStream<CRune, 32> runes = World::Runes();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:18381: World::Trees/Runes/Wards/objectives

`const ObjectStream<CWard, 64> wards = World::Wards();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:24887: World::Trees/Runes/Wards/objectives

`dota::SnapshotView a = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:24939: World::Trees/Runes/Wards/objectives

`dota::SnapshotView a2 = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:24957: World::Trees/Runes/Wards/objectives

`dota::SnapshotView b = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:24987: World::Trees/Runes/Wards/objectives

`dota::SnapshotView c = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:25050: World::Trees/Runes/Wards/objectives

`dota::SnapshotView a = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:25112: World::Trees/Runes/Wards/objectives

`dota::SnapshotView b = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:25123: World::Trees/Runes/Wards/objectives

`dota::SnapshotView held = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:28674: World::Trees/Runes/Wards/objectives

`dota::SnapshotView view = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:28954: World::Trees/Runes/Wards/objectives

`dota::SnapshotView snap = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:37258: World::Trees/Runes/Wards/objectives

`CHECK(dota::q::Items().Count() == World::DroppedItems().Size());`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:37259: World::Trees/Runes/Wards/objectives

`CHECK(dota::q::Runes().Count() == World::Runes().Size());`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:37367: World::Trees/Runes/Wards/objectives

`dota::SnapshotView snap = World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:37395: World::Trees/Runes/Wards/objectives

`dota::SnapshotView snap = World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:37427: World::Trees/Runes/Wards/objectives

`dota::SnapshotView fresh = World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:37580: World::Trees/Runes/Wards/objectives

`dota::SnapshotView snap = World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:4834: World::Me<T>/SoA/EnemyHeroes

`const SoAEntityView soa = World::SoA();`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:5155: World::Me<T>/SoA/EnemyHeroes

`const SoAEntityView wv = World::SoA();`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:15204: World::Me<T>/SoA/EnemyHeroes

`auto lion = World::Me<heroes::Lion>();`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:15208: World::Me<T>/SoA/EnemyHeroes

`CHECK(!World::Me<heroes::Tinker>().HasValue());`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:15209: World::Me<T>/SoA/EnemyHeroes

`CHECK(!World::Me<heroes::Antimage>().HasValue());`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:15247: World::Me<T>/SoA/EnemyHeroes

`CHECK(fn::Match(*World::Me<heroes::Lion>(),`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:15250: World::Me<T>/SoA/EnemyHeroes

`CHECK(fn::Match(*World::Me<heroes::Lion>(),`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:37286: World::Me<T>/SoA/EnemyHeroes

`const SoAEntityView soa = World::SoA();`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:37508: World::Me<T>/SoA/EnemyHeroes

`const SoAEntityView soa = World::SoA();`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## tests/fentanyl_sdk_tests.cpp:4397: Clocks::/FrameArena::

`const size_t entry_mark = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4403: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() > entry_mark);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4406: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_mark);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4603: Clocks::/FrameArena::

`const size_t entry_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4612: Clocks::/FrameArena::

`const size_t mid_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4619: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() >= mid_used + 10 * sizeof(Vec3));`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4621: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == mid_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4623: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4661: Clocks::/FrameArena::

`const size_t before = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4668: Clocks::/FrameArena::

`(buf.size() == 16u) && (dota::FrameArena::UsedBytes() > before);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4674: Clocks::/FrameArena::

`if (alloc_ok && dota::FrameArena::UsedBytes() == before) {`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:8786: Clocks::/FrameArena::

`const size_t entry_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:8806: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:12912: Clocks::/FrameArena::

`void *fa = fn::mem::FrameArena::Alloc(64, 8);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25196: Clocks::/FrameArena::

`auto a = fn::FrameArena::Alloc<unsigned char>(1);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25198: Clocks::/FrameArena::

`auto b = fn::FrameArena::Alloc<Align16>(1);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25202: Clocks::/FrameArena::

`auto huge = fn::FrameArena::Alloc<unsigned char>(`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25205: Clocks::/FrameArena::

`auto zero = fn::FrameArena::Alloc<int>(0);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25311: Clocks::/FrameArena::

`auto fr = fn::FrameArena::Alloc<int>(16);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:6239: orders::OrderBuilder/SubmitAsync

`dota::Task<void> PendingSubmitUnloadTask(orders::OrderBuilder b,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6241: orders::OrderBuilder/SubmitAsync

`auto r = co_await orders::SubmitAsync(b);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6691: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6727: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6732: orders::OrderBuilder/SubmitAsync

`CHECK(slot.Start(orders::SubmitAsync(b)));`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6740: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder bad_b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6744: orders::OrderBuilder/SubmitAsync

`CHECK(slot.Start(orders::SubmitAsync(bad_b)));`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17562: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17579: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder mid{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17594: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_pos{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17601: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_dir{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17610: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder vec{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17619: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_target{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17626: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_ability{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17633: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder none{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17639: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder unknown{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17645: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_issuer{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17652: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder hold{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17662: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder ttl{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17680: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:18145: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19455: orders::OrderBuilder/SubmitAsync

`bool SameBuilder75(const orders::OrderBuilder &a,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19456: orders::OrderBuilder/SubmitAsync

`const orders::OrderBuilder &b) {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19744: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder manual{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19808: orders::OrderBuilder/SubmitAsync

`orders::draft::Move(me, moveto).Queue().SubmitAsync()));`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25410: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25417: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_pos{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25437: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:42177: orders::OrderBuilder/SubmitAsync

`dota::orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:44028: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:4766: IsReady()

`CHECK(tick_slot.IsPending() && !tick_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4768: IsReady()

`CHECK(tick_slot.IsReady() && !tick_slot.IsPending());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4783: IsReady()

`CHECK(worker_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4801: IsReady()

`CHECK(!cancel_slot.IsPending() && !cancel_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5752: IsReady()

`CHECK(probe.enqueues == 1 && probe.last_fn && !slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5755: IsReady()

`CHECK(probe.enqueues == 2 && !slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5759: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5791: IsReady()

`CHECK(slots[i].IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:9222: IsReady()

`[](const CAbility &a) noexcept { return a && a.IsReady(); });`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:17164: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:17211: IsReady()

`CHECK(slot3.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21490: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21615: IsReady()

`while (!slot.IsReady() && spin < 100000000ULL) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21737: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21779: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 500u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21786: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 600u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21798: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 700u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21845: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slots[k].IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21852: IsReady()

`CHECK(late.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21905: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:32756: IsReady()

`CHECK(ab.Ready() == ab.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:33821: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:45682: IsReady()

`[](const CAbility &a) noexcept { return a.IsReady(); });`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:2836: dx:: composites

`CHECK(dx::EnemiesIf(*lina, 2000_u, [](const CHero &h) noexcept {`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:2840: dx:: composites

`CHECK(dx::EnemiesIf(*lina, 2000_u, [](const CHero &h) noexcept {`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:2844: dx:: composites

`CHECK(dx::AlliesIf(*lina, 2000_u, [](const CHero &h) noexcept {`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8567: dx:: composites

`const Vec3 spot = dx::WardSpotToPlace(Vector{0.0f, 0.0f, 0.0f});`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8572: dx:: composites

`CHECK(!dx::HasWard(lina));`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8573: dx:: composites

`CHECK(!dx::TryWard(lina, Vector{100.0f, 0.0f, 0.0f}));`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8574: dx:: composites

`CHECK(dx::SecondsToRune() >= -1.0f);`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8575: dx:: composites

`CHECK(!dx::IsRussian());`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8576: dx:: composites

`CHECK(dx::Tr("x", "y") == "y");`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/snapshot_bench.cpp:464: World::Trees/Runes/Wards/objectives

`dota::SnapshotView snap_a = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/snapshot_bench.cpp:504: World::Trees/Runes/Wards/objectives

`dota::SnapshotView s = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/snapshot_bench.cpp:547: World::Trees/Runes/Wards/objectives

`dota::SnapshotView snap_b = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/snapshot_bench.cpp:727: World::Trees/Runes/Wards/objectives

`dota::SnapshotView snap_c = dota::World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## sdk/include/dota/context.hpp:67: World::Me<T>/SoA/EnemyHeroes

`if (auto o = ::dota::World::Me<HeroT>())`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## sdk/include/dota/context.hpp:282: World::Me<T>/SoA/EnemyHeroes

`if (auto o = World::Me<HeroT>())`

Подсказка: GetLocal().As<T>() / verb-fetched view / Entities::Heroes().EnemiesOf(local)

## sdk/include/dota/core_entities.hpp:138: IsReady()

`bool IsReady() const noexcept {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/entities.hpp:1088: IsReady()

`bool IsReady() const noexcept {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/entities.hpp:2511: IsReady()

`if (it.IsReady())`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/entities.hpp:2870: IsReady()

`return sphere && sphere.InActiveSlot() && sphere.IsReady();`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/entities.hpp:3328: IsReady()

`if (!it || !it.InActiveSlot() || !it.IsReady())`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/item_base.hpp:77: IsReady()

`bool Ready() const noexcept { return CItem(this->h_).IsReady(); }`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/orders.hpp:98: orders::OrderBuilder/SubmitAsync

`struct OrderBuilder {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:279: orders::OrderBuilder/SubmitAsync

`SubmitWithTag(const OrderBuilder &b, OrderTag tag,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:319: orders::OrderBuilder/SubmitAsync

`Submit(const OrderBuilder &b, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:341: orders::OrderBuilder/SubmitAsync

`OrderBuilder proposal{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:351: orders::OrderBuilder/SubmitAsync

`inline OrderStageEvent ReviewOrder(const OrderBuilder &proposal,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:539: orders::OrderBuilder/SubmitAsync

`SubmitGated(const OrderBuilder &proposal, const OrderGatePolicy &policy,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:565: orders::OrderBuilder/SubmitAsync

`OrderBuilder builder{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:570: orders::OrderBuilder/SubmitAsync

`constexpr SubmitSender(const OrderBuilder &b,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:575: orders::OrderBuilder/SubmitAsync

`OrderBuilder builder{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:614: orders::OrderBuilder/SubmitAsync

`SubmitAsync(const OrderBuilder &b,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:614: orders::OrderBuilder/SubmitAsync

`SubmitAsync(const OrderBuilder &b,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:667: orders::OrderBuilder/SubmitAsync

`OrderBuilder builder{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:722: orders::OrderBuilder/SubmitAsync

`const OrderBuilder &Builder() const noexcept { return builder; }`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:734: orders::OrderBuilder/SubmitAsync

`SubmitSender SubmitAsync() const noexcept {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:744: orders::OrderBuilder/SubmitAsync

`return ::dota::orders::SubmitAsync(builder, ttl_ms);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/reliability.hpp:87: Watchdog::SetBudgetUs

`inline void SetBudgetUs(uint32_t max_microseconds) noexcept {`

Подсказка: deleted: no time budgets (Q-30), drop the call

## sdk/include/dota/reliability.hpp:88: Watchdog::SetBudgetUs

`if (detail::g_Api && detail::g_Api->Watchdog_SetBudgetUs) {`

Подсказка: deleted: no time budgets (Q-30), drop the call

## sdk/include/dota/reliability.hpp:89: Watchdog::SetBudgetUs

`detail::g_Api->Watchdog_SetBudgetUs(max_microseconds);`

Подсказка: deleted: no time budgets (Q-30), drop the call

## sdk/include/dota/save_select.hpp:68: IsReady()

`if (!it || !it.IsReady() || !it.InActiveSlot()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/save_select.hpp:110: IsReady()

`if (!it || !it.IsReady() || !it.InActiveSlot()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/snapshot.hpp:94: World::Trees/Runes/Wards/objectives

`friend SnapshotView World::Snapshot() noexcept;`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## sdk/include/dota/snapshot.hpp:130: World::Trees/Runes/Wards/objectives

`return World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## sdk/include/dota/snapshot.hpp:135: World::Trees/Runes/Wards/objectives

`return World::Snapshot();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## sdk/include/dota/tactical_intelligence.hpp:815: IsReady()

`if (!it || !it.InActiveSlot() || !it.IsReady() ||`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/tactical_intelligence.hpp:906: IsReady()

`if (!me || !me.IsAlive() || !push_item || !push_item.IsReady()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/tactical_intelligence.hpp:922: IsReady()

`if (!me || !me.IsAlive() || !me.CanUseItems() || !push_item || !push_item.IsReady()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/threat.hpp:110: IsReady()

`if (it && it.IsReady()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/ticket.hpp:112: orders::OrderBuilder/SubmitAsync

`fn::Result<orders::OrderBuilder, orders::OrderError> ToBuilder() const noexcept {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:115: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadOrder);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:117: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadIssuer);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:120: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadOrder);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:122: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadTarget);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:124: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadAbility);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:126: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadPosition);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:128: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadDirection);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:136: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:142: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:145: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:157: orders::OrderBuilder/SubmitAsync

`return fn::Result<orders::OrderBuilder, OrderError>::MakeOk(b);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/fn/exec_core.hpp:1338: IsReady()

`if (slot.IsReady())`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/fn/exec_core.hpp:1456: IsReady()

`bool IsReady() const noexcept {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/fn/exec_core.hpp:1462: IsReady()

`if (!IsReady()) return {};`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/fn/task.hpp:54: IsReady()

`bool IsReady() const noexcept { return started_ && slot_.IsReady(); }`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/fn/task.hpp:54: IsReady()

`bool IsReady() const noexcept { return started_ && slot_.IsReady(); }`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/fn/task.hpp:135: IsReady()

`return static_cast<Block *>(p)->slot.IsReady();`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## docs/cookbook.md:79: IsReady()

`if (ab && ab.IsReady())`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## docs/cookbook.md:89: IsReady()

`CNPC target = pick->target;`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## docs/cookbook.md:365: dx:: composites

`auto low = dx::EnemiesIf(me, 1200_u, [](const CHero &h) noexcept {`

Подсказка: composite sugar: expand to verbs/queries by hand

## docs/plugin-authoring.md:321: orders::OrderBuilder/SubmitAsync

``CItem::Name()/Description()/IconId()`, `CHero::Name()/Description()`, `CAbility::Name()/Description()` возвращают `fn::Option<std::string_view>`/`fn::Option<Hash32>` с fallback на internal-имя.`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()
