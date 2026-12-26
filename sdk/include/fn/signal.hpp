#pragma once

// fn::Signal<T> + fn::rx::Computed<T> (plan_v3 A-08).
//
// Push/pull primitives for signals owned by one plugin: Signal stores a value
// plus a version counter and notifies up to kMaxObservers inline observers on
// change; Computed caches an evaluator result and recomputes it only when one
// of its explicit dependency versions moved (change-tick recompute).
//
// No heap, no TLS, no statics, no exceptions, no RTTI: observer storage is a
// fixed inline array of fn::InplaceFn, dependencies are raw version addresses.
// Direct and COFF builds share this header (inline/constexpr only).
//
// Difference from dota::rx::Signal: that one keeps process-global version
// tables and a heap fallback; this one keeps every byte in the instance, so
// unload drops all state with the plugin (no cross-module residue).

#include "fn/crt.hpp"
#include "fn/exec_core.hpp"
#include "fn/fn.hpp"

#include <cstdint>
#include <new>
#include <type_traits>

namespace fn {

template <typename T> class Signal;

// Wait for a Signal predicate as a GameTick sender (plan_v3 Y-06:
// `co_await sig.Until([](const T& v) { return v > 3; })`). Polls the
// predicate once per GameTick dispatch; completes with true on the first
// hold, false when the tick budget runs out. No clock, no heap, no
// observers: one re-enqueue per tick while parked.
template <typename T, typename Pred>
struct SignalUntil : exec::detail::SenderTag {
  using value_type = bool;
  using error_type = exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  const Signal<T> *sig = nullptr;
  Pred pred{};
  uint32_t timeout_ticks = 150;

  // What: build the wait (only via Signal::Until).
  // Low-level: fields, no verbs.
  // Cost: none.
  // Thread: any.
  SignalUntil(const Signal<T> *s, Pred p, uint32_t budget) noexcept(
      std::is_nothrow_move_constructible_v<Pred>)
      : sig(s), pred(std::move(p)), timeout_ticks(budget) {}

  template <typename Rcvr> struct Op {
    const Signal<T> *sig = nullptr;
    Pred pred{};
    uint32_t left = 0;
    Rcvr rcvr;

    // What: build the poll op.
    // Low-level: fields, no verbs.
    // Cost: none.
    // Thread: game.
    Op(const Signal<T> *s, Pred p, uint32_t budget, Rcvr r) noexcept(
        std::is_nothrow_move_constructible_v<Pred>)
        : sig(s), pred(std::move(p)), left(budget), rcvr(std::move(r)) {}
    Op(const Op &) = delete;
    Op &operator=(const Op &) = delete;
    Op(Op &&) = delete;
    Op &operator=(Op &&) = delete;

    // What: fast-path check, then park on GameTick.
    // Low-level: one predicate call; GameTick().Enqueue on miss.
    // Cost: O(1) + one dispatch per tick while parked.
    // Thread: game tick.
    void Start() noexcept {
      if (sig == nullptr) {
        rcvr.SetValue(false);
        return;
      }
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (rcvr.Abandoned()) {
          rcvr.SetStopped();
          return;
        }
      }
      if (pred(sig->Get())) {
        rcvr.SetValue(true);
        return;
      }
      if (left == 0) {
        rcvr.SetValue(false);
        return;
      }
      exec::GameTick().Enqueue(&Dispatch, this);
    }

    // What: GameTick re-poll: hold, budget out, or park for another tick.
    // Low-level: predicate call + counter; re-enqueue while pending.
    // Cost: O(1) per dispatch.
    // Thread: game tick.
    static void Dispatch(void *ctx) noexcept {
      auto *self = static_cast<Op *>(ctx);
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (self->rcvr.Abandoned()) {
          self->rcvr.SetStopped();
          return;
        }
      }
      if (self->sig != nullptr && self->pred(self->sig->Get())) {
        self->rcvr.SetValue(true);
        return;
      }
      if (self->left <= 1) {
        self->rcvr.SetValue(false);
        return;
      }
      --self->left;
      exec::GameTick().Enqueue(&Dispatch, self);
    }
  };

  // What: bind the wait to a receiver (rvalue sender).
  // Low-level: builds Op, no verbs.
  // Cost: none (Start parks).
  // Thread: game.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: none (Start parks).
  // Source: —
  // Since: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
    return Op<Rcvr>{sig, std::move(pred), timeout_ticks, std::move(rcvr)};
  }
  // What: bind the wait to a receiver (const access).
  // Low-level: builds Op, no verbs.
  // Cost: none (Start parks).
  // Thread: game.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: none (Start parks).
  // Source: —
  // Since: —
  template <typename Rcvr>
    requires std::is_copy_constructible_v<Pred>
  Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
    return Op<Rcvr>{sig, pred, timeout_ticks, std::move(rcvr)};
  }
};

