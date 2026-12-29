#pragma once

// dota::On — the one subscription way (plan_v3 A-08, R-17).
//
//   struct Hunter {
//     dota::On<ev::Killed, &Hunter::OnKill> kills{};
//     void OnKill(const ev::Killed& k) { ... }
//   };
//
//   Hunter h;
//   auto bound = h.kills.Bind(&h).Enemy().Priority(100);
//   dota::Dispatcher d;
//   d.Build(bound.Erase());
//   const size_t calls = d.Poll(cursor);  // per-subscriber policy applied
//
// Erase borrows the bound On's predicate/fold storage and records its
// instance: call it on the bound object you keep alive (never on a chained
// temporary), and keep that bound On alive until the last Poll.
//
// Policies (R-17): All (every event), Latest (last match per Poll),
// Up<N> (first N matches, the rest counted as drops), Merge(f) (fold the
// Poll batch into one event), Batch (one call with the whole Poll batch).
// Routing (A-08): Where(pred) plus Enemy()/Ally() filter before the host
// wakes the handler; the dispatch table is built once by Build (sorted by
// event id, then priority) and Poll is one linear pass per subscriber.
//
// The table borrows the On objects (predicate and fold storage live in
// them): keep every On alive from Build until the last Poll, the same
// caller-owns rule as events::Listen. No new ABI: transport is
// Events_CopyGameExSince/Events_PostGameEx. Inline only, no macros, no
// strings, no exceptions, no RTTI, no STL; Direct and COFF share this header.

#include "dota/event_semantics.hpp"
#include "dota/events.hpp"
#include "dota/query.hpp"
#include "fn/crt.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <utility>

namespace dota {

// Game events under the one subscription spelling (plan_v3 A-08: dota::ev).
// Damage/KillCredit/BoughtItem are the curated EventOf types (member kEvent);
// the rest wrap payload Views, which carry kEvent only at namespace scope —
// MSVC qualified lookup (Ev::kEvent) does not find those, so dota::On<Ev>
// could not key subscriptions on them. Each wrapper re-exposes the same id
// as a member and returns itself from From; layout stays one pointer
// (8 bytes, trivially copyable) like the View.
namespace ev {
using Damage = events::EntityHurt;
using KillCredit = events::LastHit;
using BoughtItem = events::DotaItemPurchased;
struct Killed : events::payload::DotaPlayerKill::View {
  using View::View;
  static constexpr game_events::GameEventId kEvent =
      events::payload::DotaPlayerKill::kEvent;
  // What: wrap the raw ring slot as this event (Valid checks the id).
  // Low-level: pointer wrap; no verbs.
  // Cost: O(1); no allocation, no locks.
  // Thread: any (build or game thread).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  static constexpr Killed From(const GameEventExAbi *raw) noexcept {
    return Killed{raw};
  }
};
struct KilledHero : events::payload::DotaPlayerKilled::View {
  using View::View;
  static constexpr game_events::GameEventId kEvent =
      events::payload::DotaPlayerKilled::kEvent;
  // What: wrap the raw ring slot as this event (Valid checks the id).
  // Low-level: pointer wrap; no verbs.
  // Cost: O(1); no allocation, no locks.
  // Thread: any (build or game thread).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  static constexpr KilledHero From(const GameEventExAbi *raw) noexcept {
    return KilledHero{raw};
  }
};
// Death of a hero (player-killed feed event); the Y-06 `g.Next<ev::Death>()`
// spelling for awaiting the next death from a dota::Task.
using Death = KilledHero;
struct BeginCast : events::payload::DotaPlayerBeginCast::View {
  using View::View;
  static constexpr game_events::GameEventId kEvent =
      events::payload::DotaPlayerBeginCast::kEvent;
  // What: wrap the raw ring slot as this event (Valid checks the id).
  // Low-level: pointer wrap; no verbs.
  // Cost: O(1); no allocation, no locks.
  // Thread: any (build or game thread).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  static constexpr BeginCast From(const GameEventExAbi *raw) noexcept {
    return BeginCast{raw};
  }
};
// Task spelling for the cast-routing subscription (plan_v3 A-08 example
// `On<ev::AbilityCast>().Where(...).Enemy()`): the player BeginCast event.
// Filter by ability inside Where — Abilityname() carries the hashed ability
// name, compared against the compile-time enum id (no strings at runtime):
//   On<ev::AbilityCast, &Self::OnCast> on{};
//   auto bound = on.Bind(&self)
//                    .Where([](const ev::AbilityCast &c) {
//                      auto ab = c.Abilityname();
//                      return ab.HasValue() &&
//                             *ab == static_cast<Hash32>(ItemId::Blink);
//                    })
//                    .Enemy();
using AbilityCast = BeginCast;
struct NonPlayerBeginCast : events::payload::DotaNonPlayerBeginCast::View {
  using View::View;
  static constexpr game_events::GameEventId kEvent =
      events::payload::DotaNonPlayerBeginCast::kEvent;
  // What: wrap the raw ring slot as this event (Valid checks the id).
  // Low-level: pointer wrap; no verbs.
  // Cost: O(1); no allocation, no locks.
  // Thread: any (build or game thread).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  static constexpr NonPlayerBeginCast From(
      const GameEventExAbi *raw) noexcept {
    return NonPlayerBeginCast{raw};
  }
};
struct Spawned : events::payload::NpcSpawned::View {
  using View::View;
  static constexpr game_events::GameEventId kEvent =
      events::payload::NpcSpawned::kEvent;
  // What: wrap the raw ring slot as this event (Valid checks the id).
  // Low-level: pointer wrap; no verbs.
  // Cost: O(1); no allocation, no locks.
  // Thread: any (build or game thread).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  static constexpr Spawned From(const GameEventExAbi *raw) noexcept {
    return Spawned{raw};
  }
};
} // namespace ev

