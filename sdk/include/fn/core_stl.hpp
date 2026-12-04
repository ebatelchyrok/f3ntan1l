#pragma once

#include <coroutine>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <initializer_list>
#include <iterator>
#include <new>
#include <optional>
#include <ranges>
#include <span>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

namespace fn {

template <typename T>
class Option;

template <typename T, typename E = std::string_view>
class Result;

template <typename T>
struct OkValue;

template <typename E>
struct ErrValue;

// ==================== 1. HOST MICRO-CRT TABLE ====================
struct CrtApi {
    void*   (*QuotaAlloc)(size_t size, size_t align) = nullptr;
    void    (*QuotaFree)(void* ptr, size_t size, size_t align) noexcept = nullptr;
    void*   (*ScratchAlloc)(size_t size, size_t align) = nullptr;

    double  (*NanoTime)() = nullptr;
    float   (*GameTime)() = nullptr;
    int32_t (*FormatStr)(char* dst, size_t cap, const char* fmt, ...) = nullptr;
    int32_t (*VFormat)(char* dst, size_t cap, const char* fmt, void* va_args) = nullptr;

    float   (*Sin)(float x) = nullptr;
    float   (*Cos)(float x) = nullptr;
    float   (*Sqrt)(float x) = nullptr;
    float   (*Atan2)(float y, float x) = nullptr;

    void    (*Panic)(const char* msg, const char* file, int32_t line) = nullptr;
};

namespace detail {
    inline const CrtApi* g_Crt = nullptr;

    [[noreturn]] inline void PanicAbort(const char* msg, const char* file, int32_t line) noexcept {
        if (g_Crt && g_Crt->Panic) {
            g_Crt->Panic(msg, file, line);
        }
        for (;;) {}
    }

    template <typename T>
    struct IsStdOptional : std::false_type {};
    template <typename T>
    struct IsStdOptional<std::optional<T>> : std::true_type {};

    template <typename Ret>
    struct AndThenTraits {
        static constexpr bool kNothrow =
            std::is_nothrow_default_constructible_v<Ret> && std::is_nothrow_move_constructible_v<Ret>;
    };
    template <typename U>
    struct AndThenTraits<std::optional<U>> {
        static constexpr bool kNothrow = std::is_nothrow_move_constructible_v<U>;
    };
    template <>
    struct AndThenTraits<void> {
        static constexpr bool kNothrow = true;
    };
} // namespace detail

inline void InitCrt(const CrtApi* crt) noexcept {
    detail::g_Crt = crt;
}

#define FN_ASSERT(cond, msg) \
    do { \
        if (!(cond)) [[unlikely]] { \
            ::fn::detail::PanicAbort(msg, __FILE__, __LINE__); \
        } \
    } while (0)

#ifndef NX_ASSERT
#define NX_ASSERT(cond, msg) FN_ASSERT(cond, msg)
#endif

// ==================== 2. CONTROLLED MEMORY POLICIES ====================
struct QuotaPolicy {
    static void* Alloc(size_t bytes, size_t align) {
        FN_ASSERT(detail::g_Crt && detail::g_Crt->QuotaAlloc, "fn::CrtApi::QuotaAlloc not initialized");
        void* p = detail::g_Crt->QuotaAlloc(bytes, align);
        FN_ASSERT(p != nullptr, "Plugin heap quota exceeded");
        return p;
    }
    static void Free(void* p, size_t bytes, size_t align) noexcept {
        if (p && detail::g_Crt && detail::g_Crt->QuotaFree) {
            detail::g_Crt->QuotaFree(p, bytes, align);
        }
    }
};

struct ScratchPolicy {
    static void* Alloc(size_t bytes, size_t align) {
        FN_ASSERT(detail::g_Crt && detail::g_Crt->ScratchAlloc, "fn::CrtApi::ScratchAlloc not initialized");
        void* p = detail::g_Crt->ScratchAlloc(bytes, align);
        FN_ASSERT(p != nullptr, "Per-tick scratch arena exhausted");
        return p;
    }
    static void Free(void*, size_t, size_t) noexcept {}
};

namespace detail {
    inline void* QuotaAllocThunk(void*, size_t sz, size_t al) noexcept {
        return (g_Crt && g_Crt->QuotaAlloc) ? g_Crt->QuotaAlloc(sz, al) : nullptr;
    }
    inline void QuotaFreeThunk(void*, void* p, size_t sz, size_t al) noexcept {
        if (p && g_Crt && g_Crt->QuotaFree) {
            g_Crt->QuotaFree(p, sz, al);
        }
    }
    inline void* ScratchAllocThunk(void*, size_t sz, size_t al) noexcept {
        return (g_Crt && g_Crt->ScratchAlloc) ? g_Crt->ScratchAlloc(sz, al) : nullptr;
    }
    inline void ScratchFreeThunk(void*, void*, size_t, size_t) noexcept {}

    enum class CoroAllocKind : uint8_t {
        Scratch = 1,
        Quota   = 2,
        Static  = 3,
    };

    struct alignas(16) CoroMemHeader {
        uint64_t      magic = 0;
        uint32_t      total_bytes = 0;
        uint16_t      hdr_offset = 0;
        uint8_t       slot_index = 0;
        CoroAllocKind kind = CoroAllocKind::Scratch;
    };
    static_assert(sizeof(CoroMemHeader) == 16);

    inline constexpr uint64_t kCoroHeaderMagic = 0x464E434F524F3031ULL;

    struct CoroFallbackPool {
        static constexpr size_t kSlots = 16;
        static constexpr size_t kSlotBytes = 1024;
        alignas(16) uint8_t mem[kSlots][kSlotBytes]{};
        bool used[kSlots]{};
    };

    inline CoroFallbackPool g_CoroFallbackPool{};

    inline void* CoroFrameAlloc(size_t sz, size_t align, bool panic_on_oom = false) noexcept {
        const size_t al = align < 16 ? 16 : align;
        const size_t hdr_pad = (sizeof(CoroMemHeader) + al - 1) & ~(al - 1);
        const size_t total = sz + hdr_pad;

        auto finalize = [hdr_pad, total](void* raw, CoroAllocKind kind, uint8_t slot_idx) noexcept -> void* {
            uint8_t* base = static_cast<uint8_t*>(raw);
            uint8_t* user = base + hdr_pad;
            auto* hdr = reinterpret_cast<CoroMemHeader*>(user - sizeof(CoroMemHeader));
            hdr->magic       = kCoroHeaderMagic;
            hdr->total_bytes = static_cast<uint32_t>(total);
            hdr->hdr_offset  = static_cast<uint16_t>(hdr_pad);
            hdr->slot_index  = slot_idx;
            hdr->kind        = kind;
            return user;
        };

        if (g_Crt && g_Crt->ScratchAlloc) {
            if (void* raw = g_Crt->ScratchAlloc(total, al)) {
                return finalize(raw, CoroAllocKind::Scratch, 0);
            }
        }
        if (g_Crt && g_Crt->QuotaAlloc) {
            if (void* raw = g_Crt->QuotaAlloc(total, al)) {
                return finalize(raw, CoroAllocKind::Quota, 0);
            }
        }
        if (total <= CoroFallbackPool::kSlotBytes && al <= 16) {
            for (size_t i = 0; i < CoroFallbackPool::kSlots; ++i) {
                if (!g_CoroFallbackPool.used[i]) {
                    g_CoroFallbackPool.used[i] = true;
                    return finalize(g_CoroFallbackPool.mem[i], CoroAllocKind::Static, static_cast<uint8_t>(i));
                }
            }
        }
        if (panic_on_oom) {
            PanicAbort("Coroutine frame allocation failed", __FILE__, __LINE__);
        }
        return nullptr;
    }

    inline void CoroFrameFree(void* user_ptr, size_t /*sz*/, size_t /*align*/) noexcept {
        if (!user_ptr) return;
        auto* hdr = reinterpret_cast<CoroMemHeader*>(static_cast<uint8_t*>(user_ptr) - sizeof(CoroMemHeader));
        if (hdr->magic != kCoroHeaderMagic) return;
        hdr->magic = 0;
        if (hdr->kind == CoroAllocKind::Quota) {
            if (g_Crt && g_Crt->QuotaFree) {
                void* raw = static_cast<uint8_t*>(user_ptr) - hdr->hdr_offset;
                g_Crt->QuotaFree(raw, hdr->total_bytes, hdr->hdr_offset);
            }
        } else if (hdr->kind == CoroAllocKind::Static) {
            if (hdr->slot_index < CoroFallbackPool::kSlots) {
                g_CoroFallbackPool.used[hdr->slot_index] = false;
            }
        }
    }
} // namespace detail

struct Allocator {
    struct VTable {
        void* (*alloc)(void* ctx, size_t size, size_t align) noexcept = nullptr;
        void  (*free)(void* ctx, void* ptr, size_t size, size_t align) noexcept = nullptr;
    };

    void*         ctx = nullptr;
    const VTable* vt  = nullptr;

    static constexpr VTable kQuotaVTable{&detail::QuotaAllocThunk, &detail::QuotaFreeThunk};
    static constexpr VTable kScratchVTable{&detail::ScratchAllocThunk, &detail::ScratchFreeThunk};

    static constexpr Allocator Quota() noexcept { return Allocator{nullptr, &kQuotaVTable}; }
    static constexpr Allocator Scratch() noexcept { return Allocator{nullptr, &kScratchVTable}; }

    constexpr bool IsValid() const noexcept { return vt != nullptr && vt->alloc != nullptr; }
    constexpr explicit operator bool() const noexcept { return IsValid(); }

    void* Alloc(size_t sz, size_t al = alignof(std::max_align_t)) const noexcept {
        if (!vt || !vt->alloc) return nullptr;
        return vt->alloc(ctx, sz, al);
    }

    void Free(void* p, size_t sz, size_t al = alignof(std::max_align_t)) const noexcept {
        if (p && vt && vt->free) {
            vt->free(ctx, p, sz, al);
        }
    }

    template <typename T, typename... Args>
    T* Create(Args&&... args) const noexcept {
        void* p = Alloc(sizeof(T), alignof(T));
        if (!p) return nullptr;
        return ::new (p) T(std::forward<Args>(args)...);
    }

    template <typename T>
    void Destroy(T* p) const noexcept {
        if (!p) return;
        p->~T();
        Free(p, sizeof(T), alignof(T));
    }
};
static_assert(sizeof(Allocator) == 2 * sizeof(void*), "fn::Allocator must be a 16-byte POD on x64");
static_assert(std::is_trivially_copyable_v<Allocator>, "fn::Allocator must be trivially copyable POD");

// ==================== 3. MONADIC OPTION<T>, RESULT<T, E>, OK/ERR, ZIP & CO_AWAIT ====================
template <typename T>
struct OkValue {
    T value;
};

template <>
struct OkValue<void> {};

template <typename E>
struct ErrValue {
    E error;
};

template <typename T>
constexpr OkValue<std::decay_t<T>> Ok(T&& val) noexcept(
    std::is_nothrow_constructible_v<std::decay_t<T>, T&&>) {
    return OkValue<std::decay_t<T>>{std::forward<T>(val)};
}

constexpr OkValue<void> Ok() noexcept {
    return {};
}

template <typename E>
constexpr ErrValue<std::decay_t<E>> Err(E&& err) noexcept(
    std::is_nothrow_constructible_v<std::decay_t<E>, E&&>) {
    return ErrValue<std::decay_t<E>>{std::forward<E>(err)};
}

template <typename T>
class Option {
    alignas(T) uint8_t storage_[sizeof(T)]{};
    bool has_ = false;

    T*       Ptr() noexcept { return reinterpret_cast<T*>(storage_); }
    const T* Ptr() const noexcept { return reinterpret_cast<const T*>(storage_); }

public:
    using value_type = T;

    struct promise_type;

    struct CoroCarrier {
        std::coroutine_handle<promise_type> h{};
        operator Option() && noexcept { return Option::FromCoro(h); }
        operator Option() const& noexcept { return Option::FromCoro(h); }
    };

    struct promise_type {
        Option result{};

        static void* operator new(std::size_t sz) noexcept {
            return detail::CoroFrameAlloc(sz, alignof(std::max_align_t), false);
        }
        static void* operator new(std::size_t sz, std::align_val_t al) noexcept {
            return detail::CoroFrameAlloc(sz, static_cast<size_t>(al), false);
        }
        static void operator delete(void* p, std::size_t sz) noexcept {
            detail::CoroFrameFree(p, sz, alignof(std::max_align_t));
        }
        static void operator delete(void* p, std::size_t sz, std::align_val_t al) noexcept {
            detail::CoroFrameFree(p, sz, static_cast<size_t>(al));
        }
        static Option get_return_object_on_allocation_failure() noexcept {
            return {};
        }

        CoroCarrier get_return_object() noexcept {
            return CoroCarrier{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }

        void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
            result = Option(std::move(v));
        }
        void return_value(Option o) noexcept(std::is_nothrow_move_constructible_v<T>) {
            result = std::move(o);
        }
        void return_value(std::nullopt_t) noexcept {
            result.Reset();
        }
        void unhandled_exception() noexcept {}
    };

    __declspec(noinline) static Option FromCoro(std::coroutine_handle<promise_type> h) noexcept {
        if (!h) return {};
        h.resume();
        Option out = std::move(h.promise().result);
        h.destroy();
        return out;
    }

    struct ConstAwaiter {
        const Option& opt;
        bool await_ready() const noexcept { return opt.has_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        const T& await_resume() const noexcept { return *opt.Ptr(); }
    };

    struct MutAwaiter {
        Option& opt;
        bool await_ready() const noexcept { return opt.has_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        T& await_resume() noexcept { return *opt.Ptr(); }
    };

    struct MoveAwaiter {
        Option&& opt;
        bool await_ready() const noexcept { return opt.has_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        T await_resume() noexcept(std::is_nothrow_move_constructible_v<T>) {
            return std::move(*opt.Ptr());
        }
    };

    ConstAwaiter operator co_await() const& noexcept { return ConstAwaiter{*this}; }
    MutAwaiter   operator co_await() & noexcept { return MutAwaiter{*this}; }
    MoveAwaiter  operator co_await() && noexcept { return MoveAwaiter{std::move(*this)}; }

    constexpr Option() noexcept = default;
    constexpr Option(std::nullopt_t) noexcept {}
    Option(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T>
        : has_(true) { ::new (storage_) T(v); }
    Option(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>)
        requires std::is_move_constructible_v<T>
        : has_(true) { ::new (storage_) T(std::move(v)); }
    Option(const std::optional<T>& o) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T>
        : has_(o.has_value()) {
        if (has_) ::new (storage_) T(*o);
    }
    Option(std::optional<T>&& o) noexcept(std::is_nothrow_move_constructible_v<T>)
        requires std::is_move_constructible_v<T>
        : has_(o.has_value()) {
        if (has_) ::new (storage_) T(std::move(*o));
    }
    ~Option() requires std::is_trivially_destructible_v<T> = default;
    ~Option() noexcept { Reset(); }

    Option(const Option& o) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T>
        : has_(o.has_) {
        if (has_) ::new (storage_) T(*o.Ptr());
    }
    Option(Option&& o) noexcept(std::is_nothrow_move_constructible_v<T>)
        requires std::is_move_constructible_v<T>
        : has_(o.has_) {
        if (has_) ::new (storage_) T(std::move(*o.Ptr()));
    }

    Option& operator=(const Option& o) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        if (this != &o) {
            Reset();
            if (o.has_) {
                ::new (storage_) T(*o.Ptr());
                has_ = true;
            }
        }
        return *this;
    }
    Option& operator=(Option&& o) noexcept(std::is_nothrow_move_constructible_v<T>)
        requires std::is_move_constructible_v<T> {
        if (this != &o) {
            Reset();
            if (o.has_) {
                ::new (storage_) T(std::move(*o.Ptr()));
                has_ = true;
            }
        }
        return *this;
    }
    Option& operator=(std::nullopt_t) noexcept {
        Reset();
        return *this;
    }

