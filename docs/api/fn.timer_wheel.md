# API: `sdk/include/fn/timer_wheel.hpp`

## `fn::TimerWheel::Now`

```cpp
uint64_t Now() const noexcept { return now_; }
```

- **What:** What: returns the wheel clock (last Advance stamp).
- **Low-level:** Low-level: reads now_.
- **Cost:** O(1) field read.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) field read.
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Pending`

```cpp
uint32_t Pending() const noexcept { return pending_; }
```

- **What:** What: number of armed timers.
- **Low-level:** Low-level: reads pending_.
- **Cost:** O(1) field read.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) field read.
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Visited`

```cpp
uint64_t Visited() const noexcept { return visited_; }
```

- **What:** What: timers scanned since the last ResetStats.
- **Low-level:** Low-level: reads visited_.
- **Cost:** O(1) field read.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) field read.
- **Source:** —
- **Since:** —

## `fn::TimerWheel::ResetStats`

```cpp
void ResetStats() noexcept { visited_ = 0; }
```

- **What:** What: zeroes the visited scan counter.
- **Low-level:** Low-level: visited_ = 0.
- **Cost:** O(1).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Schedule`

```cpp
bool Schedule(TimerNode* n, uint64_t at, void* ctx, void (*fire)(void*) noexcept) noexcept {
```

- **What:** What: arms (or re-arms) a node at stamp at.
- **Low-level:** Low-level: Unlink then Place; quota rejects past MaxPending.
- **Cost:** O(1) amortized; no heap.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) amortized; no heap.
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Cancel`

```cpp
void Cancel(TimerNode* n) noexcept { Unlink(n); }
```

- **What:** What: unlinks a node if armed.
- **Low-level:** Low-level: Unlink (no-op when unlinked).
- **Cost:** O(1).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Rebase`

```cpp
void Rebase(uint64_t now) noexcept {
```

- **What:** What: moves the wheel clock back, keeping remaining waits.
- **Low-level:** Low-level: detach all slots + overflow, recompute at_, re-place.
- **Cost:** O(pending).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(pending).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Advance`

```cpp
uint32_t Advance(uint64_t now) noexcept {
```

- **What:** What: advances the clock, firing due timers in (at_, seq_) order.
- **Low-level:** Low-level: DrainOverflow/CascadeRange/DrainLvl0 then FireDue.
- **Cost:** O(fired + levels).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(fired + levels).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::MergeByAtSeq`

```cpp
static void MergeByAtSeq(TimerNode** head, TimerNode* n) noexcept {
```

- **What:** What: ordered insert by (at_, seq_) with tail fast path.
- **Low-level:** Low-level: ring splice.
- **Cost:** O(1) ascending, O(n) worst case.
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) ascending, O(n) worst case.
- **Source:** —
- **Since:** —

## `fn::TimerWheel::PopHead`

```cpp
static void PopHead(TimerNode** head, TimerNode* n) noexcept {
```

- **What:** What: removes a node from its ring.
- **Low-level:** Low-level: ring pointer splice.
- **Cost:** O(1).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Detach`

```cpp
static TimerNode* Detach(TimerNode*& slot) noexcept {
```

- **What:** What: takes a slot ring, returns it as a linear chain.
- **Low-level:** Low-level: clears the slot, breaks the ring.
- **Cost:** O(1).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::GrabAll`

```cpp
TimerNode* GrabAll() noexcept {
```

- **What:** What: detaches every slot + overflow into one linear chain (no Place).
- **Low-level:** Low-level: per-slot splice via the ring tail (h->prev_), O(slots).
- **Cost:** O(slots); no node visits.
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(slots); no node visits.
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Unlink`

```cpp
void Unlink(TimerNode* n) noexcept {
```

- **What:** What: removes a node from its wheel if owned by this wheel.
- **Low-level:** Low-level: PopHead plus pending_ decrement.
- **Cost:** O(1).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::Place`

```cpp
void Place(TimerNode* n) noexcept {
```

- **What:** What: files a node into its level slot or overflow by distance.
- **Low-level:** Low-level: horizon compare, slot index by stamp bits.
- **Cost:** O(1).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::DrainOverflow`

```cpp
void DrainOverflow(uint64_t now, TimerNode** due) noexcept {
```

- **What:** What: moves horizon-entered overflow timers to due or back to levels.
- **Low-level:** Low-level: sorted-prefix walk with Place/MergeByAtSeq.
- **Cost:** O(moved).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(moved).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::DrainChain`

```cpp
void DrainChain(TimerNode* h, TimerNode** due) noexcept {
```

- **What:** What: redistributes a detached chain into due or levels.
- **Low-level:** Low-level: per-node MergeByAtSeq/Place against now_.
- **Cost:** O(chain length).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(chain length).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::CascadeRange`

```cpp
void CascadeRange(unsigned lvl, uint64_t from, uint64_t now, TimerNode** due) noexcept {
```

- **What:** What: cascades level slots covering (from, now] down.
- **Low-level:** Low-level: Detach plus DrainChain per slot.
- **Cost:** O(cascaded nodes).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(cascaded nodes).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::DrainLvl0`

```cpp
void DrainLvl0(uint64_t from, uint64_t now, TimerNode** due) noexcept {
```

- **What:** What: drains level-0 slots covering (from, now] into due.
- **Low-level:** Low-level: Detach plus DrainChain per slot.
- **Cost:** O(fired slots).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(fired slots).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::RebaseChain`

```cpp
void RebaseChain(TimerNode* h, uint64_t old, uint64_t now) noexcept {
```

- **What:** What: recomputes deadlines of a detached chain and re-places it.
- **Low-level:** Low-level: per-node at_ shift plus Place; pending_ untouched.
- **Cost:** O(chain length).
- **Thread:** game thread; wheel-internal.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(chain length).
- **Source:** —
- **Since:** —

## `fn::TimerWheel::FireDue`

```cpp
uint32_t FireDue(TimerNode** due) noexcept {
```

- **What:** What: pops the due list and invokes each callback.
- **Low-level:** Low-level: PopHead loop; fire_ may Cancel/Schedule.
- **Cost:** O(fired).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(fired).
- **Source:** —
- **Since:** —

## `fn::TimerHub::PumpTick`

```cpp
void PumpTick() noexcept {
```

- **What:** What: advances the tick scale by one game tick.
- **Low-level:** Low-level: Advance(++tick_now).
- **Cost:** O(fired).
- **Thread:** game thread; call once per tick.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread; call once per tick.
- **Price:** Cheap — O(fired).
- **Source:** —
- **Since:** —

## `fn::TimerHub::PumpGameNs`

```cpp
void PumpGameNs(uint64_t now_ns) noexcept {
```

- **What:** What: advances the ns scale to a game-clock reading.
- **Low-level:** Low-level: monotonic Advance(game_ns_now).
- **Cost:** O(fired).
- **Thread:** game thread; call per clock reading.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(fired).
- **Source:** —
- **Since:** —

## `fn::TimerHub::Pending`

```cpp
uint32_t Pending() const noexcept {
```

- **What:** What: armed timers on both scales.
- **Low-level:** Low-level: ticks.Pending() + nanos.Pending().
- **Cost:** O(1).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerHub::ClockRewound`

```cpp
bool ClockRewound(uint64_t now_ns) const noexcept {
```

- **What:** What: true when a fresh ns reading runs behind the forward-only ns wheel clock.
- **Low-level:** Low-level: compares against nanos.Now().
- **Cost:** O(1).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerHub::Cancel`

```cpp
void Cancel(TimerNode* n) noexcept {
```

- **What:** What: unlinks a node from either scale.
- **Low-level:** Low-level: ticks.Cancel plus nanos.Cancel (wheel_ disambiguates).
- **Cost:** O(1).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerHub::pump_armed`

```cpp
bool pump_armed() const noexcept { return pump_armed_; }
```

- **What:** What: reports whether the GameTick pump dispatch is armed.
- **Low-level:** Low-level: reads pump_armed_.
- **Cost:** O(1) field read.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) field read.
- **Source:** —
- **Since:** —

## `fn::TimerHub::ArmPump`

```cpp
void ArmPump() noexcept { pump_armed_ = true; }
```

- **What:** What: marks the GameTick pump dispatch armed.
- **Low-level:** Low-level: pump_armed_ = true.
- **Cost:** O(1).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::TimerHub::DisarmPump`

```cpp
void DisarmPump() noexcept { pump_armed_ = false; }
```

- **What:** What: marks the GameTick pump dispatch disarmed.
- **Low-level:** Low-level: pump_armed_ = false.
- **Cost:** O(1).
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::DefaultTimerHub`

```cpp
inline TimerHub& DefaultTimerHub() noexcept {
```

- **What:** What: process-wide timer hub shared by the wait senders.
- **Low-level:** Low-level: function-local static; COFF-safe.
- **Cost:** none per call after the first.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — none per call after the first.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).