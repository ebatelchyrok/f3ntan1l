#pragma once

// Hand-written base for the generated schema field registry.
//
// The primary FieldTrait template lives here so hand-written facades can
// rely on a stable contract; per-field specializations (ValueType, kHash,
// kKnown, Raw, kIsEnum) are generated into
// dota/generated/schema_fields.gen.hpp by tools/gen_domain_sdk.py, which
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

} // namespace dota::schema