    void Reset() noexcept {
        if (has_) {
            Ptr()->~T();
            has_ = false;
        }
    }

    constexpr explicit operator bool() const noexcept { return has_; }
    constexpr bool HasValue() const noexcept { return has_; }

    T&       Value() noexcept { FN_ASSERT(has_, "Unwrapping empty Option"); return *Ptr(); }
    const T& Value() const noexcept { FN_ASSERT(has_, "Unwrapping empty Option"); return *Ptr(); }
    T&       operator*() noexcept { return Value(); }
    const T& operator*() const noexcept { return Value(); }
    T*       operator->() noexcept { return &Value(); }
    const T* operator->() const noexcept { return &Value(); }

    T ValueOr(T fallback) const& noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        return has_ ? *Ptr() : std::move(fallback);
    }
    T ValueOr(T fallback) && noexcept(std::is_nothrow_move_constructible_v<T>) {
        return has_ ? std::move(*Ptr()) : std::move(fallback);
    }

    bool operator==(const Option& o) const noexcept(noexcept(*Ptr() == *o.Ptr()))
        requires (requires(const T& a, const T& b) { { a == b } -> std::convertible_to<bool>; }) {
        if (has_ != o.has_) return false;
        return !has_ || (*Ptr() == *o.Ptr());
    }
    bool operator==(const T& v) const noexcept(noexcept(*Ptr() == v))
        requires (requires(const T& a, const T& b) { { a == b } -> std::convertible_to<bool>; }) {
        return has_ && (*Ptr() == v);
    }

    template <typename Pred>
    Option Filter(Pred&& pred) const& {
        if (has_ && pred(*Ptr())) return *Ptr();
        return {};
    }
    template <typename Pred>
    Option Filter(Pred&& pred) && {
        if (has_ && pred(*Ptr())) return std::move(*Ptr());
        return {};
    }

    template <typename FnT>
    auto Map(FnT&& fn) const& -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>> {
        if (has_) return fn(*Ptr());
        return {};
    }
    template <typename FnT>
    auto Map(FnT&& fn) && -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>> {
        if (has_) return fn(std::move(*Ptr()));
        return {};
    }

    template <typename FnT>
    auto AndThen(FnT&& fn) const& noexcept(
        std::is_nothrow_invocable_v<FnT, const T&> &&
        detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>>::kNothrow) {
        using RawRet = std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>;
        if constexpr (std::is_void_v<RawRet>) {
            if (has_) fn(*Ptr());
        } else if constexpr (detail::IsStdOptional<RawRet>::value) {
            using OutOpt = Option<typename RawRet::value_type>;
            if (has_) return OutOpt(fn(*Ptr()));
            return OutOpt{};
        } else {
            if (has_) return fn(*Ptr());
            return RawRet{};
        }
    }
    template <typename FnT>
    auto AndThen(FnT&& fn) && noexcept(
        std::is_nothrow_invocable_v<FnT, T&&> &&
        detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>>::kNothrow) {
        using RawRet = std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>;
        if constexpr (std::is_void_v<RawRet>) {
            if (has_) fn(std::move(*Ptr()));
        } else if constexpr (detail::IsStdOptional<RawRet>::value) {
            using OutOpt = Option<typename RawRet::value_type>;
            if (has_) return OutOpt(fn(std::move(*Ptr())));
            return OutOpt{};
        } else {
            if (has_) return fn(std::move(*Ptr()));
            return RawRet{};
        }
    }

    template <typename FnT>
    Option OrElse(FnT&& fn) const& noexcept(
        std::is_nothrow_copy_constructible_v<T> &&
        std::is_nothrow_invocable_v<FnT> &&
        (std::is_void_v<std::invoke_result_t<FnT>> ||
         std::is_nothrow_constructible_v<Option, std::invoke_result_t<FnT>>)) {
        if (has_) return *this;
        using Ret = std::invoke_result_t<FnT>;
        if constexpr (std::is_void_v<Ret>) {
            fn();
            return {};
        } else {
            return fn();
        }
    }
    template <typename FnT>
    Option OrElse(FnT&& fn) && noexcept(
        std::is_nothrow_move_constructible_v<T> &&
        std::is_nothrow_invocable_v<FnT> &&
        (std::is_void_v<std::invoke_result_t<FnT>> ||
         std::is_nothrow_constructible_v<Option, std::invoke_result_t<FnT>>)) {
        if (has_) return std::move(*this);
        using Ret = std::invoke_result_t<FnT>;
        if constexpr (std::is_void_v<Ret>) {
            fn();
            return {};
        } else {
            return fn();
        }
    }

    template <typename FnT>
    const Option& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
        if (has_) fn(*Ptr());
        return *this;
    }
    template <typename FnT>
    Option&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
        if (has_) fn(*Ptr());
        return std::move(*this);
    }
};

namespace detail {
    template <typename T>
    struct IsFnOption : std::false_type {};
    template <typename T>
    struct IsFnOption<Option<T>> : std::true_type {};

    template <typename T>
    struct IsFnResult : std::false_type {};
    template <typename T, typename E>
    struct IsFnResult<Result<T, E>> : std::true_type {};

    template <typename T>
    struct IsFnErrValue : std::false_type {};
    template <typename E>
    struct IsFnErrValue<ErrValue<E>> : std::true_type {};

    template <typename T>
    constexpr const T& ForwardOptionVal(const Option<T>& o) noexcept { return *o; }
    template <typename T>
    constexpr T& ForwardOptionVal(Option<T>& o) noexcept { return *o; }
    template <typename T>
    constexpr T&& ForwardOptionVal(Option<T>&& o) noexcept { return std::move(*o); }
} // namespace detail

// Pure C++20 aggregate Tuple (1..8 elements) so structured bindings inside coroutines
// stay member-wise and emit zero __CxxFrameHandler4 unwind tables in COFF .obj mode.
template <typename... Ts>
struct Tuple;

template <typename... Ts>
Tuple(Ts...) -> Tuple<Ts...>;

template <typename T0>
struct Tuple<T0> {
    T0 _0;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0> ToStdTuple() const& requires std::is_copy_constructible_v<T0> { return {_0}; }
    constexpr std::tuple<T0> ToStdTuple() && { return {std::move(_0)}; }
    constexpr operator std::tuple<T0>() const& requires std::is_copy_constructible_v<T0> { return ToStdTuple(); }
    constexpr operator std::tuple<T0>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1>
struct Tuple<T0, T1> {
    T0 _0; T1 _1;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1>) { return {_0, _1}; }
    constexpr std::tuple<T0, T1> ToStdTuple() && { return {std::move(_0), std::move(_1)}; }
    constexpr operator std::tuple<T0, T1>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1>) { return ToStdTuple(); }
    constexpr operator std::tuple<T0, T1>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2>
struct Tuple<T0, T1, T2> {
    T0 _0; T1 _1; T2 _2;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2>) { return {_0, _1, _2}; }
    constexpr std::tuple<T0, T1, T2> ToStdTuple() && { return {std::move(_0), std::move(_1), std::move(_2)}; }
    constexpr operator std::tuple<T0, T1, T2>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2>) { return ToStdTuple(); }
    constexpr operator std::tuple<T0, T1, T2>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3>
struct Tuple<T0, T1, T2, T3> {
    T0 _0; T1 _1; T2 _2; T3 _3;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3>) {
        return {_0, _1, _2, _3};
    }
    constexpr std::tuple<T0, T1, T2, T3> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4>
struct Tuple<T0, T1, T2, T3, T4> {
    T0 _0; T1 _1; T2 _2; T3 _3; T4 _4;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3, T4> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4>) {
        return {_0, _1, _2, _3, _4};
    }
    constexpr std::tuple<T0, T1, T2, T3, T4> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3), std::move(_4)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
struct Tuple<T0, T1, T2, T3, T4, T5> {
    T0 _0; T1 _1; T2 _2; T3 _3; T4 _4; T5 _5;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3, T4, T5> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5>) {
        return {_0, _1, _2, _3, _4, _5};
    }
    constexpr std::tuple<T0, T1, T2, T3, T4, T5> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3), std::move(_4), std::move(_5)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
struct Tuple<T0, T1, T2, T3, T4, T5, T6> {
    T0 _0; T1 _1; T2 _2; T3 _3; T4 _4; T5 _5; T6 _6;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6>) {
        return {_0, _1, _2, _3, _4, _5, _6};
    }
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3), std::move(_4), std::move(_5),
                std::move(_6)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5, T6>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5, T6>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
struct Tuple<T0, T1, T2, T3, T4, T5, T6, T7> {
    T0 _0; T1 _1; T2 _2; T3 _3; T4 _4; T5 _5; T6 _6; T7 _7;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6, T7> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6> && std::is_copy_constructible_v<T7>) {
        return {_0, _1, _2, _3, _4, _5, _6, _7};
    }
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6, T7> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3), std::move(_4), std::move(_5),
                std::move(_6), std::move(_7)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5, T6, T7>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6> && std::is_copy_constructible_v<T7>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5, T6, T7>() && { return std::move(*this).ToStdTuple(); }
};

template <typename... Opts>
requires (sizeof...(Opts) >= 1 && sizeof...(Opts) <= 8 &&
          (detail::IsFnOption<std::remove_cvref_t<Opts>>::value && ...))
constexpr auto Zip(Opts&&... opts) noexcept(
    noexcept(Tuple<std::remove_cvref_t<typename std::remove_cvref_t<Opts>::value_type>...>{
        detail::ForwardOptionVal(std::forward<Opts>(opts))...}) &&
    std::is_nothrow_move_constructible_v<
        Tuple<std::remove_cvref_t<typename std::remove_cvref_t<Opts>::value_type>...>>)
    -> Option<Tuple<std::remove_cvref_t<typename std::remove_cvref_t<Opts>::value_type>...>> {
    using TupleT = Tuple<std::remove_cvref_t<typename std::remove_cvref_t<Opts>::value_type>...>;
    if ((opts.HasValue() && ...)) {
        return Option<TupleT>(TupleT{detail::ForwardOptionVal(std::forward<Opts>(opts))...});
    }
    return {};
}

namespace detail {
    template <typename T, typename E, typename PromiseT>
    struct ResAwaitConst {
        const Result<T, E>& res;
        PromiseT&           promise;

        bool await_ready() const noexcept { return res.IsOk(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetErr(res.Error());
        }
        decltype(auto) await_resume() const noexcept {
            if constexpr (!std::is_void_v<T>) {
                return res.Value();
            }
        }
    };

    template <typename T, typename E, typename PromiseT>
    struct ResAwaitMut {
        Result<T, E>& res;
        PromiseT&     promise;

        bool await_ready() const noexcept { return res.IsOk(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetErr(res.Error());
        }
        decltype(auto) await_resume() noexcept {
            if constexpr (!std::is_void_v<T>) {
                return res.Value();
            }
        }
    };

    template <typename T, typename E, typename PromiseT>
    struct ResAwaitMove {
        Result<T, E>&& res;
        PromiseT&      promise;

        bool await_ready() const noexcept { return res.IsOk(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetErr(std::move(res.Error()));
        }
        auto await_resume() noexcept(
            std::is_void_v<T> || std::is_nothrow_move_constructible_v<T>) {
            if constexpr (!std::is_void_v<T>) {
                return std::move(res.Value());
            }
        }
    };

    template <typename U, typename PromiseT>
    struct OptToResAwaitConst {
        const Option<U>& opt;
        PromiseT&        promise;

        bool await_ready() const noexcept { return opt.HasValue(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetDefaultErr();
        }
        const U& await_resume() const noexcept { return *opt; }
    };

    template <typename U, typename PromiseT>
    struct OptToResAwaitMut {
        Option<U>& opt;
        PromiseT&  promise;

        bool await_ready() const noexcept { return opt.HasValue(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetDefaultErr();
        }
        U& await_resume() noexcept { return *opt; }
    };

    template <typename U, typename PromiseT>
    struct OptToResAwaitMove {
        Option<U>&& opt;
        PromiseT&   promise;

        bool await_ready() const noexcept { return opt.HasValue(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetDefaultErr();
        }
        U await_resume() noexcept(std::is_nothrow_move_constructible_v<U>) {
            return std::move(*opt);
        }
    };

    template <typename EArg, typename PromiseT>
    struct ErrValueAwaiter {
        EArg      err;
        PromiseT& promise;

        bool await_ready() const noexcept { return false; }
        void await_suspend(std::coroutine_handle<>) noexcept {
            promise.SetErr(std::forward<EArg>(err));
        }
        void await_resume() const noexcept {}
    };

    template <typename ResT, typename E, bool HasDefaultErr, bool HasCstrErr>
    struct ResAllocFailureBase {};

    template <typename ResT, typename E, bool HasCstrErr>
    struct ResAllocFailureBase<ResT, E, true, HasCstrErr> {
        static ResT get_return_object_on_allocation_failure() noexcept {
            if constexpr ((std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) && HasCstrErr) {
                return ResT::MakeErr(E("coroutine oom"));
            } else {
                return ResT::MakeErr(E{});
            }
        }
    };

    template <typename ResT, typename E>
    struct ResAllocFailureBase<ResT, E, false, true> {
        static ResT get_return_object_on_allocation_failure() noexcept {
            return ResT::MakeErr(E("coroutine oom"));
        }
    };
} // namespace detail

template <typename T, typename E>
class Result {
    static constexpr size_t kAlign = alignof(T) > alignof(E) ? alignof(T) : alignof(E);
    static constexpr size_t kSize  = sizeof(T) > sizeof(E) ? sizeof(T) : sizeof(E);

    alignas(kAlign) uint8_t storage_[kSize]{};
    bool ok_ = false;

    T*       ValPtr() noexcept { return reinterpret_cast<T*>(storage_); }
    const T* ValPtr() const noexcept { return reinterpret_cast<const T*>(storage_); }
    E*       ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
    const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }

    void DestroyActive() noexcept {
        if constexpr (!(std::is_trivially_destructible_v<T> && std::is_trivially_destructible_v<E>)) {
            if (ok_) ValPtr()->~T();
            else ErrPtr()->~E();
        }
    }

    struct OkTag {};
    struct ErrTag {};
    Result(OkTag, T&& val) noexcept(std::is_nothrow_move_constructible_v<T>)
        : ok_(true) { ::new (storage_) T(std::move(val)); }
    Result(ErrTag, E&& err) noexcept(std::is_nothrow_move_constructible_v<E>)
        : ok_(false) { ::new (storage_) E(std::move(err)); }

public:
    using value_type = T;
    using error_type = E;

    static Result Ok(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
        return Result(OkTag{}, std::move(val));
    }
    static Result Err(E err) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }
    static Result MakeOk(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
        return Result(OkTag{}, std::move(val));
    }
    static Result MakeErr(E err) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }

    template <typename U>
    requires std::is_constructible_v<T, U&&>
    Result(OkValue<U>&& ok) noexcept(std::is_nothrow_constructible_v<T, U&&>)
        : ok_(true) { ::new (storage_) T(std::move(ok.value)); }

    template <typename U>
    requires std::is_constructible_v<T, const U&>
    Result(const OkValue<U>& ok) noexcept(std::is_nothrow_constructible_v<T, const U&>)
        : ok_(true) { ::new (storage_) T(ok.value); }

    template <typename G>
    requires std::is_constructible_v<E, G&&>
    Result(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>)
        : ok_(false) { ::new (storage_) E(std::move(err.error)); }

