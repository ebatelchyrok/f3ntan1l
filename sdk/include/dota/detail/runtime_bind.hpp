#pragma once

#include "dota/detail/abi_autogen.hpp"
#include "sdk/foundation.hpp"
#include "fn/crt.hpp"
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dota::detail {

inline ::sdk::HostRuntimeTable g_BoundHostRt{};
inline ::fn::CrtApi            g_BoundFnCrt{};

inline double BoundNanoTime() noexcept {
    // Negative when the host clock is unavailable (mirrors
    // exec::detail::ExecNowSec): callers must not mistake "no clock" for the
    // epoch. Consumer audit (SAM-61, all direct NanoTime readers):
    // fn/time.hpp HasClock() probes `>= 0.0`, NowSeconds() FN_ASSERTs on a
    // negative reading (loud abort, never silent 0.0); fn/exec.hpp
    // ExecNowSec() is the only other reader and passes -1.0 through — every
    // one of its consumers holds it: SyncWaitTimeout/SyncWait,
    // JoinHandle::Join, Scope::JoinAll guard `t0 >= 0.0` (unbounded spin
    // without a clock); IsExpired maps now < 0 to "cannot know, never expire";
    // TickQuantum::OverBudget maps either stamp < 0 to false; with_deadline /
    // timeout seeds map now < 0 to deadline -1.0 (none). No other NanoTime
    // consumers exist. Out of this contract: dota/spaces.hpp Clocks::Real()
    // reads Clock_GetRealTime directly with its own 0.0f fallback and has no
    // in-tree callers, so the -1.0 switch does not reach it.
    return (g_Api && g_Api->Clock_GetRealTime) ? static_cast<double>(g_Api->Clock_GetRealTime()) : -1.0;
}

inline float BoundGameTime() noexcept {
    return (g_Api && g_Api->GameRules_GetGameTime) ? g_Api->GameRules_GetGameTime() : 0.0f;
}

inline void* BoundQuotaAlloc(size_t sz, size_t align) noexcept {
    if (!g_Api) return nullptr;
    if (g_Api->Crt_QuotaAlloc) return g_Api->Crt_QuotaAlloc(sz, align);
    return g_Api->Mem_Alloc ? g_Api->Mem_Alloc(sz, align) : nullptr;
}

inline void BoundQuotaFree(void* p, size_t sz, size_t align) noexcept {
    if (!g_Api || !p) return;
    if (g_Api->Crt_QuotaFree) {
        g_Api->Crt_QuotaFree(p, sz, align);
    } else if (g_Api->Mem_Free) {
        g_Api->Mem_Free(p);
    }
}

inline void* BoundScratchAlloc(size_t sz, size_t align) noexcept {
    if (!g_Api) return nullptr;
    return g_Api->Arena_Alloc ? g_Api->Arena_Alloc(sz, align) : BoundQuotaAlloc(sz, align);
}

// Tagged heap alloc for class-aware callers (coroutine frames). Site travels
// with the block into the host leak ledger; Mem_Free/Crt_QuotaFree drain it.
inline void* BoundQuotaAllocTagged(size_t sz, size_t align, uint8_t mem_class,
                                   uint32_t file_hash, uint32_t line) noexcept {
    if (!g_Api) return nullptr;
    if (g_Api->Mem_AllocTagged)
        return g_Api->Mem_AllocTagged(sz, align, mem_class, file_hash, line);
    return BoundQuotaAlloc(sz, align);
}

inline void BoundLogEmit(uint8_t level, const char* msg, size_t len) noexcept {
    if (!g_Api || !g_Api->Log_Write) return;
    g_Api->Log_Write(level, (msg && len > 0) ? std::string_view(msg, len) : std::string_view{});
}

// Noexcept adapter: CoreApiTable::Crt_Panic is not noexcept-typed, but the
// fn::CrtApi::Panic slot is (the crash path runs in noexcept context).
inline void BoundPanic(const char* msg, const char* file, int32_t line) noexcept {
    if (!g_Api || !g_Api->Crt_Panic) return;
    g_Api->Crt_Panic(msg, file, line);
}

inline void InitControlledRuntimes(const CoreApiTable* api) noexcept {
    if (!api) return;
    g_Api = api;

    g_BoundHostRt.HeapAlloc    = &BoundQuotaAlloc;
    g_BoundHostRt.HeapFree     = &BoundQuotaFree;
    g_BoundHostRt.ScratchAlloc = &BoundScratchAlloc;
    g_BoundHostRt.FormatStr    = api->Crt_FormatStr;
    g_BoundHostRt.SinF         = api->Crt_Sin;
    g_BoundHostRt.CosF         = api->Crt_Cos;
    g_BoundHostRt.SqrtF        = api->Crt_Sqrt;
    g_BoundHostRt.Atan2F       = api->Crt_Atan2;
    g_BoundHostRt.Panic        = api->Crt_Panic;
    ::sdk::InitFoundationRuntime(&g_BoundHostRt);

    g_BoundFnCrt.QuotaAlloc   = &BoundQuotaAlloc;
    g_BoundFnCrt.QuotaFree    = &BoundQuotaFree;
    g_BoundFnCrt.ScratchAlloc = &BoundScratchAlloc;
    g_BoundFnCrt.QuotaAllocTagged = &BoundQuotaAllocTagged;
    g_BoundFnCrt.NanoTime     = &BoundNanoTime;
    g_BoundFnCrt.GameTime     = &BoundGameTime;
    g_BoundFnCrt.FormatStr    = api->Crt_FormatStr;
    g_BoundFnCrt.VFormat      = api->Crt_VFormat;
    g_BoundFnCrt.Sin          = api->Crt_Sin;
    g_BoundFnCrt.Cos          = api->Crt_Cos;
    g_BoundFnCrt.Sqrt         = api->Crt_Sqrt;
    g_BoundFnCrt.Atan2        = api->Crt_Atan2;
    g_BoundFnCrt.Panic        = &BoundPanic;
    g_BoundFnCrt.Log          = &BoundLogEmit;
    ::fn::InitCrt(&g_BoundFnCrt);
}

} // namespace dota::detail
