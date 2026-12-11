#pragma once

// fn::TimerWheel — hierarchical timing wheel (SAM-112; notes: docs/fn_runtime.md).
//
// O(1) Schedule/Cancel; per-tick cost is O(fired + levels), never O(waiting).
// Stamps are plain uint64_t in caller-chosen units (game ticks for logic,
// milliseconds of game time for waits); the clock is supplied by the caller,
// so the wheel needs no host verbs, no heap, no TLS, no atomics and no CRT:
// every method runs on the thread that pumps the tick (game thread).
// Nodes are intrusive (they live in the awaiter's op-state); Cancel unlinks
// in O(1). Timers sharing a stamp fire in insertion order (FIFO per slot,
// order-preserving cascade). Timers past the top-level horizon wait in an
// overflow list and are pulled in on wrap. Same-stamp order is insertion
// order; sub-stamp precision is the caller's unit (1 tick / 1 ms — a per-ns
// loop would cost 5e8 steps per 0.5 s jump and break the O(fired) tick).

#include <cstdint>

namespace fn {

struct TimerNode {
  TimerNode* next_ = nullptr;
  TimerNode* prev_ = nullptr;
  TimerNode** head_ = nullptr;  // slot/overflow link owning this node; null = unlinked
  uint64_t at_ = 0;
  void* ctx_ = nullptr;
  void (*fire_)(void* ctx) noexcept = nullptr;
};

template <unsigned Levels = 4u, unsigned Bits = 6u>
class TimerWheel {
 public:
  static constexpr unsigned kLevels = Levels;
  static constexpr unsigned kBits = Bits;
  static constexpr unsigned kSlots = 1u << Bits;
  static constexpr uint64_t kHorizon = uint64_t{1} << (Levels * Bits);

  static_assert(Levels >= 1 && Levels <= 8, "fn::TimerWheel: 1..8 levels");
  static_assert(Bits >= 2 && Bits <= 8, "fn::TimerWheel: 2..8 bits per level");

  constexpr TimerWheel() noexcept = default;
  TimerWheel(const TimerWheel&) = delete;
  TimerWheel& operator=(const TimerWheel&) = delete;

  uint64_t Now() const noexcept { return now_; }
  uint32_t Pending() const noexcept { return pending_; }
  bool Empty() const noexcept { return pending_ == 0; }
  // Node visits (cascade moves + fired pops), not time: the tick cost is
  // proportional to fired timers, asserted by unit tests, not wall time.
  uint64_t Visited() const noexcept { return visited_; }
  void ResetStats() noexcept { visited_ = 0; }

  static bool IsLinked(const TimerNode* n) noexcept {
    return n != nullptr && n->head_ != nullptr;
  }

  // Arm (or re-arm) a node for stamp `at`. Unlinks a linked node first, so
  // re-arming is safe. Stamps at/before now fire on the next Advance.
  void Schedule(TimerNode* n, uint64_t at, void* ctx,
                void (*fire)(void*) noexcept) noexcept {
    if (n == nullptr || fire == nullptr) return;
    Unlink(n);
    n->at_ = at <= now_ ? now_ + 1 : at;
    n->ctx_ = ctx;
    n->fire_ = fire;
    Place(n);
    ++pending_;
  }

  // O(1) detach; safe on unlinked nodes.
  void Cancel(TimerNode* n) noexcept { Unlink(n); }

  // Move the clock to `now` (never backwards: clamped) and fire due timers
  // one-shot via their fire(ctx). Returns the fired count.
  uint32_t Advance(uint64_t now) noexcept {
    uint32_t fired = 0;
    while (now_ < now) {
      const uint64_t cur = ++now_;
      const unsigned i0 = static_cast<unsigned>(cur & kMask);
      if (i0 == 0) Cascade(1, cur);
      fired += FireSlot(&slots_[0][i0]);
      if ((cur & (kHorizon - 1u)) == 0) fired += PullOverflow();
    }
    return fired;
  }

