#pragma once

#include "dota/detail/abi_autogen.hpp"
#include "dota/units.hpp"
#include "fn/crt.hpp"
#include "fn/option.hpp"
#include "fn/parallel.hpp"
#include "fn/result.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <emmintrin.h>
#include <new>
#include <type_traits>
#include <utility>

namespace fn::exec {

enum class ExecError : uint32_t {
    None       = 0,
    Cancelled  = 1,
    Failed     = 2,
    InvalidArg = 3,
    Timeout    = 4,
};

struct WorkerPoolScheduler {
    static constexpr bool kIsMainTick = false;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        if (!fn) return;
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_EnqueueAsync) {
            void (*raw_fn)(void*) = fn;
            ::dota::detail::g_Api->Jobs_EnqueueAsync(
                raw_fn, ctx, ::dota::detail::g_PluginOwnerToken);
        } else {
            fn(ctx);
        }
    }

    constexpr bool operator==(const WorkerPoolScheduler&) const noexcept = default;
};

constexpr WorkerPoolScheduler WorkerPool() noexcept { return {}; }

struct GameTickScheduler {
    static constexpr bool kIsMainTick = true;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        if (!fn) return;
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_EnqueueMainTick) {
            void (*raw_fn)(void*) = fn;
            ::dota::detail::g_Api->Jobs_EnqueueMainTick(
                raw_fn, ctx, ::dota::detail::g_PluginOwnerToken);
        } else {
            fn(ctx);
        }
    }

    constexpr bool operator==(const GameTickScheduler&) const noexcept = default;
};

constexpr GameTickScheduler GameTick() noexcept { return {}; }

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
template <typename U>
struct IsExecResult<::fn::Result<U, ExecError>> : std::true_type {};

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
template <typename U>
struct UnwrapExecValue<::fn::Result<U, ExecError>> {
    using type = U;
};

// ==================== 1. Just Sender ====================
template <typename T, typename Rcvr>
struct JustOp {
    T    val;
    Rcvr rcvr;

    template <typename V, typename R>
    JustOp(V&& v, R&& r) noexcept : val(std::forward<V>(v)), rcvr(std::forward<R>(r)) {}

    JustOp(const JustOp&) = delete;
    JustOp& operator=(const JustOp&) = delete;
    JustOp(JustOp&&) = delete;
    JustOp& operator=(JustOp&&) = delete;

    void Start() noexcept {
        rcvr.SetValue(std::move(val));
    }
};

template <typename Rcvr>
struct JustVoidOp {
    Rcvr rcvr;

    template <typename R>
    explicit JustVoidOp(R&& r) noexcept : rcvr(std::forward<R>(r)) {}

    JustVoidOp(const JustVoidOp&) = delete;
    JustVoidOp& operator=(const JustVoidOp&) = delete;
    JustVoidOp(JustVoidOp&&) = delete;
    JustVoidOp& operator=(JustVoidOp&&) = delete;

    void Start() noexcept {
        rcvr.SetValue();
    }
};

template <typename T>
struct JustSender : SenderTag {
    using value_type = T;
    static constexpr bool kNeedsMainTick = false;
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
    static constexpr bool kNeedsMainTick = false;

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

    template <typename S, typename R>
    ScheduleOp(S&& s, R&& r) noexcept : sched(std::forward<S>(s)), rcvr(std::forward<R>(r)) {}

    ScheduleOp(const ScheduleOp&) = delete;
    ScheduleOp& operator=(const ScheduleOp&) = delete;
    ScheduleOp(ScheduleOp&&) = delete;
    ScheduleOp& operator=(ScheduleOp&&) = delete;

    static void Dispatch(void* ctx) noexcept {
        auto* self = static_cast<ScheduleOp*>(ctx);
        self->rcvr.SetValue();
    }

    void Start() noexcept {
        sched.Enqueue(&Dispatch, this);
    }
};

template <typename Sched>
struct ScheduleSender : SenderTag {
    using value_type = void;
    static constexpr bool kNeedsMainTick = Sched::kIsMainTick;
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
template <typename Sched, typename ValT, typename Rcvr>
struct ContinuesOnState {
    enum class Outcome : uint8_t { None = 0, Value = 1, Error = 2, Stopped = 3 };

    Sched           sched;
    Rcvr            rcvr;
    ValueSlot<ValT> val{};
    ExecError       err     = ExecError::None;
    Outcome         outcome = Outcome::None;

