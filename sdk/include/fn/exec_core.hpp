#pragma once

// Core sender/receiver machinery for fn::exec (SAM-103 split; docs: docs/fn_runtime.md §7).
#include "fn/exec_sched.hpp"

#include "dota/detail/abi_autogen.hpp"
#include "dota/units.hpp"
#include "fn/crt.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"
#include "fn/stop_token.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <emmintrin.h>
#include <new>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fn::exec {
namespace detail {

struct SenderTag {};
struct ClosureTag {};

template <typename T>
concept IsSender = std::is_base_of_v<SenderTag, T> && requires { typename T::value_type; };

template <typename T>
concept IsPipeClosure = std::is_base_of_v<ClosureTag, T>;

template <typename Sched>
concept IsScheduler = requires(Sched& s, void (*fn)(void*) noexcept, void* ctx) {
    s.Enqueue(fn, ctx);
};

// Order-emission capability (task §5): a scheduler that may emit orders names
// `kCanEmitOrders == true` (GameTick, dota::PhaseScheduler<Orders>);
// Draw/Think/pool/snapshot schedulers name false. SAM-58 scope is this
// vocabulary plus the static verification below; runtime enforcement stays
// in dota::PhaseGate (Dispatch/SubmitPhased/FlushPhased admit Orders only).
// The requires-constrained phased emission verbs are SAM-60 scope (explicit
// §5 transfer): every such verb takes its delivery scheduler through
// RequireCanEmitOrders, so a Draw-phase chain fails to compile instead of
// emitting in the wrong phase.
template <typename Sched>
concept CanEmitOrders = IsScheduler<Sched> && Sched::kCanEmitOrders;

// Emission gate for §5: order-emission sites call this with their delivery
// scheduler. First callers are the SAM-60 phased verbs.
template <typename Sched>
constexpr void RequireCanEmitOrders() noexcept requires CanEmitOrders<Sched> {}

// Static half of the Draw ban, in non-test code: flipping any flag below
// breaks the build.
static_assert(CanEmitOrders<GameTickScheduler>,
              "main-tick continuations may emit orders");
static_assert(!CanEmitOrders<WorkerPoolScheduler>,
              "pool threads must not emit orders");
static_assert(!CanEmitOrders<LaneScheduler<Lane::Default>>,
              "pool lanes must not emit orders");
static_assert(!CanEmitOrders<SnapshotScheduler>,
              "snapshot readers must not emit orders");

// Typed sender (task §1: sender<T, E>): every exec sender declares its wire
// error type via `error_type`. Factories, adapters, type-erasure and
// terminals are generic over E, so domain errors (CastError/OrderError/...)
// travel natively (see the §1 note below).
template <typename T>
concept IsTypedSender = IsSender<T> && requires { typename T::error_type; };

// Wire error of S, or ExecError when S is untyped: keeps terminal failure
// diagnostics on the static_asserts below instead of a substitution failure
// in the trailing return type.
template <typename S, typename = void>
struct WireErrorOrExec {
    using type = ExecError;
};
template <typename S>
struct WireErrorOrExec<S, std::void_t<typename S::error_type>> {
    using type = typename S::error_type;
};

// Forward: Seconds since host boot via the controlled CRT clock; defined
// with the pipe machinery below. Negative when the clock is unavailable.
inline double ExecNowSec() noexcept;

// Event backpressure policy (design M5). Consumed by EventBuffer; the drain
// recipe for the event-subscription chain (.on().buffer().subscribe) is
// documented on EventBuffer (§17).
// Draw-phase senders must not emit orders — statically via
// detail::CanEmitOrders (requires-constrained SAM-60 verbs, explicit §5
// transfer) and at runtime via dota::PhaseGate (SAM-60); kCanEmitOrders
// names the capability next to the gate.
enum class Overflow : uint8_t {
    DropOldest = 0,  // keep newest N, drop the head
    DropNewest = 1,  // keep first N, drop arrivals while full
    Fail       = 2,  // push fails loudly, sender sees set_error(Overflow)
    CoalesceByKey = 3,  // merge by entity key, keep latest per key
};

// Error channel (§1: sender<T, E>): every exec sender declares its wire
// error type as `error_type` (see IsTypedSender).
//  - Domain errors are first-class on the wire: JustError(E) builds a native
//    sender<void, E>; AnySender<T, E>, AsyncSlot<T, E> and SyncWait* preserve
//    E end to end (CastError::BadCast arrives as BadCast, never as Failed).
//    Domain enums satisfy IsWireError (the None/Cancelled/Failed prefix feeds
//    the stopped channel and the control-code mapping below).
//  - Adapters propagate the wire E: single-child adapters (Then/ContinuesOn/
//    UponStopped/LetValue/LetStopped/StartsOn/With*/StoppedAs*/Bulk/Timeout/
//    Retry/Split/...) declare `error_type` from the child wire
//    (WireErrorOrExec<Child>) and their receivers take that E, so a domain-E
//    sender flows through unchanged; locally produced control codes
//    (DeadlineExceeded/WrongThread/Cancelled) map onto E via ToWireError.
//    UponError consumes the child error with f and speaks the child wire E
//    for its residual channel. Author Result<U, E2> errors inside Then/Upon*
//    map via MapAuthorError (exact when E2 is the wire E, degraded to the
//    wire Failed otherwise — the documented lossy boundary).
//  - Multi-arm adapters require one common wire E: WhenAll/WhenAny arms and
//    the let_value/let_stopped expansion sender must share the child wire E
//    (static_assert at each sender); let_error consumes the child error with
//    f, so its output wire is the recovery sender's E. A mismatch is a
//    compile-time error by structure (scoped enums do not convert) —
//    never a silent collapse.
//  - ToExecError survives only inside MapAuthorError (Then/Upon* unwrapping
//    author Result<U, E>); it is no longer on the factory/erasure/terminal
//    path. ToWireError maps ExecError control codes onto a domain wire
//    (Cancelled stays Cancelled, the rest degrade to the domain Failed —
//    those codes can only originate inside adapter control paths, never on
//    a native domain wire).
//
// Domain wire-error contract: a domain error enum shares the channel prefix
// (None/Cancelled/Failed) so the stopped channel and the ExecError control
// mapping have a well-defined target on every wire E.
template <typename E>
concept IsWireError = std::is_enum_v<E> && requires {
    { E::None } -> std::convertible_to<E>;
    { E::Cancelled } -> std::convertible_to<E>;
    { E::Failed } -> std::convertible_to<E>;
};

// Control-code mapping ExecError -> wire E. Identity for ExecError; on a
// domain wire Cancelled stays Cancelled and every other control code degrades
// to the domain Failed (see the §1 note above for why nothing else can occur
// there natively).
template <typename E>
constexpr E ToWireError(ExecError e) noexcept {
    if constexpr (std::is_same_v<E, ExecError>) {
        return e;
    } else {
        static_assert(IsWireError<E>,
                      "domain wire errors must provide None/Cancelled/Failed");
        switch (e) {
            case ExecError::None: return E::None;
            case ExecError::Cancelled: return E::Cancelled;
            default: return E::Failed;
        }
    }
}

inline constexpr ExecError ToExecError(ExecError e) noexcept { return e; }

template <typename E>
requires (!std::is_same_v<std::remove_cvref_t<E>, ExecError>)
inline constexpr ExecError ToExecError(const E&) noexcept {
    return ExecError::Failed;
}

// Author-error mapping into the wire E (§1): a Result<U, E2> produced by
// author code inside Then/Upon* maps exactly when E2 is the wire E, and
// degrades through the ExecError control mapping otherwise (cross-domain
// author codes land on the wire Failed — the documented lossy boundary,
// the same collapse ToExecError always performed). Native wire errors
// always take the same-type path, so they never collapse.
template <typename E, typename E2>
constexpr E MapAuthorError(const E2& e) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<E2>, E>) {
        return e;
    } else {
        return ToWireError<E>(ToExecError(e));
    }
}

// Mapping contract, machine-checked (§1): ExecError is the identity wire;
// a domain wire keeps Cancelled/None and degrades every other control code
// to the domain Failed (those codes can only originate inside
// ExecError-channel machinery, never on a native domain wire).
static_assert(IsWireError<ExecError> && IsWireError<CastError> &&
              IsWireError<OrderError>);
static_assert(ToWireError<ExecError>(ExecError::WrongThread) ==
              ExecError::WrongThread);
static_assert(ToWireError<CastError>(ExecError::Cancelled) ==
              CastError::Cancelled);
static_assert(ToWireError<CastError>(ExecError::Timeout) == CastError::Failed);
static_assert(ToWireError<OrderError>(ExecError::DeadlineExceeded) ==
              OrderError::Failed);
static_assert(ToWireError<OrderError>(ExecError::None) == OrderError::None);

// Per-module game-thread quantum (design 6.6). Owned explicitly by the module
// (member/HotState slot) — no hidden global state. The plugin tick driver
// stamps NextTick() once per Tick; scheduler dispatch consults it and
// re-enqueues over-budget continuations for the next tick instead of blowing
// the budget. Default: 2 ms/tick. Low-level equivalent: compare ExecNowSec()
// against your own stamp before emitting.
struct TickQuantum {
    int64_t  budget_ns     = 2000000;
    double   tick_start_sec = -1.0;
    uint64_t tick           = 0;

    void NextTick(double now_sec, uint64_t t) noexcept {
        tick_start_sec = now_sec;
        tick           = t;
    }

    bool OverBudget(double now_sec) const noexcept {
        if (tick_start_sec < 0.0 || now_sec < 0.0) return false;
        const double elapsed = now_sec - tick_start_sec;
        return elapsed * 1e9 > static_cast<double>(budget_ns);
    }
};

// Default stop-source (SAM-58 §3): chains without an explicit WithStop still
// observe this process-wide source, so unload/reload cancels them. The plugin
// init path calls ResetDefaultStop(); the unload path calls
// RequestDefaultStop() (and the host cancels by owner via
// Jobs_CancelByOwner, which covers already-enqueued jobs). WithStop overrides
// the default for a subtree. One instance program-wide (inline function
// local); header-only, no TLS, no heap — COFF-safe.
// Known gap (§3): schedulers check stop before task start, but there is no
// per-task Jobs_YieldNow stop/deadline poll yet — that verb arrives with
// Jobs ABI v2 ([2/8]). Until then long tasks poll Env::stop (or the default
// token) at their own safe points; non-polling tasks still cancel honestly
// at the next adapter boundary via the Redirect* guards.
inline std::atomic<bool>& DefaultStopFlag() noexcept {
    static std::atomic<bool> flag{false};
    return flag;
}

inline void RequestDefaultStop() noexcept {
    DefaultStopFlag().store(true, std::memory_order_release);
}

inline void ResetDefaultStop() noexcept {
    DefaultStopFlag().store(false, std::memory_order_release);
}

inline ::fn::StopToken DefaultStopToken() noexcept {
    return ::fn::StopToken{&DefaultStopFlag()};
}

// Receiver environment: flows terminal -> sender at connect time (P2300 env).
// Every intermediate receiver forwards its downstream env; With* adaptors
// override one field. Empty env (no explicit stop, no deadline, no quantum,
// owner 0) still observes the default stop-source above.
struct Env {
    ::fn::StopToken stop{};
    double          deadline_sec = -1.0;  // <0: none; ExecNowSec() clock
    TickQuantum*    quantum      = nullptr;
    uint64_t        owner        = 0;  // 0: g_PluginOwnerToken
    uint8_t         affinity     = 0;  // Affinity of the delivering scheduler
};

inline const Env& EmptyEnv() noexcept {
    static const Env kEmpty{};
    return kEmpty;
}

template <typename Rcvr>
concept HasEnvGetter = requires(const Rcvr& r) { r.GetEnv(); };

// GetEnvOf works for any receiver: ours expose GetEnv(), foreign ones get
// the empty env (no stop/deadline — same as before SAM-58).
template <typename Rcvr>
inline const Env& GetEnvOf(const Rcvr& r) noexcept {
    if constexpr (HasEnvGetter<Rcvr>) {
        return r.GetEnv();
    } else {
        return EmptyEnv();
    }
}

inline bool IsStopRequested(const Env& e) noexcept {
    // Explicit token first, then the process-wide default (unload/reload).
    return e.stop.stop_requested() ||
           DefaultStopFlag().load(std::memory_order_acquire);
}

