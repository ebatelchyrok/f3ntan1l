#pragma once

// fn::TimerWheel — hierarchical timing wheel (SAM-112; §7.6). Schedule/Cancel
// O(1); per-tick cost O(fired + levels). Caller-unit stamps, intrusive nodes,
// FIFO per stamp. Beyond-horizon timers wait in overflow; the far tail is
// never scanned (DrainOverflow). Game-thread only.

#include <cstdint>

namespace fn {

struct TimerNode {
  TimerNode* next_ = nullptr;
  TimerNode* prev_ = nullptr;
  TimerNode** head_ = nullptr;  // owning slot; null = unlinked
  const void* wheel_ = nullptr;  // owning wheel; null = unlinked
  uint64_t at_ = 0;
  uint64_t seq_ = 0;  // FIFO key for equal at_
  void* ctx_ = nullptr;
  void (*fire_)(void* ctx) noexcept = nullptr;
};

// Levels of 1<<Bits slots; MaxPending rejects Schedule past quota (no heap).
template <unsigned Levels = 4u, unsigned Bits = 6u,
          uint32_t MaxPending = 1048576u>
class TimerWheel {
 public:
  static constexpr unsigned kLevels = Levels;
  static constexpr unsigned kBits = Bits;
  static constexpr unsigned kSlots = 1u << Bits;
  static constexpr uint64_t kHorizon = uint64_t{1} << (Levels * Bits);
  static constexpr uint32_t kMaxPending = MaxPending;

  static_assert(Levels >= 1 && Levels <= 8, "TimerWheel: 1..8 levels");
  static_assert(Bits >= 2 && Bits <= 8, "TimerWheel: 2..8 bits");
  static_assert(Levels * Bits <= 63, "TimerWheel: Levels*Bits<=63");
  static_assert(MaxPending > 0, "TimerWheel: quota>0");

  constexpr TimerWheel() noexcept = default;
  TimerWheel(const TimerWheel&) = delete;
  TimerWheel& operator=(const TimerWheel&) = delete;

  // What: returns the wheel clock (last Advance stamp).
  // Low-level: reads now_.
  // Cost: O(1) field read.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) field read.
  // Source: —
  // Since: —
  uint64_t Now() const noexcept { return now_; }
  // What: number of armed timers.
  // Low-level: reads pending_.
  // Cost: O(1) field read.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) field read.
  // Source: —
  // Since: —
  uint32_t Pending() const noexcept { return pending_; }
  // What: timers scanned since the last ResetStats.
  // Low-level: reads visited_.
  // Cost: O(1) field read.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) field read.
  // Source: —
  // Since: —
  uint64_t Visited() const noexcept { return visited_; }
  // What: zeroes the visited scan counter.
  // Low-level: visited_ = 0.
  // Cost: O(1).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void ResetStats() noexcept { visited_ = 0; }

  // Arm (re-arms linked nodes); false = null/quota.
  // What: arms (or re-arms) a node at stamp at.
  // Low-level: Unlink then Place; quota rejects past MaxPending.
  // Cost: O(1) amortized; no heap.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) amortized; no heap.
  // Source: —
  // Since: —
  bool Schedule(TimerNode* n, uint64_t at, void* ctx,
                void (*fire)(void*) noexcept) noexcept {
    if (n == nullptr || fire == nullptr) return false;
    if (n->wheel_ != nullptr && n->wheel_ != this) return false;
    if (n->head_ == nullptr && pending_ >= MaxPending) return false;
    Unlink(n);
    n->at_ = at <= now_ ? now_ + 1 : at;
    n->seq_ = next_seq_++;
    n->ctx_ = ctx;
    n->fire_ = fire;
    Place(n);
    ++pending_;
    return true;
  }

  // What: unlinks a node if armed.
  // Low-level: Unlink (no-op when unlinked).
  // Cost: O(1).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Cancel(TimerNode* n) noexcept { Unlink(n); }

  // Rebase after a backward clock jump (new match: GameTime/Tick reset to
  // zero while the wheel still holds the old match horizon). Remaining waits
  // are preserved: every pending deadline shifts back by the rewind distance.
  // What: moves the wheel clock back, keeping remaining waits.
  // Low-level: detach all slots + overflow, recompute at_, re-place.
  // Cost: O(pending).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(pending).
  // Source: —
  // Since: —
  void Rebase(uint64_t now) noexcept {
    if (now >= now_) return;
    const uint64_t old = now_;
    now_ = now;
    // Сначала снять ВСЕ цепочки, потом перебазировать одним проходом:
    // Place внутри RebaseChain может положить узел в слот, который цикл
    // ещё не посетил (wrap того же уровня или старший уровень), и старый
    // послотовый цикл перебазировал его второй раз от уже сдвинутого at_
    // (таймер у границы перемотки срабатывал раньше сохранённого остатка).
    TimerNode *all = GrabAll();
    RebaseChain(all, old, now);
  }