// Delivery policy selected per subscription (plan_v3 R-17).
enum class PolicyKind : uint8_t { All, Latest, Up, Merge, Batch, Coalesce };

// Routing side for Enemy()/Ally() (relative to dota::World::LocalHero();
// without a local hero, Enemy/Ally match nothing).
enum class Side : uint8_t { Any, Enemy, Ally };

namespace policy {
// Every event, in order (log-grade delivery).
struct All {};
// Only the last match of each Poll batch (cursor-grade delivery).
struct Latest {};
// First N matches of each Poll batch; the rest count as drops.
template <size_t N> struct Up {
  static constexpr size_t kCap = N;
};
// One call with the whole Poll batch (systems-grade delivery).
struct Batch {};
// Fold the Poll batch into one event: acc starts at the first match, then
// acc = fold(acc, next) left to right; one handler call with acc.
template <typename F> struct Merged {
  using Fold = F;
  F fold;
};
// One event per entity per Poll batch (latest match wins), design M5.
struct Coalesced {};
} // namespace policy

namespace detail {
namespace onhook {

template <typename> inline constexpr bool kAlwaysFalse = false;

// Predicate storage: every form exposes bool(GameEventView).
struct NoPred {
  constexpr bool operator()(events::GameEventView) const noexcept {
    return true;
  }
};
template <typename F> struct ViewPred {
  F f;
  constexpr bool operator()(events::GameEventView v) const {
    return static_cast<bool>(f(v));
  }
};
template <typename Ev, typename F> struct TypedPred {
  F f;
  constexpr bool operator()(events::GameEventView v) const {
    return static_cast<bool>(f(Ev::From(v.Raw())));
  }
};

// Member-handler shape: &Self::Handler taking (const Ev&) or, for Batch,
// (const Ev*, size_t). Anything else (free functions, lambdas) fails on the
// primary below with the member-only message instead of deep template noise.
// Deduction runs through overloads, not partial specialization: MSVC matches
// the noexcept and non-noexcept member-pointer partial specializations as
// ambiguous (C2752), while overload resolution ranks the exact match first.
template <typename C, typename Ev> struct SingleOwner {
  using Self = C;
  using Event = Ev;
  static constexpr bool kBatch = false;
};
template <typename C, typename Ev> struct BatchOwner {
  using Self = C;
  using Event = Ev;
  static constexpr bool kBatch = true;
};
template <typename C, typename Ev>
SingleOwner<C, Ev> DeduceOwner(void (C::*)(const Ev &));
template <typename C, typename Ev>
SingleOwner<C, Ev> DeduceOwner(void (C::*)(const Ev &) noexcept);
template <typename C, typename Ev>
SingleOwner<C, Ev> DeduceOwner(void (C::*)(const Ev &) const);
template <typename C, typename Ev>
SingleOwner<C, Ev> DeduceOwner(void (C::*)(const Ev &) const noexcept);
template <typename C, typename Ev>
BatchOwner<C, Ev> DeduceOwner(void (C::*)(const Ev *, size_t));
template <typename C, typename Ev>
BatchOwner<C, Ev> DeduceOwner(void (C::*)(const Ev *, size_t) noexcept);
template <typename C, typename Ev>
BatchOwner<C, Ev> DeduceOwner(void (C::*)(const Ev *, size_t) const);
template <typename C, typename Ev>
BatchOwner<C, Ev> DeduceOwner(void (C::*)(const Ev *, size_t) const noexcept);
template <auto H, typename = void> struct OwnerOf {
  static_assert(kAlwaysFalse<decltype(H)>,
                "dota::On handler must be a member function &Self::Handler");
};
template <auto H>
struct OwnerOf<H, std::void_t<decltype(DeduceOwner(H))>>
    : decltype(DeduceOwner(H)) {};

template <typename P> struct PolicyOf {
  static constexpr PolicyKind kKind = PolicyKind::All;
  static constexpr size_t kUpCap = 0;
};
template <> struct PolicyOf<policy::All> {
  static constexpr PolicyKind kKind = PolicyKind::All;
  static constexpr size_t kUpCap = 0;
};
template <> struct PolicyOf<policy::Latest> {
  static constexpr PolicyKind kKind = PolicyKind::Latest;
  static constexpr size_t kUpCap = 0;
};
template <size_t N> struct PolicyOf<policy::Up<N>> {
  static constexpr PolicyKind kKind = PolicyKind::Up;
  static constexpr size_t kUpCap = N;
};
template <> struct PolicyOf<policy::Batch> {
  static constexpr PolicyKind kKind = PolicyKind::Batch;
  static constexpr size_t kUpCap = 0;
};
template <typename F> struct PolicyOf<policy::Merged<F>> {
  static constexpr PolicyKind kKind = PolicyKind::Merge;
  static constexpr size_t kUpCap = 0;
};
template <> struct PolicyOf<policy::Coalesced> {
  static constexpr PolicyKind kKind = PolicyKind::Coalesce;
  static constexpr size_t kUpCap = 0;
};

template <typename Self, auto H, typename Ev>
void InvokeSingle(const void *self, events::GameEventView v) {
  (static_cast<Self *>(const_cast<void *>(self))->*H)(Ev::From(v.Raw()));
}

template <typename Self, auto H, typename Ev>
void InvokeEv(const void *self, const void *ev) {
  (static_cast<Self *>(const_cast<void *>(self))->*H)(
      *static_cast<const Ev *>(ev));
}

template <typename Self, auto H, typename Ev>
void InvokeBatch(const void *self, const void *evs, size_t n) {
  (static_cast<Self *>(const_cast<void *>(self))->*H)(
      static_cast<const Ev *>(evs), n);
}

template <typename Ev>
void MakeEv(events::GameEventView v, void *out) {
  *static_cast<Ev *>(out) = Ev::From(v.Raw());
}

template <typename F, typename Ev>
void MergeStep(const void *ctx, const void *acc, events::GameEventView cur,
               void *out) {
  const auto *f = static_cast<const F *>(ctx);
  *static_cast<Ev *>(out) =
      (*f)(*static_cast<const Ev *>(acc), Ev::From(cur.Raw()));
}

inline bool SideMatches(Side s, Handle entity) {
  if (s == Side::Any)
    return true;
  CNPC unit(entity);
  if (!unit)
    return false;
  CHero me = Heroes::GetLocal();
  if (!me)
    return false;
  return s == Side::Enemy ? unit.IsEnemy(me) : unit.IsAlly(me);
}

} // namespace onhook
} // namespace detail