// No clock (ExecNowSec < 0, exotic host) means "cannot know" — never expire.
inline bool IsExpired(const Env& e) noexcept {
    if (e.deadline_sec < 0.0) return false;
    const double now = ExecNowSec();
    if (now < 0.0) return false;
    return now >= e.deadline_sec;
}

inline bool TickOverBudget(const Env& e) noexcept {
    if (!e.quantum) return false;
    return e.quantum->OverBudget(ExecNowSec());
}

// Channel-entry guards (cooperative, honest cancellation): a task that never
// polls the token still has its result redirected to set_stopped at the next
// adapter boundary. Stop wins over error; deadline only redirects the value
// channel (an upstream error is more specific than our expiry). Every adapter
// State (and RetryOp, which is its own state) declares `error_type` — the
// wire E the adapter speaks (§1) — so the locally produced DeadlineExceeded
// maps onto the downstream wire instead of leaking an ExecError literal into
// a domain channel.
// Low-level equivalent: if (env.stop.stop_requested()) downstream.SetStopped().
template <typename StateT>
inline bool RedirectValueEntry(StateT* state) noexcept {
    if (IsStopRequested(state->env)) {
        state->rcvr.SetStopped();
        return true;
    }
    if (IsExpired(state->env)) {
        state->rcvr.SetError(ToWireError<typename StateT::error_type>(
            ExecError::DeadlineExceeded));
        return true;
    }
    return false;
}

template <typename StateT>
inline bool RedirectTerminalEntry(StateT* state) noexcept {
    if (IsStopRequested(state->env)) {
        state->rcvr.SetStopped();
        return true;
    }
    return false;
}

template <typename Sched>
concept HasEnqueueOwned = requires(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) {
    Sched::EnqueueOwned(fn, ctx, owner);
};

// Scheduler dispatch with the owner token from Env (start_detached(s, owner)
// sets it; 0 falls back to the module token). Low-level equivalent:
// g_Api->Jobs_EnqueueAsync/MainTick(fn, ctx, owner).
template <typename Sched>
inline bool TickDeliveryAvailable() noexcept {
    if constexpr (!Sched::kIsMainTick) return true;
    const auto* api = ::dota::detail::g_Api;
    return api && api->Jobs_EnqueueMainTick;
}

inline bool OnMainThread() noexcept {
    const auto* api = ::dota::detail::g_Api;
    return !api || !api->Jobs_IsMainThread || api->Jobs_IsMainThread();
}

// Affinity guard (§5): a main-tick scheduler with no host tick verb,
// running off the main thread, cannot honor tick affinity — report
// set_error(WrongThread) instead of silently running inline. The host-side
// enqueue check lands with Jobs ABI v2 ([2/8]); this branch catches the
// fallback path. Pool/Any schedulers never violate (return false).
template <typename Sched>
inline bool TickAffinityViolated() noexcept {
    if constexpr (!Sched::kIsMainTick) return false;
    else return !TickDeliveryAvailable<Sched>() && !OnMainThread();
}

template <typename Sched>
inline void EnqueueVia(Sched& sched, void (*fn)(void*) noexcept, void* ctx,
                       const Env& env) noexcept {
    uint64_t owner = env.owner;
    if (owner == 0) owner = ::dota::detail::g_PluginOwnerToken;
    if constexpr (HasEnqueueOwned<Sched>) {
        Sched::EnqueueOwned(fn, ctx, owner);
    } else {
        sched.Enqueue(fn, ctx);
    }
}

// Returns true when the continuation was deferred to the next tick: the
// caller must skip its body. Only main-tick schedulers defer; pool work
// always runs (the pool has no tick boundary).
template <typename Sched>
inline bool MaybeDeferTick(Sched& sched, void (*fn)(void*) noexcept, void* ctx,
                           const Env& env) noexcept {
    if constexpr (Sched::kIsMainTick) {
        if (TickOverBudget(env)) {
            EnqueueVia(sched, fn, ctx, env);
            return true;
        }
    }
    return false;
}

// Idempotence trait for retry(): senders opt in via kIsIdempotent; foreign
// senders default to false (conservative — retry refuses instead of
// double-firing a side effect).
template <typename S>
concept HasIdempotentFlag = requires { S::kIsIdempotent; };

template <typename S>
struct SenderIsIdempotent {
    static constexpr bool value = HasIdempotentFlag<S> && S::kIsIdempotent;
};

// ==================== Value Storage Slot (supports void & non-default types) ====================
template <typename T>
struct ValueSlot {
    alignas(T) uint8_t buf[sizeof(T)]{};
    bool has = false;

    constexpr ValueSlot() noexcept = default;
    ValueSlot(const ValueSlot&) = delete;
    ValueSlot& operator=(const ValueSlot&) = delete;
    ~ValueSlot() noexcept { Reset(); }

    T*       Ptr() noexcept { return reinterpret_cast<T*>(buf); }
    const T* Ptr() const noexcept { return reinterpret_cast<const T*>(buf); }

    void Reset() noexcept {
        if (has) {
            if constexpr (!std::is_trivially_destructible_v<T>) {
                Ptr()->~T();
            }
            has = false;
        }
    }

    template <typename... Args>
    void Emplace(Args&&... args) noexcept {
        Reset();
        ::new (static_cast<void*>(buf)) T(std::forward<Args>(args)...);
        has = true;
    }

    T Take() noexcept {
        return std::move(*Ptr());
    }
};

template <>
struct ValueSlot<void> {};

// ==================== Tuple Unpack & Result Trait Helpers ====================
template <typename T>
struct IsExecResult : std::false_type {};
// Any ::fn::Result<U, E> unwraps: the author error maps into the wire E
// through MapAuthorError at the SetError site (exact when E is the wire E,
// degraded to the wire Failed otherwise).
template <typename U, typename E>
struct IsExecResult<::fn::Result<U, E>> : std::true_type {};

template <typename T>
struct IsFnTuple : std::false_type {};
template <typename... Ts>
struct IsFnTuple<::fn::Tuple<Ts...>> : std::true_type {};

template <typename Fn, typename TupleT>
struct CanUnpackTuple : std::false_type {};

template <typename Fn, typename... Ts>
struct CanUnpackTuple<Fn, ::fn::Tuple<Ts...>>
    : std::bool_constant<std::is_invocable_v<Fn&, Ts&&...>> {};

template <typename Fn, typename TupleT>
struct UnpackTupleResult;

template <typename Fn, typename... Ts>
struct UnpackTupleResult<Fn, ::fn::Tuple<Ts...>> {
    using type = std::invoke_result_t<Fn&, Ts&&...>;
};

template <typename Fn, typename T0>
inline decltype(auto) ApplyFnTuple(Fn& fn, ::fn::Tuple<T0>&& t) noexcept {
    return fn(std::move(t._0));
}
template <typename Fn, typename T0, typename T1>
inline decltype(auto) ApplyFnTuple(Fn& fn, ::fn::Tuple<T0, T1>&& t) noexcept {
    return fn(std::move(t._0), std::move(t._1));
}
template <typename Fn, typename T0, typename T1, typename T2>
inline decltype(auto) ApplyFnTuple(Fn& fn, ::fn::Tuple<T0, T1, T2>&& t) noexcept {
    return fn(std::move(t._0), std::move(t._1), std::move(t._2));
}
template <typename Fn, typename T0, typename T1, typename T2, typename T3>
inline decltype(auto) ApplyFnTuple(Fn& fn, ::fn::Tuple<T0, T1, T2, T3>&& t) noexcept {
    return fn(std::move(t._0), std::move(t._1), std::move(t._2), std::move(t._3));
}
template <typename Fn, typename T0, typename T1, typename T2, typename T3, typename T4>
inline decltype(auto) ApplyFnTuple(Fn& fn, ::fn::Tuple<T0, T1, T2, T3, T4>&& t) noexcept {
    return fn(std::move(t._0), std::move(t._1), std::move(t._2), std::move(t._3), std::move(t._4));
}
template <typename Fn, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
inline decltype(auto) ApplyFnTuple(Fn& fn, ::fn::Tuple<T0, T1, T2, T3, T4, T5>&& t) noexcept {
    return fn(std::move(t._0), std::move(t._1), std::move(t._2), std::move(t._3), std::move(t._4),
              std::move(t._5));
}
template <typename Fn, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
inline decltype(auto) ApplyFnTuple(Fn& fn, ::fn::Tuple<T0, T1, T2, T3, T4, T5, T6>&& t) noexcept {
    return fn(std::move(t._0), std::move(t._1), std::move(t._2), std::move(t._3), std::move(t._4),
              std::move(t._5), std::move(t._6));
}
template <typename Fn, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
inline decltype(auto) ApplyFnTuple(Fn& fn, ::fn::Tuple<T0, T1, T2, T3, T4, T5, T6, T7>&& t) noexcept {
    return fn(std::move(t._0), std::move(t._1), std::move(t._2), std::move(t._3), std::move(t._4),
              std::move(t._5), std::move(t._6), std::move(t._7));
}

template <typename Fn, typename ChildVal>
struct ThenInvokeTraits {
    static_assert(std::is_invocable_v<Fn&, ChildVal&&> ||
                      std::is_invocable_v<Fn&, ChildVal&> ||
                      CanUnpackTuple<Fn, ChildVal>::value,
                  "fn::exec::Then callable is not invocable with upstream sender's value_type");

    static consteval auto DeduceInvokeType() noexcept {
        if constexpr (std::is_invocable_v<Fn&, ChildVal&&>) {
            return std::type_identity<std::invoke_result_t<Fn&, ChildVal&&>>{};
        } else if constexpr (std::is_invocable_v<Fn&, ChildVal&>) {
            return std::type_identity<std::invoke_result_t<Fn&, ChildVal&>>{};
        } else {
            return std::type_identity<typename UnpackTupleResult<Fn, ChildVal>::type>{};
        }
    }

    using raw_invoke_t = std::remove_cvref_t<typename decltype(DeduceInvokeType())::type>;
};

template <typename Fn>
struct ThenInvokeTraits<Fn, void> {
    static_assert(std::is_invocable_v<Fn&>,
                  "fn::exec::Then callable must take 0 arguments for a void sender");
    using raw_invoke_t = std::remove_cvref_t<std::invoke_result_t<Fn&>>;
};

template <typename RawRet>
struct UnwrapExecValue {
    using type = RawRet;
};
template <typename U, typename E>
struct UnwrapExecValue<::fn::Result<U, E>> {
    using type = U;
};

// ==================== 1. Just Sender ====================
template <typename T, typename Rcvr>
struct JustOp {
    T    val;
    Rcvr rcvr;
    Env  env{};

    template <typename V, typename R>
    JustOp(V&& v, R&& r) noexcept : val(std::forward<V>(v)), rcvr(std::forward<R>(r)) {
        env = GetEnvOf(rcvr);
    }

    JustOp(const JustOp&) = delete;
    JustOp& operator=(const JustOp&) = delete;
    JustOp(JustOp&&) = delete;
    JustOp& operator=(JustOp&&) = delete;

    void Start() noexcept {
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        if (IsExpired(env)) {
            rcvr.SetError(ExecError::DeadlineExceeded);
            return;
        }
        rcvr.SetValue(std::move(val));
    }
};

template <typename Rcvr>
struct JustVoidOp {
    Rcvr rcvr;
    Env  env{};

    template <typename R>
    explicit JustVoidOp(R&& r) noexcept : rcvr(std::forward<R>(r)) {
        env = GetEnvOf(rcvr);
    }

    JustVoidOp(const JustVoidOp&) = delete;
    JustVoidOp& operator=(const JustVoidOp&) = delete;
    JustVoidOp(JustVoidOp&&) = delete;
    JustVoidOp& operator=(JustVoidOp&&) = delete;

    void Start() noexcept {
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        if (IsExpired(env)) {
            rcvr.SetError(ExecError::DeadlineExceeded);
            return;
        }
        rcvr.SetValue();
    }
};

template <typename T>
struct JustSender : SenderTag {
    using value_type = T;
    using error_type = ExecError;
    static constexpr bool kNeedsMainTick = false;
    static constexpr bool kIsIdempotent = true;
    T val;

    template <typename Rcvr>
    JustOp<T, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return JustOp<T, Rcvr>{std::move(val), std::move(rcvr)};
    }

    template <typename Rcvr>
    requires std::is_copy_constructible_v<T>
    JustOp<T, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return JustOp<T, Rcvr>{val, std::move(rcvr)};
    }
};

template <>
struct JustSender<void> : SenderTag {
    using value_type = void;
    using error_type = ExecError;
    static constexpr bool kNeedsMainTick = false;
    static constexpr bool kIsIdempotent = true;

