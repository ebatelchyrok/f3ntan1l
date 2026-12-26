#pragma once

// SAM-197 [plan v3 V3-1, A-22]: one query engine for the live world, snapshots
// and branches: g.Heroes()/Units()/Creeps()/Items()/Runes() (plus Snap*/Sim*
// variants) with a single operator set (Enemy/Ally/Alive/Visible/InRadius/
// InCone/Where/OrderBy/Take/First/Closest/Count/Any), typed results
// (Live<T>/Snap<T>/Sim<T>/values) and column expressions
// (Where(Hp() < 200_hp)) over snapshot SoA lanes.
//
// Execution: fused filters (team/alive/illusion/radius) collapse into one
// FilterSpec; pending column predicates (Where(Hp()/MaxHp()/Mana() ...))
// intersect into fused lane ranges. The materializing pass runs as one
// simd::SnapshotFilterRows fast window (Cap + 1 rows: host AVX2/SSE2 verb,
// else grid, else SSE2 — the SAM-124 path from query_bench); past truncation
// it walks every row with the same predicate instead, so kind (creeps),
// branch rejections and lane ranges see the full set. Cap overflow counts
// accepted rows only. Scalar tails (Visible/Cone/CastableBy/ad-hoc Where,
// Where(.. != ..) over a lane) run over the small candidate set.
// No intermediate allocations: results live in a fixed caller-side array
// (same Cap contract as UnitStream: overflow sets Overflowed(), never silent).
// Live queries stay lazy (the fused pass runs once, at the first terminal or
// scalar step, against the tick the chain was built in — tick-local, like
// Now); Snap/Sim queries own their bytes and materialize at build, so a built
// Snap query is safe to move to a worker. Snap rows freeze from the bound
// view (never re-scan the live world). Items/runes have no SoA lanes (engine
// fact): Items()/SnapItems()/SnapRunes() verb-fetch eagerly on the game
// thread and filter scalar-only. Creeps have no creep lane either:
// SnapCreeps()/SimCreeps() probe the live world per candidate at build (game
// thread); the built pins are worker-safe.
//
// Zero-Hardcode, Dual-Backend, COFF-pure (AGENTS.md sections 2-3): handles,
// typed enum ids and fn::Option only; no exceptions/RTTI/STL allocators, no
// statics, everything noexcept. No macros (AGENTS.md section 5).

#include "dota/columns.hpp"
#include "dota/entities.hpp"
#include "dota/live.hpp"
#include "dota/simd_soa.hpp"
#include "dota/snapshot.hpp"
#include "dota/types.hpp"
#include "dota/value_kinds.hpp"
#include "dota/world_objects.hpp"
#include "fn/crt.hpp"
#include "fn/option.hpp"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <utility>

namespace dota::q {

// Scalar snapshot lanes with column-expression predicates (Hp/MaxHp/Mana are
// float lanes; Armor is verb-backed and has no lane; Team/Pos/Flags/Id are
// covered by EnemyOf/InRadius/frozen reads, not scalar predicates).
template <auto Member> struct ColTag {
  static constexpr auto kMember = Member;
};

// What: column tag for Hp() expressions (Where(Hp() < 200_hp)).
// Low-level: pure tag, no codegen.
// Cost: zero (compile time).
// Thread: any (compile time).
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (compile time).
// Source: —
// Since: —
inline constexpr ColTag<&Unit::Hp> Hp() noexcept { return {}; }
// What: column tag for MaxHp() expressions.
// Low-level: pure tag, no codegen.
// Cost: zero (compile time).
// Thread: any (compile time).
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (compile time).
// Source: —
// Since: —
inline constexpr ColTag<&Unit::MaxHp> MaxHp() noexcept { return {}; }
// What: column tag for Mana() expressions.
// Low-level: pure tag, no codegen.
// Cost: zero (compile time).
// Thread: any (compile time).
// Unit: Mana (тип возврата)
// Thread level: Any
// Phase: —
// Price: zero (compile time).
// Source: —
// Since: —
inline constexpr ColTag<&Unit::Mana> Mana() noexcept { return {}; }
// What: column tag for Armor(); Armor has no snapshot lane, so Where(Armor()
// ...) is rejected with [SAM197-E02] (verb-backed field, game thread only).
// Low-level: pure tag, no codegen.
// Cost: zero (compile time).
// Thread: any (compile time).
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (compile time).
// Source: —
// Since: —
inline constexpr ColTag<&Unit::Armor> Armor() noexcept { return {}; }

enum class Cmp : uint8_t { Lt, Le, Gt, Ge, Eq, Ne };

// Column predicate: comparison of one scalar lane against a threshold.
// Built only through the ColTag comparison operators below.
template <auto Member> struct ColPred {
  Cmp cmp = Cmp::Lt;
  float threshold = 0.0f;
};

namespace detail {

constexpr float ColScore(float v) noexcept { return v; }
constexpr float ColScore(double v) noexcept { return static_cast<float>(v); }
constexpr float ColScore(int v) noexcept { return static_cast<float>(v); }
constexpr float ColScore(unsigned int v) noexcept { return static_cast<float>(v); }
// Catch-all for wider arithmetic (int64/size_t/...): one template beats the
// per-width overload set, so no platform-driven ambiguity (MSVC: size_t is
// ull, Linux: ul). Narrowing to float matches the fused lane compare either
// way; veto non-arithmetic at the operator constraint, not here.
template <typename V>
  requires (std::is_arithmetic_v<std::remove_cvref_t<V>>)
constexpr float ColScore(V v) noexcept {
  return static_cast<float>(v);
}
constexpr float ColScore(Health v) noexcept {
  return static_cast<float>(v.value);
}
constexpr float ColScore(::dota::Mana v) noexcept { return v.value; }
constexpr float ColScore(Distance v) noexcept { return v.units; }

template <typename V>
concept ColScoreValue =
    std::is_arithmetic_v<std::remove_cvref_t<V>> ||
    std::is_same_v<std::remove_cvref_t<V>, Health> ||
    std::is_same_v<std::remove_cvref_t<V>, ::dota::Mana> ||
    std::is_same_v<std::remove_cvref_t<V>, Distance>;

template <auto Member, typename V>
constexpr ColPred<Member> MakePred(Cmp cmp, V v) noexcept {
  return ColPred<Member>{cmp, ColScore(v)};
}

// What: type-safe NTTP member identity (pointers to member functions with
// different return types, e.g. Health Unit::Hp vs Mana Unit::Mana, are not
// comparable with ==; MSVC rejects the conversion with C2446).
// Low-level: type check first, value comparison only on the same type
// (the discarded if constexpr branch is never instantiated).
// Cost: zero (compile time).
// Thread: any (compile time).
template <auto A, auto B> constexpr bool MembersEqual() noexcept {
  if constexpr (!std::is_same_v<decltype(A), decltype(B)>) {
    return false;
  } else {
    return A == B;
  }
}

} // namespace detail

template <auto Member, typename V>
  requires detail::ColScoreValue<V>
constexpr ColPred<Member> operator<(ColTag<Member>, V v) noexcept {
  return detail::MakePred<Member>(Cmp::Lt, v);
}
template <auto Member, typename V>
  requires detail::ColScoreValue<V>
constexpr ColPred<Member> operator<=(ColTag<Member>, V v) noexcept {
  return detail::MakePred<Member>(Cmp::Le, v);
}
template <auto Member, typename V>
  requires detail::ColScoreValue<V>
constexpr ColPred<Member> operator>(ColTag<Member>, V v) noexcept {
  return detail::MakePred<Member>(Cmp::Gt, v);
}
template <auto Member, typename V>
  requires detail::ColScoreValue<V>
constexpr ColPred<Member> operator>=(ColTag<Member>, V v) noexcept {
  return detail::MakePred<Member>(Cmp::Ge, v);
}
template <auto Member, typename V>
  requires detail::ColScoreValue<V>
constexpr ColPred<Member> operator==(ColTag<Member>, V v) noexcept {
  return detail::MakePred<Member>(Cmp::Eq, v);
}
template <auto Member, typename V>
  requires detail::ColScoreValue<V>
constexpr ColPred<Member> operator!=(ColTag<Member>, V v) noexcept {
  return detail::MakePred<Member>(Cmp::Ne, v);
}

// Kind filter applied at materialization: heroes arrive as a fused flag,
// creeps need a scalar class check (the snapshot carries no class column).
enum class Kind : uint8_t { Any, Creep };

// Fused range over one scalar snapshot lane (Hp/MaxHp/Mana). Consecutive
// Where(ColPred) over the same lane intersect while the query stays pending,
// so the materializing pass reads the lane once and never probes. Ne is not
// a range and never fuses (scalar tail only).
struct LaneRange {
  bool has_min = false;
  float min = 0.0f;
  bool min_incl = true;
  bool has_max = false;
  float max = 0.0f;
  bool max_incl = true;

  // What: intersects one comparison into the range (Eq collapses to a point,
  // NaN threshold matches nothing — same as every probe comparison).
  // Low-level: float compares, no verbs.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  void Intersect(Cmp cmp, float t) noexcept {
    if (t != t) { // NaN threshold: empty range (min > max matches nothing)
      has_min = has_max = true;
      min = 1.0f;
      max = 0.0f;
      min_incl = max_incl = true;
      return;
    }
    switch (cmp) {
    case Cmp::Lt:
      if (!has_max || t < max) {
        has_max = true;
        max = t;
        max_incl = false;
      } else if (t == max) {
        max_incl = false;
      }
      break;
    case Cmp::Le:
      if (!has_max || t < max) {
        has_max = true;
        max = t;
        max_incl = true;
      }
      break;
    case Cmp::Gt:
      if (!has_min || t > min) {
        has_min = true;
        min = t;
        min_incl = false;
      } else if (t == min) {
        min_incl = false;
      }
      break;
    case Cmp::Ge:
      if (!has_min || t > min) {
        has_min = true;
        min = t;
        min_incl = true;
      }
      break;
    case Cmp::Eq:
      // Intersects the point with the accumulated range (scalar-tail order
      // independence: Where(Hp()>100).Where(Hp()==50) is empty, like two
      // MatchCol passes; a repeated Eq with another value stays empty, and
      // an Eq after a NaN-poisoned range cannot resurrect it).
      if (Active() && !Matches(t)) {
        has_min = has_max = true;
        min = 1.0f;
        max = 0.0f;
        min_incl = max_incl = true;
        break;
      }
      has_min = has_max = true;
      min = max = t;
      min_incl = max_incl = true;
      break;
    case Cmp::Ne:
      break; // not a range: Ne never fuses (scalar tail only)
    }
  }