  // Advance to `now` (ignores backward jumps). Due timers from all levels
  // merge into one (at_, seq_)-ordered list and fire in that order.
  // What: advances the clock, firing due timers in (at_, seq_) order.
  // Low-level: DrainOverflow/CascadeRange/DrainLvl0 then FireDue.
  // Cost: O(fired + levels).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(fired + levels).
  // Source: —
  // Since: —
  uint32_t Advance(uint64_t now) noexcept {
    if (now <= now_) return 0;
    const uint64_t from = now_;
    now_ = now;
    TimerNode* due = nullptr;
    DrainOverflow(now, &due);
    for (unsigned lvl = Levels - 1; lvl >= 1; --lvl) {
      CascadeRange(lvl, from, now, &due);
      if (lvl == 1) break;  // unsigned: stop before wrap (skips Levels==1 too)
    }
    DrainLvl0(from, now, &due);
    return FireDue(&due);
  }

 private:
  static constexpr uint64_t kMask = kSlots - 1u;

  // Ordered insert by (at_, seq_); tail fast path keeps ascending arm O(1).
  // What: ordered insert by (at_, seq_) with tail fast path.
  // Low-level: ring splice.
  // Cost: O(1) ascending, O(n) worst case.
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) ascending, O(n) worst case.
  // Source: —
  // Since: —
  static void MergeByAtSeq(TimerNode** head, TimerNode* n) noexcept {
    n->head_ = head;
    if (*head == nullptr) {
      n->next_ = n->prev_ = n;
      *head = n;
      return;
    }
    TimerNode* tail = (*head)->prev_;
    if (tail->at_ < n->at_ ||
        (tail->at_ == n->at_ && tail->seq_ <= n->seq_)) {
      n->next_ = *head;
      n->prev_ = tail;
      tail->next_ = n;
      (*head)->prev_ = n;
      return;
    }
    TimerNode* cur = *head;
    do {
      if (n->at_ < cur->at_ ||
          (n->at_ == cur->at_ && n->seq_ < cur->seq_)) {
        n->next_ = cur;
        n->prev_ = cur->prev_;
        cur->prev_->next_ = n;
        cur->prev_ = n;
        if (cur == *head) *head = n;
        return;
      }
      cur = cur->next_;
    } while (cur != *head);
  }

