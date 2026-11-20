#pragma once

// Non-owning read-only view over a contiguous array (ptr + size).
//
// Zero allocation, trivially copyable, noexcept throughout: safe to use in
// both Direct .dll and CRT-free COFF .obj plugins. This is the human-facing
// return type for small queries (e.g. human::Team::Players) where the storage
// lifetime is documented at the call site (caller buffer or thread-local
// scratch — see the producing function).
//
// Unlike std::span this type is default-constructible to empty, compares by
// (data, size), and converts to std::span<const T> for interop with the
// existing Into()/Stream() APIs.

#include <cstddef>
#include <span>
#include <type_traits>

namespace fn {

template <typename T> class ArrayView {
  const T *ptr_ = nullptr;
  size_t n_ = 0;

public:
  constexpr ArrayView() noexcept = default;
  constexpr ArrayView(const T *ptr, size_t n) noexcept
      : ptr_((ptr != nullptr && n != 0) ? ptr : nullptr),
        n_((ptr != nullptr && n != 0) ? n : 0) {}
  template <size_t N>
  constexpr ArrayView(const T (&arr)[N]) noexcept : ptr_(arr), n_(N) {}
  constexpr ArrayView(std::span<const T> s) noexcept
      : ptr_(s.empty() ? nullptr : s.data()), n_(s.size()) {}

  constexpr const T *data() const noexcept { return ptr_; }
  constexpr size_t size() const noexcept { return n_; }
  constexpr bool empty() const noexcept { return n_ == 0; }
  constexpr explicit operator bool() const noexcept { return n_ != 0; }

  constexpr const T &operator[](size_t i) const noexcept { return ptr_[i]; }
  constexpr const T &front() const noexcept { return ptr_[0]; }
  constexpr const T &back() const noexcept { return ptr_[n_ - 1]; }

  constexpr const T *begin() const noexcept { return ptr_; }
  constexpr const T *end() const noexcept {
    return ptr_ != nullptr ? ptr_ + n_ : nullptr;
  }

  constexpr std::span<const T> span() const noexcept {
    return ptr_ != nullptr ? std::span<const T>(ptr_, n_)
                           : std::span<const T>{};
  }
  constexpr operator std::span<const T>() const noexcept { return span(); }

  constexpr ArrayView first(size_t m) const noexcept {
    return ArrayView(ptr_, m < n_ ? m : n_);
  }

  constexpr bool operator==(const ArrayView &) const noexcept = default;
};

static_assert(std::is_trivially_copyable_v<ArrayView<int>>,
              "fn::ArrayView must stay trivially copyable");
static_assert(sizeof(ArrayView<int>) == sizeof(void *) + sizeof(size_t),
              "fn::ArrayView must stay a ptr+size pair");

} // namespace fn
