/**
 * fenv-schema worker — embedded `FileDescriptorProto` capture
 *
 * The engine links its protobuf descriptors into the image as raw serialized
 * `FileDescriptorProto` messages, 8-byte aligned and zero padded. That is the
 * only authoritative source for wire message ids and field numbers: the
 * generated C++ ships no wire types (`docs/ida_contracts/domain_logic.md`,
 * CG-4), so a decoder built from anything else would be guessing.
 *
 * Discovery is name-driven and every candidate is validated by parsing it:
 *
 *   1. find `0x0A <len> "<name>.proto"` (FileDescriptorProto field 1) inside
 *      the loaded image;
 *   2. parse forward with a strict descriptor-schema parser — every tag must be
 *      a known `FileDescriptorProto` field with a legal wire type, every string
 *      must be printable ASCII, and nested message/enum/service names must be
 *      well formed;
 *   3. stop only at a zero byte followed by at least 4 zero bytes that realign
 *      the descriptor to 8 bytes, and require the name to end in `.proto` plus
 *      at least one message/enum/service.
 *
 * A candidate that fails any step is counted and dropped; nothing is
 * reconstructed or patched up. Blobs are capped in size so a malformed length
 * cannot allocate unbounded memory.
 */
#pragma once
#ifndef FENV_WORKER_WIRE_CAPTURE_HPP
#define FENV_WORKER_WIRE_CAPTURE_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "fenv/ir.hpp"
#include "module_list.hpp"

namespace fenv::worker {

// Bounds: a descriptor larger than this is not a descriptor table entry.
inline constexpr std::size_t kMaxWireBlobBytes = 1u << 20;  // 1 MiB
inline constexpr std::size_t kMaxWireTotalBytes = 8u << 20; // 8 MiB
inline constexpr int kMaxWireBlobsPerModule = 96;
inline constexpr std::size_t kMaxWireNameLength = 200;

// Random access over a mapped module with a bounded window, so a descriptor
// parse never allocates the whole image and every read stays SEH-guarded.
class ModuleReader {
public:
  ModuleReader(std::uintptr_t base, std::size_t size);

  std::size_t size() const { return size_; }
  bool Byte(std::size_t offset, std::uint8_t &out);
  bool Bytes(std::size_t offset, void *out, std::size_t length);

private:
  bool Fill(std::size_t offset);
  bool InWindow(std::size_t offset, std::size_t length) const {
    return window_valid_ && offset >= window_offset_ &&
           offset + length <= window_offset_ + window_length_;
  }

  std::uintptr_t base_ = 0;
  std::size_t size_ = 0;
  std::vector<std::uint8_t> window_;
  std::size_t window_offset_ = 0;
  std::size_t window_length_ = 0;
  bool window_valid_ = false;
};

struct WireDescriptor {
  std::string name;
  std::string package;
  std::string syntax;
  std::uint32_t messages = 0;
  std::uint32_t enums = 0;
  std::uint32_t services = 0;
  std::uint32_t dependencies = 0;
};

// Parses one `FileDescriptorProto` starting at `start`. Returns false for any
// malformed candidate; `out_end` receives the first byte after the message
// (the start of the zero padding) on success.
bool ParseFileDescriptorProto(ModuleReader &reader, std::size_t start,
                              WireDescriptor &out, std::size_t &out_end);

struct WireCaptureStats {
  int modules_scanned = 0;
  int candidates = 0; // name-shaped candidates seen
  int rejected = 0;   // candidates that failed strict validation
  int duplicates = 0; // identical (name, digest) blobs inside one module
  int oversized = 0;  // blob or budget over the caps
  int unreadable = 0; // guarded reads that faulted during capture
  int blobs = 0;
  std::size_t bytes = 0;
};

// Captures every descriptor in `module` into `out` (appended).
void CaptureWireDescriptors(const LoadedModule &module,
                            std::vector<fenv::WireBlobIR> &out,
                            WireCaptureStats &stats);

// Convenience over the whole module list: skips system images and images too
// small to hold a descriptor table.
void CaptureWireDescriptors(const std::vector<LoadedModule> &modules,
                            std::vector<fenv::WireBlobIR> &out,
                            WireCaptureStats &stats);

} // namespace fenv::worker

#endif // FENV_WORKER_WIRE_CAPTURE_HPP
