/**
 * fenv-schema worker — verified networksystem.dll netprops ABI
 *
 * Single source of truth for every flattened-serializer offset the collector
 * dereferences. The values are transcribed from `docs/ida_contracts/
 * netprops_full.md` §12 (enumeration contract), §4 (CFlattenedSerializer),
 * §5 (FlattenedSerializerField_t) and §6 (per-field serializer object) of one
 * IDA database:
 *
 *   networksystem.dll (win64, image base 0x180000000)
 *   md5    4e2eac4eebffe17aa398e425b8f70f2a
 *   sha256 b3eaeb529cd6a3df6cd7855c86c0828be4dd21bd860bfa094366aea4e6eb7d7a
 *   build  "source2_dota_rel_2019_win64"
 *
 * Acquisition uses `CreateInterface` only (§12.1); no code RVA is baked in.
 * The serializer set is read through the 32-page table at `fs+0x38` (§12.2).
 *
 * Status of each member is kept in the contract; `FlattenedSerializerField_t`
 * bytes `+0x20..+0x25` are deliberately unread (no consumer was found,
 * §5 / §10.3). The record stride is 46 bytes even though the engine never
 * declares a struct for it, so `FieldRecord` is pinned with `#pragma pack(1)`
 * and offset assertions.
 */
#pragma once
#ifndef FENV_WORKER_NETPROPS_ABI_HPP
#define FENV_WORKER_NETPROPS_ABI_HPP

#include <cstddef>
#include <cstdint>

