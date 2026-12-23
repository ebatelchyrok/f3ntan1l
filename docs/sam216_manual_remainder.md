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

## plugins/safe_auto_farmer.cpp:372: World::detail_q direct fetch

`auto safe_rune = ::dota::World::detail_q::FetchAbiObjects<CRune, RuneInfoAbi, 32>(`

Подсказка: same as the World:: list entry it fetches: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## plugins/safe_auto_farmer.cpp:423: IsReady()

`if (nuke.raw_damage_override < FarmTuning::kMinNukeHpThreshold && !nuke.ability.IsReady()) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam229_decide.cpp:101: IsReady()

`[](const CAbility &a) noexcept { return a.IsReady(); })) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam239_utility.cpp:201: IsReady()

`[](const CAbility &a) noexcept { return a.IsReady(); })) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## plugins/sam68_ward_tri.cpp:59: World::detail_q direct fetch

`for (const CWard &w : ::dota::World::detail_q::FetchAbiObjects<CWard, WardInfoAbi, 64>(`

Подсказка: same as the World:: list entry it fetches: rebuild on dota::q + Live<>/Snap<> with a GameCtx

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

## tests/fentanyl_sdk_tests.cpp:3109: World::Trees/Runes/Wards/objectives

`CHECK(World::Trees().Size() == 2u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3110: World::Trees/Runes/Wards/objectives

`CHECK(World::TempTrees().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3111: World::Trees/Runes/Wards/objectives

`CHECK(World::Runes().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3112: World::Trees/Runes/Wards/objectives

`CHECK(World::DroppedItems().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3113: World::Trees/Runes/Wards/objectives

`CHECK(World::Thinkers().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3114: World::Trees/Runes/Wards/objectives

`CHECK(World::Wards().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3115: World::Trees/Runes/Wards/objectives

`CHECK(World::LotusPools().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3116: World::Trees/Runes/Wards/objectives

`CHECK(World::WisdomShrines().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3117: World::Trees/Runes/Wards/objectives

`CHECK(World::Tormentors().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3118: World::Trees/Runes/Wards/objectives

`CHECK(World::Watchers().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:3119: World::Trees/Runes/Wards/objectives

`CHECK(World::TwinGates().Size() == 1u);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:8057: World::Trees/Runes/Wards/objectives

`CHECK(ctx::World::Trees().Size() >= 1);`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:18367: World::Trees/Runes/Wards/objectives

`const ObjectStream<CTree, 128> trees = World::Trees();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:18376: World::Trees/Runes/Wards/objectives

`const ObjectStream<CRune, 32> runes = World::Runes();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:18383: World::Trees/Runes/Wards/objectives

`const ObjectStream<CWard, 64> wards = World::Wards();`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:37580: World::Trees/Runes/Wards/objectives

`CHECK(dota::q::Items().Count() == World::DroppedItems().Size());`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:37581: World::Trees/Runes/Wards/objectives

`CHECK(dota::q::Runes().Count() == World::Runes().Size());`

Подсказка: no same-type replacement: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/fentanyl_sdk_tests.cpp:4835: World::SoA

`const SoAEntityView soa = World::SoA();`

Подсказка: raw SoA view: pin via SnapshotAcquire + q::SnapHeroes, or Entities::Heroes() for units

## tests/fentanyl_sdk_tests.cpp:5156: World::SoA

`const SoAEntityView wv = World::SoA();`

Подсказка: raw SoA view: pin via SnapshotAcquire + q::SnapHeroes, or Entities::Heroes() for units

## tests/fentanyl_sdk_tests.cpp:37608: World::SoA

`const SoAEntityView soa = World::SoA();`

Подсказка: raw SoA view: pin via SnapshotAcquire + q::SnapHeroes, or Entities::Heroes() for units

## tests/fentanyl_sdk_tests.cpp:37830: World::SoA

`const SoAEntityView soa = World::SoA();`

Подсказка: raw SoA view: pin via SnapshotAcquire + q::SnapHeroes, or Entities::Heroes() for units

## tests/fentanyl_sdk_tests.cpp:4398: Clocks::/FrameArena::

`const size_t entry_mark = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4404: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() > entry_mark);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4407: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_mark);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4604: Clocks::/FrameArena::

`const size_t entry_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4613: Clocks::/FrameArena::

`const size_t mid_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4620: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() >= mid_used + 10 * sizeof(Vec3));`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4622: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == mid_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4624: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4662: Clocks::/FrameArena::

`const size_t before = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4669: Clocks::/FrameArena::

`(buf.size() == 16u) && (dota::FrameArena::UsedBytes() > before);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4675: Clocks::/FrameArena::

`if (alloc_ok && dota::FrameArena::UsedBytes() == before) {`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:8787: Clocks::/FrameArena::

`const size_t entry_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:8807: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:12913: Clocks::/FrameArena::

`void *fa = fn::mem::FrameArena::Alloc(64, 8);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25198: Clocks::/FrameArena::

`auto a = fn::FrameArena::Alloc<unsigned char>(1);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25200: Clocks::/FrameArena::

`auto b = fn::FrameArena::Alloc<Align16>(1);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25204: Clocks::/FrameArena::

`auto huge = fn::FrameArena::Alloc<unsigned char>(`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25207: Clocks::/FrameArena::

`auto zero = fn::FrameArena::Alloc<int>(0);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25313: Clocks::/FrameArena::

`auto fr = fn::FrameArena::Alloc<int>(16);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:6240: orders::OrderBuilder/SubmitAsync

`dota::Task<void> PendingSubmitUnloadTask(orders::OrderBuilder b,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6242: orders::OrderBuilder/SubmitAsync

`auto r = co_await orders::SubmitAsync(b);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6692: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6728: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6733: orders::OrderBuilder/SubmitAsync

`CHECK(slot.Start(orders::SubmitAsync(b)));`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6741: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder bad_b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6745: orders::OrderBuilder/SubmitAsync

`CHECK(slot.Start(orders::SubmitAsync(bad_b)));`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17564: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17581: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder mid{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17596: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_pos{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17603: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_dir{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17612: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder vec{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17621: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_target{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17628: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_ability{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17635: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder none{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17641: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder unknown{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17647: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_issuer{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17654: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder hold{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17664: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder ttl{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17682: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:18147: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19457: orders::OrderBuilder/SubmitAsync

`bool SameBuilder75(const orders::OrderBuilder &a,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19458: orders::OrderBuilder/SubmitAsync

`const orders::OrderBuilder &b) {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19746: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder manual{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19810: orders::OrderBuilder/SubmitAsync

`orders::draft::Move(me, moveto).Queue().SubmitAsync()));`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25412: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25419: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder no_pos{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25439: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:42499: orders::OrderBuilder/SubmitAsync

`dota::orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:44350: orders::OrderBuilder/SubmitAsync

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:4767: IsReady()

`CHECK(tick_slot.IsPending() && !tick_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4769: IsReady()

`CHECK(tick_slot.IsReady() && !tick_slot.IsPending());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4784: IsReady()

`CHECK(worker_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4802: IsReady()

`CHECK(!cancel_slot.IsPending() && !cancel_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5753: IsReady()

`CHECK(probe.enqueues == 1 && probe.last_fn && !slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5756: IsReady()

`CHECK(probe.enqueues == 2 && !slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5760: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5792: IsReady()

`CHECK(slots[i].IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:9223: IsReady()

`[](const CAbility &a) noexcept { return a && a.IsReady(); });`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:17166: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:17213: IsReady()

`CHECK(slot3.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21492: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21617: IsReady()

`while (!slot.IsReady() && spin < 100000000ULL) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21739: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21781: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 500u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21788: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 600u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21800: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 700u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21847: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slots[k].IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21854: IsReady()

`CHECK(late.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21907: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:33078: IsReady()

`CHECK(ab.Ready() == ab.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:34143: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:46004: IsReady()

`[](const CAbility &a) noexcept { return a.IsReady(); });`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:2837: dx:: composites

`CHECK(dx::EnemiesIf(*lina, 2000_u, [](const CHero &h) noexcept {`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:2841: dx:: composites

`CHECK(dx::EnemiesIf(*lina, 2000_u, [](const CHero &h) noexcept {`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:2845: dx:: composites

`CHECK(dx::AlliesIf(*lina, 2000_u, [](const CHero &h) noexcept {`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8568: dx:: composites

`const Vec3 spot = dx::WardSpotToPlace(Vector{0.0f, 0.0f, 0.0f});`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8573: dx:: composites

`CHECK(!dx::HasWard(lina));`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8574: dx:: composites

`CHECK(!dx::TryWard(lina, Vector{100.0f, 0.0f, 0.0f}));`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8575: dx:: composites

`CHECK(dx::SecondsToRune() >= -1.0f);`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8576: dx:: composites

`CHECK(!dx::IsRussian());`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/fentanyl_sdk_tests.cpp:8577: dx:: composites

`CHECK(dx::Tr("x", "y") == "y");`

Подсказка: composite sugar: expand to verbs/queries by hand

## tests/test_omni_plugin.cpp:535: World::detail_q direct fetch

`auto closest_rune = ::dota::World::detail_q::FetchAbiObjects<CRune, RuneInfoAbi, 32>(`

Подсказка: same as the World:: list entry it fetches: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## tests/test_omni_plugin.cpp:537: World::detail_q direct fetch

`auto closest_tree = ::dota::World::detail_q::FetchAbiObjects<CTree, TreeInfoAbi, 128>(`

Подсказка: same as the World:: list entry it fetches: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## sdk/include/dota/core_entities.hpp:138: IsReady()

`bool IsReady() const noexcept {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/dx.hpp:411: World::detail_q direct fetch

`auto runes = ::dota::World::detail_q::FetchAbiObjects<CRune, RuneInfoAbi, 32>(::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetRunes : nullptr);`

Подсказка: same as the World:: list entry it fetches: rebuild on dota::q + Live<>/Snap<> with a GameCtx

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

## sdk/include/dota/map_aware.hpp:182: World::detail_q direct fetch

`for (const CWard &w : ::dota::World::detail_q::FetchAbiObjects<CWard, WardInfoAbi, 64>(::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetWards : nullptr)) {`

Подсказка: same as the World:: list entry it fetches: rebuild on dota::q + Live<>/Snap<> with a GameCtx

## sdk/include/dota/map_aware.hpp:228: World::detail_q direct fetch

`for (const CRune &r : ::dota::World::detail_q::FetchAbiObjects<CRune, RuneInfoAbi, 32>(::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetRunes : nullptr)) {`

Подсказка: same as the World:: list entry it fetches: rebuild on dota::q + Live<>/Snap<> with a GameCtx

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

## docs/cookbook.md:102: IsReady()

`if (ab && ab.IsReady())`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## docs/cookbook.md:124: IsReady()

`if (verdict.save.HasValue() && verdict.save->IsReady())`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## docs/cookbook.md:567: dx:: composites

`auto low = dx::EnemiesIf(me, 1200_u, [](const CHero &h) noexcept {`

Подсказка: composite sugar: expand to verbs/queries by hand

## docs/plugin-authoring.md:805: orders::OrderBuilder/SubmitAsync

`.SubmitAsync();`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()