    template <typename Rcvr>
    JustVoidOp<Rcvr> Connect(Rcvr rcvr) const noexcept {
        return JustVoidOp<Rcvr>{std::move(rcvr)};
    }
};

// ==================== 2. Schedule Sender ====================
template <typename Sched, typename Rcvr>
struct ScheduleOp {
    Sched sched;
    Rcvr  rcvr;
    Env   env{};

    template <typename S, typename R>
    ScheduleOp(S&& s, R&& r) noexcept : sched(std::forward<S>(s)), rcvr(std::forward<R>(r)) {
        env = GetEnvOf(rcvr);
    }

    ScheduleOp(const ScheduleOp&) = delete;
    ScheduleOp& operator=(const ScheduleOp&) = delete;
    ScheduleOp(ScheduleOp&&) = delete;
    ScheduleOp& operator=(ScheduleOp&&) = delete;

    static void Dispatch(void* ctx) noexcept {
        auto* self = static_cast<ScheduleOp*>(ctx);
        if (MaybeDeferTick(self->sched, &Dispatch, ctx, self->env)) return;
        if (IsStopRequested(self->env)) {
            self->rcvr.SetStopped();
            return;
        }
        if (IsExpired(self->env)) {
            self->rcvr.SetError(ExecError::DeadlineExceeded);
            return;
        }
        self->rcvr.SetValue();
    }

    void Start() noexcept {
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        if (TickAffinityViolated<Sched>()) {
            rcvr.SetError(ExecError::WrongThread);
            return;
        }
        EnqueueVia(sched, &Dispatch, this, env);
    }
};

template <typename Sched>
struct ScheduleSender : SenderTag {
    using value_type = void;
    using error_type = ExecError;
    static constexpr bool kNeedsMainTick = Sched::kIsMainTick;
    static constexpr bool kIsIdempotent = true;
    Sched sched;

    template <typename Rcvr>
    ScheduleOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return ScheduleOp<Sched, Rcvr>{std::move(sched), std::move(rcvr)};
    }

    template <typename Rcvr>
    requires std::is_copy_constructible_v<Sched>
    ScheduleOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return ScheduleOp<Sched, Rcvr>{sched, std::move(rcvr)};
    }
};

// ==================== 3. ContinuesOn Sender ====================
template <typename Sched, typename ValT, typename Rcvr, typename ErrT>
struct ContinuesOnState {
    enum class Outcome : uint8_t { None = 0, Value = 1, Error = 2, Stopped = 3 };

    using error_type = ErrT;  // §1: the child wire E this adapter propagates

    Sched           sched;
    Rcvr            rcvr;
    Env             env{};
    ValueSlot<ValT> val{};
    ErrT            err{};
    Outcome         outcome = Outcome::None;

    static void Dispatch(void* raw) noexcept {
        auto* self = static_cast<ContinuesOnState*>(raw);
        if (MaybeDeferTick(self->sched, &Dispatch, raw, self->env)) return;
        if (RedirectTerminalEntry(self)) return;
        if (self->outcome == Outcome::Value) {
            if (IsExpired(self->env)) {
                self->rcvr.SetError(ToWireError<ErrT>(ExecError::DeadlineExceeded));
            } else if constexpr (std::is_void_v<ValT>) {
                self->rcvr.SetValue();
            } else {
                self->rcvr.SetValue(self->val.Take());
            }
        } else if (self->outcome == Outcome::Error) {
            self->rcvr.SetError(self->err);
        } else {
            self->rcvr.SetStopped();
        }
    }

    void ScheduleDispatch() noexcept {
        if (TickAffinityViolated<Sched>()) {
            rcvr.SetError(ToWireError<ErrT>(ExecError::WrongThread));
            return;
        }
        EnqueueVia(sched, &Dispatch, this, env);
    }
};

template <typename StateT, typename ValT>
struct ContinuesOnReceiver {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    template <typename U>
    void SetValue(U&& v) noexcept {
        if (RedirectValueEntry(state)) return;
        state->val.Emplace(std::forward<U>(v));
        state->outcome = StateT::Outcome::Value;
        state->ScheduleDispatch();
    }

    void SetError(typename StateT::error_type e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->err     = e;
        state->outcome = StateT::Outcome::Error;
        state->ScheduleDispatch();
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->outcome = StateT::Outcome::Stopped;
        state->ScheduleDispatch();
    }
};

template <typename StateT>
struct ContinuesOnReceiver<StateT, void> {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    void SetValue() noexcept {
        if (RedirectValueEntry(state)) return;
        state->outcome = StateT::Outcome::Value;
        state->ScheduleDispatch();
    }

    void SetError(typename StateT::error_type e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->err     = e;
        state->outcome = StateT::Outcome::Error;
        state->ScheduleDispatch();
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->outcome = StateT::Outcome::Stopped;
        state->ScheduleDispatch();
    }
};

template <typename Child, typename Sched, typename Rcvr>
struct ContinuesOnOp {
    using ValT     = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = ContinuesOnState<Sched, ValT, Rcvr, ErrT>;
    using RcvrT    = ContinuesOnReceiver<StateT, ValT>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename S, typename R>
    ContinuesOnOp(C&& c, S&& s, R&& r) noexcept
        : ContinuesOnOp(std::forward<C>(c), std::forward<S>(s),
                         std::forward<R>(r), SeedEnv(r)) {}

    template <typename C, typename S, typename R>
    ContinuesOnOp(C&& c, S&& s, R&& r, const Env& e) noexcept
        : state{std::forward<S>(s), std::forward<R>(r), e},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    ContinuesOnOp(const ContinuesOnOp&) = delete;
    ContinuesOnOp& operator=(const ContinuesOnOp&) = delete;
    ContinuesOnOp(ContinuesOnOp&&) = delete;
    ContinuesOnOp& operator=(ContinuesOnOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Child, typename Sched>
struct ContinuesOnSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick ||
        std::remove_cvref_t<Sched>::kIsMainTick;
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<Child>>::value;
    Child child;
    Sched sched;

    template <typename Rcvr>
    ContinuesOnOp<Child&&, Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return ContinuesOnOp<Child&&, Sched, Rcvr>(std::move(child), std::move(sched), std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Sched>)
    ContinuesOnOp<const Child&, Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return ContinuesOnOp<const Child&, Sched, Rcvr>(child, sched, std::move(rcvr));
    }
};

template <typename Sched>
struct ContinuesOnClosure : ClosureTag {
    Sched sched;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return ContinuesOnSender<std::decay_t<Sender>, Sched>{{}, std::forward<Sender>(s), std::move(sched)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Sched>)
    constexpr auto operator()(Sender&& s) const& {
        return ContinuesOnSender<std::decay_t<Sender>, Sched>{{}, std::forward<Sender>(s), sched};
    }
};

// ==================== 4. Then Sender ====================
template <typename Fn, typename Rcvr, typename ErrT>
struct ThenState {
    using error_type = ErrT;  // §1: the child wire E this adapter propagates

    Fn   fn;
    Rcvr rcvr;
    Env  env{};
};

template <typename StateT, typename ChildVal>
struct ThenReceiver {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    template <typename V>
    void SetValue(V&& v) noexcept {
        if (RedirectValueEntry(state)) return;
        using FnT    = decltype(state->fn);
        using RawRet = typename ThenInvokeTraits<std::remove_reference_t<FnT>, ChildVal>::raw_invoke_t;

        auto invoke_fn = [&]() noexcept -> decltype(auto) {
            if constexpr (std::is_invocable_v<FnT&, ChildVal&&>) {
                return state->fn(std::forward<V>(v));
            } else if constexpr (std::is_invocable_v<FnT&, ChildVal&>) {
                return state->fn(v);
            } else {
                ChildVal tup(std::forward<V>(v));
                return ApplyFnTuple(state->fn, std::move(tup));
            }
        };

        if constexpr (std::is_void_v<RawRet>) {
            invoke_fn();
            state->rcvr.SetValue();
        } else if constexpr (IsExecResult<RawRet>::value) {
            auto res = invoke_fn();
            if (res.IsOk()) {
                if constexpr (std::is_void_v<typename RawRet::value_type>) {
                    state->rcvr.SetValue();
                } else {
                    state->rcvr.SetValue(std::move(res.Value()));
                }
            } else {
                state->rcvr.SetError(
                    MapAuthorError<typename StateT::error_type>(res.Error()));
            }
        } else {
            state->rcvr.SetValue(invoke_fn());
        }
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
struct ThenReceiver<StateT, void> {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    void SetValue() noexcept {
        if (RedirectValueEntry(state)) return;
        using FnT    = decltype(state->fn);
        using RawRet = typename ThenInvokeTraits<std::remove_reference_t<FnT>, void>::raw_invoke_t;

        if constexpr (std::is_void_v<RawRet>) {
            state->fn();
            state->rcvr.SetValue();
        } else if constexpr (IsExecResult<RawRet>::value) {
            auto res = state->fn();
            if (res.IsOk()) {
                if constexpr (std::is_void_v<typename RawRet::value_type>) {
                    state->rcvr.SetValue();
                } else {
                    state->rcvr.SetValue(std::move(res.Value()));
                }
            } else {
                state->rcvr.SetError(
                    MapAuthorError<typename StateT::error_type>(res.Error()));
            }
        } else {
            state->rcvr.SetValue(state->fn());
        }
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
struct ThenOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = ThenState<Fn, Rcvr, ErrT>;
    using RcvrT    = ThenReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename F, typename R>
    ThenOp(C&& c, F&& f, R&& r) noexcept
        : ThenOp(std::forward<C>(c), std::forward<F>(f), std::forward<R>(r),
                 SeedEnv(r)) {}

    template <typename C, typename F, typename R>
    ThenOp(C&& c, F&& f, R&& r, const Env& e) noexcept
        : state{std::forward<F>(f), std::forward<R>(r), e},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    ThenOp(const ThenOp&) = delete;
    ThenOp& operator=(const ThenOp&) = delete;
    ThenOp(ThenOp&&) = delete;
    ThenOp& operator=(ThenOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Child, typename Fn>
struct ThenSender : SenderTag {
    using raw_ret_t  = typename ThenInvokeTraits<Fn, typename Child::value_type>::raw_invoke_t;
    using value_type = typename UnwrapExecValue<raw_ret_t>::type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    // Then runs arbitrary author code: never implicitly idempotent. Wrap with
    // as_idempotent() when the callable is verified side-effect-free.
    static constexpr bool kIsIdempotent = false;

    Child child;
    Fn    fn;

    template <typename Rcvr>
    ThenOp<Child&&, Fn, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return ThenOp<Child&&, Fn, Rcvr>(std::move(child), std::move(fn), std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Fn>)
    ThenOp<const Child&, Fn, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return ThenOp<const Child&, Fn, Rcvr>(child, fn, std::move(rcvr));
    }
};

template <typename Fn>
struct ThenClosure : ClosureTag {
    Fn fn;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return ThenSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s), std::move(fn)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Fn>)
    constexpr auto operator()(Sender&& s) const& {
        return ThenSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s), fn};
    }
};


// ==================== 7. SyncWait State & Receiver ====================
template <typename ValueT>
struct SyncWaitState {
    std::atomic<bool>              done{false};
    Option<Result<ValueT, ExecError>> result{};
};

template <typename ValueT>
struct SyncWaitReceiver {
    SyncWaitState<ValueT>* state;
    Env env{};

    const Env& GetEnv() const noexcept { return env; }

    template <typename U>
    requires (!std::is_void_v<ValueT>)
    void SetValue(U&& v) noexcept {
        state->result = Result<ValueT, ExecError>::MakeOk(std::forward<U>(v));
        state->done.store(true, std::memory_order_release);
    }

    void SetValue() noexcept requires std::is_void_v<ValueT> {
        state->result = Result<void, ExecError>::MakeOk();
        state->done.store(true, std::memory_order_release);
    }

    void SetError(ExecError err) noexcept {
        state->result = Result<ValueT, ExecError>::MakeErr(err);
        state->done.store(true, std::memory_order_release);
    }

    void SetStopped() noexcept {
        state->result = Result<ValueT, ExecError>::MakeErr(ExecError::Cancelled);
        state->done.store(true, std::memory_order_release);
    }
};

