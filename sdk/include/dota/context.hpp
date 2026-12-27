#pragma once

// Unified high-level dota::ctx API facade for rapid, ergonomic plugin development.
// Zero CRT dependencies, CRT-free COFF .obj compatible, powered by dota::db & dota::schema.

#include "dota/awareness.hpp"
#include "dota/combat.hpp"
#include "dota/data_host.hpp"
#include "dota/detail/api_verbs_gen.hpp"
#include "dota/live.hpp"
#include "dota/net.hpp"
#include "dota/player_economy.hpp"
#include "dota/prediction.hpp"
#include "dota/q.hpp"
#include "dota/query.hpp"
#include "dota/reliability.hpp"
#include "dota/scopes.hpp"
#include "dota/tactical_intelligence.hpp"
#include "dota/timers.hpp"
#include "dota/world_objects.hpp"

#include "fn/crt.hpp"
#include "fn/exec.hpp"
#include "fn/task.hpp"
#include "fn/vec.hpp"

#include <coroutine>
#include <cstdint>
#include <type_traits>
#include <utility>

// SAM-187 (plan_v3 K-07/R-07): execution-level tags for ctx.On/Post/Defer.
// One tag per level; only Game (game thread) and Worker (worker pool) have a
// scheduler behind them, the other four rebind with On<Tag>() only. Declared
// here (not in a new fn/*.hpp) on purpose: fn-budget-check pins the total
// fn/ source size, so the tags ride with their only consumer. Kept on one
// line on purpose: tools/api_docs.py never pops a mid-file braced namespace,
// so a block here would misqualify every symbol below as fn::*.
namespace fn { struct Game {}; struct Worker {}; struct Hook {}; struct Draw {}; struct Idle {}; struct Init {}; }

namespace dota::ctx {

namespace Db        = ::dota::db;
namespace Aim       = ::dota::aim;
namespace Defense   = ::dota::defense;
namespace Saves     = ::dota::saves;
namespace Timing    = ::dota::timing;
namespace Channel   = ::dota::ChannelGate;
namespace World     = ::dota::World;
namespace Shop      = ::dota::Shop;
namespace Team      = ::dota::TeamActions;
namespace Awareness = ::dota::awareness;
namespace Game      = ::dota::GameRules;

// SAM-183: фасад отдаёт только поколенческие ручки Live<T>; тиковый вид —
// через live.Now(g). Старые CHero/Option<CHero> возвраты удалены (Q-02).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Live<CHero> Me() noexcept {
    return Live<CHero>(::dota::Heroes::GetLocal());
}

// What: local hero narrowed to a generated hero type (heroes::Lion, ...);
// empty Live when there is no local hero or you are on another hero.
// Low-level: Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>().
// Cost: one verb per call; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb per call; no allocation, no locks.
// Source: —
// Since: —
template <typename HeroT> inline Live<HeroT> Me() noexcept {
    if (auto o = ::dota::Heroes::GetLocal().As<HeroT>())
        return Live<HeroT>(*o);
    return Live<HeroT>{};
}

