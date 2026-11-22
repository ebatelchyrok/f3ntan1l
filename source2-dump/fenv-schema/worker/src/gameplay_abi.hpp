/**
 * fenv-schema worker — gameplay observation ABI (read-only)
 *
 * Every constant here is a *layout* fact taken from a committed contract, not
 * an address. Addresses are resolved at runtime by signature scans
 * (`probe_patterns.hpp` + `pattern_scan.hpp`); nothing in this header is a
 * hardcoded RVA, and no value here is used before its anchor resolved.
 *
 * Provenance (docs/ida_contracts/gameplay_core_full.md and nav_map_full.md):
 *
 *   order queue      §1.3 `sub_181C191E0` maintains the queue at
 *                    `a1+2464` (count) / `a1+2472` (entries, stride 64 B).
 *                    Observed in this build as `dec dword [r14+0x9A0]`,
 *                    `lea rcx,[r14+0x9A0]` (append takes &count),
 *                    `shl rbx,6` + `add rbx,[r14+0x9A8]` (entry addressing).
 *                    The three `OrderQueue*` signatures pin all three numbers.
 *
 *   entity walk      §9.2: chunk table = `*(GES+0x10)`; 64 chunks of 512
 *                    identities; identity stride 0x70; the full `CHandle`
 *                    lives at identity+0x10 and encodes its own position
 *                    (`index & 0x7FFF`, chunk = index >> 9, slot = index &
 * 0x1FF); `CEntityInstance*` at identity+0x00; `CEntityClass` name pointer at
 * class+0x08 (returned by instance vtable[0]). The handle self-check is what
 * makes the walk fail closed: an identity whose handle does not encode its own
 *                    (chunk, slot) is not read.
 *
 * `+0x9A0` count, `+0x9A8` entries and the 0x40 stride are the only numbers
 * this build's code was observed to use; the reader never interprets an entry
 * beyond counting it (the 64-byte entry layout is UNVERIFIED).
 */
#pragma once
#ifndef FENV_WORKER_GAMEPLAY_ABI_HPP
#define FENV_WORKER_GAMEPLAY_ABI_HPP

#include <cstddef>
#include <cstdint>

namespace fenv::worker::gameplay_abi {

// --- order queue (client) --------------------------------------------------
// `a1` (the order-manager context) identity is still UNVERIFIED: the contract
// records the queue layout but not a singleton accessor for the owner. The
// reader below therefore takes an already-resolved root and never guesses one.
inline constexpr std::uintptr_t kOrderQueueCountOffset = 2464;   // +0x9A0
inline constexpr std::uintptr_t kOrderQueueEntriesOffset = 2472; // +0x9A8
inline constexpr std::uint32_t kOrderQueueEntryStride = 64;      // shl 6
// A client order queue is drained every frame; anything larger than this is
// not a queue and is treated as layout drift instead of being walked.
inline constexpr std::int32_t kMaxOrderQueueEntries = 64;

// --- entity system (client + server) ---------------------------------------
inline constexpr std::uintptr_t kEntityChunkTableOffset = 0x10; // GES+0x10
inline constexpr std::uint32_t kEntityChunkCount = 64;          // 1 << 6
inline constexpr std::uint32_t kEntityChunkSlots = 512;         // 1 << 9
inline constexpr std::uint32_t kEntityIdentityStride = 0x70;
inline constexpr std::uintptr_t kIdentityInstanceOffset = 0x00;
inline constexpr std::uintptr_t kIdentityHandleOffset = 0x10;
inline constexpr std::uint32_t kEntityIndexMask = 0x7FFF;
inline constexpr std::uint32_t kEntitySlotMask = 0x1FF;
inline constexpr std::uint32_t kEntityChunkShift = 9;
inline constexpr std::uint32_t kInvalidHandle = 0xFFFFFFFFu;
inline constexpr std::uint32_t kPendingHandle = 0xFFFFFFFEu;
// `CEntityClass`: hash at +0x00, name pointer at +0x08.
inline constexpr std::uintptr_t kEntityClassHashOffset = 0x00;
inline constexpr std::uintptr_t kEntityClassNameOffset = 0x08;
// Instance vtable slot returning `CEntityClass*` (contract §1, "vt[0]").
inline constexpr std::size_t kEntityClassVtableSlot = 0;

static_assert(kOrderQueueCountOffset == 0x9A0);
static_assert(kOrderQueueEntriesOffset == 0x9A8);
static_assert(kOrderQueueEntriesOffset == kOrderQueueCountOffset + 8);
static_assert(kOrderQueueEntryStride == 0x40);
static_assert(kEntityChunkCount * kEntityChunkSlots == 32768);
static_assert((1u << kEntityChunkShift) == kEntityChunkSlots);
static_assert(kEntitySlotMask == kEntityChunkSlots - 1);

} // namespace fenv::worker::gameplay_abi

#endif // FENV_WORKER_GAMEPLAY_ABI_HPP
