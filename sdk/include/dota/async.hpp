#pragma once

#include "dota/cast_types.hpp"
#include "dota/entities.hpp"
#include "fn/coro.hpp"
#include "fn/exec.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"
#include "fn/stop_token.hpp"
#include "fn/timer_wheel.hpp"

#include <array>
#include <atomic>
#include <coroutine>
#include <cstdint>
#include <new>
#include <source_location>
#include <type_traits>
#include <utility>

namespace dota {

namespace detail_async {

inline float CurrentGameTime() noexcept {
    return (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
               ? detail::g_Api->GameRules_GetGameTime()
               : 0.0f;
}

inline float CurrentPing() noexcept {
    return (detail::g_Api && detail::g_Api->GameRules_GetPing)
               ? detail::g_Api->GameRules_GetPing()
               : 0.0f;
}

// Fresh game-clock reading in ns for wheel deadlines (SAM-112 fix): stamped
// at arm time, never from hub_->game_ns_now (the hub only moves on pump runs,
// so its clock goes stale before the first run or across a clock rewind).
inline uint64_t GameNowNs() noexcept {
    return static_cast<uint64_t>(static_cast<double>(CurrentGameTime()) *
                                 1000000000.0);
}

// ---- Timer-wheel pump (SAM-112): one GameTick dispatch per tick serves all
// armed WaitTicks/WaitSeconds/WaitUntil-deadline nodes. The pump advances
// both hub scales (tick count + game-clock ns) and re-arms itself while the
// hub has pending timers. Game-thread only; waiters never poll per tick.
inline void TimerPumpDispatch(void* ctx) noexcept {
    (void)ctx;
    ::fn::TimerHub& hub = ::fn::DefaultTimerHub();
    hub.PumpTick();
    hub.PumpGameNs(static_cast<uint64_t>(
        static_cast<double>(CurrentGameTime()) * 1000000000.0));
    if (hub.Pending() > 0) {
        ::fn::exec::GameTick().Enqueue(&TimerPumpDispatch, nullptr);
    } else {
        hub.DisarmPump();
    }
}

inline void EnsureTimerPump() noexcept {
    ::fn::TimerHub& hub = ::fn::DefaultTimerHub();
    if (!hub.pump_armed()) {
        hub.ArmPump();
        ::fn::exec::GameTick().Enqueue(&TimerPumpDispatch, nullptr);
    }
}

enum class CoroMemKind : uint8_t {
    Quota  = 1,
    Mem    = 2,
    Global = 3,
};

struct alignas(16) CoroMemHeader {
    uint64_t    magic = 0;
    uint32_t    total_bytes = 0;
    uint16_t    hdr_offset = 0;
    uint8_t     align_shift = 4;
    CoroMemKind kind = CoroMemKind::Quota;
};
static_assert(sizeof(CoroMemHeader) == 16);

inline constexpr uint64_t kAsyncCoroMagic = 0x444F544154534B31ULL;

inline uint8_t CalcAlignShift(std::size_t al) noexcept {
    uint8_t shift = 0;
    while ((std::size_t{1} << shift) < al && shift < 30) {
        ++shift;
    }
    return shift;
}

inline void* AllocCoroBytes(std::size_t sz, std::size_t align) noexcept {
    const uint8_t al_shift = CalcAlignShift(align < 16 ? 16 : align);
    const std::size_t al = std::size_t{1} << al_shift;
    const std::size_t hdr_pad = (sizeof(CoroMemHeader) + al - 1) & ~(al - 1);
    const std::size_t total = sz + hdr_pad;

    auto init_hdr = [hdr_pad, total, al_shift](void* raw, CoroMemKind kind) noexcept -> void* {
        if (!raw) return nullptr;
        auto* base = static_cast<uint8_t*>(raw);
        auto* user = base + hdr_pad;
        auto* hdr = reinterpret_cast<CoroMemHeader*>(user - sizeof(CoroMemHeader));
        hdr->magic       = kAsyncCoroMagic;
        hdr->total_bytes = static_cast<uint32_t>(total);
        hdr->hdr_offset  = static_cast<uint16_t>(hdr_pad);
        hdr->align_shift = al_shift;
        hdr->kind        = kind;
        return user;
    };

    if (detail::g_Api && detail::g_Api->Crt_QuotaAlloc) {
        if (void* p = detail::g_Api->Crt_QuotaAlloc(total, al)) {
            return init_hdr(p, CoroMemKind::Quota);
        }
    }
    if (detail::g_Api && detail::g_Api->Mem_Alloc) {
        if (void* p = detail::g_Api->Mem_Alloc(total, al)) {
            return init_hdr(p, CoroMemKind::Mem);
        }
    }
#if !defined(DOTA_BUILD_COFF) && !defined(DOTA_TARGET_COFF)
    void* p = (al > __STDCPP_DEFAULT_NEW_ALIGNMENT__)
                  ? ::operator new(total, std::align_val_t{al}, std::nothrow)
                  : ::operator new(total, std::nothrow);
    return init_hdr(p, CoroMemKind::Global);
#else
    return nullptr;
#endif
}

inline void FreeCoroBytes(void* user_ptr) noexcept {
    if (!user_ptr) return;
    auto* hdr = reinterpret_cast<CoroMemHeader*>(static_cast<uint8_t*>(user_ptr) - sizeof(CoroMemHeader));
    if (hdr->magic != kAsyncCoroMagic) return;
    const uint32_t total = hdr->total_bytes;
    const uint16_t offset = hdr->hdr_offset;
    const std::size_t al = std::size_t{1} << hdr->align_shift;
    const CoroMemKind kind = hdr->kind;
    hdr->magic = 0;

    void* raw = static_cast<uint8_t*>(user_ptr) - offset;
    if (kind == CoroMemKind::Quota) {
        if (detail::g_Api && detail::g_Api->Crt_QuotaFree) {
            detail::g_Api->Crt_QuotaFree(raw, total, al);
        }
    } else if (kind == CoroMemKind::Mem) {
        if (detail::g_Api && detail::g_Api->Mem_Free) {
            detail::g_Api->Mem_Free(raw);
        }
    }
#if !defined(DOTA_BUILD_COFF) && !defined(DOTA_TARGET_COFF)
    else if (kind == CoroMemKind::Global) {
        if (al > __STDCPP_DEFAULT_NEW_ALIGNMENT__) {
            ::operator delete(raw, std::align_val_t(al), std::nothrow);
        } else {
            ::operator delete(raw, std::nothrow);
        }
    }
#endif
}

struct PromiseMemBase {
    static void* operator new(std::size_t sz) noexcept {
        return AllocCoroBytes(sz, alignof(std::max_align_t));
    }
    static void* operator new(std::size_t sz, std::align_val_t al) noexcept {
        return AllocCoroBytes(sz, static_cast<std::size_t>(al));
    }
    static void operator delete(void* p) noexcept {
        FreeCoroBytes(p);
    }
    static void operator delete(void* p, std::size_t) noexcept {
        FreeCoroBytes(p);
    }
    static void operator delete(void* p, std::align_val_t) noexcept {
        FreeCoroBytes(p);
    }
    static void operator delete(void* p, std::size_t, std::align_val_t) noexcept {
        FreeCoroBytes(p);
    }
};

// ---- co_await over fn::exec senders (SAM-59) ----
//
// A Task coroutine may co_await any GameTick-affine exec sender
// (kNeedsMainTick) or any inline-sync sender (Just and pure Then/WhenAll
// compositions over Just, which complete inside Start() on the calling
// thread; see IsInlineSyncSender). Pool-affine senders are rejected by the
// static_assert in await_transform. The awaiter
// moves the sender into a quota-allocated block that also owns the operation
// state:
//
//   plain sender (value V)             -> await_resume gives Result<V, ExecError>
//   domain sender (value Result<U, E>) -> await_resume gives Result<U, E> as-is
//     (tick/cast/order senders below; they only ever SetValue, never the
//     transport SetError — so no mapping of ExecError into domain errors)
//
// Stop/cancel never resumes and never invents a value: SetStopped, a requested
// StopToken, or an owner abandon parks the frame until the owner destroys the
// Task. Same drain rule as exec::AsyncSlot: after abandon, pump one game tick
// so the queued dispatch can release the block (quota stays balanced).
// Game-thread only: completions run on the GameTick pump; pool-affine senders
// are rejected by a static_assert in await_transform (see below).

struct TaskPromiseBase;

// Marks a pre-stopped/OOM park on the promise. Declared here (promise still
// incomplete: MSVC defers the member access, GCC/Clang diagnose it) and
// defined after TaskPromiseBase; keeps SenderAwaiter above the promise.
inline void MarkAwaitParked(TaskPromiseBase* owner) noexcept;

struct AwaitHead {
    std::coroutine_handle<> handle{};
    fn::StopToken stop{};
    // Atomics, mirroring exec::SlotShared: the owner side (Task::Step/Cancel
    // on the game thread) races the completion side (GameTick dispatch; and
    // any scheduler the sender is bound to) on refs/cancelled/ready.
    std::atomic<uint32_t> refs{2}; // owner (promise) + in-flight op
    std::atomic<bool> cancelled{false};
    std::atomic<bool> suspended{false};
    std::atomic<bool> ready{false};
    void (*destroy)(AwaitHead*) noexcept = nullptr;
};

inline void ReleaseAwaitRef(AwaitHead* b) noexcept {
    if (!b) return;
    if (b->refs.fetch_sub(1u, std::memory_order_acq_rel) == 1u) {
        auto d = b->destroy;
        if (d) d(b);
    }
}

template <typename R>
struct AwaitBlock : AwaitHead {
    fn::Option<R> result{};
};

// Shared tail: park without resuming (no fake value, no leak of the op ref).
template <typename R>
inline void AwaitPark(AwaitBlock<R>* b) noexcept {
    if (!b) return;
    b->cancelled.store(true, std::memory_order_release);
    b->ready.store(false, std::memory_order_release);
    ReleaseAwaitRef(b); // op ref; the owner ref is released by abandon/resume
}

// Shared tail: deliver a value unless stopped/cancelled (then park instead).
template <typename R>
inline void AwaitComplete(AwaitBlock<R>* b, R r) noexcept {
    if (!b || b->cancelled.load(std::memory_order_acquire) ||
        b->stop.stop_requested()) {
        AwaitPark(b);
        return;
    }
    b->result = fn::Option<R>(std::move(r));
    b->ready.store(true, std::memory_order_release);
    const bool go =
        b->suspended.exchange(false, std::memory_order_acq_rel);
    ReleaseAwaitRef(b); // op ref
    if (go) b->handle.resume();
}

// Receiver for plain senders: value V travels as Result<V, ExecError>;
// stopped parks the frame (owner destroys the Task).
template <typename V>
struct PlainAwaitReceiver {
    using R = fn::Result<V, fn::exec::ExecError>;
    AwaitBlock<R>* b = nullptr;

    // Lets re-enqueueing senders (ticks/time/until) bail out early instead of
    // burning ticks after the owner abandoned us. Foreign receivers (e.g. the
    // exec AsyncSlot) simply lack this method and keep old behavior.
    bool Abandoned() const noexcept {
        return !b || b->cancelled.load(std::memory_order_acquire) ||
               b->stop.stop_requested();
    }

    void SetValue() noexcept requires std::is_void_v<V> {
        AwaitComplete(b, R::MakeOk());
    }
    template <typename U>
    void SetValue(U&& v) noexcept requires (!std::is_void_v<V>) {
        AwaitComplete(b, R::MakeOk(std::forward<U>(v)));
    }
    void SetError(fn::exec::ExecError e) noexcept {
        AwaitComplete(b, R::MakeErr(e));
    }
    void SetStopped() noexcept { AwaitPark(b); }
};

// Receiver for domain senders (value already Result<U, E>): delivered as-is.
// Transport SetError never fires for these senders by construction; if one
// ever does (author-composed error link), park rather than invent a value.
template <typename U, typename E>
struct DomainAwaitReceiver {
    using R = fn::Result<U, E>;
    AwaitBlock<R>* b = nullptr;

    bool Abandoned() const noexcept {
        return !b || b->cancelled.load(std::memory_order_acquire) ||
               b->stop.stop_requested();
    }

    void SetValue(R&& r) noexcept { AwaitComplete(b, std::move(r)); }
    void SetValue(const R& r) noexcept requires std::is_copy_constructible_v<R> {
        AwaitComplete(b, r);
    }
    void SetError(fn::exec::ExecError) noexcept { AwaitPark(b); }
    void SetStopped() noexcept { AwaitPark(b); }
};

template <typename T>
struct IsDomainValue : std::false_type {};
template <typename U, typename E>
struct IsDomainValue<fn::Result<U, E>> : std::true_type {};

template <typename R>
struct UnwrapDomain;
template <typename U, typename E>
struct UnwrapDomain<fn::Result<U, E>> {
    using value = U;
    using error = E;
};

// Inline-sync senders complete inside Start() on the calling (game) thread,
// so awaiting them never hops threads and never resumes the frame elsewhere:
// Just, and Then/WhenAll compositions that stay over Just. Every other
// deferred sender (Schedule/ContinuesOn/Bulk, any pool hop) must be
// GameTick-affine (kNeedsMainTick) to be awaited from a Task.
template <typename S>
struct IsInlineSyncSender : std::false_type {};
template <typename T>
struct IsInlineSyncSender<fn::exec::detail::JustSender<T>> : std::true_type {};
template <>
struct IsInlineSyncSender<fn::exec::detail::JustSender<void>> : std::true_type {};
template <typename C, typename F>
struct IsInlineSyncSender<fn::exec::detail::ThenSender<C, F>>
    : IsInlineSyncSender<std::remove_cvref_t<C>> {};
template <typename S1, typename S2>
struct IsInlineSyncSender<fn::exec::detail::WhenAllSender<S1, S2>>
    : std::bool_constant<IsInlineSyncSender<std::remove_cvref_t<S1>>::value &&
                         IsInlineSyncSender<std::remove_cvref_t<S2>>::value> {};

template <typename Sender, typename R, bool Domain>
struct AwaitOpBlock;

template <typename Sender, typename R>
struct AwaitOpBlock<Sender, R, false> : AwaitBlock<R> {
    using Rcvr = PlainAwaitReceiver<typename Sender::value_type>;
    using OpT = decltype(std::declval<Sender&&>().Connect(std::declval<Rcvr>()));

    Sender sender;
    fn::exec::detail::ValueSlot<OpT> op;

    explicit AwaitOpBlock(Sender s) noexcept(
        std::is_nothrow_move_constructible_v<Sender>)
        : sender(std::move(s)) {}

    static void Destroy(AwaitHead* h) noexcept {
        auto* self = static_cast<AwaitOpBlock*>(h);
        self->~AwaitOpBlock();
        FreeCoroBytes(self);
    }
};

template <typename Sender, typename R>
struct AwaitOpBlock<Sender, R, true> : AwaitBlock<R> {
    using Dom = UnwrapDomain<R>;
    using Rcvr = DomainAwaitReceiver<typename Dom::value, typename Dom::error>;
    using OpT = decltype(std::declval<Sender&&>().Connect(std::declval<Rcvr>()));

    Sender sender;
    fn::exec::detail::ValueSlot<OpT> op;

    explicit AwaitOpBlock(Sender s) noexcept(
        std::is_nothrow_move_constructible_v<Sender>)
        : sender(std::move(s)) {}

    static void Destroy(AwaitHead* h) noexcept {
        auto* self = static_cast<AwaitOpBlock*>(h);
        self->~AwaitOpBlock();
        FreeCoroBytes(self);
    }
};

// Awaiter: owns the sender until suspension commits it into the heap block.
template <typename Sender, typename R, bool Domain>
struct SenderAwaiter {
    using BlockT = AwaitOpBlock<Sender, R, Domain>;
    using Rcvr = typename BlockT::Rcvr;

    Sender sender;
    fn::StopToken stop{};
    AwaitHead** pending_slot = nullptr;
    TaskPromiseBase* owner = nullptr;
    AwaitBlock<R>* block = nullptr;
    fn::Option<R> inline_result{};
    bool suspended = false;

    bool await_ready() const noexcept { return false; }

    bool await_suspend(std::coroutine_handle<> h) noexcept {
        static_assert(std::is_move_constructible_v<R>,
                      "co_awaited sender value must be movable");
        // Pre-stopped: park without starting anything; the owner destroys us.
        // No block exists, so record the park on the promise itself: Step()
        // must not resume into await_resume with an empty inline_result.
        if (stop.stop_requested()) {
            MarkAwaitParked(owner);
            return true;
        }
        void* raw = AllocCoroBytes(sizeof(BlockT), alignof(BlockT));
        if (!raw) {
            // OOM with no domain value to invent: plain senders report
            // Err(Failed) inline; domain senders park (owner destroys us).
            if constexpr (!Domain) {
                inline_result =
                    fn::Option<R>(R::MakeErr(fn::exec::ExecError::Failed));
                return false;
            }
            MarkAwaitParked(owner);
            return true;
        }
        auto* b = ::new (raw) BlockT(std::move(sender));
        b->handle = h;
        b->stop = stop;
        b->destroy = &BlockT::Destroy;
        b->op.EmplaceFrom(
            [b]() noexcept { return std::move(b->sender).Connect(Rcvr{b}); });
        b->op.Ptr()->Start();
        if (b->ready.load(std::memory_order_acquire)) {
            inline_result = std::move(b->result);
            b->result.Reset();
            ReleaseAwaitRef(b); // owner ref (the op ref went out in Complete)
            return false;
        }
        if (b->cancelled.load(std::memory_order_acquire) ||
            stop.stop_requested()) {
            // Start completed synchronously into a stop (SetStopped parks and
            // already released the op ref): keep the block alive as parked so
            // Step() sees pending and never resumes into await_resume. The
            // owner ref goes out with AbandonPending on destroy.
            b->suspended.store(true, std::memory_order_release);
            if (pending_slot) *pending_slot = b;
            block = b;
            suspended = true;
            return true;
        }
        b->suspended.store(true, std::memory_order_release);
        if (pending_slot) *pending_slot = b;
        block = b;
        suspended = true;
        return true;
    }

    R await_resume() noexcept {
        // Parked frames (await_parked, or a parked block in pending) never
        // resume: Step()/StepChildHandle return early and the owner destroys
        // the frame. Reaching here always means a value is present.
        if (suspended && block) {
            R out = std::move(block->result.Value());
            block->result.Reset();
            if (pending_slot) *pending_slot = nullptr;
            AwaitBlock<R>* b = block;
            block = nullptr;
            suspended = false;
            ReleaseAwaitRef(b); // owner ref
            return out;
        }
        R out = std::move(inline_result.Value());
        inline_result.Reset();
        return out;
    }
};

struct TaskPromiseBase : PromiseMemBase {
    fn::StopToken stop{};
    // Reason slot for the owner's cancel source (raw code; the domain header
    // maps it to dota::CancelReason, async stays domain-free). Set alongside
    // the stop token; readable while the frame is parked, so a suspended task
    // carries its cancellation reason. Never affects park/resume semantics.
    const std::atomic<uint8_t>* stop_reason_ = nullptr;
    AwaitHead* pending = nullptr;
    // Parked with no op block (pre-stopped await, OOM on a domain sender):
    // no value will ever arrive; Step() must not resume, the owner destroys
    // the frame. Game-thread only, like the rest of the promise state.
    bool await_parked = false;
    bool (*child_step)(void*) = nullptr;
    void* child_ctx = nullptr;
    // SAM-186 (F-16/R-16): symmetric Task-in-Task link + async stack node.
    // parent resumes here on child completion (no Step polling, no stack
    // growth); frame chains parent->child for the debugger (24 B max).
    std::coroutine_handle<> parent{};
    std::coroutine_handle<> active_child{};
    bool awaiting_child = false;
    fn::AsyncFrame frame{};
    // SAM-217 U-03/R-16: innermost suspended child promise (child frame
    // chain); Step publishes its frame chain to the inspector Tasks view.
    // active_parent_pr is the back-pointer used to unlink on destroy.
    TaskPromiseBase* active_child_pr = nullptr;
    TaskPromiseBase* active_parent_pr = nullptr;

    const fn::AsyncFrame* InnermostFrame() const noexcept {
        const TaskPromiseBase* cur = this;
        while (cur->active_child_pr != nullptr)
            cur = cur->active_child_pr;
        return &cur->frame;
    }

    ~TaskPromiseBase() noexcept { AbandonPending(); }

    void AbandonPending() noexcept {
        if (pending) {
            pending->cancelled.store(true, std::memory_order_release);
            AwaitHead* b = pending;
            pending = nullptr;
            ReleaseAwaitRef(b); // owner ref; the queued dispatch frees the rest
        }
        // SAM-186 (F-16): symmetric child link — destroy cascades to the
        // child frame, so parent Cancel runs the child Defer chain too.
        if (active_child) {
            active_child.destroy();
            active_child = {};
        }
        awaiting_child = false;
        active_child_pr = nullptr;
        active_parent_pr = nullptr;
        parent = {};
        child_step = nullptr;
        child_ctx = nullptr;
    }

    void SetChild(bool (*step_fn)(void*), void* child_ptr) noexcept {
        child_step = step_fn;
        child_ctx = child_ptr;
    }

    std::suspend_always initial_suspend() noexcept { return {}; }
    // SAM-186 (F-16): symmetric completion — the child resumes its parent
    // directly instead of parking for a Step() poll, so co_await chains do
    // not grow the native stack.
    struct FinalResumeParent {
        std::coroutine_handle<> parent{};
        bool await_ready() noexcept { return false; }
        std::coroutine_handle<> await_suspend(
            std::coroutine_handle<>) noexcept {
            if (parent)
                return parent;
            return std::noop_coroutine();
        }
        void await_resume() noexcept {}
    };
    FinalResumeParent final_suspend() noexcept { return FinalResumeParent{parent}; }
    void unhandled_exception() noexcept {
        // Unreachable by construction: every promise/awaiter/op method is
        // noexcept and nothing here throws (COFF: no exceptions). Kept because
        // the compiler requires it; every new awaiter passes the .obj
        // exception-externals audit.
    }

    template <typename S>
        requires fn::exec::detail::IsSender<std::remove_cvref_t<S>>
    auto await_transform(S s) noexcept {
        using Ds = std::remove_cvref_t<S>;
        // Affinity is enforced, not commented: a Task is stepped on the game
        // thread and its completions resume the coroutine frame there, so
        // only GameTick-affine senders and inline-sync senders (Just and pure
        // Then/WhenAll compositions over Just, see IsInlineSyncSender) may be
        // awaited. Pool-affine senders (ContinuesOn(WorkerPool()),
        // bulk/parallel work) complete on a worker and must go through
        // fn::Scope/JoinHandle instead.
        static_assert(Ds::kNeedsMainTick ||
                          IsInlineSyncSender<Ds>::value,
                      "dota::Task may only co_await GameTick-affine senders "
                      "(kNeedsMainTick) or inline-sync senders (Just and pure "
                      "Then/WhenAll compositions over Just); offload pool "
                      "work via fn::Scope");
        using V = typename Ds::value_type;
        if constexpr (IsDomainValue<V>::value) {
            return SenderAwaiter<Ds, V, true>{std::move(s), stop, &pending,
                                             this};
        } else {
            using R = fn::Result<V, fn::exec::ExecError>;
            return SenderAwaiter<Ds, R, false>{std::move(s), stop, &pending,
                                              this};
        }
    }

    template <typename A>
        requires (!fn::exec::detail::IsSender<std::remove_cvref_t<A>>)
    decltype(auto) await_transform(A&& a) noexcept {
        return std::forward<A>(a);
    }
};

inline void MarkAwaitParked(TaskPromiseBase* owner) noexcept {
    if (owner) owner->await_parked = true;
}

template <typename HandleT>
inline bool StepChildHandle(void* p) noexcept {
    auto h = *static_cast<HandleT*>(p);
    if (!h || h.done()) return false;
    auto& pr = h.promise();
    if (pr.stop.stop_requested()) {
        if (pr.active_parent_pr != nullptr &&
            pr.active_parent_pr->active_child_pr == &pr)
            pr.active_parent_pr->active_child_pr = nullptr;
        h.destroy();
        *static_cast<HandleT*>(p) = {};
        return false;
    }
    if (pr.pending || pr.await_parked) return true;
    // SAM-186: a nested symmetric await drives itself via sender dispatches
    // and resumes its parent on completion — never resume a parked frame.
    if (pr.awaiting_child) return true;
    if (pr.child_step) {
        if (pr.child_step(pr.child_ctx)) return true;
        pr.child_step = nullptr;
        pr.child_ctx = nullptr;
    }
    // The child may carry a completion link to its parent (legacy in-flight
    // branch sets parent for dispatch-driven completion). A poll-driven
    // resume must not take that link: the transfer would resume the parent
    // inline while the owner's Step() resumes it explicitly below (double
    // resume plus use-after-free of the destroyed child). Park the link
    // across the poll; the dispatch path (no poll active) keeps it.
    auto saved_parent = pr.parent;
    pr.parent = {};
    h.resume();
    if (!h.done()) {
        pr.parent = saved_parent;
        return true;
    }
    return false;
}

} // namespace detail_async

// ---- Wait senders (SAM-59, wheel-armed in SAM-112): Tick/Time/Predicate
// waits as plain exec senders. WaitTicks/WaitSeconds arm one intrusive node
// on the process TimerHub (tick scale / game-clock ns scale, §7.6) and park;
// a single GameTick pump dispatch per tick fires everything due — no waiter
// polls per tick. WaitUntil still polls its predicate each tick (a predicate
// cannot be wheeled) but its deadline rides the ns scale. Public signatures
// unchanged. co_await on any of them yields Result<..., ExecError> (stopped
// parks).

struct WaitTicks : fn::exec::detail::SenderTag {
    using value_type = void;
    using error_type = fn::exec::ExecError;
    static constexpr bool kNeedsMainTick = true;