    template <typename G>
    requires std::is_constructible_v<E, const G&>
    Result(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>)
        : ok_(false) { ::new (storage_) E(err.error); }

    ~Result() requires (std::is_trivially_destructible_v<T> && std::is_trivially_destructible_v<E>) = default;
    ~Result() noexcept { DestroyActive(); }

    Result(const Result& o)
        requires (std::is_copy_constructible_v<T> && std::is_copy_constructible_v<E>)
        : ok_(o.ok_) {
        if (ok_) ::new (storage_) T(*o.ValPtr());
        else ::new (storage_) E(*o.ErrPtr());
    }

    Result(Result&& o) noexcept(
        std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>)
        requires (std::is_move_constructible_v<T> && std::is_move_constructible_v<E>)
        : ok_(o.ok_) {
        if (ok_) ::new (storage_) T(std::move(*o.ValPtr()));
        else ::new (storage_) E(std::move(*o.ErrPtr()));
    }

    Result& operator=(const Result& o)
        requires (std::is_copy_constructible_v<T> && std::is_copy_constructible_v<E>) {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (ok_) ::new (storage_) T(*o.ValPtr());
            else ::new (storage_) E(*o.ErrPtr());
        }
        return *this;
    }

    Result& operator=(Result&& o) noexcept(
        std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>)
        requires (std::is_move_constructible_v<T> && std::is_move_constructible_v<E>) {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (ok_) ::new (storage_) T(std::move(*o.ValPtr()));
            else ::new (storage_) E(std::move(*o.ErrPtr()));
        }
        return *this;
    }

    struct promise_type;

    struct CoroCarrier {
        std::coroutine_handle<promise_type> h{};
        operator Result() && noexcept { return Result::FromCoro(h); }
        operator Result() const& noexcept { return Result::FromCoro(h); }
    };

    struct promise_type : detail::ResAllocFailureBase<
                              Result,
                              E,
                              std::is_default_constructible_v<E>,
                              std::is_constructible_v<E, const char*>> {
        static constexpr bool kHasOomFallback =
            std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>;
        enum class State : uint8_t { Unsettled = 0, Ok = 1, Err = 2 };
        static constexpr size_t kPAlign = alignof(T) > alignof(E) ? alignof(T) : alignof(E);
        static constexpr size_t kPSize  = sizeof(T) > sizeof(E) ? sizeof(T) : sizeof(E);
        alignas(kPAlign) uint8_t pbuf_[kPSize]{};
        State state_ = State::Unsettled;

        T* PVal() noexcept { return reinterpret_cast<T*>(pbuf_); }
        E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }

        constexpr promise_type() noexcept = default;
        ~promise_type() noexcept {
            if (state_ == State::Ok) PVal()->~T();
            else if (state_ == State::Err) PErr()->~E();
        }

        template <typename ErrArg>
        void SetErr(ErrArg&& e) noexcept {
            if (state_ == State::Ok) PVal()->~T();
            else if (state_ == State::Err) PErr()->~E();
            ::new (pbuf_) E(std::forward<ErrArg>(e));
            state_ = State::Err;
        }

        void SetDefaultErr() noexcept {
            if (state_ == State::Ok) PVal()->~T();
            else if (state_ == State::Err) PErr()->~E();
            if constexpr (std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) {
                ::new (pbuf_) E("empty option");
            } else if constexpr (std::is_default_constructible_v<E>) {
                ::new (pbuf_) E{};
            } else {
                ::new (pbuf_) E("empty option");
            }
            state_ = State::Err;
        }

        static void* operator new(std::size_t sz) noexcept {
            return detail::CoroFrameAlloc(sz, alignof(std::max_align_t), !kHasOomFallback);
        }
        static void* operator new(std::size_t sz, std::align_val_t al) noexcept {
            return detail::CoroFrameAlloc(sz, static_cast<size_t>(al), !kHasOomFallback);
        }
        static void operator delete(void* p, std::size_t sz) noexcept {
            detail::CoroFrameFree(p, sz, alignof(std::max_align_t));
        }
        static void operator delete(void* p, std::size_t sz, std::align_val_t al) noexcept {
            detail::CoroFrameFree(p, sz, static_cast<size_t>(al));
        }

        CoroCarrier get_return_object() noexcept {
            return CoroCarrier{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }

        void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
            ::new (pbuf_) T(std::move(v));
            state_ = State::Ok;
        }
        void return_value(Result r) noexcept(
            std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>) {
            if (r.ok_) {
                ::new (pbuf_) T(std::move(*r.ValPtr()));
                state_ = State::Ok;
            } else {
                ::new (pbuf_) E(std::move(*r.ErrPtr()));
                state_ = State::Err;
            }
        }
        template <typename U>
        requires std::is_constructible_v<T, U&&>
        void return_value(OkValue<U>&& ok) noexcept(std::is_nothrow_constructible_v<T, U&&>) {
            ::new (pbuf_) T(std::move(ok.value));
            state_ = State::Ok;
        }
        template <typename U>
        requires std::is_constructible_v<T, const U&>
        void return_value(const OkValue<U>& ok) noexcept(std::is_nothrow_constructible_v<T, const U&>) {
            ::new (pbuf_) T(ok.value);
            state_ = State::Ok;
        }
        template <typename G>
        requires std::is_constructible_v<E, G&&>
        void return_value(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>) {
            ::new (pbuf_) E(std::move(err.error));
            state_ = State::Err;
        }
        template <typename G>
        requires std::is_constructible_v<E, const G&>
        void return_value(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>) {
            ::new (pbuf_) E(err.error);
            state_ = State::Err;
        }
        void unhandled_exception() noexcept {}

        template <typename U, typename E2>
        requires std::is_constructible_v<E, const E2&>
        detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
            return {r, *this};
        }
        template <typename U, typename E2>
        requires std::is_constructible_v<E, const E2&>
        detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
            return {r, *this};
        }
        template <typename U, typename E2>
        requires std::is_constructible_v<E, E2&&>
        detail::ResAwaitMove<U, E2, promise_type> await_transform(Result<U, E2>&& r) noexcept {
            return {std::move(r), *this};
        }
        template <typename U>
        requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
        detail::OptToResAwaitConst<U, promise_type> await_transform(const Option<U>& o) noexcept {
            return {o, *this};
        }
        template <typename U>
        requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
        detail::OptToResAwaitMut<U, promise_type> await_transform(Option<U>& o) noexcept {
            return {o, *this};
        }
        template <typename U>
        requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
        detail::OptToResAwaitMove<U, promise_type> await_transform(Option<U>&& o) noexcept {
            return {std::move(o), *this};
        }
        template <typename G>
        requires std::is_constructible_v<E, const G&>
        detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
            return {e.error, *this};
        }
        template <typename G>
        requires std::is_constructible_v<E, G&&>
        detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
            return {std::move(e.error), *this};
        }
        template <typename A>
        requires (!detail::IsFnOption<std::remove_cvref_t<A>>::value &&
                  !detail::IsFnResult<std::remove_cvref_t<A>>::value &&
                  !detail::IsFnErrValue<std::remove_cvref_t<A>>::value)
        decltype(auto) await_transform(A&& a) noexcept {
            return std::forward<A>(a);
        }
    };

    __declspec(noinline) static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept {
        if (!h) {
            if constexpr ((std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) &&
                          std::is_constructible_v<E, const char*>) {
                return Result::MakeErr(E("coroutine oom"));
            } else if constexpr (std::is_default_constructible_v<E>) {
                return Result::MakeErr(E{});
            } else if constexpr (std::is_constructible_v<E, const char*>) {
                return Result::MakeErr(E("coroutine oom"));
            } else {
                detail::PanicAbort("Null Result coroutine handle", __FILE__, __LINE__);
            }
        }
        h.resume();
        auto& p = h.promise();
        if (p.state_ == promise_type::State::Ok) {
            Result out = Result::MakeOk(std::move(*p.PVal()));
            h.destroy();
            return out;
        }
        if (p.state_ == promise_type::State::Err) {
            Result out = Result::MakeErr(std::move(*p.PErr()));
            h.destroy();
            return out;
        }
        h.destroy();
        if constexpr (std::is_default_constructible_v<E>) {
            return Result::MakeErr(E{});
        } else if constexpr (std::is_constructible_v<E, const char*>) {
            return Result::MakeErr(E("unsettled coroutine"));
        } else {
            detail::PanicAbort("Unsettled Result coroutine", __FILE__, __LINE__);
        }
    }

    struct OptionBridgeConstAwaiter {
        const Result& res;
        bool await_ready() const noexcept { return res.ok_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        const T& await_resume() const noexcept { return *res.ValPtr(); }
    };
    struct OptionBridgeMutAwaiter {
        Result& res;
        bool await_ready() const noexcept { return res.ok_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        T& await_resume() noexcept { return *res.ValPtr(); }
    };
    struct OptionBridgeMoveAwaiter {
        Result&& res;
        bool await_ready() const noexcept { return res.ok_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        T await_resume() noexcept { return std::move(*res.ValPtr()); }
    };
    OptionBridgeConstAwaiter operator co_await() const& noexcept { return OptionBridgeConstAwaiter{*this}; }
    OptionBridgeMutAwaiter   operator co_await() & noexcept { return OptionBridgeMutAwaiter{*this}; }
    OptionBridgeMoveAwaiter  operator co_await() && noexcept { return OptionBridgeMoveAwaiter{std::move(*this)}; }

    constexpr bool IsOk() const noexcept { return ok_; }
    constexpr bool IsErr() const noexcept { return !ok_; }
    constexpr explicit operator bool() const noexcept { return ok_; }

    T&       Value() noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); return *ValPtr(); }
    const T& Value() const noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); return *ValPtr(); }
    E&       Error() noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }
    const E& Error() const noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }

    T&       operator*() & noexcept { return Value(); }
    const T& operator*() const& noexcept { return Value(); }
    T&&      operator*() && noexcept { return std::move(Value()); }
    T*       operator->() noexcept { return &Value(); }
    const T* operator->() const noexcept { return &Value(); }

    T ValueOr(T fallback) const& noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        return ok_ ? *ValPtr() : std::move(fallback);
    }
    T ValueOr(T fallback) && noexcept(std::is_nothrow_move_constructible_v<T>) {
        return ok_ ? std::move(*ValPtr()) : std::move(fallback);
    }

    bool operator==(const Result& o) const noexcept(
        noexcept(*ValPtr() == *o.ValPtr()) && noexcept(*ErrPtr() == *o.ErrPtr()))
        requires (requires(const T& a, const T& b, const E& c, const E& d) {
            { a == b } -> std::convertible_to<bool>;
            { c == d } -> std::convertible_to<bool>;
        }) {
        if (ok_ != o.ok_) return false;
        return ok_ ? (*ValPtr() == *o.ValPtr()) : (*ErrPtr() == *o.ErrPtr());
    }
    template <typename U>
    bool operator==(const OkValue<U>& o) const noexcept(noexcept(*ValPtr() == o.value))
        requires (requires(const T& a, const U& b) { { a == b } -> std::convertible_to<bool>; }) {
        return ok_ && (*ValPtr() == o.value);
    }
    template <typename G>
    bool operator==(const ErrValue<G>& e) const noexcept(noexcept(*ErrPtr() == e.error))
        requires (requires(const E& c, const G& d) { { c == d } -> std::convertible_to<bool>; }) {
        return !ok_ && (*ErrPtr() == e.error);
    }

    Option<T> OkOption() const& noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        if (ok_) return Option<T>(*ValPtr());
        return {};
    }
    Option<T> OkOption() && noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (ok_) return Option<T>(std::move(*ValPtr()));
        return {};
    }
    Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>)
        requires std::is_copy_constructible_v<E> {
        if (!ok_) return Option<E>(*ErrPtr());
        return {};
    }
    Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
        if (!ok_) return Option<E>(std::move(*ErrPtr()));
        return {};
    }

    template <typename FnT>
    auto Map(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>;
        if constexpr (std::is_void_v<Ret>) {
            if (ok_) { fn(*ValPtr()); return Result<void, E>::MakeOk(); }
            return Result<void, E>::MakeErr(*ErrPtr());
        } else {
            if (ok_) return Result<Ret, E>::MakeOk(fn(*ValPtr()));
            return Result<Ret, E>::MakeErr(*ErrPtr());
        }
    }
    template <typename FnT>
    auto Map(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>;
        if constexpr (std::is_void_v<Ret>) {
            if (ok_) { fn(std::move(*ValPtr())); return Result<void, E>::MakeOk(); }
            return Result<void, E>::MakeErr(std::move(*ErrPtr()));
        } else {
            if (ok_) return Result<Ret, E>::MakeOk(fn(std::move(*ValPtr())));
            return Result<Ret, E>::MakeErr(std::move(*ErrPtr()));
        }
    }

    template <typename FnT>
    auto MapErr(FnT&& fn) const& {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
        if (ok_) return Result<T, E2>::MakeOk(*ValPtr());
        return Result<T, E2>::MakeErr(fn(*ErrPtr()));
    }
    template <typename FnT>
    auto MapErr(FnT&& fn) && {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
        if (ok_) return Result<T, E2>::MakeOk(std::move(*ValPtr()));
        return Result<T, E2>::MakeErr(fn(std::move(*ErrPtr())));
    }

    template <typename FnT>
    auto AndThen(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>;
        if (ok_) return fn(*ValPtr());
        return Ret::MakeErr(*ErrPtr());
    }
    template <typename FnT>
    auto AndThen(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>;
        if (ok_) return fn(std::move(*ValPtr()));
        return Ret::MakeErr(std::move(*ErrPtr()));
    }

    template <typename FnT>
    auto OrElse(FnT&& fn) const& {
        if constexpr (std::is_invocable_v<FnT, const E&>) {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
            if (ok_) return Ret::MakeOk(*ValPtr());
            return fn(*ErrPtr());
        } else {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
            if (ok_) return Ret::MakeOk(*ValPtr());
            return fn();
        }
    }
    template <typename FnT>
    auto OrElse(FnT&& fn) && {
        if constexpr (std::is_invocable_v<FnT, E&&>) {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
            if (ok_) return Ret::MakeOk(std::move(*ValPtr()));
            return fn(std::move(*ErrPtr()));
        } else {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
            if (ok_) return Ret::MakeOk(std::move(*ValPtr()));
            return fn();
        }
    }

    template <typename FnT>
    const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
        if (ok_) fn(*ValPtr());
        return *this;
    }
    template <typename FnT>
    Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
        if (ok_) fn(*ValPtr());
        return std::move(*this);
    }

    template <typename FnT>
    const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
        if (!ok_) fn(*ErrPtr());
        return *this;
    }
    template <typename FnT>
    Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
        if (!ok_) fn(*ErrPtr());
        return std::move(*this);
    }
};

template <typename E>
class Result<void, E> {
    alignas(E) uint8_t storage_[sizeof(E)]{};
    bool ok_ = false;

    E*       ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
    const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }

    void DestroyActive() noexcept {
        if constexpr (!std::is_trivially_destructible_v<E>) {
            if (!ok_) ErrPtr()->~E();
        }
    }

    struct OkTag {};
    struct ErrTag {};
    constexpr Result(OkTag) noexcept : ok_(true) {}
    Result(ErrTag, E&& err) noexcept(std::is_nothrow_move_constructible_v<E>)
        : ok_(false) { ::new (storage_) E(std::move(err)); }