// Untyped subscription: the dispatch-table row built from an On (trivially
// copyable; borrows the On's predicate/fold storage, so the On must outlive
// the table).
struct Sub {
  game_events::GameEventId id = static_cast<game_events::GameEventId>(0);
  int priority = 500;
  Side side = Side::Any;
  void *self = nullptr;
  void (*invoke)(const void *, events::GameEventView) = nullptr;
  void (*invoke_ev)(const void *, const void *) = nullptr;
  void (*invoke_batch)(const void *, const void *, size_t) = nullptr;
  bool (*match)(const void *, events::GameEventView) = nullptr;
  const void *pred_ctx = nullptr;
  PolicyKind kind = PolicyKind::All;
  size_t up_cap = 0;
  void (*merge_step)(const void *, const void *, events::GameEventView,
                     void *) = nullptr;
  const void *merge_ctx = nullptr;
  void (*make_ev)(events::GameEventView, void *) = nullptr;
};

static_assert(std::is_trivially_copyable_v<Sub>);

namespace detail {
namespace onhook {
inline void SortSubs(Sub *subs, uint64_t *drops, size_t n) noexcept {
  // Insertion sort (stable: same id+priority keeps Bind order). The table is
  // built once and n <= 32, so quadratic build is noise next to one Poll.
  // Drops travel with their row: a post-Build Add re-sorts, and Drops(i)
  // must still report row i's own drops.
  for (size_t i = 1; i < n; ++i) {
    Sub key = subs[i];
    uint64_t key_drops = drops[i];
    size_t j = i;
    while (j > 0 &&
           (static_cast<uint32_t>(subs[j - 1].id) >
                static_cast<uint32_t>(key.id) ||
            (subs[j - 1].id == key.id &&
             subs[j - 1].priority < key.priority))) {
      subs[j] = subs[j - 1];
      drops[j] = drops[j - 1];
      --j;
    }
    subs[j] = key;
    drops[j] = key_drops;
  }
}
} // namespace onhook
} // namespace detail

