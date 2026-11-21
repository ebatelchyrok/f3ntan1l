// Minimal ZIP central-directory reader plus a dependency-free inflate.
//
// The inflate below is a compact canonical-Huffman decoder (the same algorithm
// as Mark Adler's puff.c, rewritten here without zlib's table shortcuts):
// literal/length and distance codes are rebuilt from their code-length vectors
// and decoded one bit at a time. That keeps the tool self-contained and makes
// the failure modes explicit; the wrapper archive is a build-time input, so
// throughput is irrelevant.

#include "wrapper_archive.hpp"

#include <algorithm>
#include <array>
#include <cstring>

#include "fentanyl/codegen/json_io.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fentanyl/codegen/utf8.hpp"

namespace fentanyl::codegen {
namespace {

constexpr std::uint32_t kEndOfCentralDirectory = 0x06054B50u;
constexpr std::uint32_t kCentralHeader = 0x02014B50u;
constexpr std::uint32_t kLocalHeader = 0x04034B50u;

std::uint16_t ReadU16(std::string_view bytes, std::size_t offset) noexcept {
  return static_cast<std::uint16_t>(
      static_cast<unsigned char>(bytes[offset]) |
      (static_cast<unsigned char>(bytes[offset + 1]) << 8));
}

std::uint32_t ReadU32(std::string_view bytes, std::size_t offset) noexcept {
  return static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[offset])) |
         (static_cast<std::uint32_t>(
              static_cast<unsigned char>(bytes[offset + 1]))
          << 8) |
         (static_cast<std::uint32_t>(
              static_cast<unsigned char>(bytes[offset + 2]))
          << 16) |
         (static_cast<std::uint32_t>(
              static_cast<unsigned char>(bytes[offset + 3]))
          << 24);
}

// ---------------------------------------------------------------------------
// Inflate (RFC 1951)
// ---------------------------------------------------------------------------

constexpr int kMaxBits = 15;
constexpr int kMaxLit = 286;
constexpr int kMaxDist = 30;

struct Huffman {
  std::array<std::uint16_t, kMaxBits + 1> count{};
  std::vector<std::uint16_t> symbol;
};

struct BitReader {
  std::string_view data;
  std::size_t pos = 0;
  std::uint32_t buffer = 0;
  int bits = 0;

  // Returns -1 when the stream ends mid-field.
  int Take(int need) noexcept {
    while (bits < need) {
      if (pos >= data.size()) {
        return -1;
      }
      buffer |=
          static_cast<std::uint32_t>(static_cast<unsigned char>(data[pos]))
          << bits;
      ++pos;
      bits += 8;
    }
    const std::uint32_t mask = (1u << need) - 1u;
    const std::uint32_t value = buffer & mask;
    buffer >>= need;
    bits -= need;
    return static_cast<int>(value);
  }

  void Align() noexcept {
    buffer = 0;
    bits = 0;
  }
};

bool BuildHuffman(Huffman &h, const std::vector<std::uint8_t> &lengths,
                  std::string &error) {
  h.count.fill(0);
  for (const std::uint8_t length : lengths) {
    if (length > kMaxBits) {
      error = "inflate: code length exceeds 15 bits";
      return false;
    }
    ++h.count[length];
  }
  if (h.count[0] == lengths.size()) {
    h.symbol.clear(); // no codes: a valid, empty table
    return true;
  }
  int left = 1;
  for (int length = 1; length <= kMaxBits; ++length) {
    left <<= 1;
    left -= static_cast<int>(h.count[length]);
    if (left < 0) {
      error = "inflate: over-subscribed Huffman code";
      return false;
    }
  }
  std::array<int, kMaxBits + 1> offsets{};
  offsets[1] = 0;
  for (int length = 1; length < kMaxBits; ++length) {
    offsets[length + 1] = offsets[length] + h.count[length];
  }
  h.symbol.assign(lengths.size(), 0);
  for (std::size_t i = 0; i < lengths.size(); ++i) {
    if (lengths[i] != 0) {
      h.symbol[static_cast<std::size_t>(offsets[lengths[i]]++)] =
          static_cast<std::uint16_t>(i);
    }
  }
  return true;
}

