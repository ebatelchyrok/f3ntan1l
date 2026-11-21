/**
 * fenv-schema — module probe (implementation)
 */
#include "module_probe.hpp"

#include "pe_exports.hpp"

#include <algorithm>
#include <cctype>
#include <map>
#include <utility>

namespace fenv {
namespace {

constexpr std::uint32_t kSectionExecutable =
    0x20000000; // IMAGE_SCN_MEM_EXECUTE

std::string LowerAscii(std::string text) {
  for (char &c : text) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return text;
}

// UTF-8 view of a path: independent of the ANSI code page, so the emitted
// `meta.scan_root` does not depend on the host locale.
std::string Utf8String(const std::filesystem::path &path) {
  const std::u8string utf8 = path.u8string();
  return std::string(reinterpret_cast<const char *>(utf8.data()), utf8.size());
}

bool IsAsciiDigit(char c) { return c >= '0' && c <= '9'; }

bool IsAsciiAlpha(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool HasAsciiUpper(const std::string &text) {
  for (char c : text) {
    if (c >= 'A' && c <= 'Z')
      return true;
  }
  return false;
}

bool IsIdentifier(const std::string &text) {
  if (text.empty())
    return false;
  const char first = text.front();
  if (first != '_' && !IsAsciiAlpha(first))
    return false;
  for (char c : text) {
    if (c != '_' && !IsAsciiAlpha(c) && !IsAsciiDigit(c))
      return false;
  }
  return true;
}

bool IsIdentByte(std::byte value) {
  const unsigned char c = std::to_integer<unsigned char>(value);
  return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
         (c >= 'A' && c <= 'Z') || c == '_';
}

// Source 2 interface names are identifiers that contain at least one uppercase
// letter. Requiring that filters lowercase look-alikes such as "ends_with_000".
bool InterfacePrefixOk(const std::string &prefix) {
  return !prefix.empty() && IsIdentifier(prefix) && HasAsciiUpper(prefix);
}

// Collects interface-like strings from one non-executable section.
void ScanSectionStrings(const std::vector<std::byte> &image,
                        const PeSection &section, const ProbeOptions &options,
                        std::map<std::string, InterfaceSource> &out) {
  if (options.max_candidate_len == 0)
    return;
  if (section.raw_offset >= image.size())
    return;
  const std::uint64_t begin = section.raw_offset;
  const std::uint64_t length =
      std::min<std::uint64_t>(section.raw_size, image.size() - begin);
  const std::uint64_t end = begin + length;

  std::uint64_t i = begin;
  while (i < end) {
    if (!IsIdentByte(image[i])) {
      ++i;
      continue;
    }
    // Only accept a run that starts a NUL-delimited string.
    if (i != begin && std::to_integer<unsigned char>(image[i - 1]) != 0) {
      ++i;
      continue;
    }

    const std::uint64_t start = i;
    while (i < end && IsIdentByte(image[i]) &&
           (i - start) < options.max_candidate_len) {
      ++i;
    }
    const std::uint64_t run_length = i - start;
    const bool terminated =
        i < end && std::to_integer<unsigned char>(image[i]) == 0;
    if (!terminated || run_length < options.min_candidate_len) {
      if (i == start)
        ++i; // guarantee forward progress
      continue;
    }

    std::string candidate(reinterpret_cast<const char *>(image.data() + start),
                          static_cast<std::size_t>(run_length));
    InterfaceSource source = InterfaceSource::StringSuffix;
    if (IsInterfaceSuffixName(candidate)) {
      source = InterfaceSource::StringSuffix;
    } else if (IsInterfaceVersionWordName(candidate)) {
      source = InterfaceSource::StringVersionWord;
    } else {
      continue;
    }

    const auto existing = out.find(candidate);
    if (existing == out.end()) {
      out.emplace(std::move(candidate), source);
    } else if (static_cast<int>(source) < static_cast<int>(existing->second)) {
      existing->second = source;
    }
  }
}

// Adds an explicit name discovered outside of string scanning (PE export).
void AddNameCandidate(std::map<std::string, InterfaceSource> &out,
                      const std::string &name, InterfaceSource source) {
  if (name.empty())
    return;
  const auto existing = out.find(name);
  if (existing == out.end()) {
    out.emplace(name, source);
  } else if (static_cast<int>(source) < static_cast<int>(existing->second)) {
    existing->second = source;
  }
}

} // namespace

bool IsInterfaceSuffixName(const std::string &name) {
  if (!IsIdentifier(name))
    return false;
  if (name.size() < 5)
    return false; // shortest form: "X_001"
  const std::size_t underscore = name.size() - 4;
  if (name[underscore] != '_')
    return false;
  for (std::size_t i = underscore + 1; i < name.size(); ++i) {
    if (!IsAsciiDigit(name[i]))
      return false;
  }
  return InterfacePrefixOk(name.substr(0, underscore));
}

bool IsInterfaceVersionWordName(const std::string &name) {
  if (!IsIdentifier(name))
    return false;
  constexpr char kMarker[] = "Version";
  const std::size_t pos = name.rfind(kMarker);
  if (pos == std::string::npos || pos == 0)
    return false;
  const std::size_t digits_begin = pos + sizeof(kMarker) - 1;
  // `pos` is the start of "Version", so digits_begin can sit exactly one past
  // the end ("AVersion"): compare before subtracting to avoid an unsigned
  // underflow that would wave the name through.
  if (digits_begin >= name.size() || name.size() - digits_begin < 3)
    return false;
  for (std::size_t i = digits_begin; i < name.size(); ++i) {
    if (!IsAsciiDigit(name[i]))
      return false;
  }
  return InterfacePrefixOk(name.substr(0, pos));
}

ProbeReport ProbeDirectory(const std::filesystem::path &bin_dir,
                           const ProbeOptions &options) {
  ProbeReport report;
  report.ir.meta.scan_root = Utf8String(bin_dir);

  std::error_code ec;
  if (!std::filesystem::is_directory(bin_dir, ec) || ec) {
    report.fatal = true;
    report.fatal_error = "not a directory: " + Utf8String(bin_dir);
    return report;
  }

  std::vector<std::filesystem::path> dll_files;
  std::filesystem::directory_iterator it(bin_dir, ec);
  const std::filesystem::directory_iterator end;
  if (ec) {
    report.fatal = true;
    report.fatal_error =
        "cannot enumerate " + Utf8String(bin_dir) + ": " + ec.message();
    return report;
  }
  for (; it != end; it.increment(ec)) {
    if (ec)
      break;
    std::error_code entry_ec;
    if (!it->is_regular_file(entry_ec) || entry_ec)
      continue;
    if (LowerAscii(it->path().extension().string()) != ".dll")
      continue;
    dll_files.push_back(it->path());
  }
  report.dll_files_found = static_cast<std::uint32_t>(dll_files.size());

  // Deterministic iteration order, independent of the filesystem.
  std::sort(dll_files.begin(), dll_files.end(),
            [](const std::filesystem::path &a, const std::filesystem::path &b) {
              const std::string left = LowerAscii(a.filename().string());
              const std::string right = LowerAscii(b.filename().string());
              if (left != right)
                return left < right;
              return a.filename().string() < b.filename().string();
            });

  std::vector<std::string> allow;
  allow.reserve(options.only_modules.size());
  for (const std::string &name : options.only_modules) {
    allow.push_back(LowerAscii(name));
  }

  for (const std::filesystem::path &path : dll_files) {
    const std::string file_name = path.filename().string();
    if (!allow.empty()) {
      const std::string lower = LowerAscii(file_name);
      if (std::find(allow.begin(), allow.end(), lower) == allow.end())
        continue;
    }

    std::vector<std::byte> image;
    std::string error;
    if (!LoadFile(path, image, error)) {
      report.failures.push_back({file_name, error});
      continue;
    }

    PeExports pe;
    if (!ParsePeExports(image, file_name, pe, error)) {
      report.failures.push_back({file_name, error});
      continue;
    }

    ModuleIR module;
    module.name = file_name;
    module.export_name = pe.export_name;
    module.arch = pe.arch;
    module.machine = pe.machine;
    module.pe_timestamp = pe.timestamp;
    module.size_of_image = pe.size_of_image;
    module.checksum = pe.checksum;
    module.file_size = pe.file_size;

    std::map<std::string, InterfaceSource> candidates;

    for (const PeExportSymbol &symbol : pe.exports) {
      ExportIR entry;
      entry.module = module.name;
      entry.name = symbol.name;
      entry.ordinal = symbol.ordinal;
      entry.rva = symbol.rva;
      entry.forwarder = symbol.forwarder;
      entry.forward_target = symbol.forward_target;
      report.ir.exports.push_back(std::move(entry));

      if (IsInterfaceSuffixName(symbol.name) ||
          IsInterfaceVersionWordName(symbol.name)) {
        AddNameCandidate(candidates, symbol.name, InterfaceSource::ExportName);
      }
    }

    if (options.scan_embedded_strings) {
      for (const PeSection &section : pe.sections) {
        if ((section.characteristics & kSectionExecutable) != 0)
          continue; // skip .text
        ScanSectionStrings(image, section, options, candidates);
      }
    }

    for (const auto &[name, source] : candidates) {
      InterfaceIR entry;
      entry.module = module.name;
      entry.name = name;
      entry.source = source;
      report.ir.interfaces.push_back(std::move(entry));
    }

    module.export_count = static_cast<std::uint32_t>(pe.exports.size());
    module.interface_count = static_cast<std::uint32_t>(candidates.size());
    report.ir.modules.push_back(std::move(module));
    ++report.modules_probed;
  }

  return report;
}

} // namespace fenv
