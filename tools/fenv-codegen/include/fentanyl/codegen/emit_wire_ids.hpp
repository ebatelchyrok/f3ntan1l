#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_WIRE_IDS_HPP
#define FENTANYL_CODEGEN_EMIT_WIRE_IDS_HPP

// `--emit netprops` companion: `wire_ids.gen.hpp`.
//
// Input: raw `FileDescriptorProto` blobs (protobuf binary wire format) as found
// in `engine2` (`.rdata` stores one serialized descriptor per `.proto` file;
// see `docs/ida_contracts/netprops_full.md` §2). The blobs are *parsed*, never
// trusted by address: no RVA, no image-base math, no code address enters this
// translation unit. The flattened-serializer side of the same `--emit netprops`
// run is acquired through `CreateInterface("FlattenedSerializersVersion001")`
// by the project dumper, which is likewise RVA-free (§12.1); this file only
// covers the wire-ID half.
//
// Scope is the network message-ID enums the live wire capture pins down
// (measured from FileDescriptorProto blobs in the loaded engine images):
//   * `SVC_Messages`  — SVC ids 40-79 (VERIFIED §2.7 pins 40-42),
//   * `CLC_Messages`  — CLC ids 20-37,
//   * `NET_Messages`  — NET ids 0-15 (sparse: 2, 10, 14 unused),
//   * `Bidirectional_Messages` — ids 16-19,
//   * `EDotaClientMessages` — ids 301-835 (sparse),
//   * `EBaseClientMessages` — ids 280-300,
//   * `EClientUIEvent` — ids 0-2,
//   * `EDotaUserMessages` — ids 464-638,
//   * `EDOTAGCMsg` — ids 7000-9130 (sparse, GC range).
// Enum *names* inside those types are pinned only for SVC (`svc_ServerInfo` 40,
// `svc_FlattenedSerializer` 41, `svc_ClassInfo` 42 — VERIFIED §2.7). Every other
// domain's member names are UNVERIFIED (observed live, not doc-pinned), so they
// are range-checked but never name-pinned. Any other enum type in a blob is
// skipped and counted, never emitted.
//
// The registry is an identity table: `(domain, name, id)` plus FNV-1a 32
// hashes of the domain and name strings. No offsets, no RVAs, no addresses.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace fentanyl::codegen {

// Pinned wire-ID ranges (measured from live FileDescriptorProto blobs;
// the SVC 40-42 pins are VERIFIED netprops_full.md §2.7, the rest are
// live-observed ranges, never doc-pinned).
inline constexpr std::int32_t kWireClcIdMin = 20;
inline constexpr std::int32_t kWireClcIdMax = 37;
inline constexpr std::int32_t kWireNetIdMin = 0;
inline constexpr std::int32_t kWireNetIdMax = 15;
inline constexpr std::int32_t kWireSvcIdMin = 40;
inline constexpr std::int32_t kWireSvcIdMax = 79;
inline constexpr std::int32_t kWireSvcLowFreqIdMin = 600;
inline constexpr std::int32_t kWireSvcLowFreqIdMax = 600;
inline constexpr std::int32_t kWireBidirIdMin = 16;
inline constexpr std::int32_t kWireBidirIdMax = 19;
inline constexpr std::int32_t kWireDotaCmIdMin = 301;
inline constexpr std::int32_t kWireDotaCmIdMax = 835;
inline constexpr std::int32_t kWireBaseClientIdMin = 280;
inline constexpr std::int32_t kWireBaseClientIdMax = 300;
inline constexpr std::int32_t kWireClientUiIdMin = 0;
inline constexpr std::int32_t kWireClientUiIdMax = 2;
inline constexpr std::int32_t kWireDotaUmIdMin = 464;
inline constexpr std::int32_t kWireDotaUmIdMax = 638;
inline constexpr std::int32_t kWireDotaGcIdMin = 7000;
inline constexpr std::int32_t kWireDotaGcIdMax = 9130;

