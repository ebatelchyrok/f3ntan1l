#pragma once

// Hand-written base for the generated schema field registry.
//
// The primary FieldTrait template lives here so hand-written facades can
// rely on a stable contract; per-field specializations (ValueType, kHash,
// kKnown, Raw, kIsEnum) are generated into
// dota/generated/schema_fields.gen.hpp by the frozen schema generator (see its banner), which
// includes this header and must NOT redeclare the primary.
//
//   FieldTrait<Id>::ValueType  wire/storage C++ type (always present)
//   FieldTrait<Id>::Raw        bound engine enum (dota::schema_enum::...)
//                             when the dump's FIELD comment names one,
//                             otherwise an alias of ValueType. Raw enums are
//                             forward-declared here; include
//                             dota/generated/schema_enums.gen.hpp for the
//                             complete type (required by ReadEnum<Id>()).
//   FieldTrait<Id>::kKnown    false for never-emitted ids (stale dump guard)
//   FieldTrait<Id>::kIsEnum    true only when Raw is a real schema enum
//
// Enum-bound fields are read with CObject::ReadEnum<Id>() (entities.hpp),
// which returns fn::Option<Raw> and reads exactly sizeof(ValueType) bytes,
// so 8/16-bit engine enums keep their wire width.

#include <cstdint>

