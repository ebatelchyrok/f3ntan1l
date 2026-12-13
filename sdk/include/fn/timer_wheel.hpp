#pragma once

// fn::TimerWheel — hierarchical timing wheel (SAM-112; §7.6). O(1)
// Schedule/Cancel; per-tick cost O(fired + levels). Stamps are caller units
// (ticks or ns); intrusive nodes, FIFO per stamp; beyond-horizon timers wait
// for wrap. Game-thread only; Advance is not reentrant from fire_.

#include <cstdint>

namespace fn {

struct TimerNode {
  TimerNode* next_ = nullptr;
  TimerNode* prev_ = nullptr;
  TimerNode** head_ = nullptr;  // owning slot; null = unlinked
  uint64_t at_ = 0;
  uint64_t seq_ = 0;  // FIFO key for equal at_
  void* ctx_ = nullptr;
  void (*fire_)(void* ctx) noexcept = nullptr;
};

// Depth Levels of 1<<Bits slots; MaxPending quota fails Schedule closed (no heap).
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

  // Arm (re-arms linked nodes); false = rejected (null/quota).
  bool Schedule(TimerNode* n, uint64_t at, void* ctx,
                void (*fire)(void*) noexcept) noexcept {
    if (n == nullptr || fire == nullptr) return false;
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

  // Advance to `now` (ignores backward jumps); fire due timers in O(levels +
  // moved + fired): only slots in (old now, now] are touched, heads re-read
  // so fire_ may Cancel/Schedule other nodes.
  uint32_t Advance(uint64_t now) noexcept {
    if (now <= now_) return 0;
    const uint64_t from = now_;
    now_ = now;
    TimerNode* due = nullptr;
    DrainChain(Detach(overflow_), &due);
    for (unsigned lvl = Levels - 1; lvl >= 1; --lvl) {
      CascadeRange(lvl, from, now, &due);
      if (lvl == 1) break;  // unsigned: stop before wrap (skips Levels==1 too)
    }
    uint32_t fired = FireRing(&due, false, 0);
    fired += SweepDue(from, now);
    return fired;
  }

 private:
  static constexpr uint64_t kMask = kSlots - 1u;

  // Insert by seq_: cascaded nodes predate slot occupants, so FIFO holds.
  static void MergeBySeq(TimerNode** head, TimerNode* n) noexcept {
    n->head_ = head;
    if (*head == nullptr) {
      n->next_ = n->prev_ = n;
      *head = n;
      return;
    }
    TimerNode* tail = (*head)->prev_;
    if (tail->seq_ <= n->seq_) {
      n->next_ = *head;
      n->prev_ = tail;
      tail->next_ = n;
      (*head)->prev_ = n;
      return;
    }
    TimerNode* cur = *head;
    do {
      if (n->seq_ < cur->seq_) {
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
    if (n == nullptr || n->head_ == nullptr) return;
    PopHead(n->head_, n);
    --pending_;
  }

  void Place(TimerNode* n) noexcept {
    const uint64_t d = n->at_ - now_;
    if (d >= kHorizon) {
      MergeBySeq(&overflow_, n);
      return;
    }
    unsigned lvl = 0;
    while (lvl + 1 < Levels && d >= (uint64_t{1} << ((lvl + 1) * Bits))) ++lvl;
    MergeBySeq(&slots_[lvl][(n->at_ >> (lvl * Bits)) & kMask], n);
  }

  // Redistribute a detached chain (no fire_ runs here): due nodes to due, rest re-placed.
  void DrainChain(TimerNode* h, TimerNode** due) noexcept {
    for (TimerNode* n = h; n != nullptr;) {
      TimerNode* nx = n->next_;
      n->next_ = nullptr;
      n->prev_ = nullptr;
      n->head_ = nullptr;
      ++visited_;
      if (n->at_ <= now_)
        MergeBySeq(due, n);
      else
        Place(n);
      n = nx;
    }
  }

  // Cascade level slots intersecting (from, now]; a full wrap cascades every slot.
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

  // Pop-then-fire from a live head, re-read each round (fire_ may re-arm
  // others); level-0 slots fire only their own at_, re-armed heads stay parked.
  uint32_t FireRing(TimerNode** slot, bool gated, uint64_t gate_at) noexcept {
    if (*slot == nullptr) return 0;
    if (gated) gate_at = (*slot)->at_;
    uint32_t fired = 0;
    for (;;) {
      TimerNode* n = *slot;
      if (n == nullptr || (gated && n->at_ != gate_at)) break;
      PopHead(slot, n);
      --pending_;
      ++visited_;
      ++fired;
      if (n->fire_ != nullptr) n->fire_(n->ctx_);
    }
    return fired;
  }

  uint32_t SweepDue(uint64_t from, uint64_t now) noexcept {
    const unsigned fb = static_cast<unsigned>(from & kMask);
    const unsigned nb = static_cast<unsigned>(now & kMask);
    const uint64_t count =
        now - from >= kSlots ? kSlots : (nb - fb + kSlots) % kSlots;
    uint32_t fired = 0;
    for (uint64_t k = 0; k < count; ++k)
      fired += FireRing(
          &slots_[0][static_cast<unsigned>((fb + 1 + k) & kMask)], true, 0);
    return fired;
  }

  TimerNode* slots_[Levels][kSlots]{};
  TimerNode* overflow_ = nullptr;
  uint64_t now_ = 0;
  uint32_t pending_ = 0;
  uint64_t visited_ = 0;
  uint64_t next_seq_ = 0;
};

// Tick scale: deterministic, for logic (SAM-112 §2.6, first scale).
using TickWheel = TimerWheel<4u, 6u>;
// Nanosecond scale: clock time, for deadlines (second scale, Jobs_NowNs).
using NanosWheel = TimerWheel<4u, 8u>;

}  // namespace fn