// Subscription descriptor: the single way to subscribe (plan_v3 A-08).
// Ev is a dota::ev::* event, Handler is &Self::Handler, Policy is one of
// dota::policy::*. Chain Where/Enemy/Priority/Latest/Up/Merge/Batch, then
// Bind(&self) and hand the Sub to dota::Dispatcher::Build.
template <typename Ev, auto Handler, typename Policy = policy::All,
          typename Pred = detail::onhook::NoPred>
class On {
  using Owner = detail::onhook::OwnerOf<Handler>;
  static_assert(std::is_same_v<typename Owner::Event, Ev>,
                "dota::On<Ev, Handler>: handler must take (const Ev&)");
  static_assert(sizeof(Ev) <= 8 && alignof(Ev) <= 8,
                "dota::On: Ev must fit one pointer slot (all dota::ev do); "
                "Dispatcher::Poll stores untyped 8-byte event slots");
  static constexpr bool kBatchHandler = Owner::kBatch;

public:
  using Self = typename Owner::Self;

  constexpr On() noexcept = default;

  // What: erase to an untyped table row (borrows the bound On's predicate
  // and fold storage: keep the Bind() result — not just the chained
  // temporary — alive until the last Poll over this row).
  // Low-level: fills one Sub (event id, side, priority, trampolines); no verbs.
  // Cost: O(1) struct fill; no allocation, no locks.
  // Thread: build thread (usually OnLoad); Poll runs on the game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) struct fill; no allocation, no locks.
  // Source: —
  // Since: —
  Sub Erase() const noexcept {
    static_assert(!kBatchHandler ||
                      std::is_same_v<Policy, policy::Batch>,
                  "dota::On: batch handler (const Ev*, size_t) needs "
                  "dota::policy::Batch — add .Batch()");
    static_assert(kBatchHandler ||
                      !std::is_same_v<Policy, policy::Batch>,
                  "dota::On: dota::policy::Batch needs a batch handler "
                  "void (const Ev*, size_t)");
    FN_ASSERT(self_ != nullptr, "dota::On::Erase without Bind(&self): keep "
                                "the bound On alive and erase from it");
    Sub s{};
    s.id = Ev::kEvent;
    s.priority = priority_;
    s.side = side_;
    s.self = self_;
    s.pred_ctx = static_cast<const void *>(&pred_);
    s.match = &MatchTramp;
    s.kind = detail::onhook::PolicyOf<Policy>::kKind;
    s.up_cap = detail::onhook::PolicyOf<Policy>::kUpCap;
    s.make_ev = &detail::onhook::MakeEv<Ev>;
    if constexpr (kBatchHandler) {
      s.invoke_batch = &detail::onhook::InvokeBatch<Self, Handler, Ev>;
    } else if constexpr (detail::onhook::PolicyOf<Policy>::kKind ==
                         PolicyKind::Merge) {
      s.invoke = &detail::onhook::InvokeSingle<Self, Handler, Ev>;
      s.invoke_ev = &detail::onhook::InvokeEv<Self, Handler, Ev>;
      s.merge_step = &detail::onhook::MergeStep<typename Policy::Fold, Ev>;
      s.merge_ctx = static_cast<const void *>(&policy_.fold);
    } else {
      s.invoke = &detail::onhook::InvokeSingle<Self, Handler, Ev>;
    }
    return s;
  }

