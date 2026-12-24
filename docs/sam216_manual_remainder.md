# SAM-216: ручные остатки кодмода (волна 3, `f3n migrate` потом руками)

Сгенерировано `python3 tools/codemod_sam216.py --report`. Всего сайтов: 96. Каждая запись: файл:строка, исходная строка кода и подсказка миграции.

Часть сайтов требует ручного перевода на канон (draft-фабрики, `Ticket`, `dota::ScratchScope`, `Ready()`); часть — заведомо ложные срабатывания текстовых эвристик, которые остаются: `Slot::IsReady` (ядро исполнителя, не `CAbility`), транспортное ядро `orders::OrderBuilder` под `Submit`/`Draft`/`Ticket` в `sdk/include` и его белые тесты, `dota::FrameArena` в инструментах. Подсказка в каждой записи помечает такие места.

## plugins/industrial_showcase.cpp:124: Clocks::/FrameArena::

`auto scratch = FrameArena::AllocSpan<WorldPos>(ShowcaseConfig::kMaxScratchTargets);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## plugins/sam98_industrial_typed.cpp:152: Clocks::/FrameArena::

`auto scratch = FrameArena::AllocSpan<WorldPos>(ShowcaseConfig::kMaxScratchTargets);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4400: Clocks::/FrameArena::

`const size_t entry_mark = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4406: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() > entry_mark);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4409: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_mark);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4606: Clocks::/FrameArena::

`const size_t entry_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4615: Clocks::/FrameArena::

`const size_t mid_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4622: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() >= mid_used + 10 * sizeof(Vec3));`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4624: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == mid_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4626: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4664: Clocks::/FrameArena::

`const size_t before = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4671: Clocks::/FrameArena::

`(buf.size() == 16u) && (dota::FrameArena::UsedBytes() > before);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:4677: Clocks::/FrameArena::

`if (alloc_ok && dota::FrameArena::UsedBytes() == before) {`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:8789: Clocks::/FrameArena::

`const size_t entry_used = dota::FrameArena::UsedBytes();`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:8809: Clocks::/FrameArena::

`CHECK(dota::FrameArena::UsedBytes() == entry_used);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:12915: Clocks::/FrameArena::

`void *fa = fn::mem::FrameArena::Alloc(64, 8);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25202: Clocks::/FrameArena::

`auto a = fn::FrameArena::Alloc<unsigned char>(1);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25204: Clocks::/FrameArena::

`auto b = fn::FrameArena::Alloc<Align16>(1);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25208: Clocks::/FrameArena::

`auto huge = fn::FrameArena::Alloc<unsigned char>(`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25211: Clocks::/FrameArena::

`auto zero = fn::FrameArena::Alloc<int>(0);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:25317: Clocks::/FrameArena::

`auto fr = fn::FrameArena::Alloc<int>(16);`

Подсказка: GameRules::GetGameTime()/pool clock verbs + dota::ScratchScope

## tests/fentanyl_sdk_tests.cpp:6242: orders::OrderBuilder

`dota::Task<void> PendingSubmitUnloadTask(orders::OrderBuilder b,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6694: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6730: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:6743: orders::OrderBuilder

`orders::OrderBuilder bad_b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17566: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17583: orders::OrderBuilder

`orders::OrderBuilder mid{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17598: orders::OrderBuilder

`orders::OrderBuilder no_pos{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17605: orders::OrderBuilder

`orders::OrderBuilder no_dir{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17614: orders::OrderBuilder

`orders::OrderBuilder vec{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17623: orders::OrderBuilder

`orders::OrderBuilder no_target{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17630: orders::OrderBuilder

`orders::OrderBuilder no_ability{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17637: orders::OrderBuilder

`orders::OrderBuilder none{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17643: orders::OrderBuilder

`orders::OrderBuilder unknown{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17649: orders::OrderBuilder

`orders::OrderBuilder no_issuer{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17656: orders::OrderBuilder

`orders::OrderBuilder hold{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17666: orders::OrderBuilder

`orders::OrderBuilder ttl{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:17684: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:18149: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19459: orders::OrderBuilder

`bool SameBuilder75(const orders::OrderBuilder &a,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19460: orders::OrderBuilder

`const orders::OrderBuilder &b) {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:19748: orders::OrderBuilder

`orders::OrderBuilder manual{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25416: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25423: orders::OrderBuilder

`orders::OrderBuilder no_pos{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:25443: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:42523: orders::OrderBuilder

`dota::orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:44374: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## tests/fentanyl_sdk_tests.cpp:4769: IsReady()

`CHECK(tick_slot.IsPending() && !tick_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4771: IsReady()

`CHECK(tick_slot.IsReady() && !tick_slot.IsPending());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4786: IsReady()

`CHECK(worker_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:4804: IsReady()

`CHECK(!cancel_slot.IsPending() && !cancel_slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5755: IsReady()

`CHECK(probe.enqueues == 1 && probe.last_fn && !slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5758: IsReady()

`CHECK(probe.enqueues == 2 && !slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5762: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:5794: IsReady()

`CHECK(slots[i].IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:17168: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:17215: IsReady()

`CHECK(slot3.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21496: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21621: IsReady()

`while (!slot.IsReady() && spin < 100000000ULL) {`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21743: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21785: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 500u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21792: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 600u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21804: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); }, 700u));`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21851: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slots[k].IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21858: IsReady()

`CHECK(late.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:21911: IsReady()

`CHECK(suite122::PumpUntil(host, [&]() { return slot.IsReady(); },`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## tests/fentanyl_sdk_tests.cpp:34149: IsReady()

`CHECK(slot.IsReady());`

Подсказка: plan-canonical Ready(); verify the receiver is CAbility (Slot::IsReady stays)

## sdk/include/dota/orders.hpp:98: orders::OrderBuilder

`struct OrderBuilder {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:279: orders::OrderBuilder

`SubmitWithTag(const OrderBuilder &b, OrderTag tag,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:319: orders::OrderBuilder

`Submit(const OrderBuilder &b, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:341: orders::OrderBuilder

`OrderBuilder proposal{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:351: orders::OrderBuilder

`inline OrderStageEvent ReviewOrder(const OrderBuilder &proposal,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:539: orders::OrderBuilder

`SubmitGated(const OrderBuilder &proposal, const OrderGatePolicy &policy,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:565: orders::OrderBuilder

`OrderBuilder builder{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:570: orders::OrderBuilder

`constexpr SubmitSender(const OrderBuilder &b,`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:575: orders::OrderBuilder

`OrderBuilder builder{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:650: orders::OrderBuilder

`OrderBuilder builder{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/orders.hpp:705: orders::OrderBuilder

`const OrderBuilder &Builder() const noexcept { return builder; }`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:112: orders::OrderBuilder

`fn::Result<orders::OrderBuilder, orders::OrderError> ToBuilder() const noexcept {`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:115: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadOrder);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:117: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadIssuer);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:120: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadOrder);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:122: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadTarget);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:124: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadAbility);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:126: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadPosition);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:128: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(OrderError::BadDirection);`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:136: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:142: orders::OrderBuilder

`return fn::Result<orders::OrderBuilder, OrderError>::MakeErr(`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:145: orders::OrderBuilder

`orders::OrderBuilder b{};`

Подсказка: orders::draft::Move/Cast*...Submit() or Ticket Started()/Done()

## sdk/include/dota/ticket.hpp:157: orders::OrderBuilder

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