  // What: tests one lane value (NaN lane never matches: every lane compare
  // with NaN is false, same as the probe tail).
  // Low-level: float compares, no verbs.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  bool Matches(float v) const noexcept {
    if (v != v)
      return false;
    if (has_min && (v < min || (!min_incl && v == min)))
      return false;
    if (has_max && (v > max || (!max_incl && v == max)))
      return false;
    return true;
  }

  // What: true when the range constrains the lane (any bound set).
  // Low-level: flag read, no verbs.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  constexpr bool Active() const noexcept { return has_min || has_max; }
};

template <typename E, size_t Cap> class Query; // defined below; fetch helpers fill it

namespace detail {

// What: borrowed live SoA view, or empty when the host serves none.
// Low-level: World_GetSoAView verb, no allocation.
// Cost: one verb; no locks.
// Thread: game thread in the read phase (borrowed lanes).
inline SoAEntityView LiveView() noexcept {
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->World_GetSoAView)
    return SoAEntityView{};
  return ::dota::detail::g_Api->World_GetSoAView();
}

// What: local hero handle for Enemy()/Ally().
// Low-level: Heroes_GetLocal verb, no allocation.
// Cost: one verb; no locks.
// Thread: game thread.
inline CHero LocalHero() noexcept {
  return ::dota::detail::g_Api ? CHero(::dota::detail::g_Api->Heroes_GetLocal())
                               : CHero{};
}

// What: verb-fetched object list into a query (SAM-216 replacement for the
// deleted World::Trees/Runes/Wards detail_q fetch: same body, Query target).
// Low-level: one caller-side array verb + one pass.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
template <typename WrapT, typename AbiT, size_t Cap, typename FnT>
inline void FetchAbi(Query<WrapT, Cap> &q, FnT fn) noexcept {
  if (!fn)
    return;
  AbiT raw[Cap]{};
  size_t n = fn(raw, Cap);
  if (n > Cap)
    n = Cap;
  for (size_t i = 0; i < n; ++i)
    q.Push(WrapT(raw[i]));
}

// What: map-objective units by schema class (SAM-216 replacement for the
// deleted World::Watchers/LotusPools/WisdomShrines/TwinGates/Tormentors).
// Low-level: World_GetMapObjectives, else Schema_FindEntitiesByClass fallback.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
template <typename ObjT, size_t Cap>
inline void FetchMapUnits(UnitClassId class_id,
                          Query<ObjT, Cap> &q) noexcept {
  if (!::dota::detail::g_Api)
    return;
  Handle buf[Cap]{};
  size_t n = 0;
  if (::dota::detail::g_Api->World_GetMapObjectives) {
    n = ::dota::detail::g_Api->World_GetMapObjectives(
        static_cast<Hash32>(class_id), buf, Cap);
  } else if (::dota::detail::g_Api->Schema_FindEntitiesByClass) {
    static constexpr Hash32 kClientMod = Hash("client");
    n = ::dota::detail::g_Api->Schema_FindEntitiesByClass(
        kClientMod, static_cast<Hash32>(class_id),
        std::span<Handle>(buf, Cap));
  }
  if (n > Cap)
    n = Cap;
  for (size_t i = 0; i < n; ++i)
    q.Push(ObjT(buf[i]));
}

// Element traits: every query element exposes a handle key except Sim<T>
// (branch-pinned: all scalar reads go through Frozen(branch)). World-object
// values (SAM-216 replacements for the deleted World::Trees/Wards/... lists)
// key by their stored handle the same way.
template <typename E> struct ElemKey {
  static_assert(!sizeof(E),
                "[SAM197-E05] q::Query elements are Live/Snap over "
                "CHero/CNPC/CRune, Sim over the same, CPhysicalItem values, "
                "or world-object values (CTree/CWard/CThinker/CWatcher/ "
                "CLotusPool/CWisdomShrine/CTwinGate/CTormentor/CRune).");
};
template <> struct ElemKey<CTree> {
  static Handle Of(const CTree &e) noexcept { return e.Id(); }
};
template <> struct ElemKey<CWard> {
  static Handle Of(const CWard &e) noexcept { return e.Id(); }
};
template <> struct ElemKey<CThinker> {
  static Handle Of(const CThinker &e) noexcept { return e.Id(); }
};
template <> struct ElemKey<CWatcher> {
  static Handle Of(const CWatcher &e) noexcept { return e.Id(); }
};
template <> struct ElemKey<CLotusPool> {
  static Handle Of(const CLotusPool &e) noexcept { return e.Id(); }
};
template <> struct ElemKey<CRune> {
  static Handle Of(const CRune &e) noexcept { return e.Id(); }
};
template <> struct ElemKey<CWisdomShrine> {
  static Handle Of(const CWisdomShrine &e) noexcept { return e.Id(); }
};
template <> struct ElemKey<CTwinGate> {
  static Handle Of(const CTwinGate &e) noexcept { return e.Id(); }
};
template <> struct ElemKey<CTormentor> {
  static Handle Of(const CTormentor &e) noexcept { return e.Id(); }
};
template <typename T> struct ElemKey<Live<T>> {
  static Handle Of(const Live<T> &e) noexcept { return e.Id(); }
};
template <typename T> struct ElemKey<Snap<T>> {
  static Handle Of(const Snap<T> &e) noexcept { return e.Live().Id(); }
};
template <typename E> struct IsLiveElem : std::false_type {};
template <typename T> struct IsLiveElem<Live<T>> : std::true_type {};
template <typename E> struct IsSnapElem : std::false_type {};
template <typename T> struct IsSnapElem<Snap<T>> : std::true_type {};
template <typename E> struct IsSimElem : std::false_type {};
template <typename T> struct IsSimElem<Sim<T>> : std::true_type {};

template <typename E> struct LiveTarget {
  using type = void;
};
template <typename T> struct LiveTarget<Live<T>> {
  using type = T;
};

// Cast target extraction: units only (abilities never target runes/items;
// a non-unit query is rejected with a hint instead of filtering silently).
template <typename T>
CNPC ToCastTarget(const Live<T> &e, const Branch &) noexcept {
  static_assert(std::is_base_of_v<CNPC, T>,
                "[SAM197-E04] q::CastableBy targets units (CHero/CNPC): "
                "this query holds runes or items, which abilities cannot "
                "target. Run the filter over g.Heroes()/Units()/Creeps().");
  return CNPC(e.Id());
}
template <typename T>
CNPC ToCastTarget(const Snap<T> &e, const Branch &) noexcept {
  static_assert(std::is_base_of_v<CNPC, T>,
                "[SAM197-E04] q::CastableBy targets units (CHero/CNPC): "
                "this query holds runes or items, which abilities cannot "
                "target. Run the filter over g.Heroes()/Units()/Creeps().");
  return CNPC(e.Live().Id());
}
template <typename T>
CNPC ToCastTarget(const Sim<T> &e, const Branch &b) noexcept {
  static_assert(std::is_base_of_v<CNPC, T>,
                "[SAM197-E04] q::CastableBy targets units (CHero/CNPC): "
                "this query holds runes or items, which abilities cannot "
                "target. Run the filter over g.Heroes()/Units()/Creeps().");
  return CNPC(e.Value(b).Id());
}
// Template (not an overload on CPhysicalItem) so the hint fires only when a
// CastableBy chain actually instantiates it — never at header parse time.
template <typename X>
CNPC ToCastTarget(const X &, const Branch &) noexcept {
  static_assert(!sizeof(X),
                "[SAM197-E04] q::CastableBy targets units (CHero/CNPC): "
                "dropped items cannot be ability targets. Run the filter "
                "over g.Heroes()/Units()/Creeps().");
  return CNPC{};
}

} // namespace detail

