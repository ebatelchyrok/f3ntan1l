#pragma once

#include "dota/entities.hpp"
#include "fn/core_stl.hpp"

#include <array>
#include <coroutine>
#include <cstdint>
#include <new>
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
            ::operator delete(raw, std::align_val_t{al}, std::nothrow);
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

enum class WaitKind : uint8_t {
    Ready     = 0,
    Ticks     = 1,
    GameTime  = 2,
    Predicate = 3,
    Child     = 4,
};

struct TaskPromiseBase : PromiseMemBase {
    alignas(16) std::array<uint8_t, 48> pred_buf{};
    void*    pred_heap = nullptr;
    bool (*pred_eval)(void*) = nullptr;
    void (*pred_destroy)(void*) noexcept = nullptr;
    uint32_t wait_ticks_remaining = 0;
    float    wake_at_game_time = 0.0f;
    WaitKind wait_kind = WaitKind::Ready;
    bool     wait_succeeded = true;
    uint8_t  reserved_pad_[14]{};

    ~TaskPromiseBase() noexcept {
        ClearWait();
    }

    void* PredPtr() noexcept {
        return pred_heap ? pred_heap : static_cast<void*>(pred_buf.data());
    }

    void ClearWait() noexcept {
        if (pred_destroy) {
            pred_destroy(PredPtr());
        }
        pred_heap = nullptr;
        pred_eval = nullptr;
        pred_destroy = nullptr;
        wait_ticks_remaining = 0;
        wake_at_game_time = 0.0f;
        wait_kind = WaitKind::Ready;
    }

    void SetWaitTicks(uint32_t ticks) noexcept {
        ClearWait();
        wait_succeeded = true;
        if (ticks == 0) {
            wait_kind = WaitKind::Ready;
            return;
        }
        wait_ticks_remaining = ticks;
        wait_kind = WaitKind::Ticks;
    }

    void SetWaitGameTime(float seconds) noexcept {
        ClearWait();
        wait_succeeded = true;
        if (seconds <= 0.0f) {
            wait_kind = WaitKind::Ready;
            return;
        }
        wake_at_game_time = CurrentGameTime() + seconds;
        wait_kind = WaitKind::GameTime;
    }

    template <typename Pred>
    void SetWaitPredicate(Pred&& pred, float timeout_sec) noexcept {
        ClearWait();
        wait_succeeded = true;
        if (timeout_sec <= 0.0f) {
            wait_succeeded = false;
            wait_kind = WaitKind::Ready;
            return;
        }
        using D = std::decay_t<Pred>;
        if constexpr (sizeof(D) <= sizeof(pred_buf) && alignof(D) <= 16) {
            ::new (static_cast<void*>(pred_buf.data())) D(std::forward<Pred>(pred));
            pred_destroy = [](void* p) noexcept { static_cast<D*>(p)->~D(); };
        } else {
            void* raw = AllocCoroBytes(sizeof(D), alignof(D));
            if (!raw) {
                wait_succeeded = false;
                wait_kind = WaitKind::Ready;
                return;
            }
            ::new (raw) D(std::forward<Pred>(pred));
            pred_heap = raw;
            pred_destroy = [](void* p) noexcept {
                static_cast<D*>(p)->~D();
                FreeCoroBytes(p);
            };
        }
        pred_eval = [](void* p) -> bool { return (*static_cast<D*>(p))(); };
        wake_at_game_time = CurrentGameTime() + timeout_sec;
        wait_kind = WaitKind::Predicate;
    }

    void SetWaitChild(bool (*step_fn)(void*), void* child_ptr) noexcept {
        ClearWait();
        wait_succeeded = true;
        pred_eval = step_fn;
        pred_heap = child_ptr;
        wait_kind = WaitKind::Child;
    }