// ==================== 8. AsyncSlot Allocation & Refcounted Control Block ====================
inline void* ExecAlloc(size_t bytes, size_t align, uint8_t& out_kind) noexcept {
    const size_t al = align < alignof(void*) ? alignof(void*) : align;
    if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaAlloc &&
        ::dota::detail::g_Api->Crt_QuotaFree) {
        out_kind = 1u;
        return ::dota::detail::g_Api->Crt_QuotaAlloc(bytes, al);
    }
    if (::dota::detail::g_Api && ::dota::detail::g_Api->Mem_Alloc &&
        ::dota::detail::g_Api->Mem_Free) {
        out_kind = 2u;
        return ::dota::detail::g_Api->Mem_Alloc(bytes, al);
    }
#if !defined(DOTA_BUILD_COFF) && !defined(DOTA_TARGET_COFF)
    out_kind = 3u;
    return ::operator new(bytes, std::align_val_t(al), std::nothrow);
#else
    out_kind = 0u;
    return nullptr;
#endif
}

inline void ExecFree(void* p, size_t bytes, size_t align, uint8_t kind) noexcept {
    if (!p) return;
    const size_t al = align < alignof(void*) ? alignof(void*) : align;
    if (kind == 1u) {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Crt_QuotaFree) {
            ::dota::detail::g_Api->Crt_QuotaFree(p, bytes, al);
        }
    } else if (kind == 2u) {
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Mem_Free) {
            ::dota::detail::g_Api->Mem_Free(p);
        }
    }
#if !defined(DOTA_BUILD_COFF) && !defined(DOTA_TARGET_COFF)
    else if (kind == 3u) {
        ::operator delete(p, std::align_val_t(al));
    }
#endif
}

enum class SlotStatus : uint8_t {
    Empty   = 0,
    Pending = 1,
    Ready   = 2,
};

template <typename T, typename E = ExecError>
struct SlotShared {
    std::atomic<uint32_t>             refs{2};
    std::atomic<uint8_t>              status{static_cast<uint8_t>(SlotStatus::Pending)};
    std::atomic<bool>                 cancelled{false};
    Option<Result<T, E>>              result{};
    void*                             raw_block   = nullptr;
    size_t                            alloc_bytes = 0;
    size_t                            alloc_align = 0;
    uint8_t                           alloc_kind  = 0;
    void (*destroy_fn)(void* block, size_t bytes, size_t align, uint8_t kind) noexcept = nullptr;
};

template <typename T, typename E>
inline void ReleaseSlotShared(SlotShared<T, E>* s) noexcept {
    if (!s) return;
    if (s->refs.fetch_sub(1u, std::memory_order_acq_rel) == 1u) {
        void* const  raw   = s->raw_block;
        const size_t bytes = s->alloc_bytes;
        const size_t align = s->alloc_align;
        const uint8_t kind = s->alloc_kind;
        auto* const  dfn   = s->destroy_fn;
        if (dfn) {
            dfn(raw, bytes, align, kind);
        }
    }
}

template <typename T, typename E = ExecError>
struct SlotReceiver {
    SlotShared<T, E>* shared;
    Env env{};

    const Env& GetEnv() const noexcept { return env; }

    template <typename U>
    requires (!std::is_void_v<T>)
    void SetValue(U&& v) noexcept {
        if (!shared->cancelled.load(std::memory_order_acquire)) {
            shared->result = Result<T, E>::MakeOk(std::forward<U>(v));
            shared->status.store(static_cast<uint8_t>(SlotStatus::Ready), std::memory_order_release);
        }
        ReleaseSlotShared(shared);
    }

    void SetValue() noexcept requires std::is_void_v<T> {
        if (!shared->cancelled.load(std::memory_order_acquire)) {
            shared->result = Result<void, E>::MakeOk();
            shared->status.store(static_cast<uint8_t>(SlotStatus::Ready), std::memory_order_release);
        }
        ReleaseSlotShared(shared);
    }

    void SetError(E err) noexcept {
        if (!shared->cancelled.load(std::memory_order_acquire)) {
            shared->result = Result<T, E>::MakeErr(err);
            shared->status.store(static_cast<uint8_t>(SlotStatus::Ready), std::memory_order_release);
        }
        ReleaseSlotShared(shared);
    }

    void SetStopped() noexcept {
        if (!shared->cancelled.load(std::memory_order_acquire)) {
            shared->result =
                Result<T, E>::MakeErr(ToWireError<E>(ExecError::Cancelled));
            shared->status.store(static_cast<uint8_t>(SlotStatus::Ready), std::memory_order_release);
        }
        ReleaseSlotShared(shared);
    }
};

template <typename T, typename E, typename SenderArg>
struct TypedSlotBlock {
    SlotShared<T, E> shared{};
    using OpT = decltype(std::declval<SenderArg>().Connect(std::declval<SlotReceiver<T, E>>()));
    OpT op;

    explicit TypedSlotBlock(SenderArg s, size_t bytes, size_t align, uint8_t kind,
                            Env env = {}) noexcept
        : shared{},
          op(ConnectWithEnv(std::forward<SenderArg>(s), &shared, env)) {
        shared.raw_block   = this;
        shared.alloc_bytes = bytes;
        shared.alloc_align = align;
        shared.alloc_kind  = kind;
        shared.destroy_fn  = &Destroy;
    }

    static auto ConnectWithEnv(SenderArg s, SlotShared<T, E>* sh, Env env) noexcept {
        SlotReceiver<T, E> rec{sh};
        rec.env = env;
        return std::forward<SenderArg>(s).Connect(rec);
    }

    static void Destroy(void* block, size_t bytes, size_t align, uint8_t kind) noexcept {
        auto* self = static_cast<TypedSlotBlock*>(block);
        self->~TypedSlotBlock();
        ExecFree(self, bytes, align, kind);
    }
};

template <typename Sender, typename Closure>
requires (IsSender<std::remove_cvref_t<Sender>> &&
          IsPipeClosure<std::remove_cvref_t<Closure>>)
constexpr auto operator|(Sender&& s, Closure&& c) noexcept {
    return std::forward<Closure>(c)(std::forward<Sender>(s));
}

// N-ary WhenAll folds the tested 2-ary sender left, flattening one level
// per step: WhenAll(a, b, c) = Then(WhenAll(WhenAll(a, b), c), FlattenLeft).
// Only the left-nested shape Tuple<Tuple<As...>, B> needs flattening; void
// absorption never wraps, so every other shape (void, scalars, flat tuples
// after a void arm) passes through untouched. Spread via the Tuple's own
// ToStdTuple — no per-arity overload ladder.
// Low-level equivalent: 2-ary join, then re-pack one nesting level.
template <typename T>
struct FlattenLeft1 {
    using type = T;
};

template <typename... As, typename B>
struct FlattenLeft1<Tuple<Tuple<As...>, B>> {
    static_assert(sizeof...(As) < 8,
                  "fn::exec::WhenAll result needs a wider Tuple: extend "
                  "fn::Tuple before adding a 9th non-void arm");
    using type = Tuple<As..., B>;
};

template <typename T>
struct IsLeftNestedTuple : std::false_type {};

template <typename... As, typename B>
struct IsLeftNestedTuple<Tuple<Tuple<As...>, B>> : std::true_type {};

// Fully-peeled result type: Tuple<Tuple<As...>, B> -> Tuple<As..., B>,
// applied until flat. Anything else is already a final shape (void,
// scalars, flat tuples after a void arm).
template <typename T>
struct FlattenAllT {
    using type = T;
};

template <typename... As, typename B>
struct FlattenAllT<Tuple<Tuple<As...>, B>> {
    using type = typename FlattenAllT<Tuple<As..., B>>::type;
};

template <typename Tup>
constexpr auto FlattenNested(Tup&& t) noexcept ->
    typename FlattenLeft1<std::decay_t<Tup>>::type {
    using Flat = typename FlattenLeft1<std::decay_t<Tup>>::type;
    auto tail = std::move(t._1);
    return std::apply(
        [moved = std::move(tail)](auto&&... as) mutable noexcept -> Flat {
            return Flat{std::forward<decltype(as)>(as)...,
                        std::move(moved)};
        },
        std::move(t._0).ToStdTuple());
}

// Full left-nest peel: the raw fold nests once per non-void arm after the
// first, so one Then re-applies the one-level step until the Tuple is flat.
template <typename Tup>
constexpr auto FlattenAll(Tup&& t) noexcept ->
    typename FlattenAllT<std::decay_t<Tup>>::type {
    if constexpr (IsLeftNestedTuple<std::decay_t<Tup>>::value) {
        return FlattenAll(FlattenNested(std::forward<Tup>(t)));
    } else {
        return std::forward<Tup>(t);
    }
}

struct WhenAllFlattenLeft {
    void operator()() const noexcept {}
    template <typename T>
    auto operator()(T&& t) const noexcept {
        return FlattenAll(std::forward<T>(t));
    }
};

// Seconds since host boot via the controlled CRT clock (Clock_GetRealTime).
// Negative when the clock is unavailable: callers fall back to an
// unbounded spin on exotic hosts instead of inventing a time source
// (COFF .obj modules may not import QPC/GetTickCount).
inline double ExecNowSec() noexcept {
    const ::fn::CrtApi* crt = ::fn::detail::LoadCrt();
    if (crt && crt->NanoTime) {
        return crt->NanoTime();
    }
    return -1.0;
}

} // namespace detail

using detail::operator|;

// ==================== Public Sender Factories & Pipe Adaptors ====================
inline constexpr detail::JustSender<void> Just() noexcept {
    return {};
}

template <typename T>
constexpr auto Just(T&& val) noexcept {
    return detail::JustSender<std::decay_t<T>>{{}, std::forward<T>(val)};
}

template <typename T0, typename T1, typename... Rest>
requires (sizeof...(Rest) <= 6)
constexpr auto Just(T0&& v0, T1&& v1, Rest&&... rest) noexcept {
    using TupT = Tuple<std::decay_t<T0>, std::decay_t<T1>, std::decay_t<Rest>...>;
    return detail::JustSender<TupT>{{}, TupT{std::forward<T0>(v0), std::forward<T1>(v1), std::forward<Rest>(rest)...}};
}

template <detail::IsScheduler Sched>
constexpr auto Schedule(Sched sched) noexcept {
    return detail::ScheduleSender<std::decay_t<Sched>>{{}, std::move(sched)};
}

template <detail::IsScheduler Sched>
constexpr auto ContinuesOn(Sched sched) noexcept {
    return detail::ContinuesOnClosure<std::decay_t<Sched>>{{}, std::move(sched)};
}

template <typename Sender, detail::IsScheduler Sched>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto ContinuesOn(Sender&& s, Sched sched) noexcept {
    return detail::ContinuesOnSender<std::decay_t<Sender>, std::decay_t<Sched>>{
        {}, std::forward<Sender>(s), std::move(sched)};
}

template <typename Fn>
constexpr auto Then(Fn&& fn) noexcept {
    return detail::ThenClosure<std::decay_t<Fn>>{{}, std::forward<Fn>(fn)};
}

template <typename Sender, typename Fn>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto Then(Sender&& s, Fn&& fn) noexcept {
    return detail::ThenSender<std::decay_t<Sender>, std::decay_t<Fn>>{
        {}, std::forward<Sender>(s), std::forward<Fn>(fn)};
}

template <typename T = void, typename E = ExecError> class AsyncSlot;

// ==================== Consumers: SyncWaitTimeout, SyncWait & AsyncSlot ====================
// Terminals preserve the sender wire error (§1: sender<T, E>): the result is
// Result<ValueT, ErrT>, ExecError control codes (timeout) map via ToWireError.
template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
inline auto SyncWaitTimeout(Sender&& s, dota::Duration timeout,
                            detail::Env env = {}) noexcept
    -> Result<typename std::remove_cvref_t<Sender>::value_type,
              typename detail::WireErrorOrExec<
                  std::remove_cvref_t<Sender>>::type> {
    using SenderT = std::remove_cvref_t<Sender>;
    static_assert(detail::IsTypedSender<SenderT>,
                  "fn::exec terminal requires a typed sender (sender<T, E>): "
                  "the sender must declare 'using error_type = ...'");
    static_assert(detail::IsWireError<typename SenderT::error_type>,
                  "fn::exec terminal wire error must satisfy IsWireError "
                  "(None/Cancelled/Failed enumerators)");
    static_assert(!SenderT::kNeedsMainTick,
                  "fn::exec::SyncWait* cannot drive GameTick senders; use "
                  "AsyncSlot and drain them with host.Tick");
    if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_IsMainThread &&
        ::dota::detail::g_Api->Jobs_IsMainThread()) {
        FN_ASSERT(false, "fn::exec::SyncWait* must not run on the main thread");
    }
    using ValueT = typename SenderT::value_type;
    using ErrT   = typename SenderT::error_type;
    // Heap-backed slot (refcounted): on timeout we Cancel() and return while
    // an in-flight producer still holds its ref. Its late completion only
    // drops the result and frees the block, so a timeout can never leave a
    // dangling receiver behind (unlike a stack-allocated op).
    AsyncSlot<ValueT, ErrT> slot;
    if (!slot.Start(std::forward<Sender>(s), env)) {
        return Result<ValueT, ErrT>::MakeErr(
            detail::ToWireError<ErrT>(ExecError::Failed));
    }
    const double t0 = detail::ExecNowSec();
    const double budget =
        timeout.seconds >= 0.0f ? static_cast<double>(timeout.seconds) : -1.0;
    for (;;) {
        if (slot.IsReady())
            break;
        if (t0 >= 0.0 && budget >= 0.0) {
            if (detail::ExecNowSec() - t0 >= budget) {
                slot.Cancel();
                return Result<ValueT, ErrT>::MakeErr(
                    detail::ToWireError<ErrT>(ExecError::Timeout));
            }
        }
        _mm_pause();
    }
    auto taken = slot.TakeResult();
    if (taken.HasValue()) {
        return std::move(taken.Value());
    }
    return Result<ValueT, ErrT>::MakeErr(
        detail::ToWireError<ErrT>(ExecError::Failed));
}