// Observable value with a monotonic version counter (plan_v3 A-08: свои
// сигналы fn::Signal<T>). Observers are plain inline callables; instances are
// construct-in-place only (observers are not copyable, like fn::InplaceFn).
template <typename T> class Signal {
public:
  static constexpr uint8_t kMaxObservers = 8;

  // What: signal holding `initial` (version starts at 1, never 0).
  // Low-level: value copy into the instance; no verbs.
  // Cost: one T copy; no allocation, no locks.
  // Thread: create on the owning thread; instances are not synchronized.
  explicit Signal(T initial = T{}) noexcept(std::is_nothrow_copy_constructible_v<T>)
      : value_(initial) {}

  Signal(const Signal &) = delete;
  Signal &operator=(const Signal &) = delete;
  Signal(Signal &&) = delete;
  Signal &operator=(Signal &&) = delete;

  // What: current value (pull read; no dependency tracking here).
  // Low-level: direct member read; no verbs.
  // Cost: none.
  // Thread: owning thread (or any thread the owner synchronizes).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  const T &Get() const noexcept { return value_; }

  // What: current value without notifying semantics (same bytes as Get;
  // spells "I intentionally bypass observers" at the call site).
  // Low-level: direct member read; no verbs.
  // Cost: none.
  // Thread: owning thread (or any thread the owner synchronizes).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  const T &Peek() const noexcept { return value_; }

  // What: monotonic version, bumped on every accepted Set.
  // Low-level: direct member read; no verbs.
  // Cost: none.
  // Thread: owning thread (or any thread the owner synchronizes).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  uint64_t Version() const noexcept { return version_; }

  // What: registration address of the version counter for Computed deps.
  // Low-level: address of the instance counter; no verbs.
  // Cost: none.
  // Thread: owning thread (or any thread the owner synchronizes).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  const uint64_t *VersionSlot() const noexcept { return &version_; }

  // What: store a new value; equal values are a no-op (when T is == comparable)
  // and observers run only on change. Returns true when observers ran.
  // Low-level: optional == compare, move-assign, inline observer loop; no verbs.
  // Cost: O(observers); no allocation, no locks.
  // Thread: owning thread; observers run inline on the caller.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(observers); no allocation, no locks.
  // Source: —
  // Since: —
  bool Set(T next) {
    if constexpr (requires(const T &a, const T &b) { static_cast<bool>(a == b); }) {
      if (static_cast<bool>(value_ == next))
        return false;
    }
    value_ = static_cast<T &&>(next);
    ++version_;
    for (uint8_t i = 0; i < count_; ++i)
      subs_[i](value_);
    return true;
  }

  // What: add an inline observer (runs on every accepted Set). Returns false
  // when the table is full; the observer is dropped (PanicAbort in dev via
  // FN_ASSERT, silent drop in release — check the return on hot paths).
  // Low-level: placement copy of the callable into the inline table; no verbs.
  // Cost: O(1); no allocation, no locks.
  // Thread: owning thread (subscribe before publishing across threads).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  template <typename F> bool Subscribe(F &&f) {
    FN_ASSERT(count_ < kMaxObservers, "fn::Signal: observer table full");
    if (count_ >= kMaxObservers)
      return false;
    // InplaceFn is neither copyable nor assignable: replace the live empty
    // slot in place (every slot always holds exactly one live object, so the
    // implicit member destructor below destroys each slot exactly once).
    using Slot = Fn<void(const T &)>;
    subs_[count_].~Slot();
    ::new (static_cast<void *>(&subs_[count_])) Slot(static_cast<F &&>(f));
    ++count_;
    return true;
  }

  // What: awaitable wait for the predicate on the value
  // (`co_await sig.Until([](const T& v) { return v > 3; })` from a
  // dota::Task; completes with true when the predicate holds, false on
  // the tick budget). The predicate is polled on GameTick, not pushed:
  // Set() wakes observers, Until() rechecks on the next tick. The signal
  // must outlive the wait (borrow: no ownership taken).
  // Low-level: GameTick re-enqueue per tick until ready or budget out.
  // Cost: one dispatch per tick while parked; no allocation, no locks.
  // Thread: постановка — игровой тик внутри Task; тик-бюджет 150 ≈ 5 с.
  // Unit: —
  // Thread level: Game
  // Phase: постановка — игровой тик внутри Task; тик-бюджет 150 ≈ 5 с.
  // Price: Cheap — one dispatch per tick while parked; no allocation, no locks.
  // Source: —
  // Since: —
  template <typename Pred> SignalUntil<T, Pred> Until(Pred pred,
                                                      uint32_t timeout_ticks = 150) noexcept(
      std::is_nothrow_move_constructible_v<Pred>) {
    return SignalUntil<T, Pred>{this, std::move(pred), timeout_ticks};
  }

  // What: drop all observers (unload/mode-change path).
  // Low-level: destroys inline callables in place; no verbs.
  // Cost: O(observers); no allocation, no locks.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(observers); no allocation, no locks.
  // Source: —
  // Since: —
  void UnsubscribeAll() noexcept {
    using Slot = Fn<void(const T &)>;
    for (uint8_t i = 0; i < count_; ++i) {
      subs_[i].~Slot();
      ::new (static_cast<void *>(&subs_[i])) Slot();
    }
    count_ = 0;
  }

