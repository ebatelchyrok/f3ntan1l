#pragma once

// SAM-94: CRT-free protobuf wire codec + zero-copy typed views over game
// messages (dota::proto). No allocation anywhere: WireReader/ProtoView borrow
// the packet bytes, WireWriter appends into a caller-owned buffer and fails
// closed (sticky) on overflow. No exceptions, no RTTI, no STL containers,
// only <cstdint>/<cstddef>: safe for Direct DLL and CRT-free COFF .obj.
//
// Wire types follow the protobuf encoding spec; field numbers are the GameIR
// constants (dota::proto::*_fields), never string keys. Wire types of Valve
// fields are NOT in the IR, so views never assume them: a getter whose wire
// type does not match the bytes reports not-found instead of garbage.
// Singular scalar fields use last-occurrence-wins (protobuf semantics);
// repeated fields are out of scope for the getters (drive WireReader
// directly for those).

#include <cstddef>
#include <cstdint>

namespace dota::proto {

// Wire types on the wire (tag = field << 3 | wire).
enum class WireType : uint8_t {
  Varint = 0,
  Fixed64 = 1,
  Len = 2,
  StartGroup = 3,
  EndGroup = 4,
  Fixed32 = 5,
};

struct Tag {
  uint32_t field = 0;
  WireType wire = WireType::Varint;
};

// Decodes one varint at *p, advancing p past it. False on truncation,
// 11+ byte varints, or bits past bit 63. Overlong (non-minimal) encodings
// are accepted, matching spec parsers. Fail-closed: out is untouched.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool DecodeVarint(const uint8_t *&p, const uint8_t *end,
                         uint64_t &out) noexcept {
  uint64_t v = 0;
  for (int i = 0; i < 10; ++i) {
    if (p == end)
      return false;
    const uint8_t b = *p++;
    if (i < 9) {
      v |= static_cast<uint64_t>(b & 0x7Fu) << (7 * i);
      if ((b & 0x80u) == 0u) {
        out = v;
        return true;
      }
    } else {
      if ((b & 0x80u) != 0u)
        return false;
      if ((b & 0x7Fu) > 1u)
        return false;
      out = v | (static_cast<uint64_t>(b & 0x7Fu) << 63);
      return true;
    }
  }
  return false;
}

// Bounds-checked cursor over one message's bytes. Trivially copyable.
struct WireReader {
  const uint8_t *cur_ = nullptr;
  const uint8_t *end_ = nullptr;

