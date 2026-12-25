#pragma once

// Algorithms over fn::exec core senders (SAM-103 split; docs: docs/fn_runtime.md §7).
#include "fn/exec_core.hpp"

#include "fn/parallel.hpp"
#include "fn/stop_token.hpp"
#include "fn/variant.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <emmintrin.h>
#include <new>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fn::exec {
// Bulk/WhenAll senders live in detail like the rest of the machinery: the
// factories below name them as detail::, and every unqualified helper here
// (Env, WireErrorOrExec, SenderTag, ...) is a detail member (exec_core.hpp).
namespace detail {
// Forward: operation types name their senders before the senders are
// defined. MSVC resolves the dependent alias at definition time, not at
// instantiation (C2653 without a prior declaration); other toolchains
// accept the use-before-definition, so this changes nothing for them.
template <typename S1, typename S2>
struct WhenAllSender;
template <typename... Ss>
struct WhenAnySenderN;
// ==================== 5. Bulk Sender ====================
template <typename Fn, typename Rcvr, typename ErrT>
struct BulkState {
    using error_type = ErrT;  // §1: the child wire E this adapter propagates

    size_t count;
    size_t min_batch;
    Fn     fn;
    Rcvr   rcvr;
    Env    env{};
};

template <typename StateT, typename ChildVal>
struct BulkReceiver {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    template <typename V>
    void SetValue(V&& v) noexcept {
        if (RedirectValueEntry(state)) return;
        ChildVal val(std::forward<V>(v));
        if constexpr (std::is_invocable_v<decltype(state->fn)&, size_t, ChildVal&>) {
            ::fn::par::ForIndex(state->count, state->min_batch, [self = state, &val](size_t i) noexcept {
                self->fn(i, val);
            });
        } else {
            static_assert(std::is_invocable_v<decltype(state->fn)&, size_t>,
                          "fn::exec::Bulk callable must accept (size_t) or (size_t, Value&)");
            ::fn::par::ForIndex(state->count, state->min_batch, state->fn);
        }
        state->rcvr.SetValue(std::move(val));
    }

    void SetError(typename StateT::error_type e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetStopped();
    }
};

template <typename StateT>
struct BulkReceiver<StateT, void> {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    void SetValue() noexcept {
        if (RedirectValueEntry(state)) return;
        static_assert(std::is_invocable_v<decltype(state->fn)&, size_t>,
                      "fn::exec::Bulk callable must accept (size_t) for void sender");
        ::fn::par::ForIndex(state->count, state->min_batch, state->fn);
        state->rcvr.SetValue();
    }

    void SetError(typename StateT::error_type e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetStopped();
    }
};

template <typename Child, typename Fn, typename Rcvr>
struct BulkOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = BulkState<Fn, Rcvr, ErrT>;
    using RcvrT    = BulkReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename F, typename R>
    BulkOp(C&& c, size_t cnt, size_t min_b, F&& f, R&& r) noexcept
        : BulkOp(std::forward<C>(c), cnt, min_b, std::forward<F>(f),
                 std::forward<R>(r), SeedEnv(r)) {}

    template <typename C, typename F, typename R>
    BulkOp(C&& c, size_t cnt, size_t min_b, F&& f, R&& r,
           const Env& e) noexcept
        : state{cnt, min_b, std::forward<F>(f), std::forward<R>(r), e},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    BulkOp(const BulkOp&) = delete;
    BulkOp& operator=(const BulkOp&) = delete;
    BulkOp(BulkOp&&) = delete;
    BulkOp& operator=(BulkOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Child, typename Fn>
struct BulkSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    // Bulk runs author code per index: never implicitly idempotent.
    static constexpr bool kIsIdempotent = false;

    Child  child;
    size_t count;
    size_t min_batch;
    Fn     fn;

    template <typename Rcvr>
    BulkOp<Child&&, Fn, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return BulkOp<Child&&, Fn, Rcvr>(std::move(child), count, min_batch, std::move(fn), std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Fn>)
    BulkOp<const Child&, Fn, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return BulkOp<const Child&, Fn, Rcvr>(child, count, min_batch, fn, std::move(rcvr));
    }
};

template <typename Fn>
struct BulkClosure : ClosureTag {
    size_t count;
    size_t min_batch;
    Fn     fn;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return BulkSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s), count, min_batch, std::move(fn)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Fn>)
    constexpr auto operator()(Sender&& s) const& {
        return BulkSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s), count, min_batch, fn};
    }
};

// ==================== 6. WhenAll Sender ====================
template <typename R1, typename R2>
consteval auto DeduceWhenAllValueType() noexcept {
    if constexpr (std::is_void_v<R1> && std::is_void_v<R2>) {
        return std::type_identity<void>{};
    } else if constexpr (!std::is_void_v<R1> && std::is_void_v<R2>) {
        return std::type_identity<R1>{};
    } else if constexpr (std::is_void_v<R1> && !std::is_void_v<R2>) {
        return std::type_identity<R2>{};
    } else {
        return std::type_identity<::fn::Tuple<R1, R2>>{};
    }
}

// N-ary WhenAll shape (contracts: docs/fn_runtime.md §7).
template <typename... Ss>
inline constexpr size_t NonVoidArmCount =
    ((std::is_void_v<typename std::remove_cvref_t<Ss>::value_type> ? 0u
                                                                   : 1u) +
     ... + 0u);

template <typename R1, typename R2, typename Rcvr, typename ErrT>
struct WhenAllState {
    using error_type = ErrT;  // §1: the common arm wire E (asserted at Sender)

    Rcvr                  rcvr;
    Env                   env{};
    std::atomic<uint32_t> remaining{2};
    std::atomic<bool>     has_error{false};
    std::atomic<bool>     has_stopped{false};
    ErrT                  err{};
    ValueSlot<R1>         slot0{};
    ValueSlot<R2>         slot1{};

    void FinishOne() noexcept {
        if (remaining.fetch_sub(1u, std::memory_order_acq_rel) == 1u) {
            if (IsStopRequested(env) || has_stopped.load(std::memory_order_acquire)) {
                rcvr.SetStopped();
            } else if (has_error.load(std::memory_order_acquire)) {
                rcvr.SetError(err);
            } else {
                if constexpr (std::is_void_v<R1> && std::is_void_v<R2>) {
                    rcvr.SetValue();
                } else if constexpr (!std::is_void_v<R1> && std::is_void_v<R2>) {
                    rcvr.SetValue(slot0.Take());
                } else if constexpr (std::is_void_v<R1> && !std::is_void_v<R2>) {
                    rcvr.SetValue(slot1.Take());
                } else {
                    rcvr.SetValue(::fn::Tuple<R1, R2>{slot0.Take(), slot1.Take()});
                }
            }
        }
    }
};

// Join receivers must stay exactly-once: a redirect sets the outcome flag
// and lets FinishOne deliver once, instead of delivering eagerly.
template <typename StateT>
inline bool WhenAllNoteStop(StateT* state) noexcept {
    if (IsStopRequested(state->env)) {
        state->has_stopped.store(true, std::memory_order_release);
        return true;
    }
    return false;
}

template <typename StateT>
inline bool WhenAllNoteExpiry(StateT* state) noexcept {
    if (IsExpired(state->env)) {
        if (!state->has_error.exchange(true, std::memory_order_acq_rel)) {
            state->err = ToWireError<typename StateT::error_type>(
                ExecError::DeadlineExceeded);
        }
        return true;
    }
    return false;
}

template <typename StateT, typename ValT, size_t Idx>
struct WhenAllReceiver {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    template <typename U>
    void SetValue(U&& v) noexcept {
        if (!WhenAllNoteStop(state) && !WhenAllNoteExpiry(state)) {
            if constexpr (Idx == 0) state->slot0.Emplace(std::forward<U>(v));
            else state->slot1.Emplace(std::forward<U>(v));
        }
        state->FinishOne();
    }

    void SetError(typename StateT::error_type e) noexcept {
        if (!WhenAllNoteStop(state)) {
            if (!state->has_error.exchange(true, std::memory_order_acq_rel)) {
                state->err = e;
            }
        }
        state->FinishOne();
    }

    void SetStopped() noexcept {
        if (!WhenAllNoteStop(state)) {
            state->has_stopped.store(true, std::memory_order_release);
        }
        state->FinishOne();
    }
};

template <typename StateT, size_t Idx>
struct WhenAllReceiver<StateT, void, Idx> {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    void SetValue() noexcept {
        if (!WhenAllNoteStop(state)) {
            (void)WhenAllNoteExpiry(state);
        }
        state->FinishOne();
    }

    void SetError(typename StateT::error_type e) noexcept {
        if (!WhenAllNoteStop(state)) {
            if (!state->has_error.exchange(true, std::memory_order_acq_rel)) {
                state->err = e;
            }
        }
        state->FinishOne();
    }

    void SetStopped() noexcept {
        if (!WhenAllNoteStop(state)) {
            state->has_stopped.store(true, std::memory_order_release);
        }
        state->FinishOne();
    }
};

template <typename S1, typename S2>
struct WhenAllSender;

template <typename S1, typename S2, typename Rcvr>
struct WhenAllOp {
    using R1     = typename std::remove_cvref_t<S1>::value_type;
    using R2     = typename std::remove_cvref_t<S2>::value_type;
    using ErrT   = typename WhenAllSender<std::remove_cvref_t<S1>,
                                          std::remove_cvref_t<S2>>::error_type;
    using StateT = WhenAllState<R1, R2, Rcvr, ErrT>;
    using Rcvr0  = WhenAllReceiver<StateT, R1, 0>;
    using Rcvr1  = WhenAllReceiver<StateT, R2, 1>;
    using Op1T   = decltype(std::declval<S1>().Connect(std::declval<Rcvr0>()));
    using Op2T   = decltype(std::declval<S2>().Connect(std::declval<Rcvr1>()));

    StateT state;
    Op1T   op1;
    Op2T   op2;

    // Env is seeded before the child Connects: each arm snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename A, typename B, typename R>
    WhenAllOp(A&& a, B&& b, R&& r) noexcept
        : WhenAllOp(std::forward<A>(a), std::forward<B>(b), std::forward<R>(r),
                    SeedEnv(r)) {}

    template <typename A, typename B, typename R>
    WhenAllOp(A&& a, B&& b, R&& r, const Env& e) noexcept
        : state{std::forward<R>(r), e},
          op1(std::forward<A>(a).Connect(Rcvr0{&state})),
          op2(std::forward<B>(b).Connect(Rcvr1{&state})) {}

    WhenAllOp(const WhenAllOp&) = delete;
    WhenAllOp& operator=(const WhenAllOp&) = delete;
    WhenAllOp(WhenAllOp&&) = delete;
    WhenAllOp& operator=(WhenAllOp&&) = delete;

    void Start() noexcept {
        op1.Start();
        op2.Start();
    }
};

