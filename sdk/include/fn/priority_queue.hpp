#pragma once

// fn::PriorityQueue<T, Less, D, InlineN>: d-ary max-heap (D=4 default) over fn::Vec.
// "Less" orders like std::priority_queue: top() is the greatest element.
// Allocation goes through Vec's MemPolicy (PluginHeap quota); no exceptions.

#include <cstddef>
#include <cstdint>
#include <utility>

#include "fn/vec.hpp"

namespace fn {

template <typename T>
struct DefaultLess {
    constexpr bool operator()(const T& a, const T& b) const { return a < b; }
};

template <typename T, typename Less = DefaultLess<T>, size_t D = 4, size_t InlineN = 16>
class PriorityQueue {
    static_assert(D >= 2, "fn::PriorityQueue arity must be >= 2");
    Vec<T, InlineN> h_;
    [[no_unique_address]] Less less_{};

    // What: restore heap order upwards.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    void SiftUp(size_t i) {
        while (i > 0) {
            const size_t p = (i - 1) / D;
            if (!less_(h_[p], h_[i])) break;
            std::swap(h_[p], h_[i]);
            i = p;
        }
    }
    // What: restore heap order downwards.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    void SiftDown(size_t i) {
        const size_t n = h_.size();
        for (;;) {
            size_t best = i;
            const size_t first = i * D + 1;
            for (size_t c = first; c < first + D && c < n; ++c)
                if (less_(h_[best], h_[c])) best = c;
            if (best == i) break;
            std::swap(h_[best], h_[i]);
            i = best;
        }
    }

public:
    PriorityQueue() = default;
    explicit PriorityQueue(Less l) : less_(std::move(l)) {}

    bool Empty() const noexcept { return h_.size() == 0; }
    // What: number of stored elements.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    size_t Size() const noexcept { return h_.size(); }
    // What: remove all elements.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    void Clear() { while (h_.size()) h_.Pop(); }

    // What: insert an element.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    void Push(T v) {
        h_.Push(std::move(v));
        SiftUp(h_.size() - 1);
    }
    // Greatest element; queue must be non-empty.
    // What: greatest element (queue must be non-empty).
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    const T& Top() const noexcept {
        FN_ASSERT(h_.size() > 0, "fn::PriorityQueue::Top on empty queue");
        return h_[0];
    }
    // What: remove and return the greatest element.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    Option<T> Pop() {
        if (h_.size() == 0) return {};
        T out = std::move(h_[0]);
        if (h_.size() > 1) {
            h_[0] = std::move(h_[h_.size() - 1]);
            h_.Pop();
            SiftDown(0);
        } else {
            h_.Pop();
        }
        return Option<T>(std::move(out));
    }
};

} // namespace fn
