// `--emit map` -> map_data.gen.hpp.
//
// Port of tools/gen_map_data.py without Python at runtime: the ward
// suggestion zones, overview bounds and the default entity lump are read from
// the Dota 2 VPK bytes (or an extracted snapshot), validated, hashed and
// rendered into a COFF-safe constexpr header. The entity-record payload is
// probed honestly and never decoded, so rune / camp / waypoint / objective
// tables stay empty with a WARN and a probe comment.

#include "fentanyl/codegen/emit_map.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <ios>
#include <limits>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include "fentanyl/codegen/emit_ability_specials.hpp" // CppFloatLiteral
#include "fentanyl/codegen/kv.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

constexpr char kWardFile[] = "scripts/ward_locations.txt";
constexpr char kOverviewFile[] = "resource/overviews/dota.txt";
constexpr char kMapVpkName[] = "dota.vpk";
constexpr char kMainLump[] = "maps/dota/entities/default_ents.vents_c";

// Fragments observed in the readable entity-name region of default_ents.
// Presence evidence only: positions live in the undecodable payload.
constexpr std::string_view kLumpNameFragments[] = {
    "neutralcamp",
    "roshan_loca",
    "trigger_roshan_obstruction",
    "trigger_boss_attackable",
    "courier_no_vis",
    "bad_result_pos",
    "outpost",
    "xp_shrine",
    "shopkeeper",
    "world_layer",
    "secret",
    "stash",
    "skybox",
    "team_portal",
    "fountain_of_life",
    "aegis",
};

bool ReadU16(std::string_view data, std::size_t at, std::uint16_t &value) {
  if (at + 2 > data.size()) {
    return false;
  }
  value = static_cast<std::uint16_t>(
      static_cast<std::uint8_t>(data[at]) |
      (static_cast<std::uint16_t>(static_cast<std::uint8_t>(data[at + 1]))
       << 8));
  return true;
}

bool ReadU32(std::string_view data, std::size_t at, std::uint32_t &value) {
  if (at + 4 > data.size()) {
    return false;
  }
  value = static_cast<std::uint32_t>(static_cast<std::uint8_t>(data[at])) |
          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(data[at + 1]))
           << 8) |
          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(data[at + 2]))
           << 16) |
          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(data[at + 3]))
           << 24);
  return true;
}

bool ReadCString(std::string_view data, std::size_t &at, std::string &out) {
  const std::size_t end = data.find('\0', at);
  if (end == std::string_view::npos) {
    return false;
  }
  out.assign(data.substr(at, end - at));
  at = end + 1;
  return true;
}

std::string ZeroPadded(std::uint16_t value) {
  std::string text = std::to_string(value);
  while (text.size() < 3) {
    text.insert(text.begin(), '0');
  }
  return text;
}

struct VpkEntry {
  std::uint16_t archive = 0;
  std::uint32_t offset = 0;
  std::uint32_t length = 0;
  std::string preload;
};

// Parses the VPK directory tree. `tree_start` is 12 for v1 and 28 for v2.
bool ParseVpkTree(std::string_view data, std::size_t tree_start,
                  std::map<std::string, VpkEntry> &entries) {
  if (tree_start > data.size()) {
    return false;
  }
  std::size_t pos = tree_start;
  const std::size_t tree_end = data.size();
  while (pos < tree_end) {
    std::string ext;
    if (!ReadCString(data, pos, ext) || ext.empty()) {
      break;
    }
    while (pos < tree_end) {
      std::string path;
      if (!ReadCString(data, pos, path) || path.empty()) {
        break;
      }
      while (pos < tree_end) {
        std::string name;
        if (!ReadCString(data, pos, name) || name.empty()) {
          break;
        }
        std::uint32_t crc = 0;
        std::uint16_t preload_bytes = 0;
        std::uint16_t archive = 0;
        std::uint32_t offset = 0;
        std::uint32_t length = 0;
        std::uint16_t terminator = 0;
        if (!ReadU32(data, pos, crc) ||
            !ReadU16(data, pos + 4, preload_bytes) ||
            !ReadU16(data, pos + 6, archive) ||
            !ReadU32(data, pos + 8, offset) ||
            !ReadU32(data, pos + 12, length) ||
            !ReadU16(data, pos + 16, terminator)) {
          return false;
        }
        (void)crc;
        (void)terminator;
        pos += 18;
        VpkEntry entry;
        entry.archive = archive;
        entry.offset = offset;
        entry.length = length;
        if (preload_bytes > 0) {
          if (pos + preload_bytes > data.size()) {
            return false;
          }
          entry.preload.assign(data.substr(pos, preload_bytes));
          pos += preload_bytes;
        }
        entries[path + "/" + name + "." + ext] = std::move(entry);
      }
    }
  }
  return true;
}

