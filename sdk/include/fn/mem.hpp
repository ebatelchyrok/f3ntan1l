#pragma once

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

#include "fn/crt.hpp"
#include "fn/mem_class_id.hpp"

namespace fn {

// ==================== 2. CONTROLLED MEMORY POLICIES ====================
struct QuotaPolicy {
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void* Alloc(size_t bytes, size_t align) {
        const CrtApi* crt = detail::LoadCrt();
        FN_ASSERT(crt && crt->QuotaAlloc, "fn::CrtApi::QuotaAlloc not initialized");
        void* p = crt->QuotaAlloc(bytes, align);
        FN_ASSERT(p != nullptr, "Plugin heap quota exceeded");
        return p;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void Free(void* p, size_t bytes, size_t align) noexcept {
        const CrtApi* crt = detail::LoadCrt();
        if (p && crt && crt->QuotaFree) {
            crt->QuotaFree(p, bytes, align);
        }
    }
};

struct ScratchPolicy {
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void* Alloc(size_t bytes, size_t align) {
        const CrtApi* crt = detail::LoadCrt();
        FN_ASSERT(crt && crt->ScratchAlloc, "fn::CrtApi::ScratchAlloc not initialized");
        void* p = crt->ScratchAlloc(bytes, align);
        FN_ASSERT(p != nullptr, "Per-tick scratch arena exhausted");
        return p;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void Free(void*, size_t, size_t) noexcept {}
};

namespace detail {
    inline void* QuotaAllocThunk(void*, size_t sz, size_t al) noexcept {
        const CrtApi* crt = LoadCrt();
        return (crt && crt->QuotaAlloc) ? crt->QuotaAlloc(sz, al) : nullptr;
    }
    inline void QuotaFreeThunk(void*, void* p, size_t sz, size_t al) noexcept {
        const CrtApi* crt = LoadCrt();
        if (p && crt && crt->QuotaFree) {
            crt->QuotaFree(p, sz, al);
        }
    }
    inline void* ScratchAllocThunk(void*, size_t sz, size_t al) noexcept {
        const CrtApi* crt = LoadCrt();
        return (crt && crt->ScratchAlloc) ? crt->ScratchAlloc(sz, al) : nullptr;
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

        const CrtApi* crt = LoadCrt();
        // Frames need whole-coroutine lifetime (a suspended coroutine outlives
        // the tick whose scratch half would be recycled under it), so the
        // tagged heap is home: MemClass::Coroutine travels to the host ledger
        // and dies on unload when leaked. The free path below is unchanged —
        // the ledger re-reads the size, so kind stays Quota.
        if (crt && crt->QuotaAllocTagged) {
            if (void* raw = crt->QuotaAllocTagged(
                    total, al,
                    static_cast<uint8_t>(mem::MemClass::Coroutine), 0, 0)) {
                return finalize(raw, CoroAllocKind::Quota, 0);
            }
            // Tagged heap refused (quota/OOM): a coroutine frame outlives the
            // tick, so it must never spill into tick-scoped scratch below.
        } else if (crt && crt->ScratchAlloc) {
            if (void* raw = crt->ScratchAlloc(total, al)) {
                return finalize(raw, CoroAllocKind::Scratch, 0);
            }
        }
        // Untagged QuotaAlloc is the fallback for old hosts without the slot.
        if (crt && crt->QuotaAlloc) {
            if (void* raw = crt->QuotaAlloc(total, al)) {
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
            const CrtApi* crt = LoadCrt();
            if (crt && crt->QuotaFree) {
                void* raw = static_cast<uint8_t*>(user_ptr) - hdr->hdr_offset;
                crt->QuotaFree(raw, hdr->total_bytes, hdr->hdr_offset);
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr Allocator Quota() noexcept { return Allocator{nullptr, &kQuotaVTable}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr Allocator Scratch() noexcept { return Allocator{nullptr, &kScratchVTable}; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsValid() const noexcept { return vt != nullptr && vt->alloc != nullptr; }
    constexpr explicit operator bool() const noexcept { return IsValid(); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void* Alloc(size_t sz, size_t al = alignof(std::max_align_t)) const noexcept {
        if (!vt || !vt->alloc) return nullptr;
        return vt->alloc(ctx, sz, al);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Free(void* p, size_t sz, size_t al = alignof(std::max_align_t)) const noexcept {
        if (p && vt && vt->free) {
            vt->free(ctx, p, sz, al);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename T, typename... Args>
    T* Create(Args&&... args) const noexcept {
        void* p = Alloc(sizeof(T), alignof(T));
        if (!p) return nullptr;
        return ::new (p) T(std::forward<Args>(args)...);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename T>
    void Destroy(T* p) const noexcept {
        if (!p) return;
        p->~T();
        Free(p, sizeof(T), alignof(T));
    }
};
static_assert(sizeof(Allocator) == 2 * sizeof(void*), "fn::Allocator must be a 16-byte POD on x64");
static_assert(std::is_trivially_copyable_v<Allocator>, "fn::Allocator must be trivially copyable POD");

// ---- fixed-capacity object pool (Slab): inline storage, intrusive free-list,
// no heap, no exceptions. Slot reuse is O(1). The pool never moves live
// objects, so pointers stay valid until Free/Clear. constexpr-constructible,
// so a function-local static Slab needs no dynamic initializer (COFF-safe).
template <typename T, size_t N> class Slab {
  static_assert(N > 0, "fn::Slab capacity must be > 0");

  union Slot {
    constexpr Slot() noexcept {}
    ~Slot() noexcept {}
    alignas(T) unsigned char mem[sizeof(T)]{};
  };

  Slot slots_[N]{};
  size_t next_[N]{};
  size_t free_head_ = 0;
  size_t live_ = 0;
  bool used_[N]{};

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *At(size_t i) noexcept {
    return reinterpret_cast<T *>(slots_[i].mem);
  }

public:
  constexpr Slab() noexcept {
    for (size_t i = 0; i < N; ++i)
      next_[i] = i + 1;
    free_head_ = 0;
  }

  ~Slab() noexcept { Clear(); }

  Slab(const Slab &) = delete;
  Slab &operator=(const Slab &) = delete;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Clear() noexcept {
    for (size_t i = 0; i < N; ++i) {
      if (used_[i]) {
        At(i)->~T();
        used_[i] = false;
      }
      next_[i] = i + 1;
    }
    free_head_ = 0;
    live_ = 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename... Args>
  T *Emplace(Args &&...args) noexcept(
      std::is_nothrow_constructible_v<T, Args &&...>) {
    if (free_head_ >= N)
      return nullptr;
    const size_t i = free_head_;
    free_head_ = next_[i];
    T *p = ::new (static_cast<void *>(slots_[i].mem))
        T(std::forward<Args>(args)...);
    used_[i] = true;
    ++live_;
    return p;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Free(T *p) noexcept {
    FN_ASSERT(p != nullptr, "fn::Slab::Free on null");
    const uintptr_t base = reinterpret_cast<uintptr_t>(slots_);
    const uintptr_t addr = reinterpret_cast<uintptr_t>(p);
    FN_ASSERT(addr >= base && addr < base + N * sizeof(Slot),
              "fn::Slab::Free foreign pointer");
    FN_ASSERT((addr - base) % sizeof(Slot) == 0,
              "fn::Slab::Free misaligned pointer");
    const size_t i = (addr - base) / sizeof(Slot);
    FN_ASSERT(used_[i], "fn::Slab::Free of a free slot (double free)");
    p->~T();
    used_[i] = false;
    next_[i] = free_head_;
    free_head_ = i;
    --live_;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Size() const noexcept { return live_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr size_t Capacity() noexcept { return N; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Empty() const noexcept { return live_ == 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Full() const noexcept { return live_ >= N; }
};

} // namespace fn