namespace fenv::worker::netprops_abi {

static_assert(sizeof(void *) == 8,
              "the netprops ABI below is the MSVC x64 layout only");

// ---------------------------------------------------------------------------
// Singleton container (contract §12.2, VERIFIED)
//
//   page(k)     = fs + 0x38 + 0x10 + 0x90*k   k = 0..31
//   page+0x00   u16   n            entries read by the enumerator
//   page+0x08   void** entries     array of 16-byte records
//   entry+0x00  u32   hash/key     not read by the enumerator
//   entry+0x08  void* serializer   CFlattenedSerializer*
//   page+0x10   u32   capacity
//   page+0x14   u32   capacity flags
//   page+0x18   CUtlSymbolTable (per page)
//   page+0x78   SRWLOCK (per page)
// ---------------------------------------------------------------------------

inline constexpr std::uintptr_t kContainerOffset = 0x38; // fs+0x38
inline constexpr std::uintptr_t kPagesBaseOffset = 0x48; // page 0 == fs+0x48
inline constexpr std::uintptr_t kPageStride = 0x90;
inline constexpr std::uintptr_t kPageCount = 32;
inline constexpr std::uintptr_t kPageCountOffset = 0x00;   // u16
inline constexpr std::uintptr_t kPageEntriesOffset = 0x08; // void**
inline constexpr std::uintptr_t kPageLockOffset = 0x78;    // SRWLOCK
inline constexpr std::uintptr_t kEntryStride = 0x10;
inline constexpr std::uintptr_t kEntrySerializerOffset = 0x08;

// Contract span: fs+0x48 .. fs+0x1248.
inline constexpr std::uintptr_t kPagesEndOffset =
    kPagesBaseOffset + kPageStride * kPageCount;

// ---------------------------------------------------------------------------
// CFlattenedSerializer (contract §4, VERIFIED offsets)
//
// One object per inserted serializer. Permutations are separate objects
// chained through `+0x20` and are not necessarily set members (§12.6).
// ---------------------------------------------------------------------------

inline constexpr std::uintptr_t kSerializerNameOffset = 0x00;       // char*
inline constexpr std::uintptr_t kSerializerNextOffset = 0x20;       // self*
inline constexpr std::uintptr_t kSerializerFieldCountOffset = 0x28; // int32
inline constexpr std::uintptr_t kSerializerFieldsOffset = 0x30;     // record*
inline constexpr std::uintptr_t kSerializerGroupListOffset = 0x48;  // u16*
inline constexpr std::uintptr_t kSerializerGroupTableOffset = 0x60; // u32*
inline constexpr std::uintptr_t kSerializerSendNodeNamesOffset =
    0xA8;                                                         // char***
inline constexpr std::uintptr_t kSerializerVersionOffset = 0x220; // int32
inline constexpr std::uintptr_t kSerializerScratchOffset = 0x224; // int32
inline constexpr std::uintptr_t kSerializerFlagsOffset = 0x229;   // u8

// ---------------------------------------------------------------------------
// FlattenedSerializerField_t — stride 46 (0x2E), VERIFIED (§5)
//
// The engine record is naturally aligned (the pointer at +0x18 follows four
// padding bytes at +0x14) but indexed with a hard 46-byte stride. The shadow
// struct below keeps the natural member offsets and therefore has a larger
// `sizeof`; only the first 46 bytes are ever copied out of engine memory
// (`kFieldRecordStride`). The six bytes at +0x20 are never read by any
// decompiled consumer; they are kept as opaque padding so the following
// members land on their proven offsets, and the collector never touches them.
// ---------------------------------------------------------------------------

inline constexpr std::uintptr_t kFieldRecordStride = 46;

struct FieldRecord {
  std::uintptr_t m_pFieldSerializer;   // 0x00 per-field serializer object
  std::uintptr_t m_pChildSerializer;   // 0x08 child CFlattenedSerializer*
  std::int32_t m_nPolymorphicCount;    // 0x10
  std::uint32_t m_alignmentPadding14;  // 0x14 implied x64 alignment (unread)
  std::uintptr_t m_pPolymorphic;       // 0x18 16-byte {serializer*, u32}
  std::uint8_t m_unverified20[6];      // 0x20 UNRESOLVED, never read
  std::uint16_t m_nPriorityFlags;      // 0x26 bits 0..6 priority
  std::uint16_t m_nStorageOffset;      // 0x28 byte offset in group storage
  std::uint8_t m_nSendNodeIndex;       // 0x2A index into serializer+0xA8
  std::uint8_t m_nChangeCallbackSlots; // 0x2B shared callback bit slots
  std::uint8_t m_nUserGroupIndex;      // 0x2C 0 = no group
  std::uint8_t m_nGroupBucketIndex;    // 0x2D +0x120/+0x128 record bucket
};

// ---------------------------------------------------------------------------
// Per-field serializer object (contract §6; control flow VERIFIED, names
// INFERRED). `+0x00` is a codegen type id when `+0x80` is empty.
// ---------------------------------------------------------------------------

inline constexpr std::uintptr_t kFieldSerializerShortNameOffset = 0x08; // char*
inline constexpr std::uintptr_t kFieldSerializerMemberOffset = 0x20;    // u16
inline constexpr std::uintptr_t kFieldSerializerPriorityOffset = 0x26;  // u16
inline constexpr std::uintptr_t kFieldSerializerSendProxyOffset = 0x28; // void*
inline constexpr std::uintptr_t kFieldSerializerEncoderOffset = 0x38;   // void*
inline constexpr std::uintptr_t kFieldSerializerVariantBaseOffset =
    0x40; // void*
inline constexpr std::uintptr_t kFieldSerializerOffsetDeltaOffset =
    0x4C; // int32
inline constexpr std::uintptr_t kFieldSerializerSerializerNameFnOffset = 0x58;
inline constexpr std::uintptr_t kFieldSerializerSubObjectOffset = 0x60;
inline constexpr std::uintptr_t kFieldSerializerCallbacksOffset =
    0x68; // CUtlVector
inline constexpr std::uintptr_t kFieldSerializerNameSizeOffset =
    0x80;                                                             // u32 len
inline constexpr std::uintptr_t kFieldSerializerNamePtrOffset = 0x88; // char*
inline constexpr std::uintptr_t kFieldSerializerTypeSizeOffset =
    0x90;                                                             // u32 len
inline constexpr std::uintptr_t kFieldSerializerTypePtrOffset = 0x98; // char*
inline constexpr std::uintptr_t kFieldSerializerTypeFallbackOffset = 0xB0;
inline constexpr std::uintptr_t kFieldSerializerVariantIndexOffset = 0xC9; // u8
inline constexpr std::uintptr_t kFieldSerializerCallbackSlotOffset = 0xCA; // u8
inline constexpr std::uintptr_t kFieldSerializerFlagsOffset = 0xD0;        // u8

// `ChangeCallback_t` — 48 bytes (contract §6.1).
inline constexpr std::uintptr_t kChangeCallbackStride = 48;
inline constexpr std::uintptr_t kChangeCallbackNameOffset = 0x10; // char*
inline constexpr std::uintptr_t kChangeCallbackTagOffset = 0x18;  // u32

// CUtlVector header shape used by the callback vector.
inline constexpr std::uintptr_t kVectorCountOffset = 0x00; // int32
inline constexpr std::uintptr_t kVectorDataOffset = 0x08;  // void*

// Encoder object: first qword is a vtable (contract §8.1). Slot `+0x10` is
// documented as the name getter and slot `+0x18` as the packed range probe
// (`low 12 bits` = bit count, `>>12` = encode_flags).
//
// NEITHER SLOT IS CALLED by this worker. The argument/return shape is INFERRED
// in the contract, and a mis-shaped virtual call is not a read: if the callee
// takes a hidden sret/out pointer in rcx, passing the encoder object as `this`
// makes the engine write into its own memory. The first live dump resolved 0
// of 470,843 encoder pointers through this path, so the collector reports the
// slice as unavailable (`encoder_unavailable` / `bitcount_unavailable`) and the
// IR keeps `encoder=""`, `bit_count=0`, `encode_flags=0`. Re-enabling requires
// the exact signature from IDA (contract §8.1 open item) plus a live proof.
inline constexpr std::uintptr_t kEncoderNameSlot = 0x10;  // documented, unused
inline constexpr std::uintptr_t kEncoderRangeSlot = 0x18; // documented, unused

// Field flags in the per-field serializer object (`+0xD0`).
inline constexpr std::uint8_t kFieldFlagSkipRecurse = 0x01;
inline constexpr std::uint8_t kFieldFlagFake = 0x04;
inline constexpr std::uint8_t kFieldFlagSignedEnum = 0x10;
inline constexpr std::uint8_t kFieldFlagPolymorphic = 0x40;
inline constexpr std::uint8_t kFieldFlagDynamicPointer = 0x80;

// Priority is the low seven bits of `fieldSerializer+0x26` (§7).
inline constexpr std::uint16_t kPriorityMask = 0x7F;
inline constexpr std::uint16_t kPriorityDefault = 0x40;

// `encode_flags` occupancy of the packed probe result.
inline constexpr std::int32_t kBitCountMask = 0x0FFF;
inline constexpr std::int32_t kEncodeFlagsShift = 12;
inline constexpr std::int32_t kEncodeFlagsMask = 0xFFFFF;
inline constexpr std::int32_t kMaxBitCount = 0x40;
inline constexpr std::int32_t kFullWidthBitCount = 32;

// ---------------------------------------------------------------------------
// Compile-time contract assertions
// ---------------------------------------------------------------------------

static_assert(kContainerOffset + 0x10 == kPagesBaseOffset);
static_assert(kPagesEndOffset == 0x1248);

static_assert(sizeof(FieldRecord) >= kFieldRecordStride);
static_assert(offsetof(FieldRecord, m_pFieldSerializer) == 0x00);
static_assert(offsetof(FieldRecord, m_pChildSerializer) == 0x08);
static_assert(offsetof(FieldRecord, m_nPolymorphicCount) == 0x10);
static_assert(offsetof(FieldRecord, m_pPolymorphic) == 0x18);
static_assert(offsetof(FieldRecord, m_unverified20) == 0x20);
static_assert(offsetof(FieldRecord, m_nPriorityFlags) == 0x26);
static_assert(offsetof(FieldRecord, m_nStorageOffset) == 0x28);
static_assert(offsetof(FieldRecord, m_nSendNodeIndex) == 0x2A);
static_assert(offsetof(FieldRecord, m_nChangeCallbackSlots) == 0x2B);
static_assert(offsetof(FieldRecord, m_nUserGroupIndex) == 0x2C);
static_assert(offsetof(FieldRecord, m_nGroupBucketIndex) == 0x2D);
static_assert(offsetof(FieldRecord, m_nGroupBucketIndex) + 1 ==
              kFieldRecordStride);

static_assert(kChangeCallbackNameOffset + sizeof(std::uintptr_t) <=
              kChangeCallbackStride);
static_assert(kChangeCallbackTagOffset + sizeof(std::uint32_t) <=
              kChangeCallbackStride);

} // namespace fenv::worker::netprops_abi

#endif // FENV_WORKER_NETPROPS_ABI_HPP