  // What: removes a node from its ring.
  // Low-level: ring pointer splice.
  // Cost: O(1).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  static void PopHead(TimerNode** head, TimerNode* n) noexcept {
    if (n->next_ == n)
      *head = nullptr;
    else {
      *head = n->next_;
      n->prev_->next_ = n->next_;
      n->next_->prev_ = n->prev_;
    }
    n->next_ = nullptr;
    n->prev_ = nullptr;
    n->head_ = nullptr;
  }

  // What: takes a slot ring, returns it as a linear chain.
  // Low-level: clears the slot, breaks the ring.
  // Cost: O(1).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  static TimerNode* Detach(TimerNode*& slot) noexcept {
    TimerNode* h = slot;
    slot = nullptr;
    if (h != nullptr) h->prev_->next_ = nullptr;  // ring -> linear chain
    return h;
  }

  // What: detaches every slot + overflow into one linear chain (no Place).
  // Low-level: per-slot splice via the ring tail (h->prev_), O(slots).
  // Cost: O(slots); no node visits.
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(slots); no node visits.
  // Source: —
  // Since: —
  TimerNode* GrabAll() noexcept {
    TimerNode* all = nullptr;
    auto grab = [&](TimerNode*& slot) {
      TimerNode* h = slot;
      slot = nullptr;
      if (h == nullptr) return;
      h->prev_->next_ = all;  // tail -> accumulated chain (stale prev_ чинит RebaseChain)
      all = h;
    };
    grab(overflow_);
    for (unsigned lvl = 0; lvl < Levels; ++lvl)
      for (unsigned i = 0; i < kSlots; ++i) grab(slots_[lvl][i]);
    return all;
  }

  // What: removes a node from its wheel if owned by this wheel.
  // Low-level: PopHead plus pending_ decrement.
  // Cost: O(1).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Unlink(TimerNode* n) noexcept {
    if (n == nullptr || n->head_ == nullptr || n->wheel_ != this) return;
    PopHead(n->head_, n);
    n->wheel_ = nullptr;
    --pending_;
  }

  // What: files a node into its level slot or overflow by distance.
  // Low-level: horizon compare, slot index by stamp bits.
  // Cost: O(1).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Place(TimerNode* n) noexcept {
    n->wheel_ = this;
    const uint64_t d = n->at_ - now_;
    if (d >= kHorizon) {
      MergeByAtSeq(&overflow_, n);
      return;
    }
    unsigned lvl = 0;
    while (lvl + 1 < Levels && d >= (uint64_t{1} << ((lvl + 1) * Bits))) ++lvl;
    MergeByAtSeq(&slots_[lvl][(n->at_ >> (lvl * Bits)) & kMask], n);
  }

  // Overflow is (at_, seq_)-sorted: only the entered-horizon prefix moves.
  // What: moves horizon-entered overflow timers to due or back to levels.
  // Low-level: sorted-prefix walk with Place/MergeByAtSeq.
  // Cost: O(moved).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(moved).
  // Source: —
  // Since: —
  void DrainOverflow(uint64_t now, TimerNode** due) noexcept {
    for (;;) {
      TimerNode* h = overflow_;
      if (h == nullptr) return;
      if (h->at_ > now && h->at_ - now >= kHorizon) return;
      PopHead(&overflow_, h);
      ++visited_;
      if (h->at_ <= now)
        MergeByAtSeq(due, h);
      else
        Place(h);
    }
  }

  // Redistribute a detached chain: due nodes to due, rest re-placed.
  // What: redistributes a detached chain into due or levels.
  // Low-level: per-node MergeByAtSeq/Place against now_.
  // Cost: O(chain length).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(chain length).
  // Source: —
  // Since: —
  void DrainChain(TimerNode* h, TimerNode** due) noexcept {
    for (TimerNode* n = h; n != nullptr;) {
      TimerNode* nx = n->next_;
      n->next_ = nullptr;
      n->prev_ = nullptr;
      n->head_ = nullptr;
      ++visited_;
      if (n->at_ <= now_)
        MergeByAtSeq(due, n);
      else
        Place(n);
      n = nx;
    }
  }

  // Cascade level slots in (from, now]; a full wrap cascades them all.
  // What: cascades level slots covering (from, now] down.
  // Low-level: Detach plus DrainChain per slot.
  // Cost: O(cascaded nodes).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(cascaded nodes).
  // Source: —
  // Since: —
  void CascadeRange(unsigned lvl, uint64_t from, uint64_t now,
                    TimerNode** due) noexcept {
    const uint64_t fb = from >> (lvl * Bits);
    const uint64_t nb = now >> (lvl * Bits);
    if (nb - fb >= kSlots) {
      for (unsigned i = 0; i < kSlots; ++i)
        DrainChain(Detach(slots_[lvl][i]), due);
      return;
    }
    for (uint64_t b = fb + 1; b <= nb; ++b)
      DrainChain(Detach(slots_[lvl][static_cast<unsigned>(b & kMask)]), due);
  }

  // Drain level-0 slots covering (from, now] into due.
  // What: drains level-0 slots covering (from, now] into due.
  // Low-level: Detach plus DrainChain per slot.
  // Cost: O(fired slots).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(fired slots).
  // Source: —
  // Since: —
  void DrainLvl0(uint64_t from, uint64_t now, TimerNode** due) noexcept {
    const unsigned fb = static_cast<unsigned>(from & kMask);
    const unsigned nb = static_cast<unsigned>(now & kMask);
    const uint64_t count =
        now - from >= kSlots ? kSlots : (nb - fb + kSlots) % kSlots;
    for (uint64_t k = 0; k < count; ++k)
      DrainChain(
          Detach(slots_[0][static_cast<unsigned>((fb + 1 + k) & kMask)]),
          due);
  }

  // One detached chain after a rewind: remaining wait against the old clock
  // becomes the new deadline against the new clock (min 1, saturating).
  // What: recomputes deadlines of a detached chain and re-places it.
  // Low-level: per-node at_ shift plus Place; pending_ untouched.
  // Cost: O(chain length).
  // Thread: game thread; wheel-internal.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(chain length).
  // Source: —
  // Since: —
  void RebaseChain(TimerNode* h, uint64_t old, uint64_t now) noexcept {
    for (TimerNode* n = h; n != nullptr;) {
      TimerNode* nx = n->next_;
      const uint64_t remain = n->at_ > old ? n->at_ - old : 1;
      n->next_ = nullptr;
      n->prev_ = nullptr;
      n->head_ = nullptr;
      n->at_ = now > UINT64_MAX - remain ? UINT64_MAX : now + remain;
      Place(n);
      n = nx;
    }
  }

  // Pop-then-fire (fire_ may Cancel/Schedule).
  // What: pops the due list and invokes each callback.
  // Low-level: PopHead loop; fire_ may Cancel/Schedule.
  // Cost: O(fired).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(fired).
  // Source: —
  // Since: —
  uint32_t FireDue(TimerNode** due) noexcept {
    uint32_t fired = 0;
    for (;;) {
      TimerNode* n = *due;
      if (n == nullptr) break;
      PopHead(due, n);
      n->wheel_ = nullptr;
      --pending_;
      ++visited_;
      ++fired;
      if (n->fire_ != nullptr) n->fire_(n->ctx_);
    }
    return fired;
  }

  TimerNode* slots_[Levels][kSlots]{};
  TimerNode* overflow_ = nullptr;
  uint64_t now_ = 0;
  uint32_t pending_ = 0;
  uint64_t visited_ = 0;
  uint64_t next_seq_ = 0;
};