namespace dota::schema {

// Defined by dota/generated/schema_fields.gen.hpp (fixed underlying type,
// so this forward declaration is complete enough for the NTTP below).
enum class FieldId : uint32_t;

// Sentinel for synthetic snapshot columns (flags/handle lanes): no IR
// netvar, so no FieldId to name. Value 0 never collides: FieldId values are
// FNV-1a hashes of field names (the generated dump has no zero enumerator).
inline constexpr FieldId kNoField = static_cast<FieldId>(0u);

template <FieldId Id> struct FieldTrait {
  static constexpr bool kKnown = false;
  using Raw = void;
  static constexpr bool kIsEnum = false;
};

// Raw enum type bound to an enum field id.
template <FieldId Id> using FieldRaw = typename FieldTrait<Id>::Raw;

// True when Id names an enum-bound field (see kIsEnum above).
template <FieldId Id>
inline constexpr bool kIsEnumField = FieldTrait<Id>::kIsEnum;

// ---------------------------------------------------------------------------
// Scalar-alias identity.
//
// Dump FIELD comments name engine typedefs that look enum-ish (`GameTime_t`,
// `HeroID_t`, `AttachmentHandle_t`, ...) but are plain scalar typedefs. They
// must never be cast to a schema enum; the generated FieldAliasTrait<Id>
// specializations keep the dump spelling as a compile-time FNV-1a hash so a
// renamed/removed alias fails regen instead of silently changing meaning.
// ---------------------------------------------------------------------------
template <FieldId Id> struct FieldAliasTrait {
  static constexpr uint32_t kAliasHash = 0;
  static constexpr bool kIsScalarAlias = false;
};

template <FieldId Id>
inline constexpr bool kIsScalarAliasField = FieldAliasTrait<Id>::kIsScalarAlias;
template <FieldId Id>
inline constexpr uint32_t kFieldAliasHash = FieldAliasTrait<Id>::kAliasHash;

// ---------------------------------------------------------------------------
// Fixed inline FIELD_ARRAY registry (generated: schema_arrays.gen.hpp).
//
// Arrays live inside the owning schema object, so they are read through the
// same Schema_ReadField path with the element stride/count from the dump.
// FieldArrayId is a distinct registry from FieldId: ArrayAt/ReadArrayInto
// never collide with scalar Field<Id>() reads.
// ---------------------------------------------------------------------------
enum class FieldArrayId : uint32_t;

template <FieldArrayId Id> struct FieldArrayTrait {
  using Element = void;
  static constexpr uint32_t kCount = 0;
  static constexpr uint32_t kStride = 0;
  static constexpr uint32_t kBytes = 0;
  static constexpr uint32_t kHash = 0;
  static constexpr bool kKnown = false;
  static constexpr bool kIsCharArray = false;
  // True when Element is the 8-byte SDK Handle but the wire element is the
  // 4-byte CHandle (CHandle[N] fixed arrays). Accessors then widen each wire
  // element instead of copying sizeof(Element) bytes.
  static constexpr bool kHandleWire = false;
};

template <FieldArrayId Id>
inline constexpr bool kIsKnownFieldArray = FieldArrayTrait<Id>::kKnown;
template <FieldArrayId Id>
inline constexpr uint32_t kFieldArrayCount = FieldArrayTrait<Id>::kCount;

// ---------------------------------------------------------------------------
// Opaque FIELD_BLOB overlays (generated: schema_blobs.gen.hpp).
// Blob names are the existing dota::schema::blob::<name> hash constants; the
// trait binds each name to its exact dump size and a coarse kind so plugins
// never hardcode a byte count again.
// ---------------------------------------------------------------------------
enum class BlobKind : uint8_t {
  Opaque = 0,
  UtlVector = 1, // CUtlVector<T> / CNetworkUtlVectorBase<T> (24 bytes)
  String = 2,    // CBufferString / CUtlString / CUtlSymbolLarge / ...
  KeyValues = 3, // KeyValues3 / KeyValues*
};

template <uint32_t Name> struct BlobTrait {
  static constexpr uint32_t kSize = 0;
  static constexpr bool kKnown = false;
  static constexpr BlobKind kKind = BlobKind::Opaque;
};

// Exact-size byte overlay; use BlobTrait<Name>::kSize instead of a literal.
template <uint32_t Name> struct BlobBytes {
  static_assert(BlobTrait<Name>::kKnown, "unknown BLOB name");
  uint8_t data[BlobTrait<Name>::kSize];
};

// ---------------------------------------------------------------------------
// String-typed fields (generated: schema_strings.gen.hpp).
//
// Inline char arrays are readable as NUL-terminated text through the same
// schema path. Pointer-backed engine strings (CUtlSymbolLarge, CUtlString,
// KeyValues, ...) keep their uintptr_t fallback: the facade carries identity
// and kind, while the raw pointer stays readable via Field<Id>().
//
// kCapacity has two distinct meanings, selected by kInline:
//   kInline == true  -> byte size of the inline char[N] storage as authored
//                       in the dump (including the terminating NUL).
//                       ReadStringInto() uses it as both the stack scratch
//                       size and the copy bound.
//   kInline == false -> largest blob byte size the dump reported for this
//                       field's carrier. Informational only: it is neither a
//                       string length nor a promised storage size, and the
//                       characters themselves live in engine memory behind
//                       StringPointer(). Never size a copy from it.
//   0 means "the dump reported no size"; inline buffers are always emitted
//   with their real N, so 0 only ever appears on pointer-backed carriers
//   (or an unknown trait).
// ---------------------------------------------------------------------------
enum class StringKind : uint8_t {
  Unknown = 0,
  CharArray = 1,      // inline char[N], readable
  UtlString = 2,      // CUtlString / CBufferString / CGameSoundEventName
  UtlSymbolLarge = 3, // CUtlSymbolLarge / CGlobalSymbol
  UtlSymbolSmall = 4, // CUtlSymbol (16-bit index, not a pointer)
  KeyValues = 5,      // KeyValues3 / KeyValues*
  Token = 6,          // CUtlStringToken (32-bit hash, not a pointer)
};

// Valve CUtlVector<T> header layout (x64): CUtlMemory<T>{T* p, int alloc,
// int grow} + int size -> 8+4+4+4 bytes, 8-byte aligned = 24. The dump
// annotates every CUtlVector BLOB as 24 bytes; the static_assert pins it.
struct UtlVectorHeader {
  const void *data = nullptr;
  int32_t allocation_count = 0;
  int32_t grow_size = 0;
  int32_t size = 0;
};
static_assert(sizeof(UtlVectorHeader) == 24, "CUtlVector header layout");

template <uint32_t Name> struct StringFieldTrait {
  static constexpr bool kKnown = false;
  static constexpr StringKind kKind = StringKind::Unknown;
  // Inline: authored char[N] byte size. Pointer-backed: largest dump blob
  // size (informational). See the kCapacity contract above.
  static constexpr uint32_t kCapacity = 0;
  static constexpr uint32_t kHash = 0;
  static constexpr bool kInline = false;
};

} // namespace dota::schema