    static void Dispatch(void* raw) noexcept {
        auto* self = static_cast<ContinuesOnState*>(raw);
        if (self->outcome == Outcome::Value) {
            if constexpr (std::is_void_v<ValT>) {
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
        sched.Enqueue(&Dispatch, this);
    }
};

template <typename StateT, typename ValT>
struct ContinuesOnReceiver {
    StateT* state;

    template <typename U>
    void SetValue(U&& v) noexcept {
        state->val.Emplace(std::forward<U>(v));
        state->outcome = StateT::Outcome::Value;
        state->ScheduleDispatch();
    }

    void SetError(ExecError e) noexcept {
        state->err     = e;
        state->outcome = StateT::Outcome::Error;
        state->ScheduleDispatch();
    }

    void SetStopped() noexcept {
        state->outcome = StateT::Outcome::Stopped;
        state->ScheduleDispatch();
    }
};

template <typename StateT>
struct ContinuesOnReceiver<StateT, void> {
    StateT* state;

    void SetValue() noexcept {
        state->outcome = StateT::Outcome::Value;
        state->ScheduleDispatch();
    }

    void SetError(ExecError e) noexcept {
        state->err     = e;
        state->outcome = StateT::Outcome::Error;
        state->ScheduleDispatch();
    }

    void SetStopped() noexcept {
        state->outcome = StateT::Outcome::Stopped;
        state->ScheduleDispatch();
    }
};

template <typename Child, typename Sched, typename Rcvr>
struct ContinuesOnOp {
    using ValT     = typename std::remove_cvref_t<Child>::value_type;
    using StateT   = ContinuesOnState<Sched, ValT, Rcvr>;
    using RcvrT    = ContinuesOnReceiver<StateT, ValT>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    template <typename C, typename S, typename R>
    ContinuesOnOp(C&& c, S&& s, R&& r) noexcept
        : state{std::forward<S>(s), std::forward<R>(r)},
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
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick ||
        std::remove_cvref_t<Sched>::kIsMainTick;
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
template <typename Fn, typename Rcvr>
struct ThenState {
    Fn   fn;
    Rcvr rcvr;
};

template <typename StateT, typename ChildVal>
struct ThenReceiver {
    StateT* state;

    template <typename V>
    void SetValue(V&& v) noexcept {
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
                state->rcvr.SetError(res.Error());
            }
        } else {
            state->rcvr.SetValue(invoke_fn());
        }
    }

    void SetError(ExecError e) noexcept {
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        state->rcvr.SetStopped();
    }
};

template <typename StateT>
struct ThenReceiver<StateT, void> {
    StateT* state;

    void SetValue() noexcept {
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
                state->rcvr.SetError(res.Error());
            }
        } else {
            state->rcvr.SetValue(state->fn());
        }
    }

    void SetError(ExecError e) noexcept {
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        state->rcvr.SetStopped();
    }
};

template <typename Child, typename Fn, typename Rcvr>
struct ThenOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using StateT   = ThenState<Fn, Rcvr>;
    using RcvrT    = ThenReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    template <typename C, typename F, typename R>
    ThenOp(C&& c, F&& f, R&& r) noexcept
        : state{std::forward<F>(f), std::forward<R>(r)},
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
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;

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

// ==================== 5. Bulk Sender ====================
template <typename Fn, typename Rcvr>
struct BulkState {
    size_t count;
    size_t min_batch;
    Fn     fn;
    Rcvr   rcvr;
};

template <typename StateT, typename ChildVal>
struct BulkReceiver {
    StateT* state;

    template <typename V>
    void SetValue(V&& v) noexcept {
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

    void SetError(ExecError e) noexcept {
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        state->rcvr.SetStopped();
    }
};

template <typename StateT>
struct BulkReceiver<StateT, void> {
    StateT* state;

    void SetValue() noexcept {
        static_assert(std::is_invocable_v<decltype(state->fn)&, size_t>,
                      "fn::exec::Bulk callable must accept (size_t) for void sender");
        ::fn::par::ForIndex(state->count, state->min_batch, state->fn);
        state->rcvr.SetValue();
    }

    void SetError(ExecError e) noexcept {
        state->rcvr.SetError(e);
    }

    void SetStopped() noexcept {
        state->rcvr.SetStopped();
    }
};

template <typename Child, typename Fn, typename Rcvr>
struct BulkOp {
    using ChildVal = typename std::remove_cvref_t<Child>::value_type;
    using StateT   = BulkState<Fn, Rcvr>;
    using RcvrT    = BulkReceiver<StateT, ChildVal>;
    using ChildOpT = decltype(std::declval<Child>().Connect(std::declval<RcvrT>()));

