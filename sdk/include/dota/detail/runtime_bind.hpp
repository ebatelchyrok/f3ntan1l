#pragma once

#include "dota/detail/abi_autogen.hpp"
#include "sdk/foundation.hpp"
#include "fn/crt.hpp"

namespace dota::detail {

inline ::sdk::HostRuntimeTable g_BoundHostRt{};
inline ::fn::CrtApi            g_BoundFnCrt{};

inline double BoundNanoTime() noexcept {
    // Negative when the host clock is unavailable (mirrors
    // exec::detail::ExecNowSec): callers must not mistake "no clock" for the
    // epoch. Consumer audit (SAM-61, all direct NanoTime readers):
    // fn/time.hpp NowSeconds() FN_ASSERTs on a negative reading (loud abort,
    // never silent 0.0); fn/exec.hpp ExecNowSec() is the only other reader
    // and its 3 spin sites (SyncWaitTimeout, JoinHandle::Join, Scope::JoinAll)
    // guard `t0 >= 0.0`, spinning unbounded without a clock. No other
    // NanoTime consumers exist.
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
    g_BoundFnCrt.NanoTime     = &BoundNanoTime;
    g_BoundFnCrt.GameTime     = &BoundGameTime;
    g_BoundFnCrt.FormatStr    = api->Crt_FormatStr;
    g_BoundFnCrt.VFormat      = api->Crt_VFormat;
    g_BoundFnCrt.Sin          = api->Crt_Sin;
    g_BoundFnCrt.Cos          = api->Crt_Cos;
    g_BoundFnCrt.Sqrt         = api->Crt_Sqrt;
    g_BoundFnCrt.Atan2        = api->Crt_Atan2;
    g_BoundFnCrt.Panic        = api->Crt_Panic;
    ::fn::InitCrt(&g_BoundFnCrt);
}

} // namespace dota::detail