    bool ShouldResumeNow() noexcept {
        switch (wait_kind) {
            case WaitKind::Ready:
                return true;
            case WaitKind::Ticks:
                if (wait_ticks_remaining > 0) {
                    --wait_ticks_remaining;
                }
                if (wait_ticks_remaining == 0) {
                    wait_kind = WaitKind::Ready;
                    return true;
                }
                return false;
            case WaitKind::GameTime:
                if (CurrentGameTime() >= wake_at_game_time) {
                    wait_kind = WaitKind::Ready;
                    return true;
                }
                return false;
            case WaitKind::Predicate:
                if (pred_eval && pred_eval(PredPtr())) {
                    wait_succeeded = true;
                    ClearWait();
                    return true;
                }
                if (CurrentGameTime() >= wake_at_game_time) {
                    wait_succeeded = false;
                    ClearWait();
                    return true;
                }
                return false;
            case WaitKind::Child:
                if (pred_eval && pred_eval(pred_heap)) {
                    return false;
                }
                pred_eval = nullptr;
                pred_heap = nullptr;
                wait_kind = WaitKind::Ready;
                return true;
        }
        return true;
    }

    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void unhandled_exception() noexcept {}
};

template <typename HandleT>
inline bool StepChildHandle(void* p) noexcept {
    // NOTE (MSVC): keep the handle type explicit here. `auto h` deduced from
    // a dereferenced cast to a dependent type breaks cl.exe parsing (C2988
    // cascade); an explicit pointer spells the same operations MSVC accepts.
    HandleT* hp = static_cast<HandleT*>(p);
    if (hp == nullptr || !(*hp) || hp->done()) return false;
    if (!hp->promise().ShouldResumeNow()) return true;
    hp->resume();
    return !hp->done();
}

} // namespace detail_async

struct WaitTicks {
    uint32_t ticks = 1;
    bool await_ready() const noexcept { return ticks == 0; }
    template <typename Promise>
    void await_suspend(std::coroutine_handle<Promise> h) const noexcept {
        if constexpr (requires { h.promise().SetWaitTicks(ticks); }) {
            h.promise().SetWaitTicks(ticks);
        }
    }
    void await_resume() const noexcept {}
};

struct WaitSeconds {
    float seconds = 0.0f;
    bool await_ready() const noexcept { return seconds <= 0.0f; }
    template <typename Promise>
    void await_suspend(std::coroutine_handle<Promise> h) const noexcept {
        if constexpr (requires { h.promise().SetWaitGameTime(seconds); }) {
            h.promise().SetWaitGameTime(seconds);
        }
    }
    void await_resume() const noexcept {}
};

struct WaitDuration {
    Duration duration{};
    bool await_ready() const noexcept { return duration.seconds <= 0.0f; }
    template <typename Promise>
    void await_suspend(std::coroutine_handle<Promise> h) const noexcept {
        if constexpr (requires { h.promise().SetWaitGameTime(duration.seconds); }) {
            h.promise().SetWaitGameTime(duration.seconds);
        }
    }
    void await_resume() const noexcept {}
};

template <typename Pred>
struct WaitUntil {
    Pred        predicate;
    float       timeout = 5.0f;
    mutable bool succeeded_ = false;
    const bool* result_ptr_ = nullptr;

    WaitUntil(Pred pred, float timeout_sec = 5.0f) noexcept(std::is_nothrow_move_constructible_v<Pred>)
        : predicate(std::move(pred)), timeout(timeout_sec) {}

    WaitUntil(Pred pred, Duration timeout_dur) noexcept(std::is_nothrow_move_constructible_v<Pred>)
        : predicate(std::move(pred)), timeout(timeout_dur.seconds) {}

    bool await_ready() const noexcept {
        if (predicate()) {
            succeeded_ = true;
            return true;
        }
        if (timeout <= 0.0f) {
            succeeded_ = false;
            return true;
        }
        return false;
    }

    template <typename Promise>
    void await_suspend(std::coroutine_handle<Promise> h) noexcept {
        if constexpr (requires { h.promise().SetWaitPredicate(std::move(predicate), timeout); }) {
            h.promise().SetWaitPredicate(std::move(predicate), timeout);
            result_ptr_ = &h.promise().wait_succeeded;
        } else {
            succeeded_ = predicate();
        }
    }

