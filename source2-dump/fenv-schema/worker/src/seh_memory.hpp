/**
 * fenv-schema worker — SEH-protected memory reads
 *
 * The worker dereferences pointers owned by the game process. Every read goes
 * through a `__try/__except` guard so a stale pointer, a reallocated type scope
 * or a partially unmapped page produces `false` instead of taking the game
 * down. This is the same discipline the proven dezlock-dump walker uses.
 *
 * Rules for this header and its implementation:
 *   - no C++ objects with destructors inside the guarded region (MSVC C2712);
 *   - callers never dereference engine pointers directly.
 */
#pragma once
#ifndef FENV_WORKER_SEH_MEMORY_HPP
#define FENV_WORKER_SEH_MEMORY_HPP

#if !defined(_MSC_VER)
#error                                                                         \
    "fenv-schema worker uses MSVC structured exception handling (__try/__except)"
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include <cstddef>
#include <cstdint>

namespace fenv::worker {

// User-mode addresses below this value are never valid engine pointers. The
// reference walker uses the same floor to reject null-ish garbage early.
inline constexpr std::uintptr_t kMinValidAddress = 0x10000;

// Longest engine string the readers accept, excluding the terminator. A run of
// kMaxStringLength + 1 printable bytes without a NUL is rejected: engine names
// are far shorter, and a missing terminator is exactly the case where copying
// through `const char *` outside the guard would over-read.
inline constexpr std::size_t kMaxStringLength = 127;

bool ReadPtr(std::uintptr_t address, std::uintptr_t &out);
bool ReadI8(std::uintptr_t address, std::int8_t &out);
bool ReadI16(std::uintptr_t address, std::int16_t &out);
bool ReadI32(std::uintptr_t address, std::int32_t &out);
bool ReadU32(std::uintptr_t address, std::uint32_t &out);
bool ReadI64(std::uintptr_t address, std::int64_t &out);
bool ReadBytes(std::uintptr_t address, void *out, std::size_t length);

// Validates that `address` points at a non-empty printable-ASCII C string of at
// most 127 characters and returns the engine-owned pointer in `out`. The string
// must be NUL-terminated within the first 128 bytes; anything else is rejected
// so a caller can never run off the end of an unterminated engine buffer. The
// pointer is only valid while the engine object stays alive; callers copy the
// characters immediately and preferably use `ReadStringCopy` instead.
bool ReadString(std::uintptr_t address, const char *&out);

// Copy of `ReadString` that materialises into a buffer. Requires a NUL within
// 127 characters and a capacity of at least length + 1; returns false (and an
// empty buffer) when the string is invalid, unterminated or does not fit. All
// character reads happen inside the SEH guard, so the copy is safe even if the
// engine string straddles an unmapped page.
bool ReadStringCopy(std::uintptr_t address, char *buffer, std::size_t capacity);

} // namespace fenv::worker

#endif // FENV_WORKER_SEH_MEMORY_HPP
