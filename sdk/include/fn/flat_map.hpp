#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <span>
#include <type_traits>
#include <utility>

#include "fn/crt.hpp"
#include "fn/mem.hpp"

namespace fn {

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
    uint32_t mut_ = 0;

    // What: bump the mutation generation after a mutating op.
    // Low-level: counter increment, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    void Bump() noexcept { ++mut_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Rehash(uint32_t new_cap) {
        FN_ASSERT(new_cap > 0 && (new_cap & (new_cap - 1u)) == 0u, "fn::FlatMap::Rehash needs pow2 capacity");
        FN_ASSERT(new_cap <= SIZE_MAX / sizeof(Bucket), "fn::FlatMap size overflow");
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
        Bump();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
        Bump();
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

        using MapPtr = std::conditional_t<IsConst, const FlatMap*, FlatMap*>;
        BucketPtr buckets_ = nullptr;
        uint32_t  cap_     = 0;
        uint32_t  idx_     = 0;
        MapPtr    map_     = nullptr;
        uint32_t  gen_     = 0;

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        void SkipEmpty() noexcept {
            while (idx_ < cap_ && buckets_[idx_].state != State::Filled) {
                ++idx_;
            }
        }

        // What: trap on use after the map was mutated.
        // Low-level: generation compare, no host verbs.
        // Cost: one branch, no locks.
        // Thread: owning thread only.
        // Unit: —
        // Thread level: Any
        // Phase: —
        // Price: Cheap — one branch, no locks.
        // Source: —
        // Since: —
        void Check() const noexcept {
            FN_ASSERT(map_ != nullptr, "FlatMap iterator is null");
            FN_ASSERT(gen_ == map_->mut_, "FlatMap iterator invalidated by mutation");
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
        BasicIterator(BucketPtr buckets, uint32_t cap, uint32_t idx, MapPtr map) noexcept
            : buckets_(buckets), cap_(cap), idx_(idx), map_(map), gen_(map ? map->mut_ : 0) {
            SkipEmpty();
        }

        template <bool OtherConst>
        requires (IsConst && !OtherConst)
        BasicIterator(const BasicIterator<OtherConst>& other) noexcept
            : buckets_(other.buckets_), cap_(other.cap_), idx_(other.idx_),
              map_(other.map_), gen_(other.gen_) {}

        // What: snapshot generation of this iterator for debug comparison.
        // Low-level: field load, no host verbs.
        // Cost: O(1), no locks.
        // Thread: any thread.
        uint32_t Gen() const noexcept { return gen_; }

        RefType operator*() const noexcept {
            Check();
            FN_ASSERT(idx_ < cap_, "FlatMap iterator out of bounds");
            return RefType{buckets_[idx_].key, buckets_[idx_].val};
        }

        ArrowProxy operator->() const noexcept {
            return ArrowProxy{**this};
        }

        BasicIterator& operator++() noexcept {
            Check();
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Clear() noexcept {
        if (!buckets_) return;
        if (count_ > 0) Bump();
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
        if (found) {
            Bump();
            return buckets_[target].val;
        }
        return InitSlot(target, key);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    V& InsertOrAssign(const K& key, V val) {
        bool found = false;
        uint32_t target = ProbeForInsert(key, found);
        if (found) {
            buckets_[target].val = std::move(val);
            Bump();
            return buckets_[target].val;
        }
        return InitSlot(target, key, std::move(val));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    V& GetOrInsert(const K& key, V default_val) {
        bool found = false;
        uint32_t target = ProbeForInsert(key, found);
        if (found) return buckets_[target].val;
        return InitSlot(target, key, std::move(default_val));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Iterator      begin() noexcept { return Iterator(buckets_, cap_, 0, this); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Iterator      end() noexcept { return Iterator(buckets_, cap_, cap_, this); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ConstIterator begin() const noexcept { return ConstIterator(buckets_, cap_, 0, this); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ConstIterator end() const noexcept { return ConstIterator(buckets_, cap_, cap_, this); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ConstIterator cbegin() const noexcept { return ConstIterator(buckets_, cap_, 0, this); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ConstIterator cend() const noexcept { return ConstIterator(buckets_, cap_, cap_, this); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Contains(const K& key) const noexcept { return Find(key) != nullptr; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
                Bump();
                return true;
            }
            idx = (idx + 1) & mask;
        }
        return false;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    V GetOr(const K& key, V fallback) const noexcept {
        const V* p = Find(key);
        return p ? *p : std::move(fallback);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reserve(uint32_t min_cap) {
        if (min_cap <= cap_) return;
        uint32_t next_c = 16;
        while (next_c < min_cap) {
            FN_ASSERT(next_c <= UINT32_MAX / 2u, "fn::FlatMap::Reserve capacity overflow");
            next_c *= 2;
        }
        Rehash(next_c);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
        if (removed > 0) Bump();
        return removed;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t Size() const noexcept { return count_; }

    // What: live entry count, fn spelling.
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    uint32_t Len() const noexcept { return count_; }

    // What: checked value access, empty Option when the key is missing.
    // Low-level: open-addressing probe, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    Option<V*> At(const K& key) noexcept {
        V* p = Find(key);
        if (p == nullptr) return {};
        return Option<V*>{p};
    }

    // What: checked const value access, empty Option when the key is missing.
    // Low-level: open-addressing probe, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: any thread while the map is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    Option<const V*> At(const K& key) const noexcept {
        const V* p = Find(key);
        if (p == nullptr) return {};
        return Option<const V*>{p};
    }

    // What: mutation generation, bumps on every mutating op.
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    uint32_t Mutation() const noexcept { return mut_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool     Empty() const noexcept { return count_ == 0; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t Capacity() const noexcept { return cap_; }
};

} // namespace fn
