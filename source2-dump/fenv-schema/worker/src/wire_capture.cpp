/**
 * fenv-schema worker — embedded descriptor capture (implementation)
 */
#include "wire_capture.hpp"

#include <cstring>
#include <set>
#include <utility>

#include "encoding.hpp"
#include "seh_memory.hpp"

namespace fenv::worker {
namespace {

// 2 MiB window: large enough that a descriptor parse touches one or two
// guarded copies, small enough to stay cheap next to the 117 MB client image.
constexpr std::size_t kReaderWindow = 2u << 20;
// Detection is a streaming pass; candidates never start more than a name away
// from the chunk, so an 8-byte overlap is enough.
constexpr std::size_t kDetectChunk = 1u << 20;
constexpr std::size_t kDetectOverlap = 8;
constexpr std::size_t kMaxModuleScanBytes = 384u << 20;

bool IsPrintable(const std::uint8_t *data, std::size_t length) {
  if (length == 0)
    return false;
  for (std::size_t i = 0; i < length; ++i) {
    if (data[i] < 0x20 || data[i] > 0x7E)
      return false;
  }
  return true;
}

bool EndsWithProtoSuffix(const std::uint8_t *data, std::size_t length) {
  static constexpr char kSuffix[] = ".proto";
  constexpr std::size_t kSuffixLength = sizeof(kSuffix) - 1;
  if (length <= kSuffixLength)
    return false;
  return std::memcmp(data + length - kSuffixLength, kSuffix, kSuffixLength) ==
         0;
}

bool ReadVarint(ModuleReader &reader, std::size_t &offset,
                std::uint64_t &value) {
  value = 0;
  int shift = 0;
  for (int i = 0; i < 10; ++i) {
    std::uint8_t byte = 0;
    if (!reader.Byte(offset, byte))
      return false;
    ++offset;
    value |= static_cast<std::uint64_t>(byte & 0x7F) << shift;
    if ((byte & 0x80) == 0)
      return true;
    shift += 7;
  }
  return false;
}

// Reads a length-delimited payload into `out` (bounded by `capacity`).
bool ReadPayload(ModuleReader &reader, std::size_t offset, std::uint64_t length,
                 std::vector<std::uint8_t> &out) {
  if (length > out.size())
    return false;
  if (length == 0)
    return true;
  return reader.Bytes(offset, out.data(), static_cast<std::size_t>(length));
}

// A nested DescriptorProto / EnumDescriptorProto / ServiceDescriptorProto is
// accepted only when all its fields are length-delimited and field 1 is a
// printable name. That is enough to prove the outer length is a real message
// boundary without re-implementing every nested schema.
bool ParseNestedName(ModuleReader &reader, std::size_t start,
                     std::size_t length, std::string &name) {
  if (length == 0 || length > 64u << 10)
    return false;
  std::size_t offset = start;
  const std::size_t end = start + length;
  bool have_name = false;
  std::vector<std::uint8_t> payload;
  payload.resize(4096);
  while (offset < end) {
    std::uint64_t tag = 0;
    if (!ReadVarint(reader, offset, tag))
      return false;
    const std::uint32_t field = static_cast<std::uint32_t>(tag >> 3);
    const std::uint32_t wire_type = static_cast<std::uint32_t>(tag & 7);
    if (field == 0 || field > 32 || wire_type != 2)
      return false;
    std::uint64_t payload_length = 0;
    if (!ReadVarint(reader, offset, payload_length))
      return false;
    if (payload_length > end - offset)
      return false;
    if (field == 1) {
      if (have_name || payload_length == 0 || payload_length > 128)
        return false;
      if (payload_length > payload.size())
        payload.resize(static_cast<std::size_t>(payload_length));
      if (!ReadPayload(reader, offset, payload_length, payload))
        return false;
      if (!IsPrintable(payload.data(),
                       static_cast<std::size_t>(payload_length)))
        return false;
      name.assign(reinterpret_cast<const char *>(payload.data()),
                  static_cast<std::size_t>(payload_length));
      have_name = true;
    }
    offset += static_cast<std::size_t>(payload_length);
  }
  return offset == end && have_name;
}

} // namespace

ModuleReader::ModuleReader(std::uintptr_t base, std::size_t size)
    : base_(base), size_(size) {
  window_.resize(kReaderWindow);
}

bool ModuleReader::Fill(std::size_t offset) {
  window_valid_ = false;
  window_offset_ = offset;
  window_length_ = 0;
  if (offset >= size_)
    return false;
  std::size_t want = size_ - offset;
  if (want > kReaderWindow)
    want = kReaderWindow;
  if (!ReadBytes(base_ + offset, window_.data(), want))
    return false;
  window_length_ = want;
  window_valid_ = true;
  return true;
}

bool ModuleReader::Byte(std::size_t offset, std::uint8_t &out) {
  out = 0;
  if (offset >= size_)
    return false;
  if (!InWindow(offset, 1) && !Fill(offset))
    return false;
  out = window_[offset - window_offset_];
  return true;
}

bool ModuleReader::Bytes(std::size_t offset, void *out, std::size_t length) {
  if (out == nullptr)
    return false;
  if (offset > size_ || length > size_ - offset)
    return false;
  if (InWindow(offset, length)) {
    std::memcpy(out, window_.data() + (offset - window_offset_), length);
    return true;
  }
  if (length >= kReaderWindow)
    return false; // never allocate more than the window
  if (!Fill(offset))
    return false;
  if (length > window_length_)
    return false;
  std::memcpy(out, window_.data(), length);
  return true;
}

bool ParseFileDescriptorProto(ModuleReader &reader, std::size_t start,
                              WireDescriptor &out, std::size_t &out_end) {
  out = WireDescriptor{};
  out_end = start;
  if (start >= reader.size())
    return false;

  std::size_t offset = start;
  bool have_name = false;
  std::vector<std::uint8_t> payload;
  payload.resize(4096);

  while (true) {
    if (offset >= reader.size() || offset - start > kMaxWireBlobBytes)
      return false;

    std::uint8_t first = 0;
    if (!reader.Byte(offset, first))
      return false;
    if (first == 0) {
      // Terminator: the table pads each descriptor to the next 8-byte boundary
      // with at least four zero bytes. Find the padding length that realigns
      // and prove every one of those bytes is zero.
      std::size_t pad = 0;
      bool accepted = false;
      for (std::size_t candidate = 4; candidate <= 16; ++candidate) {
        if (((offset + candidate) & 7u) != 0u)
          continue;
        bool all_zero = true;
        for (std::size_t index = 0; index < candidate && all_zero; ++index) {
          std::uint8_t byte = 0;
          if (!reader.Byte(offset + index, byte) || byte != 0)
            all_zero = false;
        }
        if (all_zero) {
          pad = candidate;
          accepted = true;
          break;
        }
      }
      if (!accepted)
        return false;
      if (offset + pad > reader.size())
        return false;
      if (!have_name || out.messages + out.enums + out.services == 0)
        return false;
      if (!EndsWithProtoSuffix(
              reinterpret_cast<const std::uint8_t *>(out.name.data()),
              out.name.size()))
        return false;
      out_end = offset;
      return true;
    }

    std::uint64_t tag = 0;
    if (!ReadVarint(reader, offset, tag))
      return false;
    const std::uint32_t field = static_cast<std::uint32_t>(tag >> 3);
    const std::uint32_t wire_type = static_cast<std::uint32_t>(tag & 7);
    if (field == 0 || field > 20)
      return false;

    if (wire_type == 0) {
      std::uint64_t value = 0;
      if (!ReadVarint(reader, offset, value))
        return false;
      // FileDescriptorProto has exactly these scalar fields.
      if (field != 10 && field != 11 && field != 14)
        return false;
      continue;
    }
    if (wire_type == 1) {
      offset += 8;
      continue;
    }
    if (wire_type == 5) {
      offset += 4;
      continue;
    }
    if (wire_type != 2)
      return false;

    std::uint64_t length = 0;
    if (!ReadVarint(reader, offset, length))
      return false;
    if (length > reader.size() - offset)
      return false;

    switch (field) {
    case 1:    // name
    case 2:    // package
    case 12: { // syntax
      if (length == 0 || length > kMaxWireNameLength)
        return false;
      if (length > payload.size())
        payload.resize(static_cast<std::size_t>(length));
      if (!ReadPayload(reader, offset, length, payload))
        return false;
      if (!IsPrintable(payload.data(), static_cast<std::size_t>(length)))
        return false;
      const std::string text(reinterpret_cast<const char *>(payload.data()),
                             static_cast<std::size_t>(length));
      if (field == 1) {
        if (have_name)
          return false;
        out.name = text;
        have_name = true;
      } else if (field == 2) {
        if (!out.package.empty())
          return false;
        out.package = text;
      } else {
        if (!out.syntax.empty())
          return false;
        out.syntax = text;
      }
      break;
    }
    case 3: { // dependency
      if (length == 0 || length > kMaxWireNameLength)
        return false;
      if (length > payload.size())
        payload.resize(static_cast<std::size_t>(length));
      if (!ReadPayload(reader, offset, length, payload))
        return false;
      if (!IsPrintable(payload.data(), static_cast<std::size_t>(length)))
        return false;
      ++out.dependencies;
      break;
    }
    case 4:   // message_type
    case 5:   // enum_type
    case 6: { // service
      std::string nested;
      if (!ParseNestedName(reader, offset, static_cast<std::size_t>(length),
                           nested))
        return false;
      if (field == 4)
        ++out.messages;
      else if (field == 5)
        ++out.enums;
      else
        ++out.services;
      break;
    }
    default:
      // options / source_code_info / extension / reserved ranges: opaque for
      // our purposes, but they must still be length-delimited inside the
      // message, which the bound check above already proved.
      break;
    }
    offset += static_cast<std::size_t>(length);
  }
}

void CaptureWireDescriptors(const LoadedModule &module,
                            std::vector<fenv::WireBlobIR> &out,
                            WireCaptureStats &stats) {
  ++stats.modules_scanned;
  if (module.base < kMinValidAddress || module.size < 0x10000)
    return;

  ModuleReader reader(module.base, module.size);
  std::set<std::pair<std::string, std::string>> seen; // (name, digest)

  std::vector<std::uint8_t> chunk;
  chunk.resize(kDetectChunk + kDetectOverlap);

  std::size_t chunk_offset = 0;
  int module_blobs = 0;
  while (chunk_offset < module.size && stats.bytes < kMaxWireTotalBytes) {
    std::size_t want = module.size - chunk_offset;
    if (want > kDetectChunk)
      want = kDetectChunk;
    const std::size_t window =
        (want + kDetectOverlap <= module.size - chunk_offset)
            ? want + kDetectOverlap
            : want;
    if (!reader.Bytes(chunk_offset, chunk.data(), window)) {
      ++stats.unreadable;
      chunk_offset += want;
      continue;
    }

    for (std::size_t pos = 0; pos < want; ++pos) {
      if (chunk[pos] != 0x0A)
        continue;
      const std::size_t candidate = chunk_offset + pos;
      std::size_t name_offset = candidate + 1;
      std::uint64_t name_length = 0;
      if (!ReadVarint(reader, name_offset, name_length) || name_length < 8 ||
          name_length > kMaxWireNameLength ||
          name_offset + name_length > module.size)
        continue;
      ++stats.candidates;
      std::vector<std::uint8_t> name;
      name.resize(static_cast<std::size_t>(name_length));
      if (!reader.Bytes(name_offset, name.data(),
                        static_cast<std::size_t>(name_length)) ||
          !IsPrintable(name.data(), name.size()) ||
          !EndsWithProtoSuffix(name.data(), name.size())) {
        ++stats.rejected;
        continue;
      }

      WireDescriptor descriptor;
      std::size_t end = 0;
      if (!ParseFileDescriptorProto(reader, candidate, descriptor, end)) {
        ++stats.rejected;
        continue;
      }
      if (descriptor.name.size() != name_length ||
          std::memcmp(descriptor.name.data(), name.data(),
                      static_cast<std::size_t>(name_length)) != 0) {
        ++stats.rejected;
        continue;
      }
      const std::size_t blob_length = end - candidate;
      if (blob_length == 0 || blob_length > kMaxWireBlobBytes ||
          stats.bytes + blob_length > kMaxWireTotalBytes ||
          module_blobs >= kMaxWireBlobsPerModule) {
        ++stats.oversized;
        continue;
      }

      std::vector<std::uint8_t> blob;
      blob.resize(blob_length);
      if (!reader.Bytes(candidate, blob.data(), blob_length)) {
        ++stats.unreadable;
        continue;
      }

      fenv::WireBlobIR row;
      row.module = module.name;
      row.name = descriptor.name;
      row.package = descriptor.package;
      row.syntax = descriptor.syntax;
      row.rva = static_cast<std::uint32_t>(candidate);
      row.size = static_cast<std::uint32_t>(blob_length);
      row.message_count = descriptor.messages;
      row.enum_count = descriptor.enums;
      row.service_count = descriptor.services;
      row.sha256 = Sha256Hex(blob.data(), blob.size());
      row.data_base64 = Base64Encode(blob.data(), blob.size());
      row.data.assign(reinterpret_cast<const char *>(blob.data()), blob.size());

      if (!seen.insert({row.name, row.sha256}).second) {
        ++stats.duplicates;
        continue;
      }
      stats.bytes += blob_length;
      ++stats.blobs;
      ++module_blobs;
      out.push_back(std::move(row));
    }

    chunk_offset += want;
  }
}

void CaptureWireDescriptors(const std::vector<LoadedModule> &modules,
                            std::vector<fenv::WireBlobIR> &out,
                            WireCaptureStats &stats) {
  std::size_t scanned = 0;
  for (const LoadedModule &module : modules) {
    if (IsSystemModulePath(module.path))
      continue;
    if (module.size < 0x10000)
      continue;
    if (scanned + module.size > kMaxModuleScanBytes)
      continue;
    scanned += module.size;
    CaptureWireDescriptors(module, out, stats);
  }
}

} // namespace fenv::worker
