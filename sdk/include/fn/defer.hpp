#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace fn {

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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr void Dismiss() noexcept { active_ = false; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsActive() const noexcept { return active_; }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename FnT>
Defer(FnT) -> Defer<FnT>;

} // namespace fn
