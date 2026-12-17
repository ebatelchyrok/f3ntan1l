#pragma once

// Schedulers for fn::exec (SAM-103 split of fn/exec.hpp).
#include "dota/detail/abi_autogen.hpp"
#include "fn/error_traits.hpp"

#include <cstdint>
#include <type_traits>

namespace fn::exec {
enum class ExecError : uint32_t {
    None       = 0,
    Cancelled  = 1,
    Failed     = 2,
    InvalidArg = 3,
    Timeout    = 4,
    // SAM-58: reserved for the affinity/deadline/backpressure contracts.
    WrongThread      = 5,
    DeadlineExceeded = 6,
    Overflow         = 7,
};

// Domain error vocab: sender<T, E> carries a domain E, not necessarily ExecError.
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

// What: human-readable text for the error value (static string, never null).
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
constexpr const char* Describe(ExecError e) noexcept {
    switch (e) {
    case ExecError::None: return "no error";
    case ExecError::Cancelled: return "cancelled";
    case ExecError::Failed: return "failed";
    case ExecError::InvalidArg: return "invalid argument";
    case ExecError::Timeout: return "timed out";
    case ExecError::WrongThread: return "called on the wrong thread";
    case ExecError::DeadlineExceeded: return "deadline exceeded";
    case ExecError::Overflow: return "queue overflow";
    }
    return "unknown ExecError";
}
// What: human-readable text for the error value (static string, never null).
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
constexpr const char* Describe(CastError e) noexcept {
    switch (e) {
    case CastError::None: return "no error";
    case CastError::Cancelled: return "cancelled";
    case CastError::Failed: return "failed";
    case CastError::BadCast: return "value not representable in the target type";
    }
    return "unknown CastError";
}
// What: human-readable text for the error value (static string, never null).
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
constexpr const char* Describe(OrderError e) noexcept {
    switch (e) {
    case OrderError::None: return "no error";
    case OrderError::Cancelled: return "cancelled";
    case OrderError::Failed: return "failed";
    case OrderError::BadOrder: return "order rejected";
    }
    return "unknown OrderError";
}

} // namespace fn::exec

namespace fn {
template <> struct ErrorTraits<exec::ExecError> {
    static constexpr exec::ExecError EmptyOption() noexcept { return exec::ExecError::Failed; }
    static constexpr exec::ExecError OutOfMemory() noexcept { return exec::ExecError::Overflow; }
};
template <> struct ErrorTraits<exec::CastError> {
    static constexpr exec::CastError EmptyOption() noexcept { return exec::CastError::Failed; }
    static constexpr exec::CastError OutOfMemory() noexcept { return exec::CastError::Failed; }
};
template <> struct ErrorTraits<exec::OrderError> {
    static constexpr exec::OrderError EmptyOption() noexcept { return exec::OrderError::Failed; }
    static constexpr exec::OrderError OutOfMemory() noexcept { return exec::OrderError::Failed; }
};
} // namespace fn

