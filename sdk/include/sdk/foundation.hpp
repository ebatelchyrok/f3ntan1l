// sdk/foundation.hpp — controlled No-CRT/STL foundation for COFF and DLL modules
#pragma once

#include <cstdint>
#include <cstddef>
#include <cstring>
#include <initializer_list>
#include <new>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

namespace sdk {

// ==================== 1. HOST-CONTROLLED RUNTIME TABLE ====================
struct HostRuntimeTable {
    void*   (*HeapAlloc)(size_t size, size_t align) = nullptr;
    void    (*HeapFree)(void* ptr, size_t size, size_t align) noexcept = nullptr;
    void*   (*ScratchAlloc)(size_t size, size_t align) = nullptr;

    int32_t (*FormatStr)(char* out_buf, size_t buf_cap, const char* fmt, ...) = nullptr;
    float   (*SinF)(float rad) = nullptr;
    float   (*CosF)(float rad) = nullptr;
    float   (*SqrtF)(float x) = nullptr;
    float   (*Atan2F)(float y, float x) = nullptr;

    void    (*Panic)(const char* reason, const char* file, int32_t line) = nullptr;
};

namespace detail {
    inline const HostRuntimeTable* g_Rt = nullptr;

    [[noreturn]] inline void TriggerPanic(const char* msg, const char* file, int32_t line) noexcept {
        if (g_Rt && g_Rt->Panic) {
            g_Rt->Panic(msg, file, line);
        }
        for (;;) {}
    }
} // namespace detail

inline void InitFoundationRuntime(const HostRuntimeTable* rt) noexcept {
    detail::g_Rt = rt;
}

#define SDK_ENSURE(cond, msg) \
    do { \
        if (!(cond)) [[unlikely]] { \
            ::sdk::detail::TriggerPanic(msg, __FILE__, __LINE__); \
        } \
    } while (0)

// ==================== 2. QUOTA & FRAME SCRATCH ALLOCATORS ====================
template <typename T>
struct QuotaAllocator {
    using value_type = T;

    constexpr QuotaAllocator() noexcept = default;
    template <typename U>
    constexpr QuotaAllocator(const QuotaAllocator<U>&) noexcept {}

    [[nodiscard]] T* allocate(size_t n) const {
        SDK_ENSURE(detail::g_Rt != nullptr && detail::g_Rt->HeapAlloc != nullptr,
                   "HostRuntimeTable::HeapAlloc not initialized");
        SDK_ENSURE(n <= (SIZE_MAX / sizeof(T)), "Allocation size overflow");
        void* p = detail::g_Rt->HeapAlloc(n * sizeof(T), alignof(T));
        SDK_ENSURE(p != nullptr, "Plugin memory quota exceeded");
        return static_cast<T*>(p);
    }

    void deallocate(T* p, size_t n) const noexcept {
        if (p && detail::g_Rt && detail::g_Rt->HeapFree) {
            detail::g_Rt->HeapFree(p, n * sizeof(T), alignof(T));
        }
    }

    template <typename U>
    constexpr bool operator==(const QuotaAllocator<U>&) const noexcept { return true; }
};

template <typename T>
struct FrameScratchAllocator {
    using value_type = T;

    constexpr FrameScratchAllocator() noexcept = default;
    template <typename U>
    constexpr FrameScratchAllocator(const FrameScratchAllocator<U>&) noexcept {}

    [[nodiscard]] T* allocate(size_t n) const {
        SDK_ENSURE(detail::g_Rt != nullptr && detail::g_Rt->ScratchAlloc != nullptr,
                   "HostRuntimeTable::ScratchAlloc not initialized");
        SDK_ENSURE(n <= (SIZE_MAX / sizeof(T)), "Scratch allocation overflow");
        void* p = detail::g_Rt->ScratchAlloc(n * sizeof(T), alignof(T));
        SDK_ENSURE(p != nullptr, "Frame scratch arena exhausted");
        return static_cast<T*>(p);
    }

    void deallocate(T*, size_t) const noexcept {} // Freed in O(1) at end of tick

    template <typename U>
    constexpr bool operator==(const FrameScratchAllocator<U>&) const noexcept { return true; }
};

// ==================== 3. SBO VECTOR WITH BOUNDS CHECKS ====================
template <typename T, size_t InlineCapacity = 16, typename Alloc = QuotaAllocator<T>>
class Vector {
    static_assert(std::is_trivially_copyable_v<T>, "Use trivially copyable / handle types inside sdk::Vector");

    alignas(T) uint8_t inline_storage_[InlineCapacity * sizeof(T)]{};
    T*       data_ = reinterpret_cast<T*>(inline_storage_);
    uint32_t size_ = 0;
    uint32_t cap_  = static_cast<uint32_t>(InlineCapacity);
    [[no_unique_address]] Alloc alloc_{};

    bool IsInline() const noexcept {
        return data_ == reinterpret_cast<const T*>(inline_storage_);
    }

    void Grow(uint32_t min_cap) {
        uint32_t new_cap = cap_ * 2u;
        if (new_cap < min_cap) new_cap = min_cap;
        T* new_buf = alloc_.allocate(new_cap);
        if (size_ > 0) std::memcpy(new_buf, data_, size_ * sizeof(T));
        if (!IsInline()) alloc_.deallocate(data_, cap_);
        data_ = new_buf;
        cap_  = new_cap;
    }

public:
    constexpr Vector() noexcept = default;