// VERIFIED (netprops_full.md §2.7): the SVC pins that must be present with
// exactly these numbers whenever an SVC_Messages enum is parsed.
inline constexpr std::int32_t kWireSvcServerInfo = 40;
inline constexpr std::int32_t kWireSvcFlattenedSerializer = 41;
inline constexpr std::int32_t kWireSvcClassInfo = 42;

inline constexpr char kWireSvcEnum[] = "SVC_Messages";
inline constexpr char kWireSvcLowFreqEnum[] = "SVC_Messages_LowFrequency";
inline constexpr char kWireClcEnum[] = "CLC_Messages";
inline constexpr char kWireNetEnum[] = "NET_Messages";
inline constexpr char kWireBidirEnum[] = "Bidirectional_Messages";
inline constexpr char kWireDotaCmEnum[] = "EDotaClientMessages";
inline constexpr char kWireBaseClientEnum[] = "EBaseClientMessages";
inline constexpr char kWireClientUiEnum[] = "EClientUIEvent";
inline constexpr char kWireDotaUmEnum[] = "EDotaUserMessages";
inline constexpr char kWireDotaGcEnum[] = "EDOTAGCMsg";

inline constexpr char kWireIdsArtifactName[] = "wire_ids.gen.hpp";

// `wire_ids.gen.hpp` contract version.
inline constexpr std::uint32_t kWireIdRegistryVersion = 2;

// One parsed wire message ID: `domain` is the enum type name
// (`SVC_Messages`, ...), `name` the enumerator spelling, `id` its number.
struct WireIdRow {
  std::string domain;
  std::string name;
  std::int32_t id = 0;
  std::uint32_t domain_hash = 0; // FNV-1a 32(domain)
  std::uint32_t name_hash = 0;   // FNV-1a 32(name)
  std::string source;            // blob label the row was parsed from
};

struct WireIdTables {
  // Sorted by (domain, id) then name: a total order, so duplicate rows are
  // adjacent before they are dropped.
  std::vector<WireIdRow> rows;
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
};

// One raw descriptor blob plus a human label used only for diagnostics.
struct WireBlob {
  std::string source;
  std::string bytes;
};

// Parses every blob as a serialized `FileDescriptorProto` and keeps only the
// CLC/NET/SVC message-ID enums. Malformed blobs make the build fail closed
// (false + error, no partial table). Returns false + error on any blob that
// is not a well-formed descriptor; unknown enum types and empty names are
// skipped and counted instead.
bool BuildWireIdTables(const std::vector<WireBlob> &blobs, WireIdTables &tables,
                       std::string &error);

// Every invariant the generated header asserts: non-empty rows, hashes
// recomputed from the strings, pinned SVC entries present with pinned numbers,
// every id inside its domain range, strict sort order, no duplicate row, and
// no FNV/name collision that would make a lookup ambiguous.
bool ValidateWireIdTables(const WireIdTables &tables, std::string &error);

bool RenderWireIds(const WireIdTables &tables, std::string &out,
                   std::string &error);

bool WriteWireIdsArtifact(const WireIdTables &tables,
                          const std::filesystem::path &out_dir,
                          std::size_t &bytes_written, std::string &error);

// Host mirrors of the generated lookups, used by --self-test.
const WireIdRow *FindWireId(const WireIdTables &tables,
                            std::uint32_t domain_hash,
                            std::int32_t id) noexcept;
const WireIdRow *FindWireIdByName(const WireIdTables &tables,
                                  std::uint32_t domain_hash,
                                  std::uint32_t name_hash) noexcept;

// Scans `<dir>` for raw descriptor blobs (`*.bin`, `*.fdpb`). An absent or
// empty directory is not an error: the caller reports SKIP. Files that cannot
// be read are an error (fail closed, never a silent partial table).
bool LoadWireBlobs(const std::filesystem::path &dir,
                   std::vector<WireBlob> &blobs, std::string &error);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_WIRE_IDS_HPP