    uint32_t ticks = 1;

    // Not an aggregate (SenderTag base): keeps WaitTicks{n} working.
    constexpr WaitTicks() noexcept = default;
    constexpr WaitTicks(uint32_t n) noexcept : ticks(n) {}

    template <typename Rcvr>
    struct Op {
        uint32_t left = 0;
        Rcvr rcvr;
        ::fn::TimerHub* hub_ = nullptr;
        ::fn::TimerNode node_{};

        Op(uint32_t l, Rcvr r) noexcept : left(l), rcvr(std::move(r)) {}
        Op(const Op&) = delete;
        Op& operator=(const Op&) = delete;
        Op(Op&&) = delete;
        Op& operator=(Op&&) = delete;
        // Unlinks the node if still armed (stop-teardown, coroutine destroy
        // or synchronous completion race): a no-op after FireDue popped it.
        ~Op() noexcept {
            if (hub_ != nullptr) hub_->Cancel(&node_);
        }

        void Start() noexcept {
            if (left == 0) {
                rcvr.SetValue();
                return;
            }
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (rcvr.Abandoned()) {
                    rcvr.SetStopped();
                    return;
                }
            }
            hub_ = &::fn::DefaultTimerHub();
            if (!hub_->ticks.Schedule(&node_, hub_->tick_now + left, this,
                                     &OnFire)) {
                // Quota-exhausted (fail-closed): degrade to one legacy
                // per-tick poll for this op only, so the wait stays live.
                hub_ = nullptr;
                fn::exec::GameTick().Enqueue(&DispatchLegacy, this);
                return;
            }
            detail_async::EnsureTimerPump();
        }

