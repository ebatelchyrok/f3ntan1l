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

  uint64_t Now() const noexcept { return now_; }
  uint32_t Pending() const noexcept { return pending_; }
  uint64_t Visited() const noexcept { return visited_; }
  void ResetStats() noexcept { visited_ = 0; }

  // Arm (re-arms linked nodes); false = null/quota.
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

  void Cancel(TimerNode* n) noexcept { Unlink(n); }

  // Advance to `now` (ignores backward jumps). Due timers from all levels
  // merge into one (at_, seq_)-ordered list and fire in that order.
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

  static TimerNode* Detach(TimerNode*& slot) noexcept {
    TimerNode* h = slot;
    slot = nullptr;
    if (h != nullptr) h->prev_->next_ = nullptr;  // ring -> linear chain
    return h;
  }

  void Unlink(TimerNode* n) noexcept {
    if (n == nullptr || n->head_ == nullptr || n->wheel_ != this) return;
    PopHead(n->head_, n);
    n->wheel_ = nullptr;
    --pending_;
  }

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

  // Pop-then-fire (fire_ may Cancel/Schedule).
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

  void PumpTick() noexcept {
    ++tick_now;
    ticks.Advance(tick_now);
  }
  void PumpGameNs(uint64_t now_ns) noexcept {
    if (now_ns > game_ns_now) game_ns_now = now_ns;
    nanos.Advance(now_ns);
  }
  uint32_t Pending() const noexcept {
    return ticks.Pending() + nanos.Pending();
  }
  // True when a fresh ns reading runs behind the forward-only ns wheel
  // (rewound clock: MockReset/new match). Such deadlines fall back to a
  // per-tick poll. Compares against the wheel clock: a pump run on the
  // rewound clock must not move the detector back.
  bool ClockRewound(uint64_t now_ns) const noexcept {
    return now_ns < nanos.Now();
  }
  // Double-call is safe: each wheel unlinks only its own nodes (wheel_).
  void Cancel(TimerNode* n) noexcept {
    ticks.Cancel(n);
    nanos.Cancel(n);
  }
  bool pump_armed() const noexcept { return pump_armed_; }
  void ArmPump() noexcept { pump_armed_ = true; }
  void DisarmPump() noexcept { pump_armed_ = false; }

 private:
  bool pump_armed_ = false;
};

// Process hub (function-local static, COFF-safe). Game-thread only.
inline TimerHub& DefaultTimerHub() noexcept {
  static TimerHub hub;
  return hub;
}

}  // namespace fn