// Fused single-pass query over snapshot SoA columns with typed results.
// E is Live<T> (live world), Snap<T> (pinned snapshot), Sim<T> (branch) or
// CPhysicalItem (dropped-item values, which are not HandleEntity and never
// enter Live/Snap/Sim). Overflow caps at Cap and sets Overflowed().
template <typename E, size_t Cap> class Query {
  static_assert(Cap > 0, "[SAM197-E10] q::Query needs Cap > 0");

  // Mutable: terminals and iteration are const (like UnitStream) while live
  // queries materialize lazily on first use.
  mutable std::array<E, Cap> items_{};
  mutable size_t count_ = 0;
  mutable bool overflowed_ = false;
  // Lazy fused state (live/SoA entries): the fused pass runs once at the
  // first scalar step or terminal. Snap/Sim/verb entries materialize at
  // build and never set pending_.
  SoAEntityView view_{};
  FilterSpec spec_{};
  Kind kind_ = Kind::Any;
  const SpatialGrid *grid_ = nullptr;
  Branch branch_{};
  // Fused lane ranges (Where(Hp()/MaxHp()/Mana() ...) while pending): read
  // from the bound view lanes inside the materializing pass, never probed.
  LaneRange lane_hp_{};
  LaneRange lane_maxhp_{};
  LaneRange lane_mana_{};
  // Snapshot tick the rows were borrowed from (Snap queries only): pins are
  // frozen from view_ rows, so the live clock is never re-read.
  uint32_t epoch_ = 0;
  bool has_epoch_ = false;
  mutable bool pending_ = false;

  // What: builds one result element from a fused SoA row (index, not just
  // handle: Snap/Sim freeze the bound view row, so a query built from an
  // older tick keeps that tick's bytes on any thread — no per-element live
  // rescan, unlike Branch::Of).
  // Low-level: Live wraps the handle, Snap pins the view row + query epoch,
  // Sim enters through Branch::OfFrozen with the same row (skipped when the
  // branch rejects it).
  // Cost: one pin per row; no allocation.
  // Thread: game thread for Live pins; any thread holding the view for Snap;
  // worker pool inside the branch for Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one pin per row; no allocation.
  // Source: —
  // Since: —
  bool EmitOne(E &out, Handle h, size_t row) const noexcept {
    if constexpr (std::is_same_v<E, CPhysicalItem>) {
      (void)row;
      return false; // items never come from SoA rows (no item lanes)
    } else if constexpr (std::is_same_v<E, Live<CHero>>) {
      out = Live<CHero>(h);
      return true;
    } else if constexpr (std::is_same_v<E, Live<CNPC>>) {
      out = Live<CNPC>(h);
      return true;
    } else if constexpr (std::is_same_v<E, Live<CRune>>) {
      out = Live<CRune>(h);
      return true;
    } else if constexpr (std::is_same_v<E, Snap<CHero>>) {
      out = PinSnapRow(CHero(h), FreezeRowAt(view_, row, h), epoch_,
                       has_epoch_);
      return true;
    } else if constexpr (std::is_same_v<E, Snap<CNPC>>) {
      out = PinSnapRow(CNPC(h), FreezeRowAt(view_, row, h), epoch_,
                       has_epoch_);
      return true;
    } else if constexpr (std::is_same_v<E, Snap<CRune>>) {
      out = PinSnapRow(CRune(h), FreezeRowAt(view_, row, h), epoch_,
                       has_epoch_);
      return true;
    } else if constexpr (std::is_same_v<E, Sim<CHero>>) {
      auto o =
          branch_.OfFrozen(Live<CHero>(h), FreezeRowAt(view_, row, h));
      if (!o.HasValue())
        return false;
      out = *o;
      return true;
    } else if constexpr (std::is_same_v<E, Sim<CNPC>>) {
      auto o =
          branch_.OfFrozen(Live<CNPC>(h), FreezeRowAt(view_, row, h));
      if (!o.HasValue())
        return false;
      out = *o;
      return true;
    } else if constexpr (std::is_same_v<E, Sim<CRune>>) {
      auto o =
          branch_.OfFrozen(Live<CRune>(h), FreezeRowAt(view_, row, h));
      if (!o.HasValue())
        return false;
      out = *o;
      return true;
    } else if constexpr (std::is_same_v<E, CTree> || std::is_same_v<E, CWard> ||
                         std::is_same_v<E, CThinker> ||
                         std::is_same_v<E, CWatcher> ||
                         std::is_same_v<E, CLotusPool> ||
                         std::is_same_v<E, CWisdomShrine> ||
                         std::is_same_v<E, CTwinGate> ||
                         std::is_same_v<E, CTormentor> ||
                         std::is_same_v<E, CRune>) {
      // SAM-216 verb-backed world values never come from SoA rows (same rule
      // as items): factories Push eagerly, the fused pass stays empty.
      (void)out;
      (void)h;
      (void)row;
      return false;
    } else {
      static_assert(!sizeof(E),
                    "[SAM197-E10] q::Query supports Live/Snap/Sim over "
                    "CHero/CNPC/CRune, CPhysicalItem values and world-object "
                    "values only.");
      return false;
    }
  }

  // What: one fused spec test for an absolute row — the same predicate
  // simd::SnapshotFilterRows applies (radius + team + flags), so the slow
  // path below stays bit-identical to the fast window (mirrors
  // simd::FilterRowsScalar row-for-row).
  // Low-level: scalar lane compares, no verbs.
  // Cost: O(1); no allocation.
  // Thread: any thread holding the view.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  static bool RowMatches(const SoAEntityView &v, const FilterSpec &s,
                         size_t i) noexcept {
    if (s.has_radius) {
      const float dx = v.positions[i].x - s.center_x;
      const float dy = v.positions[i].y - s.center_y;
      if ((dx * dx + dy * dy) > (s.radius * s.radius))
        return false;
    }
    if (!simd::detail_simd::TeamMatchesRow(v.teams, i, s))
      return false;
    if (!simd::detail_simd::FlagsMatchRow(v.flags, i, s))
      return false;
    return true;
  }

  // What: one fused lane test for an absolute row (Hp/MaxHp/Mana ranges from
  // pending Where(ColPred); a missing lane matches nothing — the same rule
  // as a missing flags column).
  // Low-level: lane reads + LaneRange compares, no verbs.
  // Cost: O(1); no allocation.
  // Thread: any thread holding the view.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  bool LaneMatchesRow(size_t i) const noexcept {
    if (lane_hp_.Active() &&
        (view_.healths == nullptr || !lane_hp_.Matches(view_.healths[i])))
      return false;
    if (lane_maxhp_.Active() &&
        (view_.max_healths == nullptr ||
         !lane_maxhp_.Matches(view_.max_healths[i])))
      return false;
    if (lane_mana_.Active() &&
        (view_.manas == nullptr || !lane_mana_.Matches(view_.manas[i])))
      return false;
    return true;
  }

  // What: shared accept-tail for one absolute row: kind check, fused lane
  // check, element build, Cap accounting. True = accepted (counts toward Cap,
  // whether stored or overflowing).
  // Low-level: scalar checks + EmitOne, no verbs beyond kind/Branch pins.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live rows; any thread holding the view for Snap;
  // worker pool inside the branch for Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  bool EmitRow(size_t i) const noexcept {
    const Handle h = view_.handles[i];
    if (!h.IsValid())
      return false;
    if (kind_ == Kind::Creep && !CNPC(h).IsCreep())
      return false;
    if (!LaneMatchesRow(i))
      return false;
    E e{};
    if (!EmitOne(e, h, i))
      return false;
    if (count_ < Cap)
      items_[count_++] = e;
    else
      overflowed_ = true;
    return true;
  }

  // What: runs the fused pass (or no-op when already materialized). The fast
  // window asks simd::SnapshotFilterRows for Cap + 1 rows: while nothing is
  // truncated every match fits, post-filters only shrink it, and Cap overflow
  // is impossible. Past truncation the pass walks every row instead, so kind
  // (creeps), branch rejections and lane ranges see the full set; overflow
  // counts accepted rows only and the walk stops at the first excess row.
  // Low-level: fast window (host verb else grid else SSE2) or one scalar row
  // loop with the same predicate; no allocation.
  // Cost: one pass over columns + EmitRow per match; no allocation.
  // Thread: game thread for live views; any thread holding a valid view.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one pass over columns + EmitRow per match; no allocation.
  // Source: —
  // Since: —
  void Materialize() const noexcept {
    if (!pending_)
      return;
    pending_ = false;
    if (view_.count == 0 || view_.handles == nullptr)
      return;
    if (!simd::detail_simd::SpecNeedsColumns(view_, spec_))
      return;
    uint32_t rows[Cap + 1]{};
    const size_t n =
        simd::SnapshotFilterRows(view_, spec_, rows, Cap + 1, grid_);
    if (n <= Cap) {
      for (size_t k = 0; k < n; ++k)
        EmitRow(rows[k]);
      return;
    }
    size_t accepted = 0;
    for (size_t i = 0; i < view_.count; ++i) {
      if (!RowMatches(view_, spec_, i))
        continue;
      if (EmitRow(i) && ++accepted > Cap)
        break;
    }
  }

  // What: element team (probe for Live, frozen bytes for Snap/Sim, entity
  // handle for dropped items).
  // Low-level: Team verb or frozen read, no allocation.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  static Enum::TeamNum TeamOf(const E &e, const Branch &b) noexcept {
    if constexpr (std::is_same_v<E, CPhysicalItem>) {
      return e.Entity().Team();
    } else if constexpr (std::is_same_v<E, Snap<CHero>> ||
                         std::is_same_v<E, Snap<CNPC>> ||
                         std::is_same_v<E, Snap<CRune>>) {
      return static_cast<Enum::TeamNum>(e.Frozen().Team());
    } else if constexpr (std::is_same_v<E, Sim<CHero>> ||
                         std::is_same_v<E, Sim<CNPC>> ||
                         std::is_same_v<E, Sim<CRune>>) {
      return static_cast<Enum::TeamNum>(e.Frozen(b).Team());
    } else {
      return CEntity(detail::ElemKey<E>::Of(e)).Team();
    }
  }

  // What: element liveness (probe for Live, frozen bit for Snap/Sim).
  // Low-level: IsAlive verb or frozen kFlagAlive read, no allocation.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  static bool AliveOf(const E &e, const Branch &b) noexcept {
    if constexpr (std::is_same_v<E, CPhysicalItem>) {
      return e.Entity().IsAlive();
    } else if constexpr (std::is_same_v<E, Snap<CHero>> ||
                         std::is_same_v<E, Snap<CNPC>> ||
                         std::is_same_v<E, Snap<CRune>>) {
      return e.Frozen().Alive();
    } else if constexpr (std::is_same_v<E, Sim<CHero>> ||
                         std::is_same_v<E, Sim<CNPC>> ||
                         std::is_same_v<E, Sim<CRune>>) {
      return e.Frozen(b).Alive();
    } else {
      return CEntity(detail::ElemKey<E>::Of(e)).IsAlive();
    }
  }

  // What: element dormancy (probe for Live, frozen bit for Snap/Sim).
  // Low-level: IsDormant verb or frozen kFlagDormant read, no allocation.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  static bool DormantOf(const E &e, const Branch &b) noexcept {
    if constexpr (std::is_same_v<E, CPhysicalItem>) {
      return e.Entity().IsDormant();
    } else if constexpr (std::is_same_v<E, Snap<CHero>> ||
                         std::is_same_v<E, Snap<CNPC>> ||
                         std::is_same_v<E, Snap<CRune>>) {
      return (e.Frozen().Flags() & SoAEntityView::kFlagDormant) != 0u;
    } else if constexpr (std::is_same_v<E, Sim<CHero>> ||
                         std::is_same_v<E, Sim<CNPC>> ||
                         std::is_same_v<E, Sim<CRune>>) {
      return (e.Frozen(b).Flags() & SoAEntityView::kFlagDormant) != 0u;
    } else {
      return CEntity(detail::ElemKey<E>::Of(e)).IsDormant();
    }
  }

  // What: element position (probe for Live, frozen bytes for Snap/Sim, the
  // stored position for dropped items).
  // Low-level: Pos verb or frozen read, no allocation.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  static Vec3 PosOf(const E &e, const Branch &b) noexcept {
    if constexpr (std::is_same_v<E, CPhysicalItem>) {
      return e.Pos();
    } else if constexpr (std::is_same_v<E, CTree> || std::is_same_v<E, CWard> ||
                         std::is_same_v<E, CThinker> ||
                         std::is_same_v<E, CRune>) {
      return e.Pos(); // verb payload, not a probe (ObjectStream parity)
    } else if constexpr (std::is_same_v<E, Snap<CHero>> ||
                         std::is_same_v<E, Snap<CNPC>> ||
                         std::is_same_v<E, Snap<CRune>>) {
      return e.Frozen().Pos();
    } else if constexpr (std::is_same_v<E, Sim<CHero>> ||
                         std::is_same_v<E, Sim<CNPC>> ||
                         std::is_same_v<E, Sim<CRune>>) {
      return e.Frozen(b).Pos();
    } else {
      return CEntity(detail::ElemKey<E>::Of(e)).Pos().ValueOr(Vec3{});
    }
  }

  // What: scalar tail over the materialized array (used once pending_ is false).
  // Low-level: in-place partition, no verbs.
  // Cost: O(n) over candidates; no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(n) over candidates; no allocation.
  // Source: —
  // Since: —
  template <typename Pred> void FilterScalar(Pred &&pred) noexcept {
    size_t write = 0;
    for (size_t i = 0; i < count_; ++i) {
      if (pred(items_[i]))
        items_[write++] = items_[i];
    }
    count_ = write;
  }

  // What: empties the query and drops the pending pass (empty by construction,
  // like UnitStream: a fused rerun would not be empty, so fusion ends here).
  // Low-level: count reset, no verbs.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  void ClearAll() noexcept {
    count_ = 0;
    pending_ = false;
  }

