#pragma once

// Schedulers for fn::exec (SAM-103 split of fn/exec.hpp; docs: docs/fn_runtime.md §7).
#include "dota/detail/abi_autogen.hpp"
#include "dota/units.hpp"

#include <cstdint>

namespace fn::exec {
enum class ExecError : uint32_t {
    None       = 0,
    Cancelled  = 1,
    Failed     = 2,
    InvalidArg = 3,
    Timeout    = 4,
    // SAM-58: reserved for the affinity/deadline/backpressure contracts.
    // Produced today by timeout() (DeadlineExceeded) and split/event-buffer
    // overflow (Overflow); WrongThread is enforced host-side once Jobs ABI v2
    // ([2/8]) ships the enqueue affinity check.
    WrongThread      = 5,
    DeadlineExceeded = 6,
    Overflow         = 7,
};

// Domain error vocab (task §1: sender<T, E> carries a domain E, not
// necessarily ExecError). Domain enums share the channel prefix
// (None/Cancelled/Failed) so the stopped channel and the ExecError control
// mapping (detail::ToWireError) have a well-defined target on every wire;
// codes past Failed are domain-specific and never collapse into each other
// on a native domain wire.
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

// Scheduler affinity (part of the scheduler type, SAM-58 §5 / design 6.2).
// Host-side enqueue checks (Jobs ABI v2, [2/8]) turn a violation into
// set_error(WrongThread); until then this is the machine-checked vocabulary.
enum class Affinity : uint8_t { Any = 0, MainTick = 1, Pool = 2 };

// Pool priority lanes (design M4). No Jobs_LaneSubmit verb yet ([2/8]), so
// today the lane rides in Env for the host to honor later.
enum class Lane : uint8_t { Critical = 0, Default = 1, Background = 2 };

struct WorkerPoolScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Pool;
    // Draw ban (task §5): pool threads never emit orders. The capability
    // vocabulary is detail::CanEmitOrders (statically verified next to the
    // concept below); runtime enforcement is dota::PhaseGate (SAM-60:
    // Dispatch/SubmitPhased/FlushPhased admit Orders only).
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
    // Draw ban (task §5): main-tick continuations may emit orders (hence
    // true). The capability vocabulary is detail::CanEmitOrders (statically
    // verified next to the concept below); runtime enforcement is
    // dota::PhaseGate (SAM-60: Dispatch/SubmitPhased/FlushPhased admit
    // Orders only).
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

// Priority lane of the pool (design M4). Same enqueue path as WorkerPool
// until Jobs_LaneSubmit lands ([2/8]); the lane rides in Env for the host.
// Low-level equivalent: Jobs_EnqueueAsync (Critical first once the host
// honors kLane).
template <Lane L>
struct LaneScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Pool;
    // Draw ban (task §5): pool lanes never emit orders. The capability
    // vocabulary is detail::CanEmitOrders (statically verified next to the
    // concept below); runtime enforcement is dota::PhaseGate (SAM-60:
    // Dispatch/SubmitPhased/FlushPhased admit Orders only).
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

// Read-only world projection for worker reads (design M2-lite). Affinity Any
// (never touches live mutable state), orders forbidden by type. The frozen
// SnapshotView itself arrives in [4/8]+[2/8]; today this is the typed
// enqueue point readers park on. Low-level equivalent: Jobs_EnqueueAsync.
struct SnapshotScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Any;
    // Draw ban (task §5): snapshot readers never emit orders. The capability
    // vocabulary is detail::CanEmitOrders (statically verified next to the
    // concept below); runtime enforcement is dota::PhaseGate (SAM-60:
    // Dispatch/SubmitPhased/FlushPhased admit Orders only).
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

// Tick-phase schedulers live in dota::PhaseScheduler<P> (dota/phase.hpp) to
// keep the phase beacon next to the order gate; they model IsScheduler
// structurally (Enqueue + kIsMainTick). Phase<P> order emission comes from
// there; PhaseScheduler carries kCanEmitOrders (= (P == Orders)) next to the
// PhaseGate that enforces the Draw ban at runtime (SAM-60). The
// requires-constrained phased emission verbs are SAM-60 scope (explicit §5
// transfer — see detail::CanEmitOrders below).


} // namespace fn::exec