// SAM-187 (plan_v3 K-07/R-07/A-02/Q-32): six execution levels as context
// types. A context is a move-only handle to "where this code runs"; it lives
// on the stack or in a coroutine frame, never in a field (copies are
// deleted). Verbs are level-checked by the compiler: only GameCtx exposes
// Orders(); any other level fails with [SAM114-E45] naming the verb and the
// transition out. Transitions: co_await ctx.On<fn::Worker>() rebinds the
// level inline and marks the source moved-from (dev: CheckLive reports
// [SAM187-B21] via PanicReport and drops the verb); ctx.Post<fn::Game>(fn)
// enqueues fn on the game tick, ctx.Defer<fn::Worker>(fn) on the pool (both
// return an fn::JoinHandle, APC/DPC-style). The static
// World::/Clocks::/FrameArena:: surface was cut down in wave 3 (SAM-216):
// the deleted names are gone, the remainder is marked in its own headers;
// new code takes a context instead.
namespace detail {

// 0 means moved-from/dead; every fresh context starts live.
inline constexpr uint32_t kMovedGen = 0;
inline constexpr uint32_t kLiveGen = 1;

// Non-aborting use-after-move report (PanicAbort would hang the test runner);
// observed in tests through a fake CrtApi::Panic.
inline void ReportDeadCtx(const char* msg, const char* file, int line) noexcept {
    ::fn::detail::PanicReport(msg, file, line);
}

// Target level tags (fn::Game / fn::Worker, declared above) select both the
// executor for Post/Defer/On(fn) and the context type for On().
// g.On<fn::Worker>() is sugar over a transition to fn::exec::PoolExec.
template <typename Tag> struct SchedFor;
template <> struct SchedFor<fn::Game> {
    using type = fn::exec::GameExec;
};
template <> struct SchedFor<fn::Worker> {
    using type = fn::exec::PoolExec;
};

// Only Game/Worker have a scheduler behind them; the other four levels are
// reached with On<Tag>() (level rebind, no hop) and reject On(fn)/Post/Defer.
template <typename Tag> inline constexpr bool kSchedulable =
    std::is_same_v<Tag, fn::Game> || std::is_same_v<Tag, fn::Worker>;

// On<Tag>() result context per tag; specialized after the six structs.
template <typename Tag> struct CtxFor;

// Inline level rebind for co_await ctx.On<Tag>(): completes synchronously
// (await_ready is always true: the level type changes, the thread does not;
// a real hop inside dota::Task would break its game-thread stepping contract,
// enforced by await_transform) and yields the new level context. The real
// thread hop is On(fn)/Post/Defer. The source was already marked moved-from
// by On().
template <typename To> struct LevelHop {
    To ctx;
    bool await_ready() const noexcept { return true; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    To await_resume() noexcept { return std::move(ctx); }
};

// Shared move-only root: generation guard plus the uniform transition set
// (On/Post/Defer). Per-level verbs live on the derived structs below.
template <typename D> struct CtxCore {
    friend D;

    constexpr CtxCore() noexcept = default;
    CtxCore(const CtxCore&) = delete;
    CtxCore& operator=(const CtxCore&) = delete;
    constexpr CtxCore(CtxCore&& o) noexcept : gen_(o.gen_) { o.gen_ = 0; }
    constexpr CtxCore& operator=(CtxCore&& o) noexcept {
        gen_ = o.gen_;
        o.gen_ = 0;
        return *this;
    }

    bool IsMovedFrom() const noexcept { return gen_ == kMovedGen; }

    // Dev layer (R-07): reports use-after-move with [SAM187-B21] text and
    // tells the caller to drop the verb.
    bool CheckLive() const noexcept {
        if (gen_ != kMovedGen) return true;
        ReportDeadCtx(D::kDeadMsg, __FILE__, __LINE__);
        return false;
    }

    void MarkMoved() noexcept { gen_ = kMovedGen; }

    template <typename Tag> auto On() & noexcept {
        using To = typename CtxFor<Tag>::type;
        const bool live = CheckLive();
        MarkMoved();
        To next;
        if (!live) next.MarkMoved();
        return LevelHop<To>{std::move(next)};
    }
    // Transitions need an owning context; the shared dota::g only observes.
    template <typename Tag> auto On() const& noexcept {
        static_assert(!sizeof(Tag),
            "[SAM187-B21] ctx.On<...>() needs an owning (mutable) execution "
            "context: take the context by value or use a local; the shared "
            "dota::g supports verbs (Me/Orders/Post/Defer) but never level "
            "transitions");
    }

    // Runs fn on the Tag level and resumes here with fn's result. Game
    // completes on the next game tick; Worker computes on the pool and hops
    // back to the game tick, so both stay awaitable in dota::Task. Dev: a
    // moved-from source reports [SAM187-B21]; the work is still scheduled
    // (the coroutine must stay awaitable), so drop the result.
    template <typename Tag, typename Fn> auto On(Fn&& fn) const noexcept {
        static_assert(kSchedulable<Tag>,
            "[SAM187-B21] dota::ctx On(fn) schedules on the game tick "
            "(fn::Game) or the worker pool (fn::Worker) only; other levels "
            "are reached with co_await ctx.On<Tag>(), which rebinds the "
            "level inline");
        (void)CheckLive();
        using Decayed = std::decay_t<Fn>;
        static_assert(std::is_nothrow_invocable_v<Decayed&>,
            "dota::ctx On(fn) needs a nothrow callable taking no arguments");
        static_assert(std::is_nothrow_move_constructible_v<Decayed> &&
                          std::is_nothrow_destructible_v<Decayed>,
                      "dota::ctx On(fn) needs a nothrow move-constructible and "
                      "nothrow destructible callable (quota-owned, no exceptions)");
        using Sched = typename SchedFor<Tag>::type;
        if constexpr (std::is_same_v<Tag, fn::Game>) {
            return fn::exec::Just() | fn::exec::ContinuesOn(Sched{}) |
                   fn::exec::Then(static_cast<Fn&&>(fn));
        } else {
            return fn::exec::Just() | fn::exec::ContinuesOn(Sched{}) |
                   fn::exec::Then(static_cast<Fn&&>(fn)) |
                   fn::exec::ContinuesOn(fn::exec::GameTick());
        }
    }

    // Deferred call on the Tag level, APC/DPC-style (R-07): Post targets the
    // game tick by default, Defer the worker pool by default. Returns a
    // JoinHandle: poll TryJoin (or Join off the game thread) instead of
    // awaiting inline.
    template <typename Tag = fn::Game, typename Fn> auto Post(Fn&& fn) const noexcept {
        return SubmitOn<Tag>(static_cast<Fn&&>(fn));
    }
    template <typename Tag = fn::Worker, typename Fn> auto Defer(Fn&& fn) const noexcept {
        return SubmitOn<Tag>(static_cast<Fn&&>(fn));
    }

private:
    template <typename Tag, typename Fn>
    fn::JoinHandle<std::invoke_result_t<std::decay_t<Fn>&>>
    SubmitOn(Fn&& fn) const noexcept {
        static_assert(kSchedulable<Tag>,
            "[SAM187-B21] dota::ctx Post/Defer schedule on the game tick "
            "(fn::Game) or the worker pool (fn::Worker) only; other levels "
            "are reached with co_await ctx.On<Tag>(), which rebinds the "
            "level inline");
        using Decayed = std::decay_t<Fn>;
        static_assert(std::is_nothrow_invocable_v<Decayed&>,
            "dota::ctx Post/Defer need a nothrow callable taking no arguments");
        static_assert(std::is_nothrow_move_constructible_v<Decayed> &&
                          std::is_nothrow_destructible_v<Decayed>,
                      "dota::ctx Post/Defer need a nothrow move-constructible and "
                      "nothrow destructible callable (quota-owned, no exceptions)");
        using Ret = std::invoke_result_t<Decayed&>;
        fn::JoinHandle<Ret> out;
        if (!CheckLive()) return out;
        auto sender = fn::exec::Just() |
                      fn::exec::ContinuesOn(typename SchedFor<Tag>::type{}) |
                      fn::exec::Then(static_cast<Fn&&>(fn));
        out.Start(std::move(sender));
        return out;
    }

private:
    // Owning generation: GameOrders borrows its address (never a snapshot),
    // so a view taken before On() dies with the old context. Private: a dead
    // context cannot be revived by assigning the generation from outside.
    uint32_t gen_ = kLiveGen;
};

} // namespace detail

// Forward declaration for GameCtx::Orders below. It also flushes
// tools/api_docs.py: that parser never pops a mid-file namespace on a bare
// }, so this ; line drops the depth level and pops detail, letting the six
// structs qualify as dota::ctx::*.
struct GameOrders;

// Events usable with GameCtx::Next expose their id as member kEvent
// (dota::ev wrappers do; raw payload Views carry it only at namespace scope,
// which MSVC qualified lookup cannot see). A concept, not a function, so
// tools/api_docs.py skips it like the other concepts in this file.
template <typename Ev>
concept HasMemberKEvent = requires { Ev::kEvent; };

// What: game entry point (plan_v3 D-16): g.Me<heroes::Lion>() narrows the
// local hero to its generated type; g.Me() returns it untyped (Live<CHero>,
// empty when there is no local hero or you are on another hero).
// Low-level: same verbs as World::Me; no extra cost, no dynamic init.
// Cost: no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
struct GameCtx : detail::CtxCore<GameCtx> {
    // SAM-189: execution tag for the verb level gate (dota::abi::kVerbAllows).
    using level_tag = fn::Game;
    static constexpr const char* kDeadMsg =
        "[SAM187-B21] dota::GameCtx used after move: co_await g.On<...>() "
        "marked the old context moved-from and its verbs are dropped; use "
        "the awaited new context instead";

