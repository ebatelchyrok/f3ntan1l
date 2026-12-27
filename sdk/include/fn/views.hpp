#pragma once

// Lazy read-only views over contiguous spans for COFF/.obj plugins.
// Header-only, no allocation, no exceptions, no RTTI.
//
// Why not std::views: the STL adaptors can pull error machinery
// (_Xlength_error) into the COFF import table (see
// docs/sdk_native_api_design.md §5). These four views (filter, map, take,
// zip) cover the script-sized cases with plain pointers only.
//
// Views borrow: bind the underlying range to a named variable first, then
// iterate. Never iterate a view over a temporary.

#include <cstddef>
#include <span>
#include <type_traits>
#include <utility>

namespace fn::views {

template <typename T, typename P> class FilterView {
  std::span<T> s_{};
  P pred_{};

public:
  constexpr FilterView() noexcept = default;
  constexpr FilterView(std::span<T> s, P pred) noexcept(
      std::is_nothrow_move_constructible_v<P>)
      : s_(s), pred_(std::move(pred)) {}

  class Iterator {
    const FilterView *v_ = nullptr;
    size_t i_ = 0;

    void Skip() noexcept(std::is_nothrow_invocable_v<const P &, T &>) {
      while (i_ < v_->s_.size() && !v_->pred_(v_->s_[i_]))
        ++i_;
    }

  public:
    constexpr Iterator() noexcept = default;
    constexpr Iterator(const FilterView *v, size_t i) noexcept(
        std::is_nothrow_move_constructible_v<P>)
        : v_(v), i_(i) {
      if (v_ != nullptr)
        Skip();
    }

    constexpr T &operator*() const noexcept { return v_->s_[i_]; }
    constexpr T *operator->() const noexcept { return &v_->s_[i_]; }

    constexpr Iterator &operator++() noexcept(
        std::is_nothrow_invocable_v<const P &, T &>) {
      ++i_;
      Skip();
      return *this;
    }
    constexpr Iterator operator++(int) noexcept(
        std::is_nothrow_invocable_v<const P &, T &>) {
      Iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    constexpr bool operator==(const Iterator &o) const noexcept {
      return i_ == o.i_;
    }
  };

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Iterator begin() const noexcept(
      std::is_nothrow_move_constructible_v<P>) {
    return Iterator(this, 0);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Iterator end() const noexcept { return Iterator(this, s_.size()); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::span<T> base() const noexcept { return s_; }
};

template <typename T, typename F> class MapView {
  std::span<T> s_{};
  F func_{};

public:
  using Value = std::invoke_result_t<F, T &>;

  constexpr MapView() noexcept = default;
  constexpr MapView(std::span<T> s, F func) noexcept(
      std::is_nothrow_move_constructible_v<F>)
      : s_(s), func_(std::move(func)) {}

  class Iterator {
    const MapView *v_ = nullptr;
    size_t i_ = 0;

  public:
    constexpr Iterator() noexcept = default;
    constexpr Iterator(const MapView *v, size_t i) noexcept : v_(v), i_(i) {}

    constexpr Value operator*() const
        noexcept(std::is_nothrow_invocable_v<const F &, T &>) {
      return v_->func_(v_->s_[i_]);
    }

    constexpr Iterator &operator++() noexcept {
      ++i_;
      return *this;
    }
    constexpr Iterator operator++(int) noexcept {
      Iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    constexpr bool operator==(const Iterator &o) const noexcept {
      return i_ == o.i_;
    }
  };

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Iterator begin() const noexcept { return Iterator(this, 0); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Iterator end() const noexcept { return Iterator(this, s_.size()); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t size() const noexcept { return s_.size(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::span<T> base() const noexcept { return s_; }
};

template <typename T> class TakeView {
  std::span<T> s_{};

public:
  constexpr TakeView() noexcept = default;
  constexpr TakeView(std::span<T> s, size_t n) noexcept
      : s_(s.first(n < s.size() ? n : s.size())) {}

  constexpr T *begin() const noexcept { return s_.data(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T *end() const noexcept { return s_.data() + s_.size(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t size() const noexcept { return s_.size(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::span<T> base() const noexcept { return s_; }
};

template <typename A, typename B> class ZipView {
  std::span<A> a_{};
  std::span<B> b_{};
  size_t n_ = 0;

public:
  constexpr ZipView() noexcept = default;
  constexpr ZipView(std::span<A> a, std::span<B> b) noexcept
      : a_(a), b_(b), n_(a.size() < b.size() ? a.size() : b.size()) {}

  class Iterator {
    const ZipView *v_ = nullptr;
    size_t i_ = 0;

  public:
    constexpr Iterator() noexcept = default;
    constexpr Iterator(const ZipView *v, size_t i) noexcept : v_(v), i_(i) {}

    constexpr std::pair<A &, B &> operator*() const noexcept {
      return {v_->a_[i_], v_->b_[i_]};
    }

    constexpr Iterator &operator++() noexcept {
      ++i_;
      return *this;
    }
    constexpr Iterator operator++(int) noexcept {
      Iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    constexpr bool operator==(const Iterator &o) const noexcept {
      return i_ == o.i_;
    }
  };

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Iterator begin() const noexcept { return Iterator(this, 0); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Iterator end() const noexcept { return Iterator(this, n_); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t size() const noexcept { return n_; }
};

// Enumerate: (index, element&) pairs over a span, for `for (auto [i, x] : Enumerate(s))`.
template <typename T> class EnumerateView {
  std::span<T> s_;

public:
  struct Item {
    size_t index;
    T &value;
  };
  class Iterator {
    std::span<T> s_{};
    size_t i_ = 0;

  public:
    constexpr Iterator() noexcept = default;
    constexpr Iterator(std::span<T> s, size_t i) noexcept : s_(s), i_(i) {}
    constexpr Item operator*() const noexcept { return {i_, s_[i_]}; }
    constexpr Iterator &operator++() noexcept {
      ++i_;
      return *this;
    }
    constexpr bool operator==(const Iterator &o) const noexcept {
      return i_ == o.i_;
    }
  };
  constexpr explicit EnumerateView(std::span<T> s) noexcept : s_(s) {}
  constexpr Iterator begin() const noexcept { return Iterator(s_, 0); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Iterator end() const noexcept { return Iterator(s_, s_.size()); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t size() const noexcept { return s_.size(); }
};

// ---- factories ----

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
constexpr EnumerateView<T> Enumerate(std::span<T> s) noexcept {
  return EnumerateView<T>(s);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename P>
constexpr FilterView<T, P> Filter(std::span<T> s, P pred) noexcept(
    std::is_nothrow_move_constructible_v<P>) {
  return FilterView<T, P>(s, std::move(pred));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename F>
constexpr MapView<T, F> Map(std::span<T> s, F func) noexcept(
    std::is_nothrow_move_constructible_v<F>) {
  return MapView<T, F>(s, std::move(func));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
constexpr TakeView<T> Take(std::span<T> s, size_t n) noexcept {
  return TakeView<T>(s, n);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename A, typename B>
constexpr ZipView<A, B> Zip(std::span<A> a, std::span<B> b) noexcept {
  return ZipView<A, B>(a, b);
}

} // namespace fn::views
