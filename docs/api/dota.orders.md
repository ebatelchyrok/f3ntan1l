# API: `sdk/include/dota/orders.hpp`

## `dota::orders::OrderTag::IsValid`

```cpp
constexpr bool IsValid() const noexcept { return seq != 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::NextOrderSeq`

```cpp
inline uint32_t NextOrderSeq() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::NextTag`

```cpp
inline OrderTag NextTag(uint32_t module = 0) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::TagHash`

```cpp
inline Hash32 TagHash(OrderTag tag) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::OrderBuilder::ToAbi`

```cpp
TaggedOrderAbi ToAbi(OrderTag tag, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::Describe`

```cpp
constexpr const char *Describe(OrderError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** no allocations, no locks, constexpr.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations, no locks, constexpr.
- **Source:** —
- **Since:** —

## `fn::ErrorTraits::EmptyOption`

```cpp
static constexpr ::dota::orders::OrderError EmptyOption() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::ErrorTraits::OutOfMemory`

```cpp
static constexpr ::dota::orders::OrderError OutOfMemory() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::RequiredArgs`

```cpp
inline uint8_t RequiredArgs(Enum::UnitOrder order) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::FindDescriptor`

```cpp
inline const Enum::OrderDescriptor * FindDescriptor(Enum::UnitOrder order) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::SubmitWithTag`

```cpp
inline fn::Result<OrderReceipt, OrderError> SubmitWithTag(const OrderBuilder &b, OrderTag tag, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::Submit`

```cpp
inline fn::Result<OrderReceipt, OrderError> Submit(const OrderBuilder &b, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::ReviewOrder`

```cpp
inline OrderStageEvent ReviewOrder(const OrderBuilder &proposal, bool under_manual_override, bool claimed_by_other) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::ResolveStage`

```cpp
inline fn::Result<OrderReceipt, OrderError> ResolveStage(OrderStageEvent &ev) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::SubmitTagged`

```cpp
inline bool SubmitTagged(const TaggedOrderAbi &ord) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::ReleaseUnit`

```cpp
inline void ReleaseUnit(CEntity unit, uint64_t owner_token) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::IsUnitClaimedByOther`

```cpp
inline bool IsUnitClaimedByOther(CEntity unit, uint64_t owner_token) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::PlannerSubmitIntent`

```cpp
inline bool PlannerSubmitIntent(CEntity unit, uint8_t channel_mask, int32_t priority, uint64_t scope_id, const OrderEvent &order) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::PlannerIsScopePreempted`

```cpp
inline bool PlannerIsScopePreempted(uint64_t scope_id) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::PlannerReleaseScope`

```cpp
inline void PlannerReleaseScope(uint64_t scope_id) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::UnitLeaseGuard::unit_`

```cpp
UnitLeaseGuard(CEntity unit, uint64_t owner_token, int32_t priority, Duration duration = Duration{0.25f}) noexcept : unit_(unit), owner_token_(owner_token) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::UnitLeaseGuard::Acquired`

```cpp
bool Acquired() const noexcept { return acquired_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::UnitLeaseGuard::Release`

```cpp
void Release() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::SubmitGated`

```cpp
inline fn::Result<OrderReceipt, OrderError> SubmitGated(const OrderBuilder &proposal, const OrderGatePolicy &policy, bool under_manual_override, bool claimed_by_other, int32_t budget_left) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::SubmitSender::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::SubmitSender::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::SubmitAsync`

```cpp
[[deprecated( )]] inline SubmitSender SubmitAsync(const OrderBuilder &b, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
```

- **What:** What: fire-and-forget sender over Submit (receipt следующим тиком).
- **Low-level:** Low-level: SubmitWithTag через Orders_SubmitTagged; без новых вербов.
- **Cost:** один верб; no allocation, no locks.
- **Thread:** game thread only. B3-24-REMOVE (plan_v3 B3-2 §A-26): помечен к удалению вместе с новым API (глаголы Live<T>/GameCtx::Orders не требуют (void)co_await).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread only. B3-24-REMOVE (plan_v3 B3-2 §A-26): помечен к удалению вместе с новым API (глаголы Live<T>/GameCtx::Orders не требуют (void)co_await).
- **Price:** Cheap — один верб; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::orders::draft_detail::ArgsOf`

```cpp
template <Enum::UnitOrder K> consteval uint8_t ArgsOf() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Queue`

```cpp
Draft &Queue(bool q = true) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Priority`

```cpp
template <Enum::OrderPriority P> Draft &Priority() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Priority`

```cpp
Draft &Priority(Enum::OrderPriority p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Tag`

```cpp
Draft &Tag() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Tag`

```cpp
Draft &Tag(uint32_t m) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Tag`

```cpp
Draft &Tag(OrderTag t) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Ttl`

```cpp
Draft &Ttl(Duration d) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Target`

```cpp
Draft &Target(CEntity t) noexcept requires(draft_detail::HasTarget<Kind>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Ability`

```cpp
Draft &Ability(CAbility a) noexcept requires(draft_detail::HasAbility<Kind>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Pos`

```cpp
Draft &Pos(WorldPos p) noexcept requires(draft_detail::HasPos<Kind>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Dir`

```cpp
Draft &Dir(WorldPos d) noexcept requires(draft_detail::HasDir<Kind>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Builder`

```cpp
const OrderBuilder &Builder() const noexcept { return builder; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::Submit`

```cpp
fn::Result<OrderReceipt, OrderError> Submit() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Draft::SubmitAsync`

```cpp
[[deprecated( )]] SubmitSender SubmitAsync() const noexcept {
```

- **What:** What: B3-24-REMOVE alias of Draft::Submit() as a sender (A-26: no
- **Low-level:** Low-level: orders::SubmitAsync, тот же билдер и транспорт.
- **Cost:** один верб; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один верб; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::orders::draft::Move`

```cpp
inline Draft<Enum::UnitOrder::MoveToPosition> Move(CEntity issuer, WorldPos pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Attack`

```cpp
inline Draft<Enum::UnitOrder::AttackTarget> Attack(CEntity issuer, CEntity target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::CastTarget`

```cpp
inline Draft<Enum::UnitOrder::CastTarget> CastTarget(CEntity issuer, CAbility ability, CEntity target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::CastPosition`

```cpp
inline Draft<Enum::UnitOrder::CastPosition> CastPosition(CEntity issuer, CAbility ability, WorldPos pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::CastNoTarget`

```cpp
inline Draft<Enum::UnitOrder::CastNoTarget> CastNoTarget(CEntity issuer, CAbility ability) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Hold`

```cpp
inline Draft<Enum::UnitOrder::HoldPosition> Hold(CEntity issuer) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::orders::draft::Stop`

```cpp
inline Draft<Enum::UnitOrder::Stop> Stop(CEntity issuer) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).