    StateT   state;
    ChildOpT child_op;

    template <typename C, typename F, typename R>
    BulkOp(C&& c, size_t cnt, size_t min_b, F&& f, R&& r) noexcept
        : state{cnt, min_b, std::forward<F>(f), std::forward<R>(r)},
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
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<Child>::kNeedsMainTick;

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

template <typename R1, typename R2, typename Rcvr>
struct WhenAllState {
    Rcvr                  rcvr;
    std::atomic<uint32_t> remaining{2};
    std::atomic<bool>     has_error{false};
    std::atomic<bool>     has_stopped{false};
    ExecError             err = ExecError::None;
    ValueSlot<R1>         slot0{};
    ValueSlot<R2>         slot1{};

    void FinishOne() noexcept {
        if (remaining.fetch_sub(1u, std::memory_order_acq_rel) == 1u) {
            if (has_error.load(std::memory_order_acquire)) {
                rcvr.SetError(err);
            } else if (has_stopped.load(std::memory_order_acquire)) {
                rcvr.SetStopped();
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

template <typename StateT, typename ValT, size_t Idx>
struct WhenAllReceiver {
    StateT* state;

    template <typename U>
    void SetValue(U&& v) noexcept {
        if constexpr (Idx == 0) state->slot0.Emplace(std::forward<U>(v));
        else state->slot1.Emplace(std::forward<U>(v));
        state->FinishOne();
    }

    void SetError(ExecError e) noexcept {
        if (!state->has_error.exchange(true, std::memory_order_acq_rel)) {
            state->err = e;
        }
        state->FinishOne();
    }

    void SetStopped() noexcept {
        state->has_stopped.store(true, std::memory_order_release);
        state->FinishOne();
    }
};

template <typename StateT, size_t Idx>
struct WhenAllReceiver<StateT, void, Idx> {
    StateT* state;

    void SetValue() noexcept {
        state->FinishOne();
    }

    void SetError(ExecError e) noexcept {
        if (!state->has_error.exchange(true, std::memory_order_acq_rel)) {
            state->err = e;
        }
        state->FinishOne();
    }

    void SetStopped() noexcept {
        state->has_stopped.store(true, std::memory_order_release);
        state->FinishOne();
    }
};

template <typename S1, typename S2, typename Rcvr>
struct WhenAllOp {
    using R1     = typename std::remove_cvref_t<S1>::value_type;
    using R2     = typename std::remove_cvref_t<S2>::value_type;
    using StateT = WhenAllState<R1, R2, Rcvr>;
    using Rcvr0  = WhenAllReceiver<StateT, R1, 0>;
    using Rcvr1  = WhenAllReceiver<StateT, R2, 1>;
    using Op1T   = decltype(std::declval<S1>().Connect(std::declval<Rcvr0>()));
    using Op2T   = decltype(std::declval<S2>().Connect(std::declval<Rcvr1>()));

    StateT state;
    Op1T   op1;
    Op2T   op2;

    template <typename A, typename B, typename R>
    WhenAllOp(A&& a, B&& b, R&& r) noexcept
        : state{std::forward<R>(r)},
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
    static constexpr bool kNeedsMainTick =
        std::remove_cvref_t<S1>::kNeedsMainTick ||
        std::remove_cvref_t<S2>::kNeedsMainTick;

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

// ==================== 7. SyncWait State & Receiver ====================
template <typename ValueT>
struct SyncWaitState {
    std::atomic<bool>              done{false};
    Option<Result<ValueT, ExecError>> result{};
};

template <typename ValueT>
struct SyncWaitReceiver {
    SyncWaitState<ValueT>* state;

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

template <typename T>
struct SlotShared {
    std::atomic<uint32_t>             refs{2};
    std::atomic<uint8_t>              status{static_cast<uint8_t>(SlotStatus::Pending)};
    std::atomic<bool>                 cancelled{false};
    Option<Result<T, ExecError>>      result{};
    void*                             raw_block   = nullptr;
    size_t                            alloc_bytes = 0;
    size_t                            alloc_align = 0;
    uint8_t                           alloc_kind  = 0;
    void (*destroy_fn)(void* block, size_t bytes, size_t align, uint8_t kind) noexcept = nullptr;
};

template <typename T>
inline void ReleaseSlotShared(SlotShared<T>* s) noexcept {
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

template <typename T>
struct SlotReceiver {
    SlotShared<T>* shared;

    template <typename U>
    requires (!std::is_void_v<T>)
    void SetValue(U&& v) noexcept {
        if (!shared->cancelled.load(std::memory_order_acquire)) {
            shared->result = Result<T, ExecError>::MakeOk(std::forward<U>(v));
            shared->status.store(static_cast<uint8_t>(SlotStatus::Ready), std::memory_order_release);
        }
        ReleaseSlotShared(shared);
    }

    void SetValue() noexcept requires std::is_void_v<T> {
        if (!shared->cancelled.load(std::memory_order_acquire)) {
            shared->result = Result<void, ExecError>::MakeOk();
            shared->status.store(static_cast<uint8_t>(SlotStatus::Ready), std::memory_order_release);
        }
        ReleaseSlotShared(shared);
    }

    void SetError(ExecError err) noexcept {
        if (!shared->cancelled.load(std::memory_order_acquire)) {
            shared->result = Result<T, ExecError>::MakeErr(err);
            shared->status.store(static_cast<uint8_t>(SlotStatus::Ready), std::memory_order_release);
        }
        ReleaseSlotShared(shared);
    }

    void SetStopped() noexcept {
        if (!shared->cancelled.load(std::memory_order_acquire)) {
            shared->result = Result<T, ExecError>::MakeErr(ExecError::Cancelled);
            shared->status.store(static_cast<uint8_t>(SlotStatus::Ready), std::memory_order_release);
        }
        ReleaseSlotShared(shared);
    }
};

template <typename T, typename SenderArg>
struct TypedSlotBlock {
    SlotShared<T> shared{};
    using OpT = decltype(std::declval<SenderArg>().Connect(std::declval<SlotReceiver<T>>()));
    OpT op;

    explicit TypedSlotBlock(SenderArg s, size_t bytes, size_t align, uint8_t kind) noexcept
        : shared{},
          op(std::forward<SenderArg>(s).Connect(SlotReceiver<T>{&shared})) {
        shared.raw_block   = this;
        shared.alloc_bytes = bytes;
        shared.alloc_align = align;
        shared.alloc_kind  = kind;
        shared.destroy_fn  = &Destroy;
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

// N-ary WhenAll (3-4) is built by nesting the tested 2-ary sender and
// flattening one level: WhenAll(a, b, c) = Then(WhenAll(WhenAll(a, b), c)).
// Only the left-nested shape Tuple<Tuple<..>, X> needs flattening; every
// other 2-ary collapse (void absorption, scalar passthrough) is already
// flat, so a single by-value fallback covers them.
struct WhenAllFlatten3 {
    void operator()() const noexcept {}
    template <typename A, typename B, typename C>
    Tuple<A, B, C> operator()(Tuple<Tuple<A, B>, C>&& t) const noexcept {
        return Tuple<A, B, C>{std::move(t._0._0), std::move(t._0._1),
                              std::move(t._1)};
    }
    template <typename V> V operator()(V v) const noexcept { return v; }
};

struct WhenAllFlatten4 {
    void operator()() const noexcept {}
    template <typename A, typename B, typename C>
    Tuple<A, B, C> operator()(Tuple<Tuple<A, B>, C>&& t) const noexcept {
        return Tuple<A, B, C>{std::move(t._0._0), std::move(t._0._1),
                              std::move(t._1)};
    }
    template <typename A, typename B, typename C, typename D>
    Tuple<A, B, C, D> operator()(Tuple<Tuple<A, B, C>, D>&& t) const noexcept {
        return Tuple<A, B, C, D>{std::move(t._0._0), std::move(t._0._1),
                                 std::move(t._0._2), std::move(t._1)};
    }
    template <typename V> V operator()(V v) const noexcept { return v; }
};

// Seconds since host boot via the controlled CRT clock (Clock_GetRealTime).
// Negative when the clock is unavailable: callers fall back to an
// unbounded spin on exotic hosts instead of inventing a time source
// (COFF .obj modules may not import QPC/GetTickCount).
inline double ExecNowSec() noexcept {
    if (::fn::detail::g_Crt && ::fn::detail::g_Crt->NanoTime) {
        return ::fn::detail::g_Crt->NanoTime();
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

template <typename S1, typename S2, typename S3>
requires (detail::IsSender<std::remove_cvref_t<S1>> &&
          detail::IsSender<std::remove_cvref_t<S2>> &&
          detail::IsSender<std::remove_cvref_t<S3>>)
constexpr auto WhenAll(S1&& s1, S2&& s2, S3&& s3) noexcept {
    return Then(WhenAll(WhenAll(std::forward<S1>(s1), std::forward<S2>(s2)),
                        std::forward<S3>(s3)),
                detail::WhenAllFlatten3{});
}

template <typename S1, typename S2, typename S3, typename S4>
requires (detail::IsSender<std::remove_cvref_t<S1>> &&
          detail::IsSender<std::remove_cvref_t<S2>> &&
          detail::IsSender<std::remove_cvref_t<S3>> &&
          detail::IsSender<std::remove_cvref_t<S4>>)
constexpr auto WhenAll(S1&& s1, S2&& s2, S3&& s3, S4&& s4) noexcept {
    return Then(WhenAll(WhenAll(std::forward<S1>(s1), std::forward<S2>(s2),
                                std::forward<S3>(s3)),
                        std::forward<S4>(s4)),
                detail::WhenAllFlatten4{});
}

template <typename T = void> class AsyncSlot;

// ==================== Consumers: SyncWaitTimeout, SyncWait & AsyncSlot ====================
template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
inline auto SyncWaitTimeout(Sender&& s, dota::Duration timeout) noexcept
    -> Result<typename std::remove_cvref_t<Sender>::value_type, ExecError> {
    static_assert(!std::remove_cvref_t<Sender>::kNeedsMainTick,
                  "fn::exec::SyncWait* cannot drive GameTick senders; use "
                  "AsyncSlot and drain them with host.Tick");
    if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_IsMainThread &&
        ::dota::detail::g_Api->Jobs_IsMainThread()) {
        FN_ASSERT(false, "fn::exec::SyncWait* must not run on the main thread");
    }
    using ValueT = typename std::remove_cvref_t<Sender>::value_type;
    // Heap-backed slot (refcounted): on timeout we Cancel() and return while
    // an in-flight producer still holds its ref. Its late completion only
    // drops the result and frees the block, so a timeout can never leave a
    // dangling receiver behind (unlike a stack-allocated op).
    AsyncSlot<ValueT> slot;
    if (!slot.Start(std::forward<Sender>(s))) {
        return Result<ValueT, ExecError>::MakeErr(ExecError::Failed);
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
                return Result<ValueT, ExecError>::MakeErr(ExecError::Timeout);
            }
        }
        _mm_pause();
    }
    auto taken = slot.TakeResult();
    if (taken.HasValue()) {
        return std::move(taken.Value());
    }
    return Result<ValueT, ExecError>::MakeErr(ExecError::Failed);
}

// Legacy entry point, kept for compatibility: bounded at 30 s so a wedged
// pipeline surfaces Err(Timeout) instead of hanging the caller forever.
// Prefer SyncWaitTimeout with an explicit budget.
template <typename Sender>
requires detail::IsSender<std::remove_cvref_t<Sender>>
inline auto SyncWait(Sender&& s) noexcept
    -> Result<typename std::remove_cvref_t<Sender>::value_type, ExecError> {
    return SyncWaitTimeout(std::forward<Sender>(s), dota::Duration{30.0f});
}

template <typename T = void>
class AsyncSlot {
    detail::SlotShared<T>* state_ = nullptr;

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
        using SenderVal = typename std::remove_cvref_t<Sender>::value_type;
        if constexpr (std::is_void_v<T>) {
            static_assert(std::is_void_v<SenderVal>,
                          "AsyncSlot<void> requires a sender with void value_type");
        } else {
            static_assert(std::is_constructible_v<T, SenderVal>,
                          "AsyncSlot<T> sender value_type is not convertible to T");
        }

        if (IsPending()) return false;
        ReleaseState();

        using BlockT = detail::TypedSlotBlock<T, Sender&&>;
        uint8_t kind = 0u;
        void* raw = detail::ExecAlloc(sizeof(BlockT), alignof(BlockT), kind);
        if (!raw) return false;

        auto* block = ::new (raw) BlockT(std::forward<Sender>(sender), sizeof(BlockT), alignof(BlockT), kind);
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

    Option<Result<T, ExecError>> TakeResult() noexcept {
        if (!IsReady()) return {};
        Option<Result<T, ExecError>> out(std::move(state_->result));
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

} // namespace fn::exec
