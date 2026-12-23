# API: `sdk/include/dota/orders.hpp`

## `dota::orders::OrderTag::IsValid`

```cpp
constexpr bool IsValid() const noexcept { return seq != 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::orders::NextOrderSeq`

```cpp
inline uint32_t NextOrderSeq() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Game
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::orders::Describe`

```cpp
constexpr const char *Describe(OrderError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::orders::SubmitTagged`

```cpp
inline bool SubmitTagged(const TaggedOrderAbi &ord) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::orders::ReleaseUnit`

```cpp
inline void ReleaseUnit(CEntity unit, uint64_t owner_token) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::orders::IsUnitClaimedByOther`

```cpp
inline bool IsUnitClaimedByOther(CEntity unit, uint64_t owner_token) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::orders::PlannerSubmitIntent`

```cpp
inline bool PlannerSubmitIntent(CEntity unit, uint8_t channel_mask, int32_t priority, uint64_t scope_id, const OrderEvent &order) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::orders::PlannerIsScopePreempted`

```cpp
inline bool PlannerIsScopePreempted(uint64_t scope_id) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::orders::PlannerReleaseScope`

```cpp
inline void PlannerReleaseScope(uint64_t scope_id) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::orders::UnitLeaseGuard::Acquired`

```cpp
bool Acquired() const noexcept { return acquired_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::orders::UnitLeaseGuard::Release`

```cpp
void Release() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::orders::deprecated`

```cpp
[[deprecated( )]] inline SubmitSender SubmitAsync(const OrderBuilder &b, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
```

- **What:** What: fire-and-forget sender over Submit (receipt следующим тиком).
- **Low-level:** Low-level: SubmitWithTag через Orders_SubmitTagged; без новых вербов.
- **Cost:** Cost: один верб; no allocation, no locks.
- **Thread:** Thread: game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::orders::draft_detail::Move`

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
- **Since:** build 11300839

## `dota::orders::draft_detail::Attack`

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
- **Since:** build 11300839

## `dota::orders::draft_detail::CastTarget`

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
- **Since:** build 11300839

## `dota::orders::draft_detail::CastPosition`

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
- **Since:** build 11300839

## `dota::orders::draft_detail::CastNoTarget`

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
- **Since:** build 11300839

## `dota::orders::draft_detail::Hold`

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
- **Since:** build 11300839

## `dota::orders::draft_detail::Stop`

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
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*