// Legacy entry point, kept for compatibility: bounded at 30 s so a wedged
// pipeline surfaces Err(Timeout) instead of hanging the caller forever.
// Prefer SyncWaitTimeout with an explicit budget. Without a host clock
// (ExecNowSec() < 0) the budget cannot be measured and the wait is
// unbounded — same fallback as SyncWaitTimeout documents.
template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
inline auto SyncWait(Sender&& s) noexcept
    -> Result<typename std::remove_cvref_t<Sender>::value_type,
              typename detail::WireErrorOrExec<
                  std::remove_cvref_t<Sender>>::type> {
    return SyncWaitTimeout(std::forward<Sender>(s), dota::Duration{30.0f});
}

template <typename T, typename E>
class AsyncSlot {
    detail::SlotShared<T, E>* state_ = nullptr;

    void ReleaseState() noexcept {
        if (state_) {
            auto* s = state_;
            state_ = nullptr;
            detail::ReleaseSlotShared(s);
        }
    }

public:
    constexpr AsyncSlot() noexcept = default;

    AsyncSlot(const AsyncSlot&) = delete;
    AsyncSlot& operator=(const AsyncSlot&) = delete;

    AsyncSlot(AsyncSlot&& o) noexcept : state_(o.state_) {
        o.state_ = nullptr;
    }

    AsyncSlot& operator=(AsyncSlot&& o) noexcept {
        if (this != &o) {
            Cancel();
            state_   = o.state_;
            o.state_ = nullptr;
        }
        return *this;
    }

    ~AsyncSlot() noexcept {
        Cancel();
    }

    template <typename Sender>
    requires detail::IsSender<std::remove_cvref_t<Sender>>
    bool Start(Sender&& sender) noexcept {
        return Start(std::forward<Sender>(sender), detail::Env{});
    }

    template <typename Sender>
    requires detail::IsSender<std::remove_cvref_t<Sender>>
    bool Start(Sender&& sender, detail::Env env) noexcept {
        using SenderT   = std::remove_cvref_t<Sender>;
        using SenderVal = typename SenderT::value_type;
        static_assert(detail::IsTypedSender<SenderT>,
                      "fn::exec terminal requires a typed sender (sender<T, E>): "
                      "the sender must declare 'using error_type = ...'");
        static_assert(detail::IsWireError<E>,
                      "fn::exec::AsyncSlot<T, E> wire error must satisfy "
                      "IsWireError (None/Cancelled/Failed enumerators)");
        static_assert(std::is_same_v<typename SenderT::error_type, E>,
                      "fn::exec::AsyncSlot<T, E> requires a sender<T2, E> with "
                      "the same wire error: domain errors travel through "
                      "matching terminals (see the §1 error-channel note)");
        if constexpr (std::is_void_v<T>) {
            static_assert(std::is_void_v<SenderVal>,
                          "AsyncSlot<void> requires a sender with void value_type");
        } else {
            static_assert(std::is_constructible_v<T, SenderVal>,
                          "AsyncSlot<T> sender value_type is not convertible to T");
        }

        if (IsPending()) return false;
        ReleaseState();

        using BlockT = detail::TypedSlotBlock<T, E, Sender&&>;
        uint8_t kind = 0u;
        void* raw = detail::ExecAlloc(sizeof(BlockT), alignof(BlockT), kind);
        if (!raw) return false;

        auto* block = ::new (raw) BlockT(std::forward<Sender>(sender), sizeof(BlockT), alignof(BlockT), kind, env);
        state_ = &block->shared;
        block->op.Start();
        return true;
    }

    bool IsPending() const noexcept {
        return state_ != nullptr &&
               state_->status.load(std::memory_order_acquire) == static_cast<uint8_t>(detail::SlotStatus::Pending);
    }

    bool IsReady() const noexcept {
        return state_ != nullptr &&
               state_->status.load(std::memory_order_acquire) == static_cast<uint8_t>(detail::SlotStatus::Ready);
    }

    Option<Result<T, E>> TakeResult() noexcept {
        if (!IsReady()) return {};
        Option<Result<T, E>> out(std::move(state_->result));
        state_->result.Reset();
        ReleaseState();
        return out;
    }

    void Cancel() noexcept {
        if (!state_) return;
        state_->cancelled.store(true, std::memory_order_release);
        ReleaseState();
    }
};

namespace detail {

// ==================== 9. JustError / JustStopped / ReadEnv ====================
// Low-level equivalents: rcvr.SetError(e) / rcvr.SetStopped() /
// rcvr.SetValue(query(GetEnvOf(rcvr))).
template <typename E, typename Rcvr>
struct JustErrorOp {
    E         err;
    Rcvr      rcvr;
    Env       env{};

    template <typename R>
    JustErrorOp(E e, R&& r) noexcept : err(e), rcvr(std::forward<R>(r)) {
        env = GetEnvOf(rcvr);
    }

    JustErrorOp(const JustErrorOp&) = delete;
    JustErrorOp& operator=(const JustErrorOp&) = delete;
    JustErrorOp(JustErrorOp&&) = delete;
    JustErrorOp& operator=(JustErrorOp&&) = delete;

    void Start() noexcept {
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        rcvr.SetError(err);
    }
};

// Native domain-error factory sender (§1: sender<void, E>): the error crosses
// the channel as E, never mapped. E = ExecError keeps the legacy channel.
template <typename E = ExecError>
struct JustErrorSender : SenderTag {
    using value_type = void;
    using error_type = E;
    static constexpr bool kNeedsMainTick = false;
    static constexpr bool kIsIdempotent = true;
    E err = E::Failed;

    template <typename Rcvr>
    JustErrorOp<E, Rcvr> Connect(Rcvr rcvr) const noexcept {
        return JustErrorOp<E, Rcvr>{err, std::move(rcvr)};
    }
};

template <typename Rcvr>
struct JustStoppedOp {
    Rcvr rcvr;
    Env  env{};

    template <typename R>
    explicit JustStoppedOp(R&& r) noexcept : rcvr(std::forward<R>(r)) {
        env = GetEnvOf(rcvr);
    }

    JustStoppedOp(const JustStoppedOp&) = delete;
    JustStoppedOp& operator=(const JustStoppedOp&) = delete;
    JustStoppedOp(JustStoppedOp&&) = delete;
    JustStoppedOp& operator=(JustStoppedOp&&) = delete;

    void Start() noexcept {
        rcvr.SetStopped();
    }
};

struct JustStoppedSender : SenderTag {
    using value_type = void;
    using error_type = ExecError;
    static constexpr bool kNeedsMainTick = false;
    static constexpr bool kIsIdempotent = true;

    template <typename Rcvr>
    JustStoppedOp<Rcvr> Connect(Rcvr rcvr) const noexcept {
        return JustStoppedOp<Rcvr>{std::move(rcvr)};
    }
};

template <typename Query, typename Rcvr>
struct ReadEnvOp {
    Query query;
    Rcvr  rcvr;
    Env   env{};

    template <typename Q, typename R>
    ReadEnvOp(Q&& q, R&& r) noexcept : query(std::forward<Q>(q)),
                                       rcvr(std::forward<R>(r)) {
        env = GetEnvOf(rcvr);
    }

    ReadEnvOp(const ReadEnvOp&) = delete;
    ReadEnvOp& operator=(const ReadEnvOp&) = delete;
    ReadEnvOp(ReadEnvOp&&) = delete;
    ReadEnvOp& operator=(ReadEnvOp&&) = delete;

    void Start() noexcept {
        if (IsStopRequested(env)) {
            rcvr.SetStopped();
            return;
        }
        if (IsExpired(env)) {
            rcvr.SetError(ExecError::DeadlineExceeded);
            return;
        }
        using Ret = std::invoke_result_t<Query, const Env&>;
        if constexpr (std::is_void_v<Ret>) {
            query(env);
            rcvr.SetValue();
        } else {
            rcvr.SetValue(query(env));
        }
    }
};

template <typename Query>
struct ReadEnvSender : SenderTag {
    using value_type = std::remove_cvref_t<std::invoke_result_t<Query, const Env&>>;
    using error_type = ExecError;
    static constexpr bool kNeedsMainTick = false;
    // The query is arbitrary author code: never implicitly idempotent.
    static constexpr bool kIsIdempotent = false;
    Query query;

    static_assert(std::is_invocable_v<Query, const Env&>,
                  "fn::exec::read_env query must be invocable with (const Env&)");

    template <typename Rcvr>
    ReadEnvOp<Query, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return ReadEnvOp<Query, Rcvr>{std::move(query), std::move(rcvr)};
    }

    template <typename Rcvr>
    requires std::is_copy_constructible_v<Query>
    ReadEnvOp<Query, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return ReadEnvOp<Query, Rcvr>{query, std::move(rcvr)};
    }
};

// ==================== 10. UponError / UponStopped ====================
// upon_error(f): error channel -> f(e) -> value (or Result, unwrapped like
// Then). Value/stopped pass through untouched.
// Low-level equivalent: if upstream errored, call f and SetValue its result.
template <typename Fn, typename Rcvr, typename ErrT>
struct UponErrorState {
    using error_type = ErrT;  // §1: the child wire E this adapter propagates

    Fn   fn;
    Rcvr rcvr;
    Env  env{};
};

template <typename StateT, typename ChildVal>
struct UponErrorReceiver {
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

    void SetError(typename StateT::error_type e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        using FnT    = decltype(state->fn);
        using RawRet = typename ThenInvokeTraits<std::remove_reference_t<FnT>,
                                                 typename StateT::error_type>::raw_invoke_t;
        if constexpr (std::is_void_v<RawRet>) {
            static_assert(std::is_void_v<ChildVal>,
                          "fn::exec::upon_error returning void needs a void sender");
            state->fn(e);
            state->rcvr.SetValue();
        } else if constexpr (IsExecResult<RawRet>::value) {
            auto res = state->fn(e);
            if (res.IsOk()) {
                if constexpr (std::is_void_v<typename RawRet::value_type>) {
                    state->rcvr.SetValue();
                } else {
                    state->rcvr.SetValue(std::move(res.Value()));
                }
            } else {
                state->rcvr.SetError(
                    MapAuthorError<typename StateT::error_type>(res.Error()));
            }
        } else {
            state->rcvr.SetValue(state->fn(e));
        }
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetStopped();
    }
};

template <typename Child, typename Fn>
struct UponErrorSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    static constexpr bool kIsIdempotent = false;
    Child child;
    Fn    fn;

    template <typename Rcvr>
    UponErrorOp<Child&&, Fn, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return UponErrorOp<Child&&, Fn, Rcvr>(std::move(child), std::move(fn),
                                             std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Fn>)
    UponErrorOp<const Child&, Fn, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return UponErrorOp<const Child&, Fn, Rcvr>(child, fn, std::move(rcvr));
    }
};

// upon_stopped(f): stopped channel -> f() -> value (or Result, unwrapped).
// Low-level equivalent: on SetStopped, call f and SetValue its result.
template <typename Fn, typename Rcvr, typename ErrT>
struct UponStoppedState {
    using error_type = ErrT;  // §1: the child wire E this adapter propagates

    Fn   fn;
    Rcvr rcvr;
    Env  env{};
};