private:
  T value_{};
  uint64_t version_ = 1;
  Fn<void(const T &)> subs_[kMaxObservers]{};
  uint8_t count_ = 0;
};

namespace rx {

// Derived value recomputed only when a dependency moved (plan_v3 A-08:
// fn::rx::Computed<T>, пересчёт по тикам изменений). Dependencies are explicit
// Signal version slots registered via DependsOn; no global observer tables,
// so two Computed instances never observe each other implicitly.
template <typename T> class Computed {
public:
  static constexpr uint8_t kMaxDeps = 8;

  // What: computed holding `eval` (lazy: nothing runs until the first Get).
  // Low-level: stores the evaluator inline; no verbs.
  // Cost: one callable copy; no allocation, no locks.
  // Thread: create on the owning thread; instances are not synchronized.
  template <typename F> explicit Computed(F &&eval) : eval_(static_cast<F &&>(eval)) {}

  Computed(const Computed &) = delete;
  Computed &operator=(const Computed &) = delete;
  Computed(Computed &&) = delete;
  Computed &operator=(Computed &&) = delete;

  // What: register a Signal dependency (chainable). Extra slots past
  // kMaxDeps trip FN_ASSERT in dev and are ignored in release.
  // Low-level: records the signal version address; no verbs, no evaluation.
  // Cost: O(1); no allocation, no locks.
  // Thread: owning thread (register before first Get).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  template <typename U> Computed &DependsOn(const Signal<U> &sig) noexcept {
    FN_ASSERT(ndeps_ < kMaxDeps, "fn::rx::Computed: dependency table full");
    if (ndeps_ < kMaxDeps) {
      deps_[ndeps_] = sig.VersionSlot();
      seen_[ndeps_] = *sig.VersionSlot();
      ++ndeps_;
    }
    return *this;
  }

  // What: cached value, recomputed when any dependency version moved since
  // the last evaluation (first Get always evaluates).
  // Low-level: version compares, then one evaluator call on drift; no verbs.
  // Cost: O(deps) when clean; evaluator cost on drift; no locks.
  // Thread: owning thread; evaluation runs inline on the caller.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(deps) when clean; evaluator cost on drift; no locks.
  // Source: —
  // Since: —
  const T &Get() const {
    if (!has_) {
      cached_ = eval_();
      for (uint8_t i = 0; i < ndeps_; ++i)
        seen_[i] = *deps_[i];
      has_ = true;
    } else {
      for (uint8_t i = 0; i < ndeps_; ++i) {
        if (*deps_[i] != seen_[i]) {
          cached_ = eval_();
          for (uint8_t j = 0; j < ndeps_; ++j)
            seen_[j] = *deps_[j];
          break;
        }
      }
    }
    return cached_;
  }

  // What: forget the cache (forces re-evaluation on the next Get).
  // Low-level: clears the evaluated flag; no verbs.
  // Cost: none.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  void Invalidate() noexcept { has_ = false; }

private:
  Fn<T()> eval_;
  const uint64_t *deps_[kMaxDeps]{};
  mutable uint64_t seen_[kMaxDeps]{};
  uint8_t ndeps_ = 0;
  mutable T cached_{};
  mutable bool has_ = false;
};

} // namespace rx

} // namespace fn