bool ReadArchiveEntry(const fs::path &vpk_dir, std::string_view dir_data,
                      const VpkEntry &entry, std::string &out) {
  out = entry.preload;
  if (entry.archive == 0x7FFFu) {
    if (entry.offset > dir_data.size() ||
        entry.length > dir_data.size() - entry.offset) {
      return false;
    }
    out.append(dir_data.substr(entry.offset, entry.length));
    return true;
  }
  const fs::path shard =
      vpk_dir / ("pak01_" + ZeroPadded(entry.archive) + ".vpk");
  std::ifstream stream(shard, std::ios::binary);
  if (!stream) {
    return false;
  }
  stream.seekg(0, std::ios::end);
  const std::streamoff size = stream.tellg();
  if (size < 0 || static_cast<std::uint64_t>(entry.offset) >
                      static_cast<std::uint64_t>(size)) {
    return false;
  }
  const std::uint64_t available =
      static_cast<std::uint64_t>(size) - entry.offset;
  const std::size_t take = static_cast<std::size_t>(
      std::min<std::uint64_t>(entry.length, available));
  stream.seekg(static_cast<std::streamoff>(entry.offset));
  std::string bytes(take, '\0');
  if (take > 0) {
    stream.read(bytes.data(), static_cast<std::streamsize>(take));
    bytes.resize(static_cast<std::size_t>(stream.gcount()));
  }
  out += bytes;
  return true;
}

bool ReadEmbeddedEntry(std::string_view data, const VpkEntry &entry,
                       std::string &out) {
  out = entry.preload;
  if (entry.offset > data.size() || entry.length > data.size() - entry.offset) {
    return false;
  }
  out.append(data.substr(entry.offset, entry.length));
  return true;
}

// VPK header -> parsed tree. Returns false when the signature/version is not a
// supported VPK.
bool OpenVpk(std::string_view data, std::map<std::string, VpkEntry> &entries) {
  if (data.size() < 12) {
    return false;
  }
  std::uint32_t signature = 0;
  std::uint32_t version = 0;
  std::uint32_t tree_size = 0;
  if (!ReadU32(data, 0, signature) || !ReadU32(data, 4, version) ||
      !ReadU32(data, 8, tree_size)) {
    return false;
  }
  if (signature != 0x55AA1234u) {
    return false;
  }
  const std::size_t tree_start = 12 + (version == 2 ? 16 : 0);
  const std::size_t tree_end = std::min<std::size_t>(
      data.size(), tree_start + static_cast<std::size_t>(tree_size));
  return ParseVpkTree(data.substr(0, tree_end), tree_start, entries);
}

bool ParseDouble(std::string_view text, double &value) {
  if (text.empty()) {
    return false;
  }
  const char *begin = text.data();
  const char *end = begin + text.size();
  const auto result = std::from_chars(begin, end, value);
  return result.ec == std::errc() && result.ptr == end;
}

std::string Format3(double value) {
  char buffer[64] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%.3f", value);
  if (written <= 0 || static_cast<std::size_t>(written) >= sizeof(buffer)) {
    return "0.000";
  }
  return std::string(buffer, static_cast<std::size_t>(written));
}

// CPython round(value, 3): correctly rounded to three decimal digits with
// ties-to-even. Scaling + nearbyint matches for the coordinate magnitudes in
// ward_locations.txt (no binary exact half-way values at this scale).
double RoundToThree(double value) {
  if (!std::isfinite(value)) {
    return value;
  }
  const double scaled = value * 1000.0;
  if (!std::isfinite(scaled)) {
    return value;
  }
  double rounded = std::nearbyint(scaled) / 1000.0;
  if (rounded == 0.0) {
    rounded = 0.0; // normalize -0.0, Python dict keys treat it as 0.0
  }
  return rounded;
}

struct RoundedKey {
  double x = 0.0;
  double y = 0.0;
  bool operator<(const RoundedKey &other) const {
    if (x != other.x) {
      return x < other.x;
    }
    return y < other.y;
  }
};

std::string WardHashKey(double x, double y) {
  std::string key = "ward_spot:";
  key += Format3(RoundToThree(x));
  key += ":";
  key += Format3(RoundToThree(y));
  key += ":observer";
  return key;
}

double ParseOverviewBounds(std::string_view text,
                           std::vector<std::string> &warnings) {
  const std::size_t key = text.find("pos_x");
  if (key == std::string_view::npos) {
    warnings.push_back("overview pos_x unparsable, using fallback bounds");
    return kMapFallbackHalfExtent;
  }
  std::size_t at = key + 5;
  while (at < text.size() && (text[at] == ' ' || text[at] == '\t' ||
                              text[at] == '\r' || text[at] == '\n')) {
    ++at;
  }
  const std::size_t begin = at;
  if (at < text.size() && text[at] == '-') {
    ++at;
  }
  bool digits = false;
  while (at < text.size() && text[at] >= '0' && text[at] <= '9') {
    digits = true;
    ++at;
  }
  if (at < text.size() && text[at] == '.') {
    ++at;
    while (at < text.size() && text[at] >= '0' && text[at] <= '9') {
      digits = true;
      ++at;
    }
  }
  double half = 0.0;
  if (!digits || !ParseDouble(text.substr(begin, at - begin), half) ||
      !std::isfinite(half)) {
    warnings.push_back("overview pos_x unparsable, using fallback bounds");
    return kMapFallbackHalfExtent;
  }
  half = std::fabs(half);
  if (half <= 0.0) {
    warnings.push_back("overview pos_x unparsable, using fallback bounds");
    return kMapFallbackHalfExtent;
  }
  return half;
}