  constexpr WireReader() noexcept = default;
  constexpr WireReader(const void *data, size_t size) noexcept
      : cur_(static_cast<const uint8_t *>(data)),
        end_(static_cast<const uint8_t *>(data) + (data != nullptr ? size : 0)) {
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Done() const noexcept { return cur_ == end_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Remaining() const noexcept {
    return static_cast<size_t>(end_ - cur_);
  }

  // Reads the next tag. False at the end or on a corrupt tag (field 0,
  // wire values 6/7). Fail-closed: tag is untouched.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Next(Tag &tag) noexcept {
    if (cur_ == end_)
      return false;
    uint64_t raw = 0;
    if (!DecodeVarint(cur_, end_, raw))
      return false;
    const uint32_t field = static_cast<uint32_t>(raw >> 3);
    const uint32_t wire = static_cast<uint32_t>(raw & 7u);
    if (field == 0 || wire == 6u || wire == 7u)
      return false;
    tag.field = field;
    tag.wire = static_cast<WireType>(wire);
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool ReadVarint(uint64_t &out) noexcept {
    return DecodeVarint(cur_, end_, out);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool ReadFixed32(uint32_t &out) noexcept {
    if (Remaining() < 4)
      return false;
    out = static_cast<uint32_t>(cur_[0]) |
          (static_cast<uint32_t>(cur_[1]) << 8) |
          (static_cast<uint32_t>(cur_[2]) << 16) |
          (static_cast<uint32_t>(cur_[3]) << 24);
    cur_ += 4;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool ReadFixed64(uint64_t &out) noexcept {
    if (Remaining() < 8)
      return false;
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i)
      v |= static_cast<uint64_t>(cur_[i]) << (8 * i);
    cur_ += 8;
    out = v;
    return true;
  }

  // LEN field: out points into the message (no copy). False on truncation.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool ReadBytes(const uint8_t *&ptr, size_t &len) noexcept {
    uint64_t n = 0;
    if (!DecodeVarint(cur_, end_, n))
      return false;
    if (n > static_cast<uint64_t>(Remaining()))
      return false;
    ptr = cur_;
    len = static_cast<size_t>(n);
    cur_ += len;
    return true;
  }

  // Skips one value of the given tag's wire type. Groups (deprecated) and
  // unknown wire types report false: the scan aborts fail-closed.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Skip(const Tag &tag) noexcept {
    uint64_t dummy = 0;
    uint32_t dummy32 = 0;
    const uint8_t *ptr = nullptr;
    size_t len = 0;
    switch (tag.wire) {
    case WireType::Varint:
      return ReadVarint(dummy);
    case WireType::Fixed64:
      return ReadFixed64(dummy);
    case WireType::Len:
      return ReadBytes(ptr, len);
    case WireType::Fixed32:
      return ReadFixed32(dummy32);
    default:
      return false;
    }
  }
};

// Appends into a caller-owned buffer; sticky fail-closed on overflow:
// every Write* is a no-op once Ok() is false. Trivially copyable.
struct WireWriter {
  uint8_t *buf_ = nullptr;
  size_t cap_ = 0;
  size_t size_ = 0;
  bool ok_ = true;

  constexpr WireWriter() noexcept = default;
  constexpr WireWriter(uint8_t *buf, size_t cap) noexcept
      : buf_(buf), cap_((buf != nullptr) ? cap : 0) {}