template <typename StateT, typename ChildVal>
struct UponStoppedReceiver {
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

    void SetError(typename StateT::error_type e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(state)) return;
        using FnT    = decltype(state->fn);
        using RawRet = typename ThenInvokeTraits<std::remove_reference_t<FnT>,
                                                 void>::raw_invoke_t;
        if constexpr (std::is_void_v<RawRet>) {
            static_assert(std::is_void_v<ChildVal>,
                          "fn::exec::upon_stopped returning void needs a void sender");
            state->fn();
            state->rcvr.SetValue();
        } else if constexpr (IsExecResult<RawRet>::value) {
            auto res = state->fn();
            if (res.IsOk()) {
                if constexpr (std::is_void_v<typename RawRet::value_type>) {
                    state->rcvr.SetValue();
                } else {
                    state->rcvr.SetValue(std::move(res.Value()));
                }
            } else {
                state->rcvr.SetError(
                    MapAuthorError<typename StateT::error_type>(res.Error()));
            }
        } else {
            state->rcvr.SetValue(state->fn());
        }
    }
};

template <typename Child, typename Fn>
struct UponStoppedSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    static constexpr bool kIsIdempotent = false;
    Child child;
    Fn    fn;

    template <typename Rcvr>
    UponStoppedOp<Child&&, Fn, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return UponStoppedOp<Child&&, Fn, Rcvr>(std::move(child), std::move(fn),
                                               std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Fn>)
    UponStoppedOp<const Child&, Fn, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return UponStoppedOp<const Child&, Fn, Rcvr>(child, fn, std::move(rcvr));
    }
};

template <typename Child, typename Fn, typename Rcvr>
struct UponErrorOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = UponErrorState<Fn, Rcvr, ErrT>;
    using RcvrT    = UponErrorReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename F, typename R>
    UponErrorOp(C&& c, F&& f, R&& r) noexcept
        : UponErrorOp(std::forward<C>(c), std::forward<F>(f),
                      std::forward<R>(r), SeedEnv(r)) {}

    template <typename C, typename F, typename R>
    UponErrorOp(C&& c, F&& f, R&& r, const Env& e) noexcept
        : state{std::forward<F>(f), std::forward<R>(r), e},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    UponErrorOp(const UponErrorOp&) = delete;
    UponErrorOp& operator=(const UponErrorOp&) = delete;
    UponErrorOp(UponErrorOp&&) = delete;
    UponErrorOp& operator=(UponErrorOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Child, typename Fn, typename Rcvr>
struct UponStoppedOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = UponStoppedState<Fn, Rcvr, ErrT>;
    using RcvrT    = UponStoppedReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename F, typename R>
    UponStoppedOp(C&& c, F&& f, R&& r) noexcept
        : UponStoppedOp(std::forward<C>(c), std::forward<F>(f),
                        std::forward<R>(r), SeedEnv(r)) {}

    template <typename C, typename F, typename R>
    UponStoppedOp(C&& c, F&& f, R&& r, const Env& e) noexcept
        : state{std::forward<F>(f), std::forward<R>(r), e},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    UponStoppedOp(const UponStoppedOp&) = delete;
    UponStoppedOp& operator=(const UponStoppedOp&) = delete;
    UponStoppedOp(UponStoppedOp&&) = delete;
    UponStoppedOp& operator=(UponStoppedOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Fn>
struct UponErrorClosure : ClosureTag {
    Fn fn;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return UponErrorSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s),
                                                         std::move(fn)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Fn>)
    constexpr auto operator()(Sender&& s) const& {
        return UponErrorSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s), fn};
    }
};

template <typename Fn>
struct UponStoppedClosure : ClosureTag {
    Fn fn;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return UponStoppedSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s),
                                                           std::move(fn)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Fn>)
    constexpr auto operator()(Sender&& s) const& {
        return UponStoppedSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s), fn};
    }
};

} // namespace detail

// ==================== Factories: just_error / just_stopped / read_env ====================
// Domain errors travel natively (§1: sender<void, E>): JustError(BadCast) is
// a sender<void, CastError>; JustError(Failed) keeps the ExecError channel.
template <typename E>
requires detail::IsWireError<E>
inline constexpr auto JustError(E e) noexcept {
    return detail::JustErrorSender<E>{{}, e};
}

inline constexpr auto JustStopped() noexcept {
    return detail::JustStoppedSender{};
}

template <typename Query>
constexpr auto ReadEnv(Query&& q) noexcept {
    return detail::ReadEnvSender<std::decay_t<Query>>{{}, std::forward<Query>(q)};
}

template <typename Fn>
constexpr auto UponError(Fn&& fn) noexcept {
    return detail::UponErrorClosure<std::decay_t<Fn>>{{}, std::forward<Fn>(fn)};
}

template <typename Sender, typename Fn>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto UponError(Sender&& s, Fn&& fn) noexcept {
    return detail::UponErrorSender<std::decay_t<Sender>, std::decay_t<Fn>>{
        {}, std::forward<Sender>(s), std::forward<Fn>(fn)};
}

template <typename Fn>
constexpr auto UponStopped(Fn&& fn) noexcept {
    return detail::UponStoppedClosure<std::decay_t<Fn>>{{}, std::forward<Fn>(fn)};
}

template <typename Sender, typename Fn>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto UponStopped(Sender&& s, Fn&& fn) noexcept {
    return detail::UponStoppedSender<std::decay_t<Sender>, std::decay_t<Fn>>{
        {}, std::forward<Sender>(s), std::forward<Fn>(fn)};
}

namespace detail {

// ==================== 11. LetValue / LetError / LetStopped ====================
// let_value(f): value channel -> f(v) -> new sender, connected downstream.
// f takes the value (no tuple unpacking: multi-value chains pass the Tuple
// itself — low-level equivalent: connect f(v) with the downstream receiver
// and start it inline). Error/stopped pass through. Inner op-state lives in
// an inline ValueSlot: no quota, no std::function.
template <typename Fn, typename ChildVal>
struct LetNextSender {
    static_assert(std::is_invocable_v<Fn&, ChildVal&&> ||
                      std::is_invocable_v<Fn&, ChildVal&>,
                  "fn::exec::let_* function must accept the upstream value");
    static consteval auto Deduce() noexcept {
        if constexpr (std::is_invocable_v<Fn&, ChildVal&&>) {
            return std::type_identity<std::invoke_result_t<Fn&, ChildVal&&>>{};
        } else {
            return std::type_identity<std::invoke_result_t<Fn&, ChildVal&>>{};
        }
    }
    using type = std::remove_cvref_t<typename decltype(Deduce())::type>;
    static_assert(IsSender<type>,
                  "fn::exec::let_* function must return a sender");
};

template <typename Fn>
struct LetNextSender<Fn, void> {
    using type = std::remove_cvref_t<std::invoke_result_t<Fn&>>;
    static_assert(IsSender<type>,
                  "fn::exec::let_* function must return a sender");
};

template <typename Fn, typename Rcvr, typename InnerOpT, typename ErrT>
struct LetState {
    using error_type = ErrT;  // §1: the downstream wire E this subtree speaks

    Fn   fn;
    Rcvr rcvr;
    Env  env{};
    ValueSlot<InnerOpT> inner{};
};

template <typename StateT, typename ChildVal>
struct LetValueReceiver {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    template <typename V>
    void SetValue(V&& v) noexcept {
        if (RedirectValueEntry(state)) return;
        using FnT         = decltype(state->fn);
        using NextSenderT = typename LetNextSender<FnT, ChildVal>::type;
        NextSenderT next = [&]() noexcept {
            if constexpr (std::is_void_v<ChildVal>) {
                return state->fn();
            } else if constexpr (std::is_invocable_v<FnT&, ChildVal&&>) {
                return state->fn(std::forward<V>(v));
            } else {
                ChildVal tmp(std::forward<V>(v));
                return state->fn(tmp);
            }
        }();
        state->inner.Emplace(std::move(next).Connect(state->rcvr));
        state->inner.Ptr()->Start();
    }

    void SetValue() noexcept requires std::is_void_v<ChildVal> {
        if (RedirectValueEntry(state)) return;
        using FnT         = decltype(state->fn);
        using NextSenderT = typename LetNextSender<FnT, ChildVal>::type;
        NextSenderT next = state->fn();
        state->inner.Emplace(std::move(next).Connect(state->rcvr));
        state->inner.Ptr()->Start();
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

template <typename Child, typename Fn>
struct LetValueSender : SenderTag {
    using ChildVal    = typename Child::value_type;
    using NextSenderT = typename LetNextSender<Fn, ChildVal>::type;
    using value_type  = typename NextSenderT::value_type;
    // §1: the value and recovery paths share the downstream receiver, so the
    // expansion sender must speak the child wire E (never a silent collapse).
    static_assert(std::is_same_v<typename WireErrorOrExec<NextSenderT>::type,
                                 typename WireErrorOrExec<Child>::type>,
                  "fn::exec::let_value expansion sender must share the child "
                  "wire error type (sender<T, E>)");
    using error_type  = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick ||
        std::remove_cvref_t<NextSenderT>::kNeedsMainTick;
    // f is arbitrary author code: never implicitly idempotent.
    static constexpr bool kIsIdempotent = false;
    Child child;
    Fn    fn;

    template <typename Rcvr>
    auto Connect(Rcvr rcvr) && noexcept {
        return LetValueOp<Child&&, Fn, Rcvr>(std::move(child), std::move(fn),
                                             std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Fn>)
    auto Connect(Rcvr rcvr) const& noexcept {
        return LetValueOp<const Child&, Fn, Rcvr>(child, fn, std::move(rcvr));
    }
};

// let_error(f): error channel -> f(e) -> new sender. Value/stopped untouched.
// The recovery sender must deliver the same value_type (it connects to the
// same downstream receiver) — enforced below.
template <typename StateT, typename ChildVal>
struct LetErrorReceiver {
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

    // §1: let_error consumes the child wire error with f, so the receiver
    // accepts the child E (whatever it is) and the output wire is the
    // recovery sender's E (see LetErrorSender).
    template <typename E2>
    void SetError(E2 e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        using FnT         = decltype(state->fn);
        using NextSenderT = typename LetNextSender<FnT, E2>::type;
        static_assert(std::is_invocable_v<FnT&, E2>,
                      "fn::exec::let_error function must accept the child "
                      "wire error type (sender<T, E>)");
        NextSenderT next = state->fn(e);
        state->inner.Emplace(std::move(next).Connect(state->rcvr));
        state->inner.Ptr()->Start();
    }

    void SetStopped() noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetStopped();
    }
};

// let_stopped(f): stopped channel -> f() -> new sender. Value/error untouched.
template <typename StateT, typename ChildVal>
struct LetStoppedReceiver {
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
        using FnT         = decltype(state->fn);
        using NextSenderT = typename LetNextSender<FnT, void>::type;
        NextSenderT next = state->fn();
        state->inner.Emplace(std::move(next).Connect(state->rcvr));
        state->inner.Ptr()->Start();
    }
};

template <typename Child, typename Fn>
struct LetErrorSender : SenderTag {
    using ChildVal    = typename Child::value_type;
    // §1: f consumes the child wire error, so the recovery sender is deduced
    // from it; the output wire is the recovery sender's E.
    using ChildWireE  = typename WireErrorOrExec<Child>::type;
    using NextSenderT = typename LetNextSender<Fn, ChildWireE>::type;
    static_assert(std::is_same_v<typename NextSenderT::value_type, ChildVal>,
                  "fn::exec::let_error recovery sender must deliver the same value_type");
    using value_type = ChildVal;
    using error_type = typename WireErrorOrExec<NextSenderT>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick ||
        std::remove_cvref_t<NextSenderT>::kNeedsMainTick;
    static constexpr bool kIsIdempotent = false;
    Child child;
    Fn    fn;