void ParseWardShapes(const KvBlock &root, std::vector<MapWardSpotRow> &out,
                     std::int64_t &skipped,
                     std::vector<std::string> &warnings) {
  const KvBlock *shapes = root.FindBlock("WARD_SUGGESTIONS");
  if (shapes != nullptr) {
    const KvBlock *nested = shapes->FindBlock("shapes");
    if (nested != nullptr) {
      shapes = nested;
    }
  }
  if (shapes == nullptr) {
    warnings.push_back("WARD_SUGGESTIONS/shapes section missing");
    return;
  }

  // Python sorts by (len(key), key) before parsing; keep the same order so
  // dedup and the collision check stay deterministic.
  std::vector<const std::pair<const std::string, KvEntry> *> ordered;
  ordered.reserve(shapes->items.size());
  for (const auto &item : shapes->items) {
    ordered.push_back(&item);
  }
  std::sort(ordered.begin(), ordered.end(),
            [](const std::pair<const std::string, KvEntry> *a,
               const std::pair<const std::string, KvEntry> *b) {
              if (a->first.size() != b->first.size()) {
                return a->first.size() < b->first.size();
              }
              return a->first < b->first;
            });

  for (const auto *item : ordered) {
    const KvEntry &entry = item->second;
    if (!entry.IsBlock()) {
      ++skipped;
      continue;
    }
    const KvBlock &node = *entry.child;
    const std::string *pos_x = node.FindScalar("pos_x");
    const std::string *pos_y = node.FindScalar("pos_y");
    if (pos_x == nullptr || pos_y == nullptr) {
      ++skipped;
      continue;
    }
    double x = 0.0;
    double y = 0.0;
    if (!ParseDouble(*pos_x, x) || !ParseDouble(*pos_y, y) ||
        !std::isfinite(x) || !std::isfinite(y)) {
      ++skipped;
      continue;
    }
    double size_x = 0.0;
    if (const std::string *value = node.FindScalar("size_x")) {
      if (!ParseDouble(*value, size_x) || !std::isfinite(size_x)) {
        ++skipped;
        continue;
      }
    }
    double type = 0.0;
    if (const std::string *value = node.FindScalar("type")) {
      if (!ParseDouble(*value, type) || !std::isfinite(type)) {
        ++skipped;
        continue;
      }
    }
    if (type != 0.0) {
      // Only observer-suggestion zones (type 0.0) have a verified meaning.
      // A non-zero code is reported, never guessed into the sentry column.
      ++skipped;
      char buffer[64] = {};
      std::snprintf(buffer, sizeof(buffer), "%g", type);
      warnings.push_back("ward shape " + item->first + ": unexpected type " +
                         buffer + ", skipped");
      continue;
    }
    MapWardSpotRow row;
    row.x = x;
    row.y = y;
    row.size_x = size_x;
    row.id = Fnv1a32(WardHashKey(x, y));
    out.push_back(row);
  }
}

std::string Hex32(std::uint32_t value) {
  char buffer[16] = {};
  std::snprintf(buffer, sizeof(buffer), "%08x", value);
  return std::string(buffer);
}

std::string HexBytes(std::string_view bytes) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string out;
  out.reserve(bytes.size() * 2);
  for (const char raw : bytes) {
    const auto value = static_cast<std::uint8_t>(raw);
    out.push_back(kHex[value >> 4]);
    out.push_back(kHex[value & 0x0F]);
  }
  return out;
}

double ByteEntropy(std::string_view bytes) {
  if (bytes.empty()) {
    return 0.0;
  }
  std::array<std::size_t, 256> histogram{};
  for (const char raw : bytes) {
    ++histogram[static_cast<std::uint8_t>(raw)];
  }
  const double total = static_cast<double>(bytes.size());
  double entropy = 0.0;
  for (const std::size_t count : histogram) {
    if (count == 0) {
      continue;
    }
    const double probability = static_cast<double>(count) / total;
    entropy -= probability * std::log2(probability);
  }
  return entropy;
}

