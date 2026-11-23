// `wire_ids.gen.hpp` — wire message-ID registry from FileDescriptorProto blobs.
//
// The blobs are the serialized descriptors the engine compiles into
// `engine2` (one `FileDescriptorProto` per `.proto` file: `netmessages.proto`,
// `network_connection.proto`, `networkbasetypes.proto`, ...). This file parses
// the protobuf binary format directly — a minimal varint/LEN reader covering
// exactly the fields below — so no protobuf runtime, no game process and no
// address is ever involved:
//
//   FileDescriptorProto: 1 `name`, 5 `enum_type`
//   EnumDescriptorProto:  1 `name`, 2 `value`
//   EnumValueDescriptorProto: 1 `name`, 2 `number` (int32, zigzag-free;
//     negatives arrive as 10-byte varints and are sign-extended)
//
// Only the CLC/NET/SVC message-ID enums are emitted; everything else is
// skipped and counted. Storage offsets and RVAs cannot appear here: the input
// has no addresses in the first place.

#include "fentanyl/codegen/emit_wire_ids.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "fentanyl/codegen/emit_domain.hpp" // EscapeCppString
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

using Blob = WireBlob;

// --- Minimal protobuf wire reader (no exceptions, bounds-checked) ---

struct Cursor {
  const char *ptr = nullptr;
  std::size_t left = 0;
  bool failed = false;
};

bool ReadByte(Cursor &cursor, std::uint8_t &out) {
  if (cursor.left == 0) {
    cursor.failed = true;
    return false;
  }
  out = static_cast<std::uint8_t>(*cursor.ptr);
  ++cursor.ptr;
  --cursor.left;
  return true;
}

// Reads an unsigned varint (up to 64 bits). Fails on truncation or overflow.
bool ReadVarint(Cursor &cursor, std::uint64_t &out) {
  out = 0;
  for (int shift = 0; shift < 64; shift += 7) {
    std::uint8_t byte = 0;
    if (!ReadByte(cursor, byte)) {
      return false;
    }
    if (shift == 63 && byte > 1) {
      cursor.failed = true; // would overflow 64 bits
      return false;
    }
    out |= static_cast<std::uint64_t>(byte & 0x7Fu)
           << static_cast<unsigned>(shift);
    if ((byte & 0x80u) == 0) {
      return true;
    }
  }
  cursor.failed = true; // unterminated (>10 bytes)
  return false;
}

bool SkipField(Cursor &cursor, std::uint32_t wire_type) {
  switch (wire_type) {
  case 0: { // varint
    std::uint64_t ignored = 0;
    return ReadVarint(cursor, ignored);
  }
  case 1: // 64-bit
    if (cursor.left < 8) {
      cursor.failed = true;
      return false;
    }
    cursor.ptr += 8;
    cursor.left -= 8;
    return true;
  case 2: { // length-delimited
    std::uint64_t length = 0;
    if (!ReadVarint(cursor, length) || length > cursor.left) {
      cursor.failed = true;
      return false;
    }
    const auto skip = static_cast<std::size_t>(length);
    cursor.ptr += skip;
    cursor.left -= skip;
    return true;
  }
  case 5: // 32-bit
    if (cursor.left < 4) {
      cursor.failed = true;
      return false;
    }
    cursor.ptr += 4;
    cursor.left -= 4;
    return true;
  default:
    cursor.failed = true; // groups (3/4) are not used by descriptor protos
    return false;
  }
}

struct EnumValueProto {
  std::string name;
  std::int32_t number = 0;
  bool has_name = false;
  bool has_number = false;
};

struct EnumProto {
  std::string name;
  std::vector<EnumValueProto> values;
};

bool ParseEnumValue(const char *data, std::size_t size, EnumValueProto &out,
                    std::string &error) {
  Cursor cursor{data, size, false};
  while (cursor.left != 0) {
    std::uint64_t tag = 0;
    if (!ReadVarint(cursor, tag)) {
      error = "wire: truncated EnumValueDescriptorProto tag";
      return false;
    }
    const auto field = static_cast<std::uint32_t>(tag >> 3);
    const auto wire_type = static_cast<std::uint32_t>(tag & 7u);
    if (field == 1 && wire_type == 2) {
      std::uint64_t length = 0;
      if (!ReadVarint(cursor, length) || length > cursor.left) {
        error = "wire: truncated enum value name";
        return false;
      }
      const auto take = static_cast<std::size_t>(length);
      out.name.assign(cursor.ptr, take);
      cursor.ptr += take;
      cursor.left -= take;
      out.has_name = true;
    } else if (field == 2 && wire_type == 0) {
      std::uint64_t raw = 0;
      if (!ReadVarint(cursor, raw)) {
        error = "wire: truncated enum value number";
        return false;
      }
      // int32 on the wire: a negative number arrives as a 10-byte varint.
      out.number = static_cast<std::int32_t>(raw & 0xFFFFFFFFull);
      out.has_number = true;
    } else if (!SkipField(cursor, wire_type)) {
      error = "wire: cannot skip EnumValueDescriptorProto field";
      return false;
    }
  }
  return !cursor.failed;
}

