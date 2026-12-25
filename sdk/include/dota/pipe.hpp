#pragma once

// dota/pipe.hpp — pipe-адаптеры `| where | nearest | first` (SAM-92 sugar).
//
// Method-цепочки остаются (`s.Where(...).ClosestTo(p)`); этот заголовок лишь
// добавляет ranges-стиль поверх тех же методов, без нового ABI и без макросов:
//
//   using namespace dota::pipes;
//   auto pick = World::Heroes().EnemiesOf(me)
//             | where(alive && visible) | nearest(me) | first();
//   auto v = creeps.AsSpan() | where([](const CNPC& u) noexcept {
//     return u.IsAlive();
//   }) | first();
//
// Покрытие: UnitStream, ObjectStream (те же методы), fn::Vec, std::span.
// `where` принимает лямбду или pred::Expr; `nearest` — Vector или CEntity
// (невалидный якорь даёт пустой результат, как ClosestTo); `first` — тег.

#include "dota/query.hpp"
#include "fn/vec.hpp"

#include <span>
#include <type_traits>
#include <utility>

namespace dota::pipes {

template <typename Pred> struct Where {
  Pred pred_{};
  constexpr Where() noexcept = default;
  constexpr explicit Where(Pred p) noexcept : pred_(std::move(p)) {}
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Pred> constexpr auto where(Pred &&p) noexcept {
  return Where<std::decay_t<Pred>>{std::forward<Pred>(p)};
}

struct Nearest {
  Vector pt_{};
  bool any_ = true;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Nearest nearest(Vector pt) noexcept { return Nearest{pt, true}; }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Nearest nearest(CEntity ref) noexcept {
  if (!ref)
    return Nearest{Vector{}, false};
  return Nearest{ref.Pos().ValueOr(Vector{}), true};
}

struct First {};
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr First first() noexcept { return First{}; }

// ---- UnitStream ----
template <typename TUnit, size_t MaxCap, typename Pred>
UnitStream<TUnit, MaxCap> operator|(UnitStream<TUnit, MaxCap> s,
                                    Where<Pred> w) noexcept(noexcept(s.Where(w.pred_))) {
  s.Where(std::move(w.pred_));
  return s;
}

template <typename TUnit, size_t MaxCap>
fn::Option<TUnit> operator|(const UnitStream<TUnit, MaxCap> &s, Nearest n) noexcept {
  if (!n.any_)
    return {};
  return s.ClosestTo(n.pt_);
}

template <typename TUnit, size_t MaxCap>
fn::Option<TUnit> operator|(const UnitStream<TUnit, MaxCap> &s, First) noexcept {
  return s.First();
}

// ---- ObjectStream (тот же набор методов) ----
template <typename T, size_t MaxCap, typename Pred>
ObjectStream<T, MaxCap> operator|(ObjectStream<T, MaxCap> s,
                                  Where<Pred> w) noexcept(noexcept(s.Where(w.pred_))) {
  s.Where(std::move(w.pred_));
  return s;
}

template <typename T, size_t MaxCap>
fn::Option<T> operator|(const ObjectStream<T, MaxCap> &s, Nearest n) noexcept {
  if (!n.any_)
    return {};
  return s.ClosestTo(n.pt_);
}

template <typename T, size_t MaxCap>
fn::Option<T> operator|(const ObjectStream<T, MaxCap> &s, First) noexcept {
  return s.First();
}

// ---- fn::Vec ----
template <typename T, size_t InlineN, typename MemPolicy, typename Pred>
auto operator|(const fn::Vec<T, InlineN, MemPolicy> &v, Where<Pred> w) {
  return v.Filter(std::move(w.pred_));
}

template <typename T, size_t InlineN, typename MemPolicy>
fn::Option<T> operator|(const fn::Vec<T, InlineN, MemPolicy> &v, Nearest n)
  requires requires(const T &t) { t.Pos(); }
{
  if (!n.any_ || v.Empty())
    return {};
  uint32_t best = 0;
  float best_d = v[0].Pos().ValueOr(Vector{}).DistanceSqr2D(n.pt_);
  for (uint32_t i = 1; i < v.Size(); ++i) {
    const float d = v[i].Pos().ValueOr(Vector{}).DistanceSqr2D(n.pt_);
    if (d < best_d) {
      best_d = d;
      best = i;
    }
  }
  return v[best];
}

template <typename T, size_t InlineN, typename MemPolicy>
fn::Option<T> operator|(const fn::Vec<T, InlineN, MemPolicy> &v, First) {
  return v.First();
}

// ---- std::span (view от Collect()/AsSpan(); where материализует scratch-Vec) ----
template <typename T, typename Pred>
auto operator|(std::span<const T> s, Where<Pred> w) {
  fn::Vec<T, 16, fn::ScratchPolicy> out;
  for (const T &t : s)
    if (w.pred_(t))
      out.Push(t);
  return out;
}

template <typename T>
fn::Option<T> operator|(std::span<const T> s, Nearest n)
  requires requires(const T &t) { t.Pos(); }
{
  if (!n.any_ || s.empty())
    return {};
  size_t best = 0;
  float best_d = s[0].Pos().ValueOr(Vector{}).DistanceSqr2D(n.pt_);
  for (size_t i = 1; i < s.size(); ++i) {
    const float d = s[i].Pos().ValueOr(Vector{}).DistanceSqr2D(n.pt_);
    if (d < best_d) {
      best_d = d;
      best = i;
    }
  }
  return s[best];
}

template <typename T> fn::Option<T> operator|(std::span<const T> s, First) {
  if (s.empty())
    return {};
  return s[0];
}

} // namespace dota::pipes