    Vector(std::initializer_list<T> init) {
        Reserve(static_cast<uint32_t>(init.size()));
        for (const T& v : init) Push(v);
    }

    ~Vector() noexcept {
        if (!IsInline()) alloc_.deallocate(data_, cap_);
    }

    Vector(const Vector& o) {
        Reserve(o.size_);
        if (o.size_ > 0) std::memcpy(data_, o.data_, o.size_ * sizeof(T));
        size_ = o.size_;
    }

    Vector& operator=(const Vector& o) {
        if (this != &o) {
            Clear();
            Reserve(o.size_);
            if (o.size_ > 0) std::memcpy(data_, o.data_, o.size_ * sizeof(T));
            size_ = o.size_;
        }
        return *this;
    }

    Vector(Vector&& o) noexcept {
        if (o.IsInline()) {
            data_ = reinterpret_cast<T*>(inline_storage_);
            cap_  = static_cast<uint32_t>(InlineCapacity);
            size_ = o.size_;
            if (size_ > 0) std::memcpy(data_, o.data_, size_ * sizeof(T));
        } else {
            data_ = o.data_;
            size_ = o.size_;
            cap_  = o.cap_;
            o.data_ = reinterpret_cast<T*>(o.inline_storage_);
            o.cap_  = static_cast<uint32_t>(InlineCapacity);
        }
        o.size_ = 0;
    }

    Vector& operator=(Vector&& o) noexcept {
        if (this != &o) {
            if (!IsInline()) alloc_.deallocate(data_, cap_);
            if (o.IsInline()) {
                data_ = reinterpret_cast<T*>(inline_storage_);
                cap_  = static_cast<uint32_t>(InlineCapacity);
                size_ = o.size_;
                if (size_ > 0) std::memcpy(data_, o.data_, size_ * sizeof(T));
            } else {
                data_ = o.data_;
                size_ = o.size_;
                cap_  = o.cap_;
                o.data_ = reinterpret_cast<T*>(o.inline_storage_);
                o.cap_  = static_cast<uint32_t>(InlineCapacity);
            }
            o.size_ = 0;
        }
        return *this;
    }

    void Reserve(uint32_t n) {
        if (n > cap_) Grow(n);
    }
    void Clear() noexcept { size_ = 0; }

    void Push(const T& val) {
        if (size_ >= cap_) Grow(cap_ + 1);
        data_[size_++] = val;
    }

    void Pop() {
        SDK_ENSURE(size_ > 0, "Vector::Pop on empty vector");
        --size_;
    }

    T& operator[](size_t idx) {
        SDK_ENSURE(idx < size_, "Vector index out of bounds");
        return data_[idx];
    }

    const T& operator[](size_t idx) const {
        SDK_ENSURE(idx < size_, "Vector index out of bounds");
        return data_[idx];
    }

    uint32_t Size() const noexcept { return size_; }
    size_t   size() const noexcept { return size_; }
    bool     Empty() const noexcept { return size_ == 0; }

    T& Front() noexcept {
        SDK_ENSURE(size_ > 0, "Vector::Front on empty vector");
        return data_[0];
    }
    const T& Front() const noexcept {
        SDK_ENSURE(size_ > 0, "Vector::Front on empty vector");
        return data_[0];
    }

    T& Back() noexcept {
        SDK_ENSURE(size_ > 0, "Vector::Back on empty vector");
        return data_[size_ - 1];
    }
    const T& Back() const noexcept {
        SDK_ENSURE(size_ > 0, "Vector::Back on empty vector");
        return data_[size_ - 1];
    }

    bool Contains(const T& v) const noexcept {
        for (uint32_t i = 0; i < size_; ++i) {
            if (data_[i] == v) return true;
        }
        return false;
    }

    void RemoveSwap(size_t idx) noexcept {
        SDK_ENSURE(idx < size_, "Vector::RemoveSwap index out of bounds");
        --size_;
        if (idx < size_) {
            data_[idx] = data_[size_];
        }
    }

    std::span<const T> AsSpan() const noexcept { return {data_, size_}; }

    T*       begin() noexcept { return data_; }
    T*       end() noexcept { return data_ + size_; }
    const T* begin() const noexcept { return data_; }
    const T* end() const noexcept { return data_ + size_; }

    operator std::span<T>() noexcept { return {data_, size_}; }
    operator std::span<const T>() const noexcept { return {data_, size_}; }
};

template <typename T, size_t InlineN = 32>
using TempVector = Vector<T, InlineN, FrameScratchAllocator<T>>;

// ==================== 4. SCRATCH ARENA STRING FORMATTING ====================
template <typename... Args>
inline std::string_view FormatTemp(const char* fmt, Args... args) {
    char* buf = FrameScratchAllocator<char>{}.allocate(256);
    SDK_ENSURE(detail::g_Rt && detail::g_Rt->FormatStr, "HostRuntimeTable::FormatStr not initialized");
    int32_t len = detail::g_Rt->FormatStr(buf, 256, fmt, args...);
    return (len > 0) ? std::string_view(buf, static_cast<size_t>(len)) : std::string_view{};
}

} // namespace sdk
