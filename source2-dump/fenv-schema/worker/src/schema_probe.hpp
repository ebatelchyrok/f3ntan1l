/**
 * fenv-schema worker — P0 live schema probe (docs/dota_internals/README.md §0)
 *
 * Single rule: `P` is the address of the slot holding the class-name pointer,
 * `B = P - 8` is the only base to read. Pre-registration `qword[B] == 0`
 * (canonical) and `qword[B+8] == name`. The current layout is read from `B`:
 *
 *   size +0x20, fieldCount +0x24, align +0x28, baseCount +0x29,
 *   pFields +0x30, pBaseClasses +0x38, pTypeScope +0x50, flags +0x60
 *
 * Every read goes through the SEH guards in `seh_memory.hpp`, so a stale or
 * drifted record produces `false` + a reason instead of faulting the game
 * process. There are no fallback values: on any unreadable byte, failed bound,
 * or failed identity check the record is skipped and the caller counts the
 * skip (`ProbeStats::skipped`). Offsets live in `schema_abi.hpp`; nothing here
 * is baked into `sdk/include` and there is no per-module layout.
 *
 * Deliberately NOT judged (unverified value semantics, no reader pins a legal
 * range in schemasystem.dll): the `align` byte value and the `flags` bits.
 * Both bytes must still be SEH-readable, otherwise the record is drift.
 */
#pragma once
#ifndef FENV_WORKER_SCHEMA_PROBE_HPP
#define FENV_WORKER_SCHEMA_PROBE_HPP

#include <cstdint>
#include <string>

namespace fenv::worker::schema_probe {

// `P` holds the class-name pointer; the record base is 8 bytes below it.
// Returns 0 when `p` cannot be a name slot (underflows the P-8 subtraction).
inline std::uintptr_t ClassBaseFromNameSlot(std::uintptr_t p) {
  return p >= 8 ? p - 8 : 0;
}

// Bounds applied to engine-supplied scalars before iterating. The verified
// field types are narrower (uint16 field count, uint8 base count); these caps
// only reject values that cannot be a real registration. They mirror the
// walker's enumeration caps so the probe and the walker fail closed together.
inline constexpr std::int32_t kMaxProbeClassSize = 16 << 20; // 16 MiB
inline constexpr std::int32_t kMaxProbeFieldCount = 4096;
inline constexpr std::int32_t kMaxProbeBaseCount = 32;

struct ProbeResult {
  std::uintptr_t base = 0;      // B
  std::string name;             // qword[B+8] target (copied under SEH)
  std::int32_t size = 0;        // +0x20
  std::int32_t field_count = 0; // +0x24 (widened u16)
  std::int32_t base_count = 0;  // +0x29 (widened u8)
  std::uintptr_t fields = 0;    // +0x30
  std::uintptr_t bases = 0;     // +0x38
  std::uintptr_t scope = 0;     // +0x50
  std::uint32_t flags = 0;      // +0x60
  // True when qword[B] == 0: a pre-registration record. Scope may be 0 then
  // (it is resolved at registration); post-registration scope must be valid.
  bool pre_registration = false;
};

struct ProbeStats {
  int probed = 0;
  int accepted = 0;
  int skipped = 0;
};

// Probes one class record at base `B`. Returns true and fills `out` only when
// every byte in the §0 slice reads cleanly and the identity checks hold:
// qword[B+8] is a valid class name, pre-reg canonical is 0, post-reg
// canonical is self or a duplicate whose name matches. Otherwise returns
// false, leaves `out` default-constructed (no fallback values), and sets
// `reason` to a static string naming the failing check.
bool ProbeClassRecord(std::uintptr_t b, ProbeResult &out, const char *&reason);

// Same probe starting from the name slot `P` (`B = P - 8`). Fails when `p < 8`.
bool ProbeClassFromNameSlot(std::uintptr_t p, ProbeResult &out,
                            const char *&reason);

} // namespace fenv::worker::schema_probe

#endif // FENV_WORKER_SCHEMA_PROBE_HPP