    // What: local hero narrowed to a generated hero type (heroes::Lion, ...);
    // empty Live when there is no local hero or you are on another hero.
    // Low-level: Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>().
    // Cost: one verb per call; no allocation, no locks.
    // Thread: game thread, any tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, any tick phase that may read entities.
    // Price: Cheap — one verb per call; no allocation, no locks.
    // Source: —
    // Since: —
    template <typename HeroT> Live<HeroT> Me() const noexcept {
        if (!CheckLive()) return Live<HeroT>{};
        if (auto o = ::dota::Heroes::GetLocal().As<HeroT>())
            return Live<HeroT>(*o);
        return Live<HeroT>{};
    }
    // What: local hero as Live<CHero>; empty when there is no local hero.
    // Low-level: World::Me() (Heroes::GetLocal).
    // Cost: one verb per call; no allocation, no locks.
    // Thread: game thread, any tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, any tick phase that may read entities.
    // Price: Cheap — one verb per call; no allocation, no locks.
    // Source: —
    // Since: —
    Live<CHero> Me() const noexcept {
        if (!CheckLive()) return Live<CHero>{};
        return Live<CHero>(::dota::Heroes::GetLocal());
    }
    // What: игровое время кадра (стоит на паузе; не смешивать с wall-часами).
    // Low-level: GameRules_GetGameTime.
    // Cost: один верб; без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб; без аллокаций.
    // Source: —
    // Since: —
    GameTime Now() const noexcept {
        if (!CheckLive()) return GameTime{};
        return GameTime(::dota::GameRules::GetGameTime());
    }
    // What: номер текущего серверного тика.
    // Low-level: GameRules_GetTick.
    // Cost: один верб; без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — один верб; без аллокаций.
    // Source: —
    // Since: —
    uint32_t TickNo() const noexcept {
        if (!CheckLive()) return 0u;
        return ::dota::GameRules::GetTick();
    }
    // What: true — ночь (включая ночь Night Stalker).
    // Low-level: GameRules::IsNighttime (внутри — IsDaytime +
    // IsNightstalkerNight).
    // Cost: до двух вербов; без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — до двух вербов; без аллокаций.
    // Source: —
    // Since: —
    bool DayNight() const noexcept {
        if (!CheckLive()) return false;
        return ::dota::GameRules::IsNighttime();
    }
    // What: таймеры матча (руны, ночь, Рошан, аванпосты, лотосы, тормент).
    // Low-level: чистый фасад без вербов; вербы — внутри Next<Tag>().
    // Cost: нет; без аллокаций.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — нет; без аллокаций.
    // Source: —
    // Since: —
    ::dota::timers::Timers Timers() const noexcept {
        return ::dota::timers::Timers{};
    }
    // What: сеть и задержки как данные (O-22/§24.36): g.Net().OrderLatency(),
    // g.Net().Ping(), g.Net().TickRate() — Estimate с доверием; глаголы
    // ордеров вне Match/Test недоступны (см. coff::ModeAllowsOrders).
    // Low-level: stateless net::NetRef, вербы — внутри каждого замера.
    // Cost: ноль; без аллокаций.
    // Thread: любой поток, любая фаза тика (как сам net::NetRef).
    // Unit: —
    // Thread level: Any
    // Phase: любой поток, любая фаза тика (как сам net::NetRef).
    // Price: Cheap — ноль; без аллокаций.
    // Source: —
    // Since: —
    ::dota::net::NetRef Net() const noexcept {
        return ::dota::net::NetRef{};
    }
    // What: live heroes as Live<CHero> (SAM-197 single query engine).
    // Low-level: ::dota::q::Heroes, one fused pass, no allocation.
    // Cost: O(1) at build; no locks.
    // Thread: game thread, tick-local (do not store the lazy query).
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick-local (do not store the lazy query).
    // Price: Cheap — O(1) at build; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Live<CHero>, 32> Heroes(const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::Heroes(grid);
    }
    // What: live units as Live<CNPC> (every SoA row: heroes, creeps, NPCs).
    // Low-level: ::dota::q::Units, one fused pass, no allocation.
    // Cost: O(1) at build; no locks.
    // Thread: game thread, tick-local (do not store the lazy query).
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick-local (do not store the lazy query).
    // Price: Cheap — O(1) at build; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Live<CNPC>, 64> Units(const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::Units(grid);
    }
    // What: live creeps as Live<CNPC>.
    // Low-level: ::dota::q::Creeps, one fused pass plus a kind tail.
    // Cost: O(1) at build; no locks.
    // Thread: game thread, tick-local (do not store the lazy query).
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick-local (do not store the lazy query).
    // Price: Cheap — O(1) at build; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Live<CNPC>, 64> Creeps(const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::Creeps(grid);
    }
    // What: dropped items as values.
    // Low-level: ::dota::q::Items, verb-fetched, no allocation.
    // Cost: one verb; no locks.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<CPhysicalItem, 64> Items() const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::Items();
    }
    // What: live runes as Live<CRune>.
    // Low-level: ::dota::q::Runes, verb-fetched, no allocation.
    // Cost: one verb; no locks.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Live<CRune>, 32> Runes() const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::Runes();
    }
    // What: snapshot heroes as Snap<CHero> (pins at build, worker-safe after).
    // Low-level: ::dota::q::SnapHeroes, one fused pass over snap.cols.
    // Cost: one pass; no locks.
    // Thread: game thread (build from a fresh snapshot).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one pass; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Snap<CHero>, 32> SnapHeroes(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::SnapHeroes(snap, grid);
    }
    // What: snapshot units as Snap<CNPC>.
    // Low-level: ::dota::q::SnapUnits, one fused pass over snap.cols.
    // Cost: one pass; no locks.
    // Thread: game thread (build from a fresh snapshot).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one pass; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Snap<CNPC>, 64> SnapUnits(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::SnapUnits(snap, grid);
    }
    // What: snapshot creeps as Snap<CNPC> (the snapshot carries no creep
    // lane: the kind pre-filter probes the live world at build).
    // Low-level: ::dota::q::SnapCreeps, one fused pass plus a live kind tail.
    // Cost: one pass; no locks.
    // Thread: game thread (build from a fresh snapshot).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one pass; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Snap<CNPC>, 64> SnapCreeps(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::SnapCreeps(snap, grid);
    }
    // What: snapshot items as values.
    // Low-level: ::dota::q::SnapItems, verb-fetched, no allocation.
    // Cost: one verb; no locks.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<CPhysicalItem, 64> SnapItems(const SnapshotView& snap) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::SnapItems(snap);
    }
    // What: snapshot runes as Snap<CRune>.
    // Low-level: ::dota::q::SnapRunes, verb-fetched list pinned at build.
    // Cost: one verb; no locks.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Snap<CRune>, 32> SnapRunes(const SnapshotView& snap) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::SnapRunes(snap);
    }
    // What: game-level order verbs bound to this context (the only callable
    // Orders() in the six levels; every other level fails with [SAM114-E45]).
    // Low-level: ctx::Orders free functions below, dropped when moved-from.
    // Cost: no allocation, no locks; one verb batch per call at most.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — no allocation, no locks; one verb batch per call at most.
    // Source: —
    // Since: —
    GameOrders Orders() const noexcept;
    // What: wait for the next event of type Ev (`co_await g.Next<ev::Death>()`
    // from a dota::Task; completes with the event Option, empty on timeout).
    // Ev must expose a member kEvent (dota::ev wrappers do).
    // Low-level: NextEvent over the Events ring (seq-cursor ListenSince).
    // Cost: ноль до постановки; опрос каждый тик пока нет события.
    // Thread: постановка — игровой тик внутри Task.
    // Unit: —
    // Thread level: Game
    // Phase: постановка — игровой тик внутри Task.
    // Price: ноль до постановки; опрос каждый тик пока нет события.
    // Source: —
    // Since: —
    template <typename Ev>
        requires HasMemberKEvent<Ev>
    NextEvent Next(float timeout_sec = 5.0f) const noexcept {
        return NextEvent{Ev::kEvent, timeout_sec};
    }
    // What: рекордер решений этого контекста (plan_v3 A-19):
    // g.Rec().Decision<"name">(me, pos, ..., chain).
    // Low-level: stateless RecRef над FlightRecorder, без вербов при создании.
    // Cost: ноль.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    RecRef Rec() const noexcept { return RecRef{}; }
};