public:
    using value_type = void;
    using error_type = E;

    static constexpr Result Ok() noexcept { return Result(OkTag{}); }
    static Result Err(E err) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }
    static constexpr Result MakeOk() noexcept { return Result(OkTag{}); }
    static Result MakeErr(E err) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }

    constexpr Result(OkValue<void>) noexcept : ok_(true) {}

    template <typename G>
    requires std::is_constructible_v<E, G&&>
    Result(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>)
        : ok_(false) { ::new (storage_) E(std::move(err.error)); }

    template <typename G>
    requires std::is_constructible_v<E, const G&>
    Result(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>)
        : ok_(false) { ::new (storage_) E(err.error); }

    ~Result() requires std::is_trivially_destructible_v<E> = default;
    ~Result() noexcept { DestroyActive(); }

    Result(const Result& o)
        requires std::is_copy_constructible_v<E>
        : ok_(o.ok_) {
        if (!ok_) ::new (storage_) E(*o.ErrPtr());
    }

    Result(Result&& o) noexcept(std::is_nothrow_move_constructible_v<E>)
        requires std::is_move_constructible_v<E>
        : ok_(o.ok_) {
        if (!ok_) ::new (storage_) E(std::move(*o.ErrPtr()));
    }

    Result& operator=(const Result& o)
        requires std::is_copy_constructible_v<E> {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (!ok_) ::new (storage_) E(*o.ErrPtr());
        }
        return *this;
    }

    Result& operator=(Result&& o) noexcept(std::is_nothrow_move_constructible_v<E>)
        requires std::is_move_constructible_v<E> {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (!ok_) ::new (storage_) E(std::move(*o.ErrPtr()));
        }
        return *this;
    }

    struct promise_type;

    struct CoroCarrier {
        std::coroutine_handle<promise_type> h{};
        operator Result() && noexcept { return Result::FromCoro(h); }
        operator Result() const& noexcept { return Result::FromCoro(h); }
    };

    struct promise_type : detail::ResAllocFailureBase<
                              Result,
                              E,
                              std::is_default_constructible_v<E>,
                              std::is_constructible_v<E, const char*>> {
        static constexpr bool kHasOomFallback =
            std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>;
        enum class State : uint8_t { Unsettled = 0, Ok = 1, Err = 2 };
        alignas(E) uint8_t pbuf_[sizeof(E)]{};
        State state_ = State::Unsettled;

        E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }

        constexpr promise_type() noexcept = default;
        ~promise_type() noexcept {
            if (state_ == State::Err) PErr()->~E();
        }

        template <typename ErrArg>
        void SetErr(ErrArg&& e) noexcept {
            if (state_ == State::Err) PErr()->~E();
            ::new (pbuf_) E(std::forward<ErrArg>(e));
            state_ = State::Err;
        }

        void SetDefaultErr() noexcept {
            if (state_ == State::Err) PErr()->~E();
            if constexpr (std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) {
                ::new (pbuf_) E("empty option");
            } else if constexpr (std::is_default_constructible_v<E>) {
                ::new (pbuf_) E{};
            } else {
                ::new (pbuf_) E("empty option");
            }
            state_ = State::Err;
        }

        static void* operator new(std::size_t sz) noexcept {
            return detail::CoroFrameAlloc(sz, alignof(std::max_align_t), !kHasOomFallback);
        }
        static void* operator new(std::size_t sz, std::align_val_t al) noexcept {
            return detail::CoroFrameAlloc(sz, static_cast<size_t>(al), !kHasOomFallback);
        }
        static void operator delete(void* p, std::size_t sz) noexcept {
            detail::CoroFrameFree(p, sz, alignof(std::max_align_t));
        }
        static void operator delete(void* p, std::size_t sz, std::align_val_t al) noexcept {
            detail::CoroFrameFree(p, sz, static_cast<size_t>(al));
        }

        CoroCarrier get_return_object() noexcept {
            return CoroCarrier{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() noexcept { state_ = State::Ok; }
        void unhandled_exception() noexcept {}

        template <typename U, typename E2>
        requires std::is_constructible_v<E, const E2&>
        detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
            return {r, *this};
        }
        template <typename U, typename E2>
        requires std::is_constructible_v<E, const E2&>
        detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
            return {r, *this};
        }
        template <typename U, typename E2>
        requires std::is_constructible_v<E, E2&&>
        detail::ResAwaitMove<U, E2, promise_type> await_transform(Result<U, E2>&& r) noexcept {
            return {std::move(r), *this};
        }
        template <typename U>
        requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
        detail::OptToResAwaitConst<U, promise_type> await_transform(const Option<U>& o) noexcept {
            return {o, *this};
        }
        template <typename U>
        requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
        detail::OptToResAwaitMut<U, promise_type> await_transform(Option<U>& o) noexcept {
            return {o, *this};
        }
        template <typename U>
        requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
        detail::OptToResAwaitMove<U, promise_type> await_transform(Option<U>&& o) noexcept {
            return {std::move(o), *this};
        }
        template <typename G>
        requires std::is_constructible_v<E, const G&>
        detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
            return {e.error, *this};
        }
        template <typename G>
        requires std::is_constructible_v<E, G&&>
        detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
            return {std::move(e.error), *this};
        }
        template <typename A>
        requires (!detail::IsFnOption<std::remove_cvref_t<A>>::value &&
                  !detail::IsFnResult<std::remove_cvref_t<A>>::value &&
                  !detail::IsFnErrValue<std::remove_cvref_t<A>>::value)
        decltype(auto) await_transform(A&& a) noexcept {
            return std::forward<A>(a);
        }
    };

    __declspec(noinline) static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept {
        if (!h) {
            if constexpr ((std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) &&
                          std::is_constructible_v<E, const char*>) {
                return Result::MakeErr(E("coroutine oom"));
            } else if constexpr (std::is_default_constructible_v<E>) {
                return Result::MakeErr(E{});
            } else if constexpr (std::is_constructible_v<E, const char*>) {
                return Result::MakeErr(E("coroutine oom"));
            } else {
                detail::PanicAbort("Null Result coroutine handle", __FILE__, __LINE__);
            }
        }
        h.resume();
        auto& p = h.promise();
        if (p.state_ == promise_type::State::Ok || p.state_ == promise_type::State::Unsettled) {
            h.destroy();
            return Result::MakeOk();
        }
        Result out = Result::MakeErr(std::move(*p.PErr()));
        h.destroy();
        return out;
    }

    struct OptionBridgeAwaiter {
        const Result& res;
        bool await_ready() const noexcept { return res.ok_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        void await_resume() const noexcept {}
    };
    OptionBridgeAwaiter operator co_await() const noexcept { return OptionBridgeAwaiter{*this}; }

    constexpr bool IsOk() const noexcept { return ok_; }
    constexpr bool IsErr() const noexcept { return !ok_; }
    constexpr explicit operator bool() const noexcept { return ok_; }

    void     Value() const noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); }
    E&       Error() noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }
    const E& Error() const noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }

    bool operator==(const Result& o) const noexcept(noexcept(*ErrPtr() == *o.ErrPtr()))
        requires (requires(const E& c, const E& d) { { c == d } -> std::convertible_to<bool>; }) {
        if (ok_ != o.ok_) return false;
        return ok_ || (*ErrPtr() == *o.ErrPtr());
    }
    bool operator==(const OkValue<void>&) const noexcept { return ok_; }
    template <typename G>
    bool operator==(const ErrValue<G>& e) const noexcept(noexcept(*ErrPtr() == e.error))
        requires (requires(const E& c, const G& d) { { c == d } -> std::convertible_to<bool>; }) {
        return !ok_ && (*ErrPtr() == e.error);
    }

    Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>)
        requires std::is_copy_constructible_v<E> {
        if (!ok_) return Option<E>(*ErrPtr());
        return {};
    }
    Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
        if (!ok_) return Option<E>(std::move(*ErrPtr()));
        return {};
    }

    template <typename FnT>
    auto Map(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if constexpr (std::is_void_v<Ret>) {
            if (ok_) { fn(); return Result<void, E>::MakeOk(); }
            return Result<void, E>::MakeErr(*ErrPtr());
        } else {
            if (ok_) return Result<Ret, E>::MakeOk(fn());
            return Result<Ret, E>::MakeErr(*ErrPtr());
        }
    }
    template <typename FnT>
    auto Map(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if constexpr (std::is_void_v<Ret>) {
            if (ok_) { fn(); return Result<void, E>::MakeOk(); }
            return Result<void, E>::MakeErr(std::move(*ErrPtr()));
        } else {
            if (ok_) return Result<Ret, E>::MakeOk(fn());
            return Result<Ret, E>::MakeErr(std::move(*ErrPtr()));
        }
    }

    template <typename FnT>
    auto MapErr(FnT&& fn) const& {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
        if (ok_) return Result<void, E2>::MakeOk();
        return Result<void, E2>::MakeErr(fn(*ErrPtr()));
    }
    template <typename FnT>
    auto MapErr(FnT&& fn) && {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
        if (ok_) return Result<void, E2>::MakeOk();
        return Result<void, E2>::MakeErr(fn(std::move(*ErrPtr())));
    }

    template <typename FnT>
    auto AndThen(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return fn();
        return Ret::MakeErr(*ErrPtr());
    }
    template <typename FnT>
    auto AndThen(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return fn();
        return Ret::MakeErr(std::move(*ErrPtr()));
    }

    template <typename FnT>
    auto OrElse(FnT&& fn) const& {
        if constexpr (std::is_invocable_v<FnT, const E&>) {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
            if (ok_) return Ret::MakeOk();
            return fn(*ErrPtr());
        } else {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
            if (ok_) return Ret::MakeOk();
            return fn();
        }
    }
    template <typename FnT>
    auto OrElse(FnT&& fn) && {
        if constexpr (std::is_invocable_v<FnT, E&&>) {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
            if (ok_) return Ret::MakeOk();
            return fn(std::move(*ErrPtr()));
        } else {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
            if (ok_) return Ret::MakeOk();
            return fn();
        }
    }

    template <typename FnT>
    const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>) {
        if (ok_) fn();
        return *this;
    }
    template <typename FnT>
    Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>) {
        if (ok_) fn();
        return std::move(*this);
    }

    template <typename FnT>
    const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
        if (!ok_) fn(*ErrPtr());
        return *this;
    }
    template <typename FnT>
    Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
        if (!ok_) fn(*ErrPtr());
        return std::move(*this);
    }
};

// ==================== 4. SBO DELEGATE WITHOUT RTTI OR HEAP (fn::Fn) ====================
template <typename Sig>
class Fn;

template <typename R, typename... Args>
class Fn<R(Args...)> {
    static constexpr size_t kInlineSize = 32;
    alignas(8) uint8_t buf_[kInlineSize]{};
    R (*invoke_)(const uint8_t*, Args...) = nullptr;
    void (*destroy_)(uint8_t*) noexcept   = nullptr;

public:
    constexpr Fn() noexcept = default;

    template <typename F>
    requires (!std::is_same_v<std::decay_t<F>, Fn>)
    Fn(F&& f) {
        using Decayed = std::decay_t<F>;
        static_assert(sizeof(Decayed) <= kInlineSize,
                      "Lambda capture exceeds 32-byte inline fn::Fn buffer");
        ::new (buf_) Decayed(std::forward<F>(f));
        invoke_ = [](const uint8_t* storage, Args... args) -> R {
            return (*reinterpret_cast<const Decayed*>(storage))(std::forward<Args>(args)...);
        };
        if constexpr (!std::is_trivially_destructible_v<Decayed>) {
            destroy_ = [](uint8_t* storage) noexcept {
                reinterpret_cast<Decayed*>(storage)->~Decayed();
            };
        }
    }

    Fn(const Fn&) = delete;
    Fn& operator=(const Fn&) = delete;
    ~Fn() noexcept { if (destroy_) destroy_(buf_); }

    constexpr explicit operator bool() const noexcept { return invoke_ != nullptr; }

    R operator()(Args... args) const {
        FN_ASSERT(invoke_ != nullptr, "Calling empty fn::Fn");
        return invoke_(buf_, std::forward<Args>(args)...);
    }
};

// ==================== 5. SBO VECTOR WITH FLUENT SCRATCH PIPELINES ====================
template <typename T, size_t InlineN = 16, typename MemPolicy = QuotaPolicy>
class Vec {
    alignas(T) uint8_t inline_buf_[InlineN * sizeof(T)]{};
    T*       data_ = reinterpret_cast<T*>(inline_buf_);
    uint32_t size_ = 0;
    uint32_t cap_  = static_cast<uint32_t>(InlineN);

    bool IsInline() const noexcept { return data_ == reinterpret_cast<const T*>(inline_buf_); }

    static void MoveSlot(T& dst, T& src) noexcept(
        std::is_move_assignable_v<T> ? std::is_nothrow_move_assignable_v<T>
                                     : std::is_nothrow_move_constructible_v<T>) {
        if constexpr (std::is_move_assignable_v<T>) {
            dst = std::move(src);
        } else {
            dst.~T();
            ::new (&dst) T(std::move(src));
        }
    }

    void Realloc(uint32_t new_cap) {
        T* next = static_cast<T*>(MemPolicy::Alloc(new_cap * sizeof(T), alignof(T)));
        for (uint32_t i = 0; i < size_; ++i) {
            ::new (&next[i]) T(std::move(data_[i]));
            data_[i].~T();
        }
        if (!IsInline()) MemPolicy::Free(data_, cap_ * sizeof(T), alignof(T));
        data_ = next;
        cap_  = new_cap;
    }

public:
    constexpr Vec() noexcept = default;

    Vec(std::initializer_list<T> init) {
        Reserve(static_cast<uint32_t>(init.size()));
        for (const T& v : init) Push(v);
    }

    ~Vec() noexcept {
        Clear();
        if (!IsInline()) MemPolicy::Free(data_, cap_ * sizeof(T), alignof(T));
    }

    Vec(const Vec& o) {
        Reserve(o.size_);
        for (uint32_t i = 0; i < o.size_; ++i) ::new (&data_[i]) T(o.data_[i]);
        size_ = o.size_;
    }

    Vec& operator=(const Vec& o) {
        if (this != &o) {
            Clear();
            Reserve(o.size_);
            for (uint32_t i = 0; i < o.size_; ++i) ::new (&data_[i]) T(o.data_[i]);
            size_ = o.size_;
        }
        return *this;
    }

    Vec(Vec&& o) noexcept {
        if (o.IsInline()) {
            data_ = reinterpret_cast<T*>(inline_buf_);
            cap_  = static_cast<uint32_t>(InlineN);
            size_ = o.size_;
            for (uint32_t i = 0; i < size_; ++i) {
                ::new (&data_[i]) T(std::move(o.data_[i]));
                o.data_[i].~T();
            }
        } else {
            data_ = o.data_;
            size_ = o.size_;
            cap_  = o.cap_;
            o.data_ = reinterpret_cast<T*>(o.inline_buf_);
            o.cap_  = static_cast<uint32_t>(InlineN);
        }
        o.size_ = 0;
    }

    Vec& operator=(Vec&& o) noexcept {
        if (this != &o) {
            Clear();
            if (!IsInline()) MemPolicy::Free(data_, cap_ * sizeof(T), alignof(T));
            if (o.IsInline()) {
                data_ = reinterpret_cast<T*>(inline_buf_);
                cap_  = static_cast<uint32_t>(InlineN);
                size_ = o.size_;
                for (uint32_t i = 0; i < size_; ++i) {
                    ::new (&data_[i]) T(std::move(o.data_[i]));
                    o.data_[i].~T();
                }
            } else {
                data_ = o.data_;
                size_ = o.size_;
                cap_  = o.cap_;
                o.data_ = reinterpret_cast<T*>(o.inline_buf_);
                o.cap_  = static_cast<uint32_t>(InlineN);
            }
            o.size_ = 0;
        }
        return *this;
    }

    void Clear() noexcept {
        for (uint32_t i = 0; i < size_; ++i) data_[i].~T();
        size_ = 0;
    }

