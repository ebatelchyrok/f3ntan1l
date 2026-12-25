#pragma once

#include "dota/entities.hpp"
#include "fn/crt.hpp"
#include "fn/mem.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

namespace dota {

template <typename V, size_t InlineCapacity = 128, typename MemPolicy = fn::QuotaPolicy>
class EntityMap {
    enum class SlotState : uint8_t { Empty = 0, Filled = 1, Tombstone = 2 };

    struct Slot {
        uint64_t  raw_handle = 0;
        uint32_t  serial     = 0;
        uint32_t  index      = 0;
        SlotState state      = SlotState::Empty;
        alignas(V) uint8_t val_buf[sizeof(V)]{};

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        V*       ValPtr() noexcept { return reinterpret_cast<V*>(val_buf); }
        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        const V* ValPtr() const noexcept { return reinterpret_cast<const V*>(val_buf); }
    };

    Slot*    slots_      = nullptr;
    uint32_t cap_        = 0;
    uint32_t count_      = 0;
    uint32_t used_slots_ = 0;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr uint32_t NextPow2(size_t n) noexcept {
        size_t p = 16;
        while (p < n && p < (size_t{1} << 30)) p <<= 1;
        return static_cast<uint32_t>(p);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr uint32_t InitialCap() noexcept {
        return NextPow2(InlineCapacity >= 16 ? InlineCapacity : 16);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr uint32_t HashIndex(uint32_t idx) noexcept {
        uint32_t x = idx;
        x = ((x >> 16) ^ x) * 0x45d9f3bu;
        x = ((x >> 16) ^ x) * 0x45d9f3bu;
        x = (x >> 16) ^ x;
        return x;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void AssignVal(V& dst, V&& src) noexcept(
        std::is_move_assignable_v<V> ? std::is_nothrow_move_assignable_v<V>
                                     : std::is_nothrow_move_constructible_v<V>) {
        if constexpr (std::is_move_assignable_v<V>) {
            dst = std::move(src);
        } else {
            dst.~V();
            ::new (&dst) V(std::move(src));
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Rehash(uint32_t new_cap) {
        Slot* next = static_cast<Slot*>(MemPolicy::Alloc(static_cast<size_t>(new_cap) * sizeof(Slot), alignof(Slot)));
        for (uint32_t i = 0; i < new_cap; ++i) {
            next[i].raw_handle = 0;
            next[i].serial     = 0;
            next[i].index      = 0;
            next[i].state      = SlotState::Empty;
        }

        uint32_t next_count = 0;
        const uint32_t mask = new_cap - 1;
        for (uint32_t i = 0; i < cap_; ++i) {
            if (slots_[i].state == SlotState::Filled) {
                uint32_t pos = HashIndex(slots_[i].index) & mask;
                while (next[pos].state == SlotState::Filled) {
                    pos = (pos + 1) & mask;
                }
                next[pos].raw_handle = slots_[i].raw_handle;
                next[pos].serial     = slots_[i].serial;
                next[pos].index      = slots_[i].index;
                next[pos].state      = SlotState::Filled;
                ::new (next[pos].val_buf) V(std::move(*slots_[i].ValPtr()));
                slots_[i].ValPtr()->~V();
                ++next_count;
            }
        }

        if (slots_) {
            MemPolicy::Free(slots_, static_cast<size_t>(cap_) * sizeof(Slot), alignof(Slot));
        }
        slots_      = next;
        cap_        = new_cap;
        count_      = next_count;
        used_slots_ = next_count;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Slot* FindSlot(Handle h) const noexcept {
        if (!h.IsValid() || cap_ == 0 || !slots_) return nullptr;
        const uint32_t target_idx = h.Index();
        const uint32_t target_ser = h.Serial();
        const uint32_t mask       = cap_ - 1;
        uint32_t       pos        = HashIndex(target_idx) & mask;

        while (slots_[pos].state != SlotState::Empty) {
            if (slots_[pos].state == SlotState::Filled && slots_[pos].index == target_idx) {
                if (slots_[pos].raw_handle == h.raw && slots_[pos].serial == target_ser) {
                    return &slots_[pos];
                }
                return nullptr;
            }
            pos = (pos + 1) & mask;
        }
        return nullptr;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t ProbeSlot(Handle h, bool& out_same_index, bool& out_same_handle) {
        if (cap_ == 0 || static_cast<uint64_t>(used_slots_ + 1) * 10ULL >= static_cast<uint64_t>(cap_) * 7ULL) {
            uint32_t next_cap = (cap_ == 0) ? InitialCap() : (count_ * 2 >= cap_ ? cap_ * 2 : cap_);
            Rehash(next_cap);
        }

        const uint32_t target_idx = h.Index();
        const uint32_t target_ser = h.Serial();
        const uint32_t mask       = cap_ - 1;
        uint32_t       pos        = HashIndex(target_idx) & mask;
        uint32_t       first_tomb = UINT32_MAX;

        while (slots_[pos].state != SlotState::Empty) {
            if (slots_[pos].state == SlotState::Filled && slots_[pos].index == target_idx) {
                out_same_index  = true;
                out_same_handle = (slots_[pos].raw_handle == h.raw && slots_[pos].serial == target_ser);
                return pos;
            }
            if (slots_[pos].state == SlotState::Tombstone && first_tomb == UINT32_MAX) {
                first_tomb = pos;
            }
            pos = (pos + 1) & mask;
        }

        out_same_index  = false;
        out_same_handle = false;
        return (first_tomb != UINT32_MAX) ? first_tomb : pos;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename... VArgs>
    V& EmplaceNewSlot(uint32_t pos, Handle h, VArgs&&... args) {
        if (slots_[pos].state == SlotState::Empty) {
            ++used_slots_;
        }
        slots_[pos].raw_handle = h.raw;
        slots_[pos].serial     = h.Serial();
        slots_[pos].index      = h.Index();
        slots_[pos].state      = SlotState::Filled;
        V* val_ptr = ::new (slots_[pos].val_buf) V(std::forward<VArgs>(args)...);
        ++count_;
        return *val_ptr;
    }

public:
    constexpr EntityMap() noexcept = default;

    ~EntityMap() noexcept {
        if constexpr (!std::is_trivially_destructible_v<V>) {
            Clear();
        }
        if (slots_) {
            MemPolicy::Free(slots_, static_cast<size_t>(cap_) * sizeof(Slot), alignof(Slot));
            slots_ = nullptr;
            cap_   = 0;
        }
    }

    EntityMap(const EntityMap&) = delete;
    EntityMap& operator=(const EntityMap&) = delete;

    EntityMap(EntityMap&& o) noexcept
        : slots_(o.slots_), cap_(o.cap_), count_(o.count_), used_slots_(o.used_slots_) {
        o.slots_      = nullptr;
        o.cap_        = 0;
        o.count_      = 0;
        o.used_slots_ = 0;
    }

    EntityMap& operator=(EntityMap&& o) noexcept {
        if (this != &o) {
            if constexpr (!std::is_trivially_destructible_v<V>) {
                Clear();
            }
            if (slots_) {
                MemPolicy::Free(slots_, static_cast<size_t>(cap_) * sizeof(Slot), alignof(Slot));
            }
            slots_      = o.slots_;
            cap_        = o.cap_;
            count_      = o.count_;
            used_slots_ = o.used_slots_;
            o.slots_      = nullptr;
            o.cap_        = 0;
            o.count_      = 0;
            o.used_slots_ = 0;
        }
        return *this;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reserve(size_t min_entries) {
        if (min_entries == 0) return;
        size_t want = (min_entries * 10 + 6) / 7;
        uint32_t target = NextPow2(want > InitialCap() ? want : InitialCap());
        if (target > cap_) {
            Rehash(target);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Insert(CEntity ent, V val) {
        const Handle h = ent.Id();
        if (!h.IsValid()) return false;

        bool same_idx = false;
        bool same_handle = false;
        const uint32_t pos = ProbeSlot(h, same_idx, same_handle);
        if (same_idx) {
            if (same_handle) return false;
            slots_[pos].ValPtr()->~V();
            slots_[pos].raw_handle = h.raw;
            slots_[pos].serial     = h.Serial();
            ::new (slots_[pos].val_buf) V(std::move(val));
            return true;
        }
        EmplaceNewSlot(pos, h, std::move(val));
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    V& InsertOrAssign(CEntity ent, V val) {
        const Handle h = ent.Id();
        FN_ASSERT(h.IsValid(), "EntityMap::InsertOrAssign with invalid entity");

        bool same_idx = false;
        bool same_handle = false;
        const uint32_t pos = ProbeSlot(h, same_idx, same_handle);
        if (same_idx) {
            if (same_handle) {
                AssignVal(*slots_[pos].ValPtr(), std::move(val));
                return *slots_[pos].ValPtr();
            }
            slots_[pos].ValPtr()->~V();
            slots_[pos].raw_handle = h.raw;
            slots_[pos].serial     = h.Serial();
            return *::new (slots_[pos].val_buf) V(std::move(val));
        }
        return EmplaceNewSlot(pos, h, std::move(val));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    V* Find(CEntity ent) noexcept {
        Slot* s = FindSlot(ent.Id());
        return s ? s->ValPtr() : nullptr;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const V* Find(CEntity ent) const noexcept {
        const Slot* s = FindSlot(ent.Id());
        return s ? s->ValPtr() : nullptr;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    fn::Option<V> Get(CEntity ent) const noexcept(std::is_nothrow_copy_constructible_v<V>)
        requires std::is_copy_constructible_v<V> {
        const V* p = Find(ent);
        if (p) return fn::Option<V>(*p);
        return {};
    }

    V& operator[](CEntity ent) {
        const Handle h = ent.Id();
        FN_ASSERT(h.IsValid(), "EntityMap::operator[] with invalid entity");

        bool same_idx = false;
        bool same_handle = false;
        const uint32_t pos = ProbeSlot(h, same_idx, same_handle);
        if (same_idx) {
            if (same_handle) {
                return *slots_[pos].ValPtr();
            }
            slots_[pos].ValPtr()->~V();
            slots_[pos].raw_handle = h.raw;
            slots_[pos].serial     = h.Serial();
            return *::new (slots_[pos].val_buf) V{};
        }
        return EmplaceNewSlot(pos, h);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Contains(CEntity ent) const noexcept {
        return Find(ent) != nullptr;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Remove(CEntity ent) noexcept {
        Slot* s = FindSlot(ent.Id());
        if (!s) return false;
        s->ValPtr()->~V();
        s->raw_handle = 0;
        s->serial     = 0;
        s->index      = 0;
        s->state      = SlotState::Tombstone;
        --count_;
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Clear() noexcept {
        if (!slots_) return;
        for (uint32_t i = 0; i < cap_; ++i) {
            if (slots_[i].state == SlotState::Filled) {
                slots_[i].ValPtr()->~V();
            }
            slots_[i].raw_handle = 0;
            slots_[i].serial     = 0;
            slots_[i].index      = 0;
            slots_[i].state      = SlotState::Empty;
        }
        count_      = 0;
        used_slots_ = 0;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t Size() const noexcept { return count_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t Capacity() const noexcept { return cap_; }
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
    template <typename FnT>
    EntityMap& ForEach(FnT&& fn) {
        if (!slots_) return *this;
        for (uint32_t i = 0; i < cap_; ++i) {
            if (slots_[i].state == SlotState::Filled) {
                CEntity ent(Handle{slots_[i].raw_handle});
                if constexpr (std::is_invocable_v<FnT&, CEntity, V&>) {
                    fn(ent, *slots_[i].ValPtr());
                } else {
                    fn(*slots_[i].ValPtr());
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
    template <typename FnT>
    const EntityMap& ForEach(FnT&& fn) const {
        if (!slots_) return *this;
        for (uint32_t i = 0; i < cap_; ++i) {
            if (slots_[i].state == SlotState::Filled) {
                CEntity ent(Handle{slots_[i].raw_handle});
                if constexpr (std::is_invocable_v<FnT&, CEntity, const V&>) {
                    fn(ent, *slots_[i].ValPtr());
                } else {
                    fn(*slots_[i].ValPtr());
                }
            }
        }
        return *this;
    }
};

static_assert(sizeof(EntityMap<int>) <= 64, "dota::EntityMap must stay small on the stack");

} // namespace dota