namespace fn::exec {

// Scheduler affinity: part of the scheduler type.
enum class Affinity : uint8_t { Any = 0, MainTick = 1, Pool = 2 };

// Pool priority lanes (design M4); LaneScheduler<L> submits via Jobs_LaneSubmit,
// WorkerPoolScheduler inherits (Jobs_Spawn with Inherit); the lane also rides in Env.
enum class Lane : uint8_t { Critical = 0, Default = 1, Background = 2 };

// SAM-195: version gate for the Exec_* tail verbs. `version` rides at
// offset 0 — always in bounds, even on old hosts — so gate on it BEFORE
// touching the tail fields: reading Exec_* on an old table is an OOB heap
// read no null-check can save (same-major legacy load without a manifest).
// Each verb gates on its OWN introducing version, not kCurrentApiVersion:
// a newer header on a host that ships Game/Pool but predates Idle must keep
// routing Game/Pool through the verbs instead of dropping to legacy.
// Game/Pool arrived with Jobs 30.3 (table 0x001E'000B), Idle with Jobs 30.4
// (table 0x001E'000C).
// A Detail-suffixed struct (not a namespace): tools/api_docs.py treats a
// mid-file bare `}` namespace close as balanced and would swallow the next
// struct, while a `};`-closed struct keeps the doc parser in sync.
struct ExecHostDetail {
    static constexpr uint32_t kGamePoolSince = 0x001E'000Bu;
    static constexpr uint32_t kIdleSince = 0x001E'000Cu;
    static inline bool AtLeast(
        const ::dota::detail::CoreApiTable* api, uint32_t since) noexcept {
        return api != nullptr && api->version >= since;
    }
    static inline bool GameReady(
        const ::dota::detail::CoreApiTable* api) noexcept {
        return AtLeast(api, kGamePoolSince) && api->Exec_EnqueueGame != nullptr;
    }
    static inline bool PoolReady(
        const ::dota::detail::CoreApiTable* api) noexcept {
        return AtLeast(api, kGamePoolSince) && api->Exec_EnqueuePool != nullptr;
    }
    static inline bool IdleReady(
        const ::dota::detail::CoreApiTable* api) noexcept {
        return AtLeast(api, kIdleSince) && api->Exec_EnqueueIdle != nullptr;
    }
};

struct WorkerPoolScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Pool;
    // Draw ban (task §5): pool threads never emit orders.
    static constexpr bool kCanEmitOrders = false;  // pool threads never emit
    static constexpr Lane kLane = Lane::Default;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        EnqueueOwned(fn, ctx, ::dota::detail::g_PluginOwnerToken);
    }
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t owner) noexcept {
        if (!fn) return;
        const auto* api = ::dota::detail::g_Api;
        // SAM-195: хот-путь — один верб хоста (Exec_EnqueuePool: Spawn-Inherit
        // + EnqueueAsync-фолбэк внутри хоста). Legacy для старого хоста
        // сохраняет семантику SAM-163: сначала Jobs_Spawn с наследованием
        // полосы создателя (старый хост Spawn уже умеет — версионно
        // запрещён только хвост Exec_*), отказ admission — EnqueueAsync.
        if (ExecHostDetail::PoolReady(api)) {
            void (*raw_fn)(void*) = fn;
            api->Exec_EnqueuePool(raw_fn, ctx, owner);
            return;
        }
        if (api && api->Jobs_Spawn) {
            ::dota::JobsTaskDesc desc{};
            void (*raw_fn)(void*) = fn;
            desc.fn = raw_fn;
            desc.ctx = ctx;
            desc.owner_token = owner;
            desc.lane = ::dota::kInheritLane;
            if (api->Jobs_Spawn(&desc) != 0) return;
        }
        if (api && api->Jobs_EnqueueAsync) {
            void (*raw_fn)(void*) = fn;
            api->Jobs_EnqueueAsync(raw_fn, ctx, owner);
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
    // Draw ban (task §5): main-tick continuations may emit orders, hence true.
    static constexpr bool kCanEmitOrders = true;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        EnqueueOwned(fn, ctx, ::dota::detail::g_PluginOwnerToken);
    }
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t owner) noexcept {
        if (!fn) return;
        // SAM-195: диспетч живёт в хосте (гейт версии: чтение Exec_* на
        // старом хосте — OOB). Legacy для старого хоста — один
        // Jobs_EnqueueMainTick, как раньше.
        const auto* api = ::dota::detail::g_Api;
        if (ExecHostDetail::GameReady(api)) {
            void (*raw_fn)(void*) = fn;
            api->Exec_EnqueueGame(raw_fn, ctx, owner);
            return;
        }
        if (api && api->Jobs_EnqueueMainTick) {
            void (*raw_fn)(void*) = fn;
            api->Jobs_EnqueueMainTick(raw_fn, ctx, owner);
        } else {
            fn(ctx);
        }
    }

    constexpr bool operator==(const GameTickScheduler&) const noexcept = default;
};

constexpr GameTickScheduler GameTick() noexcept { return {}; }