 private:
  static constexpr uint64_t kMask = kSlots - 1u;

  static void Link(TimerNode** head, TimerNode* n) noexcept {
    n->head_ = head;
    if (*head == nullptr) {  // empty slot: single-node ring (tail == head)
      n->next_ = n->prev_ = n;
      *head = n;
      return;
    }
    TimerNode* tail = (*head)->prev_;  // append after tail: FIFO per slot
    n->next_ = *head;
    n->prev_ = tail;
    tail->next_ = n;
    (*head)->prev_ = n;
  }

  void Unlink(TimerNode* n) noexcept {
    if (n == nullptr || n->head_ == nullptr) return;
    if (n->next_ == n) {
      *n->head_ = nullptr;
    } else {
      n->prev_->next_ = n->next_;
      n->next_->prev_ = n->prev_;
      if (*n->head_ == n) *n->head_ = n->next_;
    }
    n->next_ = nullptr;
    n->prev_ = nullptr;
    n->head_ = nullptr;
    --pending_;
  }

  // Link by stamp distance; caller counted pending_. d >= 1 by Schedule clamp.
  void Place(TimerNode* n) noexcept {
    const uint64_t d = n->at_ - now_;
    if (d >= kHorizon) {
      Link(&overflow_, n);
      return;
    }
    unsigned lvl = 0;
    while (lvl + 1 < Levels && d >= (uint64_t{1} << ((lvl + 1) * Bits))) ++lvl;
    Link(&slots_[lvl][(n->at_ >> (lvl * Bits)) & kMask], n);
  }

  void Cascade(unsigned lvl, uint64_t cur) noexcept {
    const unsigned idx = static_cast<unsigned>((cur >> (lvl * Bits)) & kMask);
    if (idx == 0 && lvl + 1 < Levels) Cascade(lvl + 1, cur);
    TimerNode* h = slots_[lvl][idx];
    slots_[lvl][idx] = nullptr;
    if (h == nullptr) return;
    h->prev_->next_ = nullptr;  // break ring into a linear chain
    for (TimerNode* n = h; n != nullptr;) {
      TimerNode* nx = n->next_;
      n->next_ = nullptr;
      n->prev_ = nullptr;
      n->head_ = nullptr;
      ++visited_;
      Place(n);
      n = nx;
    }
  }

  uint32_t FireSlot(TimerNode** slot) noexcept {
    TimerNode* h = *slot;
    *slot = nullptr;
    if (h == nullptr) return 0;
    h->prev_->next_ = nullptr;  // linearize; fire_ may Schedule other nodes
    uint32_t fired = 0;
    for (TimerNode* n = h; n != nullptr;) {
      TimerNode* nx = n->next_;
      n->next_ = nullptr;
      n->prev_ = nullptr;
      n->head_ = nullptr;
      --pending_;
      ++visited_;
      ++fired;
      if (n->fire_ != nullptr) n->fire_(n->ctx_);
      n = nx;
    }
    return fired;
  }

  uint32_t PullOverflow() noexcept {
    TimerNode* h = overflow_;
    overflow_ = nullptr;
    if (h == nullptr) return 0;
    h->prev_->next_ = nullptr;
    uint32_t fired = 0;
    for (TimerNode* n = h; n != nullptr;) {
      TimerNode* nx = n->next_;
      n->next_ = nullptr;
      n->prev_ = nullptr;
      n->head_ = nullptr;
      ++visited_;
      if (n->at_ <= now_) {  // jumped past it: fire, never miss
        --pending_;
        ++fired;
        if (n->fire_ != nullptr) n->fire_(n->ctx_);
      } else {
        Place(n);
      }
      n = nx;
    }
    return fired;
  }

  TimerNode* slots_[Levels][kSlots]{};
  TimerNode* overflow_ = nullptr;
  uint64_t now_ = 0;
  uint32_t pending_ = 0;
  uint64_t visited_ = 0;
};

}  // namespace fn