MapProbeInfo ProbeVentsC(std::string_view blob) {
  MapProbeInfo info;
  info.lump_present = true;
  info.size = blob.size();
  if (blob.empty()) {
    info.conclusion = "empty blob";
    return info;
  }
  std::size_t at = blob.find("RED2");
  while (at != std::string_view::npos) {
    ++info.red2_blocks;
    at = blob.find("RED2", at + 1);
  }
  at = blob.find("3VK|");
  while (at != std::string_view::npos) {
    info.kv3_offsets.push_back(at);
    at = blob.find("3VK|", at + 1);
  }

  // Last binary-KV3 block is the entity lump payload. Layout: magic (4) +
  // 16-byte format GUID (last byte is the encoding version) + 8 u32 params.
  if (!info.kv3_offsets.empty()) {
    const std::size_t base = info.kv3_offsets.back();
    const std::string_view head =
        blob.substr(base, std::min<std::size_t>(64, blob.size() - base));
    info.entity_data = true;
    info.payload_offset = base;
    info.guid =
        head.size() >= 20 ? HexBytes(head.substr(4, 16)) : std::string();
    info.version_byte =
        head.size() >= 20
            ? static_cast<int>(static_cast<std::uint8_t>(head[19]))
            : -1;
    if (head.size() >= 52) {
      for (std::size_t i = 0; i < 8; ++i) {
        std::uint32_t value = 0;
        if (ReadU32(head, 20 + i * 4, value)) {
          info.params.push_back(value);
        }
      }
    }
    const std::size_t payload_start = base + 52;
    if (payload_start <= blob.size()) {
      const std::string_view payload = blob.substr(payload_start);
      info.payload_len = payload.size();
      info.payload_entropy = ByteEntropy(payload);
    }
  }

  for (const std::string_view fragment : kLumpNameFragments) {
    if (blob.find(fragment) != std::string_view::npos) {
      info.name_fragments.emplace_back(fragment);
    }
  }

  if (info.entity_data && info.payload_entropy > 7.5) {
    char buffer[256] = {};
    std::snprintf(buffer, sizeof(buffer),
                  "entity payload high-entropy (entropy %.3f bits/byte): "
                  "compressed or encrypted with unknown scheme; per-class "
                  "positions unavailable",
                  info.payload_entropy);
    info.conclusion = buffer;
  } else {
    info.conclusion = "entity payload not located";
  }
  return info;
}

std::string JoinParams(const std::vector<std::uint32_t> &params) {
  std::string text = "[";
  for (std::size_t i = 0; i < params.size(); ++i) {
    if (i != 0) {
      text += ", ";
    }
    text += std::to_string(params[i]);
  }
  text += "]";
  return text;
}

std::string JoinOffsets(const std::vector<std::size_t> &offsets) {
  std::string text;
  for (std::size_t i = 0; i < offsets.size(); ++i) {
    if (i != 0) {
      text += ",";
    }
    text += std::to_string(offsets[i]);
  }
  return text;
}

std::string JoinFragments(const std::vector<std::string> &fragments) {
  std::string text;
  for (std::size_t i = 0; i < fragments.size(); ++i) {
    if (i != 0) {
      text += ", ";
    }
    text += fragments[i];
  }
  return text;
}

fs::path ResolveVpkDir(const MapOptions &options, std::string &source) {
  if (!options.vpk_dir.empty()) {
    if (PathIsFile(options.vpk_dir / "pak01_dir.vpk")) {
      source = "vpk";
      return options.vpk_dir;
    }
    return {};
  }
  if (options.allow_env) {
    if (const char *raw = std::getenv("FENTANYL_VPK_DIR");
        raw != nullptr && raw[0] != '\0') {
      const fs::path candidate(raw);
      if (PathIsFile(candidate / "pak01_dir.vpk")) {
        source = "vpk";
        return candidate;
      }
    }
  }
  return {};
}

fs::path ResolveVpkCache(const MapOptions &options) {
  std::vector<fs::path> candidates;
  if (!options.vpk_cache.empty()) {
    candidates.push_back(options.vpk_cache);
  } else {
    if (options.allow_env) {
      if (const char *raw = std::getenv("FENTANYL_VPK_CACHE");
          raw != nullptr && raw[0] != '\0') {
        candidates.emplace_back(raw);
      }
    }
    if (!options.repo_root.empty()) {
      candidates.push_back(options.repo_root / "source2-dump" / "vpk");
    }
  }
  for (const fs::path &candidate : candidates) {
    if (PathIsDirectory(candidate) && PathIsFile(candidate / kWardFile)) {
      return candidate;
    }
  }
  return {};
}

bool LoadText(const fs::path &path, std::string &out) {
  std::string error;
  return ReadTextFileUtf8(path, out, error);
}

void LoadMapVpk(MapTables &tables, const fs::path &map_path) {
  if (map_path.empty() || !PathIsFile(map_path)) {
    tables.warnings.push_back("maps/dota.vpk not found, volume census skipped");
    tables.skips["map_vpk_missing"] += 1;
    return;
  }
  std::string data;
  std::string read_error;
  if (!ReadFileBytes(map_path, data, read_error)) {
    tables.warnings.push_back("cannot read maps/dota.vpk (" + read_error + ")");
    tables.skips["map_vpk_unreadable"] += 1;
    return;
  }
  std::map<std::string, VpkEntry> entries;
  if (!OpenVpk(data, entries)) {
    tables.warnings.push_back("cannot read maps/dota.vpk (bad VPK header)");
    tables.skips["map_vpk_unreadable"] += 1;
    return;
  }
  tables.map_vpk_present = true;

  for (const auto &[name, entry] : entries) {
    if (name.size() >= 8 && name.compare(name.size() - 8, 8, ".vents_c") == 0) {
      std::string blob;
      if (ReadEmbeddedEntry(data, entry, blob)) {
        tables.entity_lumps.emplace_back(name, blob.size());
      }
    }
  }

  const auto lump = entries.find(kMainLump);
  if (lump == entries.end()) {
    tables.warnings.push_back(std::string(kMainLump) +
                              " missing in maps/dota.vpk");
    tables.skips["map_lump_missing"] += 1;
    return;
  }
  std::string blob;
  if (!ReadEmbeddedEntry(data, lump->second, blob)) {
    tables.warnings.push_back(std::string(kMainLump) +
                              " unreadable in maps/dota.vpk");
    tables.skips["map_lump_unreadable"] += 1;
    return;
  }
  tables.probe = ProbeVentsC(blob);
}

} // namespace