    void Reserve(uint32_t want) {
        if (want > cap_) Realloc(want > cap_ * 2u ? want : cap_ * 2u);
    }

    template <typename... Args>
    T& Emplace(Args&&... args) {
        if (size_ >= cap_) Realloc(cap_ * 2u);
        T* slot = ::new (&data_[size_++]) T(std::forward<Args>(args)...);
        return *slot;
    }

    void Push(const T& v) { Emplace(v); }
    void Push(T&& v) { Emplace(std::move(v)); }

    void Pop() {
        FN_ASSERT(size_ > 0, "Vec::Pop on empty vector");
        data_[--size_].~T();
    }

    T&       operator[](size_t i) { FN_ASSERT(i < size_, "Vec index out of bounds"); return data_[i]; }
    const T& operator[](size_t i) const { FN_ASSERT(i < size_, "Vec index out of bounds"); return data_[i]; }

    uint32_t Size() const noexcept { return size_; }
    size_t   size() const noexcept { return size_; }
    bool     Empty() const noexcept { return size_ == 0; }
    bool     empty() const noexcept { return size_ == 0; }

    T&       Front() noexcept { FN_ASSERT(size_ > 0, "Vec::Front on empty vector"); return data_[0]; }
    const T& Front() const noexcept { FN_ASSERT(size_ > 0, "Vec::Front on empty vector"); return data_[0]; }
    T&       Back() noexcept { FN_ASSERT(size_ > 0, "Vec::Back on empty vector"); return data_[size_ - 1]; }
    const T& Back() const noexcept { FN_ASSERT(size_ > 0, "Vec::Back on empty vector"); return data_[size_ - 1]; }

    T*       begin() noexcept { return data_; }
    T*       end() noexcept { return data_ + size_; }
    const T* begin() const noexcept { return data_; }
    const T* end() const noexcept { return data_ + size_; }
    operator std::span<T>() noexcept { return {data_, size_}; }
    operator std::span<const T>() const noexcept { return {data_, size_}; }
    std::span<const T> AsSpan() const noexcept { return {data_, size_}; }
    std::span<T>       AsMutSpan() noexcept { return {data_, size_}; }

    Option<T> First() const {
        if (size_ == 0) return {};
        return data_[0];
    }

    Option<T> Last() const noexcept(std::is_nothrow_copy_constructible_v<T>) {
        if (size_ == 0) return {};
        return data_[size_ - 1];
    }

    bool Contains(const T& val) const noexcept {
        for (uint32_t i = 0; i < size_; ++i) {
            if (data_[i] == val) return true;
        }
        return false;
    }

    template <typename Pred>
    Option<T> FindIf(Pred&& pred) const noexcept(
        std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) return data_[i];
        }
        return {};
    }

    template <typename Pred>
    uint32_t CountIf(Pred&& pred) const noexcept(std::is_nothrow_invocable_v<Pred, const T&>) {
        uint32_t count = 0;
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) ++count;
        }
        return count;
    }

    template <typename ScoreFn>
    float SumBy(ScoreFn&& fn) const noexcept(std::is_nothrow_invocable_v<ScoreFn, const T&>) {
        float sum = 0.0f;
        for (uint32_t i = 0; i < size_; ++i) {
            sum += static_cast<float>(fn(data_[i]));
        }
        return sum;
    }

    template <typename Pred>
    uint32_t RemoveIf(Pred&& pred) noexcept(
        std::is_nothrow_invocable_v<Pred, T&> && noexcept(MoveSlot(data_[0], data_[0]))) {
        uint32_t write_idx = 0;
        for (uint32_t i = 0; i < size_; ++i) {
            if (!pred(data_[i])) {
                if (write_idx != i) MoveSlot(data_[write_idx], data_[i]);
                ++write_idx;
            }
        }
        uint32_t removed = size_ - write_idx;
        for (uint32_t i = write_idx; i < size_; ++i) {
            data_[i].~T();
        }
        size_ = write_idx;
        return removed;
    }

    Vec<T, 16, ScratchPolicy> Take(size_t max_n) const {
        Vec<T, 16, ScratchPolicy> out;
        uint32_t n = max_n < static_cast<size_t>(size_) ? static_cast<uint32_t>(max_n) : size_;
        out.Reserve(n);
        for (uint32_t i = 0; i < n; ++i) out.Push(data_[i]);
        return out;
    }

    template <typename CompareFn>
    static void InplaceMerge(T* a, uint32_t lo, uint32_t mid, uint32_t hi, CompareFn& cmp) noexcept(
        std::is_nothrow_invocable_v<CompareFn, const T&, const T&> &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(a[0], a[0]))) {
        // Stable in-place merge of [lo, mid) and [mid, hi) by single-element
        // rotation. Ties resolve left-first, so equal elements keep order.
        // Allocation-free by design; intended for script-sized ranges.
        uint32_t i = lo;
        uint32_t j = mid;
        while (i < j && j < hi) {
            if (cmp(a[j], a[i])) {
                T tmp = std::move(a[j]);
                for (uint32_t k = j; k > i; --k) MoveSlot(a[k], a[k - 1]);
                MoveSlot(a[i], tmp);
                ++i;
                ++j;
            } else {
                ++i;
            }
        }
    }

    template <typename CompareFn>
    Vec& StableMergeSort(CompareFn&& cmp) noexcept(
        std::is_nothrow_invocable_v<CompareFn, const T&, const T&> &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(data_[0], data_[0]))) {
        // Insertion runs of 32, then bottom-up in-place stable merges.
        constexpr uint32_t kRun = 32;
        for (uint32_t base = 0; base < size_; base += kRun) {
            uint32_t run_end = base + kRun < size_ ? base + kRun : size_;
            for (uint32_t i = base + 1; i < run_end; ++i) {
                if (!cmp(data_[i], data_[i - 1])) continue;
                T key = std::move(data_[i]);
                uint32_t j = i;
                do {
                    MoveSlot(data_[j], data_[j - 1]);
                    --j;
                } while (j > base && cmp(key, data_[j - 1]));
                MoveSlot(data_[j], key);
            }
        }
        for (uint32_t width = kRun; width < size_;) {
            for (uint32_t lo = 0; lo < size_; lo += 2 * width) {
                uint32_t mid = lo + width < size_ ? lo + width : size_;
                uint32_t hi = lo + 2 * width < size_ ? lo + 2 * width : size_;
                if (mid < hi) InplaceMerge(data_, lo, mid, hi, cmp);
            }
            if (width > size_ / 2) break;
            width *= 2;
        }
        return *this;
    }

    template <typename CompareFn>
    Vec& Sort(CompareFn&& cmp) noexcept(
        std::is_nothrow_invocable_v<CompareFn, const T&, const T&> &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(data_[0], data_[0]))) {
        if (size_ <= 32) {
            for (uint32_t i = 1; i < size_; ++i) {
                if (!cmp(data_[i], data_[i - 1])) continue;
                T key = std::move(data_[i]);
                uint32_t j = i;
                do {
                    MoveSlot(data_[j], data_[j - 1]);
                    --j;
                } while (j > 0 && cmp(key, data_[j - 1]));
                MoveSlot(data_[j], key);
            }
            return *this;
        }
        return StableMergeSort(std::forward<CompareFn>(cmp));
    }

    template <typename KeyFn>
    Vec& SortBy(KeyFn&& key_fn) noexcept(
        noexcept(key_fn(std::declval<const T&>()) < key_fn(std::declval<const T&>())) &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(data_[0], data_[0]))) {
        return Sort([&](const T& a, const T& b) noexcept(
                        noexcept(key_fn(a) < key_fn(b))) {
            return key_fn(a) < key_fn(b);
        });
    }

    template <typename FnT>
    const Vec& ForEach(FnT&& fn) const noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
        for (uint32_t i = 0; i < size_; ++i) {
            fn(data_[i]);
        }
        return *this;
    }

    template <typename Pred>
    Vec<T, 16, ScratchPolicy> Filter(Pred&& pred) const {
        Vec<T, 16, ScratchPolicy> out;
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) out.Push(data_[i]);
        }
        return out;
    }

    template <typename Mapper>
    auto Map(Mapper&& fn) const -> Vec<std::invoke_result_t<Mapper, const T&>, 16, ScratchPolicy> {
        Vec<std::invoke_result_t<Mapper, const T&>, 16, ScratchPolicy> out;
        out.Reserve(size_);
        for (uint32_t i = 0; i < size_; ++i) out.Push(fn(data_[i]));
        return out;
    }

    template <typename Pred>
    bool Any(Pred&& pred) const {
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) return true;
        }
        return false;
    }

    template <typename Pred>
    bool All(Pred&& pred) const {
        for (uint32_t i = 0; i < size_; ++i) {
            if (!pred(data_[i])) return false;
        }
        return true;
    }

    template <typename ScoreFn>
    Option<T> MinBy(ScoreFn&& score_fn) const {
        if (size_ == 0) return {};
        uint32_t best_idx = 0;
        auto best_score = score_fn(data_[0]);
        for (uint32_t i = 1; i < size_; ++i) {
            auto s = score_fn(data_[i]);
            if (s < best_score) {
                best_score = s;
                best_idx = i;
            }
        }
        return data_[best_idx];
    }

    template <typename ScoreFn>
    Option<T> MaxBy(ScoreFn&& score_fn) const {
        if (size_ == 0) return {};
        uint32_t best_idx = 0;
        auto best_score = score_fn(data_[0]);
        for (uint32_t i = 1; i < size_; ++i) {
            auto s = score_fn(data_[i]);
            if (s > best_score) {
                best_score = s;
                best_idx = i;
            }
        }
        return data_[best_idx];
    }
};

template <typename T, size_t InlineN = 32>
using TempVec = Vec<T, InlineN, ScratchPolicy>;

// AGENTS.md section 3: canonical small-buffer vector alias. Semantically
// identical to Vec<T, N> (which already defaults to QuotaPolicy); the name
// documents the inline-first intent for COFF/.obj scripts.
template <typename T, size_t N>
using SmallVec = Vec<T, N, QuotaPolicy>;

// ==================== 6. L1-FRIENDLY OPEN-ADDRESSING FLATMAP ====================
template <typename K, typename V, typename MemPolicy = QuotaPolicy>
class FlatMap {
    enum class State : uint8_t { Empty = 0, Filled = 1, Tombstone = 2 };
    struct Bucket {
        K     key{};
        V     val{};
        State state = State::Empty;
    };

    Bucket*  buckets_ = nullptr;
    uint32_t cap_     = 0;
    uint32_t count_   = 0;
    uint32_t used_slots_ = 0;

    static uint64_t HashKey(const K& k) noexcept {
        if constexpr (std::is_integral_v<K> || std::is_enum_v<K>) {
            uint64_t x = static_cast<uint64_t>(k);
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
            return x ^ (x >> 27);
        } else {
            const auto* bytes = reinterpret_cast<const uint8_t*>(&k);
            uint64_t h = 14695981039346656037ULL;
            for (size_t i = 0; i < sizeof(K); ++i) {
                h ^= bytes[i];
                h *= 1099511628211ULL;
            }
            return h;
        }
    }

    void Rehash(uint32_t new_cap) {
        Bucket* next = static_cast<Bucket*>(MemPolicy::Alloc(new_cap * sizeof(Bucket), alignof(Bucket)));
        for (uint32_t i = 0; i < new_cap; ++i) next[i].state = State::Empty;

        uint32_t next_count = 0;
        for (uint32_t i = 0; i < cap_; ++i) {
            if (buckets_[i].state == State::Filled) {
                uint32_t mask = new_cap - 1;
                uint32_t idx  = static_cast<uint32_t>(HashKey(buckets_[i].key)) & mask;
                while (next[idx].state == State::Filled) idx = (idx + 1) & mask;
                ::new (&next[idx].key) K(std::move(buckets_[i].key));
                ::new (&next[idx].val) V(std::move(buckets_[i].val));
                next[idx].state = State::Filled;
                buckets_[i].key.~K();
                buckets_[i].val.~V();
                ++next_count;
            }
        }
        if (buckets_) MemPolicy::Free(buckets_, cap_ * sizeof(Bucket), alignof(Bucket));
        buckets_    = next;
        cap_        = new_cap;
        count_      = next_count;
        used_slots_ = next_count;
    }

    uint32_t ProbeForInsert(const K& key, bool& out_found) {
        if (cap_ == 0 || (used_slots_ + 1) * 10 >= cap_ * 7) {
            uint32_t next_c = cap_ == 0 ? 16 : (count_ * 2 >= cap_ ? cap_ * 2 : cap_);
            Rehash(next_c);
        }
        uint32_t mask = cap_ - 1;
        uint32_t idx  = static_cast<uint32_t>(HashKey(key)) & mask;
        uint32_t first_tomb = UINT32_MAX;

        while (buckets_[idx].state != State::Empty) {
            if (buckets_[idx].state == State::Filled && buckets_[idx].key == key) {
                out_found = true;
                return idx;
            }
            if (buckets_[idx].state == State::Tombstone && first_tomb == UINT32_MAX) {
                first_tomb = idx;
            }
            idx = (idx + 1) & mask;
        }
        out_found = false;
        return (first_tomb != UINT32_MAX) ? first_tomb : idx;
    }

    template <typename... VArgs>
    V& InitSlot(uint32_t target, const K& key, VArgs&&... args) {
        if (buckets_[target].state == State::Empty) ++used_slots_;
        ::new (&buckets_[target].key) K(key);
        if constexpr (sizeof...(VArgs) == 0) {
            ::new (&buckets_[target].val) V{};
        } else {
            ::new (&buckets_[target].val) V(std::forward<VArgs>(args)...);
        }
        buckets_[target].state = State::Filled;
        ++count_;
        return buckets_[target].val;
    }

public:
    struct Entry {
        const K& key;
        V&       value;
    };
    struct ConstEntry {
        const K& key;
        const V& value;
    };

    template <bool IsConst>
    class BasicIterator {
        using BucketPtr = std::conditional_t<IsConst, const Bucket*, Bucket*>;
        using RefType   = std::conditional_t<IsConst, ConstEntry, Entry>;

        struct ArrowProxy {
            RefType entry;
            const RefType* operator->() const noexcept { return &entry; }
        };

        BucketPtr buckets_ = nullptr;
        uint32_t  cap_     = 0;
        uint32_t  idx_     = 0;

        void SkipEmpty() noexcept {
            while (idx_ < cap_ && buckets_[idx_].state != State::Filled) {
                ++idx_;
            }
        }

        friend class FlatMap;
        friend class BasicIterator<true>;

    public:
        using iterator_category = std::forward_iterator_tag;
        using iterator_concept  = std::forward_iterator_tag;
        using value_type        = RefType;
        using difference_type   = ptrdiff_t;
        using reference         = RefType;
        using pointer           = ArrowProxy;

        constexpr BasicIterator() noexcept = default;
        BasicIterator(BucketPtr buckets, uint32_t cap, uint32_t idx) noexcept
            : buckets_(buckets), cap_(cap), idx_(idx) {
            SkipEmpty();
        }

        template <bool OtherConst>
        requires (IsConst && !OtherConst)
        BasicIterator(const BasicIterator<OtherConst>& other) noexcept
            : buckets_(other.buckets_), cap_(other.cap_), idx_(other.idx_) {}

        RefType operator*() const noexcept {
            FN_ASSERT(idx_ < cap_, "FlatMap iterator out of bounds");
            return RefType{buckets_[idx_].key, buckets_[idx_].val};
        }

        ArrowProxy operator->() const noexcept {
            return ArrowProxy{**this};
        }

        BasicIterator& operator++() noexcept {
            if (idx_ < cap_) {
                ++idx_;
                SkipEmpty();
            }
            return *this;
        }

