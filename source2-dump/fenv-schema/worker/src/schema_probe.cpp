/**
 * fenv-schema worker — P0 live schema probe (implementation)
 *
 * Every engine byte is read through the SEH primitives in `seh_memory.hpp`.
 * This TU keeps no C++ objects with destructors inside a guarded region (the
 * primitives already isolate `__try`; see seh_memory.cpp), so MSVC C2712
 * cannot fire here.
 */
#include "schema_probe.hpp"

#include <cstring>

#include "schema_abi.hpp"
#include "seh_memory.hpp"

namespace fenv::worker::schema_probe {
namespace {

namespace abi = schema_abi;

bool ReadU8(std::uintptr_t address, std::uint8_t &out) {
  out = 0;
  return ReadBytes(address, &out, sizeof(out));
}

bool ReadU16(std::uintptr_t address, std::uint16_t &out) {
  out = 0;
  return ReadBytes(address, &out, sizeof(out));
}

// Copies the class-name string behind `name_ptr` into `out`. Rejects anything
// `ReadStringCopy` rejects (null, non-printable, unterminated, over-long), so
// `qword[B+8] == name` is established on engine bytes, never on trust.
bool ReadClassName(std::uintptr_t name_ptr, std::string &out) {
  char buffer[kMaxStringLength + 1] = {};
  if (!ReadStringCopy(name_ptr, buffer, sizeof(buffer)))
    return false;
  out.assign(buffer);
  return true;
}

} // namespace

bool ProbeClassRecord(std::uintptr_t b, ProbeResult &out, const char *&reason) {
  out = ProbeResult{};
  reason = "unreachable";

  if (b < kMinValidAddress) {
    reason = "base-below-valid-floor";
    return false;
  }

  // Identity: canonical at +0x00, name pointer at +0x08 (P = B + 8).
  std::uintptr_t canonical = 0;
  if (!ReadPtr(b + abi::kClassInfoCanonicalOffset, canonical)) {
    reason = "canonical-unreadable";
    return false;
  }
  std::uintptr_t name_ptr = 0;
  if (!ReadPtr(b + abi::kClassInfoNameOffset, name_ptr) ||
      name_ptr < kMinValidAddress) {
    reason = "name-pointer-invalid";
    return false;
  }
  std::string name;
  if (!ReadClassName(name_ptr, name)) {
    reason = "name-unreadable";
    return false;
  }

  const bool pre_registration = (canonical == 0);
  if (!pre_registration) {
    if (canonical == b) {
      // Self-registered: the canonical live shape.
    } else if (canonical >= kMinValidAddress) {
      // Duplicate registration: canonical is the first-registered record and
      // must carry the same class name (contract §4, m_pCanonical).
      std::uintptr_t dup_name_ptr = 0;
      std::string dup_name;
      if (!ReadPtr(canonical + abi::kClassInfoNameOffset, dup_name_ptr) ||
          !ReadClassName(dup_name_ptr, dup_name) || dup_name != name) {
        reason = "canonical-name-mismatch";
        return false;
      }
    } else {
      reason = "canonical-invalid";
      return false;
    }
  }

  // Shape: size / counts / align / pointers / scope / flags.
  std::int32_t size = 0;
  if (!ReadI32(b + abi::kClassInfoSizeOffset, size) || size <= 0 ||
      size > kMaxProbeClassSize) {
    reason = "size-out-of-range";
    return false;
  }
  std::uint16_t field_count = 0;
  if (!ReadU16(b + abi::kClassInfoFieldCountOffset, field_count) ||
      field_count > static_cast<std::uint16_t>(kMaxProbeFieldCount)) {
    reason = "field-count-out-of-range";
    return false;
  }
  std::uint8_t align = 0;
  if (!ReadU8(b + abi::kClassInfoAlignOffset, align)) {
    reason = "align-unreadable";
    return false;
  }
  // The align value itself is not range-checked: no consumer in
  // schemasystem.dll pins a legal set, so any judgment would be unverified.
  (void)align;
  std::uint8_t base_count = 0;
  if (!ReadU8(b + abi::kClassInfoBaseClassCountOffset, base_count) ||
      base_count > static_cast<std::uint8_t>(kMaxProbeBaseCount)) {
    reason = "base-count-out-of-range";
    return false;
  }
  std::uintptr_t fields = 0;
  if (!ReadPtr(b + abi::kClassInfoFieldsOffset, fields)) {
    reason = "fields-unreadable";
    return false;
  }
  if (field_count > 0 && fields < kMinValidAddress) {
    reason = "fields-null-with-count";
    return false;
  }
  std::uintptr_t bases = 0;
  if (!ReadPtr(b + abi::kClassInfoBaseClassesOffset, bases)) {
    reason = "bases-unreadable";
    return false;
  }
  if (base_count > 0 && bases < kMinValidAddress) {
    reason = "bases-null-with-count";
    return false;
  }
  std::uintptr_t scope = 0;
  if (!ReadPtr(b + abi::kClassInfoTypeScopeOffset, scope)) {
    reason = "scope-unreadable";
    return false;
  }
  // The type scope is resolved at registration: a pre-registration record may
  // legitimately hold 0 here, a registered one must not.
  if (!pre_registration && scope < kMinValidAddress) {
    reason = "scope-null-post-registration";
    return false;
  }
  std::uint32_t flags = 0;
  if (!ReadU32(b + abi::kClassInfoFlagsOffset, flags)) {
    reason = "flags-unreadable";
    return false;
  }

  out.base = b;
  out.name = name;
  out.size = size;
  out.field_count = static_cast<std::int32_t>(field_count);
  out.base_count = static_cast<std::int32_t>(base_count);
  out.fields = fields;
  out.bases = bases;
  out.scope = scope;
  out.flags = flags;
  out.pre_registration = pre_registration;
  reason = "ok";
  return true;
}

bool ProbeClassFromNameSlot(std::uintptr_t p, ProbeResult &out,
                            const char *&reason) {
  out = ProbeResult{};
  if (p < 8) {
    reason = "name-slot-underflow";
    return false;
  }
  return ProbeClassRecord(p - 8, out, reason);
}

} // namespace fenv::worker::schema_probe