bool ParseEnum(const char *data, std::size_t size, EnumProto &out,
               std::string &error) {
  Cursor cursor{data, size, false};
  while (cursor.left != 0) {
    std::uint64_t tag = 0;
    if (!ReadVarint(cursor, tag)) {
      error = "wire: truncated EnumDescriptorProto tag";
      return false;
    }
    const auto field = static_cast<std::uint32_t>(tag >> 3);
    const auto wire_type = static_cast<std::uint32_t>(tag & 7u);
    if (field == 1 && wire_type == 2) {
      std::uint64_t length = 0;
      if (!ReadVarint(cursor, length) || length > cursor.left) {
        error = "wire: truncated enum type name";
        return false;
      }
      const auto take = static_cast<std::size_t>(length);
      out.name.assign(cursor.ptr, take);
      cursor.ptr += take;
      cursor.left -= take;
    } else if (field == 2 && wire_type == 2) {
      std::uint64_t length = 0;
      if (!ReadVarint(cursor, length) || length > cursor.left) {
        error = "wire: truncated enum value entry";
        return false;
      }
      const auto take = static_cast<std::size_t>(length);
      EnumValueProto value;
      if (!ParseEnumValue(cursor.ptr, take, value, error)) {
        return false;
      }
      out.values.push_back(std::move(value));
      cursor.ptr += take;
      cursor.left -= take;
    } else if (!SkipField(cursor, wire_type)) {
      error = "wire: cannot skip EnumDescriptorProto field";
      return false;
    }
  }
  return !cursor.failed;
}

struct FileProto {
  std::string name;
  std::vector<EnumProto> enums;
};

bool ParseFile(const char *data, std::size_t size, FileProto &out,
               std::string &error) {
  Cursor cursor{data, size, false};
  while (cursor.left != 0) {
    std::uint64_t tag = 0;
    if (!ReadVarint(cursor, tag)) {
      error = "wire: truncated FileDescriptorProto tag";
      return false;
    }
    const auto field = static_cast<std::uint32_t>(tag >> 3);
    const auto wire_type = static_cast<std::uint32_t>(tag & 7u);
    if (field == 1 && wire_type == 2) {
      std::uint64_t length = 0;
      if (!ReadVarint(cursor, length) || length > cursor.left) {
        error = "wire: truncated file name";
        return false;
      }
      const auto take = static_cast<std::size_t>(length);
      out.name.assign(cursor.ptr, take);
      cursor.ptr += take;
      cursor.left -= take;
    } else if (field == 5 && wire_type == 2) {
      std::uint64_t length = 0;
      if (!ReadVarint(cursor, length) || length > cursor.left) {
        error = "wire: truncated enum_type entry";
        return false;
      }
      const auto take = static_cast<std::size_t>(length);
      EnumProto entry;
      if (!ParseEnum(cursor.ptr, take, entry, error)) {
        return false;
      }
      out.enums.push_back(std::move(entry));
      cursor.ptr += take;
      cursor.left -= take;
    } else if (!SkipField(cursor, wire_type)) {
      error = "wire: cannot skip FileDescriptorProto field";
      return false;
    }
  }
  return !cursor.failed;
}

// --- Domain classification (ranges only; CLC/NET names are UNVERIFIED) ---

enum class Domain : std::uint8_t {
  Unknown,
  Clc,
  Net,
  Svc,
  SvcLowFreq,
  Bidir,
  DotaCm,
  BaseClient,
  ClientUi,
  DotaUm,
  DotaGc,
};

Domain ClassifyDomain(const std::string &enum_name) {
  if (enum_name == kWireClcEnum) {
    return Domain::Clc;
  }
  if (enum_name == kWireNetEnum) {
    return Domain::Net;
  }
  if (enum_name == kWireSvcEnum) {
    return Domain::Svc;
  }
  if (enum_name == kWireSvcLowFreqEnum) {
    return Domain::SvcLowFreq;
  }
  if (enum_name == kWireBidirEnum) {
    return Domain::Bidir;
  }
  if (enum_name == kWireDotaCmEnum) {
    return Domain::DotaCm;
  }
  if (enum_name == kWireBaseClientEnum) {
    return Domain::BaseClient;
  }
  if (enum_name == kWireClientUiEnum) {
    return Domain::ClientUi;
  }
  if (enum_name == kWireDotaUmEnum) {
    return Domain::DotaUm;
  }
  if (enum_name == kWireDotaGcEnum) {
    return Domain::DotaGc;
  }
  return Domain::Unknown;
}