        BasicIterator operator++(int) noexcept {
            BasicIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const BasicIterator& o) const noexcept {
            return buckets_ == o.buckets_ && idx_ == o.idx_;
        }
    };

    using Iterator      = BasicIterator<false>;
    using ConstIterator = BasicIterator<true>;

    constexpr FlatMap() noexcept = default;
    ~FlatMap() noexcept {
        Clear();
        if (buckets_) MemPolicy::Free(buckets_, cap_ * sizeof(Bucket), alignof(Bucket));
    }

    FlatMap(const FlatMap&) = delete;
    FlatMap& operator=(const FlatMap&) = delete;

    void Clear() noexcept {
        if (!buckets_) return;
        for (uint32_t i = 0; i < cap_; ++i) {
            if (buckets_[i].state == State::Filled) {
                buckets_[i].key.~K();
                buckets_[i].val.~V();
            }
            buckets_[i].state = State::Empty;
        }
        count_ = 0;
        used_slots_ = 0;
    }

    V& operator[](const K& key) {
        bool found = false;
        uint32_t target = ProbeForInsert(key, found);
        if (found) return buckets_[target].val;
        return InitSlot(target, key);
    }

    V& InsertOrAssign(const K& key, V val) {
        bool found = false;
        uint32_t target = ProbeForInsert(key, found);
        if (found) {
            buckets_[target].val = std::move(val);
            return buckets_[target].val;
        }
        return InitSlot(target, key, std::move(val));
    }

    V& GetOrInsert(const K& key, V default_val) {
        bool found = false;
        uint32_t target = ProbeForInsert(key, found);
        if (found) return buckets_[target].val;
        return InitSlot(target, key, std::move(default_val));
    }

    Iterator      begin() noexcept { return Iterator(buckets_, cap_, 0); }
    Iterator      end() noexcept { return Iterator(buckets_, cap_, cap_); }
    ConstIterator begin() const noexcept { return ConstIterator(buckets_, cap_, 0); }
    ConstIterator end() const noexcept { return ConstIterator(buckets_, cap_, cap_); }
    ConstIterator cbegin() const noexcept { return ConstIterator(buckets_, cap_, 0); }
    ConstIterator cend() const noexcept { return ConstIterator(buckets_, cap_, cap_); }

    template <typename FnT>
    const FlatMap& ForEach(FnT&& fn) const noexcept(
        std::is_invocable_v<FnT, const K&, const V&>
            ? std::is_nothrow_invocable_v<FnT, const K&, const V&>
            : std::is_nothrow_invocable_v<FnT, ConstEntry>) {
        for (uint32_t i = 0; i < cap_; ++i) {
            if (buckets_[i].state == State::Filled) {
                if constexpr (std::is_invocable_v<FnT, const K&, const V&>) {
                    fn(buckets_[i].key, buckets_[i].val);
                } else {
                    fn(ConstEntry{buckets_[i].key, buckets_[i].val});
                }
            }
        }
        return *this;
    }

    V* Find(const K& key) noexcept {
        if (cap_ == 0) return nullptr;
        uint32_t mask = cap_ - 1;
        uint32_t idx  = static_cast<uint32_t>(HashKey(key)) & mask;
        while (buckets_[idx].state != State::Empty) {
            if (buckets_[idx].state == State::Filled && buckets_[idx].key == key) return &buckets_[idx].val;
            idx = (idx + 1) & mask;
        }
        return nullptr;
    }

    const V* Find(const K& key) const noexcept {
        if (cap_ == 0) return nullptr;
        uint32_t mask = cap_ - 1;
        uint32_t idx  = static_cast<uint32_t>(HashKey(key)) & mask;
        while (buckets_[idx].state != State::Empty) {
            if (buckets_[idx].state == State::Filled && buckets_[idx].key == key) return &buckets_[idx].val;
            idx = (idx + 1) & mask;
        }
        return nullptr;
    }

    bool Contains(const K& key) const noexcept { return Find(key) != nullptr; }

    bool Remove(const K& key) noexcept {
        if (cap_ == 0) return false;
        uint32_t mask = cap_ - 1;
        uint32_t idx  = static_cast<uint32_t>(HashKey(key)) & mask;
        while (buckets_[idx].state != State::Empty) {
            if (buckets_[idx].state == State::Filled && buckets_[idx].key == key) {
                buckets_[idx].key.~K();
                buckets_[idx].val.~V();
                buckets_[idx].state = State::Tombstone;
                --count_;
                return true;
            }
            idx = (idx + 1) & mask;
        }
        return false;
    }

    V GetOr(const K& key, V fallback) const noexcept {
        const V* p = Find(key);
        return p ? *p : std::move(fallback);
    }

    void Reserve(uint32_t min_cap) {
        if (min_cap <= cap_) return;
        uint32_t next_c = 16;
        while (next_c < min_cap) next_c *= 2;
        Rehash(next_c);
    }

    // Erase every entry satisfying pred (e.g. expired cooldowns).
    // Returns removals. Iteration is index-based so erasure is safe.
    template <typename Pred>
    uint32_t EraseIf(Pred&& pred) noexcept(
        std::is_nothrow_invocable_v<Pred, const K&, V&>) {
        uint32_t removed = 0;
        for (uint32_t i = 0; i < cap_; ++i) {
            if (buckets_[i].state == State::Filled && pred(buckets_[i].key, buckets_[i].val)) {
                buckets_[i].key.~K();
                buckets_[i].val.~V();
                buckets_[i].state = State::Tombstone;
                --count_;
                ++removed;
            }
        }
        return removed;
    }

    uint32_t Size() const noexcept { return count_; }
    bool     Empty() const noexcept { return count_ == 0; }
    uint32_t Capacity() const noexcept { return cap_; }
};

// ---- fixed-point float core: rounded, deterministic, no CRT ----
// Domain clamped to +-999999999999 (game values never exceed it).
struct FloatSink {
  std::span<char> out{};
  size_t need = 0;
  constexpr void put(char c) noexcept {
    if (need < out.size()) out[need] = c;
    ++need;
  }
};

// Returns bytes that WOULD be written; compare with out.size().
constexpr size_t FormatFloat(float v, int precision,
                             std::span<char> out) noexcept {
  if (precision < 0) precision = 0;
  if (precision > 6) precision = 6;
  FloatSink s{out};
  if (v != v) { s.put('n'); s.put('a'); s.put('n'); return s.need; }
  if (v > 3.4028235e38f) { s.put('i'); s.put('n'); s.put('f'); return s.need; }
  if (v < -3.4028235e38f) { s.put('-'); s.put('i'); s.put('n'); s.put('f'); return s.need; }
  bool neg = v < 0.0f;
  float av = neg ? -v : v;
  if (av > 999999999999.0f) av = 999999999999.0f;
  int64_t scale = 1;
  for (int i = 0; i < precision; ++i) scale *= 10;
  int64_t total = static_cast<int64_t>(av * static_cast<float>(scale) + 0.5f);
  int64_t ipart = precision > 0 ? total / scale : total;
  int64_t frac = precision > 0 ? total % scale : 0;
  if (neg) s.put('-');
  if (ipart == 0) { s.put('0'); }
  else {
    char rev[20]{};
    int n = 0;
    while (ipart > 0 && n < 20) {
      rev[n++] = static_cast<char>('0' + (ipart % 10));
      ipart /= 10;
    }
    for (int i = n - 1; i >= 0; --i) s.put(rev[i]);
  }
  if (precision > 0) {
    s.put('.');
    int64_t div = scale / 10;
    while (div > 0) {
      s.put(static_cast<char>('0' + ((frac / div) % 10)));
      div /= 10;
    }
  }
  return s.need;
}

namespace detail_fmt_smoke {
constexpr bool Eq(float v, int prec, const char* want) {
  char buf[32]{};
  size_t n = ::fn::FormatFloat(v, prec, std::span<char>(buf, 32));
  size_t w = 0;
  while (want[w] != '\0') ++w;
  if (n != w) return false;
  for (size_t i = 0; i < n; ++i) { if (buf[i] != want[i]) return false; }
  return true;
}
constexpr bool Run() {
  return Eq(1.25f, 2, "1.25") && Eq(2.5f, 0, "3") && Eq(-0.5f, 1, "-0.5") &&
         Eq(123.456f, 1, "123.5") && Eq(0.0f, 2, "0.00") &&
         Eq(9.999f, 2, "10.00");
}
} // namespace detail_fmt_smoke

static_assert(::fn::detail_fmt_smoke::Run(), "fn::FormatFloat smoke");

// ==================== 7. STRING BUILDER & COMPACT SSO STRING ====================
template <size_t InlineCap = 128>
class StrBuf {
    char   buf_[InlineCap]{};
    size_t len_ = 0;

public:
    constexpr StrBuf() noexcept = default;

    StrBuf& Append(std::string_view sv) noexcept {
        size_t avail = (InlineCap - 1) - len_;
        size_t copy_n = sv.size() < avail ? sv.size() : avail;
        if (copy_n > 0) {
            std::memcpy(buf_ + len_, sv.data(), copy_n);
            len_ += copy_n;
            buf_[len_] = '\0';
        }
        return *this;
    }

    StrBuf& AppendUInt(uint64_t val) noexcept {
        char tmp[24]{};
        int pos = 23;
        do {
            tmp[pos--] = static_cast<char>('0' + (val % 10));
            val /= 10;
        } while (val > 0);
        return Append(std::string_view(&tmp[pos + 1], static_cast<size_t>(23 - pos)));
    }

    StrBuf& AppendInt(int64_t val) noexcept {
        if (val < 0) {
            Append("-");
            return AppendUInt(0ULL - static_cast<uint64_t>(val));
        }
        return AppendUInt(static_cast<uint64_t>(val));
    }

    StrBuf& AppendFloatFmt(float val, int precision = 2) noexcept {
        char tmp[32]{};
        size_t n = FormatFloat(val, precision, std::span<char>(tmp, 32));
        return Append(std::string_view(tmp, n < 32 ? n : 32));
    }
    StrBuf& AppendFloat(float val, int decimals = 2) noexcept {
        if (val < 0.0f) {
            Append("-");
            val = -val;
        }
        int64_t ipart = static_cast<int64_t>(val);
        AppendInt(ipart);
        if (decimals > 0) {
            Append(".");
            float frac = val - static_cast<float>(ipart);
            for (int i = 0; i < decimals; ++i) {
                frac *= 10.0f;
                int d = static_cast<int>(frac) % 10;
                char ch = static_cast<char>('0' + (d < 0 ? 0 : d));
                Append(std::string_view(&ch, 1));
            }
        }
        return *this;
    }

    template <typename... Args>
    StrBuf& Format(const char* fmt, Args... args) noexcept {
        if (detail::g_Crt && detail::g_Crt->FormatStr && len_ + 1 < InlineCap) {
            int32_t wrote = detail::g_Crt->FormatStr(buf_ + len_, InlineCap - len_, fmt, args...);
            if (wrote > 0) {
                len_ += static_cast<size_t>(wrote);
                if (len_ >= InlineCap) len_ = InlineCap - 1;
                buf_[len_] = '\0';
            }
        }
        return *this;
    }

    void Clear() noexcept { len_ = 0; buf_[0] = '\0'; }
    constexpr bool             Empty() const noexcept { return len_ == 0; }
    constexpr size_t           Size() const noexcept { return len_; }
    constexpr std::string_view View() const noexcept { return {buf_, len_}; }
    constexpr const char*      CStr() const noexcept { return buf_; }
    constexpr operator std::string_view() const noexcept { return View(); }

    StrBuf& operator<<(std::string_view sv) noexcept { return Append(sv); }
    StrBuf& operator<<(const char* s) noexcept { return Append(s ? std::string_view(s) : std::string_view{}); }
    StrBuf& operator<<(int32_t v) noexcept { return AppendInt(static_cast<int64_t>(v)); }
    StrBuf& operator<<(int64_t v) noexcept { return AppendInt(v); }
    StrBuf& operator<<(uint32_t v) noexcept { return AppendUInt(static_cast<uint64_t>(v)); }
    StrBuf& operator<<(uint64_t v) noexcept { return AppendUInt(v); }
    StrBuf& operator<<(float v) noexcept { return AppendFloat(v); }
    StrBuf& operator<<(double v) noexcept { return AppendFloat(static_cast<float>(v)); }
};

class Str {
    Vec<char, 32, QuotaPolicy> chars_{};

public:
    Str() noexcept { chars_.Push('\0'); }
    explicit Str(std::string_view sv) { Append(sv); }

    void Append(std::string_view sv) {
        if (chars_.Size() > 0) chars_.Pop();
        chars_.Reserve(chars_.Size() + static_cast<uint32_t>(sv.size()) + 1);
        for (char c : sv) chars_.Push(c);
        chars_.Push('\0');
    }

    std::string_view View() const noexcept {
        return chars_.Size() > 0 ? std::string_view(chars_.begin(), chars_.Size() - 1) : std::string_view{};
    }
    const char* CStr() const noexcept { return chars_.Size() > 0 ? chars_.begin() : ""; }
    size_t      Size() const noexcept { return chars_.Size() > 0 ? chars_.Size() - 1 : 0; }
    operator std::string_view() const noexcept { return View(); }
};

// ==================== 8. GAME TIMERS (SLEEPER & NX_ONCE_EVERY) ====================
class Sleeper {
    float wake_time_ = 0.0f;

public:
    constexpr Sleeper() noexcept = default;

    bool Sleeping() const noexcept {
        float now = (detail::g_Crt && detail::g_Crt->GameTime) ? detail::g_Crt->GameTime() : 0.0f;
        return now < wake_time_;
    }
    bool Ready() const noexcept { return !Sleeping(); }
    void Sleep(float seconds) noexcept {
        float now = (detail::g_Crt && detail::g_Crt->GameTime) ? detail::g_Crt->GameTime() : 0.0f;
        wake_time_ = now + seconds;
    }
    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    void Sleep(DurT d) noexcept {
        Sleep(static_cast<float>(d.seconds));
    }
    void Reset() noexcept { wake_time_ = 0.0f; }

    bool TryAcquire(float cooldown_sec) noexcept {
        if (Sleeping()) return false;
        Sleep(cooldown_sec);
        return true;
    }
    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    bool TryAcquire(DurT d) noexcept {
        return TryAcquire(static_cast<float>(d.seconds));
    }
};

class Interval {
    Sleeper sleeper_{};

public:
    constexpr Interval() noexcept = default;

    bool Every(float sec) noexcept {
        return sleeper_.TryAcquire(sec);
    }

    template <typename DurT>
    requires requires(DurT d) { d.seconds; }
    bool Every(DurT d) noexcept {
        return sleeper_.TryAcquire(d);
    }

    bool Ready() const noexcept { return sleeper_.Ready(); }
    void Reset() noexcept { sleeper_.Reset(); }
};

#define FN_CAT_INNER(a, b) a##b
#define FN_CAT(a, b) FN_CAT_INNER(a, b)

#define FN_ONCE_EVERY(interval_sec) \
    for (static ::fn::Sleeper FN_CAT(_fn_once_timer_, __LINE__){}; \
         FN_CAT(_fn_once_timer_, __LINE__).TryAcquire(interval_sec); )

#ifndef NX_ONCE_EVERY
#define NX_ONCE_EVERY(interval_sec) FN_ONCE_EVERY(interval_sec)
#endif

// ==================== 9. RINGBUFFER, ENUMFLAGS & SCRATCH KV/JSON PARSER ====================
template <typename T, size_t Capacity>
class RingBuffer {
    static_assert(Capacity > 0, "RingBuffer capacity must be > 0");
    T      items_[Capacity]{};
    size_t head_  = 0;
    size_t count_ = 0;

