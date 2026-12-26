#pragma once

// Async navigation vocabulary (plan_v3 O-16, A-13): Task<Path> coroutines and
// worker-bound senders over the pure dota::nav solvers.
//
// The sync solvers run wherever they are called; wrapping them here keeps
// the call sites honest: Sender forms hop to the job pool
// (Schedule(WorkerPool())), Task forms compose as dota::Task<Path> values.
// No new verbs, no allocation, no exceptions, no RTTI — same contract as
// <dota/nav.hpp>. Snapshot/scratch travel by value (spans only); the caller
// keeps the backing cells, scratch storage and out path alive until the
// sender completes / the Task drains.

#include "dota/async.hpp"
#include "dota/nav.hpp"
#include "fn/exec.hpp"

namespace dota::nav {

// What: walk route as a worker-bound sender (O-16 always-async-on-worker).
// Low-level: Schedule(WorkerPool()) + Then(Solve into caller-owned out),
//   existing Jobs verbs only, no new ones. Then unwraps the Result: the
//   sender value is the cost itself, a failed route surfaces as the wire
//   error (use the sync Solve for the full Fault).
// Cost: one pool hop + one sync solve; no allocation.
// Thread: submit on any thread; the solve runs on a pool worker. Snapshot
//   and scratch travel by value (spans only); the caller keeps the backing
//   cells, scratch storage and out path alive until completion.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one pool hop + one sync solve; no allocation.
// Source: —
// Since: —
template <size_t Cap>
auto SolveSender(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o,
                 SolveScratch sc, Path<Cap> &out) noexcept {
  return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
         ::fn::exec::Then([s, from, goal, o, sc, &out]() noexcept {
           return Solve(s, from, goal, o, sc, out);
         });
}

// What: walk + ability-edges route as a worker-bound sender (O-16).
// Low-level: Schedule(WorkerPool()) + Then(SolveWithEdges into caller-owned
//   out), existing Jobs verbs only, no new ones. The sender value is the
//   cost itself (Then unwraps the Result); a failed route is the wire error.
// Cost: one pool hop + (1 + ready edges) sync solves; no allocation.
// Thread: submit on any thread; the solve runs on a pool worker. Snapshot
//   and scratch travel by value (spans only); the caller keeps the backing
//   cells, scratch storage and out path alive until completion.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one pool hop + (1 + ready edges) sync solves; no allocation.
// Source: —
// Since: —
template <size_t Cap>
auto SolveWithEdgesSender(NavSnapshot s, CellPos from, CellPos goal,
                          SolveOpts o, Mobility m, SolveScratch sc,
                          Path<Cap> &out,
                          fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) noexcept {
  return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
         ::fn::exec::Then(
             [s, from, goal, o, m, sc, &out, tp_anchor]() noexcept {
               return SolveWithEdges(s, from, goal, o, m, sc, out, tp_anchor);
             });
}

// What: hierarchical route as a worker-bound sender (O-16 HPA*-lite).
// Low-level: Schedule(WorkerPool()) + Then(SolveHierarchical into
//   caller-owned out), existing Jobs verbs only, no new ones. The sender
//   value is the cost itself (Then unwraps the Result); a failed route is
//   the wire error.
// Cost: one pool hop + coarse solve + one fine solve per leg; no allocation.
// Thread: submit on any thread; the solve runs on a pool worker. Snapshot
//   and scratch travel by value (spans only); the caller keeps the backing
//   cells, scratch storage and out path alive until completion.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one pool hop + coarse solve + one fine solve per leg; no allocation.
// Source: —
// Since: —
template <size_t Cap>
auto SolveHierarchicalSender(NavSnapshot s, CellPos from, CellPos goal,
                             SolveOpts o, uint32_t stride, SolveScratch sc,
                             Path<Cap> &out) noexcept {
  return ::fn::exec::Schedule(::fn::exec::WorkerPool()) |
         ::fn::exec::Then([s, from, goal, o, stride, sc, &out]() noexcept {
           return SolveHierarchical(s, from, goal, o, stride, sc, out);
         });
}

// What: walk route as an inline Task<Path> coroutine (O-16 Task vocabulary).
// Low-level: sync Solve, co_returned; no verbs, no awaits, no allocation
//   beyond the coroutine frame. Never hops threads by itself: co_await over
//   pool senders is rejected for Task by design, so the worker guarantee
//   lives only in the Sender family below — step this Task on a pool worker
//   or use SolveSender for heavy maps.
// Cost: one sync solve when stepped; snapshot/scratch ride in the frame
//   by value (spans only).
// Thread: stepping thread (inline, no hop). Empty path (n == 0) means
//   no route.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one sync solve when stepped; snapshot/scratch ride in the frame by value (spans only).
// Source: —
// Since: —
template <size_t Cap>
dota::Task<Path<Cap>> SolveAsync(NavSnapshot s, CellPos from, CellPos goal,
                                 SolveOpts o, SolveScratch sc) {
  Path<Cap> out{};
  if (Solve(s, from, goal, o, sc, out).IsOk()) {
    co_return out;
  }
  co_return Path<Cap>{};
}

// What: walk + ability-edges route as an inline Task<Path> coroutine (O-16).
// Low-level: sync SolveWithEdges, co_returned; no verbs, no awaits. Inline
//   like SolveAsync above: worker hops only via SolveWithEdgesSender.
// Cost: (1 + ready edges) sync solves when stepped.
// Thread: stepping thread (inline, no hop). Empty path (n == 0) means
//   no route.
// Unit: —
// Thread level: Any
// Phase: —
// Price: (1 + ready edges) sync solves when stepped.
// Source: —
// Since: —
template <size_t Cap>
dota::Task<Path<Cap>> SolveWithEdgesAsync(NavSnapshot s, CellPos from,
                                          CellPos goal, SolveOpts o,
                                          Mobility m, SolveScratch sc,
                                          fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) {
  Path<Cap> out{};
  if (SolveWithEdges(s, from, goal, o, m, sc, out, tp_anchor).IsOk()) {
    co_return out;
  }
  co_return Path<Cap>{};
}

// What: hierarchical route as an inline Task<Path> coroutine (O-16 HPA*).
// Low-level: sync SolveHierarchical, co_returned; no verbs, no awaits.
//   Inline like SolveAsync above: worker hops only via
//   SolveHierarchicalSender.
// Cost: coarse solve + one fine solve per leg when stepped.
// Thread: stepping thread (inline, no hop). Empty path (n == 0) means
//   no route.
// Unit: —
// Thread level: Any
// Phase: —
// Price: coarse solve + one fine solve per leg when stepped.
// Source: —
// Since: —
template <size_t Cap>
dota::Task<Path<Cap>> SolveHierarchicalAsync(NavSnapshot s, CellPos from,
                                             CellPos goal, SolveOpts o,
                                             uint32_t stride,
                                             SolveScratch sc) {
  Path<Cap> out{};
  if (SolveHierarchical(s, from, goal, o, stride, sc, out).IsOk()) {
    co_return out;
  }
  co_return Path<Cap>{};
}

// What: route ETA as a Task<Estimate> coroutine (O-17 Estimate vocabulary).
// Low-level: sync EtaForRoute, co_returned; O(1), no verbs, no awaits.
// Cost: O(1), no allocation.
// Thread: any.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
template <size_t Cap>
dota::Task<fn::Estimate<Duration>> EtaAsync(const Path<Cap> &path, Speed speed,
                                           float danger) {
  co_return EtaForRoute(path, speed, danger);
}

} // namespace dota::nav