MapWardParseResult ParseWardLocations(std::string_view ward_text,
                                      std::string_view overview_text,
                                      bool has_overview) {
  MapWardParseResult result;
  const KvBlock root = ParseKeyValues(ward_text);
  std::vector<MapWardSpotRow> parsed;
  std::int64_t skipped = 0;
  ParseWardShapes(root, parsed, skipped, result.warnings);
  result.skipped_shapes = skipped;
  if (skipped != 0) {
    result.warnings.push_back("ward shapes skipped_non_dict_or_bad=" +
                              std::to_string(skipped));
  }

  if (!has_overview) {
    result.warnings.push_back("overview file missing, using fallback bounds");
  } else {
    result.half_extent = ParseOverviewBounds(overview_text, result.warnings);
  }
  result.bound = result.half_extent + kMapBoundMargin;

  std::map<RoundedKey, std::uint32_t> seen;
  std::vector<MapWardSpotRow> wards;
  for (const MapWardSpotRow &row : parsed) {
    if (!std::isfinite(row.x) || !std::isfinite(row.y) ||
        std::fabs(row.x) > result.bound || std::fabs(row.y) > result.bound) {
      ++result.out_of_bounds;
      continue;
    }
    const RoundedKey key{RoundToThree(row.x), RoundToThree(row.y)};
    if (seen.find(key) != seen.end()) {
      ++result.dedup_dropped;
      continue;
    }
    for (const auto &[existing_key, existing_id] : seen) {
      (void)existing_key;
      if (existing_id == row.id) {
        char buffer[64] = {};
        std::snprintf(buffer, sizeof(buffer),
                      "FNV-1a collision on ward id 0x%08x", row.id);
        result.error = buffer;
        return result;
      }
    }
    seen.emplace(key, row.id);
    wards.push_back(row);
    ++result.shapes_parsed;
  }
  if (result.out_of_bounds != 0) {
    result.warnings.push_back("ward spots out_of_bounds=" +
                              std::to_string(result.out_of_bounds));
  }
  if (result.dedup_dropped != 0) {
    result.warnings.push_back("ward spots dedup_dropped=" +
                              std::to_string(result.dedup_dropped));
  }
  std::sort(wards.begin(), wards.end(),
            [](const MapWardSpotRow &a, const MapWardSpotRow &b) {
              return a.id < b.id;
            });
  result.wards = std::move(wards);
  return result;
}

MapTables BuildMapTables(const MapOptions &options) {
  MapTables tables;
  std::string source;
  const fs::path vpk_dir = ResolveVpkDir(options, source);
  const fs::path cache_dir =
      vpk_dir.empty() ? ResolveVpkCache(options) : fs::path{};

  std::string ward_text;
  std::string overview_text;
  bool has_ward = false;
  bool has_overview = false;

  if (!vpk_dir.empty()) {
    tables.source = source;
    tables.vpk_dir = vpk_dir.string();
    std::string dir_data;
    std::string read_error;
    if (!ReadFileBytes(vpk_dir / "pak01_dir.vpk", dir_data, read_error)) {
      tables.warnings.push_back("cannot read pak01_dir.vpk (" + read_error +
                                "); output untouched");
      return tables;
    }
    std::map<std::string, VpkEntry> entries;
    if (!OpenVpk(dir_data, entries)) {
      tables.warnings.push_back(
          "cannot read pak01_dir.vpk (bad VPK header); output untouched");
      return tables;
    }
    if (const auto it = entries.find(kWardFile); it != entries.end()) {
      has_ward = ReadArchiveEntry(vpk_dir, dir_data, it->second, ward_text);
      tables.skips["ward_file_unreadable"] += has_ward ? 0 : 1;
    }
    if (!has_ward) {
      tables.warnings.push_back(std::string(kWardFile) +
                                " not found in VPK tree; output untouched");
      tables.skips["ward_file_missing"] += 1;
      return tables;
    }
    if (const auto it = entries.find(kOverviewFile); it != entries.end()) {
      has_overview =
          ReadArchiveEntry(vpk_dir, dir_data, it->second, overview_text);
    }
  } else if (!cache_dir.empty()) {
    tables.source = "cache";
    tables.vpk_dir = cache_dir.string();
    has_ward = LoadText(cache_dir / kWardFile, ward_text);
    if (!has_ward) {
      tables.warnings.push_back(std::string(kWardFile) +
                                " not found in VPK snapshot; output untouched");
      tables.skips["ward_file_missing"] += 1;
      return tables;
    }
    has_overview = LoadText(cache_dir / kOverviewFile, overview_text);
  } else {
    tables.warnings.push_back(
        "pak01_dir.vpk not found (--vpk-dir, $FENTANYL_VPK_DIR, VPK "
        "snapshot); leaving existing header untouched");
    tables.skips["vpk_missing"] += 1;
    return tables;
  }

  const MapWardParseResult parsed =
      ParseWardLocations(ward_text, overview_text, has_overview);
  tables.half_extent = parsed.half_extent;
  tables.bound = parsed.bound;
  tables.wards = parsed.wards;
  tables.warnings.insert(tables.warnings.end(), parsed.warnings.begin(),
                         parsed.warnings.end());
  tables.error = parsed.error;
  tables.skips["ward_shapes_skipped"] += parsed.skipped_shapes;
  tables.skips["ward_out_of_bounds"] += parsed.out_of_bounds;
  tables.skips["ward_dedup_dropped"] += parsed.dedup_dropped;
  if (tables.error.empty()) {
    tables.available = true;
  }

  fs::path map_path = options.map_vpk;
  if (map_path.empty()) {
    if (!vpk_dir.empty()) {
      map_path = vpk_dir / "maps" / kMapVpkName;
    } else {
      map_path = cache_dir / "maps" / kMapVpkName;
    }
  }
  LoadMapVpk(tables, map_path);

  tables.counts["wards"] = static_cast<std::int64_t>(tables.wards.size());
  tables.counts["runes"] = 0;
  tables.counts["camps"] = 0;
  tables.counts["waypoints"] = 0;
  tables.counts["objectives"] = 0;
  if (tables.map_vpk_present) {
    // The entity-record payload is undecodable: report the honest counts.
    tables.warnings.push_back(
        "entity-record payload undecodable; rune/camp/waypoint/objective "
        "coordinates unavailable (counts=0)");
  }
  return tables;
}

