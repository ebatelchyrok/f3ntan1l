/**
 * fenv-schema - Steam library discovery (implementation)
 */
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include "game_locate.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iterator>
#include <string_view>

namespace fenv {
namespace {

constexpr char kEnvBinDir[] = "FENTANYL_DOTA2_BIN_DIR";

std::string LowerAscii(std::string text) {
  for (char &c : text) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return text;
}

std::string Utf8FromWide(const std::wstring &text) {
  if (text.empty())
    return {};
  const int needed = ::WideCharToMultiByte(CP_UTF8, 0, text.data(),
                                           static_cast<int>(text.size()),
                                           nullptr, 0, nullptr, nullptr);
  if (needed <= 0)
    return {};
  std::string out(static_cast<std::size_t>(needed), '\0');
  ::WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        out.data(), needed, nullptr, nullptr);
  return out;
}

std::wstring WideFromUtf8(std::string_view text) {
  if (text.empty())
    return {};
  const int needed = ::MultiByteToWideChar(
      CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
  if (needed <= 0)
    return {};
  std::wstring out(static_cast<std::size_t>(needed), L'\0');
  ::MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        out.data(), needed);
  return out;
}

bool ExistsNoThrow(const std::filesystem::path &path) {
  std::error_code ec;
  const bool exists = std::filesystem::exists(path, ec);
  return exists && !ec;
}

bool IsDirectoryNoThrow(const std::filesystem::path &path) {
  std::error_code ec;
  const bool is_dir = std::filesystem::is_directory(path, ec);
  return is_dir && !ec;
}

// `<library>\steamapps\common\dota 2 beta\game\bin\win64`, built component by
// component (a leading separator would make the path drive-relative).
std::filesystem::path DotaBinUnder(const std::filesystem::path &library) {
  return library / L"steamapps" / L"common" / L"dota 2 beta" / L"game" /
         L"bin" / L"win64";
}

std::wstring ReadRegistryString(HKEY root, const wchar_t *subkey,
                                const wchar_t *value) {
  wchar_t buffer[1024] = {};
  DWORD byte_size = sizeof(buffer);
  const LSTATUS status = ::RegGetValueW(root, subkey, value, RRF_RT_REG_SZ,
                                        nullptr, buffer, &byte_size);
  if (status != ERROR_SUCCESS)
    return {};
  const std::size_t max_chars = byte_size / sizeof(wchar_t);
  std::size_t length = 0;
  while (length < max_chars && buffer[length] != L'\0')
    ++length;
  return std::wstring(buffer, length);
}

std::vector<std::filesystem::path> SteamRoots(std::vector<std::string> &tried) {
  struct Candidate {
    HKEY root;
    const wchar_t *subkey;
    const wchar_t *value;
  };
  const Candidate candidates[] = {
      {HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath"},
      {HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Valve\\Steam",
       L"InstallPath"},
      {HKEY_LOCAL_MACHINE, L"SOFTWARE\\Valve\\Steam", L"InstallPath"},
  };

  std::vector<std::filesystem::path> roots;
  for (const Candidate &candidate : candidates) {
    const std::wstring value =
        ReadRegistryString(candidate.root, candidate.subkey, candidate.value);
    if (value.empty())
      continue;
    // Steam stores forward slashes here; std::filesystem accepts both.
    std::filesystem::path root(value);
    if (!IsDirectoryNoThrow(root))
      continue;
    if (std::find(roots.begin(), roots.end(), root) != roots.end())
      continue;
    tried.push_back("registry: " + Utf8FromWide(value));
    roots.push_back(std::move(root));
  }
  return roots;
}

std::string ReadTextFile(const std::filesystem::path &path) {
  std::ifstream stream(path, std::ios::binary);
  if (!stream)
    return {};
  return std::string((std::istreambuf_iterator<char>(stream)),
                     std::istreambuf_iterator<char>());
}

} // namespace

std::vector<std::filesystem::path>
ParseLibraryFolders(const std::string &vdf_text) {
  std::vector<std::filesystem::path> libraries;
  std::size_t i = 0;
  while (i < vdf_text.size()) {
    const std::size_t key_open = vdf_text.find('"', i);
    if (key_open == std::string::npos)
      break;
    const std::size_t key_close = vdf_text.find('"', key_open + 1);
    if (key_close == std::string::npos)
      break;
    const std::string key =
        vdf_text.substr(key_open + 1, key_close - key_open - 1);
    i = key_close + 1;

    // Skip whitespace, then require a quoted value.
    std::size_t cursor = i;
    while (cursor < vdf_text.size() &&
           std::isspace(static_cast<unsigned char>(vdf_text[cursor])) != 0) {
      ++cursor;
    }
    if (cursor >= vdf_text.size() || vdf_text[cursor] != '"')
      continue;

    std::string value;
    bool closed = false;
    for (std::size_t p = cursor + 1; p < vdf_text.size(); ++p) {
      const char c = vdf_text[p];
      if (c == '\\' && p + 1 < vdf_text.size()) {
        value.push_back(vdf_text[++p]);
        continue;
      }
      if (c == '"') {
        closed = true;
        i = p + 1;
        break;
      }
      value.push_back(c);
    }
    if (!closed)
      break;

    if (LowerAscii(key) == "path" && !value.empty()) {
      libraries.emplace_back(WideFromUtf8(value));
    }
  }
  return libraries;
}

LocateResult LocateDotaBinDir() {
  LocateResult result;

  // 1. Explicit override.
  wchar_t env_buffer[1024] = {};
  const DWORD env_length =
      ::GetEnvironmentVariableW(L"FENTANYL_DOTA2_BIN_DIR", env_buffer,
                                static_cast<DWORD>(std::size(env_buffer)));
  if (env_length > 0 && env_length < std::size(env_buffer)) {
    const std::filesystem::path candidate(env_buffer);
    std::string trail =
        "env " + std::string(kEnvBinDir) + ": " + Utf8FromWide(env_buffer);
    if (ExistsNoThrow(candidate / L"schemasystem.dll")) {
      result.tried.push_back(trail);
      result.bin_dir = candidate;
      return result;
    }
    result.tried.push_back(trail + " (no schemasystem.dll)");
  }

  // 2. Registry + libraryfolders.vdf.
  const std::vector<std::filesystem::path> roots = SteamRoots(result.tried);
  for (const std::filesystem::path &root : roots) {
    std::vector<std::filesystem::path> libraries;
    const std::filesystem::path vdf =
        root / L"steamapps" / L"libraryfolders.vdf";
    if (ExistsNoThrow(vdf)) {
      libraries = ParseLibraryFolders(ReadTextFile(vdf));
      result.tried.push_back("libraryfolders: " + Utf8FromWide(vdf.wstring()) +
                             " (" + std::to_string(libraries.size()) +
                             " libraries)");
    }
    libraries.push_back(root); // the Steam root itself is a library too

    for (const std::filesystem::path &library : libraries) {
      const std::filesystem::path candidate = DotaBinUnder(library);
      if (!IsDirectoryNoThrow(candidate))
        continue;
      if (!ExistsNoThrow(candidate / L"schemasystem.dll")) {
        result.tried.push_back("library without Dota 2: " +
                               Utf8FromWide(library.wstring()));
        continue;
      }
      result.bin_dir = candidate;
      result.tried.push_back("dota 2 bin: " +
                             Utf8FromWide(candidate.wstring()));
      return result;
    }
  }

  return result;
}

} // namespace fenv