template <typename S1, typename S2>
struct WhenAllSender : SenderTag {
    using R1         = typename S1::value_type;
    using R2         = typename S2::value_type;
    using value_type = typename decltype(DeduceWhenAllValueType<R1, R2>())::type;
    // §1: joined arms share one wire E (a mismatch is a compile error —
    // never a silent collapse); the N-ary factory folds this 2-ary sender.
    static_assert(std::is_same_v<typename WireErrorOrExec<S1>::type,
                                 typename WireErrorOrExec<S2>::type>,
                  "fn::exec::when_all arms must share one wire error type "
                  "(sender<T, E>): map arm errors to a common E first");
    using error_type = typename WireErrorOrExec<S1>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<S1>::kNeedsMainTick ||
        std::remove_cvref_t<S2>::kNeedsMainTick;
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<S1>>::value &&
        SenderIsIdempotent<std::remove_cvref_t<S2>>::value;

    S1 s1;
    S2 s2;

    template <typename Rcvr>
    WhenAllOp<S1&&, S2&&, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return WhenAllOp<S1&&, S2&&, Rcvr>(std::move(s1), std::move(s2), std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<S1> && std::is_copy_constructible_v<S2>)
    WhenAllOp<const S1&, const S2&, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return WhenAllOp<const S1&, const S2&, Rcvr>(s1, s2, std::move(rcvr));
    }
};


} // namespace detail

// Bulk/WhenAll factories (moved from the shared factory block).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Fn>
constexpr auto Bulk(size_t count, size_t min_batch, Fn&& fn) noexcept {
    return detail::BulkClosure<std::decay_t<Fn>>{{}, count, min_batch, std::forward<Fn>(fn)};
}

template <typename Fn>
requires (!std::is_integral_v<std::remove_cvref_t<Fn>>)
constexpr auto Bulk(size_t count, Fn&& fn) noexcept {
    return detail::BulkClosure<std::decay_t<Fn>>{
        {}, count, ::fn::par::kDefaultMinBatch, std::forward<Fn>(fn)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Sender, typename Fn>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto Bulk(Sender&& s, size_t count, size_t min_batch, Fn&& fn) noexcept {
    return detail::BulkSender<std::decay_t<Sender>, std::decay_t<Fn>>{
        {}, std::forward<Sender>(s), count, min_batch, std::forward<Fn>(fn)};
}

template <typename Sender, typename Fn>
requires (detail::IsSender<std::remove_cvref_t<Sender>> &&
          !std::is_integral_v<std::remove_cvref_t<Fn>>)
constexpr auto Bulk(Sender&& s, size_t count, Fn&& fn) noexcept {
    return detail::BulkSender<std::decay_t<Sender>, std::decay_t<Fn>>{
        {}, std::forward<Sender>(s), count, ::fn::par::kDefaultMinBatch, std::forward<Fn>(fn)};
}

template <typename S1, typename S2>
requires (detail::IsSender<std::remove_cvref_t<S1>> && detail::IsSender<std::remove_cvref_t<S2>>)
constexpr auto WhenAll(S1&& s1, S2&& s2) noexcept {
    return detail::WhenAllSender<std::decay_t<S1>, std::decay_t<S2>>{
        {}, std::forward<S1>(s1), std::forward<S2>(s2)};
}

namespace detail {
// Raw left fold over the 2-ary sender (flattening: docs/fn_runtime.md §7).
template <typename A, typename B>
constexpr auto WhenAllRaw(A&& a, B&& b) noexcept {
    return WhenAll(std::forward<A>(a), std::forward<B>(b));
}

template <typename A, typename B, typename C, typename... Rest>
constexpr auto WhenAllRaw(A&& a, B&& b, C&& c, Rest&&... rest) noexcept {
    return WhenAllRaw(WhenAll(std::forward<A>(a), std::forward<B>(b)),
                      std::forward<C>(c), std::forward<Rest>(rest)...);
}
} // namespace detail

template <typename S1, typename S2, typename... Rest>
requires (detail::IsSender<std::remove_cvref_t<S1>> &&
          detail::IsSender<std::remove_cvref_t<S2>> &&
          (detail::IsSender<std::remove_cvref_t<Rest>> && ...) &&
          (sizeof...(Rest) > 0))
constexpr auto WhenAll(S1&& s1, S2&& s2, Rest&&... rest) noexcept {
    static_assert(detail::NonVoidArmCount<S1, S2, Rest...> <= 8,
                  "fn::exec::WhenAll holds at most 8 non-void senders "
                  "(fn::Tuple capacity, same as Just/Zip)");
    return Then(detail::WhenAllRaw(std::forward<S1>(s1),
                                   std::forward<S2>(s2),
                                   std::forward<Rest>(rest)...),
                detail::WhenAllFlattenLeft{});
}

// Stop-token adapter (moved from the section 12 factory row).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr auto WithStop(::fn::StopToken tok) noexcept {
    return detail::WithEnvClosure<detail::StopSetter>{{}, detail::StopSetter{tok}};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto WithStop(Sender&& s, ::fn::StopToken tok) noexcept {
    return std::forward<Sender>(s) | WithStop(tok);
}


namespace detail {

// ==================== 13. Timeout / Retry / AsIdempotent ====================
// Timeout / retry / idempotence verbs (contracts: docs/fn_runtime.md §7).
template <typename StateT, typename ChildVal>
struct TimeoutReceiver {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    template <typename U>
    void SetValue(U&& v) noexcept {
        if (RedirectValueEntry(state)) return;
        if constexpr (std::is_void_v<ChildVal>) {
            state->rcvr.SetValue();
        } else {
            state->rcvr.SetValue(std::forward<U>(v));
        }
    }

    void SetValue() noexcept requires std::is_void_v<ChildVal> {
        if (RedirectValueEntry(state)) return;
        state->rcvr.SetValue();
    }

    void SetError(typename StateT::error_type e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetStopped();
    }
};

template <typename Child, typename Rcvr>
struct TimeoutOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = WithEnvState<Rcvr, ErrT>;
    using RcvrT    = TimeoutReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // The deadline is folded into the seeded env BEFORE the child Connect:
    // the child snapshots it in its own ctor (round-2).
    static Env SeedEnv(const Rcvr& r, double sec) noexcept {
        Env e = GetEnvOf(r);
        if (sec >= 0.0) {
            const double now = ExecNowSec();
            const double abs = now >= 0.0 ? now + sec : -1.0;
            if (abs >= 0.0 &&
                (e.deadline_sec < 0.0 || abs < e.deadline_sec)) {
                e.deadline_sec = abs;
            }
        }
        return e;
    }

    template <typename C, typename R>
    TimeoutOp(C&& c, double sec, R&& r) noexcept
        : TimeoutOp(std::forward<C>(c), sec, std::forward<R>(r),
                    SeedEnv(r, sec)) {}

    template <typename C, typename R>
    TimeoutOp(C&& c, double, R&& r, const Env& e) noexcept
        : state{e, std::forward<R>(r)},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    TimeoutOp(const TimeoutOp&) = delete;
    TimeoutOp& operator=(const TimeoutOp&) = delete;
    TimeoutOp(TimeoutOp&&) = delete;
    TimeoutOp& operator=(TimeoutOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Child>
struct TimeoutSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<Child>>::value;
    Child  child;
    double seconds = -1.0;

    template <typename Rcvr>
    TimeoutOp<Child&&, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return TimeoutOp<Child&&, Rcvr>(std::move(child), seconds, std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child>)
    TimeoutOp<const Child&, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return TimeoutOp<const Child&, Rcvr>(child, seconds, std::move(rcvr));
    }
};

struct RetryPolicy {
    uint8_t max_attempts = 3;  // total tries, clamped to >= 1 at Start
};

// retry(policy): re-subscribes to a copy of the child (contract: docs/fn_runtime.md §7).
template <typename OpT>
struct RetryReceiver {
    OpT* op;

    const Env& GetEnv() const noexcept { return op->env; }

    template <typename U>
    void SetValue(U&& v) noexcept {
        if (RedirectValueEntry(op)) return;
        op->rcvr.SetValue(std::forward<U>(v));
    }

    void SetValue() noexcept {
        if (RedirectValueEntry(op)) return;
        op->rcvr.SetValue();
    }

    void SetError(typename OpT::error_type e) noexcept {
        OpT* const self = op;
        if (IsStopRequested(self->env)) {
            self->rcvr.SetStopped();
            return;
        }
        if (self->left > 1 && !IsExpired(self->env)) {
            --self->left;
            if (self->in_start) {
                // Synchronous completion inside RetryOp::Start: record the
                // retry and unwind. Start's loop re-subscribes after this
                // op's Start has returned, so no slot is destroyed while its
                // own Start frame (or its grandparent's) is still on stack.
                self->retry_pending = true;
                return;
            }
            self->Reconnect();
            self->slots[self->cur].Ptr()->Start();
            return;
        }
        self->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(op)) return;
        op->rcvr.SetStopped();
    }
};

template <typename Child, typename Rcvr>
struct RetryOp {
    // §1: the retry loop replays the child, so the op speaks the child wire E.
    using error_type = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using RcvrT    = RetryReceiver<RetryOp>;
    using ChildOpT = decltype(std::declval<const Child&>().Connect(
        std::declval<RcvrT>()));

    RetryPolicy pol{};
    uint8_t     left = 1;
    uint8_t     cur  = 0;
    bool        in_start     = false;  // Start loop owns re-subscription
    bool        retry_pending = false;  // sync SetError asked for one more try
    Child       child;
    Rcvr        rcvr;
    Env         env{};
    ValueSlot<ChildOpT> slots[2]{};

    template <typename C, typename P, typename R>
    RetryOp(C&& c, P&& p, R&& r) noexcept
        : pol(std::forward<P>(p)), child(std::forward<C>(c)),
          rcvr(std::forward<R>(r)) {
        env = GetEnvOf(rcvr);
    }

    RetryOp(const RetryOp&) = delete;
    RetryOp& operator=(const RetryOp&) = delete;
    RetryOp(RetryOp&&) = delete;
    RetryOp& operator=(RetryOp&&) = delete;

    void Reconnect() noexcept {
        cur ^= 1u;
        slots[cur].EmplaceFrom([&]() noexcept { return static_cast<const Child&>(child).Connect(RcvrT{this}); });
    }

    void Start() noexcept {
        left = pol.max_attempts < 1u ? 1u : pol.max_attempts;
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        if (IsExpired(env)) {
            rcvr.SetError(ToWireError<error_type>(ExecError::DeadlineExceeded));
            return;
        }
        cur      = 0;
        in_start = true;
        slots[0].EmplaceFrom([&]() noexcept { return static_cast<const Child&>(child).Connect(RcvrT{this}); });
        for (;;) {
            retry_pending = false;
            slots[cur].Ptr()->Start();
            if (!retry_pending) break;
            // The just-finished attempt returned synchronously: its Start
            // frame is gone, so the slot can be recycled. Alternate slots
            // to keep the async path (Reconnect from a late completion)
            // symmetric with the sync loop.
            slots[cur].Reset();
            cur ^= 1u;
            slots[cur].EmplaceFrom([&]() noexcept { return static_cast<const Child&>(child).Connect(RcvrT{this}); });
        }
        in_start = false;
    }
};

template <typename Child>
struct RetrySender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    // Retrying an idempotent chain keeps it idempotent.
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<Child>>::value;
    Child       child;
    RetryPolicy pol{};

    template <typename Rcvr>
    auto Connect(Rcvr rcvr) && noexcept {
        static_assert(std::is_copy_constructible_v<Child>,
                      "fn::exec::retry needs a copy-connectable sender");
        static_assert(SenderIsIdempotent<std::remove_cvref_t<Child>>::value,
                      "fn::exec::retry is only for idempotent senders: wrap "
                      "verified side-effect-free chains with as_idempotent()");
        return RetryOp<Child&&, Rcvr>(std::move(child), pol, std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child>)
    auto Connect(Rcvr rcvr) const& noexcept {
        static_assert(SenderIsIdempotent<std::remove_cvref_t<Child>>::value,
                      "fn::exec::retry is only for idempotent senders: wrap "
                      "verified side-effect-free chains with as_idempotent()");
        return RetryOp<const Child&, Rcvr>(child, pol, std::move(rcvr));
    }
};

// as_idempotent: explicit author assertion that a chain is safe to re-run.
// Zero runtime effect — only flips the trait retry() requires.
// Low-level equivalent: nothing; same chain, author-checked.
template <typename Child>
struct AsIdempotentSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    static constexpr bool kIsIdempotent = true;
    Child child;

    template <typename Rcvr>
    auto Connect(Rcvr rcvr) && noexcept {
        return std::move(child).Connect(std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child>)
    auto Connect(Rcvr rcvr) const& noexcept {
        return child.Connect(std::move(rcvr));
    }
};

struct TimeoutClosure : ClosureTag {
    double seconds = -1.0;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) const {
        return TimeoutSender<std::decay_t<Sender>>{{}, std::forward<Sender>(s),
                                                   seconds};
    }
};