bool RenderMapArtifact(const MapTables &tables, std::string &out,
                       std::string &error) {
  error.clear();
  out.clear();
  out += "// Auto-generated by fenv-codegen --emit map (C++20, no Python). "
         "Do not edit.\n";
  out += "// Port of tools/gen_map_data.py.\n";
  out += "// Typed map data parsed from the Dota 2 VPK\n";
  out += "// (scripts/ward_locations.txt + resource/overviews/dota.txt +\n";
  out += "// maps/dota.vpk entity-lump probe). No hardcoded coordinates:\n";
  out += "// every entry below comes from VPK bytes, ids are stable\n";
  out += "// FNV-1a hashes of canonical coordinate keys.\n";
  if (tables.probe.lump_present) {
    out += "// Entity lump probe: default_ents.vents_c size=";
    out += std::to_string(tables.probe.size);
    out += " red2=";
    out += std::to_string(tables.probe.red2_blocks);
    out += " kv3=";
    out += JoinOffsets(tables.probe.kv3_offsets);
    out += "\n";
    out += "//   payload off=";
    out += std::to_string(tables.probe.payload_offset);
    out += " guid=";
    out += tables.probe.guid;
    out += " ver=";
    out += std::to_string(tables.probe.version_byte);
    out += " params=";
    out += JoinParams(tables.probe.params);
    char entropy[64] = {};
    std::snprintf(entropy, sizeof(entropy), " entropy=%.4f bits/byte",
                  tables.probe.payload_entropy);
    out += entropy;
    out += "\n";
    out += "//   ";
    out += tables.probe.conclusion;
    out += "\n";
    out += "//   lump name fragments: ";
    out += JoinFragments(tables.probe.name_fragments);
    out += "\n";
  }
  char bounds[160] = {};
  std::snprintf(bounds, sizeof(bounds),
                "// Validation bounds: |x|,|y| <= %.1f (overview %.1f + "
                "margin).\n",
                tables.bound, tables.half_extent);
  out += bounds;
  out += "// Ward z is 0 (UNVERIFIED: ward_locations.txt carries x/y only).\n";
  out += "// Empty tables below are real parse results (counts logged by\n";
  out += "// the generator), not placeholders: the entity-record payload\n";
  out += "// holding rune/camp/waypoint/objective positions is undecodable\n";
  out += "// (see probe above).\n";
  for (const std::string &warning : tables.warnings) {
    out += "// WARN: ";
    out += warning;
    out += "\n";
  }
  out += "#pragma once\n\n";
  out += "#include \"dota/types.hpp\"\n\n";
  out += "#include <array>\n";
  out += "#include <cstdint>\n\n";
  out += "namespace dota::map_data {\n\n";
  out += "struct MapWardSpot {\n";
  out += "    Vec3 pos;\n";
  out += "    uint32_t id;\n";
  out += "    bool is_sentry;\n";
  out += "};\n\n";
  out += "struct MapRuneSpawn {\n";
  out += "    Vec3 pos;\n";
  out += "    Enum::RuneType type;\n";
  out += "    uint32_t id;\n";
  out += "};\n\n";
  out += "struct MapCampBox {\n";
  out += "    Vec3 min;\n";
  out += "    Vec3 max;\n";
  out += "    Vec3 center;\n";
  out += "    uint8_t tier;\n";
  out += "    uint32_t id;\n";
  out += "};\n\n";
  out += "struct MapLaneWaypoint {\n";
  out += "    Vec3 pos;\n";
  out += "    Enum::LaneId lane;\n";
  out += "    uint32_t id;\n";
  out += "};\n\n";
  out += "struct MapObjectiveSpot {\n";
  out += "    Vec3 pos;\n";
  out += "    uint32_t kind;\n";
  out += "    uint32_t id;\n";
  out += "};\n\n";

  const auto emit_ward_rows = [&out](const char *name,
                                     const std::vector<MapWardSpotRow> &rows) {
    out += "inline constexpr std::array<MapWardSpot, ";
    out += std::to_string(rows.size());
    out += "> ";
    out += name;
    out += " = {";
    if (rows.empty()) {
      out += "};\n\n";
      return;
    }
    out += "\n{\n";
    for (const MapWardSpotRow &row : rows) {
      out += "    {Vec3{";
      out += CppFloatLiteral(row.x);
      out += ", ";
      out += CppFloatLiteral(row.y);
      out += ", 0.0f}, 0x";
      out += Hex32(row.id);
      out += "u, ";
      out += row.is_sentry ? "true" : "false";
      out += "},  // ward x/y from VPK\n";
    }
    out += "}};\n\n";
  };

  const auto emit_empty = [&out](const char *type, const char *name) {
    out += "inline constexpr std::array<";
    out += type;
    out += ", 0> ";
    out += name;
    out += " = {};\n\n";
  };

  emit_ward_rows("kWardSpots", tables.wards);
  // Always empty: the reference's table declarations are structure, not
  // placeholders. Rune/camp/waypoint/objective rows are never fabricated.
  emit_empty("MapRuneSpawn", "kRuneSpawns");
  emit_empty("MapCampBox", "kCampBoxes");
  emit_empty("MapLaneWaypoint", "kLaneWaypoints");
  emit_empty("MapObjectiveSpot", "kObjectiveSpots");

  out += "constexpr const MapWardSpot* FindWardSpot(uint32_t id) noexcept {\n";
  out += "    for (const auto& s : kWardSpots) {\n";
  out += "        if (s.id == id) {\n";
  out += "            return &s;\n";
  out += "        }\n";
  out += "    }\n";
  out += "    return nullptr;\n";
  out += "}\n\n";
  out += "constexpr const MapWardSpot* NearestWardSpot(Vec3 p) noexcept {\n";
  out += "    const MapWardSpot* best = nullptr;\n";
  out += "    float best_d2 = 0.0f;\n";
  out += "    for (const auto& s : kWardSpots) {\n";
  out += "        const float dx = s.pos.x - p.x;\n";
  out += "        const float dy = s.pos.y - p.y;\n";
  out += "        const float d2 = dx * dx + dy * dy;\n";
  out += "        if (best == nullptr || d2 < best_d2) {\n";
  out += "            best = &s;\n";
  out += "            best_d2 = d2;\n";
  out += "        }\n";
  out += "    }\n";
  out += "    return best;\n";
  out += "}\n\n";

  const auto emit_find = [&out](const char *type, const char *name,
                                const char *array) {
    out += "constexpr const ";
    out += type;
    out += "* ";
    out += name;
    out += "(uint32_t id) noexcept {\n";
    out += "    for (const auto& s : ";
    out += array;
    out += ") {\n";
    out += "        if (s.id == id) {\n";
    out += "            return &s;\n";
    out += "        }\n";
    out += "    }\n";
    out += "    return nullptr;\n";
    out += "}\n\n";
  };
  const auto emit_nearest_stub = [&out](const char *type, const char *name) {
    out += "constexpr const ";
    out += type;
    out += "* ";
    out += name;
    out += "(Vec3 p) noexcept {\n";
    out += "    (void)p;\n";
    out += "    return nullptr;\n";
    out += "}\n\n";
  };

  emit_find("MapRuneSpawn", "FindRuneSpawn", "kRuneSpawns");
  emit_nearest_stub("MapRuneSpawn", "NearestRuneSpawn");
  emit_find("MapCampBox", "FindCampBox", "kCampBoxes");
  emit_nearest_stub("MapCampBox", "NearestCampBox");
  emit_find("MapLaneWaypoint", "FindLaneWaypoint", "kLaneWaypoints");
  emit_nearest_stub("MapLaneWaypoint", "NearestLaneWaypoint");
  emit_find("MapObjectiveSpot", "FindObjectiveSpot", "kObjectiveSpots");
  emit_nearest_stub("MapObjectiveSpot", "NearestObjectiveSpot");

  out += "}  // namespace dota::map_data\n";
  return true;
}