// Tick scale: deterministic, for logic. Ns scale: 4 levels cap the horizon
// at 2^32 ns; longer waits sit in unscanned overflow, idle ticks stay O(fired).
using TickWheel = TimerWheel<4u, 6u>;
using NanosWheel = TimerWheel<4u, 8u>;

// Both scales in one game-thread-owned hub, caller-clocked (PumpTick per
// game tick, PumpGameNs per game-clock ns reading). No heap/TLS/imports.
struct TimerHub {
  TickWheel ticks;
  NanosWheel nanos;
  uint64_t tick_now = 0;
  uint64_t game_ns_now = 0;

  // What: advances the tick scale by one game tick.
  // Low-level: Advance(++tick_now).
  // Cost: O(fired).
  // Thread: game thread; call once per tick.
  // Unit: —
  // Thread level: Game
  // Phase: game thread; call once per tick.
  // Price: O(fired).
  // Source: —
  // Since: —
  void PumpTick() noexcept {
    ++tick_now;
    ticks.Advance(tick_now);
  }
  // What: advances the ns scale to a game-clock reading.
  // Low-level: monotonic Advance(game_ns_now).
  // Cost: O(fired).
  // Thread: game thread; call per clock reading.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(fired).
  // Source: —
  // Since: —
  void PumpGameNs(uint64_t now_ns) noexcept {
    if (now_ns > game_ns_now) game_ns_now = now_ns;
    nanos.Advance(now_ns);
  }
  // What: armed timers on both scales.
  // Low-level: ticks.Pending() + nanos.Pending().
  // Cost: O(1).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  uint32_t Pending() const noexcept {
    return ticks.Pending() + nanos.Pending();
  }
  // True when a fresh ns reading runs behind the forward-only ns wheel
  // (rewound clock: MockReset/new match). Such deadlines fall back to a
  // per-tick poll. Compares against the wheel clock: a pump run on the
  // rewound clock must not move the detector back.
  // What: true when a fresh ns reading runs behind the forward-only ns wheel clock.
  // Low-level: compares against nanos.Now().
  // Cost: O(1).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool ClockRewound(uint64_t now_ns) const noexcept {
    return now_ns < nanos.Now();
  }
  // Double-call is safe: each wheel unlinks only its own nodes (wheel_).
  // What: unlinks a node from either scale.
  // Low-level: ticks.Cancel plus nanos.Cancel (wheel_ disambiguates).
  // Cost: O(1).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Cancel(TimerNode* n) noexcept {
    ticks.Cancel(n);
    nanos.Cancel(n);
  }
  // What: reports whether the GameTick pump dispatch is armed.
  // Low-level: reads pump_armed_.
  // Cost: O(1) field read.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) field read.
  // Source: —
  // Since: —
  bool pump_armed() const noexcept { return pump_armed_; }
  // What: marks the GameTick pump dispatch armed.
  // Low-level: pump_armed_ = true.
  // Cost: O(1).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void ArmPump() noexcept { pump_armed_ = true; }
  // What: marks the GameTick pump dispatch disarmed.
  // Low-level: pump_armed_ = false.
  // Cost: O(1).
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void DisarmPump() noexcept { pump_armed_ = false; }

 private:
  bool pump_armed_ = false;
};

// Process hub (function-local static, COFF-safe). Game-thread only.
  // What: process-wide timer hub shared by the wait senders.
  // Low-level: function-local static; COFF-safe.
  // Cost: none per call after the first.
  // Thread: game thread only.
// Unit: —
// Thread level: Game
// Phase: —
// Price: none per call after the first.
// Source: —
// Since: —
inline TimerHub& DefaultTimerHub() noexcept {
  static TimerHub hub;
  return hub;
}

}  // namespace fn
