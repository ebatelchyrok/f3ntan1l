/**
 * fenv-schema worker — small deterministic encodings
 *
 * Both helpers are pure functions of their input bytes, so the wire-blob rows
 * they feed serialize identically on every run over the same build:
 *   - Base64 (RFC 4648, `=` padded) carries the raw descriptor;
 *   - SHA-256 (FIPS 180-4) gives an independent identity for the same blob.
 *
 * They are hand-written because the worker is a static-CRT DLL with no crypto
 * or encoding dependency, and both are covered by known-answer vectors in
 * `walker_self_test.cpp`.
 */
#pragma once
#ifndef FENV_WORKER_ENCODING_HPP
#define FENV_WORKER_ENCODING_HPP

#include <cstddef>
#include <cstdint>
#include <string>

namespace fenv::worker {

// Empty input returns an empty string; the caller only encodes non-empty blobs.
std::string Base64Encode(const std::uint8_t *data, std::size_t length);

// Lowercase 64-character hex digest. `data` may be null when length is 0.
std::string Sha256Hex(const std::uint8_t *data, std::size_t length);

} // namespace fenv::worker

#endif // FENV_WORKER_ENCODING_HPP