    bool await_resume() const noexcept {
        return result_ptr_ ? *result_ptr_ : succeeded_;
    }
};

template <typename Pred>
WaitUntil(Pred, float = 5.0f) -> WaitUntil<std::decay_t<Pred>>;

template <typename Pred>
WaitUntil(Pred, Duration) -> WaitUntil<std::decay_t<Pred>>;

struct AwaitCast {
    CAbility ability{};
    Vector   target_pos{};
    CNPC     target_unit{};

    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<>) const noexcept {
        if (!ability) return;
        if (target_unit) ability.CastTarget(target_unit);
        else if (target_pos.length_2d_sqr() > 0.0f) ability.CastPosition(target_pos);
        else ability.CastNoTarget();
    }
    bool await_resume() const noexcept { return static_cast<bool>(ability); }
};

struct VerifiedCastAwaitable {
    CAbility ability{};
    Vector   pos{};
    CNPC     target{};
    bool     has_target = false;
    bool     has_pos    = false;

    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<>) const noexcept {
        if (!ability || !ability.IsCastable()) return;
        if (has_target && target) ability.CastTarget(target);
        else if (has_pos) ability.CastPosition(pos);
        else ability.CastNoTarget();
    }
    bool await_resume() const noexcept { return static_cast<bool>(ability); }
};

inline VerifiedCastAwaitable CAbility::CastVerified(Vector pos) const noexcept {
    return VerifiedCastAwaitable{*this, pos, {}, false, pos.length_2d_sqr() > 0.0f};
}

inline VerifiedCastAwaitable CAbility::CastVerified(const CNPC& target) const noexcept {
    return VerifiedCastAwaitable{*this, {}, target, true, false};
}

template <typename T = void>
class Task {
public:
    struct promise_type : detail_async::TaskPromiseBase {
        fn::Option<T> value{};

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

    bool Step() noexcept {
        if (!coro_ || coro_.done()) return false;
        if (!coro_.promise().ShouldResumeNow()) return true;
        coro_.resume();
        return !coro_.done();
    }

    void Cancel() noexcept {
        if (coro_) {
            coro_.destroy();
            coro_ = {};
        }
    }

    bool IsRunning() const noexcept { return coro_ && !coro_.done(); }
    bool IsDone() const noexcept { return coro_ && coro_.done(); }
    const fn::Option<T>& Result() const noexcept {
        if constexpr (std::is_trivially_destructible_v<T>) {
            static constexpr fn::Option<T> kEmpty{};
            return coro_ ? coro_.promise().value : kEmpty;
        } else {
            static const fn::Option<T> kEmpty{};
            return coro_ ? coro_.promise().value : kEmpty;
        }
    }
    HandleType Release() noexcept {
        auto h = coro_;
        coro_ = {};
        return h;
    }

    struct ChildAwaiter {
        HandleType child_coro{};

        ChildAwaiter() noexcept = default;
        explicit ChildAwaiter(HandleType h) noexcept : child_coro(h) {}
        ChildAwaiter(ChildAwaiter&& o) noexcept : child_coro(o.child_coro) { o.child_coro = {}; }
        ChildAwaiter& operator=(ChildAwaiter&&) = delete;
        ChildAwaiter(const ChildAwaiter&) = delete;
        ChildAwaiter& operator=(const ChildAwaiter&) = delete;
        ~ChildAwaiter() {
            if (child_coro) child_coro.destroy();
        }

        bool await_ready() noexcept {
            return !detail_async::StepChildHandle<HandleType>(&child_coro);
        }
        template <typename Promise>
        void await_suspend(std::coroutine_handle<Promise> h) noexcept {
            if constexpr (requires { h.promise().SetWaitChild(&detail_async::StepChildHandle<HandleType>, &child_coro); }) {
                h.promise().SetWaitChild(&detail_async::StepChildHandle<HandleType>, &child_coro);
            } else {
                while (detail_async::StepChildHandle<HandleType>(&child_coro)) {}
            }
        }
        T await_resume() noexcept(std::is_nothrow_move_constructible_v<T> || std::is_nothrow_default_constructible_v<T>) {
            if (child_coro && child_coro.promise().value.HasValue()) {
                return std::move(child_coro.promise().value.Value());
            }
            return T{};
        }
    };