public:
  // What: empty query (no source, materialized).
  // Low-level: field init, no verbs.
  // Cost: zero; no allocation.
  // Thread: any.
  constexpr Query() noexcept = default;

  // What: fused team filter (enemies of a team); stays fused while pending.
  // Low-level: FilterSpec team fields, or a scalar team pass when fused.
  // Cost: O(1) while pending, O(n) after materialization; no allocation.
  // Thread: game thread for Live reads; any thread for Snap/Sim bytes.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) while pending, O(n) after materialization; no allocation.
  // Source: —
  // Since: —
  Query &EnemyOf(Enum::TeamNum my_team) noexcept {
    if (my_team == Enum::TeamNum::None) {
      ClearAll(); // mirrors UnitStream: no team means no enemies, not all
      return *this;
    }
    if (pending_ && spec_.team_mode != FilterSpec::kTeamAny) {
      // Second team filter is an intersection one FilterSpec cannot express:
      // scalar only, spec untouched (same rule as UnitStream).
      Materialize();
    }
    if (pending_) {
      spec_.team_mode = FilterSpec::kTeamNotEqual;
      spec_.team = static_cast<uint8_t>(my_team);
      spec_.exclude_none_team = true;
      return *this;
    }
    const Branch b = branch_;
    FilterScalar([my_team, b](const E &e) noexcept {
      const auto t = TeamOf(e, b);
      return t != my_team && t != Enum::TeamNum::None;
    });
    return *this;
  }

  // What: enemies of an entity (team read from the probe or frozen bytes).
  // Low-level: EnemyOf(team) above.
  // Cost: one team read + EnemyOf(team); no allocation.
  // Thread: game thread for Live observers; any thread for Snap observers.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one team read + EnemyOf(team); no allocation.
  // Source: —
  // Since: —
  Query &EnemyOf(CEntity me) noexcept { return EnemyOf(me.Team()); }

  // What: enemies of a Live handle.
  // Low-level: EnemyOf(team) above.
  // Cost: one team read + EnemyOf(team); no allocation.
  // Thread: game thread (Live probe reads the world).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one team read + EnemyOf(team); no allocation.
  // Source: —
  // Since: —
  template <typename T> Query &EnemyOf(const Live<T> &me) noexcept {
    return EnemyOf(CEntity(me.Id()).Team());
  }

  // What: enemies of a Snap pin (frozen team, worker-safe).
  // Low-level: EnemyOf(team) above.
  // Cost: one frozen read + EnemyOf(team); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one frozen read + EnemyOf(team); no allocation.
  // Source: —
  // Since: —
  template <typename T> Query &EnemyOf(const Snap<T> &me) noexcept {
    return EnemyOf(static_cast<Enum::TeamNum>(me.Frozen().Team()));
  }

  // What: enemies of the local hero (live world read: Live queries only —
  // a Snap query names its observer explicitly via EnemyOf(snap_hero), a Sim
  // query passes the team explicitly via EnemyOf(Frozen(b).Team())).
  // Low-level: EnemyOf(team) over Heroes_GetLocal.
  // Cost: one verb + EnemyOf(team); no allocation.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one verb + EnemyOf(team); no allocation.
  // Source: —
  // Since: —
  Query &Enemy() noexcept {
    static_assert(!detail::IsSnapElem<E>::value &&
                      !detail::IsSimElem<E>::value,
                  "[SAM197-E11] q::Enemy() reads the local hero from the "
                  "live world (game thread): on a Snap query pass the "
                  "observer explicitly — EnemyOf(snap_hero); on a Sim query "
                  "pass the team explicitly — EnemyOf(Frozen(b).Team()) — so "
                  "no live read hides in the operator chain.");
    return EnemyOf(detail::LocalHero());
  }

  // What: fused team filter (allies of a team); stays fused while pending.
  // Low-level: FilterSpec team fields, or a scalar team pass when fused.
  // Cost: O(1) while pending, O(n) after materialization; no allocation.
  // Thread: game thread for Live reads; any thread for Snap/Sim bytes.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) while pending, O(n) after materialization; no allocation.
  // Source: —
  // Since: —
  Query &AllyOf(Enum::TeamNum my_team) noexcept {
    if (my_team == Enum::TeamNum::None) {
      ClearAll();
      return *this;
    }
    if (pending_ && spec_.team_mode != FilterSpec::kTeamAny) {
      Materialize();
    }
    if (pending_) {
      spec_.team_mode = FilterSpec::kTeamEqual;
      spec_.team = static_cast<uint8_t>(my_team);
      return *this;
    }
    const Branch b = branch_;
    FilterScalar([my_team, b](const E &e) noexcept {
      return TeamOf(e, b) == my_team;
    });
    return *this;
  }

  // What: allies of an entity.
  // Low-level: AllyOf(team) above.
  // Cost: one team read + AllyOf(team); no allocation.
  // Thread: game thread for Live observers; any thread for Snap observers.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one team read + AllyOf(team); no allocation.
  // Source: —
  // Since: —
  Query &AllyOf(CEntity me) noexcept { return AllyOf(me.Team()); }

  // What: allies of a Live handle.
  // Low-level: AllyOf(team) above.
  // Cost: one team read + AllyOf(team); no allocation.
  // Thread: game thread (Live probe reads the world).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one team read + AllyOf(team); no allocation.
  // Source: —
  // Since: —
  template <typename T> Query &AllyOf(const Live<T> &me) noexcept {
    return AllyOf(CEntity(me.Id()).Team());
  }

  // What: allies of a Snap pin (frozen team, worker-safe).
  // Low-level: AllyOf(team) above.
  // Cost: one frozen read + AllyOf(team); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one frozen read + AllyOf(team); no allocation.
  // Source: —
  // Since: —
  template <typename T> Query &AllyOf(const Snap<T> &me) noexcept {
    return AllyOf(static_cast<Enum::TeamNum>(me.Frozen().Team()));
  }

  // What: allies of the local hero (live world read: Live queries only —
  // a Snap query names its observer explicitly via AllyOf(snap_hero), a Sim
  // query passes the team explicitly via AllyOf(Frozen(b).Team())).
  // Low-level: AllyOf(team) over Heroes_GetLocal.
  // Cost: one verb + AllyOf(team); no allocation.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one verb + AllyOf(team); no allocation.
  // Source: —
  // Since: —
  Query &Ally() noexcept {
    static_assert(!detail::IsSnapElem<E>::value &&
                      !detail::IsSimElem<E>::value,
                  "[SAM197-E11] q::Ally() reads the local hero from the "
                  "live world (game thread): on a Snap query pass the "
                  "observer explicitly — AllyOf(snap_hero); on a Sim query "
                  "pass the team explicitly — AllyOf(Frozen(b).Team()) — so "
                  "no live read hides in the operator chain.");
    return AllyOf(detail::LocalHero());
  }

  // What: fused alive filter; stays fused while pending.
  // Low-level: FilterSpec required kFlagAlive, or a scalar pass when fused.
  // Cost: O(1) while pending, O(n) after materialization; no allocation.
  // Thread: game thread for Live reads; any thread for Snap/Sim bytes.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) while pending, O(n) after materialization; no allocation.
  // Source: —
  // Since: —
  Query &Alive() noexcept {
    if (pending_) {
      spec_.required_flags |= SoAEntityView::kFlagAlive;
      return *this;
    }
    const Branch b = branch_;
    FilterScalar(
        [b](const E &e) noexcept { return AliveOf(e, b); });
    return *this;
  }

  // What: fused illusion filter; stays fused while pending.
  // Low-level: FilterSpec forbidden kFlagIllusion, or a scalar flags pass.
  // Cost: O(1) while pending, O(n) after materialization; no allocation.
  // Thread: game thread for Live reads; any thread for Snap/Sim bytes.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) while pending, O(n) after materialization; no allocation.
  // Source: —
  // Since: —
  Query &ExcludeIllusions() noexcept {
    if (pending_) {
      spec_.forbidden_flags |= SoAEntityView::kFlagIllusion;
      return *this;
    }
    const Branch b = branch_;
    FilterScalar([b](const E &e) noexcept {
      if constexpr (std::is_same_v<E, CPhysicalItem>) {
        return true; // items have no illusion concept
      } else if constexpr (std::is_same_v<E, Snap<CHero>> ||
                           std::is_same_v<E, Snap<CNPC>> ||
                           std::is_same_v<E, Snap<CRune>>) {
        return (e.Frozen().Flags() & SoAEntityView::kFlagIllusion) == 0u;
      } else if constexpr (std::is_same_v<E, Sim<CHero>> ||
                           std::is_same_v<E, Sim<CNPC>> ||
                           std::is_same_v<E, Sim<CRune>>) {
        return (e.Frozen(b).Flags() & SoAEntityView::kFlagIllusion) == 0u;
      } else {
        return !CNPC(detail::ElemKey<E>::Of(e)).IsIllusion();
      }
    });
    return *this;
  }

  // What: fused radius filter around a point; stays fused while pending.
  // Low-level: FilterSpec circle, or a scalar 2D-distance pass when fused.
  // Cost: O(1) while pending, O(n) after materialization; no allocation.
  // Thread: game thread for Live reads; any thread for Snap/Sim bytes.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) while pending, O(n) after materialization; no allocation.
  // Source: —
  // Since: —
  Query &InRadius(Vector center, float radius) noexcept {
    if (pending_ && spec_.has_radius) {
      // Second circle is an intersection one FilterSpec cannot express:
      // scalar only, spec untouched (same rule as UnitStream).
      Materialize();
    }
    if (pending_) {
      if (radius < 0.0f) {
        ClearAll();
        return *this;
      }
      spec_.has_radius = true;
      spec_.center_x = center.x;
      spec_.center_y = center.y;
      spec_.radius = radius;
      return *this;
    }
    if (radius < 0.0f) {
      ClearAll();
      return *this;
    }
    const float r2 = radius * radius;
    const Branch b = branch_;
    FilterScalar([center, r2, b](const E &e) noexcept {
      return PosOf(e, b).DistanceSqr2D(center) <= r2;
    });
    return *this;
  }

  // What: fused radius filter around a point (typed distance).
  // Low-level: InRadius(center, radius.units).
  // Cost: same as InRadius; no allocation.
  // Thread: game thread for Live reads; any thread for Snap/Sim bytes.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — same as InRadius; no allocation.
  // Source: —
  // Since: —
  Query &InRadius(Vector center, Distance radius) noexcept {
    return InRadius(center, radius.units);
  }

  // What: radius filter around an entity.
  // Low-level: InRadius(pos, radius); empty observer clears the query.
  // Cost: one pos read + InRadius; no allocation.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one pos read + InRadius; no allocation.
  // Source: —
  // Since: —
  Query &InRadiusOf(CEntity center_ent, Distance radius) noexcept {
    if (!center_ent) {
      ClearAll();
      return *this;
    }
    return InRadius(center_ent.Pos().ValueOr(Vector{}), radius);
  }

  // What: radius filter around a Live/Snap observer (frozen-safe).
  // Low-level: InRadius(pos, radius).
  // Cost: one pos read + InRadius; no allocation.
  // Thread: game thread for Live observers; any thread for Snap observers.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one pos read + InRadius; no allocation.
  // Source: —
  // Since: —
  template <typename T>
  Query &InRadiusOf(const Live<T> &center_ent, Distance radius) noexcept {
    return InRadiusOf(CEntity(center_ent.Id()), radius);
  }

  // What: radius filter around a Snap pin (frozen pos, worker-safe).
  // Low-level: InRadius(pos, radius).
  // Cost: one frozen read + InRadius; no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one frozen read + InRadius; no allocation.
  // Source: —
  // Since: —
  template <typename T>
  Query &InRadiusOf(const Snap<T> &center_ent, Distance radius) noexcept {
    return InRadius(center_ent.Frozen().Pos(), radius);
  }

  // What: visibility filter (fog-of-war aware on Live, not-dormant on Snap).
  // Low-level: NPC_IsVisibleToEnemies verb for Live units, frozen dormancy
  // bit for Snap/Sim (the snapshot carries no visibility bit).
  // Cost: one scalar pass; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one scalar pass; no allocation.
  // Source: —
  // Since: —
  Query &Visible() noexcept {
    Materialize();
    const Branch b = branch_;
    FilterScalar([b](const E &e) noexcept {
      if constexpr (detail::IsLiveElem<E>::value) {
        using T = typename detail::LiveTarget<E>::type;
        if constexpr (std::is_base_of_v<CNPC, T>) {
          return CNPC(detail::ElemKey<E>::Of(e)).IsVisibleToEnemies();
        } else {
          return !DormantOf(e, b);
        }
      } else {
        // Snapshot carries no visibility bit: visible == not dormant.
        return !DormantOf(e, b);
      }
    });
    return *this;
  }

  // What: cone filter from explicit observer data (uniform on all paths: the
  // snapshot has no facing lane, so facing always travels with the caller).
  // Low-level: radius prefilter fused while pending, then a 2D angle pass.
  // Cost: one fused prefilter + one scalar pass; no allocation.
  // Thread: game thread for Live reads; any thread for Snap/Sim bytes.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one fused prefilter + one scalar pass; no allocation.
  // Source: —
  // Since: —
  Query &InCone(Vector origin, AngleDeg facing, AngleDeg half,
                Distance range) noexcept {
    if (range.units < 0.0f) {
      ClearAll();
      return *this;
    }
    if (pending_ && !spec_.has_radius) {
      spec_.has_radius = true;
      spec_.center_x = origin.x;
      spec_.center_y = origin.y;
      spec_.radius = range.units;
    }
    Materialize();
    const float r2 = range.units * range.units;
    const Branch b = branch_;
    FilterScalar([origin, facing, half, r2, b](const E &e) noexcept {
      const Vec3 p = PosOf(e, b);
      if (p.DistanceSqr2D(origin) > r2)
        return false;
      if (p.DistanceSqr2D(origin) <= 1.0f)
        return true; // same spot: inside (mirrors play::InCone)
      const AngleDeg toward{origin.AngleTo2D(p)};
      return std::fabs(facing.DeltaTo(toward).degrees) <= half.degrees;
    });
    return *this;
  }

  // What: cone filter around a unit observer (pos + facing from the probe).
  // Low-level: InCone(pos, facing, half, range); empty observer clears.
  // Cost: one pos/facing read + InCone; no allocation.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one pos/facing read + InCone; no allocation.
  // Source: —
  // Since: —
  Query &InConeOf(const CNPC &from, AngleDeg half, Distance range) noexcept {
    if (!from) {
      ClearAll();
      return *this;
    }
    return InCone(from.Pos().ValueOr(Vector{}), from.Facing(), half, range);
  }

  // What: cone filter around a Live observer.
  // Low-level: InConeOf(CNPC, half, range).
  // Cost: one probe + InConeOf; no allocation.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one probe + InConeOf; no allocation.
  // Source: —
  // Since: —
  template <typename T>
  Query &InConeOf(const Live<T> &from, AngleDeg half,
                  Distance range) noexcept {
    return InConeOf(CNPC(from.Id()), half, range);
  }

  // What: ad-hoc predicate filter (breaks fusion: runs the fused pass first).
  // Low-level: Materialize + one scalar pass over candidates.
  // Cost: O(n) over candidates; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Costly — O(n) over candidates; no allocation.
  // Source: —
  // Since: —
  template <typename Pred> Query &Where(Pred &&pred) noexcept {
    Materialize();
    FilterScalar(std::forward<Pred>(pred));
    return *this;
  }

  // What: one scalar lane value for a column predicate (probe getters for
  // Live, frozen bytes for Snap/Sim; items and lanelless columns are
  // rejected with [SAM197-E02]/[SAM197-E03]).
  // Low-level: typed getter or frozen read, no verbs beyond the probe.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  template <auto Member>
  static float CellOf(const E &e, const Branch &b) noexcept {
    if constexpr (std::is_same_v<E, CPhysicalItem>) {
      static_assert(!sizeof(E),
                    "[SAM197-E03] q::Where column predicates need snapshot "
                    "lanes: dropped items carry no SoA columns. Filter items "
                    "with Where(...) over CPhysicalItem accessors.");
      return 0.0f;
    } else if constexpr (detail::IsLiveElem<E>::value) {
      using T = typename detail::LiveTarget<E>::type;
      const Handle h = detail::ElemKey<E>::Of(e);
      if constexpr (detail::MembersEqual<Member, &Unit::Hp>()) {
        return static_cast<float>(CEntity(h).Hp().ValueOr(int32_t{0}));
      } else if constexpr (detail::MembersEqual<Member, &Unit::MaxHp>()) {
        return static_cast<float>(CEntity(h).MaxHp().ValueOr(int32_t{0}));
      } else {
        // Member == &Unit::Mana (the caller checks the lane set).
        if constexpr (requires(T t) { t.Mana(); }) {
          return T(h).Mana().ValueOr(0.0f);
        } else {
          static_assert(!sizeof(T),
                        "[SAM197-E02] this unit type exposes no Mana(): "
                        "column predicates over Mana need a CNPC unit.");
          return 0.0f;
        }
      }
    } else if constexpr (detail::IsSnapElem<E>::value) {
      if constexpr (detail::MembersEqual<Member, &Unit::Hp>()) {
        return e.Frozen().Hp();
      } else if constexpr (detail::MembersEqual<Member, &Unit::MaxHp>()) {
        return e.Frozen().MaxHp();
      } else {
        return e.Frozen().Mana();
      }
    } else if constexpr (detail::IsSimElem<E>::value) {
      if constexpr (detail::MembersEqual<Member, &Unit::Hp>()) {
        return e.Frozen(b).Hp();
      } else if constexpr (detail::MembersEqual<Member, &Unit::MaxHp>()) {
        return e.Frozen(b).MaxHp();
      } else {
        return e.Frozen(b).Mana();
      }
    } else {
      static_assert(!sizeof(E),
                    "[SAM197-E05] q::Query elements are Live/Snap over "
                    "CHero/CNPC/CRune, Sim over the same, or CPhysicalItem "
                    "values.");
      return 0.0f;
    }
  }

  // What: evaluates one column predicate against an element.
  // Low-level: CellOf + comparison, no allocation.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  template <auto Member>
  static bool MatchCol(const E &e, const Branch &b,
                       ColPred<Member> pred) noexcept {
    if constexpr (detail::MembersEqual<Member, &Unit::Hp>() ||
                  detail::MembersEqual<Member, &Unit::MaxHp>() ||
                  detail::MembersEqual<Member, &Unit::Mana>()) {
      const float v = CellOf<Member>(e, b);
      switch (pred.cmp) {
      case Cmp::Lt:
        return v < pred.threshold;
      case Cmp::Le:
        return v <= pred.threshold;
      case Cmp::Gt:
        return v > pred.threshold;
      case Cmp::Ge:
        return v >= pred.threshold;
      case Cmp::Eq:
        return v == pred.threshold;
      case Cmp::Ne:
        return v != pred.threshold;
      }
      return false;
    } else {
      static_assert(!sizeof(ColPred<Member>),
                    "[SAM197-E02] q::Where supports scalar snapshot lanes "
                    "only (Hp/MaxHp/Mana): this column has no lane "
                    "(verb-backed fields like Armor are read on the game "
                    "thread, Team/Pos go through EnemyOf/InRadius).");
      return false;
    }
  }

  // What: fused lane bucket for a column member (Hp/MaxHp/Mana only; the
  // caller rejects lanelless members with [SAM197-E02] first).
  // Low-level: field address, no verbs.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  template <auto Member> LaneRange *LaneOf() noexcept {
    if constexpr (detail::MembersEqual<Member, &Unit::Hp>())
      return &lane_hp_;
    else if constexpr (detail::MembersEqual<Member, &Unit::MaxHp>())
      return &lane_maxhp_;
    else
      return &lane_mana_;
  }

  // What: column-expression filter (Where(Hp() < 200_hp)). While the query is
  // still pending the predicate fuses into a lane range (no materialization,
  // no probes: the pass reads the lane once); Ne and post-materialization
  // repeats fall back to one scalar tail over candidates.
  // Low-level: LaneRange intersect while pending, else Materialize + MatchCol.
  // Cost: O(1) while pending, O(n) over candidates otherwise; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Costly — O(1) while pending, O(n) over candidates otherwise; no allocation.
  // Source: —
  // Since: —
  template <auto Member> Query &Where(ColPred<Member> pred) noexcept {
    if constexpr (std::is_same_v<E, CPhysicalItem>) {
      static_assert(!sizeof(E),
                    "[SAM197-E03] q::Where column predicates need snapshot "
                    "lanes: dropped items carry no SoA columns. Filter items "
                    "with Where(...) over CPhysicalItem accessors.");
    } else if constexpr (!(detail::MembersEqual<Member, &Unit::Hp>() ||
                           detail::MembersEqual<Member, &Unit::MaxHp>() ||
                           detail::MembersEqual<Member, &Unit::Mana>())) {
      static_assert(!sizeof(ColPred<Member>),
                    "[SAM197-E02] q::Where supports scalar snapshot lanes "
                    "only (Hp/MaxHp/Mana): this column has no lane "
                    "(verb-backed fields like Armor are read on the game "
                    "thread, Team/Pos go through EnemyOf/InRadius).");
    } else if (pending_ && pred.cmp != Cmp::Ne) {
      LaneOf<Member>()->Intersect(pred.cmp, pred.threshold);
      return *this;
    }
    Materialize();
    const Branch b = branch_;
    FilterScalar([pred, b](const E &e) noexcept {
      return MatchCol<Member>(e, b, pred);
    });
    return *this;
  }

  // What: ready-to-cast filter for one ability (target suitability only:
  // behavior, team and range via CheckCast; caster mana/cd stay on CanCast).
  // Low-level: CAbility::CanCast(target) per candidate; without verbs every
  // candidate is dropped (the SDK empty-safe convention).
  // Cost: one scalar pass; no allocation.
  // Thread: game thread (verb reads); elsewhere yields empty.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one scalar pass; no allocation.
  // Source: —
  // Since: —
  Query &CastableBy(const CAbility &ab) noexcept {
    Materialize();
    const Branch b = branch_;
    FilterScalar([&ab, b](const E &e) noexcept {
      const CNPC tgt = detail::ToCastTarget(e, b);
      const auto r = ab.CanCast(tgt);
      return r.IsOk() && r.Value();
    });
    return *this;
  }

  // What: normalizes an OrderBy score to float (arithmetic or
  // Health/Mana/Distance strong types).
  // Low-level: pure conversion, no codegen beyond a cast.
  // Cost: zero; no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — zero; no allocation.
  // Source: —
  // Since: —
  template <typename S> static float ScoreOf(S s) noexcept {
    if constexpr (std::is_arithmetic_v<S>) {
      return static_cast<float>(s);
    } else {
      return detail::ColScore(s);
    }
  }

  // What: sorts ascending by a score over elements (OrderBy + Take == Top,
  // OrderBy + First == MinBy). In-place insertion sort over cached scores:
  // one score call per element, then moves only. The cache is Cap floats next
  // to the Cap-element array, so Cap itself bounds the stack (largest in-tree
  // use is the 512-cap query_bench scenario).
  // Low-level: scalar passes over the materialized array.
  // Cost: O(n) score calls + O(n^2) moves worst case; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(n) score calls + O(n^2) moves worst case; no allocation.
  // Source: —
  // Since: —
  template <typename ScoreFn> Query &OrderBy(ScoreFn &&score) noexcept {
    static_assert(Cap <= 512, "[SAM197-E10] q::OrderBy caches one float per "
                              "slot: keep Cap <= 512 (2 KiB) so the score "
                              "cache stays a bounded stack array.");
    Materialize();
    float keys[Cap]{};
    for (size_t i = 0; i < count_; ++i)
      keys[i] = ScoreOf(score(items_[i]));
    for (size_t i = 1; i < count_; ++i) {
      E tmp = items_[i];
      const float s = keys[i];
      size_t j = i;
      while (j > 0 && keys[j - 1] > s) {
        items_[j] = items_[j - 1];
        keys[j] = keys[j - 1];
        --j;
      }
      items_[j] = tmp;
      keys[j] = s;
    }
    return *this;
  }

  // What: keeps the first n elements.
  // Low-level: count clamp, no moves.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  Query &Take(size_t n) noexcept {
    Materialize();
    if (n < count_)
      count_ = n;
    return *this;
  }

  // What: first element, if any (OrderBy + First == MinBy).
  // Low-level: index read over the materialized array.
  // Cost: O(1) after Materialize; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) after Materialize; no allocation.
  // Source: —
  // Since: —
  fn::Option<E> First() const noexcept {
    Materialize();
    if (count_ == 0)
      return fn::Option<E>{};
    return fn::Option<E>{items_[0]};
  }

  // What: element nearest to a point.
  // Low-level: one linear scan over frozen/probed positions.
  // Cost: O(n); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(n); no allocation.
  // Source: —
  // Since: —
  fn::Option<E> ClosestTo(Vector pt) const noexcept {
    Materialize();
    if (count_ == 0)
      return fn::Option<E>{};
    const Branch b = branch_;
    size_t best = 0;
    float best_d = PosOf(items_[0], b).DistanceSqr2D(pt);
    for (size_t i = 1; i < count_; ++i) {
      const float d = PosOf(items_[i], b).DistanceSqr2D(pt);
      if (d < best_d) {
        best_d = d;
        best = i;
      }
    }
    return fn::Option<E>{items_[best]};
  }

  // What: element nearest to an entity.
  // Low-level: ClosestTo(pos); empty reference yields empty.
  // Cost: one pos read + ClosestTo; no allocation.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one pos read + ClosestTo; no allocation.
  // Source: —
  // Since: —
  fn::Option<E> ClosestTo(CEntity ref) const noexcept {
    if (!ref)
      return fn::Option<E>{};
    return ClosestTo(ref.Pos().ValueOr(Vector{}));
  }

  // What: element nearest to a Live observer.
  // Low-level: ClosestTo(pos of the probe).
  // Cost: one pos read + ClosestTo; no allocation.
  // Thread: game thread.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — one pos read + ClosestTo; no allocation.
  // Source: —
  // Since: —
  template <typename T> fn::Option<E> ClosestTo(const Live<T> &ref) const noexcept {
    return ClosestTo(CEntity(ref.Id()));
  }

  // What: element nearest to a Snap pin (frozen pos, worker-safe).
  // Low-level: ClosestTo(frozen pos).
  // Cost: one frozen read + ClosestTo; no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one frozen read + ClosestTo; no allocation.
  // Source: —
  // Since: —
  template <typename T> fn::Option<E> ClosestTo(const Snap<T> &ref) const noexcept {
    return ClosestTo(ref.Frozen().Pos());
  }

  // What: number of elements.
  // Low-level: Materialize + count read.
  // Cost: O(1) after Materialize; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) after Materialize; no allocation.
  // Source: —
  // Since: —
  size_t Count() const noexcept {
    Materialize();
    return count_;
  }

  // What: true when the query holds at least one element.
  // Low-level: Materialize + empty check.
  // Cost: O(1) after Materialize; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) after Materialize; no allocation.
  // Source: —
  // Since: —
  bool Any() const noexcept {
    Materialize();
    return count_ > 0;
  }

  // What: true when any element satisfies the predicate.
  // Low-level: Materialize + one linear scan.
  // Cost: O(n); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(n); no allocation.
  // Source: —
  // Since: —
  template <typename Pred> bool Any(Pred &&pred) const noexcept {
    Materialize();
    for (size_t i = 0; i < count_; ++i) {
      if (pred(items_[i]))
        return true;
    }
    return false;
  }

  // What: pushes one element (cap overflow sets Overflowed(), never silent).
  // A pending fused pass runs first, so fusion ends here: fused rows keep
  // their order and the manual element lands last (never before them).
  // Low-level: Materialize + array store, no verbs.
  // Cost: O(1) past the fused pass; no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1) past the fused pass; no allocation.
  // Source: —
  // Since: —
  bool Push(const E &e) noexcept {
    if (pending_)
      Materialize();
    if (count_ >= Cap) {
      overflowed_ = true;
      return false;
    }
    items_[count_++] = e;
    return true;
  }

  // What: true when the source held more than Cap elements.
  // Low-level: flag read.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  bool Overflowed() const noexcept {
    Materialize();
    return overflowed_;
  }

  // What: true while the fused pass has not run yet (live entries only).
  // Low-level: flag read; the inspector uses it to show the query plan.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  bool Fused() const noexcept { return pending_; }

  // What: recorded fused filter projection for the pending pass.
  // Low-level: field read.
  // Cost: O(1); no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  const FilterSpec &Spec() const noexcept { return spec_; }

  // What: builds a query over a SoA view; pin_now materializes immediately
  // (Snap/Sim own their bytes), otherwise the pass stays lazy (live world).
  // Snap queries additionally carry the view tick (frozen pins never re-read
  // the live clock); live/branch queries leave it empty.
  // Low-level: field init + optional Materialize.
  // Cost: O(1) lazy, one fused pass when pinning; no allocation.
  // Thread: game thread for live views; any thread holding a valid view.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) lazy, one fused pass when pinning; no allocation.
  // Source: —
  // Since: —
  static Query FromView(SoAEntityView view, FilterSpec spec, Kind kind,
                        const SpatialGrid *grid, Branch branch, bool pin_now,
                        uint32_t epoch = 0, bool has_epoch = false) noexcept {
    Query q;
    q.view_ = view;
    q.spec_ = spec;
    q.kind_ = kind;
    q.grid_ = grid;
    q.branch_ = branch;
    q.epoch_ = epoch;
    q.has_epoch_ = has_epoch;
    q.pending_ = true;
    if (pin_now)
      q.Materialize();
    return q;
  }

  // What: number of elements (span-compatible name).
  // Low-level: Count().
  // Cost: O(1) after Materialize; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) after Materialize; no allocation.
  // Source: —
  // Since: —
  size_t Size() const noexcept { return Count(); }

  // What: true when the query holds no elements.
  // Low-level: Count() == 0.
  // Cost: O(1) after Materialize; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) after Materialize; no allocation.
  // Source: —
  // Since: —
  bool Empty() const noexcept { return Count() == 0; }

  // What: element by index (caller-checked, like UnitStream).
  // Low-level: array read.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  const E &operator[](size_t i) const noexcept {
    Materialize();
    return items_[i];
  }

  // What: mutable element by index (caller-checked).
  // Low-level: array read.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  E &operator[](size_t i) noexcept {
    Materialize();
    return items_[i];
  }

  // What: raw data pointer for caller-owned copies.
  // Low-level: array pointer.
  // Cost: O(1); no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1); no allocation.
  // Source: —
  // Since: —
  const E *Data() const noexcept {
    Materialize();
    return items_.data();
  }

  // What: elements as a span (for range-for and manual loops).
  // Low-level: span over the materialized array.
  // Cost: O(1) after Materialize; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) after Materialize; no allocation.
  // Source: —
  // Since: —
  std::span<const E> AsSpan() const noexcept {
    Materialize();
    return {items_.data(), count_};
  }

  // What: range-for begin (materializes the pending fused pass first).
  // Low-level: Materialize + array iterator.
  // Cost: O(1) after Materialize; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) after Materialize; no allocation.
  // Source: —
  // Since: —
  auto begin() const noexcept {
    Materialize();
    return items_.begin();
  }

  // What: range-for end (materializes the pending fused pass first).
  // Low-level: Materialize + array iterator.
  // Cost: O(1) after Materialize; no allocation.
  // Thread: game thread for Live; any thread for Snap/Sim.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1) after Materialize; no allocation.
  // Source: —
  // Since: —
  auto end() const noexcept {
    Materialize();
    return items_.begin() + count_;
  }
};