        // What: timer-wheel callback: completes the parked op with success.
        // Low-level: TimerWheel::FireDue invokes fire_(ctx); completes the receiver.
        // Cost: no allocation; one receiver completion, no locks.
        // Thread: game thread; fired from the GameTick pump dispatch.
        static void OnFire(void* ctx) noexcept {
            auto* self = static_cast<Op*>(ctx);
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (self->rcvr.Abandoned()) {
                    self->rcvr.SetStopped();
                    return;
                }
            }
            self->rcvr.SetValue();
        }

        // What: legacy per-tick poll fallback when the wheel rejects the node.
        // Low-level: GameTick().Enqueue re-arms until the deadline passes.
        // Cost: no allocation; one scheduler enqueue per tick, no locks.
        // Thread: game thread; runs on the GameTick scheduler.
        static void DispatchLegacy(void* ctx) noexcept {
            auto* self = static_cast<Op*>(ctx);
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (self->rcvr.Abandoned()) {
                    self->rcvr.SetStopped();
                    return;
                }
            }
            if (self->left > 0 && --self->left == 0) {
                self->rcvr.SetValue();
                return;
            }
            fn::exec::GameTick().Enqueue(&DispatchLegacy, self);
        }
    };

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
        return Op<Rcvr>{ticks, std::move(rcvr)};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return Op<Rcvr>{ticks, std::move(rcvr)};
    }
};

