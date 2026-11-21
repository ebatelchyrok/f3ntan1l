#pragma once
#ifndef FENTANYL_CODEGEN_WRAPPER_ARCHIVE_HPP
#define FENTANYL_CODEGEN_WRAPPER_ARCHIVE_HPP

// Minimal ZIP reader for third_party/wrapper-master.zip.
//
// The reference generator (tools/gen_domain_sdk.py) reads the wrapper snapshot
// with Python's zipfile: item/hero/ability TypeScript object names, the
// `@WrapperClass` annotation and `tools/dumps/dump_mod_names.json`. Those
// inputs carry ids the VPK no longer ships (modifier names, renamed ability
// classes), so the domain parity needs them.
//
// Only what those inputs require is implemented: the central directory, stored
// entries (method 0) and deflate entries (method 8) through a small,
// dependency-free inflate. No file is ever written; a malformed archive reports
// an error instead of guessing.
//
// This is host-side tooling, not SDK code: STL is allowed here.

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace fentanyl::codegen {

namespace fs = std::filesystem;

class WrapperArchive {
public:
  struct Entry {
    std::uint16_t method = 0;
    std::uint32_t compressed_size = 0;
    std::uint32_t uncompressed_size = 0;
    std::uint32_t local_header_offset = 0;
  };

  // Reads the archive into memory and indexes its central directory. Missing
  // archive = `false` with an error (the caller decides whether that is fatal).
  bool Load(const fs::path &zip_path, std::string &error);

  bool loaded() const noexcept { return loaded_; }

  // Entry names in central-directory order (the reference sorts them itself).
  const std::vector<std::string> &names() const noexcept { return names_; }

  const Entry *Find(std::string_view name) const noexcept;

  // Reads and decodes one entry (UTF-8 sanitized like the reference's
  // `decode("utf-8", "ignore")`).
  bool ReadText(std::string_view name, std::string &out,
                std::string &error) const;

private:
  std::string bytes_;
  std::vector<std::string> names_;
  std::map<std::string, Entry, std::less<>> entries_;
  bool loaded_ = false;
};

// Raw DEFLATE (RFC 1951) decoder. Exposed for the self-test byte vectors.
bool InflateRaw(std::string_view compressed, std::size_t expected_size,
                std::string &out, std::string &error);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_WRAPPER_ARCHIVE_HPP
