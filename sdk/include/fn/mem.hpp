#pragma once

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

#include "fn/crt.hpp"

namespace fn {

// ==================== 2. CONTROLLED MEMORY POLICIES ====================
struct QuotaPolicy {
    static void* Alloc(size_t bytes, size_t align) {
        const CrtApi* crt = detail::LoadCrt();
        FN_ASSERT(crt && crt->QuotaAlloc, "fn::CrtApi::QuotaAlloc not initialized");
        void* p = crt->QuotaAlloc(bytes, align);
        FN_ASSERT(p != nullptr, "Plugin heap quota exceeded");
        return p;
    }
    static void Free(void* p, size_t bytes, size_t align) noexcept {
        const CrtApi* crt = detail::LoadCrt();
        if (p && crt && crt->QuotaFree) {
            crt->QuotaFree(p, bytes, align);
        }
    }
};

struct ScratchPolicy {
    static void* Alloc(size_t bytes, size_t align) {
        const CrtApi* crt = detail::LoadCrt();
        FN_ASSERT(crt && crt->ScratchAlloc, "fn::CrtApi::ScratchAlloc not initialized");
        void* p = crt->ScratchAlloc(bytes, align);
        FN_ASSERT(p != nullptr, "Per-tick scratch arena exhausted");
        return p;
    }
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
        if (crt && crt->ScratchAlloc) {
            if (void* raw = crt->ScratchAlloc(total, al)) {
                return finalize(raw, CoroAllocKind::Scratch, 0);
            }
        }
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

} // namespace fn