struct RetryClosure : ClosureTag {
    RetryPolicy pol{};

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) const {
        return RetrySender<std::decay_t<Sender>>{{}, std::forward<Sender>(s), pol};
    }
};

struct AsIdempotentClosure : ClosureTag {
    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) const {
        return AsIdempotentSender<std::decay_t<Sender>>{{}, std::forward<Sender>(s)};
    }
};

} // namespace detail

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr auto Timeout(dota::Duration d) noexcept {
    return detail::TimeoutClosure{{}, static_cast<double>(d.seconds)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto Timeout(Sender&& s, dota::Duration d) noexcept {
    return detail::TimeoutSender<std::decay_t<Sender>>{{}, std::forward<Sender>(s),
                                                       static_cast<double>(d.seconds)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Sender, typename Sched>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto Timeout(Sender&& s, dota::Duration d, Sched sched) noexcept {
    return ContinuesOn(Timeout(std::forward<Sender>(s), d), sched);
}

inline constexpr auto Retry(detail::RetryPolicy pol = {}) noexcept {
    return detail::RetryClosure{{}, pol};
}

template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto Retry(Sender&& s, detail::RetryPolicy pol = {}) noexcept {
    return detail::RetrySender<std::decay_t<Sender>>{{}, std::forward<Sender>(s),
                                                      pol};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr auto AsIdempotent() noexcept {
    return detail::AsIdempotentClosure{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto AsIdempotent(Sender&& s) noexcept {
    return detail::AsIdempotentSender<std::decay_t<Sender>>{{},
                                                            std::forward<Sender>(s)};
}

namespace detail {

// ==================== 14. WhenAny (variadic, flat Variant) ====================
// when_any: first completion on ANY channel wins (contract: docs/fn_runtime.md §7).
template <typename StateT, size_t Idx>
struct WhenAnyReceiver {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    bool TryWinValue(typename StateT::error_type* err_out) noexcept {
        if (IsStopRequested(state->env)) return TryWinStopped();
        if (IsExpired(state->env)) {
            *err_out = ToWireError<typename StateT::error_type>(
                ExecError::DeadlineExceeded);
            return TryWinError(*err_out);
        }
        return false;
    }

    bool TryWinError(typename StateT::error_type e) noexcept {
        if (IsStopRequested(state->env)) return TryWinStopped();
        if (state->won.exchange(1u, std::memory_order_acq_rel) == 0u) {
            state->rcvr.SetError(e);
            return true;
        }
        return false;
    }

    bool TryWinStopped() noexcept {
        if (state->won.exchange(1u, std::memory_order_acq_rel) == 0u) {
            state->rcvr.SetStopped();
            return true;
        }
        return false;
    }

    template <typename U>
    void SetValue(U&& v) noexcept {
        typename StateT::error_type err{};
        if (TryWinValue(&err)) return;
        if (err != typename StateT::error_type{}) return;  // expired: won
        if (state->won.exchange(1u, std::memory_order_acq_rel) == 0u) {
            state->rcvr.SetValue(
                StateT::VariantT::template MakeAt<Idx>(std::forward<U>(v)));
        }
    }

    void SetError(typename StateT::error_type e) noexcept {
        (void)TryWinError(e);
    }

    void SetStopped() noexcept {
        (void)TryWinStopped();
    }
};

// Heterogeneous op chain: Start runs every arm; the first completion on
// any channel wins through the shared atomic. No Tuple anywhere, so arms
// are unbounded (Variant holds 1..255 alternatives).
template <typename... Ops>
struct WhenAnyOpList;
template <>
struct WhenAnyOpList<> {
    void Start() noexcept {}
};
template <typename Op, typename... Rest>
struct WhenAnyOpList<Op, Rest...> {
    Op                         op;
    WhenAnyOpList<Rest...> rest;
    void Start() noexcept {
        op.Start();
        rest.Start();
    }
};

// Heterogeneous sender bundle: fn::Tuple caps at 8, a cons-list has no cap.
template <typename... Ss>
struct WhenAnySenders;
template <>
struct WhenAnySenders<> {};
template <typename S, typename... Rest>
struct WhenAnySenders<S, Rest...> {
    S                        head;
    WhenAnySenders<Rest...> tail;
};

template <size_t I, typename L>
auto& WhenAnySenderAt(L& l) noexcept {
    if constexpr (I == 0) {
        return l.head;
    } else {
        return WhenAnySenderAt<I - 1>(l.tail);
    }
}

template <typename Rcvr, typename ErrT, typename... Vs>
struct WhenAnyStateN {
    using error_type = ErrT;  // §1: the common arm wire E (asserted at Sender)

    Rcvr                  rcvr;
    Env                   env{};
    std::atomic<uint32_t> won{0};
    using VariantT = ::fn::Variant<Vs...>;
};

template <typename... Ss>
struct WhenAnySenderN;

template <typename Rcvr, typename Seq, typename... Ss>
struct WhenAnyOpNImpl;

template <typename Rcvr, size_t... Is, typename... Ss>
struct WhenAnyOpNImpl<Rcvr, std::index_sequence<Is...>, Ss...> {
    using ErrT = typename WhenAnySenderN<
        std::remove_cvref_t<Ss>...>::error_type;
    using StateT =
        WhenAnyStateN<Rcvr, ErrT,
                      typename std::remove_cvref_t<Ss>::value_type...>;
    StateT state;
    WhenAnyOpList<decltype(std::declval<Ss>().Connect(
        std::declval<WhenAnyReceiver<StateT, Is>>()))...>
        ops;

    // Env is seeded before the child Connects: each arm snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    // Tag: `const Env&` recursed (MSVC C1202).
    struct Seeded {};

    template <typename R, typename... As>
    requires (!std::is_same_v<std::remove_cvref_t<R>, Seeded>)
    WhenAnyOpNImpl(R&& r, As&&... as) noexcept
        : WhenAnyOpNImpl(Seeded{}, std::forward<R>(r), SeedEnv(r),
                         std::forward<As>(as)...) {}

    template <typename R, typename... As>
    WhenAnyOpNImpl(Seeded, R&& r, const Env& e, As&&... as) noexcept
        : state{std::forward<R>(r), e},
          ops{std::forward<As>(as).Connect(
              WhenAnyReceiver<StateT, Is>{&state})...} {}

    WhenAnyOpNImpl(const WhenAnyOpNImpl&) = delete;
    WhenAnyOpNImpl& operator=(const WhenAnyOpNImpl&) = delete;
    WhenAnyOpNImpl(WhenAnyOpNImpl&&) = delete;
    WhenAnyOpNImpl& operator=(WhenAnyOpNImpl&&) = delete;

    void Start() noexcept { ops.Start(); }
};

template <typename... Vs>
struct WhenAnyNonVoid {
    static constexpr bool value = (!std::is_void_v<Vs> && ...);
};

// §1: when_any arms share one wire E (a mismatch is a compile error —
// never a silent collapse). Ref-tolerant: the borrow Connect passes
// `const Ss&...`, which strip to the same wire E.
template <typename... Ss>
struct WhenAnyCommonE;
template <typename S, typename... Rest>
struct WhenAnyCommonE<S, Rest...> {
    using E0 = typename WireErrorOrExec<std::remove_cvref_t<S>>::type;
    static_assert((std::is_same_v<typename WireErrorOrExec<
                                      std::remove_cvref_t<Rest>>::type,
                                  E0> &&
                   ...),
                  "fn::exec::when_any arms must share one wire error type "
                  "(sender<T, E>): map arm errors to a common E first");
    using type = E0;
};

template <typename... Ss>
struct WhenAnySenderN : SenderTag {
    using value_type = ::fn::Variant<typename Ss::value_type...>;
    using error_type = typename WhenAnyCommonE<Ss...>::type;
    static constexpr bool kNeedsMainTick =
        (std::remove_cvref_t<Ss>::kNeedsMainTick || ...);
    static constexpr bool kIsIdempotent =
        (SenderIsIdempotent<std::remove_cvref_t<Ss>>::value && ...);
    static_assert(WhenAnyNonVoid<typename Ss::value_type...>::value,
                  "fn::exec::when_any needs non-void arms: map void senders "
                  "with Then to a tag value first");
    WhenAnySenders<Ss...> arms;

    template <typename Rcvr>
    auto Connect(Rcvr rcvr) && noexcept {
        return std::move(*this).ConnectImpl(std::move(rcvr),
                                            std::index_sequence_for<Ss...>{});
    }

    template <typename Rcvr, size_t... Is>
    auto ConnectImpl(Rcvr rcvr, std::index_sequence<Is...>) && noexcept {
        return WhenAnyOpNImpl<Rcvr, std::index_sequence<Is...>, Ss...>(
            std::move(rcvr), std::move(WhenAnySenderAt<Is>(arms))...);
    }

    template <typename Rcvr>
    requires ((std::is_copy_constructible_v<Ss> && ...))
    auto Connect(Rcvr rcvr) const& noexcept {
        return ConnectImplConst(std::move(rcvr),
                                std::index_sequence_for<Ss...>{});
    }

    template <typename Rcvr, size_t... Is>
    auto ConnectImplConst(Rcvr rcvr,
                          std::index_sequence<Is...>) const noexcept {
        return WhenAnyOpNImpl<Rcvr, std::index_sequence<Is...>,
                                   const Ss&...>(
            std::move(rcvr), WhenAnySenderAt<Is>(arms)...);
    }
};

} // namespace detail

template <typename S1, typename S2, typename... Rest>
requires (detail::IsSender<std::remove_cvref_t<S1>> &&
          detail::IsSender<std::remove_cvref_t<S2>> &&
          (detail::IsSender<std::remove_cvref_t<Rest>> && ...))
constexpr auto WhenAny(S1&& s1, S2&& s2, Rest&&... rest) noexcept {
    return detail::WhenAnySenderN<std::decay_t<S1>, std::decay_t<S2>,
                                  std::decay_t<Rest>...>{
        {}, {std::forward<S1>(s1), std::forward<S2>(s2),
             std::forward<Rest>(rest)...}};
}

namespace detail {

// ==================== 15. Split (multicast) ====================
// split(sender): one upstream execution, many consumers (contract: docs/fn_runtime.md §7).
template <typename T, typename E>
struct SplitWaiterBase {
    std::atomic<uint32_t> refs{2};  // owner op + shared list (or deliver)
    bool                  live = true;  // under the shared spinlock
    void*                 ctx  = nullptr;
    void (*complete)(void* ctx, bool has_value, const T* val, E err,
                     bool stopped) noexcept = nullptr;
    void (*destroy_typed)(SplitWaiterBase<T, E>*) noexcept = nullptr;
    size_t  bytes = 0;
    size_t  align = 0;
    uint8_t kind  = 0;
    Env     env{};
};

template <typename T, typename E>
inline void ReleaseSplitWaiter(SplitWaiterBase<T, E>* w) noexcept {
    if (!w) return;
    if (w->refs.fetch_sub(1u, std::memory_order_acq_rel) == 1u) {
        const size_t  bytes = w->bytes;
        const size_t  align = w->align;
        const uint8_t kind  = w->kind;
        auto*         dfn   = w->destroy_typed;
        if (dfn) dfn(w);
        else w->~SplitWaiterBase<T, E>();
        ExecFree(w, bytes, align, kind);
    }
}

template <typename T, typename E, typename Rcvr>
struct SplitWaiterTyped {
    SplitWaiterBase<T, E> base{};
    Rcvr                  rcvr;

    static void Complete(void* ctx, bool has_value, const T* val, E err,
                         bool stopped) noexcept {
        auto* self = static_cast<SplitWaiterTyped*>(ctx);
        if (IsStopRequested(self->base.env)) {
            self->rcvr.SetStopped();
            return;
        }
        if (IsExpired(self->base.env)) {
            self->rcvr.SetError(ToWireError<E>(ExecError::DeadlineExceeded));
            return;
        }
        if (stopped) {
            self->rcvr.SetStopped();
        } else if (!has_value) {
            self->rcvr.SetError(err);
        } else {
            self->rcvr.SetValue(*val);
        }
    }

    static void DestroyTyped(SplitWaiterBase<T, E>* b) noexcept {
        reinterpret_cast<SplitWaiterTyped*>(b)->~SplitWaiterTyped();
    }
};

template <typename Child>
struct SplitShared;

template <typename Child>
inline void ReleaseSplitShared(SplitShared<Child>* s) noexcept;

template <typename Child, typename ErrT>
struct SplitFanOut {
    using ValueT = typename std::remove_cvref_t<Child>::value_type;
    SplitShared<Child>* sh;

    const Env& GetEnv() const noexcept { return sh->env; }

    template <typename U>
    void SetValue(U&& v) noexcept {
        sh->Complete(Result<ValueT, ErrT>::MakeOk(std::forward<U>(v)));
    }

    void SetValue() noexcept {
        sh->Complete(Result<ValueT, ErrT>::MakeOk());
    }

    void SetError(ErrT e) noexcept {
        sh->Complete(Result<ValueT, ErrT>::MakeErr(e));
    }

    void SetStopped() noexcept {
        sh->CompleteStopped();
    }
};

template <typename Child>
struct SplitShared {
    using ValueT = typename std::remove_cvref_t<Child>::value_type;
    // §1: split shares the child wire E with every waiter (sender<T, E>).
    using ErrT = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using error_type = ErrT;
    static_assert(!std::is_void_v<ValueT>,
                  "fn::exec::split shares a value: void chains use scope "
                  "barriers; map to a tag with Then first");
    static_assert(std::is_copy_constructible_v<ValueT>,
                  "fn::exec::split shares the result by copy: T must be "
                  "copy-constructible");

    static constexpr uint8_t kMaxWaiters = 8;

    std::atomic<uint32_t> refs{1};
    std::atomic<uint32_t> started{0};
    std::atomic<bool>     ready{false};
    // Exactly-once guard: a second upstream terminal (contract violation)
    // is ignored instead of racing the stored result.
    std::atomic<bool>     done{false};
    Option<Result<ValueT, ErrT>> result{};
    // Set only by CompleteStopped under the lock: stopped is its own
    // channel, never aliased to Err(Cancelled).
    bool stopped_result = false;
    Env env{};
    Child child;
    using OpT = decltype(std::declval<Child>().Connect(
        std::declval<SplitFanOut<Child, ErrT>>()));
    OpT op;

    void*   raw_block   = nullptr;
    size_t  alloc_bytes = 0;
    size_t  alloc_align = 0;
    uint8_t alloc_kind  = 0;
    void (*destroy_fn)(void* block, size_t bytes, size_t align,
                       uint8_t kind) noexcept = nullptr;

    std::atomic_flag                     lock = ATOMIC_FLAG_INIT;
    SplitWaiterBase<ValueT, ErrT>*       waiters[kMaxWaiters]{};
    uint8_t                              count = 0;

    template <typename C>
    explicit SplitShared(C&& c, Env e) noexcept
        : env(e), child(std::forward<C>(c)),
          op(std::move(child).Connect(SplitFanOut<Child, ErrT>{this})) {}

    SplitShared(const SplitShared&) = delete;
    SplitShared& operator=(const SplitShared&) = delete;

    ~SplitShared() noexcept = default;

    void Lock() noexcept {
        while (lock.test_and_set(std::memory_order_acquire)) {
            _mm_pause();
        }
    }

    void Unlock() noexcept { lock.clear(std::memory_order_release); }

    void Launch() noexcept {
        if (started.exchange(1u, std::memory_order_acq_rel) == 0u) {
            op.Start();
        }
    }

    // Shared drain: collect the waiter batch under the lock, then deliver
    // without holding it. The outcome snapshot is captured under the lock
    // too, so Complete never reads the stored result after Unlock.
    void DrainLocked(SplitWaiterBase<ValueT, ErrT>** batch, uint8_t& n) noexcept {
        n = 0;
        for (uint8_t i = 0; i < count; ++i) {
            if (waiters[i] && waiters[i]->live) {
                batch[n++]       = waiters[i];
                waiters[i]->live = false;
            } else if (waiters[i]) {
                ReleaseSplitWaiter(waiters[i]);
            }
            waiters[i] = nullptr;
        }
        count = 0;
        ready.store(true, std::memory_order_release);
    }

    void Complete(Result<ValueT, ErrT> r) noexcept {
        // Self-guard first: at entry the caller (SplitFanOut in the member
        // child-op) guarantees liveness, so the delivery ref is acquired
        // while the block is certainly alive. A concurrent last
        // ReleaseSplitShared can then only drop to 1, never to 0, under us —
        // no window between the exactly-once exchange and the guard. The
        // exchange loser releases its guard and returns.
        refs.fetch_add(1u, std::memory_order_relaxed);
        if (done.exchange(true, std::memory_order_acq_rel)) {
            ReleaseSplitShared(this);
            return;
        }
        SplitWaiterBase<ValueT, ErrT>* batch[kMaxWaiters]{};
        uint8_t                  n = 0;
        bool                     has_value = false;
        const ValueT*            val       = nullptr;
        ErrT                     err{};
        Lock();
        result         = std::move(r);
        stopped_result = false;
        const Result<ValueT, ErrT>& res = result.Value();
        has_value = res.IsOk();
        val       = has_value ? &res.Value() : nullptr;
        err       = has_value ? ErrT{} : res.Error();
        DrainLocked(batch, n);
        Unlock();
        // An upstream Err(Cancelled) stays on the error channel: stopped is
        // only produced by CompleteStopped below.
        for (uint8_t i = 0; i < n; ++i) {
            batch[i]->complete(batch[i]->ctx, has_value, val, err, false);
            ReleaseSplitWaiter(batch[i]);
        }
        ReleaseSplitShared(this);
    }

    void CompleteStopped() noexcept {
        // Self-guard first: same liveness argument as Complete above — the
        // guard ref is acquired before the exactly-once exchange, closing
        // the window where a concurrent last ReleaseSplitShared could drop
        // the count to 0 under a running delivery.
        refs.fetch_add(1u, std::memory_order_relaxed);
        if (done.exchange(true, std::memory_order_acq_rel)) {
            ReleaseSplitShared(this);
            return;
        }
        SplitWaiterBase<ValueT, ErrT>* batch[kMaxWaiters]{};
        uint8_t                  n = 0;
        Lock();
        stopped_result = true;
        DrainLocked(batch, n);
        Unlock();
        for (uint8_t i = 0; i < n; ++i) {
            batch[i]->complete(batch[i]->ctx, false, nullptr, ErrT{}, true);
            ReleaseSplitWaiter(batch[i]);
        }
        ReleaseSplitShared(this);
    }

    enum class AttachResult : uint8_t { Full = 0, Attached = 1, Replay = 2 };

    // Full: report Overflow. Attached: completion will deliver. Replay: the
    // result completed concurrently — deliver inline from the caller.
    AttachResult Attach(SplitWaiterBase<ValueT, ErrT>* w) noexcept {
        Lock();
        if (ready.load(std::memory_order_acquire)) {
            Unlock();
            return AttachResult::Replay;
        }
        if (count >= kMaxWaiters) {
            Unlock();
            return AttachResult::Full;
        }
        waiters[count++] = w;
        Unlock();
        return AttachResult::Attached;
    }

    void Detach(SplitWaiterBase<ValueT, ErrT>* w) noexcept {
        Lock();
        for (uint8_t i = 0; i < count; ++i) {
            if (waiters[i] == w) {
                waiters[i]->live = false;
                waiters[i]        = nullptr;
                for (uint8_t j = i; j + 1 < count; ++j) {
                    waiters[j] = waiters[j + 1];
                }
                waiters[count - 1] = nullptr;
                --count;
                Unlock();
                ReleaseSplitWaiter(w);
                return;
            }
        }
        Unlock();
    }
};

template <typename Child>
inline void ReleaseSplitShared(SplitShared<Child>* s) noexcept {
    if (!s) return;
    if (s->refs.fetch_sub(1u, std::memory_order_acq_rel) == 1u) {
        void*  raw   = s->raw_block;
        size_t bytes = s->alloc_bytes;
        size_t align = s->alloc_align;
        uint8_t kind = s->alloc_kind;
        auto*  dfn   = s->destroy_fn;
        if (dfn) dfn(raw, bytes, align, kind);
    }
}

template <typename Child, typename Rcvr>
struct SplitWaiterOp {
    using ValueT = typename std::remove_cvref_t<Child>::value_type;
    using ErrT   = typename SplitShared<Child>::ErrT;

    SplitShared<Child>*            sh;
    Rcvr                           rcvr;
    Env                            env{};
    SplitWaiterBase<ValueT, ErrT>* mine = nullptr;

    template <typename R>
    SplitWaiterOp(SplitShared<Child>* s, R&& r) noexcept
        : sh(s), rcvr(std::forward<R>(r)) {
        if (sh) sh->refs.fetch_add(1u, std::memory_order_relaxed);
        env = GetEnvOf(rcvr);
    }

    SplitWaiterOp(const SplitWaiterOp&) = delete;
    SplitWaiterOp& operator=(const SplitWaiterOp&) = delete;
    SplitWaiterOp(SplitWaiterOp&&) = delete;
    SplitWaiterOp& operator=(SplitWaiterOp&&) = delete;

    ~SplitWaiterOp() noexcept {
        if (mine) {
            if (sh) sh->Detach(mine);
            ReleaseSplitWaiter(mine);
            mine = nullptr;
        }
        ReleaseSplitShared(sh);
    }

    void Replay() noexcept {
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        if (IsExpired(env)) {
            rcvr.SetError(ToWireError<ErrT>(ExecError::DeadlineExceeded));
            return;
        }
        // Stopped is its own channel: only CompleteStopped sets it, so an
        // upstream Err(Cancelled) replays as an error, never as stopped.
        if (sh->stopped_result) {
            rcvr.SetStopped();
            return;
        }
        const auto& res = sh->result.Value();
        if (res.IsOk()) {
            rcvr.SetValue(res.Value());
        } else {
            rcvr.SetError(res.Error());
        }
    }

    void Start() noexcept {
        if (!sh) {
            rcvr.SetError(ToWireError<ErrT>(ExecError::Failed));
            return;
        }
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        if (IsExpired(env)) {
            rcvr.SetError(ToWireError<ErrT>(ExecError::DeadlineExceeded));
            return;
        }
        if (sh->ready.load(std::memory_order_acquire)) {
            Replay();
            return;
        }
        using Typed = SplitWaiterTyped<ValueT, ErrT, Rcvr>;
        uint8_t kind = 0;
        void*   raw  = ExecAlloc(sizeof(Typed), alignof(Typed), kind);
        if (!raw) {
            rcvr.SetError(ToWireError<ErrT>(ExecError::Failed));
            return;
        }
        auto* tw = ::new (raw) Typed{{}, rcvr};
        tw->base.ctx           = tw;
        tw->base.complete      = &Typed::Complete;
        tw->base.destroy_typed = &Typed::DestroyTyped;
        tw->base.bytes         = sizeof(Typed);
        tw->base.align         = alignof(Typed);
        tw->base.kind          = kind;
        tw->base.env           = env;
        const auto ar = sh->Attach(&tw->base);
        if (ar == SplitShared<Child>::AttachResult::Full) {
            tw->~Typed();
            ExecFree(raw, sizeof(Typed), alignof(Typed), kind);
            rcvr.SetError(ToWireError<ErrT>(ExecError::Overflow));
            return;
        }
        if (ar == SplitShared<Child>::AttachResult::Replay) {
            tw->~Typed();
            ExecFree(raw, sizeof(Typed), alignof(Typed), kind);
            Replay();
            return;
        }
        mine = &tw->base;
        sh->Launch();
    }
};

template <typename Child>
struct SplitSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename SplitShared<Child>::ErrT;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<Child>>::value;

    SplitShared<Child>* sh = nullptr;

    explicit SplitSender(SplitShared<Child>* s) noexcept : sh(s) {}

    SplitSender(const SplitSender& o) noexcept : sh(o.sh) {
        if (sh) sh->refs.fetch_add(1u, std::memory_order_relaxed);
    }

    SplitSender& operator=(const SplitSender& o) noexcept {
        if (this != &o) {
            ReleaseSplitShared(sh);
            sh = o.sh;
            if (sh) sh->refs.fetch_add(1u, std::memory_order_relaxed);
        }
        return *this;
    }

    SplitSender(SplitSender&& o) noexcept : sh(o.sh) { o.sh = nullptr; }

    SplitSender& operator=(SplitSender&& o) noexcept {
        if (this != &o) {
            ReleaseSplitShared(sh);
            sh   = o.sh;
            o.sh = nullptr;
        }
        return *this;
    }

    ~SplitSender() noexcept { ReleaseSplitShared(sh); }

    template <typename Rcvr>
    SplitWaiterOp<Child, Rcvr> Connect(Rcvr rcvr) const noexcept {
        return SplitWaiterOp<Child, Rcvr>{sh, std::move(rcvr)};
    }
};

template <typename Child>
struct SplitSharedDestroy {
    static void Run(void* block, size_t bytes, size_t align,
                    uint8_t kind) noexcept {
        static_cast<SplitShared<Child>*>(block)->~SplitShared<Child>();
        ExecFree(block, bytes, align, kind);
    }
};

} // namespace detail

namespace detail {

// ==================== 16. AnySender / start_detached ====================
// AnySender<T, E>: explicit type-erasure at module boundaries (plugin API that
// stores a sender without naming its type). Quota box per erase + one per
// connect — the documented price, never hidden. T must be void or
// copy/move-constructible; upstream value_type must convert to T. E is the
// preserved wire error (§1: sender<T, E>); ExecError keeps the legacy channel.
template <typename T, typename E = ExecError>
struct AnyReceiverErased {
    void* ctx = nullptr;
    void (*set_value)(void*, T) noexcept = nullptr;
    void (*set_error)(void*, E) noexcept = nullptr;
    void (*set_stopped)(void*) noexcept  = nullptr;
    Env (*get_env)(const void*) noexcept = nullptr;
};

// void has no value to pass: the erased channel is a nullary callback.
template <typename E>
struct AnyReceiverErased<void, E> {
    void* ctx = nullptr;
    void (*set_value)(void*) noexcept    = nullptr;
    void (*set_error)(void*, E) noexcept = nullptr;
    void (*set_stopped)(void*) noexcept  = nullptr;
    Env (*get_env)(const void*) noexcept = nullptr;
};

template <typename T, typename Rcvr>
struct AnyForward {
    Rcvr* downstream;
};

template <typename T, typename E = ExecError>
struct AnyBoxVTable {
    void* (*connect)(void* box, AnyReceiverErased<T, E> out, size_t* bytes,
                      size_t* align, uint8_t* kind) noexcept = nullptr;
    // Borrowed connect (AnySender::Connect() const&): the box stays owned by
    // the sender. The borrow op type differs from OpT, so the shared
    // start/destroy_op entries cannot serve it — the connect outputs per-op
    // start/destroy thunks instead. Returns nullptr (thunks untouched) when
    // the erased sender has no const& Connect — the op Start then fails with
    // Failed (see ConnectBorrow).
    void* (*connect_borrow)(const void* box, AnyReceiverErased<T, E> out,
                            size_t* bytes, size_t* align, uint8_t* kind,
                            void (**start_fn)(void*) noexcept,
                            void (**destroy_fn)(void*) noexcept) noexcept =
        nullptr;
    void (*start)(void* op) noexcept = nullptr;
    void (*destroy_op)(void* op) noexcept = nullptr;
    void (*destroy_box)(void* box) noexcept = nullptr;
};

// Non-void T only: the void channel has its own nullary overload below (the
// primary AnyReceiverErased<T, E> has no valid set_value for T = void).
template <typename T, typename E, typename Rcvr>
requires (!std::is_void_v<T>)
AnyReceiverErased<T, E> EraseReceiver(Rcvr* r) noexcept {
    AnyReceiverErased<T, E> e{};
    e.ctx = r;
    e.set_value = [](void* c, T v) noexcept {
        static_cast<Rcvr*>(c)->SetValue(std::move(v));
    };
    e.set_error = [](void* c, E er) noexcept {
        static_cast<Rcvr*>(c)->SetError(er);
    };
    e.set_stopped = [](void* c) noexcept {
        static_cast<Rcvr*>(c)->SetStopped();
    };
    e.get_env = [](const void* c) noexcept -> Env {
        return GetEnvOf(*static_cast<const Rcvr*>(c));
    };
    return e;
}

template <typename E, typename Rcvr>
AnyReceiverErased<void, E> EraseReceiver(Rcvr* r) noexcept {
    AnyReceiverErased<void, E> e{};
    e.ctx = r;
    e.set_value = [](void* c) noexcept {
        static_cast<Rcvr*>(c)->SetValue();
    };
    e.set_error = [](void* c, E er) noexcept {
        static_cast<Rcvr*>(c)->SetError(er);
    };
    e.set_stopped = [](void* c) noexcept {
        static_cast<Rcvr*>(c)->SetStopped();
    };
    e.get_env = [](const void* c) noexcept -> Env {
        return GetEnvOf(*static_cast<const Rcvr*>(c));
    };
    return e;
}

template <typename T, typename E, typename SenderT>
struct AnyBox {
    SenderT snd;

    struct Forward {
        AnyReceiverErased<T, E> out;
        Env                     env{};
        // Env snapshot from the erased downstream receiver (stop/deadline/
        // owner survive type-erasure); captured once in ConnectBox.
        const Env& GetEnv() const noexcept { return env; }
        template <typename U>
        void SetValue(U&& v) noexcept {
            out.set_value(out.ctx, T(std::forward<U>(v)));
        }
        void SetValue() noexcept requires std::is_void_v<T> {
            out.set_value(out.ctx, T{});
        }
        void SetError(E e) noexcept { out.set_error(out.ctx, e); }
        void SetStopped() noexcept { out.set_stopped(out.ctx); }
    };

    using OpT = decltype(std::declval<SenderT>().Connect(std::declval<Forward>()));

    static void* ConnectBox(void* box, AnyReceiverErased<T, E> out, size_t* bytes,
                            size_t* align, uint8_t* kind) noexcept {
        auto* self = static_cast<AnyBox*>(box);
        uint8_t actual = 0;
        void*   raw   = ExecAlloc(sizeof(OpT), alignof(OpT), actual);
        if (!raw) return nullptr;
        Forward fwd{out};
        fwd.env = out.get_env(out.ctx);
        *bytes  = sizeof(OpT);
        *align  = alignof(OpT);
        *kind   = actual;
        return ::new (raw) OpT(std::move(self->snd).Connect(fwd));
    }

    // Borrowed connect for AnySender::Connect() const&: connects the stored
    // sender by const& instead of stealing it. The borrow op type differs
    // from OpT, so the per-op start/destroy thunks go through the out-params
    // (the shared StartBox/DestroyOpBox cast to OpT and cannot serve it).
    // Inner senders without a const& Connect return nullptr here
    // (type-erasure cannot test borrowability at compile time); the op Start
    // maps that to Failed.
    static void* ConnectBorrow(const void* box, AnyReceiverErased<T, E> out,
                               size_t* bytes, size_t* align, uint8_t* kind,
                               void (**start_fn)(void*) noexcept,
                               void (**destroy_fn)(void*) noexcept) noexcept {
        *start_fn   = nullptr;
        *destroy_fn = nullptr;
        auto* self  = static_cast<const AnyBox*>(box);
        if constexpr (requires {
                          std::declval<const SenderT&>().Connect(
                              std::declval<Forward>());
                      }) {
            using BorrowOpT = decltype(std::declval<const SenderT&>().Connect(
                std::declval<Forward>()));
            uint8_t actual = 0;
            void*   raw =
                ExecAlloc(sizeof(BorrowOpT), alignof(BorrowOpT), actual);
            if (!raw) return nullptr;
            Forward fwd{out};
            fwd.env = out.get_env(out.ctx);
            *bytes  = sizeof(BorrowOpT);
            *align  = alignof(BorrowOpT);
            *kind   = actual;
            *start_fn = [](void* op) noexcept {
                static_cast<BorrowOpT*>(op)->Start();
            };
            *destroy_fn = [](void* op) noexcept {
                static_cast<BorrowOpT*>(op)->~BorrowOpT();
            };
            return ::new (raw) BorrowOpT(self->snd.Connect(fwd));
        } else {
            (void)out;
            (void)bytes;
            (void)align;
            (void)kind;
            return nullptr;
        }
    }

    static void StartBox(void* op) noexcept {
        static_cast<OpT*>(op)->Start();
    }

    static void DestroyOpBox(void* op) noexcept {
        static_cast<OpT*>(op)->~OpT();
    }

    static void DestroyBoxSelf(void* box) noexcept {
        auto* self = static_cast<AnyBox*>(box);
        self->~AnyBox();
    }

    static const AnyBoxVTable<T, E>& VTable() noexcept {
        static constexpr AnyBoxVTable<T, E> vt{&ConnectBox, &ConnectBorrow,
                                               &StartBox, &DestroyOpBox,
                                               &DestroyBoxSelf};
        return vt;
    }
};

// void erasure: upstream values (if any) are dropped at the boundary, the
// downstream nullary SetValue fires instead.
template <typename E, typename SenderT>
struct AnyBox<void, E, SenderT> {
    SenderT snd;

    struct Forward {
        AnyReceiverErased<void, E> out;
        Env                        env{};
        // Env snapshot from the erased downstream receiver (stop/deadline/
        // owner survive type-erasure); captured once in ConnectBox.
        const Env& GetEnv() const noexcept { return env; }
        template <typename U>
        void SetValue(U&&) noexcept {
            out.set_value(out.ctx);
        }
        void SetValue() noexcept { out.set_value(out.ctx); }
        void SetError(E e) noexcept { out.set_error(out.ctx, e); }
        void SetStopped() noexcept { out.set_stopped(out.ctx); }
    };

    using OpT = decltype(std::declval<SenderT>().Connect(std::declval<Forward>()));

    static void* ConnectBox(void* box, AnyReceiverErased<void, E> out, size_t* bytes,
                            size_t* align, uint8_t* kind) noexcept {
        auto* self = static_cast<AnyBox*>(box);
        uint8_t actual = 0;
        void*   raw   = ExecAlloc(sizeof(OpT), alignof(OpT), actual);
        if (!raw) return nullptr;
        Forward fwd{out};
        fwd.env = out.get_env(out.ctx);
        *bytes  = sizeof(OpT);
        *align  = alignof(OpT);
        *kind   = actual;
        return ::new (raw) OpT(std::move(self->snd).Connect(fwd));
    }

    // Borrowed connect for AnySender::Connect() const& (void erasure): same
    // contract as the T version above (per-op thunks via out-params: the
    // borrow op type differs from OpT).
    static void* ConnectBorrow(const void* box, AnyReceiverErased<void, E> out,
                               size_t* bytes, size_t* align, uint8_t* kind,
                               void (**start_fn)(void*) noexcept,
                               void (**destroy_fn)(void*) noexcept) noexcept {
        *start_fn   = nullptr;
        *destroy_fn = nullptr;
        auto* self  = static_cast<const AnyBox*>(box);
        if constexpr (requires {
                          std::declval<const SenderT&>().Connect(
                              std::declval<Forward>());
                      }) {
            using BorrowOpT = decltype(std::declval<const SenderT&>().Connect(
                std::declval<Forward>()));
            uint8_t actual = 0;
            void*   raw =
                ExecAlloc(sizeof(BorrowOpT), alignof(BorrowOpT), actual);
            if (!raw) return nullptr;
            Forward fwd{out};
            fwd.env = out.get_env(out.ctx);
            *bytes  = sizeof(BorrowOpT);
            *align  = alignof(BorrowOpT);
            *kind   = actual;
            *start_fn = [](void* op) noexcept {
                static_cast<BorrowOpT*>(op)->Start();
            };
            *destroy_fn = [](void* op) noexcept {
                static_cast<BorrowOpT*>(op)->~BorrowOpT();
            };
            return ::new (raw) BorrowOpT(self->snd.Connect(fwd));
        } else {
            (void)out;
            (void)bytes;
            (void)align;
            (void)kind;
            return nullptr;
        }
    }

    static void StartBox(void* op) noexcept {
        static_cast<OpT*>(op)->Start();
    }

    static void DestroyOpBox(void* op) noexcept {
        static_cast<OpT*>(op)->~OpT();
    }

    static void DestroyBoxSelf(void* box) noexcept {
        auto* self = static_cast<AnyBox*>(box);
        self->~AnyBox();
    }

    static const AnyBoxVTable<void, E>& VTable() noexcept {
        static constexpr AnyBoxVTable<void, E> vt{&ConnectBox, &ConnectBorrow,
                                                  &StartBox, &DestroyOpBox,
                                                  &DestroyBoxSelf};
        return vt;
    }
};

template <typename T, typename E, typename Rcvr>
struct AnySenderOp {
    // Owns the erased sender box (stolen from AnySender at Connect): the op
    // is self-contained, so a temporary or moved-from sender can never leave
    // a dangling box behind a deferred Start (e.g. AsyncSlot/Tick). Const&
    // borrows (owns_box == false) are the exception: they reference the
    // sender's box, so the sender must outlive the op — the same contract as
    // every other const& Connect.
    void*                     box = nullptr;
    const AnyBoxVTable<T, E>* vt  = nullptr;
    size_t                 box_bytes = 0;
    size_t                 box_align = 0;
    uint8_t                box_kind  = 0;
    // False for const& borrows (AnySender::Connect() const&): the box stays
    // owned by the sender, the op only detaches from it.
    bool                   owns_box  = true;
    Rcvr                   rcvr;
    Env                    env{};
    void*                  inner       = nullptr;
    size_t                 inner_bytes = 0;
    size_t                 inner_align = 0;
    uint8_t                inner_kind  = 0;
    // Destroy thunk for inner: vt->destroy_op for stolen boxes, the borrow
    // thunk from connect_borrow otherwise (the borrow op type differs from
    // OpT, so the vtable entry cannot serve it). Null until Start connects.
    void (*inner_destroy)(void*) noexcept = nullptr;

    template <typename R>
    AnySenderOp(void* b, const AnyBoxVTable<T, E>* v, size_t bb, size_t ba,
                uint8_t bk, R&& r, bool own_box = true) noexcept
        : box(b), vt(v), box_bytes(bb), box_align(ba), box_kind(bk),
          owns_box(own_box), rcvr(std::forward<R>(r)) {
        env = GetEnvOf(rcvr);
    }

    // Erased downstream receiver for the inner connect: the void channel is
    // nullary, so it needs the dedicated EraseReceiver<E> overload.
    static auto Erase(Rcvr* r) noexcept {
        if constexpr (std::is_void_v<T>) {
            return EraseReceiver<E>(r);
        } else {
            return EraseReceiver<T, E>(r);
        }
    }

    AnySenderOp(const AnySenderOp&) = delete;
    AnySenderOp& operator=(const AnySenderOp&) = delete;
    AnySenderOp(AnySenderOp&&) = delete;
    AnySenderOp& operator=(AnySenderOp&&) = delete;

    ~AnySenderOp() noexcept {
        FreeInner();
        FreeBox();
    }

    void FreeInner() noexcept {
        if (inner) {
            // Borrowed ops (const& Connect) run a different op type than OpT:
            // destroy through the thunk captured at connect time.
            if (inner_destroy) {
                inner_destroy(inner);
            } else {
                vt->destroy_op(inner);
            }
            ExecFree(inner, inner_bytes, inner_align, inner_kind);
            inner = nullptr;
        }
    }

    void FreeBox() noexcept {
        if (box) {
            if (owns_box) {
                vt->destroy_box(box);
                ExecFree(box, box_bytes, box_align, box_kind);
            }
            box = nullptr;
            // vt points at static vtable storage: keep it for destroy_op.
        }
    }

    void Start() noexcept {
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        if (IsExpired(env)) {
            rcvr.SetError(ToWireError<E>(ExecError::DeadlineExceeded));
            return;
        }
        if (!box || !vt) {
            rcvr.SetError(ToWireError<E>(ExecError::Failed));
            return;
        }
        void (*start_fn)(void*) noexcept = vt->start;
        if (owns_box) {
            inner = vt->connect(box, Erase(&rcvr), &inner_bytes,
                                &inner_align, &inner_kind);
            inner_destroy = vt->destroy_op;
        } else {
            // Borrowed box (const& Connect): connect without stealing; the
            // sender keeps owning (and destroying) its box. The borrow op
            // type differs from OpT, so start/destroy thunks come from the
            // connect itself.
            start_fn      = nullptr;
            inner_destroy = nullptr;
            if (vt->connect_borrow) {
                inner = vt->connect_borrow(box, Erase(&rcvr),
                                           &inner_bytes, &inner_align,
                                           &inner_kind, &start_fn,
                                           &inner_destroy);
            } else {
                inner = nullptr;
            }
        }
        // The box is only needed to connect: release it right away so the
        // op never borrows sender storage past Start.
        FreeBox();
        if (!inner || !start_fn || !inner_destroy) {
            rcvr.SetError(ToWireError<E>(ExecError::Failed));
            return;
        }
        start_fn(inner);
    }
};

} // namespace detail

template <typename T, typename E = ExecError>
class AnySender : detail::SenderTag {
    void*                               box_ = nullptr;
    const detail::AnyBoxVTable<T, E>*   vt_  = nullptr;
    size_t                              bytes_ = 0;
    size_t                              align_ = 0;
    uint8_t                             kind_  = 0;

  public:
    using value_type = T;
    using error_type = E;  // erasure boundary preserves the wire E (see §1 note)
    static constexpr bool kNeedsMainTick = true;  // erased: assume anywhere
    static constexpr bool kIsIdempotent = false;  // erased: conservative

    constexpr AnySender() noexcept = default;

    template <typename Sender>
    requires detail::IsSender<std::remove_cvref_t<Sender>>
    explicit AnySender(Sender&& s) noexcept {
        using SenderT = std::remove_cvref_t<Sender>;
        static_assert(detail::IsTypedSender<SenderT>,
                      "fn::exec::AnySender requires a typed sender (sender<T, E>): "
                      "the sender must declare 'using error_type = ...'");
        static_assert(detail::IsWireError<E>,
                      "fn::exec::AnySender<T, E> wire error must satisfy "
                      "IsWireError (None/Cancelled/Failed enumerators)");
        static_assert(std::is_same_v<typename SenderT::error_type, E>,
                      "fn::exec::AnySender<T, E> erases a sender<T2, E> with the "
                      "same wire error: adapters propagate E, so erase the "
                      "sender as-is; a mismatch is a type error, never a "
                      "silent collapse (see the §1 error-channel note)");
        using BoxT    = detail::AnyBox<T, E, SenderT>;
        uint8_t kind  = 0;
        void*   raw   = detail::ExecAlloc(sizeof(BoxT), alignof(BoxT), kind);
        if (!raw) return;
        ::new (raw) BoxT{std::forward<Sender>(s)};
        box_   = raw;
        vt_    = &BoxT::VTable();
        bytes_ = sizeof(BoxT);
        align_ = alignof(BoxT);
        kind_  = kind;
    }

    AnySender(const AnySender&) = delete;
    AnySender& operator=(const AnySender&) = delete;

    AnySender(AnySender&& o) noexcept
        : box_(o.box_), vt_(o.vt_), bytes_(o.bytes_), align_(o.align_),
          kind_(o.kind_) {
        o.box_ = nullptr;
        o.vt_  = nullptr;
    }

    AnySender& operator=(AnySender&& o) noexcept {
        if (this != &o) {
            Reset();
            box_   = o.box_;
            vt_    = o.vt_;
            bytes_ = o.bytes_;
            align_ = o.align_;
            kind_  = o.kind_;
            o.box_ = nullptr;
            o.vt_  = nullptr;
        }
        return *this;
    }

    ~AnySender() noexcept { Reset(); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reset() noexcept {
        if (box_) {
            vt_->destroy_box(box_);
            detail::ExecFree(box_, bytes_, align_, kind_);
            box_ = nullptr;
            vt_  = nullptr;
        }
    }

    explicit operator bool() const noexcept { return box_ != nullptr; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    auto Connect(Rcvr rcvr) && noexcept {
        // Transfer box ownership into the op: after Connect the sender is
        // empty and the op is self-contained (no borrow of sender storage).
        // Prvalue: op is non-movable (C2280).
        auto* box = box_;
        auto* vt  = vt_;
        box_ = nullptr;
        vt_  = nullptr;
        return detail::AnySenderOp<T, E, Rcvr>(box, vt, bytes_, align_, kind_,
                                               std::move(rcvr));
    }

    // Borrow: the op references box_ without stealing it; the sender must
    // outlive the op and its Start (same contract as every other const&
    // Connect). Inner senders without a const& Connect fail at Start with
    // Failed — type-erasure cannot test borrowability at compile time.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    auto Connect(Rcvr rcvr) const& noexcept {
        return detail::AnySenderOp<T, E, Rcvr>(box_, vt_, bytes_, align_, kind_,
                                               std::move(rcvr), false);
    }
};

// §1 wire-E locks (SAM-58 contract, machine-checked): factories, adapters,
// erasure and terminals preserve the domain wire end to end (sender<T, E>).
// A domain-E sender flows through every adapter unchanged; the ExecError
// channel is one wire E among others, kept for ExecError senders.
static_assert(std::is_same_v<detail::JustErrorSender<CastError>::error_type, CastError>,
              "domain factories keep the wire E (sender<T, E>)");
static_assert(std::is_same_v<detail::WireErrorOrExec<detail::JustErrorSender<OrderError>>::type,
                             OrderError>,
              "typed senders keep E, untyped ones fall back to ExecError");
static_assert(std::is_same_v<AnySender<int, CastError>::error_type, CastError>,
              "erasure boundary preserves the wire E");
static_assert(std::is_same_v<detail::ContinuesOnSender<detail::JustSender<int>,
                                                       WorkerPoolScheduler>::error_type,
                             ExecError>,
              "adapters keep the ExecError channel for ExecError senders");
static_assert(std::is_same_v<detail::ContinuesOnSender<detail::JustErrorSender<CastError>,
                                                       WorkerPoolScheduler>::error_type,
                             CastError>,
              "adapters propagate a domain wire E (sender<T, E>)");
static_assert(std::is_same_v<detail::ThenSender<detail::JustErrorSender<CastError>,
                                                void (*)()>::error_type,
                             CastError>,
              "then propagates a domain wire E (sender<T, E>)");
static_assert(std::is_same_v<detail::WhenAllSender<detail::JustErrorSender<CastError>,
                                                   detail::JustErrorSender<CastError>>::error_type,
                             CastError>,
              "when_all propagates the common domain wire E (sender<T, E>)");
static_assert(std::is_same_v<
                  detail::WhenAnySenderN<detail::JustSender<int>,
                                         detail::JustSender<int>>::error_type,
                  ExecError>,
              "when_any propagates the common wire E (sender<T, E>)");
static_assert(std::is_same_v<
                  detail::UponStoppedSender<detail::JustErrorSender<CastError>,
                                            void (*)()>::error_type,
                  CastError>,
              "upon_stopped propagates a domain wire E (sender<T, E>)");
// let_error consumes the child error: the output wire is the recovery
// sender's E (here ExecError), even over a domain-E child.
static_assert(std::is_same_v<
                  detail::LetErrorSender<detail::JustErrorSender<CastError>,
                                         detail::JustStoppedSender (*)(
                                             CastError)>::error_type,
                  ExecError>,
              "let_error output wire is the recovery sender's E");

namespace detail {
template <typename ValueT>
struct DetachedDrop {
    void* ctx = nullptr;
    void (*release)(void* ctx) noexcept = nullptr;
    Env env{};
    const Env& GetEnv() const noexcept { return env; }
    template <typename U>
    requires (!std::is_void_v<ValueT>)
    void SetValue(U&&) noexcept { release(ctx); }
    void SetValue() noexcept requires std::is_void_v<ValueT> { release(ctx); }
    template <typename Err>
    void SetError(Err) noexcept { release(ctx); }
    void SetStopped() noexcept { release(ctx); }
};
template <typename SenderT>
struct DetachedBlock {
    using ValueT = typename SenderT::value_type;
    using Drop   = DetachedDrop<ValueT>;
    using OpT    = decltype(std::declval<SenderT>().Connect(std::declval<Drop>()));
    std::atomic<uint32_t> refs{2};  // launcher + terminal signal
    size_t                bytes = 0;
    size_t                align = 0;
    uint8_t               kind  = 0;
    OpT                   op;
    template <typename S>
    DetachedBlock(S&& src, void* self, Env e, size_t b, size_t a,
                  uint8_t k) noexcept
        : bytes(b), align(a), kind(k),
          op(std::forward<S>(src).Connect(Drop{self, &Release, e})) {}
    static void Release(void* ctx) noexcept {
        auto* blk = static_cast<DetachedBlock*>(ctx);
        if (blk->refs.fetch_sub(1u, std::memory_order_acq_rel) == 1u) {
            const size_t  bytes = blk->bytes;
            const size_t  align = blk->align;
            const uint8_t kind  = blk->kind;
            blk->~DetachedBlock();
            ExecFree(blk, bytes, align, kind);
        }
    }
};
} // namespace detail

// start_detached(sender, owner): fire-and-forget on a quota box. The result
// is dropped; the block frees itself at completion. Owner token overrides
// Env (0 = module token). Low-level equivalent: quota box + upstream Start.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
bool StartDetached(Sender&& s, uint64_t owner = 0) noexcept {
    using SenderT = std::remove_cvref_t<Sender>;
    using Block   = detail::DetachedBlock<SenderT>;
    detail::Env env{};
    env.owner = owner;
    uint8_t kind = 0;
    void*   raw  = detail::ExecAlloc(sizeof(Block), alignof(Block), kind);
    if (!raw) return false;
    auto* b = static_cast<Block*>(raw);
    ::new (raw) Block{std::forward<Sender>(s), b, env, sizeof(Block),
                      alignof(Block), kind};
    b->op.Start();
    Block::Release(b);
    return true;
}

template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
auto Split(Sender&& s, detail::Env env = {}) noexcept {
    using Child  = std::decay_t<Sender>;
    using Shared = detail::SplitShared<Child>;
    uint8_t kind = 0;
    void*   raw  = detail::ExecAlloc(sizeof(Shared), alignof(Shared), kind);
    if (!raw) return detail::SplitSender<Child>{nullptr};
    auto* sh = ::new (raw) Shared(std::forward<Sender>(s), env);
    sh->raw_block   = raw;
    sh->alloc_bytes = sizeof(Shared);
    sh->alloc_align = alignof(Shared);
    sh->alloc_kind  = kind;
    sh->destroy_fn  = &detail::SplitSharedDestroy<Child>::Run;
    return detail::SplitSender<Child>{sh};
}

namespace detail {

// Ring slot helper for EventBuffer (raw storage, only live slots hold a T).
template <typename T>
inline void EventDestroyAt(T* buf, size_t i) noexcept {
    buf[i].~T();
}

} // namespace detail

// ==================== 17. Event backpressure: EventBuffer ====================
// Bounded event queue honoring the Overflow policy (§7, design M5). The
// subscription chain maps onto it directly: producers Push here (backpressure
// applies at Push); `.on(sched)` drains on a scheduler —
// `Schedule(sched) | Then([&] { T e; while (buf.Pop(e)) consume(e); })`;
// `.buffer(N, policy)` is this object with capacity N; `.subscribe` is the
// consumer loop. Single logical owner (drain on the tick); Push/Pop take a
// spinlock so a pool producer can still report without external sync.
// Quota-backed (ExecAlloc), no exceptions, COFF-safe. Use KeyedEventBuffer
// for CoalesceByKey (merge by entity key, latest wins).
template <typename T>
class EventBuffer {
    static_assert(std::is_nothrow_move_constructible_v<T>,
                  "fn::exec::EventBuffer requires nothrow move-constructible T");
    static_assert(std::is_nothrow_move_assignable_v<T>,
                  "fn::exec::EventBuffer requires nothrow move-assignable T");
    static_assert(std::is_nothrow_destructible_v<T>,
                  "fn::exec::EventBuffer requires nothrow destructible T");

    T*                      buf_     = nullptr;
    size_t                  cap_     = 0;
    size_t                  head_    = 0;
    size_t                  count_   = 0;
    size_t                  dropped_ = 0;
    size_t                  bytes_   = 0;
    size_t                  align_   = 0;
    uint8_t                 kind_    = 0;
    detail::Overflow                pol_     = detail::Overflow::DropOldest;
    ExecError               last_    = ExecError::None;
    mutable std::atomic_flag lock_   = ATOMIC_FLAG_INIT;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Lock() const noexcept {
        while (lock_.test_and_set(std::memory_order_acquire)) {
            _mm_pause();
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Unlock() const noexcept { lock_.clear(std::memory_order_release); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void ClearLocked() noexcept {
        for (size_t i = 0; i < count_; ++i) {
            detail::EventDestroyAt(buf_, (head_ + i) % cap_);
        }
        head_  = 0;
        count_ = 0;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void FreeLocked() noexcept {
        ClearLocked();
        detail::ExecFree(buf_, bytes_, align_, kind_);
        buf_ = nullptr;
        cap_ = 0;
    }

  public:
    EventBuffer() noexcept = default;

    explicit EventBuffer(size_t cap, detail::Overflow pol = detail::Overflow::DropOldest) noexcept
        : pol_(pol) {
        Init(cap, pol);
    }

    EventBuffer(const EventBuffer&) = delete;
    EventBuffer& operator=(const EventBuffer&) = delete;

    EventBuffer(EventBuffer&& o) noexcept { *this = std::move(o); }

    EventBuffer& operator=(EventBuffer&& o) noexcept {
        if (this != &o) {
            Lock();
            FreeLocked();
            buf_     = o.buf_;
            cap_     = o.cap_;
            head_    = o.head_;
            count_   = o.count_;
            dropped_ = o.dropped_;
            bytes_   = o.bytes_;
            align_   = o.align_;
            kind_    = o.kind_;
            pol_     = o.pol_;
            last_    = o.last_;
            o.buf_   = nullptr;
            o.cap_   = 0;
            o.head_  = 0;
            o.count_ = 0;
            Unlock();
            o.dropped_ = 0;
        }
        return *this;
    }

    ~EventBuffer() noexcept {
        if (buf_) {
            Lock();
            FreeLocked();
            Unlock();
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Init(size_t cap, detail::Overflow pol = detail::Overflow::DropOldest) noexcept {
        Lock();
        FreeLocked();
        pol_ = pol;
        if (cap == 0) {
            last_ = ExecError::InvalidArg;
            Unlock();
            return false;
        }
        uint8_t kind = 0;
        void*   raw  = detail::ExecAlloc(cap * sizeof(T), alignof(T), kind);
        if (!raw) {
            last_ = ExecError::Failed;
            Unlock();
            return false;
        }
        buf_   = static_cast<T*>(raw);
        cap_   = cap;
        bytes_ = cap * sizeof(T);
        align_ = alignof(T);
        kind_  = kind;
        Unlock();
        return true;
    }

    explicit operator bool() const noexcept { return buf_ != nullptr; }

    // Push applies the Overflow policy when full: DropOldest evicts the head,
    // DropNewest keeps the first N (arrival counted as dropped), Fail rejects
    // with Overflow. A raw buffer has no key function, so CoalesceByKey
    // falls back to DropOldest — use KeyedEventBuffer to merge by key.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Push(T v) noexcept {
        Lock();
        if (!buf_) {
            last_ = ExecError::Failed;
            Unlock();
            return false;
        }
        if (count_ < cap_) {
            ::new (static_cast<void*>(&buf_[(head_ + count_) % cap_]))
                T(std::move(v));
            ++count_;
            Unlock();
            return true;
        }
        switch (pol_) {
            case detail::Overflow::DropNewest:
                ++dropped_;
                Unlock();
                return true;
            case detail::Overflow::Fail:
                ++dropped_;
                last_ = ExecError::Overflow;
                Unlock();
                return false;
            case detail::Overflow::DropOldest:
            case detail::Overflow::CoalesceByKey:
                detail::EventDestroyAt(buf_, head_);
                ::new (static_cast<void*>(&buf_[head_])) T(std::move(v));
                head_ = (head_ + 1) % cap_;
                ++dropped_;
                Unlock();
                return true;
        }
        ++dropped_;
        Unlock();
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Pop(T& out) noexcept {
        Lock();
        if (count_ == 0) {
            Unlock();
            return false;
        }
        out = std::move(buf_[head_]);
        detail::EventDestroyAt(buf_, head_);
        head_ = (head_ + 1) % cap_;
        --count_;
        Unlock();
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ::fn::Option<T> TryPop() noexcept {
        Lock();
        if (count_ == 0) {
            Unlock();
            return {};
        }
        T v(std::move(buf_[head_]));
        detail::EventDestroyAt(buf_, head_);
        head_ = (head_ + 1) % cap_;
        --count_;
        Unlock();
        return ::fn::Option<T>(std::move(v));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Clear() noexcept {
        Lock();
        ClearLocked();
        Unlock();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Size() const noexcept {
        Lock();
        const size_t n = count_;
        Unlock();
        return n;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Capacity() const noexcept {
        Lock();
        const size_t n = cap_;
        Unlock();
        return n;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Dropped() const noexcept {
        Lock();
        const size_t n = dropped_;
        Unlock();
        return n;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ExecError LastError() const noexcept {
        Lock();
        const ExecError e = last_;
        Unlock();
        return e;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    detail::Overflow Policy() const noexcept {
        Lock();
        const detail::Overflow p = pol_;
        Unlock();
        return p;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Empty() const noexcept {
        Lock();
        const bool e = count_ == 0;
        Unlock();
        return e;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Full() const noexcept {
        Lock();
        const bool f = cap_ > 0 && count_ >= cap_;
        Unlock();
        return f;
    }
};

template <typename T, typename Key, typename KeyFn>
class KeyedEventBuffer {
    static_assert(std::is_nothrow_move_constructible_v<T>,
                  "fn::exec::KeyedEventBuffer requires nothrow move-constructible T");
    static_assert(std::is_nothrow_move_assignable_v<T>,
                  "fn::exec::KeyedEventBuffer requires nothrow move-assignable T");
    static_assert(std::is_nothrow_destructible_v<T>,
                  "fn::exec::KeyedEventBuffer requires nothrow destructible T");
    static_assert(std::is_copy_constructible_v<Key>,
                  "fn::exec::KeyedEventBuffer requires copy-constructible Key");
    static_assert(std::is_nothrow_move_assignable_v<Key>,
                  "fn::exec::KeyedEventBuffer requires nothrow move-assignable Key");
    static_assert(std::is_nothrow_destructible_v<Key>,
                  "fn::exec::KeyedEventBuffer requires nothrow destructible Key");

    struct Entry {
        Key key{};
        T   val;
    };

    Entry*                  buf_     = nullptr;
    size_t                  cap_     = 0;
    size_t                  count_   = 0;
    size_t                  dropped_ = 0;
    size_t                  bytes_   = 0;
    size_t                  align_   = 0;
    uint8_t                 kind_    = 0;
    detail::Overflow                pol_     = detail::Overflow::DropOldest;
    ExecError               last_    = ExecError::None;
    KeyFn                   keyfn_{};
    mutable std::atomic_flag lock_   = ATOMIC_FLAG_INIT;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Lock() const noexcept {
        while (lock_.test_and_set(std::memory_order_acquire)) {
            _mm_pause();
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Unlock() const noexcept { lock_.clear(std::memory_order_release); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void ClearLocked() noexcept {
        for (size_t i = 0; i < count_; ++i) {
            buf_[i].~Entry();
        }
        count_ = 0;
    }

  public:
    KeyedEventBuffer() noexcept = default;

    explicit KeyedEventBuffer(size_t cap, KeyFn kf,
                              detail::Overflow pol = detail::Overflow::DropOldest) noexcept
        : keyfn_(kf) {
        Init(cap, pol);
    }

    KeyedEventBuffer(const KeyedEventBuffer&) = delete;
    KeyedEventBuffer& operator=(const KeyedEventBuffer&) = delete;
    KeyedEventBuffer(KeyedEventBuffer&&) = delete;
    KeyedEventBuffer& operator=(KeyedEventBuffer&&) = delete;

    ~KeyedEventBuffer() noexcept {
        if (buf_) {
            Lock();
            ClearLocked();
            detail::ExecFree(buf_, bytes_, align_, kind_);
            Unlock();
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Init(size_t cap, detail::Overflow pol = detail::Overflow::DropOldest) noexcept {
        if (cap == 0 || buf_ != nullptr) return buf_ != nullptr && cap > 0;
        pol_ = pol;
        uint8_t kind = 0;
        void*   raw  = detail::ExecAlloc(cap * sizeof(Entry), alignof(Entry),
                                         kind);
        if (!raw) {
            last_ = ExecError::Failed;
            return false;
        }
        buf_   = static_cast<Entry*>(raw);
        cap_   = cap;
        bytes_ = cap * sizeof(Entry);
        align_ = alignof(Entry);
        kind_  = kind;
        return true;
    }

    explicit operator bool() const noexcept { return buf_ != nullptr; }

    // CoalesceByKey: an arrival whose key is already queued overwrites the
    // stored value (latest wins), never counts as dropped. New keys on a
    // full buffer follow the Overflow policy (default: evict oldest).
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Push(T v) noexcept {
        Lock();
        if (!buf_) {
            last_ = ExecError::Failed;
            Unlock();
            return false;
        }
        const Key k = keyfn_(v);
        for (size_t i = 0; i < count_; ++i) {
            if (buf_[i].key == k) {
                buf_[i].val = std::move(v);
                Unlock();
                return true;
            }
        }
        if (count_ < cap_) {
            ::new (static_cast<void*>(&buf_[count_])) Entry{k, std::move(v)};
            ++count_;
            Unlock();
            return true;
        }
        switch (pol_) {
            case detail::Overflow::DropNewest:
                ++dropped_;
                Unlock();
                return true;
            case detail::Overflow::Fail:
                ++dropped_;
                last_ = ExecError::Overflow;
                Unlock();
                return false;
            case detail::Overflow::DropOldest:
            case detail::Overflow::CoalesceByKey:
                buf_[0].~Entry();
                for (size_t i = 1; i < count_; ++i) {
                    buf_[i - 1] = std::move(buf_[i]);
                }
                buf_[count_ - 1].~Entry();
                ::new (static_cast<void*>(&buf_[count_ - 1]))
                    Entry{k, std::move(v)};
                ++dropped_;
                Unlock();
                return true;
        }
        ++dropped_;
        Unlock();
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Pop(T& out) noexcept {
        Lock();
        if (count_ == 0) {
            Unlock();
            return false;
        }
        out = std::move(buf_[0].val);
        buf_[0].~Entry();
        for (size_t i = 1; i < count_; ++i) {
            buf_[i - 1] = std::move(buf_[i]);
        }
        // The last slot still holds a moved-from Entry: destroy it.
        buf_[count_ - 1].~Entry();
        --count_;
        Unlock();
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Clear() noexcept {
        Lock();
        ClearLocked();
        Unlock();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Size() const noexcept {
        Lock();
        const size_t n = count_;
        Unlock();
        return n;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Capacity() const noexcept {
        Lock();
        const size_t n = cap_;
        Unlock();
        return n;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Dropped() const noexcept {
        Lock();
        const size_t n = dropped_;
        Unlock();
        return n;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ExecError LastError() const noexcept {
        Lock();
        const ExecError e = last_;
        Unlock();
        return e;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Empty() const noexcept {
        Lock();
        const bool e = count_ == 0;
        Unlock();
        return e;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Full() const noexcept {
        Lock();
        const bool f = cap_ > 0 && count_ >= cap_;
        Unlock();
        return f;
    }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline EventBuffer<T> MakeEventBuffer(size_t cap,
                                      detail::Overflow pol = detail::Overflow::DropOldest) noexcept {
    return EventBuffer<T>(cap, pol);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename Key, typename KeyFn>
inline KeyedEventBuffer<T, Key, KeyFn>
MakeKeyedEventBuffer(size_t cap, KeyFn keyfn,
                     detail::Overflow pol = detail::Overflow::DropOldest) noexcept {
    return KeyedEventBuffer<T, Key, KeyFn>(cap, keyfn, pol);
}

} // namespace fn::exec