inline constexpr GameCtx g{};

// What: hook level (plan_v3 K-07): inside an engine hook, synchronously; the
// recorded decision is returned by the plugin's hook callback as Flow.
// Low-level: pure handle state plus the uniform transitions; no verbs.
// Cost: no allocation, no locks.
// Thread: engine hook thread only.
struct HookCtx : detail::CtxCore<HookCtx> {
    // SAM-189: execution tag for the verb level gate (dota::abi::kVerbAllows).
    using level_tag = fn::Hook;
    static constexpr const char* kDeadMsg =
        "[SAM187-B21] dota::HookCtx used after move: co_await h.On<...>() "
        "marked the old context moved-from; use the awaited new context instead";

    // What: cancel the intercepted call (the hook returns Flow::Consume).
    // Low-level: records the decision; no verbs.
    // Cost: none.
    // Thread: engine hook thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: none.
    // Source: —
    // Since: —
    void Cancel() noexcept {
        if (CheckLive()) decision_ = Flow::Consume;
    }
    // What: let the intercepted call through (the hook returns Flow::Continue).
    // Low-level: records the decision; no verbs.
    // Cost: none.
    // Thread: engine hook thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: none.
    // Source: —
    // Since: —
    void Allow() noexcept {
        if (CheckLive()) decision_ = Flow::Continue;
    }
    // What: the recorded hook decision for the hook callback to return.
    // Low-level: reads handle state; no verbs.
    // Cost: none.
    // Thread: engine hook thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: none.
    // Source: —
    // Since: —
    Flow Decision() const noexcept {
        if (!CheckLive()) return Flow::Continue;
        return decision_;
    }
    // What: compile guard: Orders() is Game-only, so any call from HookCtx
    // fails here naming the verb and the way out (no callable Orders exists).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Orders(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM114-E45] Orders() is a Game-level verb: dota::HookCtx has no "
            "callable Orders(); switch to the game level with co_await "
            "h.On<fn::Game>() and issue orders from the new GameCtx (or post "
            "them with Post<fn::Game>(...))");
    }

private:
    Flow decision_ = Flow::Continue;
};

// What: draw level (plan_v3 K-07 Frame): overlay thread, once per frame;
// drawing and snapshot reads only, no orders, no live world (until the
// wave-3 render binding lands, draw verbs stay free functions).
// Low-level: uniform transitions plus the liveness guard; no verbs.
// Cost: no allocation, no locks.
// Thread: draw thread only.
struct DrawCtx : detail::CtxCore<DrawCtx> {
    // SAM-189: execution tag for the verb level gate (dota::abi::kVerbAllows).
    using level_tag = fn::Draw;
    static constexpr const char* kDeadMsg =
        "[SAM187-B21] dota::DrawCtx used after move: co_await d.On<...>() "
        "marked the old context moved-from; use the awaited new context instead";