// Live-world entries (game thread; tick-local like Now — do not store the
// lazy query past the tick, materialize it with a terminal first).

// What: all heroes of the live world as Live<CHero> (fused hero flag).
// Low-level: lazy fused pass over World_GetSoAView; Snap/Sim pin at build.
// Cost: O(1) at build; one fused pass at first use; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(1) at build; one fused pass at first use; no allocation.
// Source: —
// Since: —
inline Query<Live<CHero>, 32> Heroes(const SpatialGrid *grid = nullptr) noexcept {
  FilterSpec spec{};
  spec.required_flags |= SoAEntityView::kFlagHero;
  return Query<Live<CHero>, 32>::FromView(detail::LiveView(), spec, Kind::Any,
                                          grid, Branch{}, false);
}

// What: every SoA row as Live<CNPC> (heroes, creeps and other NPCs: the
// snapshot carries no class column, so Units is the full row set).
// Low-level: lazy fused pass over World_GetSoAView.
// Cost: O(1) at build; one fused pass at first use; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(1) at build; one fused pass at first use; no allocation.
// Source: —
// Since: —
inline Query<Live<CNPC>, 64> Units(const SpatialGrid *grid = nullptr) noexcept {
  return Query<Live<CNPC>, 64>::FromView(detail::LiveView(), FilterSpec{},
                                         Kind::Any, grid, Branch{}, false);
}

