// `--emit blob-surface` -> blob_surface.gen.hpp.
//
// The pinned BLOB rows resolve against the normalized DumpIR wire sizes: a
// pinned raw name must be present with its pinned size or regen fails closed.

#include "fentanyl/codegen/emit_blob_surface.hpp"

#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "fentanyl/codegen/text_io.hpp"
#include "surface_detail.hpp"

namespace fentanyl::codegen {
namespace {

void Bump(std::map<std::string, std::int64_t> &counts, std::string_view key) {
  ++counts[std::string(key)];
}

std::string JoinSizes(const std::set<std::int32_t> &sizes) {
  std::string out;
  bool first = true;
  for (const std::int32_t size : sizes) {
    if (!first) {
      out += ", ";
    }
    first = false;
    out += std::to_string(size);
  }
  return out;
}

// `inline constexpr Hash32 k<Alias> = schema::blob::<Raw>;` plus the
// preceding `// <N>B overlay struct ...` comment the reference emits.
bool ParseCommittedBlobSurface(const std::string &text,
                               std::map<std::string, std::string> &alias_raw,
                               std::map<std::string, std::int32_t> &alias_size) {
  constexpr std::string_view kDecl = "inline constexpr Hash32 k";
  constexpr std::string_view kEq = " = schema::blob::";
  std::size_t at = 0;
  while (at < text.size()) {
    const std::size_t decl = text.find(kDecl, at);
    if (decl == std::string::npos) {
      break;
    }
    std::size_t alias_begin = decl + kDecl.size();
    std::size_t alias_end = alias_begin;
    while (alias_end < text.size() &&
           surface_detail::IsIdentChar(text[alias_end])) {
      ++alias_end;
    }
    if (alias_end == alias_begin ||
        text.compare(alias_end, kEq.size(), kEq) != 0) {
      at = alias_begin;
      continue;
    }
    const std::string alias = text.substr(alias_begin, alias_end - alias_begin);
    std::size_t raw_begin = alias_end + kEq.size();
    std::size_t raw_end = raw_begin;
    while (raw_end < text.size() &&
           surface_detail::IsIdentChar(text[raw_end])) {
      ++raw_end;
    }
    if (raw_end == raw_begin || text.compare(raw_end, 1, ";") != 0) {
      at = raw_begin;
      continue;
    }
    // The size comment is the `// <N>B ...` line directly above the decl.
    // line: find the decl line start first, then take the whole line above it.
    std::int32_t size = -1;
    const std::size_t decl_nl =
        text.rfind('\n', decl == 0 ? 0 : decl - 1);
    const std::size_t decl_start =
        decl_nl == std::string::npos ? 0 : decl_nl + 1;
    std::size_t comment_begin = 0;
    std::size_t comment_end =
        decl_start == 0 ? std::string::npos : decl_start - 1;
    if (comment_end != std::string::npos && comment_end > 0) {
        const std::size_t prev_nl = text.rfind('\n', comment_end - 1);
        comment_begin = prev_nl == std::string::npos ? 0 : prev_nl + 1;
    }
    const std::string_view prev = std::string_view(text).substr(
        comment_begin,
        (comment_end == std::string::npos ? decl : comment_end) - comment_begin);
    const std::size_t comment = prev.find("//");
    if (comment != std::string_view::npos) {
      std::size_t digits = comment + 2;
      while (digits < prev.size() && prev[digits] == ' ') {
        ++digits;
      }
      std::size_t end = digits;
      std::int32_t value = 0;
      while (end < prev.size() && prev[end] >= '0' && prev[end] <= '9') {
        value = value * 10 + static_cast<std::int32_t>(prev[end] - '0');
        ++end;
      }
      if (end > digits && end < prev.size() && prev[end] == 'B') {
        size = value;
      }
    }
    alias_raw[alias] = text.substr(raw_begin, raw_end - raw_begin);
    alias_size[alias] = size;
    at = raw_end + 1;
  }
  return !alias_raw.empty();
}

} // namespace

bool BuildBlobSurfaceTables(const DumpIR &ir, BlobSurfaceTables &tables,
                            std::string &error) {
  tables = BlobSurfaceTables();
  error.clear();

  // Observed wire sizes per dump field name (instance and static rows alike,
  // mirroring the reference FIELD_BLOB scan over every tier file).
  std::map<std::string, std::set<std::int32_t>> sizes_by_name;
  const auto note_field = [&sizes_by_name](const FieldIR &field) {
    if (field.name.empty() || field.wire_size <= 0) {
      return;
    }
    sizes_by_name[field.name].insert(field.wire_size);
  };
  for (const FieldIR &field : ir.fields) {
    note_field(field);
  }
  for (const ClassIR &class_ir : ir.classes) {
    for (const FieldIR &field : class_ir.fields) {
      note_field(field);
    }
    for (const FieldIR &field : class_ir.static_fields) {
      note_field(field);
    }
  }
  if (sizes_by_name.empty()) {
    error = "blob surface has no schema fields: no dump or unreadable dump";
    return false;
  }

  for (const BlobSurfacePin &pin : kBlobSurfacePins) {
    const auto it = sizes_by_name.find(std::string(pin.raw_name));
    if (it == sizes_by_name.end()) {
      error = "blob surface lost schema field " + std::string(pin.raw_name) +
              " (" + std::string(pin.alias) + ") after this dump";
      return false;
    }
    if (it->second.find(pin.size) == it->second.end()) {
      error = "blob surface field " + std::string(pin.raw_name) + " changed "
              "size after this dump: observed " + JoinSizes(it->second) +
              "B, pinned " + std::to_string(pin.size) + "B";
      return false;
    }
    if (it->second.size() > 1) {
      Bump(tables.skips, "blob_surface_size_ambiguous");
    }
    BlobSurfaceEntry entry;
    entry.alias = std::string(pin.alias);
    entry.raw_name = std::string(pin.raw_name);
    entry.size = pin.size;
    tables.entries.push_back(std::move(entry));
  }
  std::sort(tables.entries.begin(), tables.entries.end(),
            [](const BlobSurfaceEntry &lhs, const BlobSurfaceEntry &rhs) {
              return lhs.alias < rhs.alias;
            });
  tables.counts["blob_surface_entries"] =
      static_cast<std::int64_t>(tables.entries.size());
  return true;
}

bool RenderBlobSurface(const BlobSurfaceTables &tables, std::string &out,
                       std::string &error) {
  error.clear();
  out.clear();
  if (tables.entries.empty()) {
    error = "refusing to render an empty blob surface";
    return false;
  }
  for (std::size_t i = 1; i < tables.entries.size(); ++i) {
    if (!(tables.entries[i - 1].alias < tables.entries[i].alias)) {
      error = "blob surface entries must be sorted by alias";
      return false;
    }
  }

  out += "#pragma once\n";
  out += "\n";
  out += "// Auto-generated by tools/gen_domain_sdk.py — opaque BLOB fields "
         "the static surface reads.\n";
  out += "\n";
  out += "#include \"dota/generated/schema_fields.gen.hpp\"\n";
  out += "\n";
  out += "namespace dota::blobs {\n";
  out += "\n";
  for (const BlobSurfaceEntry &entry : tables.entries) {
    out += "// ";
    out += std::to_string(entry.size);
    out += "B overlay struct (see CNPC::CurrentOrder).\n";
    out += "inline constexpr Hash32 k";
    out += entry.alias;
    out += " = schema::blob::";
    out += surface_detail::SurfaceFieldIdent(entry.raw_name);
    out += ";\n";
  }
  out += "\n";
  out += "} // namespace dota::blobs\n";
  return true;
}

bool WriteBlobSurfaceArtifact(const BlobSurfaceTables &tables,
                              const fs::path &out_dir,
                              std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderBlobSurface(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kBlobSurfaceArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

BlobSurfaceParity CheckCommittedBlobSurfaceParity(
    const BlobSurfaceTables &tables, const fs::path &committed_dir) {
  BlobSurfaceParity parity;
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(committed_dir / kBlobSurfaceArtifactName, text,
                        error)) {
    parity.reason = "cannot read " + PathForLog(committed_dir /
                                                kBlobSurfaceArtifactName) +
                    ": " + error;
    return parity;
  }
  const std::string normalized = NormalizeNewlines(text);
  std::map<std::string, std::string> committed_raw;
  std::map<std::string, std::int32_t> committed_size;
  if (!ParseCommittedBlobSurface(normalized, committed_raw, committed_size)) {
    parity.reason = "no blob surface rows in the committed header";
    return parity;
  }
  parity.available = true;
  parity.committed = committed_raw.size();
  parity.emitted = tables.entries.size();
  std::map<std::string, const BlobSurfaceEntry *> emitted_by_alias;
  for (const BlobSurfaceEntry &entry : tables.entries) {
    emitted_by_alias.emplace(entry.alias, &entry);
  }
  for (const auto &[alias, entry] : emitted_by_alias) {
    const auto raw_it = committed_raw.find(alias);
    const auto size_it = committed_size.find(alias);
    if (raw_it == committed_raw.end()) {
      ++parity.extra;
      continue;
    }
    const bool raw_ok = raw_it->second == entry->raw_name;
    const bool size_ok =
        size_it != committed_size.end() && size_it->second == entry->size;
    if (raw_ok && size_ok) {
      ++parity.matched;
    } else {
      ++parity.mismatched;
      if (parity.mismatches.size() < 8) {
        parity.mismatches.push_back(
            alias + ": emitted raw=" + entry->raw_name + " size=" +
            std::to_string(entry->size) + " vs committed raw=" +
            raw_it->second + " size=" +
            (size_it == committed_size.end()
                 ? std::string("<unparsed>")
                 : std::to_string(size_it->second)));
      }
    }
  }
  for (const auto &[alias, raw] : committed_raw) {
    (void)raw;
    if (emitted_by_alias.find(alias) == emitted_by_alias.end()) {
      ++parity.missing;
    }
  }
  return parity;
}

} // namespace fentanyl::codegen