struct WaitSeconds : fn::exec::detail::SenderTag {
    using value_type = void;
    using error_type = fn::exec::ExecError;
    static constexpr bool kNeedsMainTick = true;

    float seconds = 0.0f;

    // Explicit ctor (not aggregate init): the SenderTag base disqualifies
    // the struct as an aggregate on MSVC, like WaitUntil below.
    WaitSeconds(float s = 0.0f) noexcept : seconds(s) {}

    template <typename Rcvr>
    struct Op {
        float seconds = 0.0f;
        Rcvr rcvr;
        ::fn::TimerHub* hub_ = nullptr;
        ::fn::TimerNode node_{};

        Op(float s, Rcvr r) noexcept : seconds(s), rcvr(std::move(r)) {}
        Op(const Op&) = delete;
        Op& operator=(const Op&) = delete;
        Op(Op&&) = delete;
        Op& operator=(Op&&) = delete;
        // Unlinks the node if still armed: a no-op after FireDue popped it.
        ~Op() noexcept {
            if (hub_ != nullptr) hub_->Cancel(&node_);
        }

        void Start() noexcept {
            if (seconds <= 0.0f) {
                rcvr.SetValue();
                return;
            }
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (rcvr.Abandoned()) {
                    rcvr.SetStopped();
                    return;
                }
            }
            // Same deadline as before (game-clock seconds), armed on the ns
            // scale: stamps are caller units, the pump advances the scale
            // from CurrentGameTime each tick.
            hub_ = &::fn::DefaultTimerHub();
            const uint64_t now_ns = detail_async::GameNowNs();
            if (hub_->ClockRewound(now_ns)) {
                // Game clock rewound behind the hub (MockReset/new match):
                // the forward-only ns wheel cannot serve this deadline —
                // legacy per-tick poll (same expiry as before the wheel).
                hub_ = nullptr;
                deadline_ = detail_async::CurrentGameTime() + seconds;
                fn::exec::GameTick().Enqueue(&DispatchLegacy, this);
                return;
            }
            const uint64_t at =
                now_ns +
                static_cast<uint64_t>(static_cast<double>(seconds) *
                                      1000000000.0);
            if (!hub_->nanos.Schedule(&node_, at, this, &OnFire)) {
                // Quota-exhausted (fail-closed): one legacy per-tick poll
                // for this op only, so the wait stays live.
                hub_ = nullptr;
                deadline_ = detail_async::CurrentGameTime() + seconds;
                fn::exec::GameTick().Enqueue(&DispatchLegacy, this);
                return;
            }
            detail_async::EnsureTimerPump();
        }

        // What: timer-wheel callback: completes the parked op with success.
        // Low-level: TimerWheel::FireDue invokes fire_(ctx); completes the receiver.
        // Cost: no allocation; one receiver completion, no locks.
        // Thread: game thread; fired from the GameTick pump dispatch.
        static void OnFire(void* ctx) noexcept {
            auto* self = static_cast<Op*>(ctx);
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (self->rcvr.Abandoned()) {
                    self->rcvr.SetStopped();
                    return;
                }
            }
            self->rcvr.SetValue();
        }

        // What: legacy per-tick poll fallback when the wheel rejects the node.
        // Low-level: GameTick().Enqueue re-arms until the deadline passes.
        // Cost: no allocation; one scheduler enqueue per tick, no locks.
        // Thread: game thread; runs on the GameTick scheduler.
        static void DispatchLegacy(void* ctx) noexcept {
            auto* self = static_cast<Op*>(ctx);
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (self->rcvr.Abandoned()) {
                    self->rcvr.SetStopped();
                    return;
                }
            }
            if (detail_async::CurrentGameTime() >= self->deadline_) {
                self->rcvr.SetValue();
                return;
            }
            fn::exec::GameTick().Enqueue(&DispatchLegacy, self);
        }

        float deadline_ = 0.0f;  // legacy fallback only
    };

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
        return Op<Rcvr>{seconds, std::move(rcvr)};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return Op<Rcvr>{seconds, std::move(rcvr)};
    }
};

struct WaitDuration : fn::exec::detail::SenderTag {
    using value_type = void;
    using error_type = fn::exec::ExecError;
    static constexpr bool kNeedsMainTick = true;

    Duration duration{};

    // Not an aggregate (SenderTag base): keeps WaitDuration{d} working.
    constexpr WaitDuration() noexcept = default;
    constexpr WaitDuration(Duration d) noexcept : duration(d) {}

    template <typename Rcvr>
    auto Connect(Rcvr rcvr) && noexcept {
        return WaitSeconds::Op<Rcvr>{duration.seconds, std::move(rcvr)};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    auto Connect(Rcvr rcvr) const& noexcept {
        return WaitSeconds::Op<Rcvr>{duration.seconds, std::move(rcvr)};
    }
};

template <typename Pred>
struct WaitUntil : fn::exec::detail::SenderTag {
    using value_type = bool;
    using error_type = fn::exec::ExecError;
    static constexpr bool kNeedsMainTick = true;

    Pred predicate;
    float timeout = 5.0f;

    WaitUntil(Pred pred, float timeout_sec = 5.0f) noexcept(
        std::is_nothrow_move_constructible_v<Pred>)
        : predicate(std::move(pred)), timeout(timeout_sec) {}
    WaitUntil(Pred pred, Duration timeout_dur) noexcept(
        std::is_nothrow_move_constructible_v<Pred>)
        : predicate(std::move(pred)), timeout(timeout_dur.seconds) {}

    template <typename Rcvr>
    struct Op {
        Pred predicate;
        float timeout = 5.0f;
        bool done = false;
        Rcvr rcvr;
        ::fn::TimerHub* hub_ = nullptr;
        ::fn::TimerNode node_{};

        Op(Pred p, float t, Rcvr r) noexcept
            : predicate(std::move(p)), timeout(t), rcvr(std::move(r)) {}
        Op(const Op&) = delete;
        Op& operator=(const Op&) = delete;
        Op(Op&&) = delete;
        Op& operator=(Op&&) = delete;
        // Unlinks the deadline node if still armed: no-op after it fired.
        ~Op() noexcept {
            if (hub_ != nullptr) hub_->Cancel(&node_);
        }

        void Start() noexcept {
            if (predicate()) {
                rcvr.SetValue(true);
                return;
            }
            if (timeout <= 0.0f) {
                rcvr.SetValue(false);
                return;
            }
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (rcvr.Abandoned()) {
                    rcvr.SetStopped();
                    return;
                }
            }
            // The predicate still needs its per-tick poll, but the deadline
            // rides the ns scale (same game-clock expiry as before).
            hub_ = &::fn::DefaultTimerHub();
            const uint64_t now_ns = detail_async::GameNowNs();
            if (hub_->ClockRewound(now_ns)) {
                // Game clock rewound behind the hub (MockReset/new match):
                // the forward-only ns wheel cannot serve this deadline —
                // the predicate poll below observes the legacy timeout.
                hub_ = nullptr;  // quota-exhausted path shape, same poll
                deadline_ = detail_async::CurrentGameTime() + timeout;
            } else if (!hub_->nanos.Schedule(
                           &node_,
                           now_ns +
                               static_cast<uint64_t>(
                                   static_cast<double>(timeout) *
                                   1000000000.0),
                           this, &OnFire)) {
                hub_ = nullptr;  // quota-exhausted: the predicate poll
                                 // below still observes the legacy timeout.
                deadline_ = detail_async::CurrentGameTime() + timeout;
            } else {
                detail_async::EnsureTimerPump();
            }
            fn::exec::GameTick().Enqueue(&Dispatch, this);
        }

        static void Dispatch(void* ctx) noexcept {
            auto* self = static_cast<Op*>(ctx);
            if (self->done) return;
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (self->rcvr.Abandoned()) {
                    self->done = true;
                    if (self->hub_ != nullptr) self->hub_->Cancel(&self->node_);
                    self->rcvr.SetStopped();
                    return;
                }
            }
            if (self->predicate()) {
                self->done = true;
                if (self->hub_ != nullptr) self->hub_->Cancel(&self->node_);
                self->rcvr.SetValue(true);
                return;
            }
            if (self->hub_ == nullptr &&
                detail_async::CurrentGameTime() >= self->deadline_) {
                // Legacy path only (wheel rejected the deadline node).
                self->done = true;
                self->rcvr.SetValue(false);
                return;
            }
            fn::exec::GameTick().Enqueue(&Dispatch, self);
        }

