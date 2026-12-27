#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

#include "fn/crt.hpp"
#include "fn/option.hpp"

namespace fn {

template <typename... Fs>
struct Overload : Fs... {
    using Fs::operator()...;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename... Fs>
Overload(Fs...) -> Overload<Fs...>;

// Conventional name (std::visit idiom); same type as Overload, CTAD included.
template <typename... Fs>
struct Overloaded : Fs... {
    using Fs::operator()...;
};
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename... Fs>
Overloaded(Fs...) -> Overloaded<Fs...>;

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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <size_t... Is>
    void DestroyImpl(std::index_sequence<Is...>) noexcept {
        if constexpr (!(std::is_trivially_destructible_v<Ts> && ...)) {
            ((index_ == Is ? (detail_variant::DestroyAt<Ts>(storage_), true) : false) || ...);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <size_t... Is>
    void CopyConstructImpl(const Variant& o, std::index_sequence<Is...>) {
        ((index_ == Is ? (detail_variant::CopyConstructAt<Ts>(storage_, o.storage_), true) : false) || ...);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <size_t... Is>
    void MoveConstructImpl(Variant& o, std::index_sequence<Is...>) noexcept(
        (std::is_nothrow_move_constructible_v<Ts> && ...)) {
        ((index_ == Is ? (detail_variant::MoveConstructAt<Ts>(storage_, o.storage_), true) : false) || ...);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <size_t... Is>
    void CopyAssignSameImpl(const Variant& o, std::index_sequence<Is...>) {
        ((index_ == Is ? (detail_variant::CopyAssignAt<Ts>(storage_, o.storage_), true) : false) || ...);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <size_t... Is>
    void MoveAssignSameImpl(Variant& o, std::index_sequence<Is...>) noexcept(
        ((std::is_move_assignable_v<Ts> ? std::is_nothrow_move_assignable_v<Ts>
                                        : std::is_nothrow_move_constructible_v<Ts>) && ...)) {
        ((index_ == Is ? (detail_variant::MoveAssignAt<Ts>(storage_, o.storage_), true) : false) || ...);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <size_t... Is>
    bool EqualsImpl(const Variant& o, std::index_sequence<Is...>) const {
        return ((index_ == Is
                     ? (*reinterpret_cast<const Ts*>(storage_) == *reinterpret_cast<const Ts*>(o.storage_))
                     : false) || ...);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    template <size_t I>
    struct IndexTag {};

    template <size_t I, typename... Args>
    explicit Variant(IndexTag<I>, Args&&... args) noexcept
        : index_(I) {
        ::new (storage_) detail_variant::TypeAt<I, Ts...>(std::forward<Args>(args)...);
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

    template <size_t I, typename... Args>
    requires (I < sizeof...(Ts))
    static Variant MakeAt(Args&&... args) noexcept {
        return Variant(IndexTag<I>{}, std::forward<Args>(args)...);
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

// Forwards to member Match; constrained so hero dispatch stays viable for CHero.
template <typename VarT, typename... Fs>
requires requires(VarT&& v, Fs&&... fns) {
    std::forward<VarT>(v).Match(std::forward<Fs>(fns)...);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
auto Match(VarT&& v, Fs&&... fns) {
    return std::forward<VarT>(v).Match(std::forward<Fs>(fns)...);
}

} // namespace fn