// Priority lane of the pool (design M4): the lane rides the LaneSubmit path.
template <Lane L>
struct LaneScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Pool;
    // Draw ban (task §5): pool lanes never emit orders.
    static constexpr bool kCanEmitOrders = false;
    static constexpr Lane kLane = L;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        EnqueueOwned(fn, ctx, ::dota::detail::g_PluginOwnerToken);
    }
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t owner) noexcept {
        if (!fn) return;
        const auto* api = ::dota::detail::g_Api;
        // SAM-195 round 2: Background-полоса (IdleExec) на новом хосте едет
        // одним вербом Exec_EnqueueIdle (LaneSubmit + фолбэк внутри хоста);
        // остальные полосы и старый хост — явной цепочкой LaneSubmit ниже.
        // SAM-163 (R-02): L едет явной полосой LaneSubmit, а не дефолтом
        // EnqueueAsync. Отказ admission — фолбэк EnqueueAsync/инлайн
        // (постановка не теряет задачу).
        if constexpr (L == Lane::Background) {
            if (ExecHostDetail::IdleReady(api)) {
                void (*raw_fn)(void*) = fn;
                api->Exec_EnqueueIdle(raw_fn, ctx, owner);
                return;
            }
        }
        if (api && api->Jobs_LaneSubmit) {
            ::dota::JobsTaskDesc desc{};
            void (*raw_fn)(void*) = fn;
            desc.fn = raw_fn;
            desc.ctx = ctx;
            desc.owner_token = owner;
            desc.lane = static_cast<uint8_t>(L);
            if (api->Jobs_LaneSubmit(static_cast<uint8_t>(L), &desc) != 0)
                return;
        }
        if (api && api->Jobs_EnqueueAsync) {
            void (*raw_fn)(void*) = fn;
            api->Jobs_EnqueueAsync(raw_fn, ctx, owner);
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

// Read-only world projection for worker reads (design M2-lite); orders forbidden by type.
struct SnapshotScheduler {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Any;
    // Draw ban (task §5): snapshot readers never emit orders.
    static constexpr bool kCanEmitOrders = false;
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        EnqueueOwned(fn, ctx, ::dota::detail::g_PluginOwnerToken);
    }
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t owner) noexcept {
        if (!fn) return;
        // SAM-195: SnapshotScheduler оставлен на прямом Jobs_EnqueueAsync,
        // как dota::SnapshotScheduler (snapshot.hpp): снапшот-чтения не
        // несут owner-диспетч через Exec_* — два снапшот-пути не расходятся.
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

// Tick-phase schedulers live in dota::PhaseScheduler<P>.

// Executors (plan v3 R-21/B2-9): thin names over the schedulers above.
// Game/Pool/Idle are aliases, so existing code keeps compiling; Inline and
// Replay are new stateless/queue-backed executors for tests and branches.
// Heavy dispatch (pools, stealing, queues, timers) lives in the host behind
// Exec_EnqueueGame/Exec_EnqueuePool/Exec_EnqueueIdle verbs (SAM-195); the
// plugin image keeps only these thin types plus a legacy fallback for old
// hosts (Spawn-Inherit for Pool, LaneSubmit for Idle).

// Game thread, Decide phase: continuations may emit orders.
using GameExec = GameTickScheduler;
// Worker pool, default lane: g.On<fn::Worker>() is sugar over PoolExec.
using PoolExec = WorkerPoolScheduler;
// Background lane (E-cores): calibration, caches, disk writes.
using IdleExec = LaneScheduler<Lane::Background>;

// Runs the continuation right here, no hop (tests, Tick branches).
struct InlineExec {
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Any;
    // Draw ban (task §5): inline continuations never emit orders.
    static constexpr bool kCanEmitOrders = false;
    // What: run fn(ctx) on the calling thread, synchronously.
    // Low-level: direct call, no host verb.
    // Cost: one call, no allocations, no locks.
    // Thread: caller thread, any tick phase.
    static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        if (fn) fn(ctx);
    }
    // What: owner-token overload; the token is ignored, dispatch stays inline.
    // Low-level: direct call, no host verb.
    // Cost: one call, no allocations, no locks.
    // Thread: caller thread, any tick phase.
    static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx,
                             uint64_t) noexcept {
        if (fn) fn(ctx);
    }

    constexpr bool operator==(const InlineExec&) const noexcept = default;
};