bool IdInRange(Domain domain, std::int32_t id) {
  switch (domain) {
  case Domain::Clc:
    return id >= kWireClcIdMin && id <= kWireClcIdMax;
  case Domain::Net:
    return id >= kWireNetIdMin && id <= kWireNetIdMax;
  case Domain::Svc:
    return id >= kWireSvcIdMin && id <= kWireSvcIdMax;
  case Domain::SvcLowFreq:
    return id >= kWireSvcLowFreqIdMin && id <= kWireSvcLowFreqIdMax;
  case Domain::Bidir:
    return id >= kWireBidirIdMin && id <= kWireBidirIdMax;
  case Domain::DotaCm:
    return id >= kWireDotaCmIdMin && id <= kWireDotaCmIdMax;
  case Domain::BaseClient:
    return id >= kWireBaseClientIdMin && id <= kWireBaseClientIdMax;
  case Domain::ClientUi:
    return id >= kWireClientUiIdMin && id <= kWireClientUiIdMax;
  case Domain::DotaUm:
    return id >= kWireDotaUmIdMin && id <= kWireDotaUmIdMax;
  case Domain::DotaGc:
    return id >= kWireDotaGcIdMin && id <= kWireDotaGcIdMax;
  case Domain::Unknown:
    return false;
  }
  return false;
}

// Registry order: (domain_hash, id) first so the generated binary search is
// valid, then every emitted field as a tie-break so the order is total and
// exact duplicates sit adjacent before they are dropped.
bool RowLess(const WireIdRow &lhs, const WireIdRow &rhs) noexcept {
  return std::tie(lhs.domain_hash, lhs.id, lhs.domain, lhs.name, lhs.source) <
         std::tie(rhs.domain_hash, rhs.id, rhs.domain, rhs.name, rhs.source);
}

bool SameRow(const WireIdRow &lhs, const WireIdRow &rhs) noexcept {
  return lhs.domain_hash == rhs.domain_hash && lhs.id == rhs.id &&
         lhs.name_hash == rhs.name_hash && lhs.domain == rhs.domain &&
         lhs.name == rhs.name;
}

bool KeyLess(const WireIdRow &row, std::uint32_t domain_hash,
             std::int32_t id) noexcept {
  return row.domain_hash < domain_hash ||
         (row.domain_hash == domain_hash && row.id < id);
}

void Append(std::string &out, std::string_view text) { out.append(text); }

void AppendCppString(std::string &out, const std::string &value) {
  out.push_back('"');
  out += EscapeCppString(value);
  out.push_back('"');
}

