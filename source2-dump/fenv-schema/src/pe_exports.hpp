/**
 * fenv-schema — PE export reader
 *
 * Reads a PE file from disk into memory and walks its export directory purely
 * with bounds-checked reads. The image is never mapped, relocated, loaded or
 * executed: no LoadLibrary / LdrLoadDll / section mapping happens here.
 *
 * Every accessor validates that the requested bytes exist inside the file
 * buffer, so truncated or hostile inputs produce `false` plus a diagnostic
 * instead of an out-of-bounds read.
 */
#pragma once
#ifndef FENV_PE_EXPORTS_HPP
#define FENV_PE_EXPORTS_HPP

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include "fenv/ir.hpp"

namespace fenv {

struct PeSection {
  std::string name;
  std::uint32_t virtual_address = 0;
  std::uint32_t virtual_size = 0;
  std::uint32_t raw_offset = 0;
  std::uint32_t raw_size = 0;
  std::uint32_t characteristics = 0;
};

struct PeExportSymbol {
  std::string name; // empty for ordinal-only exports
  std::uint32_t ordinal = 0;
  std::uint32_t rva = 0;
  bool forwarder = false;
  std::string forward_target;
};

struct PeExports {
  std::string file_name;   // on-disk file name
  std::string export_name; // IMAGE_EXPORT_DIRECTORY::Name
  PeArch arch = PeArch::Unknown;
  std::uint16_t machine = 0;
  std::uint32_t timestamp = 0;
  std::uint32_t size_of_image = 0;
  std::uint32_t checksum = 0;
  std::uint64_t file_size = 0;
  std::vector<PeSection> sections;
  std::vector<PeExportSymbol> exports;
};

// Raw file bytes starting at `rva` through the end of its section, clamped to
// the file buffer. False when the RVA is not backed by file bytes.
struct PeRvaSpan {
  std::uint64_t offset = 0;
  std::uint64_t size = 0;
};

bool MapRvaToFileSpan(const PeExports &pe, std::uint32_t rva, PeRvaSpan &out);

// Reads the whole file into `out`. Returns false with `error` on I/O failure.
bool LoadFile(const std::filesystem::path &path, std::vector<std::byte> &out,
              std::string &error);

// Parses headers, the section table and the export directory from an in-memory
// image. Returns false with `error` when the image is malformed.
bool ParsePeExports(const std::vector<std::byte> &image,
                    const std::string &file_name, PeExports &out,
                    std::string &error);

} // namespace fenv

#endif // FENV_PE_EXPORTS_HPP