bool WriteMapArtifact(const MapTables &tables, const fs::path &out_dir,
                      std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderMapArtifact(tables, text, error)) {
    return false;
  }
  const fs::path path = out_dir / "map_data.gen.hpp";
  if (!WriteFileBytes(path, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

namespace {

std::vector<std::string> SplitLines(std::string_view text) {
  std::vector<std::string> lines;
  std::size_t begin = 0;
  while (begin <= text.size()) {
    const std::size_t end = text.find('\n', begin);
    if (end == std::string_view::npos) {
      lines.emplace_back(text.substr(begin));
      break;
    }
    lines.emplace_back(text.substr(begin, end - begin));
    begin = end + 1;
  }
  return lines;
}

std::vector<std::string> ExtractWardLines(std::string_view text) {
  std::vector<std::string> rows;
  for (const std::string &line : SplitLines(text)) {
    if (line.rfind("    {Vec3{", 0) == 0 &&
        line.find("// ward x/y from VPK") != std::string::npos) {
      rows.push_back(line);
    }
  }
  return rows;
}

bool ArrayCount(std::string_view text, std::string_view type,
                std::size_t &count) {
  const std::string needle = "std::array<" + std::string(type) + ", ";
  const std::size_t at = text.find(needle);
  if (at == std::string_view::npos) {
    return false;
  }
  std::size_t pos = at + needle.size();
  std::size_t value = 0;
  bool digits = false;
  while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') {
    digits = true;
    value = value * 10 + static_cast<std::size_t>(text[pos] - '0');
    ++pos;
  }
  if (!digits) {
    return false;
  }
  count = value;
  return true;
}

bool BoundValue(std::string_view text, double &value) {
  constexpr std::string_view kPrefix = "|x|,|y| <= ";
  const std::size_t at = text.find(kPrefix);
  if (at == std::string_view::npos) {
    return false;
  }
  std::size_t pos = at + kPrefix.size();
  const std::size_t begin = pos;
  while (pos < text.size() &&
         ((text[pos] >= '0' && text[pos] <= '9') || text[pos] == '-' ||
          text[pos] == '+' || text[pos] == '.')) {
    ++pos;
  }
  return ParseDouble(text.substr(begin, pos - begin), value);
}

} // namespace

MapParity CheckCommittedMapParity(const MapTables &tables,
                                  const fs::path &committed_dir) {
  MapParity parity;
  const fs::path path = committed_dir / "map_data.gen.hpp";
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(path, text, error)) {
    parity.reason = "cannot read " + path.string();
    return parity;
  }
  if (text.find("std::array<MapWardSpot, ") == std::string::npos) {
    parity.reason = "committed header carries no kWardSpots table";
    return parity;
  }

  parity.available = true;
  if (!ArrayCount(text, "MapWardSpot", parity.committed_wards)) {
    parity.available = false;
    parity.reason = "committed kWardSpots count is unparsable";
    return parity;
  }
  parity.emitted_wards = tables.wards.size();
  parity.emitted_bound = tables.bound;
  if (!BoundValue(text, parity.committed_bound)) {
    parity.available = false;
    parity.reason = "committed validation bounds are unparsable";
    return parity;
  }

  const std::pair<const char *, const char *> kEmptyTables[] = {
      {"MapRuneSpawn", "runes"},
      {"MapCampBox", "camps"},
      {"MapLaneWaypoint", "waypoints"},
      {"MapObjectiveSpot", "objectives"},
  };
  const std::int64_t emitted_counts[] = {
      tables.counts.count("runes") ? tables.counts.at("runes") : 0,
      tables.counts.count("camps") ? tables.counts.at("camps") : 0,
      tables.counts.count("waypoints") ? tables.counts.at("waypoints") : 0,
      tables.counts.count("objectives") ? tables.counts.at("objectives") : 0,
  };
  for (std::size_t i = 0; i < 4; ++i) {
    std::size_t committed = 0;
    if (!ArrayCount(text, kEmptyTables[i].first, committed)) {
      parity.available = false;
      parity.reason = std::string("committed ") + kEmptyTables[i].first +
                      " count is unparsable";
      return parity;
    }
    parity.committed_table_counts[kEmptyTables[i].second] = committed;
    parity.emitted_table_counts[kEmptyTables[i].second] =
        static_cast<std::size_t>(emitted_counts[i]);
  }

  std::string rendered;
  if (!RenderMapArtifact(tables, rendered, error)) {
    parity.available = false;
    parity.reason = error;
    return parity;
  }
  const std::vector<std::string> committed_rows = ExtractWardLines(text);
  const std::vector<std::string> emitted_rows = ExtractWardLines(rendered);
  parity.compared_ward_lines =
      std::min(committed_rows.size(), emitted_rows.size());
  if (emitted_rows.size() > committed_rows.size()) {
    parity.extra_ward_lines = emitted_rows.size() - committed_rows.size();
  } else {
    parity.missing_ward_lines = committed_rows.size() - emitted_rows.size();
  }
  for (std::size_t i = 0; i < parity.compared_ward_lines; ++i) {
    if (committed_rows[i] == emitted_rows[i]) {
      continue;
    }
    ++parity.mismatched_ward_lines;
    if (parity.mismatches.size() < 8) {
      parity.mismatches.push_back("ward row " + std::to_string(i) +
                                  " committed: " + committed_rows[i]);
      parity.mismatches.push_back("ward row " + std::to_string(i) +
                                  " emitted:   " + emitted_rows[i]);
    }
  }
  return parity;
}

} // namespace fentanyl::codegen