    template <typename Rcvr>
    auto Connect(Rcvr rcvr) && noexcept {
        using InnerOpT = decltype(std::declval<NextSenderT>().Connect(
            std::declval<Rcvr>()));
        using StateT   = LetState<Fn, Rcvr, InnerOpT,
                                  typename WireErrorOrExec<NextSenderT>::type>;
        using RcvrT    = LetErrorReceiver<StateT, ChildVal>;
        using ChildOpT = decltype(std::declval<Child&&>().Connect(
            std::declval<RcvrT>()));
        struct Op {
            StateT   state;
            ChildOpT child_op;
            // Env is seeded before the child Connect (round-2): the child
            // snapshots it in its own ctor.
            static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }
            template <typename C, typename F, typename R>
            Op(C&& c, F&& f, R&& r) noexcept
                : Op(std::forward<C>(c), std::forward<F>(f),
                     std::forward<R>(r), SeedEnv(r)) {}
            template <typename C, typename F, typename R>
            Op(C&& c, F&& f, R&& r, const Env& e) noexcept
                : state{std::forward<F>(f), std::forward<R>(r), e},
                  child_op(std::forward<C>(c).Connect(
                      LetErrorReceiver<StateT, ChildVal>{&state})) {}
            Op(const Op&) = delete;
            Op& operator=(const Op&) = delete;
            Op(Op&&) = delete;
            Op& operator=(Op&&) = delete;
            void Start() noexcept { child_op.Start(); }
        };
        return Op(std::move(child), std::move(fn), std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Fn>)
    auto Connect(Rcvr rcvr) const& noexcept {
        using InnerOpT = decltype(std::declval<NextSenderT>().Connect(
            std::declval<Rcvr>()));
        using StateT   = LetState<Fn, Rcvr, InnerOpT,
                                  typename WireErrorOrExec<NextSenderT>::type>;
        using RcvrT    = LetErrorReceiver<StateT, ChildVal>;
        using ChildOpT = decltype(std::declval<const Child&>().Connect(
            std::declval<RcvrT>()));
        struct Op {
            StateT   state;
            ChildOpT child_op;
            // Env is seeded before the child Connect (round-2): the child
            // snapshots it in its own ctor.
            static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }
            template <typename C, typename F, typename R>
            Op(C&& c, F&& f, R&& r) noexcept
                : Op(std::forward<C>(c), std::forward<F>(f),
                     std::forward<R>(r), SeedEnv(r)) {}
            template <typename C, typename F, typename R>
            Op(C&& c, F&& f, R&& r, const Env& e) noexcept
                : state{std::forward<F>(f), std::forward<R>(r), e},
                  child_op(std::forward<C>(c).Connect(
                      LetErrorReceiver<StateT, ChildVal>{&state})) {}
            Op(const Op&) = delete;
            Op& operator=(const Op&) = delete;
            Op(Op&&) = delete;
            Op& operator=(Op&&) = delete;
            void Start() noexcept { child_op.Start(); }
        };
        return Op(child, fn, std::move(rcvr));
    }
};

template <typename Child, typename Fn>
struct LetStoppedSender : SenderTag {
    using ChildVal    = typename Child::value_type;
    using NextSenderT = typename LetNextSender<Fn, void>::type;
    static_assert(std::is_same_v<typename NextSenderT::value_type, ChildVal>,
                  "fn::exec::let_stopped recovery sender must deliver the same value_type");
    // §1: the stopped and error paths share the downstream receiver, so the
    // expansion sender must speak the child wire E (never a silent collapse).
    static_assert(std::is_same_v<typename WireErrorOrExec<NextSenderT>::type,
                                 typename WireErrorOrExec<Child>::type>,
                  "fn::exec::let_stopped expansion sender must share the child "
                  "wire error type (sender<T, E>)");
    using value_type = ChildVal;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick ||
        std::remove_cvref_t<NextSenderT>::kNeedsMainTick;
    static constexpr bool kIsIdempotent = false;
    Child child;
    Fn    fn;

    template <typename Rcvr>
    auto Connect(Rcvr rcvr) && noexcept {
        using InnerOpT = decltype(std::declval<NextSenderT>().Connect(
            std::declval<Rcvr>()));
        using StateT   = LetState<Fn, Rcvr, InnerOpT,
                                  typename WireErrorOrExec<Child>::type>;
        using RcvrT    = LetStoppedReceiver<StateT, ChildVal>;
        using ChildOpT = decltype(std::declval<Child&&>().Connect(
            std::declval<RcvrT>()));
        struct Op {
            StateT   state;
            ChildOpT child_op;
            // Env is seeded before the child Connect (round-2): the child
            // snapshots it in its own ctor.
            static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }
            template <typename C, typename F, typename R>
            Op(C&& c, F&& f, R&& r) noexcept
                : Op(std::forward<C>(c), std::forward<F>(f),
                     std::forward<R>(r), SeedEnv(r)) {}
            template <typename C, typename F, typename R>
            Op(C&& c, F&& f, R&& r, const Env& e) noexcept
                : state{std::forward<F>(f), std::forward<R>(r), e},
                  child_op(std::forward<C>(c).Connect(
                      LetStoppedReceiver<StateT, ChildVal>{&state})) {}
            Op(const Op&) = delete;
            Op& operator=(const Op&) = delete;
            Op(Op&&) = delete;
            Op& operator=(Op&&) = delete;
            void Start() noexcept { child_op.Start(); }
        };
        return Op(std::move(child), std::move(fn), std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Fn>)
    auto Connect(Rcvr rcvr) const& noexcept {
        using InnerOpT = decltype(std::declval<NextSenderT>().Connect(
            std::declval<Rcvr>()));
        using StateT   = LetState<Fn, Rcvr, InnerOpT,
                                  typename WireErrorOrExec<Child>::type>;
        using RcvrT    = LetStoppedReceiver<StateT, ChildVal>;
        using ChildOpT = decltype(std::declval<const Child&>().Connect(
            std::declval<RcvrT>()));
        struct Op {
            StateT   state;
            ChildOpT child_op;
            // Env is seeded before the child Connect (round-2): the child
            // snapshots it in its own ctor.
            static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }
            template <typename C, typename F, typename R>
            Op(C&& c, F&& f, R&& r) noexcept
                : Op(std::forward<C>(c), std::forward<F>(f),
                     std::forward<R>(r), SeedEnv(r)) {}
            template <typename C, typename F, typename R>
            Op(C&& c, F&& f, R&& r, const Env& e) noexcept
                : state{std::forward<F>(f), std::forward<R>(r), e},
                  child_op(std::forward<C>(c).Connect(
                      LetStoppedReceiver<StateT, ChildVal>{&state})) {}
            Op(const Op&) = delete;
            Op& operator=(const Op&) = delete;
            Op(Op&&) = delete;
            Op& operator=(Op&&) = delete;
            void Start() noexcept { child_op.Start(); }
        };
        return Op(child, fn, std::move(rcvr));
    }
};

template <typename Child, typename Fn, typename Rcvr>
struct LetValueOp {
    using ChildVal    = typename std::remove_cvref_t<Child>::value_type;
    using NextSenderT = typename LetNextSender<Fn, ChildVal>::type;
    using InnerOpT    = decltype(std::declval<NextSenderT>().Connect(
        std::declval<Rcvr>()));
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = LetState<Fn, Rcvr, InnerOpT, ErrT>;
    using RcvrT    = LetValueReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename F, typename R>
    LetValueOp(C&& c, F&& f, R&& r) noexcept
        : LetValueOp(std::forward<C>(c), std::forward<F>(f),
                     std::forward<R>(r), SeedEnv(r)) {}

    template <typename C, typename F, typename R>
    LetValueOp(C&& c, F&& f, R&& r, const Env& e) noexcept
        : state{std::forward<F>(f), std::forward<R>(r), e},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    LetValueOp(const LetValueOp&) = delete;
    LetValueOp& operator=(const LetValueOp&) = delete;
    LetValueOp(LetValueOp&&) = delete;
    LetValueOp& operator=(LetValueOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Fn>
struct LetValueClosure : ClosureTag {
    Fn fn;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return LetValueSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s),
                                                        std::move(fn)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Fn>)
    constexpr auto operator()(Sender&& s) const& {
        return LetValueSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s), fn};
    }
};

template <typename Fn>
struct LetErrorClosure : ClosureTag {
    Fn fn;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return LetErrorSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s),
                                                        std::move(fn)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Fn>)
    constexpr auto operator()(Sender&& s) const& {
        return LetErrorSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s), fn};
    }
};

template <typename Fn>
struct LetStoppedClosure : ClosureTag {
    Fn fn;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return LetStoppedSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s),
                                                          std::move(fn)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Fn>)
    constexpr auto operator()(Sender&& s) const& {
        return LetStoppedSender<std::decay_t<Sender>, Fn>{{}, std::forward<Sender>(s),
                                                          fn};
    }
};

} // namespace detail

template <typename Fn>
constexpr auto LetValue(Fn&& fn) noexcept {
    return detail::LetValueClosure<std::decay_t<Fn>>{{}, std::forward<Fn>(fn)};
}

template <typename Sender, typename Fn>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto LetValue(Sender&& s, Fn&& fn) noexcept {
    return detail::LetValueSender<std::decay_t<Sender>, std::decay_t<Fn>>{
        {}, std::forward<Sender>(s), std::forward<Fn>(fn)};
}

template <typename Fn>
constexpr auto LetError(Fn&& fn) noexcept {
    return detail::LetErrorClosure<std::decay_t<Fn>>{{}, std::forward<Fn>(fn)};
}

template <typename Sender, typename Fn>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto LetError(Sender&& s, Fn&& fn) noexcept {
    return detail::LetErrorSender<std::decay_t<Sender>, std::decay_t<Fn>>{
        {}, std::forward<Sender>(s), std::forward<Fn>(fn)};
}

template <typename Fn>
constexpr auto LetStopped(Fn&& fn) noexcept {
    return detail::LetStoppedClosure<std::decay_t<Fn>>{{}, std::forward<Fn>(fn)};
}

template <typename Sender, typename Fn>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto LetStopped(Sender&& s, Fn&& fn) noexcept {
    return detail::LetStoppedSender<std::decay_t<Sender>, std::decay_t<Fn>>{
        {}, std::forward<Sender>(s), std::forward<Fn>(fn)};
}

namespace detail {

// ==================== 12. StartsOn / Env injection / StoppedAs* ====================
// starts_on(sched): subscription (child Start) happens on sched. The delivery
// stays wherever the child delivers — pair with continues_on to hop back.
// Low-level equivalent: sched.Enqueue(run child.Start, ctx).
template <typename Sched, typename Rcvr, typename ErrT>
struct StartsOnState {
    using error_type = ErrT;  // §1: the child wire E this adapter propagates

    Sched sched;
    Rcvr  rcvr;
    Env   env{};
};

template <typename StateT, typename ChildVal>
struct StartsOnReceiver {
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

template <typename Child, typename Sched, typename Rcvr>
struct StartsOnOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = StartsOnState<Sched, Rcvr, ErrT>;
    using RcvrT    = StartsOnReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename S, typename R>
    StartsOnOp(C&& c, S&& s, R&& r) noexcept
        : StartsOnOp(std::forward<C>(c), std::forward<S>(s),
                     std::forward<R>(r), SeedEnv(r)) {}

    template <typename C, typename S, typename R>
    StartsOnOp(C&& c, S&& s, R&& r, const Env& e) noexcept
        : state{std::forward<S>(s), std::forward<R>(r), e},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    StartsOnOp(const StartsOnOp&) = delete;
    StartsOnOp& operator=(const StartsOnOp&) = delete;
    StartsOnOp(StartsOnOp&&) = delete;
    StartsOnOp& operator=(StartsOnOp&&) = delete;

    static void Dispatch(void* ctx) noexcept {
        auto* self = static_cast<StartsOnOp*>(ctx);
        if (MaybeDeferTick(self->state.sched, &Dispatch, ctx, self->state.env)) return;
        if (RedirectTerminalEntry(&self->state)) return;
        self->child_op.Start();
    }

    void Start() noexcept {
        if (IsStopRequested(state.env)) {
            state.rcvr.SetStopped();
            return;
        }
        if (TickAffinityViolated<Sched>()) {
            state.rcvr.SetError(ToWireError<typename StateT::error_type>(
                ExecError::WrongThread));
            return;
        }
        EnqueueVia(state.sched, &Dispatch, this, state.env);
    }
};

template <typename Child, typename Sched>
struct StartsOnSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick ||
        std::remove_cvref_t<Sched>::kIsMainTick;
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<Child>>::value;
    Child child;
    Sched sched;

    template <typename Rcvr>
    StartsOnOp<Child&&, Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return StartsOnOp<Child&&, Sched, Rcvr>(std::move(child), std::move(sched),
                                               std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child> && std::is_copy_constructible_v<Sched>)
    StartsOnOp<const Child&, Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return StartsOnOp<const Child&, Sched, Rcvr>(child, sched, std::move(rcvr));
    }
};