  // What: bind the handler instance (no subscription happens yet; the
  // returned bound On owns the predicate/fold storage, so keep that bound
  // copy — auto bound = on.Bind(&self).Where(...) — alive for the table's
  // lifetime, then hand bound.Erase() to Dispatcher::Build).
  // Low-level: records the instance pointer; no verbs.
  // Cost: O(1); no allocation, no locks.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  constexpr On Bind(Self *self) const noexcept {
    On out = *this;
    out.self_ = self;
    return out;
  }

  // What: keep only events passing f: bool(GameEventView) or bool(const Ev&).
  // Low-level: stores f in the descriptor; evaluated per event in Poll.
  // Cost: O(1) to add; one call per candidate event in Poll.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(1) to add; one call per candidate event in Poll.
  // Source: —
  // Since: —
  template <typename F> constexpr auto Where(F f) const {
    if constexpr (std::is_invocable_r_v<bool, F, events::GameEventView>) {
      using P = detail::onhook::ViewPred<F>;
      return On<Ev, Handler, Policy, P>{P{f}, priority_, side_, self_,
                                       policy_};
    } else if constexpr (std::is_invocable_r_v<bool, F, const Ev &>) {
      using P = detail::onhook::TypedPred<Ev, F>;
      return On<Ev, Handler, Policy, P>{P{f}, priority_, side_, self_,
                                       policy_};
    } else {
      static_assert(detail::onhook::kAlwaysFalse<F>,
                    "dota::On::Where: predicate must be bool(GameEventView) "
                    "or bool(const Ev&)");
    }
  }

  // What: keep only events on units hostile to the local hero (no local hero
  // means no match). Cancels AnySide.
  // Low-level: records the side; Poll compares CNPC teams.
  // Cost: O(1) to add; two Team verbs per candidate event in Poll.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(1) to add; two Team verbs per candidate event in Poll.
  // Source: —
  // Since: —
  constexpr On Enemy() const noexcept {
    On out = *this;
    out.side_ = Side::Enemy;
    return out;
  }

  // What: keep only events on units allied to the local hero (no local hero
  // means no match). Cancels Enemy.
  // Low-level: records the side; Poll compares CNPC teams.
  // Cost: O(1) to add; two Team verbs per candidate event in Poll.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(1) to add; two Team verbs per candidate event in Poll.
  // Source: —
  // Since: —
  constexpr On Ally() const noexcept {
    On out = *this;
    out.side_ = Side::Ally;
    return out;
  }

  // What: drop the Enemy/Ally filter (the default).
  // Low-level: records Side::Any; no verbs.
  // Cost: O(1); no allocation, no locks.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  constexpr On AnySide() const noexcept {
    On out = *this;
    out.side_ = Side::Any;
    return out;
  }

  // What: dispatch order among subscriptions to the same event (higher runs
  // first; ties keep Build order). Default 500 (the Hook_Subscribe default).
  // Low-level: records the priority; Build sorts on it once.
  // Cost: O(1); no allocation, no locks.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  constexpr On Priority(int p) const noexcept {
    On out = *this;
    out.priority_ = p;
    return out;
  }

  // What: Latest delivery for this subscription (last match per Poll).
  // Low-level: swaps the policy tag; keeps predicate, side, priority.
  // Cost: O(1); no allocation, no locks.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  constexpr On<Ev, Handler, policy::Latest, Pred> Latest() const noexcept {
    return {pred_, priority_, side_, self_, {}};
  }

  // What: Up<N> delivery for this subscription (first N matches per Poll,
  // the rest counted as drops).
  // Low-level: swaps the policy tag; keeps predicate, side, priority.
  // Cost: O(1); no allocation, no locks.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  template <size_t N>
  constexpr On<Ev, Handler, policy::Up<N>, Pred> Up() const noexcept {
    return {pred_, priority_, side_, self_, {}};
  }

  // What: Batch delivery for this subscription (one call with the whole Poll
  // batch; needs a batch handler void (const Ev*, size_t)).
  // Low-level: swaps the policy tag; keeps predicate, side, priority.
  // Cost: O(1); no allocation, no locks.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation, no locks.
  // Source: —
  // Since: —
  constexpr On<Ev, Handler, policy::Batch, Pred> Batch() const noexcept {
    return {pred_, priority_, side_, self_, {}};
  }

  // What: coalesce the Poll batch per entity (the latest match per entity
  // wins; one handler call per distinct entity, in order of its last match).
  // Low-level: swaps the policy tag; keeps predicate, side, priority.
  // Cost: O(n^2) entity compare over the batch matches in Poll.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(n^2) entity compare over the batch matches in Poll.
  // Source: —
  // Since: —
  constexpr On<Ev, Handler, policy::Coalesced, Pred> Coalesce() const noexcept {
    return {pred_, priority_, side_, self_, {}};
  }

  // What: Merge delivery for this subscription (fold the Poll batch with
  // fold(acc, next) from the first match; one handler call with the result).
  // Low-level: stores the fold in the descriptor; Poll folds left to right.
  // Cost: O(1) to add; one fold call per matched event past the first.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) to add; one fold call per matched event past the first.
  // Source: —
  // Since: —
  template <typename F> constexpr auto Merge(F f) const {
    static_assert(std::is_invocable_r_v<Ev, F, Ev, const Ev &>,
                  "dota::On::Merge: fold must be Ev(Ev, const Ev&)");
    using M = policy::Merged<F>;
    return On<Ev, Handler, M, Pred>{pred_, priority_, side_, self_, M{f}};
  }

  template <typename, auto, typename, typename> friend class On;

