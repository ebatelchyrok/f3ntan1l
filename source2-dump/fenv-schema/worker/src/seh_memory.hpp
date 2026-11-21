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

bool ReadPtr(std::uintptr_t address, std::uintptr_t &out);
bool ReadI8(std::uintptr_t address, std::int8_t &out);
bool ReadI16(std::uintptr_t address, std::int16_t &out);
bool ReadI32(std::uintptr_t address, std::int32_t &out);
bool ReadU32(std::uintptr_t address, std::uint32_t &out);
bool ReadI64(std::uintptr_t address, std::int64_t &out);
bool ReadBytes(std::uintptr_t address, void *out, std::size_t length);

// Validates that `address` points at a non-empty printable-ASCII C string of at
// most 127 characters and returns the engine-owned pointer in `out`. The
// pointer is only valid while the engine object stays alive; callers copy the
// characters immediately.
bool ReadString(std::uintptr_t address, const char *&out);

// Copy of `ReadString` that materialises into a buffer. Returns false when the
// string is invalid or does not fit.
bool ReadStringCopy(std::uintptr_t address, char *buffer, std::size_t capacity);

} // namespace fenv::worker

#endif // FENV_WORKER_SEH_MEMORY_HPP
