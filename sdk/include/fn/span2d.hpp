#pragma once

// fn::Span2D<T>: non-owning row-major 2D view over a flat buffer (mdspan-lite).
// For map grids, heat maps, fog. Bounds-checked At() returns a pointer or null.

#include <cstddef>
#include <cstdint>

#include "fn/crt.hpp"

namespace fn {

template <typename T>
class Span2D {
    T* p_ = nullptr;
    size_t w_ = 0, h_ = 0, stride_ = 0;

public:
    constexpr Span2D() noexcept = default;
    constexpr Span2D(T* p, size_t w, size_t h) noexcept : p_(p), w_(w), h_(h), stride_(w) {}
    constexpr Span2D(T* p, size_t w, size_t h, size_t stride) noexcept
        : p_(p), w_(w), h_(h), stride_(stride) {
        FN_ASSERT(stride >= w, "fn::Span2D stride < width");
    }

    // What: number of columns.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr size_t Width() const noexcept { return w_; }
    // What: number of rows.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr size_t Height() const noexcept { return h_; }
    // What: membership test.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr bool Contains(size_t x, size_t y) const noexcept { return x < w_ && y < h_; }

    constexpr T& operator()(size_t x, size_t y) const noexcept {
        FN_ASSERT(Contains(x, y), "fn::Span2D index out of range");
        return p_[y * stride_ + x];
    }
    // What: bounds-checked element pointer or null.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr T* At(size_t x, size_t y) const noexcept {
        return Contains(x, y) ? &p_[y * stride_ + x] : nullptr;
    }
    // What: pointer to the start of a row.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr T* Row(size_t y) const noexcept {
        FN_ASSERT(y < h_, "fn::Span2D row out of range");
        return p_ + y * stride_;
    }
    // Sub-rectangle view sharing storage; clamped to the parent.
    // What: clamped sub-rectangle view sharing storage.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr Span2D Sub(size_t x, size_t y, size_t w, size_t h) const noexcept {
        if (x >= w_ || y >= h_) return {};
        if (w > w_ - x) w = w_ - x;
        if (h > h_ - y) h = h_ - y;
        return Span2D(p_ + y * stride_ + x, w, h, stride_);
    }
};

} // namespace fn