  constexpr size_t Size() const noexcept { return size_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Ok() const noexcept { return ok_; }
  constexpr explicit operator bool() const noexcept { return ok_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool WriteTag(uint32_t field, WireType wire) noexcept {
    // Protobuf field numbers are 1 .. 2^29 - 1.
    if (field == 0 || field >= (1u << 29))
      return Fail();
    return WriteVarint((static_cast<uint64_t>(field) << 3) |
                       static_cast<uint64_t>(wire));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool WriteVarint(uint64_t v) noexcept {
    while (v >= 0x80u) {
      if (!Push(static_cast<uint8_t>(v | 0x80u)))
        return false;
      v >>= 7;
    }
    return Push(static_cast<uint8_t>(v));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool WriteVarint32(uint32_t v) noexcept {
    return WriteVarint(static_cast<uint64_t>(v));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool WriteFixed32(uint32_t v) noexcept {
    for (int i = 0; i < 4; ++i) {
      if (!Push(static_cast<uint8_t>(v >> (8 * i))))
        return false;
    }
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool WriteFixed64(uint64_t v) noexcept {
    for (int i = 0; i < 8; ++i) {
      if (!Push(static_cast<uint8_t>(v >> (8 * i))))
        return false;
    }
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool WriteBytes(const void *ptr, size_t len) noexcept {
    if (ptr == nullptr && len != 0)
      return Fail();
    if (!WriteVarint(static_cast<uint64_t>(len)))
      return false;
    if (!Room(len))
      return Fail();
    const uint8_t *b = static_cast<const uint8_t *>(ptr);
    for (size_t i = 0; i < len; ++i)
      buf_[size_ + i] = b[i];
    size_ += len;
    return true;
  }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
  constexpr bool Room(size_t n) const noexcept {
    return ok_ && buf_ != nullptr && n <= cap_ - size_;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Push(uint8_t b) noexcept {
    if (!Room(1))
      return Fail();
    buf_[size_++] = b;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Fail() noexcept {
    ok_ = false;
    return false;
  }
};

// Zero-copy view over one message's bytes. Getters scan field by field,
// skip unknown fields and wire mismatches, and report not-found instead of
// garbage. Singular scalars: last occurrence wins. Trivially copyable.
struct ProtoView {
  const uint8_t *data_ = nullptr;
  size_t size_ = 0;

  constexpr ProtoView() noexcept = default;
  constexpr ProtoView(const void *data, size_t size) noexcept
      : data_(static_cast<const uint8_t *>(data)),
        size_((data != nullptr) ? size : 0) {}

  constexpr const uint8_t *Data() const noexcept { return data_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Size() const noexcept { return size_; }

  // True when every tag/value pair is well-formed (a full scan passes).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Valid() const noexcept {
    if (data_ == nullptr && size_ != 0)
      return false;
    WireReader r{data_, size_};
    Tag tag{};
    while (!r.Done()) {
      if (!r.Next(tag) || !r.Skip(tag))
        return false;
    }
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool FindVarint(uint32_t field, uint64_t &out) const noexcept {
    WireReader r{data_, size_};
    Tag tag{};
    bool found = false;
    while (!r.Done()) {
      if (!r.Next(tag))
        return false;
      if (tag.field == field && tag.wire == WireType::Varint) {
        if (!r.ReadVarint(out))
          return false;
        found = true;
      } else if (!r.Skip(tag)) {
        return false;
      }
    }
    return found;
  }

  // Varint that also fits 32 bits. False when absent, truncated, or > 32b.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool FindVarint32(uint32_t field, uint32_t &out) const noexcept {
    uint64_t v = 0;
    if (!FindVarint(field, v) || v > 0xFFFFFFFFull)
      return false;
    out = static_cast<uint32_t>(v);
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool FindFixed32(uint32_t field, uint32_t &out) const noexcept {
    WireReader r{data_, size_};
    Tag tag{};
    bool found = false;
    while (!r.Done()) {
      if (!r.Next(tag))
        return false;
      if (tag.field == field && tag.wire == WireType::Fixed32) {
        if (!r.ReadFixed32(out))
          return false;
        found = true;
      } else if (!r.Skip(tag)) {
        return false;
      }
    }
    return found;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool FindFixed64(uint32_t field, uint64_t &out) const noexcept {
    WireReader r{data_, size_};
    Tag tag{};
    bool found = false;
    while (!r.Done()) {
      if (!r.Next(tag))
        return false;
      if (tag.field == field && tag.wire == WireType::Fixed64) {
        if (!r.ReadFixed64(out))
          return false;
        found = true;
      } else if (!r.Skip(tag)) {
        return false;
      }
    }
    return found;
  }

  // LEN field: out points into the message (no copy).
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool FindBytes(uint32_t field, const uint8_t *&ptr,
                 size_t &len) const noexcept {
    WireReader r{data_, size_};
    Tag tag{};
    bool found = false;
    while (!r.Done()) {
      if (!r.Next(tag))
        return false;
      if (tag.field == field && tag.wire == WireType::Len) {
        if (!r.ReadBytes(ptr, len))
          return false;
        found = true;
      } else if (!r.Skip(tag)) {
        return false;
      }
    }
    return found;
  }
};

// Typed view over one game message: the message type pins the L0 route id
// (kMsgId, from the generated gcmsg structs), field access uses the
// generated dota::proto::*_fields constants. No wire-type assumptions.
template <typename Msg> struct TypedMsgView : ProtoView {
  static constexpr uint32_t kMsgId = Msg::kMsgId;

  constexpr TypedMsgView() noexcept = default;
  constexpr TypedMsgView(const void *data, size_t size) noexcept
      : ProtoView(data, size) {}
  constexpr TypedMsgView(const ProtoView &v) noexcept
      : ProtoView(v.Data(), v.Size()) {}
};

} // namespace dota::proto