    T& ElemAt(size_t idx) noexcept {
        FN_ASSERT(idx < count_, "RingBuffer index out of bounds");
        size_t start = (count_ == Capacity) ? head_ : 0;
        return items_[(start + idx) % Capacity];
    }

    const T& ElemAt(size_t idx) const noexcept {
        FN_ASSERT(idx < count_, "RingBuffer index out of bounds");
        size_t start = (count_ == Capacity) ? head_ : 0;
        return items_[(start + idx) % Capacity];
    }

public:
    template <bool IsConst>
    class BasicIterator {
        using RbPtr = std::conditional_t<IsConst, const RingBuffer*, RingBuffer*>;
        RbPtr  rb_  = nullptr;
        size_t idx_ = 0;

        friend class RingBuffer;
        friend class BasicIterator<true>;

    public:
        using iterator_category = std::forward_iterator_tag;
        using iterator_concept  = std::forward_iterator_tag;
        using value_type        = T;
        using difference_type   = ptrdiff_t;
        using reference         = std::conditional_t<IsConst, const T&, T&>;
        using pointer           = std::conditional_t<IsConst, const T*, T*>;

        constexpr BasicIterator() noexcept = default;
        constexpr BasicIterator(RbPtr rb, size_t idx) noexcept : rb_(rb), idx_(idx) {}

        template <bool OtherConst>
        requires (IsConst && !OtherConst)
        constexpr BasicIterator(const BasicIterator<OtherConst>& o) noexcept
            : rb_(o.rb_), idx_(o.idx_) {}

        reference operator*() const noexcept { return rb_->ElemAt(idx_); }
        pointer   operator->() const noexcept { return &rb_->ElemAt(idx_); }

        BasicIterator& operator++() noexcept { ++idx_; return *this; }
        BasicIterator  operator++(int) noexcept { auto tmp = *this; ++idx_; return tmp; }

        bool operator==(const BasicIterator& o) const noexcept {
            return rb_ == o.rb_ && idx_ == o.idx_;
        }
    };

    using Iterator      = BasicIterator<false>;
    using ConstIterator = BasicIterator<true>;

    constexpr RingBuffer() noexcept = default;

    void Push(const T& val) noexcept {
        items_[head_] = val;
        head_ = (head_ + 1) % Capacity;
        if (count_ < Capacity) ++count_;
    }

    size_t Size() const noexcept { return count_; }
    static constexpr size_t MaxCapacity() noexcept { return Capacity; }
    bool   Empty() const noexcept { return count_ == 0; }
    bool   Full() const noexcept { return count_ == Capacity; }
    void   Clear() noexcept { head_ = 0; count_ = 0; }

    const T& Latest() const {
        FN_ASSERT(count_ > 0, "RingBuffer::Latest on empty buffer");
        return items_[(head_ + Capacity - 1) % Capacity];
    }

    const T& Oldest() const {
        FN_ASSERT(count_ > 0, "RingBuffer::Oldest on empty buffer");
        size_t idx = (count_ == Capacity) ? head_ : 0;
        return items_[idx];
    }

    // Index 0 = oldest, Size()-1 = latest
    const T& operator[](size_t idx) const {
        return ElemAt(idx);
    }

    Iterator      begin() noexcept { return Iterator(this, 0); }
    Iterator      end() noexcept { return Iterator(this, count_); }
    ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
    ConstIterator end() const noexcept { return ConstIterator(this, count_); }
    ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }
    ConstIterator cend() const noexcept { return ConstIterator(this, count_); }

    template <typename Pred>
    Option<T> FindLastIf(Pred&& pred) const noexcept(
        std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
        for (size_t i = count_; i > 0; --i) {
            const T& item = ElemAt(i - 1);
            if (pred(item)) return item;
        }
        return {};
    }

    template <typename ScoreFn>
    float AverageBy(ScoreFn&& fn) const noexcept(std::is_nothrow_invocable_v<ScoreFn, const T&>) {
        if (count_ == 0) return 0.0f;
        float sum = 0.0f;
        for (size_t i = 0; i < count_; ++i) {
            sum += static_cast<float>(fn(ElemAt(i)));
        }
        return sum / static_cast<float>(count_);
    }
};

template <typename E>
class EnumFlags {
    using U = std::underlying_type_t<E>;
    U mask_ = 0;

    static constexpr U BitOf(E flag) noexcept { return static_cast<U>(flag); }

public:
    constexpr EnumFlags() noexcept = default;
    constexpr EnumFlags(E flag) noexcept : mask_(BitOf(flag)) {}
    constexpr explicit EnumFlags(U raw) noexcept : mask_(raw) {}

    constexpr bool Has(E flag) const noexcept { return (mask_ & BitOf(flag)) == BitOf(flag); }
    constexpr bool HasAny(EnumFlags o) const noexcept { return (mask_ & o.mask_) != 0; }
    constexpr void Set(E flag) noexcept { mask_ |= BitOf(flag); }
    constexpr void Remove(E flag) noexcept { mask_ &= ~BitOf(flag); }
    constexpr void Toggle(E flag) noexcept { mask_ ^= BitOf(flag); }
    constexpr void Clear() noexcept { mask_ = 0; }
    constexpr U    Raw() const noexcept { return mask_; }
    constexpr explicit operator bool() const noexcept { return mask_ != 0; }

    constexpr EnumFlags  operator|(EnumFlags o) const noexcept { return EnumFlags(static_cast<U>(mask_ | o.mask_)); }
    constexpr EnumFlags  operator&(EnumFlags o) const noexcept { return EnumFlags(static_cast<U>(mask_ & o.mask_)); }
    constexpr EnumFlags  operator^(EnumFlags o) const noexcept { return EnumFlags(static_cast<U>(mask_ ^ o.mask_)); }
    constexpr EnumFlags  operator~() const noexcept { return EnumFlags(static_cast<U>(~mask_)); }
    constexpr EnumFlags& operator|=(EnumFlags o) noexcept { mask_ |= o.mask_; return *this; }
    constexpr EnumFlags& operator&=(EnumFlags o) noexcept { mask_ &= o.mask_; return *this; }
    constexpr EnumFlags& operator^=(EnumFlags o) noexcept { mask_ ^= o.mask_; return *this; }
    constexpr bool       operator==(EnumFlags o) const noexcept { return mask_ == o.mask_; }
};

struct KvNode {
    std::string_view key{};
    std::string_view val{};
    KvNode*          children     = nullptr;
    size_t           child_count  = 0;

    const KvNode* Get(std::string_view k) const noexcept {
        for (size_t i = 0; i < child_count; ++i) {
            if (children[i].key == k) return &children[i];
        }
        return nullptr;
    }

    std::string_view AsStr(std::string_view fallback = {}) const noexcept {
        return val.empty() ? fallback : val;
    }

    int64_t AsInt(int64_t fallback = 0) const noexcept {
        if (val.empty()) return fallback;
        int64_t res = 0;
        bool neg = false;
        size_t i = 0;
        if (val[0] == '-') { neg = true; i = 1; }
        if (i >= val.size()) return fallback;
        for (; i < val.size(); ++i) {
            if (val[i] < '0' || val[i] > '9') break;
            res = res * 10 + (val[i] - '0');
        }
        return neg ? -res : res;
    }

    float AsFloat(float fallback = 0.0f) const noexcept {
        if (val.empty()) return fallback;
        bool neg = (val[0] == '-');
        size_t i = neg ? 1 : 0;
        float int_part = 0.0f;
        float frac_part = 0.0f;
        float div = 1.0f;
        bool in_frac = false;
        for (; i < val.size(); ++i) {
            char c = val[i];
            if (c == '.') { in_frac = true; continue; }
            if (c < '0' || c > '9') break;
            if (!in_frac) int_part = int_part * 10.0f + static_cast<float>(c - '0');
            else { div *= 10.0f; frac_part += static_cast<float>(c - '0') / div; }
        }
        float out = int_part + frac_part;
        return neg ? -out : out;
    }
};

namespace detail_kv {

inline void SkipWs(std::string_view s, size_t& i) noexcept {
    while (i < s.size()) {
        char c = s[i];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == ',' || c == ':') {
            ++i;
            continue;
        }
        if (c == '/' && i + 1 < s.size() && s[i + 1] == '/') {
            while (i < s.size() && s[i] != '\n') ++i;
            continue;
        }
        break;
    }
}

inline std::string_view ParseToken(std::string_view s, size_t& i) noexcept {
    SkipWs(s, i);
    if (i >= s.size()) return {};
    if (s[i] == '"') {
        size_t start = ++i;
        while (i < s.size() && s[i] != '"') ++i;
        std::string_view tok = (i >= start && start <= s.size())
                                   ? std::string_view(s.data() + start, i - start)
                                   : std::string_view{};
        if (i < s.size()) ++i;
        return tok;
    }
    size_t start = i;
    while (i < s.size()) {
        char c = s[i];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' ||
            c == '{' || c == '}' || c == ':' || c == ',' || c == '"') {
            break;
        }
        ++i;
    }
    return (i >= start && start <= s.size())
               ? std::string_view(s.data() + start, i - start)
               : std::string_view{};
}

inline void ParseBlock(std::string_view s, size_t& i, KvNode& out_parent) {
    Vec<KvNode, 16, ScratchPolicy> kids;
    while (i < s.size()) {
        SkipWs(s, i);
        if (i >= s.size()) break;
        if (s[i] == '}') { ++i; break; }
        if (s[i] == '{') { ++i; continue; }

        std::string_view key = ParseToken(s, i);
        if (key.empty()) break;

        SkipWs(s, i);
        KvNode child{};
        child.key = key;
        if (i < s.size() && s[i] == '{') {
            ++i;
            ParseBlock(s, i, child);
        } else if (i < s.size() && s[i] != '}') {
            child.val = ParseToken(s, i);
        }
        kids.Push(child);
    }

    if (kids.Size() > 0) {
        KvNode* arr = static_cast<KvNode*>(ScratchPolicy::Alloc(kids.Size() * sizeof(KvNode), alignof(KvNode)));
        for (size_t k = 0; k < kids.Size(); ++k) arr[k] = kids[k];
        out_parent.children    = arr;
        out_parent.child_count = kids.Size();
    }
}

} // namespace detail_kv

inline KvNode* ParseKvOrJson(std::string_view text) {
    KvNode* root = static_cast<KvNode*>(ScratchPolicy::Alloc(sizeof(KvNode), alignof(KvNode)));
    *root = KvNode{};
    root->key = "root";
    size_t i = 0;
    detail_kv::ParseBlock(text, i, *root);
    return root;
}

// ==================== 10. SCOPE GUARD (DEFER), OVERLOAD, VARIANT & MATCH ====================
template <typename FnT>
class Defer {
    FnT  fn_;
    bool active_ = true;

public:
    constexpr Defer(FnT fn) noexcept(std::is_nothrow_move_constructible_v<FnT>)
        : fn_(std::move(fn)), active_(true) {}

    Defer(const Defer&) = delete;
    Defer& operator=(const Defer&) = delete;
    Defer& operator=(Defer&&) = delete;

    constexpr Defer(Defer&& o) noexcept(std::is_nothrow_move_constructible_v<FnT>)
        requires std::is_move_constructible_v<FnT>
        : fn_(std::move(o.fn_)), active_(o.active_) {
        o.active_ = false;
    }

    ~Defer() noexcept {
        if (active_) {
            fn_();
        }
    }

    constexpr void Dismiss() noexcept { active_ = false; }
    constexpr bool IsActive() const noexcept { return active_; }
};

template <typename FnT>
Defer(FnT) -> Defer<FnT>;

template <typename... Fs>
struct Overload : Fs... {
    using Fs::operator()...;
};

template <typename... Fs>
Overload(Fs...) -> Overload<Fs...>;

namespace detail_variant {

template <typename... Ts>
consteval size_t MaxSize() noexcept {
    size_t m = 1;
    ((m = sizeof(Ts) > m ? sizeof(Ts) : m), ...);
    return m;
}

template <typename... Ts>
consteval size_t MaxAlign() noexcept {
    size_t m = 1;
    ((m = alignof(Ts) > m ? alignof(Ts) : m), ...);
    return m;
}

template <typename Target, typename... Ts>
consteval size_t TypeCount() noexcept {
    size_t count = 0;
    ((count += std::is_same_v<Target, Ts> ? 1u : 0u), ...);
    return count;
}

template <typename Target, typename... Ts>
consteval uint8_t TypeIndex() noexcept {
    uint8_t idx = 0;
    bool found = false;
    ((!found ? (std::is_same_v<Target, Ts> ? (found = true) : (++idx, false)) : false), ...);
    return found ? idx : 255u;
}

template <typename U, typename... Ts>
consteval size_t ConvertibleCount() noexcept {
    size_t count = 0;
    ((count += std::is_constructible_v<Ts, U> ? 1u : 0u), ...);
    return count;
}

template <typename U, typename... Ts>
consteval uint8_t FirstConvertibleIndex() noexcept {
    uint8_t idx = 0;
    bool found = false;
    ((!found ? (std::is_constructible_v<Ts, U> ? (found = true) : (++idx, false)) : false), ...);
    return found ? idx : 255u;
}

template <size_t Idx, typename T0, typename... Rest>
struct TypeAtImpl {
    using type = typename TypeAtImpl<Idx - 1, Rest...>::type;
};

template <typename T0, typename... Rest>
struct TypeAtImpl<0, T0, Rest...> {
    using type = T0;
};

template <size_t Idx, typename... Ts>
using TypeAt = typename TypeAtImpl<Idx, Ts...>::type;

template <typename T>
inline void DestroyAt(uint8_t* storage) noexcept {
    reinterpret_cast<T*>(storage)->~T();
}

template <typename T>
inline void CopyConstructAt(uint8_t* dst, const uint8_t* src) noexcept(std::is_nothrow_copy_constructible_v<T>) {
    ::new (dst) T(*reinterpret_cast<const T*>(src));
}

template <typename T>
inline void MoveConstructAt(uint8_t* dst, uint8_t* src) noexcept(std::is_nothrow_move_constructible_v<T>) {
    ::new (dst) T(std::move(*reinterpret_cast<T*>(src)));
}

template <typename T>
inline void CopyAssignAt(uint8_t* dst, const uint8_t* src) {
    if constexpr (std::is_copy_assignable_v<T>) {
        *reinterpret_cast<T*>(dst) = *reinterpret_cast<const T*>(src);
    } else {
        DestroyAt<T>(dst);
        CopyConstructAt<T>(dst, src);
    }
}

template <typename T>
inline void MoveAssignAt(uint8_t* dst, uint8_t* src) noexcept(
    std::is_move_assignable_v<T> ? std::is_nothrow_move_assignable_v<T>
                                 : std::is_nothrow_move_constructible_v<T>) {
    if constexpr (std::is_move_assignable_v<T>) {
        *reinterpret_cast<T*>(dst) = std::move(*reinterpret_cast<T*>(src));
    } else {
        DestroyAt<T>(dst);
        MoveConstructAt<T>(dst, src);
    }
}

template <typename FnPtr>
struct FnPtrWrapper;

template <typename R, typename... Args>
struct FnPtrWrapper<R (*)(Args...)> {
    R (*fn)(Args...);
    constexpr R operator()(Args... args) const { return fn(static_cast<Args>(args)...); }
};

template <typename R, typename... Args>
struct FnPtrWrapper<R (*)(Args...) noexcept> {
    R (*fn)(Args...) noexcept;
    constexpr R operator()(Args... args) const noexcept { return fn(static_cast<Args>(args)...); }
};

template <typename F>
constexpr decltype(auto) WrapCallable(F&& f) noexcept {
    using D = std::decay_t<F>;
    if constexpr (std::is_pointer_v<D> && std::is_function_v<std::remove_pointer_t<D>>) {
        return FnPtrWrapper<D>{f};
    } else {
        return std::forward<F>(f);
    }
}

template <size_t I, typename Ret, bool IsConst, bool IsRvalue, typename StoragePtr, typename Visitor, typename T0, typename... Rest>
constexpr Ret DispatchMatch(uint8_t idx, StoragePtr storage, Visitor&& vis) {
    using PtrT  = std::conditional_t<IsConst, const T0*, T0*>;
    using QualT = std::conditional_t<IsConst, const T0&, std::conditional_t<IsRvalue, T0&&, T0&>>;

    if constexpr (sizeof...(Rest) == 0) {
        FN_ASSERT(idx == I, "fn::Variant::Match invalid index");
        auto* ptr = reinterpret_cast<PtrT>(storage);
        if constexpr (std::is_void_v<Ret>) {
            vis(static_cast<QualT>(*ptr));
            return;
        } else {
            return static_cast<Ret>(vis(static_cast<QualT>(*ptr)));
        }
    } else {
        if (idx == I) {
            auto* ptr = reinterpret_cast<PtrT>(storage);
            if constexpr (std::is_void_v<Ret>) {
                vis(static_cast<QualT>(*ptr));
                return;
            } else {
                return static_cast<Ret>(vis(static_cast<QualT>(*ptr)));
            }
        }
        return DispatchMatch<I + 1, Ret, IsConst, IsRvalue, StoragePtr, Visitor, Rest...>(
            idx, storage, std::forward<Visitor>(vis));
    }
}

} // namespace detail_variant