private:
  constexpr On(Pred pred, int priority, Side side, void *self,
               Policy policy) noexcept
      : pred_(pred), priority_(priority), side_(side), self_(self),
        policy_(policy) {}

  // What: untyped Where predicate gate (null ctx never reaches here: NoPred
  // answers true through the same trampoline, so Erase stays branch-free).
  // Low-level: one indirect call into the stored predicate; no verbs.
  // Cost: one call; no allocation, no locks.
  // Thread: game thread (runs inside Dispatcher::Poll).
  static bool MatchTramp(const void *ctx, events::GameEventView v) {
    return (*static_cast<const Pred *>(ctx))(v);
  }

  Pred pred_{};
  int priority_ = 500;
  Side side_ = Side::Any;
  void *self_ = nullptr;
  Policy policy_{};
};

// Dispatch table over erased subscriptions (plan_v3 A-08: routing table
// built once). Build sorts by (event id, priority desc); Poll drains new
// events since the cursor and routes each subscription in table order,
// applying its policy. Owns only the Sub rows (trivially copyable); the
// predicate/fold storage stays borrowed from the On objects.
class Dispatcher {
public:
  static constexpr size_t kMaxSubs = 32;

  // What: build the routing table from erased subscriptions (sorts once by
  // event id, then priority desc, stable). Takes bound.Erase() rows and
  // keeps no ownership: every bound On must outlive the last Poll.
  // Returns false when the table is full (earlier rows stay installed).
  // Low-level: copies Subs, insertion sort; no verbs.
  // Cost: O(n^2) build, n <= 32; no allocation, no locks.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n^2) build, n <= 32; no allocation, no locks.
  // Source: —
  // Since: —
  template <typename... Ons> bool Build(const Ons &...ons) {
    static_assert((std::is_same_v<Ons, Sub> && ...),
                  "dota::Dispatcher::Build takes dota::Sub (bind with "
                  "on.Bind(&self) and pass sub.Erase())");
    n_ = 0;
    for (size_t i = 0; i < kMaxSubs; ++i)
      drops_[i] = 0;
    bool ok = true;
    ((ok = Add(ons) && ok), ...);
    return ok && sizeof...(ons) == n_;
  }