        // What: timer-wheel callback: completes the parked op with success.
        // Low-level: TimerWheel::FireDue invokes fire_(ctx); completes the receiver.
        // Cost: no allocation; one receiver completion, no locks.
        // Thread: game thread; fired from the GameTick pump dispatch.
        static void OnFire(void* ctx) noexcept {
            auto* self = static_cast<Op*>(ctx);
            if (self->done) return;
            self->done = true;
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (self->rcvr.Abandoned()) {
                    self->rcvr.SetStopped();
                    return;
                }
            }
            self->rcvr.SetValue(false);
        }

        float deadline_ = 0.0f;  // legacy path only
    };

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
        return Op<Rcvr>{std::move(predicate), timeout, std::move(rcvr)};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
        requires std::is_copy_constructible_v<Pred>
    Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return Op<Rcvr>{predicate, timeout, std::move(rcvr)};
    }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Pred>
WaitUntil(Pred, float = 5.0f) -> WaitUntil<std::decay_t<Pred>>;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Pred>
WaitUntil(Pred, Duration) -> WaitUntil<std::decay_t<Pred>>;

// ---- Awaitable cast (SAM-59): emits the order on the next game tick and
// completes with Result<bool, CastError>. Same verbs as the direct Cast*
// calls (no transport change); the pre-check maps to CastError so the combo
// coroutine branches linearly instead of nesting callbacks.
struct CastSender : fn::exec::detail::SenderTag {
    using value_type = fn::Result<bool, CastError>;
    using error_type = fn::exec::ExecError;
    static constexpr bool kNeedsMainTick = true;

    CAbility ability{};
    Vector pos{};
    CNPC target{};
    bool has_target = false;
    bool has_pos = false;

    // Explicit ctor (not aggregate init): the SenderTag base disqualifies
    // the struct as an aggregate on MSVC, like WaitUntil below.
    CastSender(CAbility ability, Vector pos, CNPC target, bool has_target,
               bool has_pos) noexcept
        : ability(ability), pos(pos), target(target), has_target(has_target),
          has_pos(has_pos) {}

    template <typename Rcvr>
    struct Op {
        CAbility ability{};
        Vector pos{};
        CNPC target{};
        bool has_target = false;
        bool has_pos = false;
        Rcvr rcvr;

        void Start() noexcept {
            fn::exec::GameTick().Enqueue(&Dispatch, this);
        }

