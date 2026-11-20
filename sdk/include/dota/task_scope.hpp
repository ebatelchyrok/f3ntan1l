#pragma once

#include "dota/async.hpp"
#include "dota/spaces.hpp"

#include <array>
#include <cstdint>
#include <new>
#include <string_view>
#include <type_traits>
#include <utility>

namespace dota::async {

enum class ResourceChannel : uint8_t {
    None          = 0,
    Movement      = 1u << 0,
    Rotation      = 1u << 1,
    CastAnimation = 1u << 2,
    InstantAction = 1u << 3,
    All           = Movement | Rotation | CastAnimation | InstantAction,
};

constexpr ResourceChannel operator|(ResourceChannel a, ResourceChannel b) noexcept {
    return static_cast<ResourceChannel>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
}

constexpr ResourceChannel operator&(ResourceChannel a, ResourceChannel b) noexcept {
    return static_cast<ResourceChannel>(static_cast<uint8_t>(a) & static_cast<uint8_t>(b));
}

constexpr bool HasChannel(ResourceChannel mask, ResourceChannel ch) noexcept {
    return (static_cast<uint8_t>(mask) & static_cast<uint8_t>(ch)) != 0;
}

class TaskScope;

struct CancelToken {
    uint64_t    scope_id = 0;
    const bool* cancelled_flag = nullptr;

    bool IsCancelled() const noexcept {
        if (cancelled_flag && *cancelled_flag) return true;
        if (scope_id != 0 && detail::g_Api && detail::g_Api->Planner_IsScopePreempted) {
            return detail::g_Api->Planner_IsScopePreempted(scope_id);
        }
        return false;
    }

    explicit operator bool() const noexcept { return !IsCancelled(); }
};

class TaskScope {
    struct Entry {
        alignas(16) std::array<uint8_t, 48> guard_buf{};
        std::string_view name{};
        Task<void>       task{};
        void*            guard_heap = nullptr;
        bool (*guard_eval)(void*) = nullptr;
        void (*guard_destroy)(void*) noexcept = nullptr;
        int32_t          priority = 100;
        bool             active = false;
        bool             cancelled = false;
        bool             has_guard = false;
        uint8_t          reserved_pad_[9]{};

        void Reset() noexcept {
            if (guard_destroy) {
                void* p = guard_heap ? guard_heap : static_cast<void*>(guard_buf.data());
                guard_destroy(p);
            }
            guard_heap = nullptr;
            guard_eval = nullptr;
            guard_destroy = nullptr;
            has_guard = false;
            task.Cancel();
            active = false;
            cancelled = false;
            name = {};
        }

        bool EvalGuard() const noexcept {
            if (!has_guard || !guard_eval) return true;
            void* p = guard_heap ? guard_heap : const_cast<void*>(static_cast<const void*>(guard_buf.data()));
            return guard_eval(p);
        }
    };

    static inline uint64_t s_next_scope_id_ = 1;
    uint64_t               scope_id_ = 0;
    std::array<Entry, 16>  entries_{};
    bool                   scope_cancelled_ = false;

public:
    TaskScope() noexcept : scope_id_(s_next_scope_id_++) {}

    ~TaskScope() noexcept {
        CancelAll();
    }

    TaskScope(const TaskScope&) = delete;
    TaskScope& operator=(const TaskScope&) = delete;

    uint64_t Id() const noexcept { return scope_id_; }

    CancelToken Token() const noexcept {
        return CancelToken{scope_id_, &scope_cancelled_};
    }

    void Spawn(std::string_view task_name, Task<void>&& coro, Enum::OrderPriority priority) noexcept {
        Spawn(task_name, std::move(coro), static_cast<int32_t>(priority));
    }

    void Spawn(std::string_view task_name, Task<void>&& coro, int32_t priority = 100) noexcept {
        scope_cancelled_ = false;
        for (auto& e : entries_) {
            if (!e.active) {
                e.Reset();
                e.name      = task_name;
                e.task      = std::move(coro);
                e.priority  = priority;
                e.active    = true;
                e.cancelled = false;
                if (!e.task.Step()) {
                    e.Reset();
                }
                return;
            }
        }
    }

    template <typename Pred>
    void SpawnGuarded(Pred&& invariant, Task<void>&& coro, Enum::OrderPriority priority) noexcept {
        SpawnGuarded(std::forward<Pred>(invariant), std::move(coro), static_cast<int32_t>(priority));
    }