  // What: append one row (re-sorts; prefer Build for the one-time setup).
  // Low-level: slot copy plus insertion sort; no verbs.
  // Cost: O(n^2), n <= 32; no allocation, no locks.
  // Thread: build thread (usually OnLoad).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n^2), n <= 32; no allocation, no locks.
  // Source: —
  // Since: —
  bool Add(const Sub &s) noexcept {
    if (n_ >= kMaxSubs)
      return false;
    subs_[n_] = s;
    drops_[n_] = 0;
    ++n_;
    detail::onhook::SortSubs(subs_, drops_, n_);
    return true;
  }

  // What: route every event newer than cursor (advances it past everything
  // delivered, like events::Listen). Returns the handler-call count.
  // Low-level: one Events_CopyGameExSince drain plus one linear pass per
  // subscription; side checks read teams, handlers run inline.
  // Cost: O(subs x batch); no heap (stack batch buffers); no locks.
  // Thread: game thread, any tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, any tick phase that may read entities.
  // Price: Cheap — O(subs x batch); no heap (stack batch buffers); no locks.
  // Source: —
  // Since: —
  size_t Poll(uint64_t &cursor) {
    GameEventExAbi buf[kGameEventExRingCap]{};
    const size_t m =
        events::ListenSince(std::span<GameEventExAbi>(buf), cursor);
    size_t calls = 0;
    // Batch/Merge scratch: one 8-byte event slot per ring entry. On pins
    // every Ev to a single pointer (static_assert in On), so untyped slots
    // carry any Ev with 8-byte alignment.
    alignas(8) uint64_t slots[kGameEventExRingCap]{};
    uint8_t idx[kGameEventExRingCap]{};
    for (size_t s = 0; s < n_; ++s) {
      const Sub &sub = subs_[s];
      // Unbound rows (default-built Sub, never erased from a bound On)
      // must not dereference a null instance.
      if (sub.self == nullptr)
        continue;
      size_t matched = 0;
      for (size_t i = 0; i < m; ++i) {
        events::GameEventView v(&buf[i]);
        if (v.Id() != sub.id)
          continue;
        if (!detail::onhook::SideMatches(sub.side, v.Entity()))
          continue;
        if (sub.match != nullptr && !sub.match(sub.pred_ctx, v))
          continue;
        idx[matched++] = static_cast<uint8_t>(i);
      }
      if (matched == 0)
        continue;
      switch (sub.kind) {
      case PolicyKind::All:
        for (size_t k = 0; k < matched; ++k) {
          sub.invoke(sub.self, events::GameEventView(&buf[idx[k]]));
          ++calls;
        }
        break;
      case PolicyKind::Latest:
        sub.invoke(sub.self,
                   events::GameEventView(&buf[idx[matched - 1]]));
        ++calls;
        break;
      case PolicyKind::Up: {
        const size_t done =
            matched < sub.up_cap ? matched : sub.up_cap;
        for (size_t k = 0; k < done; ++k) {
          sub.invoke(sub.self, events::GameEventView(&buf[idx[k]]));
          ++calls;
        }
        drops_[s] += matched - done;
        break;
      }
      case PolicyKind::Merge: {
        sub.make_ev(events::GameEventView(&buf[idx[0]]), slots);
        for (size_t k = 1; k < matched; ++k)
          sub.merge_step(sub.merge_ctx, slots,
                         events::GameEventView(&buf[idx[k]]), slots);
        sub.invoke_ev(sub.self, slots);
        ++calls;
        break;
      }
      case PolicyKind::Coalesce: {
        // Latest match per entity, delivered in order of that last match.
        uint8_t picked[kGameEventExRingCap]{};
        size_t picked_n = 0;
        for (size_t k = matched; k > 0; --k) {
          const uint8_t slot = idx[k - 1];
          const Handle ent = events::GameEventView(&buf[slot]).Entity();
          bool seen = false;
          for (size_t j = 0; j < picked_n; ++j) {
            if (events::GameEventView(&buf[picked[j]]).Entity() == ent) {
              seen = true;
              break;
            }
          }
          if (!seen)
            picked[picked_n++] = slot;
        }
        for (size_t k = picked_n; k > 0; --k) {
          sub.invoke(sub.self,
                     events::GameEventView(&buf[picked[k - 1]]));
          ++calls;
        }
        break;
      }
      case PolicyKind::Batch: {
        const size_t n =
            matched < kGameEventExRingCap ? matched : kGameEventExRingCap;
        for (size_t k = 0; k < n; ++k)
          sub.make_ev(events::GameEventView(&buf[idx[k]]), &slots[k]);
        drops_[s] += matched - n;
        sub.invoke_batch(sub.self, slots, n);
        ++calls;
        break;
      }
      }
    }
    return calls;
  }

  // What: installed row count.
  // Low-level: member read; no verbs.
  // Cost: none.
  // Thread: any thread (reads instance memory only).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  size_t Size() const noexcept { return n_; }

  // What: drops counted for row i (Up overflow and Batch overflow; Latest
  // and Merge skips are delivery, not drops, and are not counted).
  // Low-level: member read; no verbs.
  // Cost: none.
  // Thread: any thread (reads instance memory only).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: none.
  // Source: —
  // Since: —
  uint64_t Drops(size_t i) const noexcept {
    return i < n_ ? drops_[i] : 0;
  }

private:
  Sub subs_[kMaxSubs]{};
  uint64_t drops_[kMaxSubs]{};
  size_t n_ = 0;
};

} // namespace dota