// What: lane and neutral creeps as Live<CNPC> (kind checked per candidate:
// the snapshot carries no class column).
// Low-level: lazy fused pass over World_GetSoAView + scalar IsCreep tail.
// Cost: O(1) at build; one fused pass + one small tail; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(1) at build; one fused pass + one small tail; no allocation.
// Source: —
// Since: —
inline Query<Live<CNPC>, 64> Creeps(const SpatialGrid *grid = nullptr) noexcept {
  return Query<Live<CNPC>, 64>::FromView(detail::LiveView(), FilterSpec{},
                                         Kind::Creep, grid, Branch{}, false);
}

// What: dropped physical items as values (items are not HandleEntity and
// carry no SoA lanes: verb-fetched eagerly, scalar filters only).
// Low-level: World_GetPhysicalItems into the caller-side array.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CPhysicalItem, 64> Items() noexcept {
  Query<CPhysicalItem, 64> q;
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->World_GetPhysicalItems)
    return q;
  PhysicalItemInfoAbi raw[64]{};
  size_t n = ::dota::detail::g_Api->World_GetPhysicalItems(raw, 64);
  if (n > 64)
    n = 64;
  for (size_t i = 0; i < n; ++i) {
    if (CPhysicalItem(raw[i]))
      q.Push(CPhysicalItem(raw[i]));
  }
  return q;
}

