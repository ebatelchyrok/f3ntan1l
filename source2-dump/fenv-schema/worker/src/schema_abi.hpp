/**
 * fenv-schema worker — verified schemasystem.dll ABI
 *
 * Single source of truth for every engine offset the worker dereferences. The
 * values are transcribed from `docs/ida_contracts/schema_abi_full.md`, which
 * was produced from one IDA database:
 *
 *   schemasystem.dll (win64, image base 0x180000000)
 *   sha256 ff7f00c3a911ca8f1e40f9e6dde756258f5e5996533301fe746db1637882777d
 *   build "source2_dota_rel_2019_win64"
 *
 * There is exactly one `SchemaClassInfoData_t` layout in that module (§4.4), so
 * the worker has no layout probing and no second (legacy) offset table. Each
 * struct below mirrors a record and every member offset is pinned with an
 * `offsetof` assertion, so a stray edit cannot silently desynchronise the
 * offsets from the declaration.
 *
 * Confidence (kept per member, see the contract):
 *   VERIFIED   — read by at least one decompiled consumer in the module;
 *   INFERRED   — follows from a verified write/size formula, role
 * reconstructed; UNVERIFIED — no reader/writer observed. Such members are named
 * accordingly and are never read by the worker.
 */
#pragma once
#ifndef FENV_WORKER_SCHEMA_ABI_HPP
#define FENV_WORKER_SCHEMA_ABI_HPP

#include <cstddef>
#include <cstdint>