template <typename Sched>
struct StartsOnClosure : ClosureTag {
    Sched sched;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        return StartsOnSender<std::decay_t<Sender>, Sched>{{}, std::forward<Sender>(s),
                                                           std::move(sched)};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<Sched>)
    constexpr auto operator()(Sender&& s) const& {
        return StartsOnSender<std::decay_t<Sender>, Sched>{{}, std::forward<Sender>(s),
                                                           sched};
    }
};

// EnvPatch: one explicit override set for WithEnvSender. Fields are sticky
// for the subtree below the adaptor (each With* replaces one field).
struct EnvPatch {
    ::fn::StopToken stop{};
    bool            has_stop     = false;
    double          deadline_sec = -1.0;
    bool            has_deadline = false;
    // Relative deadline (seconds from connect) set by with_deadline(); the op
    // converts it to an absolute ExecNowSec timestamp at connect time.
    bool         has_rel_deadline = false;
    TickQuantum* quantum          = nullptr;
    bool         has_quantum      = false;
};

template <typename Rcvr, typename ErrT>
struct WithEnvState {
    using error_type = ErrT;  // §1: the child wire E this adapter propagates

    Env  env{};
    Rcvr rcvr;
};

template <typename StateT, typename ChildVal>
struct WithEnvReceiver {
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
struct WithEnvOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = WithEnvState<Rcvr, ErrT>;
    using RcvrT    = WithEnvReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // The patch is applied to the seeded env BEFORE the child Connect: the
    // child snapshots the patched env in its own ctor (round-2).
    static Env SeedEnv(const Rcvr& r, const EnvPatch& p) noexcept {
        Env e = GetEnvOf(r);
        if (p.has_stop) e.stop = p.stop;
        if (p.has_deadline) e.deadline_sec = p.deadline_sec;
        if (p.has_rel_deadline) {
            const double now = ExecNowSec();
            e.deadline_sec = now >= 0.0 ? now + p.deadline_sec : -1.0;
        }
        if (p.has_quantum) e.quantum = p.quantum;
        return e;
    }

    template <typename C, typename P, typename R>
    WithEnvOp(C&& c, const EnvPatch& p, R&& r) noexcept
        : WithEnvOp(std::forward<C>(c), p, std::forward<R>(r),
                    SeedEnv(r, p)) {}

    template <typename C, typename R>
    WithEnvOp(C&& c, const EnvPatch&, R&& r, const Env& e) noexcept
        : state{e, std::forward<R>(r)},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    WithEnvOp(const WithEnvOp&) = delete;
    WithEnvOp& operator=(const WithEnvOp&) = delete;
    WithEnvOp(WithEnvOp&&) = delete;
    WithEnvOp& operator=(WithEnvOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Child>
struct WithEnvSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<Child>>::value;
    Child    child;
    EnvPatch patch{};

    template <typename Rcvr>
    WithEnvOp<Child&&, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return WithEnvOp<Child&&, Rcvr>(std::move(child), patch, std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child>)
    WithEnvOp<const Child&, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return WithEnvOp<const Child&, Rcvr>(child, patch, std::move(rcvr));
    }
};

template <typename PatchFn>
struct WithEnvClosure : ClosureTag {
    PatchFn patch_fn;

    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) && {
        EnvPatch p{};
        patch_fn(p);
        return WithEnvSender<std::decay_t<Sender>>{{}, std::forward<Sender>(s), p};
    }

    template <typename Sender>
    requires (IsSender<std::remove_cvref_t<Sender>> && std::is_copy_constructible_v<PatchFn>)
    constexpr auto operator()(Sender&& s) const& {
        EnvPatch p{};
        patch_fn(p);
        return WithEnvSender<std::decay_t<Sender>>{{}, std::forward<Sender>(s), p};
    }
};

// stopped_as_error: stopped -> set_error(Cancelled). Value/error untouched.
// Low-level equivalent: on SetStopped, downstream.SetError(Cancelled).
template <typename StateT, typename ChildVal>
struct StoppedAsErrorReceiver {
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
        if (IsStopRequested(state->env)) {
            state->rcvr.SetStopped();
            return;
        }
        state->rcvr.SetError(ToWireError<typename StateT::error_type>(
            ExecError::Cancelled));
    }
};

template <typename Child, typename Rcvr>
struct StoppedAsErrorOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = WithEnvState<Rcvr, ErrT>;
    using RcvrT    = StoppedAsErrorReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename R>
    StoppedAsErrorOp(C&& c, R&& r) noexcept
        : StoppedAsErrorOp(std::forward<C>(c), std::forward<R>(r),
                            SeedEnv(r)) {}

    template <typename C, typename R>
    StoppedAsErrorOp(C&& c, R&& r, const Env& e) noexcept
        : state{e, std::forward<R>(r)},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    StoppedAsErrorOp(const StoppedAsErrorOp&) = delete;
    StoppedAsErrorOp& operator=(const StoppedAsErrorOp&) = delete;
    StoppedAsErrorOp(StoppedAsErrorOp&&) = delete;
    StoppedAsErrorOp& operator=(StoppedAsErrorOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Child>
struct StoppedAsErrorSender : SenderTag {
    using value_type = typename Child::value_type;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<Child>>::value;
    Child child;

    template <typename Rcvr>
    StoppedAsErrorOp<Child&&, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return StoppedAsErrorOp<Child&&, Rcvr>(std::move(child), std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child>)
    StoppedAsErrorOp<const Child&, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return StoppedAsErrorOp<const Child&, Rcvr>(child, std::move(rcvr));
    }
};

// stopped_as_optional: value -> Option{value} (void -> true), stopped ->
// empty Option (void -> false). Real cancellation (our own stop) still
// propagates as stopped. Low-level equivalent: wrap SetValue/SetStopped.
template <typename StateT, typename ChildVal>
struct StoppedAsOptionalReceiver {
    StateT* state;

    const Env& GetEnv() const noexcept { return state->env; }

    template <typename U>
    void SetValue(U&& v) noexcept {
        if (RedirectValueEntry(state)) return;
        if constexpr (std::is_void_v<ChildVal>) {
            state->rcvr.SetValue(true);
        } else {
            state->rcvr.SetValue(::fn::Option<ChildVal>{std::forward<U>(v)});
        }
    }

    void SetValue() noexcept requires std::is_void_v<ChildVal> {
        if (RedirectValueEntry(state)) return;
        state->rcvr.SetValue(true);
    }

    void SetError(typename StateT::error_type e) noexcept {
        if (RedirectTerminalEntry(state)) return;
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        if (IsStopRequested(state->env)) {
            state->rcvr.SetStopped();
            return;
        }
        if constexpr (std::is_void_v<ChildVal>) {
            state->rcvr.SetValue(false);
        } else {
            state->rcvr.SetValue(::fn::Option<ChildVal>{});
        }
    }
};

template <typename Child, typename Rcvr>
struct StoppedAsOptionalOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using ErrT     = typename WireErrorOrExec<std::remove_cvref_t<Child>>::type;
    using StateT   = WithEnvState<Rcvr, ErrT>;
    using RcvrT    = StoppedAsOptionalReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    // Env is seeded before the child Connect: the child snapshots it in its
    // own ctor, so filling it in the body would arrive too late (round-2).
    static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }

    template <typename C, typename R>
    StoppedAsOptionalOp(C&& c, R&& r) noexcept
        : StoppedAsOptionalOp(std::forward<C>(c), std::forward<R>(r),
                              SeedEnv(r)) {}

    template <typename C, typename R>
    StoppedAsOptionalOp(C&& c, R&& r, const Env& e) noexcept
        : state{e, std::forward<R>(r)},
          child_op(std::forward<C>(c).Connect(RcvrT{&state})) {}

    StoppedAsOptionalOp(const StoppedAsOptionalOp&) = delete;
    StoppedAsOptionalOp& operator=(const StoppedAsOptionalOp&) = delete;
    StoppedAsOptionalOp(StoppedAsOptionalOp&&) = delete;
    StoppedAsOptionalOp& operator=(StoppedAsOptionalOp&&) = delete;

    void Start() noexcept {
        child_op.Start();
    }
};

template <typename Child>
struct StoppedAsOptionalSender : SenderTag {
    using ChildVal = typename Child::value_type;
    using value_type =
        std::conditional_t<std::is_void_v<ChildVal>, bool, ::fn::Option<ChildVal>>;
    using error_type = typename WireErrorOrExec<Child>::type;
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;
    static constexpr bool kIsIdempotent =
        SenderIsIdempotent<std::remove_cvref_t<Child>>::value;
    Child child;

    template <typename Rcvr>
    StoppedAsOptionalOp<Child&&, Rcvr> Connect(Rcvr rcvr) && noexcept {
        return StoppedAsOptionalOp<Child&&, Rcvr>(std::move(child), std::move(rcvr));
    }

    template <typename Rcvr>
    requires (std::is_copy_constructible_v<Child>)
    StoppedAsOptionalOp<const Child&, Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return StoppedAsOptionalOp<const Child&, Rcvr>(child, std::move(rcvr));
    }
};

struct StoppedAsErrorClosure : ClosureTag {
    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) const {
        return StoppedAsErrorSender<std::decay_t<Sender>>{{}, std::forward<Sender>(s)};
    }
};

// Named patch setters so With* factories stay constexpr (no local types).
struct StopSetter {
    ::fn::StopToken t;
    void operator()(EnvPatch& p) const noexcept {
        p.stop     = t;
        p.has_stop = true;
    }
};

struct DeadlineSetter {
    double rel_sec;
    void operator()(EnvPatch& p) const noexcept {
        p.deadline_sec     = rel_sec;
        p.has_rel_deadline = true;
    }
};

struct QuantumSetter {
    TickQuantum* qp;
    void operator()(EnvPatch& p) const noexcept {
        p.quantum     = qp;
        p.has_quantum = true;
    }
};

struct StoppedAsOptionalClosure : ClosureTag {
    template <typename Sender>
    requires IsSender<std::remove_cvref_t<Sender>>
    constexpr auto operator()(Sender&& s) const {
        return StoppedAsOptionalSender<std::decay_t<Sender>>{{}, std::forward<Sender>(s)};
    }
};

} // namespace detail

template <typename Sched>
constexpr auto StartsOn(Sched sched) noexcept {
    return detail::StartsOnClosure<std::decay_t<Sched>>{{}, std::move(sched)};
}

template <typename Sender, typename Sched>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto StartsOn(Sender&& s, Sched sched) noexcept {
    return detail::StartsOnSender<std::decay_t<Sender>, std::decay_t<Sched>>{
        {}, std::forward<Sender>(s), std::move(sched)};
}

// P2300 order (mirrors On(sched, sender) below): scheduler first.
template <typename Sched, typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto StartsOn(Sched sched, Sender&& s) noexcept {
    return detail::StartsOnSender<std::decay_t<Sender>, std::decay_t<Sched>>{
        {}, std::forward<Sender>(s), std::move(sched)};
}

// on(sched, sender) = starts_on(sched) + continues_on(sched): subscription and
// delivery both on sched. Low-level equivalent is exactly that composition.
template <typename Sched, typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto On(Sched sched, Sender&& s) noexcept {
    return ContinuesOn(StartsOn(std::forward<Sender>(s), sched), sched);
}


inline constexpr auto WithDeadline(dota::Duration d) noexcept {
    return detail::WithEnvClosure<detail::DeadlineSetter>{
        {}, detail::DeadlineSetter{static_cast<double>(d.seconds)}};
}

template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto WithDeadline(Sender&& s, dota::Duration d) noexcept {
    return std::forward<Sender>(s) | WithDeadline(d);
}

inline auto WithTickQuantum(detail::TickQuantum& q) noexcept {
    return detail::WithEnvClosure<detail::QuantumSetter>{{},
                                                        detail::QuantumSetter{&q}};
}

template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto WithTickQuantum(Sender&& s, detail::TickQuantum& q) noexcept {
    return std::forward<Sender>(s) | WithTickQuantum(q);
}

inline constexpr auto StoppedAsError() noexcept {
    return detail::StoppedAsErrorClosure{};
}

template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto StoppedAsError(Sender&& s) noexcept {
    return detail::StoppedAsErrorSender<std::decay_t<Sender>>{{},
                                                              std::forward<Sender>(s)};
}

inline constexpr auto StoppedAsOptional() noexcept {
    return detail::StoppedAsOptionalClosure{};
}

template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
constexpr auto StoppedAsOptional(Sender&& s) noexcept {
    return detail::StoppedAsOptionalSender<std::decay_t<Sender>>{{},
                                                                 std::forward<Sender>(s)};
}


} // namespace fn::exec
