#pragma once

// Schedulers for fn::exec (SAM-103 split of fn/exec.hpp; docs: docs/fn_runtime.md §7).
#include "dota/detail/abi_autogen.hpp"

#include <cstdint>

namespace fn::exec {
enum class ExecError : uint32_t {
    None       = 0,
    Cancelled  = 1,
    Failed     = 2,
    InvalidArg = 3,
    Timeout    = 4,
    // SAM-58: reserved for the affinity/deadline/backpressure contracts (notes: docs/fn_runtime.md §7).
    WrongThread      = 5,
    DeadlineExceeded = 6,
    Overflow         = 7,
};

// Domain error vocab: sender<T, E> carries a domain E, not necessarily ExecError (notes: docs/fn_runtime.md §7).
enum class CastError : uint32_t {
    None      = 0,
    Cancelled = 1,  // stopped at a terminal/erasure boundary
    Failed    = 2,
    BadCast   = 3,  // value cannot be represented in the target type
};

enum class OrderError : uint32_t {
    None      = 0,
    Cancelled = 1,  // stopped at a terminal/erasure boundary
    Failed    = 2,
    BadOrder  = 3,  // order rejected (stale, wrong phase, illegal args)
};

// Scheduler affinity: part of the scheduler type (notes: docs/fn_runtime.md §7).
enum class Affinity : uint8_t { Any = 0, MainTick = 1, Pool = 2 };

// Pool priority lanes (design M4); no Jobs_LaneSubmit yet, the lane rides in Env (notes: docs/fn_runtime.md §7).
enum class Lane : uint8_t { Critical = 0, Default = 1, Background = 2 };

struct WorkerPoolScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Pool;
    // Draw ban (task §5): pool threads never emit orders (notes: docs/fn_runtime.md §7).
    static constexpr bool kCanEmitOrders = false;  // pool threads never emit
    static constexpr Lane kLane = Lane::Default;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        EnqueueOwned(fn, ctx, ::dota::detail::g_PluginOwnerToken);
    }
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t owner) noexcept {
        if (!fn) return;
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_EnqueueAsync) {
            void (*raw_fn)(void*) = fn;
            ::dota::detail::g_Api->Jobs_EnqueueAsync(raw_fn, ctx, owner);
        } else {
            fn(ctx);
        }
    }

    constexpr bool operator==(const WorkerPoolScheduler&) const noexcept = default;
};

constexpr WorkerPoolScheduler WorkerPool() noexcept { return {}; }

struct GameTickScheduler {
    static constexpr bool kIsMainTick = true;
    static constexpr Affinity kAffinity = Affinity::MainTick;
    // Draw ban (task §5): main-tick continuations may emit orders, hence true (notes: docs/fn_runtime.md §7).
    static constexpr bool kCanEmitOrders = true;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        EnqueueOwned(fn, ctx, ::dota::detail::g_PluginOwnerToken);
    }
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t owner) noexcept {
        if (!fn) return;
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_EnqueueMainTick) {
            void (*raw_fn)(void*) = fn;
            ::dota::detail::g_Api->Jobs_EnqueueMainTick(raw_fn, ctx, owner);
        } else {
            fn(ctx);
        }
    }

    constexpr bool operator==(const GameTickScheduler&) const noexcept = default;
};

constexpr GameTickScheduler GameTick() noexcept { return {}; }

// Priority lane of the pool (design M4); same enqueue path until Jobs_LaneSubmit lands (notes: docs/fn_runtime.md §7).
template <Lane L>
struct LaneScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Pool;
    // Draw ban (task §5): pool lanes never emit orders (notes: docs/fn_runtime.md §7).
    static constexpr bool kCanEmitOrders = false;
    static constexpr Lane kLane = L;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        EnqueueOwned(fn, ctx, ::dota::detail::g_PluginOwnerToken);
    }
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t owner) noexcept {
        if (!fn) return;
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_EnqueueAsync) {
            void (*raw_fn)(void*) = fn;
            ::dota::detail::g_Api->Jobs_EnqueueAsync(raw_fn, ctx, owner);
        } else {
            fn(ctx);
        }
    }

    constexpr bool operator==(const LaneScheduler&) const noexcept = default;
};

template <Lane L>
constexpr LaneScheduler<L> LanePool() noexcept {
    return {};
}

// Read-only world projection for worker reads (design M2-lite); orders forbidden by type (notes: docs/fn_runtime.md §7).
struct SnapshotScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Any;
    // Draw ban (task §5): snapshot readers never emit orders (notes: docs/fn_runtime.md §7).
    static constexpr bool kCanEmitOrders = false;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        EnqueueOwned(fn, ctx, ::dota::detail::g_PluginOwnerToken);
    }
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t owner) noexcept {
        if (!fn) return;
        if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_EnqueueAsync) {
            void (*raw_fn)(void*) = fn;
            ::dota::detail::g_Api->Jobs_EnqueueAsync(raw_fn, ctx, owner);
        } else {
            fn(ctx);
        }
    }

    constexpr bool operator==(const SnapshotScheduler&) const noexcept = default;
};

constexpr SnapshotScheduler Snapshot() noexcept { return {}; }

// Tick-phase schedulers live in dota::PhaseScheduler<P> (notes: docs/fn_runtime.md §7).


} // namespace fn::exec