std::string Hex8(std::uint32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "0x%08x", value);
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string Decimal(std::int32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%d", value);
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string Decimal(std::uint32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%u", value);
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string Decimal(std::uint64_t value) {
  char buffer[24] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%llu",
                                    static_cast<unsigned long long>(value));
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

void Bump(std::map<std::string, std::uint64_t> &counts, const char *key) {
  ++counts[key];
}

} // namespace

bool BuildWireIdTables(const std::vector<WireBlob> &blobs, WireIdTables &tables,
                       std::string &error) {
  error.clear();
  tables = WireIdTables{};
  std::vector<WireIdRow> rows;

  // Conflict tracking across blobs: the same (domain, name) with two ids, or
  // the same (domain, id) with two names, is drift — fail closed.
  std::map<std::pair<std::string, std::string>,
           std::pair<std::int32_t, std::string>>
      by_name;
  std::map<std::pair<std::string, std::int32_t>,
           std::pair<std::string, std::string>>
      by_id;

  for (const WireBlob &blob : blobs) {
    FileProto file;
    if (!ParseFile(blob.bytes.data(), blob.bytes.size(), file, error)) {
      error = blob.source + ": " + error;
      return false;
    }
    for (const EnumProto &entry : file.enums) {
      const Domain domain = ClassifyDomain(entry.name);
      if (domain == Domain::Unknown) {
        tables.skips["wire_id_domain_skipped"] +=
            static_cast<std::uint64_t>(entry.values.size());
        continue;
      }
      for (const EnumValueProto &value : entry.values) {
        if (!value.has_name || value.name.empty()) {
          Bump(tables.skips, "wire_id_empty_name");
          continue;
        }
        if (!value.has_number) {
          Bump(tables.skips, "wire_id_missing_number");
          continue;
        }
        const std::pair<std::string, std::string> name_key{entry.name,
                                                           value.name};
        const auto name_it = by_name.find(name_key);
        if (name_it != by_name.end() && name_it->second.first != value.number) {
          error = blob.source + ": wire id drift: " + entry.name + "." +
                  value.name + " was " + Decimal(name_it->second.first) + " (" +
                  name_it->second.second + "), now " + Decimal(value.number);
          return false;
        }
        const std::pair<std::string, std::int32_t> id_key{entry.name,
                                                          value.number};
        const auto id_it = by_id.find(id_key);
        if (id_it != by_id.end() && id_it->second.first != value.name) {
          error = blob.source + ": wire id drift: " + entry.name + " id " +
                  Decimal(value.number) + " was '" + id_it->second.first +
                  "' (" + id_it->second.second + "), now '" + value.name + "'";
          return false;
        }
        by_name.emplace(name_key, std::make_pair(value.number, blob.source));
        by_id.emplace(id_key, std::make_pair(value.name, blob.source));

        WireIdRow row;
        row.domain = entry.name;
        row.name = value.name;
        row.id = value.number;
        row.domain_hash = Fnv1a32(row.domain);
        row.name_hash = Fnv1a32(row.name);
        row.source = blob.source;
        rows.push_back(std::move(row));
      }
    }
  }

  std::sort(rows.begin(), rows.end(), RowLess);
  std::vector<WireIdRow> unique;
  unique.reserve(rows.size());
  std::uint64_t duplicates = 0;
  for (WireIdRow &row : rows) {
    // Source labels differ per blob but are not part of the identity: the
    // same id parsed from two blobs is one row.
    if (!unique.empty() && SameRow(unique.back(), row)) {
      ++duplicates;
      continue;
    }
    unique.push_back(std::move(row));
  }
  tables.rows = std::move(unique);

  std::set<std::string> domains;
  for (const WireIdRow &row : tables.rows) {
    domains.insert(row.domain);
  }
  tables.counts["wire_id_rows"] =
      static_cast<std::uint64_t>(tables.rows.size());
  tables.counts["wire_id_domains"] = static_cast<std::uint64_t>(domains.size());
  for (const WireIdRow &row : tables.rows) {
    if (row.domain == kWireClcEnum) {
      Bump(tables.counts, "wire_id_clc");
    } else if (row.domain == kWireNetEnum) {
      Bump(tables.counts, "wire_id_net");
    } else if (row.domain == kWireSvcEnum) {
      Bump(tables.counts, "wire_id_svc");
    } else if (row.domain == kWireSvcLowFreqEnum) {
      Bump(tables.counts, "wire_id_svc_lowfreq");
    } else if (row.domain == kWireBidirEnum) {
      Bump(tables.counts, "wire_id_bidir");
    } else if (row.domain == kWireDotaCmEnum) {
      Bump(tables.counts, "wire_id_dota_cm");
    } else if (row.domain == kWireBaseClientEnum) {
      Bump(tables.counts, "wire_id_base_client");
    } else if (row.domain == kWireClientUiEnum) {
      Bump(tables.counts, "wire_id_client_ui");
    } else if (row.domain == kWireDotaUmEnum) {
      Bump(tables.counts, "wire_id_dota_um");
    } else if (row.domain == kWireDotaGcEnum) {
      Bump(tables.counts, "wire_id_dota_gc");
    }
  }
  if (duplicates != 0) {
    tables.counts["wire_id_duplicate_rows"] = duplicates;
  }
  return true;
}

bool ValidateWireIdTables(const WireIdTables &tables, std::string &error) {
  error.clear();
  if (tables.rows.empty()) {
    error = "wire id registry is empty";
    return false;
  }

  bool saw_svc_server_info = false;
  bool saw_svc_flattened = false;
  bool saw_svc_class_info = false;

  std::map<std::uint32_t, std::string> domain_names;
  std::map<std::pair<std::uint32_t, std::uint32_t>, std::string> value_names;
  std::map<std::pair<std::uint32_t, std::int32_t>, std::string> value_ids;
  for (std::size_t index = 0; index < tables.rows.size(); ++index) {
    const WireIdRow &row = tables.rows[index];
    const std::string label = "row " + std::to_string(index) + " (" +
                              (row.domain.empty() ? "?" : row.domain) + "." +
                              (row.name.empty() ? "?" : row.name) + ")";
    if (row.domain.empty() || row.name.empty()) {
      error = label + ": domain/name must be non-empty";
      return false;
    }
    if (row.domain_hash != Fnv1a32(row.domain)) {
      error = label + ": domain_hash is not FNV-1a 32(domain)";
      return false;
    }
    if (row.name_hash != Fnv1a32(row.name)) {
      error = label + ": name_hash is not FNV-1a 32(name)";
      return false;
    }
    Domain domain = Domain::Unknown;
    if (row.domain == kWireClcEnum) {
      domain = Domain::Clc;
    } else if (row.domain == kWireNetEnum) {
      domain = Domain::Net;
    } else if (row.domain == kWireSvcEnum) {
      domain = Domain::Svc;
    } else if (row.domain == kWireSvcLowFreqEnum) {
      domain = Domain::SvcLowFreq;
    } else if (row.domain == kWireBidirEnum) {
      domain = Domain::Bidir;
    } else if (row.domain == kWireDotaCmEnum) {
      domain = Domain::DotaCm;
    } else if (row.domain == kWireBaseClientEnum) {
      domain = Domain::BaseClient;
    } else if (row.domain == kWireClientUiEnum) {
      domain = Domain::ClientUi;
    } else if (row.domain == kWireDotaUmEnum) {
      domain = Domain::DotaUm;
    } else if (row.domain == kWireDotaGcEnum) {
      domain = Domain::DotaGc;
    } else {
      error = label + ": unknown wire domain '" + row.domain + "'";
      return false;
    }
    if (!IdInRange(domain, row.id)) {
      error = label + ": id " + Decimal(row.id) +
              " is outside the pinned range for " + row.domain;
      return false;
    }
    if (index != 0 && RowLess(row, tables.rows[index - 1])) {
      error = label + ": rows must be sorted by (domain_hash, id)";
      return false;
    }
    if (index != 0 && SameRow(row, tables.rows[index - 1])) {
      error = label + ": duplicate row";
      return false;
    }

    const auto domain_it = domain_names.emplace(row.domain_hash, row.domain);
    if (!domain_it.second && domain_it.first->second != row.domain) {
      error = label + ": domain_hash collision between '" +
              domain_it.first->second + "' and '" + row.domain + "'";
      return false;
    }
    const auto name_key = std::make_pair(row.domain_hash, row.name_hash);
    const auto name_it = value_names.emplace(name_key, row.name);
    if (!name_it.second && name_it.first->second != row.name) {
      error = label + ": name_hash collision between '" +
              name_it.first->second + "' and '" + row.name + "'";
      return false;
    }
    const auto id_key = std::make_pair(row.domain_hash, row.id);
    const auto id_it = value_ids.emplace(id_key, row.name);
    if (!id_it.second && id_it.first->second != row.name) {
      error = label + ": id collision in " + row.domain + ": id " +
              Decimal(row.id) + " is both '" + id_it.first->second + "' and '" +
              row.name + "'";
      return false;
    }

    if (row.domain == kWireSvcEnum) {
      if (row.name == "svc_ServerInfo") {
        saw_svc_server_info = row.id == kWireSvcServerInfo;
        if (!saw_svc_server_info) {
          error = label + ": svc_ServerInfo must be id 40 (VERIFIED §2.7)";
          return false;
        }
      } else if (row.name == "svc_FlattenedSerializer") {
        saw_svc_flattened = row.id == kWireSvcFlattenedSerializer;
        if (!saw_svc_flattened) {
          error =
              label + ": svc_FlattenedSerializer must be id 41 (VERIFIED §2.7)";
          return false;
        }
      } else if (row.name == "svc_ClassInfo") {
        saw_svc_class_info = row.id == kWireSvcClassInfo;
        if (!saw_svc_class_info) {
          error = label + ": svc_ClassInfo must be id 42 (VERIFIED §2.7)";
          return false;
        }
      }
    }
  }

  // The SVC pins apply when an SVC enum was captured at all: a capture that
  // saw SVC_Messages but lost one of the three pinned members is drift, not a
  // partial capture.
  bool saw_svc = false;
  for (const WireIdRow &row : tables.rows) {
    if (row.domain == kWireSvcEnum) {
      saw_svc = true;
      break;
    }
  }
  if (saw_svc &&
      (!saw_svc_server_info || !saw_svc_flattened || !saw_svc_class_info)) {
    error = "wire id registry: SVC_Messages is missing a VERIFIED pin "
            "(svc_ServerInfo=40, svc_FlattenedSerializer=41, "
            "svc_ClassInfo=42)";
    return false;
  }
  return true;
}

bool RenderWireIds(const WireIdTables &tables, std::string &out,
                   std::string &error) {
  error.clear();
  out.clear();
  if (tables.rows.empty()) {
    error = "refusing to render an empty wire id registry";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0 : it->second;
  };

  Append(out,
         "// Auto-generated by fenv-codegen --emit netprops (C++20, no "
         "Python).\n"
         "// Do not edit. Registry v2: engine2 wire message IDs.\n"
         "//\n"
         "// Source: FileDescriptorProto blobs from engine2 (.rdata, one "
         "message per\n"
         "// .proto file; see docs/ida_contracts/netprops_full.md section 2).\n"
         "// The blobs are parsed, never addressed: no RVA, no image base, no "
         "code\n"
         "// address enters this artifact. The flattened-serializer half of "
         "the same\n"
         "// run is acquired through "
         "CreateInterface(\"FlattenedSerializersVersion001\")\n"
         "// (netprops_full.md section 12.1), which is likewise RVA-free.\n"
         "//\n"
         "// Pinned ranges (measured from live FileDescriptorProto blobs):\n"
         "// CLC 20-37, NET 0-15, SVC 40-79, SVC-LF 600, Bidir 16-19,\n"
         "// DotaCM 301-835, BaseClient 280-300, ClientUI 0-2, DotaUM "
         "464-638,\n"
         "// DotaGC 7000-9130. SVC member names are VERIFIED (section "
         "2.7):\n"
         "// svc_ServerInfo=40, svc_FlattenedSerializer=41, "
         "// svc_ClassInfo=42.\n"
         "// Every other domain's member names are UNVERIFIED (observed "
         "live); they are\n"
         "// range-checked, never name-pinned.\n"
         "//\n"
         "// Rows: ");
  Append(out, Decimal(count_of("wire_id_rows")));
  Append(out, " | domains: ");
  Append(out, Decimal(count_of("wire_id_domains")));
  Append(out, " | CLC: ");
  Append(out, Decimal(count_of("wire_id_clc")));
  Append(out, " | NET: ");
  Append(out, Decimal(count_of("wire_id_net")));
  Append(out, " | SVC: ");
  Append(out, Decimal(count_of("wire_id_svc")));
  Append(out, " | SVC-LF: ");
  Append(out, Decimal(count_of("wire_id_svc_lowfreq")));
  Append(out, " | Bidir: ");
  Append(out, Decimal(count_of("wire_id_bidir")));
  Append(out, " | DotaCM: ");
  Append(out, Decimal(count_of("wire_id_dota_cm")));
  Append(out, " | BaseClient: ");
  Append(out, Decimal(count_of("wire_id_base_client")));
  Append(out, " | ClientUI: ");
  Append(out, Decimal(count_of("wire_id_client_ui")));
  Append(out, " | DotaUM: ");
  Append(out, Decimal(count_of("wire_id_dota_um")));
  Append(out, " | DotaGC: ");
  Append(out, Decimal(count_of("wire_id_dota_gc")));
  Append(out, "\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::wire {\n"
              "\n"
              "inline constexpr std::uint32_t kWireIdRegistryVersion = ");
  Append(out, Decimal(kWireIdRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kWireMsgSpecCount = ");
  Append(out, Decimal(count_of("wire_id_rows")));
  Append(out, "u;\ninline constexpr std::size_t kWireDomainCount = ");
  Append(out, Decimal(count_of("wire_id_domains")));
  Append(
      out,
      "u;\n"
      "\n"
      "// FNV-1a 32 over UTF-8 bytes: the project hash (dota::Hash32), same\n"
      "// algorithm as tools/schema_manifest.py:fnv1a_32.\n"
      "constexpr std::uint32_t Fnv1a32(const char* text) noexcept {\n"
      "    if (text == nullptr) {\n"
      "        return 0u;\n"
      "    }\n"
      "    std::uint32_t hash = 2166136261u;\n"
      "    for (const char* cursor = text; *cursor != '\\0'; ++cursor) {\n"
      "        hash ^= static_cast<std::uint32_t>(\n"
      "            static_cast<std::uint8_t>(*cursor));\n"
      "        hash *= 16777619u;\n"
      "    }\n"
      "    return hash;\n"
      "}\n"
      "\n"
      "constexpr std::size_t WireStrLen(const char* text) noexcept {\n"
      "    std::size_t length = 0;\n"
      "    if (text != nullptr) {\n"
      "        while (text[length] != '\\0') {\n"
      "            ++length;\n"
      "        }\n"
      "    }\n"
      "    return length;\n"
      "}\n"
      "\n"
      "constexpr bool WireStrEq(const char* lhs, const char* rhs) noexcept "
      "{\n"
      "    if (lhs == nullptr || rhs == nullptr) {\n"
      "        return lhs == rhs;\n"
      "    }\n"
      "    std::size_t at = 0;\n"
      "    while (lhs[at] != '\\0' && rhs[at] != '\\0') {\n"
      "        if (lhs[at] != rhs[at]) {\n"
      "            return false;\n"
      "        }\n"
      "        ++at;\n"
      "    }\n"
      "    return lhs[at] == rhs[at];\n"
      "}\n"
      "\n"
      "struct WireMsgSpec {\n"
      "    std::uint32_t domain_hash;\n"
      "    std::uint32_t name_hash;\n"
      "    std::int32_t id;\n"
      "    const char* domain;\n"
      "    const char* name;\n"
      "};\n"
      "\n"
      "inline constexpr WireMsgSpec kWireMsgSpecs[] = {\n");

  for (const WireIdRow &row : tables.rows) {
    Append(out, "    // ");
    Append(out, row.domain);
    Append(out, " / ");
    Append(out, row.name);
    Append(out, " = ");
    Append(out, Decimal(row.id));
    Append(out, "\n    {");
    Append(out, Hex8(row.domain_hash));
    Append(out, "u, ");
    Append(out, Hex8(row.name_hash));
    Append(out, "u, ");
    Append(out, Decimal(row.id));
    Append(out, ",\n     ");
    AppendCppString(out, row.domain);
    Append(out, ",\n     ");
    AppendCppString(out, row.name);
    Append(out, "},\n");
  }

  Append(out, "};\n"
              "\n"
              "inline constexpr std::size_t kWireMsgSpecTableCount =\n"
              "    sizeof(kWireMsgSpecs) / sizeof(kWireMsgSpecs[0]);\n"
              "static_assert(kWireMsgSpecTableCount == kWireMsgSpecCount,\n"
              "              \"wire ids: spec count drifted from the generated "
              "pin\");\n"
              "static_assert(kWireMsgSpecTableCount > 0u,\n"
              "              \"wire ids: empty spec table\");\n"
              "static_assert(kWireDomainCount > 0u,\n"
              "              \"wire ids: domain count must be positive\");\n"
              "\n");

  for (std::size_t index = 0; index < tables.rows.size(); ++index) {
    const WireIdRow &row = tables.rows[index];
    const std::string at = std::to_string(index);
    Append(out, "// ");
    Append(out, row.domain);
    Append(out, ".");
    Append(out, row.name);
    Append(out, "\nstatic_assert(kWireMsgSpecs[");
    Append(out, at);
    Append(out, "].domain_hash == Fnv1a32(kWireMsgSpecs[");
    Append(out, at);
    Append(out, "].domain),\n              \"wire ids ");
    Append(out, row.domain);
    Append(out,
           ": domain_hash != FNV(domain)\");\nstatic_assert(kWireMsgSpecs[");
    Append(out, at);
    Append(out, "].name_hash == Fnv1a32(kWireMsgSpecs[");
    Append(out, at);
    Append(out, "].name),\n              \"wire ids ");
    Append(out, row.domain);
    Append(out, ".");
    Append(out, row.name);
    Append(out, ": name_hash != FNV(name)\");\n");
  }

  Append(out,
         "\n"
         "constexpr bool WireMsgSameRow(const WireMsgSpec& lhs,\n"
         "                              const WireMsgSpec& rhs) noexcept {\n"
         "    return lhs.domain_hash == rhs.domain_hash && lhs.id == rhs.id "
         "&&\n"
         "           lhs.name_hash == rhs.name_hash &&\n"
         "           WireStrEq(lhs.domain, rhs.domain) &&\n"
         "           WireStrEq(lhs.name, rhs.name);\n"
         "}\n"
         "\n"
         "constexpr bool WireMsgRowsAreSorted() noexcept {\n"
         "    for (std::size_t i = 1; i < kWireMsgSpecCount; ++i) {\n"
         "        const WireMsgSpec& prev = kWireMsgSpecs[i - 1];\n"
         "        const WireMsgSpec& row = kWireMsgSpecs[i];\n"
         "        if (row.domain_hash < prev.domain_hash) {\n"
         "            return false;\n"
         "        }\n"
         "        if (row.domain_hash == prev.domain_hash &&\n"
         "            row.id < prev.id) {\n"
         "            return false;\n"
         "        }\n"
         "    }\n"
         "    return true;\n"
         "}\n"
         "static_assert(WireMsgRowsAreSorted(),\n"
         "              \"wire ids: rows must be sorted by (domain_hash, "
         "id)\");\n"
         "\n"
         "constexpr bool WireMsgRowsAreDistinct() noexcept {\n"
         "    for (std::size_t i = 1; i < kWireMsgSpecCount; ++i) {\n"
         "        if (WireMsgSameRow(kWireMsgSpecs[i - 1], kWireMsgSpecs[i])) "
         "{\n"
         "            return false;\n"
         "        }\n"
         "    }\n"
         "    return true;\n"
         "}\n"
         "static_assert(WireMsgRowsAreDistinct(),\n"
         "              \"wire ids: duplicate row (same emitted fields)\");\n"
         "\n"
         "constexpr bool WireMsgKeyLess(const WireMsgSpec& row,\n"
         "                              std::uint32_t domain_hash,\n"
         "                              std::int32_t id) noexcept {\n"
         "    return row.domain_hash < domain_hash ||\n"
         "           (row.domain_hash == domain_hash && row.id < id);\n"
         "}\n"
         "\n"
         "// First row for the key: ids are unique per domain, so at most one "
         "row\n"
         "// matches.\n"
         "constexpr const WireMsgSpec* FindWireId(\n"
         "    std::uint32_t domain_hash, std::int32_t id) noexcept {\n"
         "    std::size_t low = 0;\n"
         "    std::size_t high = kWireMsgSpecCount;\n"
         "    while (low < high) {\n"
         "        const std::size_t mid = low + (high - low) / 2;\n"
         "        if (WireMsgKeyLess(kWireMsgSpecs[mid], domain_hash, id)) {\n"
         "            low = mid + 1;\n"
         "        } else {\n"
         "            high = mid;\n"
         "        }\n"
         "    }\n"
         "    if (low < kWireMsgSpecCount &&\n"
         "        kWireMsgSpecs[low].domain_hash == domain_hash &&\n"
         "        kWireMsgSpecs[low].id == id) {\n"
         "        return &kWireMsgSpecs[low];\n"
         "    }\n"
         "    return nullptr;\n"
         "}\n"
         "\n"
         "constexpr const WireMsgSpec* FindWireIdByName(\n"
         "    std::uint32_t domain_hash, std::uint32_t name_hash) noexcept {\n"
         "    for (std::size_t i = 0; i < kWireMsgSpecCount; ++i) {\n"
         "        if (kWireMsgSpecs[i].domain_hash == domain_hash &&\n"
         "            kWireMsgSpecs[i].name_hash == name_hash) {\n"
         "            return &kWireMsgSpecs[i];\n"
         "        }\n"
         "    }\n"
         "    return nullptr;\n"
         "}\n"
         "\n"
         "}  // namespace dota::wire\n");
  return true;
}

bool WriteWireIdsArtifact(const WireIdTables &tables,
                          const std::filesystem::path &out_dir,
                          std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderWireIds(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kWireIdsArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const WireIdRow *FindWireId(const WireIdTables &tables,
                            std::uint32_t domain_hash,
                            std::int32_t id) noexcept {
  std::size_t low = 0;
  std::size_t high = tables.rows.size();
  while (low < high) {
    const std::size_t mid = low + (high - low) / 2;
    if (KeyLess(tables.rows[mid], domain_hash, id)) {
      low = mid + 1;
    } else {
      high = mid;
    }
  }
  if (low < tables.rows.size() && tables.rows[low].domain_hash == domain_hash &&
      tables.rows[low].id == id) {
    return &tables.rows[low];
  }
  return nullptr;
}

const WireIdRow *FindWireIdByName(const WireIdTables &tables,
                                  std::uint32_t domain_hash,
                                  std::uint32_t name_hash) noexcept {
  for (const WireIdRow &row : tables.rows) {
    if (row.domain_hash == domain_hash && row.name_hash == name_hash) {
      return &row;
    }
  }
  return nullptr;
}

bool LoadWireBlobs(const std::filesystem::path &dir,
                   std::vector<WireBlob> &blobs, std::string &error) {
  error.clear();
  blobs.clear();
  if (!PathIsDirectory(dir)) {
    return true; // absent input: the caller reports SKIP, not an error
  }
  std::error_code code;
  std::vector<std::filesystem::path> files;
  for (const auto &entry : std::filesystem::directory_iterator(dir, code)) {
    if (code) {
      error = "wire: cannot list " + PathForLog(dir);
      return false;
    }
    if (!entry.is_regular_file(code) || code) {
      continue;
    }
    const std::string ext = entry.path().extension().generic_string();
    if (ext != ".bin" && ext != ".fdpb") {
      continue;
    }
    files.push_back(entry.path());
  }
  if (code) {
    error = "wire: cannot list " + PathForLog(dir);
    return false;
  }
  std::sort(files.begin(), files.end());
  for (const auto &file : files) {
    WireBlob blob;
    blob.source = file.filename().generic_string();
    if (!ReadFileBytes(file, blob.bytes, error)) {
      error = "wire: cannot read " + PathForLog(file) + ": " + error;
      return false;
    }
    if (blob.bytes.empty()) {
      error = "wire: refusing empty blob " + PathForLog(file);
      return false;
    }
    blobs.push_back(std::move(blob));
  }
  return true;
}

} // namespace fentanyl::codegen
