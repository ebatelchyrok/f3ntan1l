/**
 * fenv-schema — PE export reader (implementation)
 *
 * Security model: the file is handled as an untrusted byte buffer. Nothing is
 * mapped, relocated or executed. All structure/array/string reads go through
 * four primitives — ReadStruct, ReadString, FindSection, MapRva — and each one
 * validates the byte range against the buffer before touching it.
 */
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include "pe_exports.hpp"

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <fstream>
#include <limits>

namespace fenv {
namespace {

// Hard ceilings that keep malformed headers from driving pathological loops.
// The array mappings below are still individually bounds-checked; these limits
// only bound work performed on garbage input.
constexpr std::uint32_t kMaxExports = 1u << 20; // 1,048,576
constexpr std::uint32_t kMaxSections = 96;
constexpr std::size_t kMaxExportNameLen =
    4096; // V8-style mangled names exceed 512
constexpr std::size_t kMaxExportDirNameLen = 256;
constexpr std::size_t kMaxForwarderLen = 512;

// The offsets below are the documented PE/COFF layout and are asserted against
// the platform SDK structs at compile time (see static_asserts).
static_assert(sizeof(IMAGE_DOS_HEADER) == 64, "DOS header size changed");
static_assert(offsetof(IMAGE_OPTIONAL_HEADER32, SizeOfImage) == 56);
static_assert(offsetof(IMAGE_OPTIONAL_HEADER32, CheckSum) == 64);
static_assert(offsetof(IMAGE_OPTIONAL_HEADER64, SizeOfImage) == 56);
static_assert(offsetof(IMAGE_OPTIONAL_HEADER64, CheckSum) == 64);
static_assert(sizeof(IMAGE_SECTION_HEADER) == 40);
static_assert(sizeof(IMAGE_EXPORT_DIRECTORY) == 40);

template <typename T>
bool ReadStruct(const std::vector<std::byte> &image, std::uint64_t offset,
                T &out) {
  if (offset > image.size())
    return false;
  if (sizeof(T) > image.size() - static_cast<std::size_t>(offset))
    return false;
  std::memcpy(&out, image.data() + static_cast<std::size_t>(offset), sizeof(T));
  return true;
}

// Reads a NUL-terminated printable-ish string. Fails when no terminator is
// found inside `max_len` bytes or when the text leaves the file buffer.
bool ReadString(const std::vector<std::byte> &image, std::uint64_t offset,
                std::size_t max_len, std::string &out) {
  out.clear();
  if (offset >= image.size())
    return false;
  const std::size_t available =
      std::min(max_len, image.size() - static_cast<std::size_t>(offset));
  for (std::size_t i = 0; i < available; ++i) {
    const char c =
        static_cast<char>(std::to_integer<unsigned char>(image[offset + i]));
    if (c == '\0')
      return true;
    out.push_back(c);
  }
  return false; // unterminated within limit
}

// Locates the section that owns `rva` and requires [rva, rva+length) to be
// backed by raw file bytes.
bool MapRva(const std::vector<PeSection> &sections, std::uint64_t file_size,
            std::uint32_t rva, std::uint64_t length,
            std::uint64_t &out_offset) {
  if (length > file_size)
    return false;
  const std::uint64_t want = rva;
  for (const PeSection &section : sections) {
    if (want < section.virtual_address)
      continue;
    const std::uint64_t delta = want - section.virtual_address;
    if (delta >= section.raw_size)
      continue; // not file-backed
    if (length > static_cast<std::uint64_t>(section.raw_size) - delta)
      return false;
    const std::uint64_t offset =
        static_cast<std::uint64_t>(section.raw_offset) + delta;
    if (offset > file_size || length > file_size - offset)
      return false;
    out_offset = offset;
    return true;
  }
  return false;
}

std::string SectionName(const IMAGE_SECTION_HEADER &header) {
  char buffer[sizeof(header.Name) + 1] = {};
  std::memcpy(buffer, header.Name, sizeof(header.Name));
  buffer[sizeof(header.Name)] = '\0';
  return std::string(buffer);
}

} // namespace

bool MapRvaToFileSpan(const PeExports &pe, std::uint32_t rva, PeRvaSpan &out) {
  out = PeRvaSpan{};
  for (const PeSection &section : pe.sections) {
    if (rva < section.virtual_address)
      continue;
    const std::uint64_t delta = rva - section.virtual_address;
    if (delta >= section.raw_size)
      continue;
    const std::uint64_t offset =
        static_cast<std::uint64_t>(section.raw_offset) + delta;
    if (offset >= pe.file_size)
      return false;
    std::uint64_t size = static_cast<std::uint64_t>(section.raw_size) - delta;
    if (size > pe.file_size - offset)
      size = pe.file_size - offset;
    if (size == 0)
      return false;
    out.offset = offset;
    out.size = size;
    return true;
  }
  return false;
}

bool LoadFile(const std::filesystem::path &path, std::vector<std::byte> &out,
              std::string &error) {
  out.clear();
  std::error_code ec;
  const std::uintmax_t size = std::filesystem::file_size(path, ec);
  if (ec) {
    error = "cannot stat file: " + ec.message();
    return false;
  }
  if (size == 0) {
    error = "file is empty";
    return false;
  }
  if (size >
      static_cast<std::uintmax_t>(std::numeric_limits<std::uint32_t>::max()) *
          4ull) {
    error = "file is implausibly large";
    return false;
  }

  std::ifstream stream(path, std::ios::binary);
  if (!stream) {
    error = "cannot open file for reading";
    return false;
  }

  out.resize(static_cast<std::size_t>(size));
  stream.read(reinterpret_cast<char *>(out.data()),
              static_cast<std::streamsize>(out.size()));
  if (!stream) {
    out.clear();
    error = "short read";
    return false;
  }
  return true;
}

bool ParsePeExports(const std::vector<std::byte> &image,
                    const std::string &file_name, PeExports &out,
                    std::string &error) {
  out = PeExports{};
  out.file_name = file_name;
  out.file_size = image.size();

  const auto fail = [&](const char *what) {
    error = file_name + ": " + what;
    return false;
  };

  // ---------------------------------------------------------------- DOS/NT
  IMAGE_DOS_HEADER dos{};
  if (!ReadStruct(image, 0, dos))
    return fail("file is smaller than the DOS header");
  if (dos.e_magic != IMAGE_DOS_SIGNATURE)
    return fail("missing 'MZ' signature");
  if (dos.e_lfanew < 0)
    return fail("negative e_lfanew");
  const std::uint64_t nt_offset =
      static_cast<std::uint64_t>(static_cast<std::uint32_t>(dos.e_lfanew));

  std::uint32_t signature = 0;
  if (!ReadStruct(image, nt_offset, signature))
    return fail("e_lfanew points outside the file");
  if (signature != IMAGE_NT_SIGNATURE)
    return fail("missing 'PE\\0\\0' signature");

  IMAGE_FILE_HEADER file_header{};
  if (!ReadStruct(image, nt_offset + sizeof(std::uint32_t), file_header)) {
    return fail("truncated COFF file header");
  }
  if (file_header.NumberOfSections == 0 ||
      file_header.NumberOfSections > kMaxSections) {
    return fail("unreasonable section count");
  }
  out.machine = file_header.Machine;
  out.timestamp = file_header.TimeDateStamp;

  const std::uint64_t optional_offset =
      nt_offset + sizeof(std::uint32_t) + sizeof(IMAGE_FILE_HEADER);

  std::uint16_t magic = 0;
  if (!ReadStruct(image, optional_offset, magic))
    return fail("truncated optional header");
  const bool is_pe64 = (magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC);
  if (!is_pe64 && magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
    return fail("unknown optional header magic");
  }
  out.arch = is_pe64 ? PeArch::X64 : PeArch::X86;

  const std::uint64_t optional_end =
      optional_offset +
      static_cast<std::uint64_t>(file_header.SizeOfOptionalHeader);
  if (optional_end > image.size())
    return fail("optional header exceeds the file");

  const std::uint64_t dir_entry_offset =
      is_pe64 ? static_cast<std::uint64_t>(
                    offsetof(IMAGE_OPTIONAL_HEADER64, DataDirectory))
              : static_cast<std::uint64_t>(
                    offsetof(IMAGE_OPTIONAL_HEADER32, DataDirectory));
  const std::uint64_t rva_count_offset =
      is_pe64 ? static_cast<std::uint64_t>(
                    offsetof(IMAGE_OPTIONAL_HEADER64, NumberOfRvaAndSizes))
              : static_cast<std::uint64_t>(
                    offsetof(IMAGE_OPTIONAL_HEADER32, NumberOfRvaAndSizes));
  const std::uint64_t size_of_image_offset =
      is_pe64 ? static_cast<std::uint64_t>(
                    offsetof(IMAGE_OPTIONAL_HEADER64, SizeOfImage))
              : static_cast<std::uint64_t>(
                    offsetof(IMAGE_OPTIONAL_HEADER32, SizeOfImage));
  const std::uint64_t checksum_offset =
      is_pe64 ? static_cast<std::uint64_t>(
                    offsetof(IMAGE_OPTIONAL_HEADER64, CheckSum))
              : static_cast<std::uint64_t>(
                    offsetof(IMAGE_OPTIONAL_HEADER32, CheckSum));

  if (optional_offset + size_of_image_offset + 4 > optional_end) {
    return fail("optional header too small for SizeOfImage");
  }
  if (!ReadStruct(image, optional_offset + size_of_image_offset,
                  out.size_of_image)) {
    return fail("cannot read SizeOfImage");
  }
  if (optional_offset + checksum_offset + 4 > optional_end) {
    return fail("optional header too small for CheckSum");
  }
  if (!ReadStruct(image, optional_offset + checksum_offset, out.checksum)) {
    return fail("cannot read CheckSum");
  }

  // ------------------------------------------------------------ sections
  const std::uint64_t section_table_offset = optional_end;
  const std::uint64_t section_bytes =
      static_cast<std::uint64_t>(file_header.NumberOfSections) *
      sizeof(IMAGE_SECTION_HEADER);
  if (section_table_offset + section_bytes > image.size()) {
    return fail("section table exceeds the file");
  }
  out.sections.reserve(file_header.NumberOfSections);
  for (std::uint16_t i = 0; i < file_header.NumberOfSections; ++i) {
    IMAGE_SECTION_HEADER raw{};
    if (!ReadStruct(image,
                    section_table_offset +
                        static_cast<std::uint64_t>(i) * sizeof(raw),
                    raw)) {
      return fail("truncated section table");
    }
    PeSection section;
    section.name = SectionName(raw);
    section.virtual_address = raw.VirtualAddress;
    section.virtual_size = raw.Misc.VirtualSize;
    section.raw_offset = raw.PointerToRawData;
    section.raw_size = raw.SizeOfRawData;
    section.characteristics = raw.Characteristics;
    out.sections.push_back(std::move(section));
  }

  // -------------------------------------------------------- export table
  std::uint32_t rva_count = 0;
  if (optional_offset + rva_count_offset + 4 > optional_end) {
    return fail("optional header too small for NumberOfRvaAndSizes");
  }
  if (!ReadStruct(image, optional_offset + rva_count_offset, rva_count)) {
    return fail("cannot read NumberOfRvaAndSizes");
  }
  if (rva_count == 0)
    return true; // no data directories: no exports
  if (optional_offset + dir_entry_offset + sizeof(IMAGE_DATA_DIRECTORY) >
      optional_end) {
    return fail("optional header too small for a data directory entry");
  }

  IMAGE_DATA_DIRECTORY export_dir_entry{};
  if (!ReadStruct(image, optional_offset + dir_entry_offset,
                  export_dir_entry)) {
    return fail("cannot read the export data directory entry");
  }
  if (export_dir_entry.VirtualAddress == 0 || export_dir_entry.Size == 0) {
    return true; // valid image without an export directory
  }

  std::uint64_t export_dir_offset = 0;
  if (!MapRva(out.sections, image.size(), export_dir_entry.VirtualAddress,
              sizeof(IMAGE_EXPORT_DIRECTORY), export_dir_offset)) {
    return fail("export directory RVA is not backed by file bytes");
  }

  IMAGE_EXPORT_DIRECTORY directory{};
  if (!ReadStruct(image, export_dir_offset, directory)) {
    return fail("truncated export directory");
  }
  if (directory.NumberOfFunctions > kMaxExports)
    return fail("absurd NumberOfFunctions");
  if (directory.NumberOfNames > directory.NumberOfFunctions) {
    return fail("NumberOfNames exceeds NumberOfFunctions");
  }

  if (directory.Name != 0) {
    std::uint64_t name_offset = 0;
    if (MapRva(out.sections, image.size(), directory.Name, 1, name_offset)) {
      ReadString(image, name_offset, kMaxExportDirNameLen, out.export_name);
    }
  }

  // Function RVA array.
  std::uint64_t functions_offset = 0;
  const std::uint64_t functions_bytes =
      static_cast<std::uint64_t>(directory.NumberOfFunctions) *
      sizeof(std::uint32_t);
  if (functions_bytes != 0 &&
      !MapRva(out.sections, image.size(), directory.AddressOfFunctions,
              functions_bytes, functions_offset)) {
    return fail("AddressOfFunctions is not backed by file bytes");
  }

  // Name and name-ordinal arrays.
  std::uint64_t names_offset = 0;
  std::uint64_t ordinals_offset = 0;
  const std::uint64_t names_bytes =
      static_cast<std::uint64_t>(directory.NumberOfNames) *
      sizeof(std::uint32_t);
  const std::uint64_t ordinals_bytes =
      static_cast<std::uint64_t>(directory.NumberOfNames) *
      sizeof(std::uint16_t);
  if (names_bytes != 0) {
    if (!MapRva(out.sections, image.size(), directory.AddressOfNames,
                names_bytes, names_offset)) {
      return fail("AddressOfNames is not backed by file bytes");
    }
    if (!MapRva(out.sections, image.size(), directory.AddressOfNameOrdinals,
                ordinals_bytes, ordinals_offset)) {
      return fail("AddressOfNameOrdinals is not backed by file bytes");
    }
  }

  std::vector<std::string> name_by_index(directory.NumberOfFunctions);
  for (std::uint32_t i = 0; i < directory.NumberOfNames; ++i) {
    std::uint32_t name_rva = 0;
    std::uint16_t index = 0;
    if (!ReadStruct(image,
                    names_offset +
                        static_cast<std::uint64_t>(i) * sizeof(name_rva),
                    name_rva)) {
      return fail("truncated AddressOfNames entry");
    }
    if (!ReadStruct(image,
                    ordinals_offset +
                        static_cast<std::uint64_t>(i) * sizeof(index),
                    index)) {
      return fail("truncated AddressOfNameOrdinals entry");
    }
    if (index >= directory.NumberOfFunctions) {
      return fail("name ordinal index out of range");
    }
    std::uint64_t name_offset = 0;
    if (!MapRva(out.sections, image.size(), name_rva, 1, name_offset)) {
      return fail("export name RVA is not file-backed");
    }
    std::string name;
    if (!ReadString(image, name_offset, kMaxExportNameLen, name)) {
      return fail("unterminated export name");
    }
    name_by_index[index] = std::move(name);
  }

  const std::uint64_t forwarder_begin = export_dir_entry.VirtualAddress;
  const std::uint64_t forwarder_end =
      forwarder_begin + static_cast<std::uint64_t>(export_dir_entry.Size);

  out.exports.reserve(directory.NumberOfFunctions);
  for (std::uint32_t i = 0; i < directory.NumberOfFunctions; ++i) {
    std::uint32_t function_rva = 0;
    if (!ReadStruct(image,
                    functions_offset +
                        static_cast<std::uint64_t>(i) * sizeof(function_rva),
                    function_rva)) {
      return fail("truncated AddressOfFunctions entry");
    }
    if (function_rva == 0)
      continue; // unused ordinal slot

    PeExportSymbol symbol;
    symbol.name = name_by_index[i];
    symbol.ordinal = directory.Base + i;
    symbol.rva = function_rva;

    const std::uint64_t value = function_rva;
    if (value >= forwarder_begin && value < forwarder_end) {
      std::uint64_t target_offset = 0;
      if (!MapRva(out.sections, image.size(), function_rva, 1, target_offset)) {
        return fail("forwarder RVA is not file-backed");
      }
      if (!ReadString(image, target_offset, kMaxForwarderLen,
                      symbol.forward_target)) {
        return fail("unterminated forwarder name");
      }
      symbol.forwarder = true;
    }
    out.exports.push_back(std::move(symbol));
  }

  return true;
}

} // namespace fenv