    // What: compile guard: Orders() is Game-only, so any call from DrawCtx
    // fails here naming the verb and the way out (no callable Orders exists).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Orders(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM114-E45] Orders() is a Game-level verb: dota::DrawCtx has no "
            "callable Orders(); switch to the game level with co_await "
            "d.On<fn::Game>() and issue orders from the new GameCtx (or post "
            "them with Post<fn::Game>(...))");
    }
};

// What: worker level (plan_v3 K-07): pool threads; snapshot reads and compute
// only, game verbs stay on GameCtx by type (there is no callable Orders()).
// Low-level: uniform transitions plus the liveness guard; no verbs.
// Cost: no allocation, no locks.
// Thread: worker pool threads only.
struct WorkerCtx : detail::CtxCore<WorkerCtx> {
    // SAM-189: execution tag for the verb level gate (dota::abi::kVerbAllows).
    using level_tag = fn::Worker;
    static constexpr const char* kDeadMsg =
        "[SAM187-B21] dota::WorkerCtx used after move: co_await w.On<...>() "
        "marked the old context moved-from; use the awaited new context instead";

    // What: compile guard: Orders() is Game-only, so any call from WorkerCtx
    // fails here naming the verb and the way out (no callable Orders exists).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Orders(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM114-E45] Orders() is a Game-level verb: dota::WorkerCtx has "
            "no callable Orders(); compute on the worker, then co_await "
            "w.On<fn::Game>() and issue orders from the new GameCtx (or post "
            "them with Post<fn::Game>(...))");
    }
    // What: snapshot heroes as Snap<CHero> (SAM-197: the worker carries Snap
    // queries only; live world reads stay on the game thread).
    // Low-level: ::dota::q::SnapHeroes, one fused pass over snap.cols.
    // Cost: one pass; no locks.
    // Thread: worker pool threads (build from a live snapshot).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — one pass; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Snap<CHero>, 32> SnapHeroes(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::SnapHeroes(snap, grid);
    }
    // What: snapshot units as Snap<CNPC>.
    // Low-level: ::dota::q::SnapUnits, one fused pass over snap.cols.
    // Cost: one pass; no locks.
    // Thread: worker pool threads (build from a live snapshot).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — one pass; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Snap<CNPC>, 64> SnapUnits(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::SnapUnits(snap, grid);
    }
    // What: snapshot creeps as Snap<CNPC> (the snapshot carries no creep
    // lane: the kind pre-filter probes the live world at build, so build on
    // the game thread via g.SnapCreeps(snap) and move the built query here;
    // the built query owns Snap pins and is worker-safe to read).
    // Low-level: ::dota::q::SnapCreeps, one fused pass plus a kind tail.
    // Cost: one pass; no locks.
    // Thread: game thread (build from a fresh snapshot).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one pass; no locks.
    // Source: —
    // Since: —
    ::dota::q::Query<Snap<CNPC>, 64> SnapCreeps(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
        if (!CheckLive()) return {};
        return ::dota::q::SnapCreeps(snap, grid);
    }
    // What: compile guard: item/rune lists are game-thread verb fetches (the
    // snapshot carries no item/rune lanes), so the worker rejects them here.
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void SnapItems(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] item lists are game-thread verb fetches (the "
            "snapshot carries no item lanes): use g.Items() or "
            "g.SnapItems(snap) on the game thread; the worker carries "
            "w.SnapHeroes(snap) / SnapUnits / SnapCreeps only.");
    }
    // What: compile guard (see SnapItems above: rune lists are game-thread
    // verb fetches too).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void SnapRunes(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] rune lists are game-thread verb fetches (the "
            "snapshot carries no rune lanes): use g.Runes() or "
            "g.SnapRunes(snap) on the game thread; the worker carries "
            "w.SnapHeroes(snap) / SnapUnits / SnapCreeps only.");
    }
    // What: compile guard: the worker carries Snap queries only, so any live
    // or branch entry fails here naming the way out.
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Heroes(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch queries build from a Branch via "
            "dota::q::SimHeroes(branch).");
    }
    // What: compile guard (see Heroes above).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Units(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch queries build from a Branch via "
            "dota::q::SimHeroes(branch).");
    }
    // What: compile guard (see Heroes above).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Creeps(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch queries build from a Branch via "
            "dota::q::SimHeroes(branch).");
    }
    // What: compile guard (see Heroes above).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Items(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch queries build from a Branch via "
            "dota::q::SimHeroes(branch).");
    }
    // What: compile guard (see Heroes above).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Runes(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch queries build from a Branch via "
            "dota::q::SimHeroes(branch).");
    }
    // What: compile guard (see Heroes above).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void SimHeroes(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch queries build from a Branch via "
            "dota::q::SimHeroes(branch).");
    }
    // What: compile guard (see Heroes above).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void SimUnits(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch queries build from a Branch via "
            "dota::q::SimHeroes(branch).");
    }
    // What: compile guard (see Heroes above).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void SimCreeps(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch queries build from a Branch via "
            "dota::q::SimHeroes(branch).");
    }
    // What: compile guard (see Heroes above).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void SimRunes(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM197-E11] dota::WorkerCtx carries Snap queries only (live "
            "world reads stay on the game thread): use w.SnapHeroes(snap) / "
            "SnapUnits / SnapCreeps; branch runes enter one handle at a time "
            "via branch.Of(live_rune).");
    }
};

// What: idle level (plan_v3 K-07): pool threads with nothing left to do;
// calibration, caches, disk writes; same verb set as WorkerCtx.
// Low-level: uniform transitions plus the liveness guard; no verbs.
// Cost: no allocation, no locks.
// Thread: worker pool threads only.
struct IdleCtx : detail::CtxCore<IdleCtx> {
    // SAM-189: execution tag for the verb level gate (dota::abi::kVerbAllows).
    using level_tag = fn::Idle;
    static constexpr const char* kDeadMsg =
        "[SAM187-B21] dota::IdleCtx used after move: co_await i.On<...>() "
        "marked the old context moved-from; use the awaited new context instead";

