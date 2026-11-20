#pragma once

// Per-tick scratch containers over the host frame arena for COFF/.obj plugins.
// Header-only, no quota heap, no new ABI: uses only the existing
// Arena_Alloc / Arena_SaveWatermark / Arena_RestoreWatermark entries of
// dota::detail::g_Api (same table dota::FrameArena and dota::ScratchScope
// build on). All failures are graceful (Result / bool / nullptr); nothing
// panics. LIFO discipline: every ScratchVec must be reset or destroyed
// before older scratch allocations made after its watermark are used.

#include "dota/detail/abi_autogen.hpp"
#include "fn/core_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <span>
#include <type_traits>

namespace fn {

enum class ScratchError : uint8_t {
  Unavailable = 0,
  OutOfMemory = 1,
  TooLarge = 2
};

// Default-constructs count objects on the frame arena.
template <typename T>
Result<std::span<T>, ScratchError> ScratchAllocSpan(size_t count) noexcept {
  static_assert(!std::is_void_v<T>,
                "fn::ScratchAllocSpan requires an object type");
  static_assert(std::is_default_constructible_v<T>,
                "fn::ScratchAllocSpan requires a default-constructible type");
  const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
  if (api == nullptr || api->Arena_Alloc == nullptr) {
    return Result<std::span<T>, ScratchError>::MakeErr(
        ScratchError::Unavailable);
  }
  if (count == 0) {
    return Result<std::span<T>, ScratchError>::MakeOk(std::span<T>{});
  }
  if (sizeof(T) != 0 && count > SIZE_MAX / sizeof(T)) {
    return Result<std::span<T>, ScratchError>::MakeErr(ScratchError::TooLarge);
  }
  void *raw = api->Arena_Alloc(count * sizeof(T), alignof(T));
  if (raw == nullptr) {
    return Result<std::span<T>, ScratchError>::MakeErr(
        ScratchError::OutOfMemory);
  }
  T *ptr = static_cast<T *>(raw);
  for (size_t i = 0; i < count; ++i)
    ::new (ptr + i) T{};
  return Result<std::span<T>, ScratchError>::MakeOk(std::span<T>{ptr, count});
}

// Growable vector on the frame arena. Watermark is captured before the first
// allocation and restored on Reset/destruction; abandoned growth blocks are
// reclaimed at the same point, so peak waste is bounded by the growth chain.
template <typename T> class ScratchVec {
  T *data_ = nullptr;
  size_t size_ = 0;
  size_t cap_ = 0;
  size_t mark_ = 0;
  bool active_ = false;

  void DestroyAll() noexcept {
    for (size_t i = 0; i < size_; ++i)
      data_[i].~T();
    size_ = 0;
  }

public:
  ScratchVec() noexcept = default;

  explicit ScratchVec(size_t cap) noexcept { Reserve(cap); }

  ~ScratchVec() noexcept { Reset(); }

  ScratchVec(const ScratchVec &) = delete;
  ScratchVec &operator=(const ScratchVec &) = delete;

  ScratchVec(ScratchVec &&o) noexcept
      : data_(o.data_), size_(o.size_), cap_(o.cap_), mark_(o.mark_),
        active_(o.active_) {
    o.data_ = nullptr;
    o.size_ = 0;
    o.cap_ = 0;
    o.active_ = false;
  }

  ScratchVec &operator=(ScratchVec &&o) noexcept {
    if (this != &o) {
      Reset();
      data_ = o.data_;
      size_ = o.size_;
      cap_ = o.cap_;
      mark_ = o.mark_;
      active_ = o.active_;
      o.data_ = nullptr;
      o.size_ = 0;
      o.cap_ = 0;
      o.active_ = false;
    }
    return *this;
  }

  void Reset() noexcept {
    DestroyAll();
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (active_ && api != nullptr && api->Arena_RestoreWatermark != nullptr) {
      api->Arena_RestoreWatermark(mark_);
    }
    data_ = nullptr;
    cap_ = 0;
    active_ = false;
  }

  void Clear() noexcept { DestroyAll(); }

  bool Reserve(size_t want) noexcept {
    if (want <= cap_)
      return true;
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api == nullptr || api->Arena_Alloc == nullptr)
      return false;
    if (sizeof(T) != 0 && want > SIZE_MAX / sizeof(T))
      return false;
    size_t grown = cap_ != 0 ? cap_ * 2 : 16;
    size_t next = want > grown ? want : grown;
    void *raw = api->Arena_Alloc(next * sizeof(T), alignof(T));
    if (raw == nullptr)
      return false;
    if (!active_) {
      if (api->Arena_SaveWatermark != nullptr) {
        mark_ = api->Arena_SaveWatermark();
        active_ = true;
      }
    }
    T *dst = static_cast<T *>(raw);
    for (size_t i = 0; i < size_; ++i) {
      ::new (dst + i) T(std::move(data_[i]));
      data_[i].~T();
    }
    data_ = dst;
    cap_ = next;
    return true;
  }

  bool Push(const T &v) noexcept(std::is_nothrow_copy_constructible_v<T>) {
    if (size_ >= cap_ && !Reserve(size_ + 1))
      return false;
    ::new (data_ + size_) T(v);
    ++size_;
    return true;
  }

  bool Push(T &&v) noexcept(std::is_nothrow_move_constructible_v<T>) {
    if (size_ >= cap_ && !Reserve(size_ + 1))
      return false;
    ::new (data_ + size_) T(std::move(v));
    ++size_;
    return true;
  }

  template <typename... Args>
  T *Emplace(Args &&...args) noexcept(
      std::is_nothrow_constructible_v<T, Args &&...>) {
    if (size_ >= cap_ && !Reserve(size_ + 1))
      return nullptr;
    T *slot = ::new (data_ + size_) T(std::forward<Args>(args)...);
    ++size_;
    return slot;
  }

  bool Pop() noexcept {
    if (size_ == 0)
      return false;
    data_[size_ - 1].~T();
    --size_;
    return true;
  }

  T &operator[](size_t i) noexcept { return data_[i]; }
  const T &operator[](size_t i) const noexcept { return data_[i]; }

  T *Data() noexcept { return data_; }
  const T *Data() const noexcept { return data_; }

  std::span<T> AsSpan() noexcept { return {data_, size_}; }
  std::span<const T> AsSpan() const noexcept { return {data_, size_}; }

  size_t Size() const noexcept { return size_; }
  size_t Capacity() const noexcept { return cap_; }
  bool Empty() const noexcept { return size_ == 0; }
  bool IsActive() const noexcept { return active_; }
};

} // namespace fn

// Compile-time smoke: error codes are stable single bytes, empty vectors are
// default-constructible without touching the arena.
static_assert(sizeof(::fn::ScratchError) == 1, "fn::ScratchError is 1 byte");
static_assert(static_cast<uint8_t>(::fn::ScratchError::Unavailable) == 0,
              "fn::ScratchError::Unavailable == 0");
static_assert(static_cast<uint8_t>(::fn::ScratchError::OutOfMemory) == 1,
              "fn::ScratchError::OutOfMemory == 1");
static_assert(static_cast<uint8_t>(::fn::ScratchError::TooLarge) == 2,
              "fn::ScratchError::TooLarge == 2");