        static void Dispatch(void* ctx) noexcept {
            auto* self = static_cast<Op*>(ctx);
            if constexpr (requires(const Rcvr& r) { r.Abandoned(); }) {
                if (self->rcvr.Abandoned()) {
                    self->rcvr.SetStopped();
                    return;
                }
            }
            using R = fn::Result<bool, CastError>;
            if (!self->ability) {
                self->rcvr.SetValue(R::MakeErr(CastError::NotReady));
                return;
            }
            if (self->has_target &&
                (!self->target || !self->target.IsAlive())) {
                self->rcvr.SetValue(R::MakeErr(CastError::InvalidTarget));
                return;
            }
            if (!self->ability.IsCastable()) {
                self->rcvr.SetValue(R::MakeErr(CastError::NotReady));
                return;
            }
            if (self->has_target) self->ability.CastTarget(self->target);
            else if (self->has_pos) self->ability.CastPosition(self->pos);
            else self->ability.CastNoTarget();
            self->rcvr.SetValue(R::MakeOk(true));
        }
    };

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
        return Op<Rcvr>{ability, pos,   target,
                       has_target,     has_pos, std::move(rcvr)};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Rcvr>
    Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
        return Op<Rcvr>{ability, pos,   target,
                       has_target,     has_pos, std::move(rcvr)};
    }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CastSender CAbility::CastVerified(Vector pos) const noexcept {
    return CastSender{*this, pos, {}, false, pos.length_2d_sqr() > 0.0f};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CastSender CAbility::CastVerified(const CNPC& target) const noexcept {
    return CastSender{*this, {}, target, true, false};
}

template <typename T = void>
class Task {
public:
    struct promise_type : detail_async::TaskPromiseBase {
        fn::Option<T> value{};

        using detail_async::TaskPromiseBase::await_transform;
        // SAM-186 (R-16): co_await дочернего Task внутри Task фиксирует
        // точку пользовательского вызова — дефолтный аргумент вычисляется
        // в месте co_await, в отличие от членского operator co_await
        // (MSVC C2808 запрещает там параметры, его локация остаётся в
        // заголовке; тот путь сохранён для чужих корутин).
        template <typename U>
        auto await_transform(Task<U>&& t,
            std::source_location loc = std::source_location::current()) noexcept {
            return typename Task<U>::ChildAwaiter{t.Release(), loc};
        }

        static Task get_return_object_on_allocation_failure() noexcept {
            return Task{};
        }
        Task get_return_object() noexcept {
            return Task(std::coroutine_handle<promise_type>::from_promise(*this));
        }
        void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
            value = fn::Option<T>(std::move(v));
        }
    };

    using HandleType = std::coroutine_handle<promise_type>;

private:
    HandleType coro_{};

public:
    constexpr Task() noexcept = default;
    explicit Task(HandleType h) noexcept : coro_(h) {}
    Task(Task&& o) noexcept : coro_(o.coro_) { o.coro_ = {}; }
    Task& operator=(Task&& o) noexcept {
        if (this != &o) {
            Cancel();
            coro_ = o.coro_;
            o.coro_ = {};
        }
        return *this;
    }
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
    ~Task() { Cancel(); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetStopToken(fn::StopToken t) noexcept {
        if (coro_) coro_.promise().stop = t;
    }

    // What: inject the owner's reason slot so a parked frame carries it.
    // Low-level: pointer store into the promise, no verbs.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    void SetStopReason(const std::atomic<uint8_t>* r) noexcept {
        if (coro_) coro_.promise().stop_reason_ = r;
    }

    // What: raw cancellation-reason code from the owner's cancel source
    // (dota::CancelReason as uint8_t; async stays domain-free). dflt when no
    // source was injected. Readable while the frame is parked.
    // Low-level: relaxed load from the promise slot, no verbs.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    uint8_t StopReasonCode(uint8_t dflt) const noexcept {
        const auto* r = coro_ ? coro_.promise().stop_reason_ : nullptr;
        return r != nullptr ? r->load(std::memory_order_relaxed) : dflt;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Step() noexcept {
        if (!coro_ || coro_.done()) return false;
        auto& pr = coro_.promise();
        auto publish = [&](const fn::AsyncFrame* f) noexcept {
            if (::dota::detail::g_Api &&
                ::dota::detail::g_Api->Inspector_PublishTaskStack)
                ::dota::detail::g_Api->Inspector_PublishTaskStack(
                    reinterpret_cast<uint64_t>(coro_.address()), f);
        };
        // SAM-217 U-03/R-16: the suspended task's async stack lives in the
        // inspector Tasks window / snapshot (game thread; frame is current
        // co_await site from the previous suspension).
        publish(pr.InnermostFrame());
        if (pr.stop.stop_requested()) {
            Cancel();
            return false;
        }
        // Async op in flight, or parked with no block (pre-stopped/OOM):
        // Tick resumes us, or the owner destroys us. Never resume here:
        // await_resume would read an empty inline_result.
        if (pr.pending || pr.await_parked) return true;
        // SAM-186: symmetric child in flight — it drives itself via sender
        // dispatches and resumes us on completion. Never resume here.
        if (pr.awaiting_child) return true;
        if (pr.child_step) {
            if (pr.child_step(pr.child_ctx)) return true;
            pr.child_step = nullptr;
            pr.child_ctx = nullptr;
        }
        coro_.resume();
        if (coro_.done()) {
            publish(nullptr);
            return false;
        }
        publish(pr.InnermostFrame());
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Cancel() noexcept {
        if (coro_) {
            if (::dota::detail::g_Api &&
                ::dota::detail::g_Api->Inspector_PublishTaskStack)
                ::dota::detail::g_Api->Inspector_PublishTaskStack(
                    reinterpret_cast<uint64_t>(coro_.address()), nullptr);
            coro_.promise().AbandonPending();
            coro_.destroy();
            coro_ = {};
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsRunning() const noexcept { return coro_ && !coro_.done(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsDone() const noexcept { return coro_ && coro_.done(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const fn::Option<T>& Result() const noexcept {
        if constexpr (std::is_trivially_destructible_v<T>) {
            static constexpr fn::Option<T> kEmpty{};
            return coro_ ? coro_.promise().value : kEmpty;
        } else {
            static const fn::Option<T> kEmpty{};
            return coro_ ? coro_.promise().value : kEmpty;
        }
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    HandleType Release() noexcept {
        auto h = coro_;
        coro_ = {};
        return h;
    }

    struct ChildAwaiter {
        HandleType child_coro{};
        detail_async::TaskPromiseBase* linked_parent_ = nullptr;
        bool linked_ = false;
        const char* site_file_ = nullptr;
        uint32_t site_line_ = 0;

        ChildAwaiter() noexcept = default;
        explicit ChildAwaiter(
            HandleType h,
            std::source_location loc = std::source_location::current()) noexcept
            : child_coro(h), site_file_(loc.file_name()),
              site_line_(loc.line()) {}
        ChildAwaiter(ChildAwaiter&& o) noexcept
            : child_coro(o.child_coro), linked_parent_(o.linked_parent_),
              linked_(o.linked_), site_file_(o.site_file_),
              site_line_(o.site_line_) {
            o.child_coro = {};
            o.linked_parent_ = nullptr;
            o.linked_ = false;
        }
        ChildAwaiter& operator=(ChildAwaiter&&) = delete;
        ChildAwaiter(const ChildAwaiter&) = delete;
        ChildAwaiter& operator=(const ChildAwaiter&) = delete;
        // What: файл пользовательского co_await (заголовок при прямом пути).
        // Low-level: чтение поля, ни во что не lowers.
        // Cost: O(1).
        // Thread: any.
        // Unit: —
        // Thread level: Any
        // Phase: —
        // Price: O(1).
        // Source: —
        // Since: —
        const char* SiteFile() const noexcept { return site_file_; }
        // What: строка пользовательского co_await.
        // Low-level: чтение поля, ни во что не lowers.
        // Cost: O(1).
        // Thread: any.
        // Unit: —
        // Thread level: Any
        // Phase: —
        // Price: O(1).
        // Source: —
        // Since: —
        uint32_t SiteLine() const noexcept { return site_line_; }
        ~ChildAwaiter() {
            // Linked frames are owned by the parent promise (active_child):
            // Cancel destroys them there, so skip here to avoid double free.
            if (child_coro && !linked_) child_coro.destroy();
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        bool await_ready() noexcept {
            return !child_coro || child_coro.done();
        }
        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        template <typename Promise>
        std::coroutine_handle<> await_suspend(
            std::coroutine_handle<Promise> h) noexcept {
            if constexpr (std::is_base_of_v<detail_async::TaskPromiseBase,
                                            Promise>) {
                // SAM-186 (F-16): symmetric transfer — resume the child
                // directly instead of polling it from Step(), so co_await
                // chains do not grow the native stack.
                detail_async::TaskPromiseBase& parent_pr = h.promise();
                detail_async::TaskPromiseBase& child_pr =
                    child_coro.promise();
                if (parent_pr.stop.stop_requested() ||
                    child_pr.stop.stop_requested()) {
                    child_coro.destroy();
                    child_coro = {};
                    return h;
                }
                if (!child_pr.stop.stop_possible() &&
                    parent_pr.stop.stop_possible()) {
                    child_pr.stop = parent_pr.stop;
                }
                if (child_pr.pending || child_pr.await_parked ||
                    child_pr.awaiting_child || child_pr.child_step) {
                    // In-flight child (parked op, nested symmetric await, or
                    // legacy Step poll on its own in-flight leaf):
                    // keep the legacy Step poll instead of resuming a frame
                    // parked in co_await (its dispatch will resume it). The
                    // frame still records the call site (R-16), like the
                    // symmetric path below. Completion is linked to this
                    // frame as well: when the owner never polls us (we are
                    // a symmetric child parked in awaiting_child), the child
                    // dispatch resumes us directly via final_suspend.
                    child_pr.parent = h;
                    child_pr.frame.parent = &parent_pr.frame;
                    child_pr.frame.file = site_file_;
                    child_pr.frame.line = site_line_;
                    child_pr.active_parent_pr = &parent_pr;
                    parent_pr.active_child_pr = &child_pr;
                    parent_pr.SetChild(
                        &detail_async::StepChildHandle<HandleType>,
                        &child_coro);
                    linked_parent_ = &parent_pr;
                    return std::noop_coroutine();
                }
                child_pr.parent = h;
                child_pr.frame.parent = &parent_pr.frame;
                child_pr.frame.file = site_file_;
                child_pr.frame.line = site_line_;
                child_pr.active_parent_pr = &parent_pr;
                parent_pr.active_child_pr = &child_pr;
                parent_pr.active_child = child_coro;
                parent_pr.awaiting_child = true;
                linked_parent_ = &parent_pr;
                linked_ = true;
                return child_coro;
            } else {
                // Foreign coroutine (promise outside the Task family):
                // never poll — a parked child (async op or nested await in
                // flight) would make StepChildHandle return true forever.
                // Link completion to this frame instead: run a ready child
                // symmetrically, park while its own dispatch owns it (that
                // dispatch resumes the chain on completion).
                detail_async::TaskPromiseBase& child_foreign_pr =
                    child_coro.promise();
                if (child_foreign_pr.stop.stop_requested()) {
                    child_coro.destroy();
                    child_coro = {};
                    return h;
                }
                child_foreign_pr.parent = h;
                child_foreign_pr.frame.file = site_file_;
                child_foreign_pr.frame.line = site_line_;
                // Цепочка AsyncDepth не должна рваться на foreign-границе:
                // когда ждущий кадр несёт свой узел стека — линкуем его.
                if constexpr (requires(Promise& p) { p.frame; }) {
                    child_foreign_pr.frame.parent = &h.promise().frame;
                }
                if (child_foreign_pr.pending ||
                    child_foreign_pr.await_parked ||
                    child_foreign_pr.awaiting_child ||
                    child_foreign_pr.child_step) {
                    return std::noop_coroutine();
                }
                return child_coro;
            }
        }
        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        T await_resume() noexcept(std::is_nothrow_move_constructible_v<T> || std::is_nothrow_default_constructible_v<T>) {
            T out{};
            if (child_coro) {
                if (child_coro.promise().value.HasValue()) {
                    out = std::move(child_coro.promise().value.Value());
                }
                child_coro.destroy();
                child_coro = {};
            }
            if (linked_parent_) {
                // Dispatch-driven completion (no Step poll ran): the legacy
                // poll link still points at this awaiter — drop it so a
                // later Step() never polls a destroyed frame.
                if (linked_parent_->child_ctx ==
                    static_cast<void*>(&child_coro)) {
                    linked_parent_->child_step = nullptr;
                    linked_parent_->child_ctx = nullptr;
                }
                linked_parent_->active_child = {};
                linked_parent_->active_child_pr = nullptr;
                linked_parent_->awaiting_child = false;
                linked_parent_ = nullptr;
            }
            linked_ = false;
            return out;
        }
    };

    // Member operator co_await takes no operands by language rule (MSVC
    // C2808/C2831 reject parameters and defaults here); its location
    // therefore reads as this header. Inside a Task coroutine the
    // promise await_transform overload above runs first and carries the
    // user call site instead; direct co_await from foreign coroutines
    // keeps this fallback.
    ChildAwaiter operator co_await() && noexcept {
        return ChildAwaiter{Release()};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Task Completed(T val) noexcept {
        co_return std::move(val);
    }
};

template <>
class Task<void> {
public:
    struct promise_type : detail_async::TaskPromiseBase {
        using detail_async::TaskPromiseBase::await_transform;
        // SAM-186 (R-16): та же фиксация точки вызова, что и у Task<T>.
        template <typename U>
        auto await_transform(Task<U>&& t,
            std::source_location loc = std::source_location::current()) noexcept {
            return typename Task<U>::ChildAwaiter{t.Release(), loc};
        }

        static Task get_return_object_on_allocation_failure() noexcept {
            return Task{};
        }
        Task get_return_object() noexcept {
            return Task(std::coroutine_handle<promise_type>::from_promise(*this));
        }
        void return_void() noexcept {}
    };

    using HandleType = std::coroutine_handle<promise_type>;

private:
    HandleType coro_{};

public:
    constexpr Task() noexcept = default;
    explicit Task(HandleType h) noexcept : coro_(h) {}
    Task(Task&& o) noexcept : coro_(o.coro_) { o.coro_ = {}; }
    Task& operator=(Task&& o) noexcept {
        if (this != &o) {
            Cancel();
            coro_ = o.coro_;
            o.coro_ = {};
        }
        return *this;
    }
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
    ~Task() { Cancel(); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetStopToken(fn::StopToken t) noexcept {
        if (coro_) coro_.promise().stop = t;
    }

    // What: inject the owner's reason slot so a parked frame carries it.
    // Low-level: pointer store into the promise, no verbs.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    void SetStopReason(const std::atomic<uint8_t>* r) noexcept {
        if (coro_) coro_.promise().stop_reason_ = r;
    }

    // What: raw cancellation-reason code from the owner's cancel source
    // (dota::CancelReason as uint8_t; async stays domain-free). dflt when no
    // source was injected. Readable while the frame is parked.
    // Low-level: relaxed load from the promise slot, no verbs.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    uint8_t StopReasonCode(uint8_t dflt) const noexcept {
        const auto* r = coro_ ? coro_.promise().stop_reason_ : nullptr;
        return r != nullptr ? r->load(std::memory_order_relaxed) : dflt;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Step() noexcept {
        if (!coro_ || coro_.done()) return false;
        auto& pr = coro_.promise();
        auto publish = [&](const fn::AsyncFrame* f) noexcept {
            if (::dota::detail::g_Api &&
                ::dota::detail::g_Api->Inspector_PublishTaskStack)
                ::dota::detail::g_Api->Inspector_PublishTaskStack(
                    reinterpret_cast<uint64_t>(coro_.address()), f);
        };
        // SAM-217 U-03/R-16: the suspended task's async stack lives in the
        // inspector Tasks window / snapshot (game thread; frame is current
        // co_await site from the previous suspension).
        publish(pr.InnermostFrame());
        if (pr.stop.stop_requested()) {
            Cancel();
            return false;
        }
        // Async op in flight, or parked with no block (pre-stopped/OOM):
        // Tick resumes us, or the owner destroys us. Never resume here:
        // await_resume would read an empty inline_result.
        if (pr.pending || pr.await_parked) return true;
        // SAM-186: symmetric child in flight — it drives itself via sender
        // dispatches and resumes us on completion. Never resume here.
        if (pr.awaiting_child) return true;
        if (pr.child_step) {
            if (pr.child_step(pr.child_ctx)) return true;
            pr.child_step = nullptr;
            pr.child_ctx = nullptr;
        }
        coro_.resume();
        if (coro_.done()) {
            publish(nullptr);
            return false;
        }
        publish(pr.InnermostFrame());
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Cancel() noexcept {
        if (coro_) {
            if (::dota::detail::g_Api &&
                ::dota::detail::g_Api->Inspector_PublishTaskStack)
                ::dota::detail::g_Api->Inspector_PublishTaskStack(
                    reinterpret_cast<uint64_t>(coro_.address()), nullptr);
            coro_.promise().AbandonPending();
            coro_.destroy();
            coro_ = {};
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsRunning() const noexcept { return coro_ && !coro_.done(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsDone() const noexcept { return coro_ && coro_.done(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    HandleType Release() noexcept {
        auto h = coro_;
        coro_ = {};
        return h;
    }

    struct ChildAwaiter {
        HandleType child_coro{};
        detail_async::TaskPromiseBase* linked_parent_ = nullptr;
        bool linked_ = false;
        const char* site_file_ = nullptr;
        uint32_t site_line_ = 0;

        ChildAwaiter() noexcept = default;
        explicit ChildAwaiter(
            HandleType h,
            std::source_location loc = std::source_location::current()) noexcept
            : child_coro(h), site_file_(loc.file_name()),
              site_line_(loc.line()) {}
        ChildAwaiter(ChildAwaiter&& o) noexcept
            : child_coro(o.child_coro), linked_parent_(o.linked_parent_),
              linked_(o.linked_), site_file_(o.site_file_),
              site_line_(o.site_line_) {
            o.child_coro = {};
            o.linked_parent_ = nullptr;
            o.linked_ = false;
        }
        ChildAwaiter& operator=(ChildAwaiter&&) = delete;
        ChildAwaiter(const ChildAwaiter&) = delete;
        ChildAwaiter& operator=(const ChildAwaiter&) = delete;
        // What: файл пользовательского co_await (заголовок при прямом пути).
        // Low-level: чтение поля, ни во что не lowers.
        // Cost: O(1).
        // Thread: any.
        // Unit: —
        // Thread level: Any
        // Phase: —
        // Price: O(1).
        // Source: —
        // Since: —
        const char* SiteFile() const noexcept { return site_file_; }
        // What: строка пользовательского co_await.
        // Low-level: чтение поля, ни во что не lowers.
        // Cost: O(1).
        // Thread: any.
        // Unit: —
        // Thread level: Any
        // Phase: —
        // Price: O(1).
        // Source: —
        // Since: —
        uint32_t SiteLine() const noexcept { return site_line_; }
        ~ChildAwaiter() {
            // Linked frames are owned by the parent promise (active_child):
            // Cancel destroys them there, so skip here to avoid double free.
            if (child_coro && !linked_) child_coro.destroy();
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        bool await_ready() noexcept {
            return !child_coro || child_coro.done();
        }
        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        template <typename Promise>
        std::coroutine_handle<> await_suspend(
            std::coroutine_handle<Promise> h) noexcept {
            if constexpr (std::is_base_of_v<detail_async::TaskPromiseBase,
                                            Promise>) {
                // SAM-186 (F-16): symmetric transfer — resume the child
                // directly instead of polling it from Step(), so co_await
                // chains do not grow the native stack.
                detail_async::TaskPromiseBase& parent_pr = h.promise();
                detail_async::TaskPromiseBase& child_pr =
                    child_coro.promise();
                if (parent_pr.stop.stop_requested() ||
                    child_pr.stop.stop_requested()) {
                    child_coro.destroy();
                    child_coro = {};
                    return h;
                }
                if (!child_pr.stop.stop_possible() &&
                    parent_pr.stop.stop_possible()) {
                    child_pr.stop = parent_pr.stop;
                }
                if (child_pr.pending || child_pr.await_parked ||
                    child_pr.awaiting_child || child_pr.child_step) {
                    // In-flight child (parked op, nested symmetric await, or
                    // legacy Step poll on its own in-flight leaf):
                    // keep the legacy Step poll instead of resuming a frame
                    // parked in co_await (its dispatch will resume it). The
                    // frame still records the call site (R-16), like the
                    // symmetric path below. Completion is linked to this
                    // frame as well: when the owner never polls us (we are
                    // a symmetric child parked in awaiting_child), the child
                    // dispatch resumes us directly via final_suspend.
                    child_pr.parent = h;
                    child_pr.frame.parent = &parent_pr.frame;
                    child_pr.frame.file = site_file_;
                    child_pr.frame.line = site_line_;
                    child_pr.active_parent_pr = &parent_pr;
                    parent_pr.active_child_pr = &child_pr;
                    parent_pr.SetChild(
                        &detail_async::StepChildHandle<HandleType>,
                        &child_coro);
                    linked_parent_ = &parent_pr;
                    return std::noop_coroutine();
                }
                child_pr.parent = h;
                child_pr.frame.parent = &parent_pr.frame;
                child_pr.frame.file = site_file_;
                child_pr.frame.line = site_line_;
                child_pr.active_parent_pr = &parent_pr;
                parent_pr.active_child_pr = &child_pr;
                parent_pr.active_child = child_coro;
                parent_pr.awaiting_child = true;
                linked_parent_ = &parent_pr;
                linked_ = true;
                return child_coro;
            } else {
                // Foreign coroutine: same no-poll rule as Task<T> above.
                detail_async::TaskPromiseBase& child_foreign_pr =
                    child_coro.promise();
                if (child_foreign_pr.stop.stop_requested()) {
                    child_coro.destroy();
                    child_coro = {};
                    return h;
                }
                child_foreign_pr.parent = h;
                child_foreign_pr.frame.file = site_file_;
                child_foreign_pr.frame.line = site_line_;
                if constexpr (requires(Promise& p) { p.frame; }) {
                    child_foreign_pr.frame.parent = &h.promise().frame;
                }
                if (child_foreign_pr.pending ||
                    child_foreign_pr.await_parked ||
                    child_foreign_pr.awaiting_child ||
                    child_foreign_pr.child_step) {
                    return std::noop_coroutine();
                }
                return child_coro;
            }
        }
        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        void await_resume() noexcept {
            if (child_coro) {
                child_coro.destroy();
                child_coro = {};
            }
            if (linked_parent_) {
                // Dispatch-driven completion (no Step poll ran): the legacy
                // poll link still points at this awaiter — drop it so a
                // later Step() never polls a destroyed frame.
                if (linked_parent_->child_ctx ==
                    static_cast<void*>(&child_coro)) {
                    linked_parent_->child_step = nullptr;
                    linked_parent_->child_ctx = nullptr;
                }
                linked_parent_->active_child = {};
                linked_parent_->active_child_pr = nullptr;
                linked_parent_->awaiting_child = false;
                linked_parent_ = nullptr;
            }
            linked_ = false;
        }
    };

    // Member operator co_await takes no operands by language rule (MSVC
    // C2808/C2831 reject parameters and defaults here); its location
    // therefore reads as this header. Inside a Task coroutine the
    // promise await_transform overload above runs first and carries the
    // user call site instead; direct co_await from foreign coroutines
    // keeps this fallback.
    ChildAwaiter operator co_await() && noexcept {
        return ChildAwaiter{Release()};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Task Completed() noexcept {
        co_return;
    }
};

// What: co_await-адаптер с точкой вызова (точный AsyncFrame, R-16).
// Low-level: ChildAwaiter с source_location вызывающего, ни во что не lowers.
// Cost: O(1).
// Thread: owning thread.
// Member operator co_await по правилу языка (MSVC C2808) не принимает
// операндов, поэтому вызванный напрямую его location указывает в этот
// заголовок. Внутри корутин Task срабатывает раньше promise::await_transform
// (перегрузка для Task<U>&&, R-16) и прямой синтаксис
// `co_await ChildTask()` уже несёт файл/строку вызова; Await — тот же путь
// для чужих (не-Task) корутин: `co_await dota::Await(std::move(child))`.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1).
// Source: —
// Since: —
template <typename T>
typename Task<T>::ChildAwaiter Await(
    Task<T> &&t,
    std::source_location loc = std::source_location::current()) noexcept {
    return typename Task<T>::ChildAwaiter{t.Release(), loc};
}

namespace async {

using ::dota::Task;
using ::dota::WaitTicks;
using ::dota::WaitSeconds;
using ::dota::WaitDuration;
using ::dota::WaitUntil;
using ::dota::CastSender;

namespace detail_cast {

enum class CastMode : uint8_t {
    NoTarget = 0,
    Position = 1,
    Target   = 2,
};

inline Task<bool> CastNoBackswingImpl(
    CHero hero,
    CAbility abil,
    CastMode mode,
    Vector pos,
    CNPC target) noexcept {
    if (!hero || !hero.CanAct() || !abil || !abil.IsCastable()) {
        co_return false;
    }
    if (mode == CastMode::Target && (!target || !target.IsAlive())) {
        co_return false;
    }

    const float cast_point = abil.CastPoint();
    const float ping = detail_async::CurrentPing();
    const float wait_sec = (cast_point > 0.0f ? cast_point : 0.0f) + (ping > 0.0f ? ping * 0.5f : 0.0f);

    if (mode == CastMode::Target) {
        abil.CastTarget(target, Enum::OrderPriority::ComboCast);
    } else if (mode == CastMode::Position) {
        abil.CastPosition(pos, Enum::OrderPriority::ComboCast);
    } else {
        abil.CastNoTarget(Enum::OrderPriority::ComboCast);
    }

    if (wait_sec > 0.0f) {
        co_await WaitSeconds{wait_sec};
    }

    if (hero && hero.CanAct()) {
        hero.HoldPosition(Enum::OrderPriority::ComboCast);
    }
    co_return true;
}

} // namespace detail_cast

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Task<bool> CastNoBackswing(CHero hero, CAbility abil, Vector pos) noexcept {
    return detail_cast::CastNoBackswingImpl(hero, abil, detail_cast::CastMode::Position, pos, {});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Task<bool> CastNoBackswing(CHero hero, CAbility abil, CNPC target) noexcept {
    return detail_cast::CastNoBackswingImpl(hero, abil, detail_cast::CastMode::Target, {}, target);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Task<bool> CastNoBackswing(CHero hero, CAbility abil) noexcept {
    return detail_cast::CastNoBackswingImpl(hero, abil, detail_cast::CastMode::NoTarget, {}, {});
}

// ---- SAM-186 (F-16): Task combinators over symmetric child await ----

// What: выполнить две задачи interleaved, вернуть true когда обе дали значение.
// Low-level: Step() обеих + WaitTicks{1} между опросами, ни во что не lowers.
// Cost: один тик на опрос; без аллокаций.
// Thread: game thread (Step и WaitTicks только там).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один тик на опрос; без аллокаций.
// Source: —
// Since: —
template <typename T, typename U>
Task<bool> WhenAll(Task<T> a, Task<U> b, T& out_a, U& out_b) noexcept {
    while (a.IsRunning() || b.IsRunning()) {
        if (a.IsRunning()) a.Step();
        if (b.IsRunning()) b.Step();
        if (a.IsRunning() || b.IsRunning()) co_await WaitTicks{1};
    }
    bool ok_a = a.Result().HasValue();
    bool ok_b = b.Result().HasValue();
    if (ok_a) out_a = std::move(a.Result().Value());
    if (ok_b) out_b = std::move(b.Result().Value());
    co_return ok_a && ok_b;
}

// What: первая завершившаяся задача побеждает (0/1, -1 если обе пустые).
// Low-level: Step() обеих + WaitTicks{1}, проигравшая отменяется.
// Cost: один тик на опрос; без аллокаций.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один тик на опрос; без аллокаций.
// Source: —
// Since: —
template <typename T>
Task<int> WhenAny(Task<T> a, Task<T> b, T& out) noexcept {
    int winner = -1;
    while (a.IsRunning() || b.IsRunning()) {
        if (!a.IsRunning() && a.Result().HasValue()) { winner = 0; break; }
        if (!b.IsRunning() && b.Result().HasValue()) { winner = 1; break; }
        if (a.IsRunning()) a.Step();
        if (b.IsRunning()) b.Step();
        if (!a.IsRunning() && !b.IsRunning()) break;
        if (a.IsRunning() || b.IsRunning()) co_await WaitTicks{1};
    }
    if (!a.IsRunning() && a.Result().HasValue()) winner = 0;
    else if (!b.IsRunning() && b.Result().HasValue()) winner = 1;
    if (winner == 0) {
        out = std::move(a.Result().Value());
        b.Cancel();
    } else if (winner == 1) {
        out = std::move(b.Result().Value());
        a.Cancel();
    } else {
        a.Cancel();
        b.Cancel();
    }
    co_return winner;
}

// What: значение первой завершившейся задачи (пусто если обе пустые).
// Low-level: WhenAny + move значения, ни во что не lowers.
// Cost: один тик на опрос; без аллокаций.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один тик на опрос; без аллокаций.
// Source: —
// Since: —
template <typename T>
Task<T> Race(Task<T> a, Task<T> b) noexcept {
    T out{};
    const int w = co_await WhenAny(std::move(a), std::move(b), out);
    (void)w;
    co_return std::move(out);
}

// What: значение задачи, если успела за лимит, иначе пусто (задача гасится).
// Low-level: Step() + счётчик тиков из Duration::ToTicks (30 Гц), WaitTicks{1}.
// Cost: один тик на опрос; без аллокаций.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один тик на опрос; без аллокаций.
// Source: —
// Since: —
template <typename T>
Task<fn::Option<T>> Timeout(Task<T> t, Duration limit) noexcept {
    int32_t budget = limit.ToTicks();
    if (budget < 0) budget = 0;
    while (t.IsRunning()) {
        if (budget-- <= 0) {
            t.Cancel();
            co_return fn::Option<T>{};
        }
        if (!t.Step()) break;
        if (t.IsRunning()) co_await WaitTicks{1};
    }
    if (t.Result().HasValue()) co_return fn::Option<T>{std::move(t.Result().Value())};
    co_return fn::Option<T>{};
}

// What: void-задача, true если успела за лимит (иначе гасится, false).
// Low-level: Step() + счётчик тиков, WaitTicks{1}.
// Cost: один тик на опрос; без аллокаций.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один тик на опрос; без аллокаций.
// Source: —
// Since: —
inline Task<bool> TimeoutVoid(Task<void> t, Duration limit) noexcept {
    int32_t budget = limit.ToTicks();
    if (budget < 0) budget = 0;
    while (t.IsRunning()) {
        if (budget-- <= 0) {
            t.Cancel();
            co_return false;
        }
        if (!t.Step()) break;
        if (t.IsRunning()) co_await WaitTicks{1};
    }
    co_return t.IsDone();
}

// What: повторять maker пока задача не даст значение или попытки не кончатся.
// Low-level: последовательные Task + WaitTicks между попытками (backoff).
// Cost: попытки x тело; без аллокаций сверх кадров.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — попытки x тело; без аллокаций сверх кадров.
// Source: —
// Since: —
template <typename T>
Task<T> Retry(Task<T> (*make)(), int32_t attempts, Duration backoff) noexcept {
    T last{};
    for (int32_t i = 0; i < attempts; ++i) {
        Task<T> t = make();
        while (t.IsRunning()) {
            if (!t.Step()) break;
            if (t.IsRunning()) co_await WaitTicks{1};
        }
        if (t.Result().HasValue()) co_return std::move(t.Result().Value());
        last = T{};
        // Backoff — только между попытками: после последней ждать нечего.
        if (i + 1 < attempts) {
            const int32_t wait = backoff.ToTicks();
            for (int32_t k = 0; k < wait; ++k) co_await WaitTicks{1};
        }
    }
    co_return std::move(last);
}

// What: повторять void-maker пока задача не завершится (IsDone) или попытки не кончатся.
// Low-level: последовательные Task + WaitTicks между попытками.
// Cost: попытки x тело; без аллокаций сверх кадров.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — попытки x тело; без аллокаций сверх кадров.
// Source: —
// Since: —
inline Task<void> RetryVoid(Task<void> (*make)(), int32_t attempts,
                            Duration backoff) noexcept {
    for (int32_t i = 0; i < attempts; ++i) {
        Task<void> t = make();
        while (t.IsRunning()) {
            if (!t.Step()) break;
            if (t.IsRunning()) co_await WaitTicks{1};
        }
        if (t.IsDone()) co_return;
        if (i + 1 < attempts) {
            const int32_t wait = backoff.ToTicks();
            for (int32_t k = 0; k < wait; ++k) co_await WaitTicks{1};
        }
    }
    co_return;
}

} // namespace async

namespace Scheduler {

namespace detail_sched {
    struct Entry {
        Handle     unit{};
        int32_t    priority = 0;
        Task<void> task{};
    };
    inline std::array<Entry, 64> g_Entries{};
} // namespace detail_sched

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void RunForUnit(const CNPC& unit, Task<void> task, int32_t priority = 100, bool preempt_current = true) noexcept {
    for (auto& e : detail_sched::g_Entries) {
        if (e.unit == unit.Id() && e.task.IsRunning()) {
            if (!preempt_current && e.priority > priority) return;
            e.task = std::move(task);
            e.priority = priority;
            if (!e.task.Step()) {
                e.task.Cancel();
                e.unit = {};
            }
            return;
        }
    }
    for (auto& e : detail_sched::g_Entries) {
        if (!e.task.IsRunning()) {
            e.unit = unit.Id();
            e.priority = priority;
            e.task = std::move(task);
            if (!e.task.Step()) {
                e.task.Cancel();
                e.unit = {};
            }
            return;
        }
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CancelUnitTasks(const CNPC& unit) noexcept {
    for (auto& e : detail_sched::g_Entries) {
        if (e.unit == unit.Id() && e.task.IsRunning()) {
            e.task.Cancel();
            e.unit = {};
        }
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasActiveTask(const CNPC& unit) noexcept {
    for (const auto& e : detail_sched::g_Entries) {
        if (e.unit == unit.Id() && e.task.IsRunning()) return true;
    }
    return false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void TickAll() noexcept {
    for (auto& e : detail_sched::g_Entries) {
        if (e.task.IsRunning()) {
            if (!e.task.Step()) {
                e.task.Cancel();
                e.unit = {};
            }
        }
    }
}

} // namespace Scheduler

} // namespace dota

namespace fn {
    template <typename T = void>
    using Task = ::dota::Task<T>;
    static_assert(std::is_same_v<Task<>, ::dota::Task<void>>);
    static_assert(std::is_same_v<Task<int>, ::dota::Task<int>>);
} // namespace fn