    // What: compile guard: Orders() is Game-only, so any call from IdleCtx
    // fails here naming the verb and the way out (no callable Orders exists).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Orders(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM114-E45] Orders() is a Game-level verb: dota::IdleCtx has no "
            "callable Orders(); compute while idle, then co_await "
            "i.On<fn::Game>() and issue orders from the new GameCtx (or post "
            "them with Post<fn::Game>(...))");
    }
};

// What: init level (plan_v3 K-07): plugin load/unload; registration, settings
// and services (still free functions), never the world or orders.
// Low-level: uniform transitions plus the liveness guard; no verbs.
// Cost: no allocation, no locks.
// Thread: load/unload thread only.
struct InitCtx : detail::CtxCore<InitCtx> {
    // SAM-189: execution tag for the verb level gate (dota::abi::kVerbAllows).
    using level_tag = fn::Init;
    static constexpr const char* kDeadMsg =
        "[SAM187-B21] dota::InitCtx used after move: co_await i.On<...>() "
        "marked the old context moved-from; use the awaited new context instead";

    // What: compile guard: Orders() is Game-only, so any call from InitCtx
    // fails here naming the verb and the way out (no callable Orders exists).
    // Low-level: static_assert on instantiation; no code is generated.
    // Cost: compile time only.
    // Thread: any (rejected everywhere).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: compile time only.
    // Source: —
    // Since: —
    template <typename... A> void Orders(A&&...) const {
        static_assert(sizeof...(A) != sizeof...(A),
            "[SAM114-E45] Orders() is a Game-level verb: dota::InitCtx has no "
            "callable Orders(); registration only at init, issue orders from "
            "a GameCtx (or post them with Post<fn::Game>(...))");
    }
};

