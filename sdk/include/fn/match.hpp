#pragma once

// fn/match.hpp — free fn::Match over Option/Result (SAM-92 sugar, no macros).
//
// Variant already has member + free Match in fn/variant.hpp; this header only
// adds the two missing shapes so `fn::Match` spells the same over all three
// algebraic types:
//
//   fn::Match(opt, [](const T& v) { ... }, [] { ... });          // some / none
//   fn::Match(res, [](const T& v) { ... }, [](const E& e) { ... }); // ok / err
//   fn::Match(vres, [] { ... }, [](const E& e) { ... });         // void ok / err
//
// Both branches must share a common type (same rule as Variant::Match);
// void branches are allowed when both return void.
// Header-only, no exceptions/RTTI/TLS/statics, no allocation.

#include "fn/option.hpp"
#include "fn/result.hpp"
#include "fn/variant.hpp"

#include <type_traits>
#include <utility>

namespace fn {

// Option<T>: OnSome(const T&) vs OnNone().
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename OnSome, typename OnNone>
constexpr auto Match(const Option<T> &opt, OnSome &&on_some, OnNone &&on_none)
    -> std::common_type_t<std::invoke_result_t<OnSome, const T &>,
                          std::invoke_result_t<OnNone>> {
  using Ret =
      std::common_type_t<std::invoke_result_t<OnSome, const T &>,
                         std::invoke_result_t<OnNone>>;
  static_assert(std::is_invocable_v<OnSome, const T &>);
  static_assert(std::is_invocable_v<OnNone>);
  if (opt.HasValue()) {
    if constexpr (std::is_void_v<Ret>) {
      std::forward<OnSome>(on_some)(opt.Value());
      return;
    } else {
      return static_cast<Ret>(std::forward<OnSome>(on_some)(opt.Value()));
    }
  }
  if constexpr (std::is_void_v<Ret>) {
    std::forward<OnNone>(on_none)();
    return;
  } else {
    return static_cast<Ret>(std::forward<OnNone>(on_none)());
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename OnSome, typename OnNone>
constexpr auto Match(Option<T> &&opt, OnSome &&on_some, OnNone &&on_none)
    -> std::common_type_t<std::invoke_result_t<OnSome, T &&>,
                          std::invoke_result_t<OnNone>> {
  using Ret = std::common_type_t<std::invoke_result_t<OnSome, T &&>,
                                 std::invoke_result_t<OnNone>>;
  static_assert(std::is_invocable_v<OnSome, T &&>);
  static_assert(std::is_invocable_v<OnNone>);
  if (opt.HasValue()) {
    if constexpr (std::is_void_v<Ret>) {
      std::forward<OnSome>(on_some)(std::move(opt.Value()));
      return;
    } else {
      return static_cast<Ret>(
          std::forward<OnSome>(on_some)(std::move(opt.Value())));
    }
  }
  if constexpr (std::is_void_v<Ret>) {
    std::forward<OnNone>(on_none)();
    return;
  } else {
    return static_cast<Ret>(std::forward<OnNone>(on_none)());
  }
}

// Result<T, E>: OnOk(const T&) vs OnErr(const E&).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E, typename OnOk, typename OnErr>
constexpr auto Match(const Result<T, E> &res, OnOk &&on_ok, OnErr &&on_err)
    -> std::common_type_t<std::invoke_result_t<OnOk, const T &>,
                          std::invoke_result_t<OnErr, const E &>> {
  using Ret = std::common_type_t<std::invoke_result_t<OnOk, const T &>,
                                 std::invoke_result_t<OnErr, const E &>>;
  static_assert(std::is_invocable_v<OnOk, const T &>);
  static_assert(std::is_invocable_v<OnErr, const E &>);
  if (res.IsOk()) {
    if constexpr (std::is_void_v<Ret>) {
      std::forward<OnOk>(on_ok)(res.Value());
      return;
    } else {
      return static_cast<Ret>(std::forward<OnOk>(on_ok)(res.Value()));
    }
  }
  if constexpr (std::is_void_v<Ret>) {
    std::forward<OnErr>(on_err)(res.Error());
    return;
  } else {
    return static_cast<Ret>(std::forward<OnErr>(on_err)(res.Error()));
  }
}

// Result<void, E>: OnOk() vs OnErr(const E&).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E, typename OnOk, typename OnErr>
constexpr auto Match(const Result<void, E> &res, OnOk &&on_ok, OnErr &&on_err)
    -> std::common_type_t<std::invoke_result_t<OnOk>,
                          std::invoke_result_t<OnErr, const E &>> {
  using Ret = std::common_type_t<std::invoke_result_t<OnOk>,
                                 std::invoke_result_t<OnErr, const E &>>;
  static_assert(std::is_invocable_v<OnOk>);
  static_assert(std::is_invocable_v<OnErr, const E &>);
  if (res.IsOk()) {
    if constexpr (std::is_void_v<Ret>) {
      std::forward<OnOk>(on_ok)();
      return;
    } else {
      return static_cast<Ret>(std::forward<OnOk>(on_ok)());
    }
  }
  if constexpr (std::is_void_v<Ret>) {
    std::forward<OnErr>(on_err)(res.Error());
    return;
  } else {
    return static_cast<Ret>(std::forward<OnErr>(on_err)(res.Error()));
  }
}

} // namespace fn