namespace fenv::worker::schema_abi {

static_assert(sizeof(void *) == 8,
              "the schema ABI below is the MSVC x64 layout only");

// ---------------------------------------------------------------------------
// SchemaClassInfoData_t — one layout, sizeof 0x70 (INFERRED: the static-binding
// calculator 0x180029B50 adds the constant 112 for the header)
// ---------------------------------------------------------------------------

struct ClassInfoData;

struct MetadataEntryData {
  const char *m_pszName;  // 0x00 VERIFIED (0x18002C520)
  const char *m_pszValue; // 0x08 VERIFIED (0x18002C520)
};

struct ClassFieldData {
  const char *m_pszName;          // 0x00 VERIFIED (0x18002B4A0)
  void *m_pType;                  // 0x08 VERIFIED (0x18002B540), CSchemaType*
  std::int32_t m_nOffset;         // 0x10 VERIFIED (0x18002B480)
  std::uint16_t m_nMetadataCount; // 0x14 VERIFIED (0x180029B50)
  MetadataEntryData *m_pMetadata; // 0x18 VERIFIED (0x18000E5A0)
};

struct BaseClassData {
  std::int32_t m_nOffset; // 0x00 VERIFIED (0x18002B5C0)
  void *m_pClassInfo;     // 0x08 VERIFIED (0x18002B5C0)
};

struct ClassInfoData {
  void *m_pCanonical;                    // 0x00 VERIFIED (0x180029D20)
  const char *m_pszName;                 // 0x08 VERIFIED (0x18000FC00)
  const char *m_pszProject;              // 0x10 VERIFIED (0x180029D20)
  std::uint64_t m_NameSymbol;            // 0x18 VERIFIED (0x180029D20)
  std::int32_t m_nSize;                  // 0x20 VERIFIED (0x18002A100)
  std::uint16_t m_nFieldCount;           // 0x24 VERIFIED (0x180029B50)
  std::uint16_t m_nStaticMetadataCount;  // 0x26 VERIFIED (0x180029B20)
  std::uint8_t m_nAlign;                 // 0x28 VERIFIED (0x18002A100)
  std::uint8_t m_nBaseClassCount;        // 0x29 VERIFIED (0x18000FC00)
  std::uint16_t m_nBaseClassDepth;       // 0x2A VERIFIED write (0x180029D20)
  std::uint16_t m_nBaseClassChainLength; // 0x2C VERIFIED write; role INFERRED
  std::uint16_t m_nUnverified2E;         // 0x2E UNVERIFIED
  ClassFieldData *m_pFields;             // 0x30 VERIFIED (0x180029B50)
  BaseClassData *m_pBaseClasses;         // 0x38 VERIFIED (0x18000FC00)
  void *m_pUnverifiedStaticFields;       // 0x40 UNVERIFIED (historically
                                         // m_pStaticFields)
  MetadataEntryData *m_pStaticMetadata;  // 0x48 VERIFIED (0x180029B20)
  void *m_pTypeScope;                    // 0x50 VERIFIED (0x180029D20)
  void *m_pDeclaredType;                 // 0x58 VERIFIED (0x180029D20)
  std::uint32_t m_nFlags;                // 0x60 VERIFIED (0x18000E5A0)
  void (*m_pFinalize)(int action, ClassInfoData *self, void *context); // 0x68
};

// ---------------------------------------------------------------------------
// SchemaEnumInfoData_t — sizeof 0x50 (INFERRED: the binding-size calculator
// 0x1800297C0 adds 80 for the header). Members past +0x38 are UNVERIFIED.
// ---------------------------------------------------------------------------

struct EnumeratorInfoData {
  const char *m_pszName;          // 0x00 VERIFIED (0x18000B870)
  std::int64_t m_nValue;          // 0x08 VERIFIED (0x18000B870)
  std::uint16_t m_nMetadataCount; // 0x10 VERIFIED (0x1800297C0)
  MetadataEntryData *m_pMetadata; // 0x18 INFERRED (parallel to ClassFieldData)
};

struct EnumInfoData {
  void *m_pCanonical;                   // 0x00 VERIFIED (0x180029840)
  const char *m_pszName;                // 0x08 VERIFIED (0x18000FF90)
  const char *m_pszProject;             // 0x10 VERIFIED (0x180029840)
  std::uint8_t m_nSize;                 // 0x18 VERIFIED (0x18002C1D0)
  std::uint8_t m_nAlign;                // 0x19 VERIFIED (0x18002C1D0)
  std::uint16_t m_nFlags;               // 0x1A VERIFIED (0x18002A7D0)
  std::uint16_t m_nEnumeratorCount;     // 0x1C VERIFIED (0x18000B870)
  std::uint16_t m_nStaticMetadataCount; // 0x1E VERIFIED (0x180029790)
  EnumeratorInfoData *m_pEnumerators;   // 0x20 VERIFIED (0x18000B870)
  void *m_pUnverifiedEnumeratorSide;    // 0x28 UNVERIFIED (uint16[] side array)
  MetadataEntryData *m_pStaticMetadata; // 0x30 VERIFIED (0x180029790)
};

// ---------------------------------------------------------------------------
// CUtlTSHash — class/enum binding container (contract §7)
// ---------------------------------------------------------------------------

struct HashNode {
  std::uint32_t m_nHash; // 0x00 VERIFIED (0x180018920)
  HashNode *m_pNext;     // 0x08 VERIFIED (0x180018920)
  void *m_pValue;        // 0x10 VERIFIED, -> ClassInfoData/EnumInfoData
};

struct HashBucket {
  void *m_pLock;                 // 0x00 VERIFIED (CThreadSpinRWLock)
  HashNode *m_pFirst;            // 0x08 VERIFIED (committed head)
  HashNode *m_pFirstUncommitted; // 0x10 VERIFIED (walked chain head)
};

// ---------------------------------------------------------------------------
// Constants
// ---------------------------------------------------------------------------

// CSchemaSystemTypeScope (sizeof 0x3640 = op->vtable[12] allocation size).
inline constexpr std::uintptr_t kTypeScopeSize = 0x3640;
inline constexpr std::uintptr_t kTypeScopeNameOffset = 0x08;       // char[256]
inline constexpr std::uintptr_t kTypeScopeClassHashOffset = 0x560; // CUtlTSHash
// The enum CUtlTSHash is a second container after the class one. Its exact
// offset moves between builds (cs2-dumper documents 0x1DD0, the class hash's
// bucket array ends at +0x1DE0), so the walker probes this candidate list and
// accepts the container that yields the most validated enum bindings. The first
// live dump proved the hardcoded 0x1DD0 wrong: it resolved 7 enums for
// client.dll where the static dump has 119.
inline constexpr std::uintptr_t kTypeScopeEnumHashOffset =
    0x1DD0; // candidate 0
inline constexpr std::uintptr_t kEnumHashCandidates[] = {
    0x1DD0, 0x1DD8, 0x1DE0, 0x1DE8, 0x1DF0, 0x1DF8, 0x1E00, 0x1E08,
    0x1E10, 0x1E18, 0x1E20, 0x1E28, 0x1E30, 0x1E38, 0x1E40, 0x1E48,
    0x1E50, 0x0BE8, 0x0BF0, 0x0BF8, 0x0C00, 0x0C08, 0x0C10,
};
// Fallback scan window used only when every candidate yields nothing.
inline constexpr std::uintptr_t kEnumHashScanFirst = 0x1D00;
inline constexpr std::uintptr_t kEnumHashScanLast = 0x2800;

// Both hash containers have identical geometry: a CUtlMemoryPoolBase header,
// 256 buckets at +0x60 (stride 24), then a dirty byte at +0x1860.
inline constexpr std::uintptr_t kHashSpan =
    kTypeScopeEnumHashOffset - kTypeScopeClassHashOffset;
inline constexpr std::uintptr_t kHashElementCountOffset = 0x0C; // int32
inline constexpr std::uintptr_t kHashBucketsOffset = 0x60;
inline constexpr std::uintptr_t kHashBucketCount = 256;
inline constexpr std::uintptr_t kHashBucketStride = 0x18;
inline constexpr std::uintptr_t kHashBucketFirstOffset = 0x08; // committed head
inline constexpr std::uintptr_t kHashBucketChainHeadOffset =
    0x10; // m_pFirstUncommitted: walked chain head
// Pool free/uncommitted chain heads (the node's +0x00 doubles as the link).
inline constexpr std::uintptr_t kHashFreeListOffsetV2 = 0x20;
inline constexpr std::uintptr_t kHashFreeListOffsetV1 = 0x18;
inline constexpr std::uintptr_t kHashFreeListOffsetAlt = 0x28;
inline constexpr std::uintptr_t kHashNodeStride = 0x18;
inline constexpr std::uintptr_t kHashNodeHashOffset = 0x00;
inline constexpr std::uintptr_t kHashNodeNextOffset = 0x08;
inline constexpr std::uintptr_t kHashNodeValueOffset = 0x10;

// SchemaClassInfoData_t members.
inline constexpr std::uintptr_t kClassInfoCanonicalOffset = 0x00;
inline constexpr std::uintptr_t kClassInfoNameOffset = 0x08;
inline constexpr std::uintptr_t kClassInfoProjectOffset = 0x10;
inline constexpr std::uintptr_t kClassInfoSizeOffset = 0x20;
inline constexpr std::uintptr_t kClassInfoFieldCountOffset = 0x24;
inline constexpr std::uintptr_t kClassInfoStaticMetadataCountOffset = 0x26;
inline constexpr std::uintptr_t kClassInfoAlignOffset = 0x28;
inline constexpr std::uintptr_t kClassInfoBaseClassCountOffset = 0x29;
inline constexpr std::uintptr_t kClassInfoFieldsOffset = 0x30;
inline constexpr std::uintptr_t kClassInfoBaseClassesOffset = 0x38;
inline constexpr std::uintptr_t kClassInfoStaticMetadataOffset = 0x48;
inline constexpr std::uintptr_t kClassInfoTypeScopeOffset = 0x50;
inline constexpr std::uintptr_t kClassInfoDeclaredTypeOffset = 0x58;
inline constexpr std::uintptr_t kClassInfoFlagsOffset = 0x60;

// SchemaClassFieldData_t (stride 0x20).
inline constexpr std::uintptr_t kClassFieldStride = 0x20;
inline constexpr std::uintptr_t kClassFieldNameOffset = 0x00;
inline constexpr std::uintptr_t kClassFieldTypeOffset = 0x08;
inline constexpr std::uintptr_t kClassFieldOffsetOffset = 0x10;
inline constexpr std::uintptr_t kClassFieldMetadataCountOffset = 0x14;
inline constexpr std::uintptr_t kClassFieldMetadataOffset = 0x18;

// SchemaClassBaseClassData_t (stride 0x10).
inline constexpr std::uintptr_t kBaseClassStride = 0x10;
inline constexpr std::uintptr_t kBaseClassOffsetOffset = 0x00;
inline constexpr std::uintptr_t kBaseClassInfoOffset = 0x08;

// SchemaMetadataEntryData_t (stride 0x10, name/value).
inline constexpr std::uintptr_t kMetadataEntryStride = 0x10;
inline constexpr std::uintptr_t kMetadataEntryNameOffset = 0x00;

// SchemaEnumInfoData_t.
inline constexpr std::uintptr_t kEnumInfoSize = 0x50;
inline constexpr std::uintptr_t kEnumInfoNameOffset = 0x08;
inline constexpr std::uintptr_t kEnumInfoByteSizeOffset = 0x18;
inline constexpr std::uintptr_t kEnumInfoEnumeratorCountOffset = 0x1C;
inline constexpr std::uintptr_t kEnumInfoStaticMetadataCountOffset = 0x1E;
inline constexpr std::uintptr_t kEnumInfoEnumeratorsOffset = 0x20;
inline constexpr std::uintptr_t kEnumInfoStaticMetadataOffset = 0x30;

// SchemaEnumeratorInfoData_t (stride 0x20).
inline constexpr std::uintptr_t kEnumeratorStride = 0x20;
inline constexpr std::uintptr_t kEnumeratorNameOffset = 0x00;
inline constexpr std::uintptr_t kEnumeratorValueOffset = 0x08;

// CSchemaType base (contract §8): name handle, type scope, category bytes.
inline constexpr std::uintptr_t kSchemaTypeNameOffset = 0x08;
inline constexpr std::uintptr_t kSchemaTypeTypeScopeOffset = 0x10;

// Vtables actually called, with the verified slot count of each class.
inline constexpr std::size_t kSchemaSystemVtableSlots = 40;
inline constexpr std::size_t kSchemaSystemFindTypeScopeSlot = 13;
inline constexpr std::size_t kTypeScopeVtableSlots = 35;
inline constexpr std::size_t kTypeScopeFindDeclaredClassSlot = 2;
inline constexpr std::size_t kSchemaTypeVtableSlots = 17;
inline constexpr std::size_t kSchemaTypeGetSizesSlot = 3;

// ---------------------------------------------------------------------------
// Compile-time contract assertions
// ---------------------------------------------------------------------------

// Record sizes and strides.
static_assert(sizeof(ClassInfoData) == 0x70);
static_assert(sizeof(ClassFieldData) == kClassFieldStride);
static_assert(sizeof(BaseClassData) == kBaseClassStride);
static_assert(sizeof(MetadataEntryData) == kMetadataEntryStride);
static_assert(sizeof(EnumeratorInfoData) == kEnumeratorStride);
static_assert(sizeof(EnumInfoData) <= kEnumInfoSize);
static_assert(sizeof(HashNode) == kHashNodeStride);
static_assert(sizeof(HashBucket) == kHashBucketStride);

// SchemaClassInfoData_t — every member at its verified offset.
static_assert(offsetof(ClassInfoData, m_pCanonical) == 0x00);
static_assert(offsetof(ClassInfoData, m_pszName) == kClassInfoNameOffset);
static_assert(offsetof(ClassInfoData, m_pszProject) == kClassInfoProjectOffset);
static_assert(offsetof(ClassInfoData, m_NameSymbol) == 0x18);
static_assert(offsetof(ClassInfoData, m_nSize) == kClassInfoSizeOffset);
static_assert(offsetof(ClassInfoData, m_nFieldCount) ==
              kClassInfoFieldCountOffset);
static_assert(offsetof(ClassInfoData, m_nStaticMetadataCount) ==
              kClassInfoStaticMetadataCountOffset);
static_assert(offsetof(ClassInfoData, m_nAlign) == kClassInfoAlignOffset);
static_assert(offsetof(ClassInfoData, m_nBaseClassCount) ==
              kClassInfoBaseClassCountOffset);
static_assert(offsetof(ClassInfoData, m_nBaseClassDepth) == 0x2A);
static_assert(offsetof(ClassInfoData, m_nBaseClassChainLength) == 0x2C);
static_assert(offsetof(ClassInfoData, m_nUnverified2E) == 0x2E);
static_assert(offsetof(ClassInfoData, m_pFields) == kClassInfoFieldsOffset);
static_assert(offsetof(ClassInfoData, m_pBaseClasses) ==
              kClassInfoBaseClassesOffset);
static_assert(offsetof(ClassInfoData, m_pUnverifiedStaticFields) == 0x40);
static_assert(offsetof(ClassInfoData, m_pStaticMetadata) ==
              kClassInfoStaticMetadataOffset);
static_assert(offsetof(ClassInfoData, m_pTypeScope) ==
              kClassInfoTypeScopeOffset);
static_assert(offsetof(ClassInfoData, m_pDeclaredType) ==
              kClassInfoDeclaredTypeOffset);
static_assert(offsetof(ClassInfoData, m_nFlags) == kClassInfoFlagsOffset);
static_assert(offsetof(ClassInfoData, m_pFinalize) == 0x68);

// The packed header members must not overlap or leave a gap.
static_assert(kClassInfoSizeOffset + 4 == kClassInfoFieldCountOffset);
static_assert(kClassInfoFieldCountOffset + 2 ==
              kClassInfoStaticMetadataCountOffset);
static_assert(kClassInfoStaticMetadataCountOffset + 2 == kClassInfoAlignOffset);
static_assert(kClassInfoAlignOffset + 1 == kClassInfoBaseClassCountOffset);

// SchemaClassFieldData_t.
static_assert(offsetof(ClassFieldData, m_pszName) == kClassFieldNameOffset);
static_assert(offsetof(ClassFieldData, m_pType) == kClassFieldTypeOffset);
static_assert(offsetof(ClassFieldData, m_nOffset) == kClassFieldOffsetOffset);
static_assert(offsetof(ClassFieldData, m_nMetadataCount) ==
              kClassFieldMetadataCountOffset);
static_assert(offsetof(ClassFieldData, m_pMetadata) ==
              kClassFieldMetadataOffset);

// SchemaClassBaseClassData_t.
static_assert(offsetof(BaseClassData, m_nOffset) == kBaseClassOffsetOffset);
static_assert(offsetof(BaseClassData, m_pClassInfo) == kBaseClassInfoOffset);

// SchemaEnumInfoData_t.
static_assert(offsetof(EnumInfoData, m_pCanonical) == 0x00);
static_assert(offsetof(EnumInfoData, m_pszName) == kEnumInfoNameOffset);
static_assert(offsetof(EnumInfoData, m_nSize) == kEnumInfoByteSizeOffset);
static_assert(offsetof(EnumInfoData, m_nEnumeratorCount) ==
              kEnumInfoEnumeratorCountOffset);
static_assert(offsetof(EnumInfoData, m_nStaticMetadataCount) ==
              kEnumInfoStaticMetadataCountOffset);
static_assert(offsetof(EnumInfoData, m_pEnumerators) ==
              kEnumInfoEnumeratorsOffset);
static_assert(offsetof(EnumInfoData, m_pStaticMetadata) ==
              kEnumInfoStaticMetadataOffset);

// SchemaEnumeratorInfoData_t.
static_assert(offsetof(EnumeratorInfoData, m_pszName) == kEnumeratorNameOffset);
static_assert(offsetof(EnumeratorInfoData, m_nValue) == kEnumeratorValueOffset);
static_assert(offsetof(EnumeratorInfoData, m_pMetadata) == 0x18);

// CUtlTSHash geometry: buckets start at +0x60 and end before the span.
static_assert(kHashBucketsOffset + kHashBucketCount * kHashBucketStride ==
              0x1860);
static_assert(kHashBucketsOffset < kHashSpan);
static_assert(kHashElementCountOffset + sizeof(std::int32_t) <=
              kHashBucketsOffset);
static_assert(kTypeScopeClassHashOffset + kHashSpan ==
              kTypeScopeEnumHashOffset);
static_assert(kTypeScopeEnumHashOffset + kHashSpan == kTypeScopeSize);

// The slots the walker calls must exist in the verified vtables.
static_assert(kSchemaSystemFindTypeScopeSlot < kSchemaSystemVtableSlots);
static_assert(kTypeScopeFindDeclaredClassSlot < kTypeScopeVtableSlots);
static_assert(kSchemaTypeGetSizesSlot < kSchemaTypeVtableSlots);
static_assert(kSchemaTypeVtableSlots == 17);

} // namespace fenv::worker::schema_abi

#endif // FENV_WORKER_SCHEMA_ABI_HPP