template <typename... Ts>
class Variant {
    static_assert(sizeof...(Ts) > 0 && sizeof...(Ts) <= 255, "fn::Variant requires 1..255 alternatives");

    static constexpr size_t kMaxSize  = detail_variant::MaxSize<Ts...>();
    static constexpr size_t kMaxAlign = detail_variant::MaxAlign<Ts...>();

    alignas(kMaxAlign) uint8_t storage_[kMaxSize]{};
    uint8_t index_ = 0;

    template <size_t... Is>
    void DestroyImpl(std::index_sequence<Is...>) noexcept {
        if constexpr (!(std::is_trivially_destructible_v<Ts> && ...)) {
            ((index_ == Is ? (detail_variant::DestroyAt<Ts>(storage_), true) : false) || ...);
        }
    }

    template <size_t... Is>
    void CopyConstructImpl(const Variant& o, std::index_sequence<Is...>) {
        ((index_ == Is ? (detail_variant::CopyConstructAt<Ts>(storage_, o.storage_), true) : false) || ...);
    }

    template <size_t... Is>
    void MoveConstructImpl(Variant& o, std::index_sequence<Is...>) noexcept(
        (std::is_nothrow_move_constructible_v<Ts> && ...)) {
        ((index_ == Is ? (detail_variant::MoveConstructAt<Ts>(storage_, o.storage_), true) : false) || ...);
    }

    template <size_t... Is>
    void CopyAssignSameImpl(const Variant& o, std::index_sequence<Is...>) {
        ((index_ == Is ? (detail_variant::CopyAssignAt<Ts>(storage_, o.storage_), true) : false) || ...);
    }

    template <size_t... Is>
    void MoveAssignSameImpl(Variant& o, std::index_sequence<Is...>) noexcept(
        ((std::is_move_assignable_v<Ts> ? std::is_nothrow_move_assignable_v<Ts>
                                        : std::is_nothrow_move_constructible_v<Ts>) && ...)) {
        ((index_ == Is ? (detail_variant::MoveAssignAt<Ts>(storage_, o.storage_), true) : false) || ...);
    }

    template <size_t... Is>
    bool EqualsImpl(const Variant& o, std::index_sequence<Is...>) const {
        return ((index_ == Is
                     ? (*reinterpret_cast<const Ts*>(storage_) == *reinterpret_cast<const Ts*>(o.storage_))
                     : false) || ...);
    }

    template <bool IsConst, bool IsRvalue, typename Visitor>
    auto DispatchVisitor(Visitor& vis) {
        using StoragePtr = std::conditional_t<IsConst, const uint8_t*, uint8_t*>;
        if constexpr (IsConst) {
            static_assert((std::is_invocable_v<Visitor&, const Ts&> && ...),
                          "fn::Variant::Match must exhaustively handle every alternative");
            using Ret = std::common_type_t<std::invoke_result_t<Visitor&, const Ts&>...>;
            return detail_variant::DispatchMatch<0, Ret, true, false, StoragePtr, Visitor&, Ts...>(
                index_, storage_, vis);
        } else if constexpr (IsRvalue) {
            static_assert((std::is_invocable_v<Visitor&, Ts&&> && ...),
                          "fn::Variant::Match must exhaustively handle every alternative");
            using Ret = std::common_type_t<std::invoke_result_t<Visitor&, Ts&&>...>;
            return detail_variant::DispatchMatch<0, Ret, false, true, StoragePtr, Visitor&, Ts...>(
                index_, storage_, vis);
        } else {
            static_assert((std::is_invocable_v<Visitor&, Ts&> && ...),
                          "fn::Variant::Match must exhaustively handle every alternative");
            using Ret = std::common_type_t<std::invoke_result_t<Visitor&, Ts&>...>;
            return detail_variant::DispatchMatch<0, Ret, false, false, StoragePtr, Visitor&, Ts...>(
                index_, storage_, vis);
        }
    }

    template <typename Visitor>
    auto DispatchVisitorConst(Visitor& vis) const {
        static_assert((std::is_invocable_v<Visitor&, const Ts&> && ...),
                      "fn::Variant::Match must exhaustively handle every alternative");
        using Ret = std::common_type_t<std::invoke_result_t<Visitor&, const Ts&>...>;
        return detail_variant::DispatchMatch<0, Ret, true, false, const uint8_t*, Visitor&, Ts...>(
            index_, storage_, vis);
    }

    template <typename T>
    struct InPlaceTag {};

    template <typename T, typename... Args>
    explicit Variant(InPlaceTag<T>, Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>)
        : index_(detail_variant::TypeIndex<T, Ts...>()) {
        ::new (storage_) T(std::forward<Args>(args)...);
    }

public:
    using FirstT = detail_variant::TypeAt<0, Ts...>;

    Variant() noexcept(std::is_nothrow_default_constructible_v<FirstT>)
        requires std::is_default_constructible_v<FirstT>
        : index_(0) {
        ::new (storage_) FirstT();
    }

    template <typename U>
    requires (!std::is_same_v<std::remove_cvref_t<U>, Variant> &&
              detail_variant::TypeCount<std::remove_cvref_t<U>, Ts...>() == 1 &&
              std::is_constructible_v<std::remove_cvref_t<U>, U&&>)
    Variant(U&& val) noexcept(std::is_nothrow_constructible_v<std::remove_cvref_t<U>, U&&>)
        : index_(detail_variant::TypeIndex<std::remove_cvref_t<U>, Ts...>()) {
        using Alt = std::remove_cvref_t<U>;
        ::new (storage_) Alt(std::forward<U>(val));
    }

    template <typename U>
    requires (!std::is_same_v<std::remove_cvref_t<U>, Variant> &&
              detail_variant::TypeCount<std::remove_cvref_t<U>, Ts...>() == 0 &&
              detail_variant::ConvertibleCount<U&&, Ts...>() == 1)
    Variant(U&& val) noexcept(
        std::is_nothrow_constructible_v<
            detail_variant::TypeAt<detail_variant::FirstConvertibleIndex<U&&, Ts...>(), Ts...>, U&&>)
        : index_(detail_variant::FirstConvertibleIndex<U&&, Ts...>()) {
        using Alt = detail_variant::TypeAt<detail_variant::FirstConvertibleIndex<U&&, Ts...>(), Ts...>;
        ::new (storage_) Alt(std::forward<U>(val));
    }

    template <typename T, typename... Args>
    requires (detail_variant::TypeCount<T, Ts...>() == 1 && std::is_constructible_v<T, Args&&...>)
    static Variant Make(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
        return Variant(InPlaceTag<T>{}, std::forward<Args>(args)...);
    }

    ~Variant() requires (std::is_trivially_destructible_v<Ts> && ...) = default;
    ~Variant() noexcept {
        DestroyImpl(std::index_sequence_for<Ts...>{});
    }

    Variant(const Variant& o)
        requires (std::is_copy_constructible_v<Ts> && ...)
        : index_(o.index_) {
        CopyConstructImpl(o, std::index_sequence_for<Ts...>{});
    }

    Variant(Variant&& o) noexcept((std::is_nothrow_move_constructible_v<Ts> && ...))
        requires (std::is_move_constructible_v<Ts> && ...)
        : index_(o.index_) {
        MoveConstructImpl(o, std::index_sequence_for<Ts...>{});
    }

    Variant& operator=(const Variant& o)
        requires (std::is_copy_constructible_v<Ts> && ...) {
        if (this != &o) {
            if (index_ == o.index_) {
                CopyAssignSameImpl(o, std::index_sequence_for<Ts...>{});
            } else {
                DestroyImpl(std::index_sequence_for<Ts...>{});
                index_ = o.index_;
                CopyConstructImpl(o, std::index_sequence_for<Ts...>{});
            }
        }
        return *this;
    }

    Variant& operator=(Variant&& o) noexcept(
        (std::is_nothrow_move_constructible_v<Ts> && ...) &&
        ((std::is_move_assignable_v<Ts> ? std::is_nothrow_move_assignable_v<Ts> : true) && ...))
        requires (std::is_move_constructible_v<Ts> && ...) {
        if (this != &o) {
            if (index_ == o.index_) {
                MoveAssignSameImpl(o, std::index_sequence_for<Ts...>{});
            } else {
                DestroyImpl(std::index_sequence_for<Ts...>{});
                index_ = o.index_;
                MoveConstructImpl(o, std::index_sequence_for<Ts...>{});
            }
        }
        return *this;
    }

    template <typename U>
    requires (!std::is_same_v<std::remove_cvref_t<U>, Variant> &&
              detail_variant::TypeCount<std::remove_cvref_t<U>, Ts...>() == 1 &&
              std::is_constructible_v<std::remove_cvref_t<U>, U&&>)
    Variant& operator=(U&& val) {
        using Alt = std::remove_cvref_t<U>;
        constexpr uint8_t target_idx = detail_variant::TypeIndex<Alt, Ts...>();
        if (index_ == target_idx) {
            if constexpr (std::is_assignable_v<Alt&, U&&>) {
                *reinterpret_cast<Alt*>(storage_) = std::forward<U>(val);
            } else {
                detail_variant::DestroyAt<Alt>(storage_);
                ::new (storage_) Alt(std::forward<U>(val));
            }
        } else {
            DestroyImpl(std::index_sequence_for<Ts...>{});
            index_ = target_idx;
            ::new (storage_) Alt(std::forward<U>(val));
        }
        return *this;
    }

    template <typename U>
    requires (!std::is_same_v<std::remove_cvref_t<U>, Variant> &&
              detail_variant::TypeCount<std::remove_cvref_t<U>, Ts...>() == 0 &&
              detail_variant::ConvertibleCount<U&&, Ts...>() == 1)
    Variant& operator=(U&& val) {
        constexpr uint8_t target_idx = detail_variant::FirstConvertibleIndex<U&&, Ts...>();
        using Alt = detail_variant::TypeAt<target_idx, Ts...>;
        if (index_ == target_idx) {
            if constexpr (std::is_assignable_v<Alt&, U&&>) {
                *reinterpret_cast<Alt*>(storage_) = std::forward<U>(val);
            } else {
                detail_variant::DestroyAt<Alt>(storage_);
                ::new (storage_) Alt(std::forward<U>(val));
            }
        } else {
            DestroyImpl(std::index_sequence_for<Ts...>{});
            index_ = target_idx;
            ::new (storage_) Alt(std::forward<U>(val));
        }
        return *this;
    }

    template <typename T, typename... Args>
    requires (detail_variant::TypeCount<T, Ts...>() == 1 && std::is_constructible_v<T, Args&&...>)
    T& Emplace(Args&&... args) {
        DestroyImpl(std::index_sequence_for<Ts...>{});
        index_ = detail_variant::TypeIndex<T, Ts...>();
        return *::new (storage_) T(std::forward<Args>(args)...);
    }

    constexpr size_t Index() const noexcept { return index_; }

    template <typename T>
    requires (detail_variant::TypeCount<T, Ts...>() == 1)
    constexpr bool Is() const noexcept {
        return index_ == detail_variant::TypeIndex<T, Ts...>();
    }

    template <typename T>
    requires (detail_variant::TypeCount<T, Ts...>() == 1)
    T* Ptr() noexcept {
        return Is<T>() ? reinterpret_cast<T*>(storage_) : nullptr;
    }

    template <typename T>
    requires (detail_variant::TypeCount<T, Ts...>() == 1)
    const T* Ptr() const noexcept {
        return Is<T>() ? reinterpret_cast<const T*>(storage_) : nullptr;
    }

    template <typename T>
    requires (detail_variant::TypeCount<T, Ts...>() == 1 && std::is_copy_constructible_v<T>)
    Option<T> As() const& noexcept(std::is_nothrow_copy_constructible_v<T>) {
        if (const T* p = Ptr<T>()) return Option<T>(*p);
        return {};
    }

    template <typename T>
    requires (detail_variant::TypeCount<T, Ts...>() == 1 && std::is_move_constructible_v<T>)
    Option<T> As() && noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (T* p = Ptr<T>()) return Option<T>(std::move(*p));
        return {};
    }

    bool operator==(const Variant& o) const
        requires ((requires(const Ts& a, const Ts& b) { { a == b } -> std::convertible_to<bool>; }) && ...) {
        if (index_ != o.index_) return false;
        return EqualsImpl(o, std::index_sequence_for<Ts...>{});
    }

    template <typename... Fs>
    requires (sizeof...(Fs) >= 1)
    auto Match(Fs&&... fns) & {
        if constexpr (sizeof...(Fs) == 1) {
            auto&& vis = detail_variant::WrapCallable(std::forward<Fs>(fns)...);
            return DispatchVisitor<false, false>(vis);
        } else {
            Overload vis{detail_variant::WrapCallable(std::forward<Fs>(fns))...};
            return DispatchVisitor<false, false>(vis);
        }
    }

    template <typename... Fs>
    requires (sizeof...(Fs) >= 1)
    auto Match(Fs&&... fns) const& {
        if constexpr (sizeof...(Fs) == 1) {
            auto&& vis = detail_variant::WrapCallable(std::forward<Fs>(fns)...);
            return DispatchVisitorConst(vis);
        } else {
            Overload vis{detail_variant::WrapCallable(std::forward<Fs>(fns))...};
            return DispatchVisitorConst(vis);
        }
    }

    template <typename... Fs>
    requires (sizeof...(Fs) >= 1)
    auto Match(Fs&&... fns) && {
        if constexpr (sizeof...(Fs) == 1) {
            auto&& vis = detail_variant::WrapCallable(std::forward<Fs>(fns)...);
            return DispatchVisitor<false, true>(vis);
        } else {
            Overload vis{detail_variant::WrapCallable(std::forward<Fs>(fns))...};
            return DispatchVisitor<false, true>(vis);
        }
    }
};

template <typename VarT, typename... Fs>
auto Match(VarT&& v, Fs&&... fns) {
    return std::forward<VarT>(v).Match(std::forward<Fs>(fns)...);
}

} // namespace fn

namespace nx = ::fn;

namespace std::ranges {
template <typename T, size_t N, typename P>
inline constexpr bool enable_borrowed_range<::fn::Vec<T, N, P>> = true;
} // namespace std::ranges