// What: runes as Live<CRune> (verb-fetched handle list, scalar filters only:
// runes carry no SoA lanes).
// Low-level: World_GetRunes into the caller-side array.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<Live<CRune>, 32> Runes() noexcept {
  Query<Live<CRune>, 32> q;
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->World_GetRunes)
    return q;
  RuneInfoAbi raw[32]{};
  size_t n = ::dota::detail::g_Api->World_GetRunes(raw, 32);
  if (n > 32)
    n = 32;
  for (size_t i = 0; i < n; ++i) {
    if (raw[i].id.IsValid())
      q.Push(Live<CRune>(raw[i].id));
  }
  return q;
}

// What: runes as values (SAM-216 replacement for the deleted World::Runes()).
// Full verb payload (Type/Pos without a GameCtx view); q::Runes() carries
// Live handles for Now(g) views instead.
// Low-level: World_GetRunes into the caller-side array.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CRune, 32> RuneValues() noexcept {
  Query<CRune, 32> q;
  detail::FetchAbi<CRune, RuneInfoAbi, 32>(
      q, ::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetRunes
                               : nullptr);
  return q;
}

// What: trees as values (SAM-216 replacement for the deleted World::Trees()).
// Low-level: World_GetTrees into the caller-side array.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CTree, 128> Trees() noexcept {
  Query<CTree, 128> q;
  detail::FetchAbi<CTree, TreeInfoAbi, 128>(
      q, ::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetTrees
                               : nullptr);
  return q;
}