    template <typename Pred>
    void SpawnGuarded(Pred&& invariant, Task<void>&& coro, int32_t priority = 100) noexcept {
        scope_cancelled_ = false;
        using D = std::decay_t<Pred>;
        for (auto& e : entries_) {
            if (!e.active) {
                e.Reset();
                e.name      = "guarded";
                e.task      = std::move(coro);
                e.priority  = priority;
                e.active    = true;
                e.cancelled = false;
                e.has_guard = true;
                if constexpr (sizeof(D) <= sizeof(Entry::guard_buf) && alignof(D) <= 16) {
                    ::new (static_cast<void*>(e.guard_buf.data())) D(std::forward<Pred>(invariant));
                    e.guard_destroy = [](void* p) noexcept { static_cast<D*>(p)->~D(); };
                } else {
                    e.guard_heap = new D(std::forward<Pred>(invariant));
                    e.guard_destroy = [](void* p) noexcept { delete static_cast<D*>(p); };
                }
                e.guard_eval = [](void* p) -> bool { return (*static_cast<D*>(p))(); };

                if (!e.EvalGuard() || !e.task.Step()) {
                    e.Reset();
                }
                return;
            }
        }
    }

    void Tick() noexcept {
        bool preempted = (detail::g_Api && detail::g_Api->Planner_IsScopePreempted)
                             ? detail::g_Api->Planner_IsScopePreempted(scope_id_)
                             : false;
        if (scope_cancelled_ || preempted) {
            CancelAll();
            return;
        }
        for (auto& e : entries_) {
            if (!e.active) continue;
            if (!e.EvalGuard() || !e.task.Step()) {
                e.Reset();
            }
        }
    }

    void TickAll() noexcept { Tick(); }

    size_t ActiveCount() const noexcept {
        size_t n = 0;
        for (const auto& e : entries_) {
            if (e.active) ++n;
        }
        return n;
    }

    void CancelAll() noexcept {
        scope_cancelled_ = true;
        for (auto& e : entries_) {
            if (e.active) e.Reset();
        }
        if (detail::g_Api && detail::g_Api->Planner_ReleaseScope) {
            detail::g_Api->Planner_ReleaseScope(scope_id_);
        }
    }
};

class ActionPlanner {
public:
    static bool SubmitIntent(
        const CNPC& unit,
        ResourceChannel channels,
        int32_t priority,
        const TaskScope& scope,
        const OrderEvent& order) noexcept {
        if (!detail::g_Api || !detail::g_Api->Planner_SubmitIntent) return false;
        return detail::g_Api->Planner_SubmitIntent(
            unit.Id(), static_cast<uint8_t>(channels), priority, scope.Id(), order);
    }

    template <typename ActionT>
        requires requires(const ActionT& a) { { a.Id() } -> std::convertible_to<Handle>; }
    static bool CastInstant(
        const CNPC& unit,
        const ActionT& item_or_spell,
        int32_t priority,
        const TaskScope& scope) noexcept {
        OrderEvent ev{};
        ev.order        = OrderType::CastNoTarget;
        ev.issuer       = unit.Id();
        ev.ability      = item_or_spell.Id();
        ev.execute_fast = true;
        return SubmitIntent(unit, ResourceChannel::InstantAction, priority, scope, ev);
    }

    template <typename ActionT>
        requires requires(const ActionT& a) { { a.Id() } -> std::convertible_to<Handle>; }
    static bool CastInstant(
        const CNPC& unit,
        const ActionT& item_or_spell,
        Enum::OrderPriority priority,
        const TaskScope& scope) noexcept {
        return CastInstant(unit, item_or_spell, static_cast<int32_t>(priority), scope);
    }

    static bool MoveTo(
        const CNPC& unit,
        WorldPos pos,
        Enum::OrderPriority priority,
        const TaskScope& scope) noexcept {
        return MoveTo(unit, pos, static_cast<int32_t>(priority), scope);
    }

    static bool MoveTo(
        const CNPC& unit,
        WorldPos pos,
        int32_t priority,
        const TaskScope& scope) noexcept {
        OrderEvent ev{};
        ev.order      = OrderType::MoveToPosition;
        ev.issuer     = unit.Id();
        ev.target_pos = Vec3{pos.x, pos.y, pos.z};
        return SubmitIntent(
            unit, ResourceChannel::Movement | ResourceChannel::Rotation, priority, scope, ev);
    }
};

} // namespace dota::async