// Deterministic FIFO over caller-owned storage (replay, tests): Enqueue
// appends, Drain runs in submission order on the draining thread. Copies
// share the backing store, so ContinuesOn(replay) still drains centrally.
struct ReplayExec {
    struct Item {
        void (*fn)(void*) noexcept = nullptr;
        void* ctx = nullptr;
    };
    Item* buf = nullptr;
    uint32_t cap = 0;
    uint32_t* size = nullptr;
    // SAM-195 round 2: reentrancy guard for Drain (stays in padding next to
    // cap on 64-bit: sizeof stays 24). A nested Drain is a contract
    // violation, not a second pass — see Drain.
    bool in_drain = false;
    static constexpr bool kIsMainTick = false;
    static constexpr Affinity kAffinity = Affinity::Any;
    // Draw ban (task §5): replayed continuations never emit orders.
    static constexpr bool kCanEmitOrders = false;
    // What: append fn(ctx) to the queue; inline fallback when storage is
    // missing or full, so a task is never dropped.
    // Low-level: plain stores, no host verb.
    // Cost: O(1), no allocations, no locks.
    // Thread: any; Drain runs on a single thread.
    void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
        if (fn == nullptr) return;
        if (buf == nullptr || size == nullptr || *size >= cap) {
            fn(ctx);
            return;
        }
        buf[*size] = Item{fn, ctx};
        ++(*size);
    }
    // NOTE: no EnqueueOwned here on purpose: the queue lives in the
    // instance, so EnqueueVia takes the instance-Enqueue path and the
    // continuations stay queued until Drain. The Executor concept
    // requires only instance Enqueue plus the three typed traits.
    // What: run queued continuations FIFO, including arrivals during the
    // drain itself; resets the queue and returns the count that ran.
    // NOT reentrant: a nested Drain (a drained continuation calling Drain
    // on the same queue) returns 0 immediately — the outer loop re-reads
    // *size every step, so arrivals from the nested context are still
    // drained by the outer pass and counted in its result.
    // Low-level: plain loads/stores, no host verb.
    // Cost: O(n) in queued tasks, no allocations, no locks.
    // Thread: draining thread (single).
    uint32_t Drain() noexcept {
        if (buf == nullptr || size == nullptr) return 0;
        if (in_drain) return 0;
        in_drain = true;
        uint32_t ran = 0;
        uint32_t head = 0;
        while (head < *size) {
            const Item it = buf[head];
            ++head;
            ++ran;
            if (it.fn != nullptr) it.fn(it.ctx);
        }
        *size = 0;
        in_drain = false;
        return ran;
    }

    constexpr bool operator==(const ReplayExec&) const noexcept = default;
};

} // namespace fn::exec

namespace fn {
// Executor (plan v3 R-21): where a coroutine continues. Every executor
// offers instance Enqueue plus three typed traits; an optional static
// EnqueueOwned is the owner-token fast path (EnqueueVia prefers it when
// present, otherwise calls instance Enqueue). Game/Pool/Idle dispatch
// through the host Exec_* verbs, Inline/Replay run without the host. This
// is the canonical constraint for ContinuesOn and
// Schedule (detail::IsScheduler is the same check under its historic name).
template <typename E>
concept Executor = requires(E& e, void (*fn)(void*) noexcept, void* ctx) {
    e.Enqueue(fn, ctx);
    requires std::is_same_v<decltype(E::kIsMainTick), const bool>;
    requires std::is_same_v<decltype(E::kCanEmitOrders), const bool>;
    requires std::is_same_v<decltype(E::kAffinity),
                            const ::fn::exec::Affinity>;
};
} // namespace fn

namespace fn::exec {
static_assert(fn::Executor<GameExec>, "GameExec must satisfy fn::Executor");
static_assert(fn::Executor<PoolExec>, "PoolExec must satisfy fn::Executor");
static_assert(fn::Executor<IdleExec>, "IdleExec must satisfy fn::Executor");
static_assert(fn::Executor<InlineExec>, "InlineExec must satisfy fn::Executor");
static_assert(fn::Executor<ReplayExec>, "ReplayExec must satisfy fn::Executor");


} // namespace fn::exec