template <> struct detail::CtxFor<fn::Game> {
    using type = GameCtx;
};
template <> struct detail::CtxFor<fn::Worker> {
    using type = WorkerCtx;
};
template <> struct detail::CtxFor<fn::Hook> {
    using type = HookCtx;
};
template <> struct detail::CtxFor<fn::Draw> {
    using type = DrawCtx;
};
template <> struct detail::CtxFor<fn::Idle> {
    using type = IdleCtx;
};
template <> struct detail::CtxFor<fn::Init> {
    using type = InitCtx;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Live<CHero> TempestDouble() noexcept {
    return Live<CHero>(::dota::Heroes::GetTempestDouble());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CPlayer Player() noexcept {
    return ::dota::Players::Local();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Live<CCourier> Courier() noexcept {
    return Live<CCourier>(::dota::Couriers::Local());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool InGame() noexcept {
    return ::dota::Engine::IsInGame();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Time() noexcept {
    return ::dota::GameRules::GetGameTime();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float DotaTime(bool pregame = false, bool negative = false) noexcept {
    return ::dota::GameRules::GetDOTATime(pregame, negative);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Ping() noexcept {
    return ::dota::GameRules::GetPing();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float HalfPing() noexcept {
    float p = Ping();
    return p > 0.0f ? p * 0.5f : 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsDaytime() noexcept {
    return ::dota::GameRules::IsDaytime();
}

// SAM-183: запросы отдают только Live<T> (Q-02). Вид — через live.Now(g).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CHero>, 32> Enemies() noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e : ::dota::Entities::Heroes()
                        .Enemies()
                        .Alive()
                        .ExcludeIllusions()
                        .NotDormant())
        out.Push(Live<CHero>(e));
    return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CHero>, 32> EnemiesAll() noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e :
         ::dota::Entities::Heroes().Enemies().Alive().ExcludeIllusions())
        out.Push(Live<CHero>(e));
    return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CHero>, 32> EnemiesInRadius(Distance radius, Vector center) noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e : ::dota::Entities::Heroes()
                        .Enemies()
                        .Alive()
                        .ExcludeIllusions()
                        .NotDormant()
                        .InRadius(center, radius))
        out.Push(Live<CHero>(e));
    return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CHero>, 32> EnemiesInRadius(Distance radius) noexcept {
    const Vector c = ::dota::Heroes::GetLocal().Pos().ValueOr(Vector{});
    return EnemiesInRadius(radius, c);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CHero>, 32> Allies() noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e :
         ::dota::Entities::Heroes().Allies().Alive().ExcludeIllusions())
        out.Push(Live<CHero>(e));
    return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CHero>, 32> AlliesInRadius(Distance radius, Vector center) noexcept {
    fn::Vec<Live<CHero>, 32> out;
    for (CHero e : ::dota::Entities::Heroes()
                        .Allies()
                        .Alive()
                        .ExcludeIllusions()
                        .InRadius(center, radius))
        out.Push(Live<CHero>(e));
    return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CHero>, 32> AlliesInRadius(Distance radius) noexcept {
    const Vector c = ::dota::Heroes::GetLocal().Pos().ValueOr(Vector{});
    return AlliesInRadius(radius, c);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CNPC>, 64> CreepsInRadius(Distance radius, Vector center) noexcept {
    fn::Vec<Live<CNPC>, 64> out;
    for (CNPC e : ::dota::Entities::Creeps().Alive().InRadius(center, radius))
        out.Push(Live<CNPC>(e));
    return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CNPC>, 64> CreepsInRadius(Distance radius) noexcept {
    const Vector c = ::dota::Heroes::GetLocal().Pos().ValueOr(Vector{});
    return CreepsInRadius(radius, c);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CNPC>, 64> EnemyCreepsInRadius(Distance radius) noexcept {
    fn::Vec<Live<CNPC>, 64> out;
    for (CNPC e : ::dota::Entities::Creeps()
                        .Alive()
                        .Enemies()
                        .InRadiusOf(::dota::Heroes::GetLocal(), radius))
        out.Push(Live<CNPC>(e));
    return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<Live<CNPC>, 64> AllyCreepsInRadius(Distance radius) noexcept {
    fn::Vec<Live<CNPC>, 64> out;
    for (CNPC e : ::dota::Entities::Creeps()
                        .Alive()
                        .Allies()
                        .InRadiusOf(::dota::Heroes::GetLocal(), radius))
        out.Push(Live<CNPC>(e));
    return out;
}

// SAM-183: тиковые снаряды, летящие в цель, как поколенческие ручки.
// Произведены из видимых записей стора — вид не пуст уже при рождении.
// What: incoming tracking projectiles on a unit as Live handles.
// Low-level: Projectiles::IncomingToStream (up to 64 of the 128-entry scan
// window that IsLive also reads, so every produced handle starts in-window).
// Cost: one verb batch + one Vec; no allocation, no locks.
// Thread: game thread, any tick phase that may read projectiles.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read projectiles.
// Price: Cheap — one verb batch + one Vec; no allocation, no locks.
// Source: —
// Since: —
inline fn::Vec<Live<CProjectile>, 64> IncomingProjectiles(CEntity target) noexcept {
    fn::Vec<Live<CProjectile>, 64> out;
    for (const TrackingProjectile &p : ::dota::Projectiles::IncomingToStream(target))
        out.Push(Live<CProjectile>(CProjectile{p}));
    return out;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Live<CHero> SelectTarget(
    Distance range,
    combat::TargetPriority prio = combat::TargetPriority::LowestEffectiveHp) noexcept {
    if (auto o = ::dota::combat::SelectTarget(::dota::Heroes::GetLocal(),
                                              range, prio))
        return Live<CHero>(*o);
    return Live<CHero>{};
}

namespace Orders {

// What: submit a composed order event from an owning execution context.
// Low-level: Order_Submit verb; the caller's level is checked against the
// verb's inventoried level from the generated table (a Game verb from a
// worker fails here with [SAM189-E01], not at the host guard).
// Cost: one verb; no allocation, no locks.
// Thread: game side only (GameCtx; HookCtx where the hook re-enters).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb; no allocation, no locks.
// Source: —
// Since: —
template <typename Ctx>
inline bool Submit(
    const Ctx& ctx,
    const OrderEvent& ev,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    uint32_t ttl_ms = ::dota::detail::kDefaultOrderTtlMs) noexcept {
    static_assert(dota::abi::kVerbAllows<dota::abi::EffectiveLevel(
                      *dota::abi::FindVerbDesc("Order_Submit")),
                  typename Ctx::level_tag>,
        "[SAM189-E01] Order_Submit is a Game-level verb: issue it from "
        "dota::ctx::GameCtx (co_await w.On<fn::Game>()), not from a worker");
    if (!ctx.CheckLive()) return false;
    if (!::dota::detail::g_Api || !::dota::detail::g_Api->Order_Submit) return false;
    ::dota::detail::g_Api->Order_Submit(ev, static_cast<int32_t>(prio), ttl_ms);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool MoveTo(
    Vector pos,
    Enum::OrderPriority prio = Enum::OrderPriority::Move,
    bool queue = false) noexcept {
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive()) return false;
    me.MoveTo(pos, prio, queue);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool AttackMove(Vector pos, bool queue = false) noexcept {
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive()) return false;
    me.AttackMoveTo(WorldPos{pos.x, pos.y, pos.z}, queue);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Attack(
    const CNPC& target,
    Enum::OrderPriority prio = Enum::OrderPriority::Patrol,
    bool queue = false) noexcept {
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive() || !target || !target.IsAlive()) return false;
    me.Attack(target, prio, queue);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Hold(Enum::OrderPriority prio = Enum::OrderPriority::Hold, bool queue = false) noexcept {
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive()) return false;
    me.HoldPosition(prio, queue);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CastNoTarget(
    const CAbility& ab,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    bool queue = false) noexcept {
    if (!ab || !ab.Ready()) return false;
    ab.CastNoTarget(prio, queue);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CastPosition(
    const CAbility& ab,
    Vector pos,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    bool queue = false) noexcept {
    if (!ab || !ab.Ready()) return false;
    ab.CastPosition(pos, prio, queue);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CastTarget(
    const CAbility& ab,
    const CNPC& target,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    bool queue = false) noexcept {
    if (!ab || !ab.Ready() || !target) return false;
    ab.CastTarget(target, prio, queue);
    return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CastSmart(
    const CAbility& ab,
    const CNPC& target,
    Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
    bool queue = false) noexcept {
    if (!ab || !ab.Ready()) return false;
    Enum::AbilityBehavior beh = ab.Behavior();
    if (beh == Enum::AbilityBehavior::None) {
        if (const auto* spec = host_data::FindAbility(static_cast<AbilityId>(ab.NameHash()))) {
            beh = spec->behavior;
        }
    }
    if (Enum::HasFlag(beh, Enum::AbilityBehavior::UnitTarget) && target) {
        ab.CastTarget(target, prio, queue);
        return true;
    }
    if (Enum::HasFlag(beh, Enum::AbilityBehavior::Point) && target) {
        ab.CastPosition(target.Pos().ValueOr(Vector{}), prio, queue);
        return true;
    }
    if (Enum::HasFlag(beh, Enum::AbilityBehavior::NoTarget)) {
        ab.CastNoTarget(prio, queue);
        return true;
    }
    return false;
}

} // namespace Orders

// Redeclaration flushes tools/api_docs.py (same reason as above: the bare }
// never pops Orders, so this ; line pops it and GameOrders below qualifies
// as dota::ctx::GameOrders).
struct GameOrders;

// What: order verbs bound to one GameCtx: the only callable Orders() in the
// six execution levels. A moved-from view reports [SAM187-B21] and drops the
// call instead of touching the world.
// Low-level: ctx::Orders free functions above, guarded by the borrowed owner
// generation; no extra cost, no dynamic init.
// Cost: no allocation, no locks; one verb batch per call at most.
// Thread: game thread only.
struct GameOrders {
    GameOrders(const GameOrders&) = delete;
    GameOrders& operator=(const GameOrders&) = delete;
    GameOrders(GameOrders&& o) noexcept : gen_(o.gen_) { o.gen_ = nullptr; }
    GameOrders& operator=(GameOrders&& o) noexcept {
        gen_ = o.gen_;
        o.gen_ = nullptr;
        return *this;
    }

    // What: whether this view still belongs to a live context.
    // Low-level: borrowed generation compare; no verbs.
    // Cost: none.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: none.
    // Source: —
    // Since: —
    bool Live() const noexcept { return gen_ != nullptr && *gen_ != detail::kMovedGen; }

    // What: submit a composed order event.
    // Low-level: Orders::Submit, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb; no allocation, no locks.
    // Source: —
    // Since: —
    bool Submit(
        const OrderEvent& ev, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
        uint32_t ttl_ms = ::dota::detail::kDefaultOrderTtlMs) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        // The view exists only via GameCtx::Orders, so the level token below
        // restates that in the type gate; liveness stays with the view.
        return Orders::Submit(GameCtx{}, ev, prio, ttl_ms);
    }

    // What: order the local hero to move to a point.
    // Low-level: Orders::MoveTo, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb batch; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb batch; no allocation, no locks.
    // Source: —
    // Since: —
    bool MoveTo(
        Vector pos,
        Enum::OrderPriority prio = Enum::OrderPriority::Move,
        bool queue = false) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        return Orders::MoveTo(pos, prio, queue);
    }

    // What: order the local hero to attack-move to a point.
    // Low-level: Orders::AttackMove, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb batch; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb batch; no allocation, no locks.
    // Source: —
    // Since: —
    bool AttackMove(Vector pos, bool queue = false) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        return Orders::AttackMove(pos, queue);
    }

    // What: order the local hero to attack a target.
    // Low-level: Orders::Attack, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb batch; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb batch; no allocation, no locks.
    // Source: —
    // Since: —
    bool Attack(
        const CNPC& target,
        Enum::OrderPriority prio = Enum::OrderPriority::Patrol,
        bool queue = false) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        return Orders::Attack(target, prio, queue);
    }

    // What: order the local hero to hold position.
    // Low-level: Orders::Hold, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb batch; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb batch; no allocation, no locks.
    // Source: —
    // Since: —
    bool Hold(Enum::OrderPriority prio = Enum::OrderPriority::Hold, bool queue = false) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        return Orders::Hold(prio, queue);
    }

    // What: cast a no-target ability with the local hero.
    // Low-level: Orders::CastNoTarget, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb batch; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb batch; no allocation, no locks.
    // Source: —
    // Since: —
    bool CastNoTarget(
        const CAbility& ab,
        Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
        bool queue = false) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        return Orders::CastNoTarget(ab, prio, queue);
    }

    // What: cast a point-target ability with the local hero.
    // Low-level: Orders::CastPosition, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb batch; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb batch; no allocation, no locks.
    // Source: —
    // Since: —
    bool CastPosition(
        const CAbility& ab,
        Vector pos,
        Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
        bool queue = false) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        return Orders::CastPosition(ab, pos, prio, queue);
    }

    // What: cast a unit-target ability with the local hero.
    // Low-level: Orders::CastTarget, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb batch; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb batch; no allocation, no locks.
    // Source: —
    // Since: —
    bool CastTarget(
        const CAbility& ab,
        const CNPC& target,
        Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
        bool queue = false) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        return Orders::CastTarget(ab, target, prio, queue);
    }

    // What: cast an ability picking the targeting mode from its behavior.
    // Low-level: Orders::CastSmart, dropped with [SAM187-B21] when moved-from.
    // Cost: one verb batch; no allocation, no locks.
    // Thread: game thread only.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — one verb batch; no allocation, no locks.
    // Source: —
    // Since: —
    bool CastSmart(
        const CAbility& ab,
        const CNPC& target,
        Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
        bool queue = false) const noexcept {
        if (!Live()) {
            detail::ReportDeadCtx(GameCtx::kDeadMsg, __FILE__, __LINE__);
            return false;
        }
        return Orders::CastSmart(ab, target, prio, queue);
    }

private:
    friend struct GameCtx;
    // What: bind to the owning context's generation (never a snapshot): a view
    // taken before co_await g.On<...>() dies with the old context, and no live
    // view can be forged without a context. Borrows only: keep views as
    // temporaries, never in fields and never past the context (dev check, not
    // lifetime safety).
    // Low-level: stores the owner generation address; no verbs.
    // Cost: none.
    // Thread: any.
    explicit GameOrders(const uint32_t* gen) noexcept : gen_(gen) {}
    GameOrders() noexcept = default; // Dead view for moved-from contexts.
    const uint32_t* gen_ = nullptr;
};

// What: game-level order verbs bound to this context (the only callable
// Orders() in the six levels; every other level fails with [SAM114-E45]).
// Low-level: ctx::Orders free functions above, dropped when moved-from.
// Cost: no allocation, no locks; one verb batch per call at most.
// Thread: game thread only.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — no allocation, no locks; one verb batch per call at most.
// Source: —
// Since: —
inline GameOrders GameCtx::Orders() const noexcept {
    if (!CheckLive()) return GameOrders{};
    return GameOrders{&gen_};
}

} // namespace dota::ctx

namespace dota {

using ctx::HookCtx;
using ctx::GameCtx;
using ctx::DrawCtx;
using ctx::WorkerCtx;
using ctx::IdleCtx;
using ctx::InitCtx;

// What: the game entry point at dota scope, so the documented
// g.Me<heroes::Lion>() form resolves under a plain `using namespace dota;`
// without spelling dota::ctx::g or adding a using-declaration.
// Low-level: same constexpr GameCtx object as ctx::g; no extra cost.
// Cost: no allocation, no verbs, no locks.
// Thread: game thread, any tick phase that may read entities.
inline constexpr const ctx::GameCtx& g = ctx::g;

} // namespace dota
