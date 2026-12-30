/**
 * fenv-schema worker — probe signature table
 *
 * This is the worker-side copy of the `probe_entries` array in
 * `source2-dump/patterns.json`. The worker is a DLL inside the game process,
 * so it cannot read JSON at runtime; the signatures are embedded here and
 * `worker/tools/check_probe_patterns.py` proves — against the installed
 * client.dll/server.dll — that
 *
 *   1. every entry here matches the JSON entry byte for byte,
 *   2. each signature matches exactly once in the image,
 *   3. that match sits at the anchor documented in `docs/ida_contracts/*`, and
 *   4. a `disp` entry extracts the documented displacement (`expect`).
 *
 * No RVA is baked here: a probe only learns its anchor from a successful scan,
 * and a scan that is not unique or whose displacement differs disables the
 * probe instead of using a stale value.
 *
 * Anchors (for review only, never compiled in - the check script asserts them).
 * 6996 (SR 11274611) unique pattern matches; signatures unchanged:
 *   OrderQueueCount            client +0x1C1A0C1  `mov edi,[r14+0x9A0]`
 *   OrderQueueEntries          client +0x1C1A15C  `shl rbx,6` / `add
 * rbx,[r14+0x9A8]` OrderQueueAppend           client +0x1C1A1FA  `dec
 * [r14+0x9A0]` / `lea rcx,[r14+0x9A0]` ProjectileSpawnCore        client
 * +0x1BED2B0  prologue at the new anchor (was sub_181BECDC0 in 6993)
 * NavMeshGetGroundHeight     server +0x2C957C0  `CNavMesh::GetGroundHeight`
 * NavMeshGetNearestNav       server +0x2C96F10  `CNavMesh::GetNearestNav`
 * GameEntitySystem           client +0x187741B  mirror of `dwGameEntitySystem`
 */
#pragma once
#ifndef FENV_WORKER_PROBE_PATTERNS_HPP
#define FENV_WORKER_PROBE_PATTERNS_HPP

#include <cstddef>
#include <cstdint>

namespace fenv::worker {

struct ProbePattern {
  const char *name;      // stable id, identical to the patterns.json entry
  const char *module;    // image the signature is scanned in
  const char *signature; // IDA-style byte pattern, `??` wildcards
  int disp_offset;       // -1: no displacement is checked
  int disp_width;        // 1 or 4 bytes, 0 when disp_offset < 0
  std::uint32_t expect;  // required displacement, 0 when none is checked
};

enum class ProbePatternId : std::size_t {
  OrderQueueCount = 0,
  OrderQueueEntries,
  OrderQueueAppend,
  ProjectileSpawnCore,
  NavMeshGetGroundHeight,
  NavMeshGetNearestNav,
  GameEntitySystem,
  Count
};

inline constexpr std::size_t kProbePatternCount =
    static_cast<std::size_t>(ProbePatternId::Count);

// Order in this table must match ProbePatternId; the scan API takes the id.
inline constexpr ProbePattern kProbePatterns[kProbePatternCount] = {
    // count at +0x9A0: `mov edi,[r14+0x9A0]; sub edi,1; js ...`
    {"OrderQueueCount", "client.dll",
     "41 8B BE ?? ?? ?? ?? 83 EF 01 0F 88 30 01 00 00", 3, 4, 0x9A0},
    // entry addressing at +0x9A8 with `shl rbx,6` (stride 64):
    // `movsxd rbx,edi; shl rbx,6; add rbx,[r14+0x9A8]`
    {"OrderQueueEntries", "client.dll",
     "48 63 DF 48 C1 E3 ?? 49 03 9E A8 09 00 00", 6, 1, 6},
    // append path: `dec dword [r14+0x9A0]; lea rcx,[r14+0x9A0]; lea
    // rdx,[rsp+70]`
    {"OrderQueueAppend", "client.dll",
     "41 FF 8E ?? ?? ?? ?? 49 8D 8E A0 09 00 00 48 8D 54 24 70 E8", 3, 4,
     0x9A0},
    // projectile spawn core prologue (`sub_181BED250`)
    {"ProjectileSpawnCore", "client.dll",
     "40 55 56 57 41 55 41 56 48 8D AC 24 00 FE FF FF 48 81 EC 00 03 00 00 "
     "45 33 ED 48 8D 81 38 20 00",
     -1, 0, 0},
    // CNavMesh::GetGroundHeight prologue (server-side navlib copy)
    {"NavMeshGetGroundHeight", "server.dll",
     "48 8B C4 48 89 58 08 48 89 70 10 48 89 78 18 55 41 54 41 55 41 56 41 "
     "57 48 8D A8 18 FF FF FF 48 81 EC C0 01 00 00 0F 29",
     -1, 0, 0},
    // CNavMesh::GetNearestNav prologue
    {"NavMeshGetNearestNav", "server.dll",
     "44 89 4C 24 20 48 89 54 24 10 48 89 4C 24 08 55 56 57 41 54 41 55 41 "
     "56 41 57 48 8D AC 24 30 E8",
     -1, 0, 0},
    // mirror of patterns.json `dwGameEntitySystem`; the displacement is not
    // pinned because it is a build-relative distance to the global.
    {"GameEntitySystem", "client.dll",
     "48 8B 1D ?? ?? ?? ?? 48 89 1D ?? ?? ?? ?? 4C 63 B3", -1, 0, 0},
};

inline const ProbePattern &PatternFor(ProbePatternId id) {
  return kProbePatterns[static_cast<std::size_t>(id)];
}

// RIP-relative globals from `patterns.json` `entries`. The live probe only
// proves each signature matches exactly once; the RIP target is build-relative,
// so no displacement is pinned here.
enum class RipGlobalPatternId : std::size_t {
  dwEntityList = 0,
  dwViewRender,
  dwGameRules,
  Count
};

inline constexpr std::size_t kRipGlobalPatternCount =
    static_cast<std::size_t>(RipGlobalPatternId::Count);

inline constexpr ProbePattern kRipGlobalPatterns[kRipGlobalPatternCount] = {
    {"dwEntityList", "client.dll",
     "48 89 0D ?? ?? ?? ?? E9 ?? ?? ?? ?? CC", -1, 0, 0},
    {"dwViewRender", "client.dll",
     "48 89 05 ?? ?? ?? ?? 48 8B C8 48 85 C0", -1, 0, 0},
    {"dwGameRules", "client.dll",
     "48 89 1D ?? ?? ?? ?? FF 15 ?? ?? ?? ?? 84 C0", -1, 0, 0},
};

inline const ProbePattern &RipGlobalPatternFor(RipGlobalPatternId id) {
  return kRipGlobalPatterns[static_cast<std::size_t>(id)];
}

} // namespace fenv::worker

#endif // FENV_WORKER_PROBE_PATTERNS_HPP
