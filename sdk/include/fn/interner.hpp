#pragma once

// fn::Interner: string -> stable uint32 id (once), then compare numbers.
// Open-addressing table keyed by FNV-1a; string bytes live in one growing
// arena (fn::Vec<char>), ids index a span table. Id 0 is reserved for "none".
// Views returned by Name() are invalidated by the next Intern() that grows
// the arena: copy if you need to keep them.

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "fn/hash.hpp"
#include "fn/vec.hpp"

namespace fn {

class Interner {
    struct Span { uint32_t off, len, hash; };
    Vec<char, 256> arena_;
    Vec<Span, 32> spans_;        // spans_[id-1]
    Vec<uint32_t, 64> table_;    // ids, 0 = empty; size is a power of two
    size_t used_ = 0;

    // What: compare an interned span with a view.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    bool Eq(const Span& s, std::string_view v) const noexcept {
        if (s.len != v.size()) return false;
        for (uint32_t i = 0; i < s.len; ++i)
            if (arena_[s.off + i] != v[i]) return false;
        return true;
    }
    // What: grow and rebuild the id table.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    void Rehash(size_t cap) {
        Vec<uint32_t, 64> nt;
        for (size_t i = 0; i < cap; ++i) nt.Push(0u);
        for (size_t id = 1; id <= spans_.size(); ++id) {
            size_t i = spans_[id - 1].hash & (cap - 1);
            while (nt[i] != 0) i = (i + 1) & (cap - 1);
            nt[i] = static_cast<uint32_t>(id);
        }
        table_ = std::move(nt);
    }

public:
    static constexpr uint32_t kNone = 0;

    // Interns v; returns the existing id when seen before.
    // What: id for a string, inserting it on first sight.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    uint32_t Intern(std::string_view v) {
        if (table_.size() == 0) Rehash(64);
        const uint32_t h = Fnv1a32(v);
        size_t cap = table_.size();
        size_t i = h & (cap - 1);
        while (table_[i] != 0) {
            if (spans_[table_[i] - 1].hash == h && Eq(spans_[table_[i] - 1], v)) return table_[i];
            i = (i + 1) & (cap - 1);
        }
        const uint32_t off = static_cast<uint32_t>(arena_.size());
        for (char c : v) arena_.Push(c);
        spans_.Push(Span{off, static_cast<uint32_t>(v.size()), h});
        const uint32_t id = static_cast<uint32_t>(spans_.size());
        table_[i] = id;
        if (++used_ * 2 > cap) Rehash(cap * 2);
        return id;
    }
    // Lookup without inserting; kNone when absent.
    // What: id of a string without inserting (0 when absent).
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    uint32_t Find(std::string_view v) const noexcept {
        if (table_.size() == 0) return kNone;
        const uint32_t h = Fnv1a32(v);
        const size_t cap = table_.size();
        size_t i = h & (cap - 1);
        while (table_[i] != 0) {
            if (spans_[table_[i] - 1].hash == h && Eq(spans_[table_[i] - 1], v)) return table_[i];
            i = (i + 1) & (cap - 1);
        }
        return kNone;
    }
    // What: string for an id (empty when unknown).
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    std::string_view Name(uint32_t id) const noexcept {
        if (id == kNone || id > spans_.size()) return {};
        const Span& s = spans_[id - 1];
        return {arena_.begin() + s.off, s.len};
    }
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
    size_t Size() const noexcept { return spans_.size(); }
};

} // namespace fn