    ChildAwaiter operator co_await() && noexcept {
        return ChildAwaiter{Release()};
    }

    static Task Completed(T val) noexcept {
        co_return std::move(val);
    }
};

template <>
class Task<void> {
public:
    struct promise_type : detail_async::TaskPromiseBase {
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

    bool Step() noexcept {
        if (!coro_ || coro_.done()) return false;
        if (!coro_.promise().ShouldResumeNow()) return true;
        coro_.resume();
        return !coro_.done();
    }

    void Cancel() noexcept {
        if (coro_) {
            coro_.destroy();
            coro_ = {};
        }
    }

    bool IsRunning() const noexcept { return coro_ && !coro_.done(); }
    bool IsDone() const noexcept { return coro_ && coro_.done(); }
    HandleType Release() noexcept {
        auto h = coro_;
        coro_ = {};
        return h;
    }

    struct ChildAwaiter {
        HandleType child_coro{};

        ChildAwaiter() noexcept = default;
        explicit ChildAwaiter(HandleType h) noexcept : child_coro(h) {}
        ChildAwaiter(ChildAwaiter&& o) noexcept : child_coro(o.child_coro) { o.child_coro = {}; }
        ChildAwaiter& operator=(ChildAwaiter&&) = delete;
        ChildAwaiter(const ChildAwaiter&) = delete;
        ChildAwaiter& operator=(const ChildAwaiter&) = delete;
        ~ChildAwaiter() {
            if (child_coro) child_coro.destroy();
        }

        bool await_ready() noexcept {
            return !detail_async::StepChildHandle<HandleType>(&child_coro);
        }
        template <typename Promise>
        void await_suspend(std::coroutine_handle<Promise> h) noexcept {
            if constexpr (requires { h.promise().SetWaitChild(&detail_async::StepChildHandle<HandleType>, &child_coro); }) {
                h.promise().SetWaitChild(&detail_async::StepChildHandle<HandleType>, &child_coro);
            } else {
                while (detail_async::StepChildHandle<HandleType>(&child_coro)) {}
            }
        }
        void await_resume() noexcept {}
    };

    ChildAwaiter operator co_await() && noexcept {
        return ChildAwaiter{Release()};
    }

    static Task Completed() noexcept {
        co_return;
    }
};

namespace async {

using ::dota::Task;
using ::dota::WaitTicks;
using ::dota::WaitSeconds;
using ::dota::WaitDuration;
using ::dota::WaitUntil;
using ::dota::AwaitCast;
using ::dota::VerifiedCastAwaitable;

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

inline Task<bool> CastNoBackswing(CHero hero, CAbility abil, Vector pos) noexcept {
    return detail_cast::CastNoBackswingImpl(hero, abil, detail_cast::CastMode::Position, pos, {});
}

inline Task<bool> CastNoBackswing(CHero hero, CAbility abil, CNPC target) noexcept {
    return detail_cast::CastNoBackswingImpl(hero, abil, detail_cast::CastMode::Target, {}, target);
}

inline Task<bool> CastNoBackswing(CHero hero, CAbility abil) noexcept {
    return detail_cast::CastNoBackswingImpl(hero, abil, detail_cast::CastMode::NoTarget, {}, {});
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

inline void CancelUnitTasks(const CNPC& unit) noexcept {
    for (auto& e : detail_sched::g_Entries) {
        if (e.unit == unit.Id() && e.task.IsRunning()) {
            e.task.Cancel();
            e.unit = {};
        }
    }
}

inline bool HasActiveTask(const CNPC& unit) noexcept {
    for (const auto& e : detail_sched::g_Entries) {
        if (e.unit == unit.Id() && e.task.IsRunning()) return true;
    }
    return false;
}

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
    using Task = ::dota::Task<void>;
} // namespace fn