int Decode(BitReader &reader, const Huffman &h) noexcept {
  int code = 0;
  int first = 0;
  int index = 0;
  for (int length = 1; length <= kMaxBits; ++length) {
    const int bit = reader.Take(1);
    if (bit < 0) {
      return -1;
    }
    code |= bit;
    const int count = h.count[length];
    if (code - count < first) {
      const std::size_t at = static_cast<std::size_t>(index + (code - first));
      return at < h.symbol.size() ? h.symbol[at] : -1;
    }
    index += count;
    first += count;
    first <<= 1;
    code <<= 1;
  }
  return -1;
}

constexpr std::array<std::uint16_t, 29> kLengthBase = {
    3,  4,  5,  6,  7,  8,  9,  10, 11,  13,  15,  17,  19,  23, 27,
    31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
constexpr std::array<std::uint8_t, 29> kLengthExtra = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2,
    2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
constexpr std::array<std::uint16_t, 30> kDistBase = {
    1,    2,    3,    4,    5,    7,    9,    13,    17,    25,
    33,   49,   65,   97,   129,  193,  257,  385,   513,   769,
    1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
constexpr std::array<std::uint8_t, 30> kDistExtra = {
    0, 0, 0, 0, 1, 1, 2, 2,  3,  3,  4,  4,  5,  5,  6,
    6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

bool InflateCodes(BitReader &reader, const Huffman &lit, const Huffman &dist,
                  std::string &out, std::string &error) {
  for (;;) {
    const int symbol = Decode(reader, lit);
    if (symbol < 0) {
      error = "inflate: invalid literal/length code";
      return false;
    }
    if (symbol < 256) {
      out.push_back(static_cast<char>(symbol));
      continue;
    }
    if (symbol == 256) {
      return true;
    }
    const int length_index = symbol - 257;
    if (length_index < 0 ||
        length_index >= static_cast<int>(kLengthBase.size())) {
      error = "inflate: length symbol out of range";
      return false;
    }
    int length = kLengthBase[static_cast<std::size_t>(length_index)];
    const int length_extra =
        kLengthExtra[static_cast<std::size_t>(length_index)];
    if (length_extra != 0) {
      const int extra = reader.Take(length_extra);
      if (extra < 0) {
        error = "inflate: truncated length extra bits";
        return false;
      }
      length += extra;
    }
    const int dist_symbol = Decode(reader, dist);
    if (dist_symbol < 0 || dist_symbol >= static_cast<int>(kDistBase.size())) {
      error = "inflate: invalid distance code";
      return false;
    }
    std::size_t distance = kDistBase[static_cast<std::size_t>(dist_symbol)];
    const int dist_extra = kDistExtra[static_cast<std::size_t>(dist_symbol)];
    if (dist_extra != 0) {
      const int extra = reader.Take(dist_extra);
      if (extra < 0) {
        error = "inflate: truncated distance extra bits";
        return false;
      }
      distance += static_cast<std::size_t>(extra);
    }
    if (distance == 0 || distance > out.size()) {
      error = "inflate: distance beyond the output window";
      return false;
    }
    for (int i = 0; i < length; ++i) {
      out.push_back(out[out.size() - distance]);
    }
  }
}

bool InflateDynamic(BitReader &reader, std::string &out, std::string &error) {
  const int hlit = reader.Take(5);
  const int hdist = reader.Take(5);
  const int hclen = reader.Take(4);
  if (hlit < 0 || hdist < 0 || hclen < 0) {
    error = "inflate: truncated dynamic block header";
    return false;
  }
  const int literal_count = hlit + 257;
  const int distance_count = hdist + 1;
  const int code_count = hclen + 4;
  static constexpr std::array<int, 19> kOrder = {
      16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
  std::vector<std::uint8_t> code_lengths(19, 0);
  for (int i = 0; i < code_count; ++i) {
    const int value = reader.Take(3);
    if (value < 0) {
      error = "inflate: truncated code-length code";
      return false;
    }
    code_lengths[static_cast<std::size_t>(
        kOrder[static_cast<std::size_t>(i)])] =
        static_cast<std::uint8_t>(value);
  }
  Huffman code_huffman;
  if (!BuildHuffman(code_huffman, code_lengths, error)) {
    return false;
  }
  std::vector<std::uint8_t> lengths;
  lengths.reserve(static_cast<std::size_t>(literal_count + distance_count));
  while (static_cast<int>(lengths.size()) < literal_count + distance_count) {
    const int symbol = Decode(reader, code_huffman);
    if (symbol < 0) {
      error = "inflate: invalid code-length symbol";
      return false;
    }
    if (symbol < 16) {
      lengths.push_back(static_cast<std::uint8_t>(symbol));
      continue;
    }
    int repeat = 0;
    std::uint8_t value = 0;
    if (symbol == 16) {
      if (lengths.empty()) {
        error = "inflate: repeat code without a previous length";
        return false;
      }
      value = lengths.back();
      const int extra = reader.Take(2);
      if (extra < 0) {
        error = "inflate: truncated repeat length";
        return false;
      }
      repeat = 3 + extra;
    } else if (symbol == 17) {
      const int extra = reader.Take(3);
      if (extra < 0) {
        error = "inflate: truncated zero run";
        return false;
      }
      repeat = 3 + extra;
    } else if (symbol == 18) {
      const int extra = reader.Take(7);
      if (extra < 0) {
        error = "inflate: truncated zero run";
        return false;
      }
      repeat = 11 + extra;
    } else {
      error = "inflate: code-length symbol out of range";
      return false;
    }
    if (static_cast<int>(lengths.size()) + repeat >
        literal_count + distance_count) {
      error = "inflate: code-length run exceeds the table";
      return false;
    }
    for (int i = 0; i < repeat; ++i) {
      lengths.push_back(value);
    }
  }
  std::vector<std::uint8_t> literal_lengths(lengths.begin(),
                                            lengths.begin() + literal_count);
  std::vector<std::uint8_t> distance_lengths(lengths.begin() + literal_count,
                                             lengths.end());
  Huffman literal_huffman;
  Huffman distance_huffman;
  if (!BuildHuffman(literal_huffman, literal_lengths, error) ||
      !BuildHuffman(distance_huffman, distance_lengths, error)) {
    return false;
  }
  return InflateCodes(reader, literal_huffman, distance_huffman, out, error);
}

bool InflateFixed(BitReader &reader, std::string &out, std::string &error) {
  std::vector<std::uint8_t> literal_lengths(288, 8);
  for (int i = 0; i < 144; ++i) {
    literal_lengths[static_cast<std::size_t>(i)] = 8;
  }
  for (int i = 144; i < 256; ++i) {
    literal_lengths[static_cast<std::size_t>(i)] = 9;
  }
  for (int i = 256; i < 280; ++i) {
    literal_lengths[static_cast<std::size_t>(i)] = 7;
  }
  for (int i = 280; i < 288; ++i) {
    literal_lengths[static_cast<std::size_t>(i)] = 8;
  }
  std::vector<std::uint8_t> distance_lengths(32, 5);
  Huffman literal_huffman;
  Huffman distance_huffman;
  if (!BuildHuffman(literal_huffman, literal_lengths, error) ||
      !BuildHuffman(distance_huffman, distance_lengths, error)) {
    return false;
  }
  return InflateCodes(reader, literal_huffman, distance_huffman, out, error);
}

} // namespace

bool InflateRaw(std::string_view compressed, std::size_t expected_size,
                std::string &out, std::string &error) {
  error.clear();
  out.clear();
  out.reserve(expected_size);
  BitReader reader;
  reader.data = compressed;
  bool final_block = false;
  while (!final_block) {
    const int final_bit = reader.Take(1);
    const int type = reader.Take(2);
    if (final_bit < 0 || type < 0) {
      error = "inflate: truncated block header";
      return false;
    }
    final_block = final_bit != 0;
    if (type == 0) {
      reader.Align();
      if (reader.pos + 4 > compressed.size()) {
        error = "inflate: truncated stored block";
        return false;
      }
      const std::uint16_t length = ReadU16(compressed, reader.pos);
      const std::uint16_t inverse = ReadU16(compressed, reader.pos + 2);
      reader.pos += 4;
      if (static_cast<std::uint16_t>(~length) != inverse) {
        error = "inflate: stored block length check failed";
        return false;
      }
      if (reader.pos + length > compressed.size()) {
        error = "inflate: truncated stored block data";
        return false;
      }
      out.append(compressed.substr(reader.pos, length));
      reader.pos += length;
      continue;
    }
    if (type == 1) {
      if (!InflateFixed(reader, out, error)) {
        return false;
      }
      continue;
    }
    if (type == 2) {
      if (!InflateDynamic(reader, out, error)) {
        return false;
      }
      continue;
    }
    error = "inflate: reserved block type";
    return false;
  }
  if (expected_size != 0 && out.size() != expected_size) {
    error = "inflate: decoded size " + std::to_string(out.size()) +
            " bytes, expected " + std::to_string(expected_size);
    return false;
  }
  return true;
}

// ---------------------------------------------------------------------------
// WrapperArchive
// ---------------------------------------------------------------------------

bool WrapperArchive::Load(const fs::path &zip_path, std::string &error) {
  error.clear();
  loaded_ = false;
  bytes_.clear();
  names_.clear();
  entries_.clear();
  std::string raw;
  if (!ReadFileBytes(zip_path, raw, error)) {
    return false;
  }
  if (raw.size() < 22) {
    error = "wrapper archive is too small";
    return false;
  }
  const std::size_t search_start =
      raw.size() > 22 + 0xFFFFu ? raw.size() - 22 - 0xFFFFu : 0;
  std::size_t eocd = std::string::npos;
  for (std::size_t at = raw.size() - 22;; --at) {
    if (ReadU32(raw, at) == kEndOfCentralDirectory) {
      eocd = at;
      break;
    }
    if (at == search_start) {
      break;
    }
  }
  if (eocd == std::string::npos) {
    error = "wrapper archive has no end-of-central-directory record";
    return false;
  }
  const std::uint16_t count = ReadU16(raw, eocd + 10);
  const std::uint32_t directory_offset = ReadU32(raw, eocd + 16);
  if (directory_offset >= raw.size()) {
    error = "wrapper archive central directory is out of range";
    return false;
  }
  std::size_t cursor = directory_offset;
  for (std::uint16_t index = 0; index < count; ++index) {
    if (cursor + 46 > raw.size() || ReadU32(raw, cursor) != kCentralHeader) {
      error = "wrapper archive central directory entry is malformed";
      return false;
    }
    const std::uint16_t method = ReadU16(raw, cursor + 10);
    const std::uint32_t compressed_size = ReadU32(raw, cursor + 20);
    const std::uint32_t uncompressed_size = ReadU32(raw, cursor + 24);
    const std::uint16_t name_length = ReadU16(raw, cursor + 28);
    const std::uint16_t extra_length = ReadU16(raw, cursor + 30);
    const std::uint16_t comment_length = ReadU16(raw, cursor + 32);
    const std::uint32_t local_offset = ReadU32(raw, cursor + 42);
    if (cursor + 46 + name_length > raw.size()) {
      error = "wrapper archive entry name is out of range";
      return false;
    }
    std::string name = raw.substr(cursor + 46, name_length);
    names_.push_back(name);
    entries_[std::move(name)] =
        Entry{method, compressed_size, uncompressed_size, local_offset};
    cursor += 46 + name_length + extra_length + comment_length;
  }
  bytes_ = std::move(raw);
  loaded_ = true;
  return true;
}

const WrapperArchive::Entry *
WrapperArchive::Find(std::string_view name) const noexcept {
  const auto it = entries_.find(name);
  return it == entries_.end() ? nullptr : &it->second;
}

bool WrapperArchive::ReadText(std::string_view name, std::string &out,
                              std::string &error) const {
  out.clear();
  if (!loaded_) {
    error = "wrapper archive is not loaded";
    return false;
  }
  const auto it = entries_.find(name);
  if (it == entries_.end()) {
    error = "wrapper archive has no entry " + std::string(name);
    return false;
  }
  const Entry &entry = it->second;
  if (entry.local_header_offset + 30 > bytes_.size() ||
      ReadU32(bytes_, entry.local_header_offset) != kLocalHeader) {
    error =
        "wrapper archive local header is malformed for " + std::string(name);
    return false;
  }
  const std::uint16_t name_length =
      ReadU16(bytes_, entry.local_header_offset + 26);
  const std::uint16_t extra_length =
      ReadU16(bytes_, entry.local_header_offset + 28);
  const std::size_t data_start =
      static_cast<std::size_t>(entry.local_header_offset) + 30 + name_length +
      extra_length;
  if (data_start + entry.compressed_size > bytes_.size()) {
    error =
        "wrapper archive entry data is out of range for " + std::string(name);
    return false;
  }
  const std::string_view payload =
      std::string_view(bytes_).substr(data_start, entry.compressed_size);
  std::string decoded;
  if (entry.method == 0) {
    decoded.assign(payload);
  } else if (entry.method == 8) {
    if (!InflateRaw(payload, entry.uncompressed_size, decoded, error)) {
      error = std::string(name) + ": " + error;
      return false;
    }
  } else {
    error = "wrapper archive uses unsupported compression method " +
            std::to_string(entry.method) + " for " + std::string(name);
    return false;
  }
  out = SanitizeUtf8(decoded);
  return true;
}

} // namespace fentanyl::codegen