// What: wards as values (SAM-216 replacement for the deleted World::Wards()).
// Low-level: World_GetWards into the caller-side array.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CWard, 64> Wards() noexcept {
  Query<CWard, 64> q;
  detail::FetchAbi<CWard, WardInfoAbi, 64>(
      q, ::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetWards
                               : nullptr);
  return q;
}

// What: thinker projectiles as values (SAM-216 replacement for the deleted
// World::Thinkers()).
// Low-level: World_GetThinkers into the caller-side array.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CThinker, 64> Thinkers() noexcept {
  Query<CThinker, 64> q;
  detail::FetchAbi<CThinker, ThinkerInfoAbi, 64>(
      q, ::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetThinkers
                               : nullptr);
  return q;
}

// What: watcher units (SAM-216 replacement for the deleted World::Watchers()).
// Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CWatcher, 32> Watchers() noexcept {
  Query<CWatcher, 32> q;
  detail::FetchMapUnits(UnitClassId::Lantern, q);
  return q;
}

// What: lotus pools (SAM-216 replacement for the deleted
// World::LotusPools()).
// Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CLotusPool, 16> LotusPools() noexcept {
  Query<CLotusPool, 16> q;
  detail::FetchMapUnits(UnitClassId::LotusPool, q);
  return q;
}

// What: wisdom shrines (SAM-216 replacement for the deleted
// World::WisdomShrines()).
// Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CWisdomShrine, 16> WisdomShrines() noexcept {
  Query<CWisdomShrine, 16> q;
  detail::FetchMapUnits(UnitClassId::XPFountain, q);
  return q;
}

// What: twin gates (SAM-216 replacement for the deleted World::TwinGates()).
// Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CTwinGate, 16> TwinGates() noexcept {
  Query<CTwinGate, 16> q;
  detail::FetchMapUnits(UnitClassId::TwinGate, q);
  return q;
}

// What: tormentors (SAM-216 replacement for the deleted
// World::Tormentors()).
// Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CTormentor, 16> Tormentors() noexcept {
  Query<CTormentor, 16> q;
  detail::FetchMapUnits(UnitClassId::Miniboss, q);
  return q;
}

// Snapshot entries: same operators over pinned bytes (worker-safe once
// built; build on the game thread from a fresh snapshot).

// What: heroes of a snapshot as Snap<CHero> (pins at build from the passed
// view rows: no live verbs, worker-safe while the snapshot is alive).
// Low-level: one fused pass over snap.cols + PinSnapRow per row.
// Cost: one pass over snapshot columns; no allocation.
// Thread: game thread (fresh snapshot) or worker (live snapshot).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Free — one pass over snapshot columns; no allocation.
// Source: —
// Since: —
inline Query<Snap<CHero>, 32>
SnapHeroes(const SnapshotView &snap,
           const SpatialGrid *grid = nullptr) noexcept {
  FilterSpec spec{};
  spec.required_flags |= SoAEntityView::kFlagHero;
  return Query<Snap<CHero>, 32>::FromView(snap.cols, spec, Kind::Any, grid,
                                          Branch{}, true, snap.tick,
                                          snap.has_tick);
}

// What: every snapshot row as Snap<CNPC> (pins at build, no live verbs).
// Low-level: one fused pass over snap.cols + PinSnapRow per row.
// Cost: one pass over snapshot columns; no allocation.
// Thread: game thread (fresh snapshot) or worker (live snapshot).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Free — one pass over snapshot columns; no allocation.
// Source: —
// Since: —
inline Query<Snap<CNPC>, 64>
SnapUnits(const SnapshotView &snap,
          const SpatialGrid *grid = nullptr) noexcept {
  return Query<Snap<CNPC>, 64>::FromView(snap.cols, FilterSpec{}, Kind::Any,
                                         grid, Branch{}, true, snap.tick,
                                         snap.has_tick);
}

// What: snapshot creeps as Snap<CNPC> (the snapshot carries no creep lane:
// the kind pre-filter probes the live world per candidate at build, so build
// on the game thread; the built query owns Snap pins and is worker-safe to
// read while the snapshot is alive).
// Low-level: one fused pass over snap.cols + live IsCreep tail + PinSnapRow.
// Cost: one pass + one small tail; no allocation.
// Thread: game thread (build from a fresh snapshot).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one pass + one small tail; no allocation.
// Source: —
// Since: —
inline Query<Snap<CNPC>, 64>
SnapCreeps(const SnapshotView &snap,
           const SpatialGrid *grid = nullptr) noexcept {
  return Query<Snap<CNPC>, 64>::FromView(snap.cols, FilterSpec{}, Kind::Creep,
                                         grid, Branch{}, true, snap.tick,
                                         snap.has_tick);
}

// What: dropped items as values (the snapshot carries no item lanes: this is
// a game-thread verb fetch with the same uniform entry, not a snapshot read
// — build it on the game thread via g.SnapItems(snap) and move the built
// query to the worker; WorkerCtx carries no SnapItems entry (compile guard),
// but nothing stops a direct free-function call, so never call this from a
// worker thread).
// Low-level: World_GetPhysicalItems into the caller-side array.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<CPhysicalItem, 64> SnapItems(const SnapshotView &snap) noexcept {
  (void)snap; // no item lanes: uniform entry, game-thread verb fetch
  return Items();
}

// What: snapshot runes as Snap<CRune> (the snapshot carries no rune lanes:
// this is a game-thread verb fetch with the same uniform entry, not a
// snapshot read — build it on the game thread via g.SnapRunes(snap) and move
// the built query to the worker; WorkerCtx carries no SnapRunes entry
// (compile guard), but nothing stops a direct free-function call, so never
// call this from a worker thread).
// Low-level: World_GetRunes + CaptureSnap per row.
// Cost: one verb + one pass; no allocation.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one verb + one pass; no allocation.
// Source: —
// Since: —
inline Query<Snap<CRune>, 32> SnapRunes(const SnapshotView &snap) noexcept {
  (void)snap; // no rune lanes: uniform entry, game-thread verb fetch
  Query<Snap<CRune>, 32> q;
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->World_GetRunes)
    return q;
  RuneInfoAbi raw[32]{};
  size_t n = ::dota::detail::g_Api->World_GetRunes(raw, 32);
  if (n > 32)
    n = 32;
  for (size_t i = 0; i < n; ++i) {
    if (raw[i].id.IsValid())
      q.Push(CaptureSnap(CRune(raw[i])));
  }
  return q;
}

// Branch entries: same operators inside a world branch (scalar reads only
// through the branch token; the branch comes from a WorkerCtx).

// What: heroes of a branch as Sim<CHero> (pins at build).
// Low-level: one fused pass over the live SoA view + Branch::OfFrozen per
// row (the bound view row, no per-element live rescan).
// Cost: one pass; no allocation.
// Thread: worker pool, inside the branch.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one pass; no allocation.
// Source: —
// Since: —
inline Query<Sim<CHero>, 32> SimHeroes(const Branch &branch,
                                       const SpatialGrid *grid = nullptr) noexcept {
  FilterSpec spec{};
  spec.required_flags |= SoAEntityView::kFlagHero;
  return Query<Sim<CHero>, 32>::FromView(detail::LiveView(), spec, Kind::Any,
                                         grid, branch, true);
}

// What: every branch row as Sim<CNPC> (pins at build).
// Low-level: one fused pass over the live SoA view + Branch::OfFrozen per
// row (the bound view row, no per-element live rescan).
// Cost: one pass; no allocation.
// Thread: worker pool, inside the branch.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — one pass; no allocation.
// Source: —
// Since: —
inline Query<Sim<CNPC>, 64> SimUnits(const Branch &branch,
                                     const SpatialGrid *grid = nullptr) noexcept {
  return Query<Sim<CNPC>, 64>::FromView(detail::LiveView(), FilterSpec{},
                                        Kind::Any, grid, branch, true);
}

// What: branch creeps as Sim<CNPC> (the snapshot carries no creep lane: the
// kind pre-filter probes the live world per candidate at build, so build on
// the game thread; scalar reads afterwards go only through the branch token).
// Low-level: one fused pass + live IsCreep tail + Branch::OfFrozen per row
// (the bound view row, no per-element live rescan).
// Cost: one pass + one small tail; no allocation.
// Thread: game thread (build); worker pool, inside the branch (reads).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — one pass + one small tail; no allocation.
// Source: —
// Since: —
inline Query<Sim<CNPC>, 64> SimCreeps(const Branch &branch,
                                      const SpatialGrid *grid = nullptr) noexcept {
  return Query<Sim<CNPC>, 64>::FromView(detail::LiveView(), FilterSpec{},
                                        Kind::Creep, grid, branch, true);
}

// Branch runes have no entry here: runes carry no SoA lanes (no fused pass)
// and the branch holds no rune list (a verb fetch would read the live world
// outside the branch token), so runes enter a branch one handle at a time
// via branch.Of(live_rune).
static_assert(std::is_trivially_copyable_v<Query<Live<CHero>, 32>>,
              "[SAM197-E10] q::Query must stay trivially copyable (fixed "
              "array, view, spec, branch token — no hidden allocation).");
static_assert(std::is_trivially_copyable_v<Query<Snap<CNPC>, 64>>,
              "[SAM197-E10] q::Query must stay trivially copyable (fixed "
              "array, view, spec, branch token — no hidden allocation).");

} // namespace dota::q
