/**
 * fenv-schema worker — `%TEMP%` paths shared with the host tool
 * (implementation)
 */
#include "worker_paths.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include <cstdio>

namespace fenv::worker {

std::wstring TempPathW(const wchar_t *file_name) {
  if (file_name == nullptr)
    return {};

  // GetTempPathW returns the required length (excluding the terminator) when
  // the buffer is too small, so a 32K buffer plus the length check covers both
  // failure modes without a second probe call.
  std::wstring buffer(32768, L'\0');
  const DWORD length =
      ::GetTempPathW(static_cast<DWORD>(buffer.size()), buffer.data());
  if (length == 0 || static_cast<std::size_t>(length) >= buffer.size())
    return {};
  buffer.resize(length);
  buffer.append(file_name);
  return buffer;
}

bool WriteTextFileW(const std::wstring &path, const std::string &text) {
  return WriteBinaryFileW(path, text);
}

bool WriteBinaryFileW(const std::wstring &path, const std::string &bytes) {
  if (path.empty())
    return false;
  std::FILE *file = ::_wfopen(path.c_str(), L"wb");
  if (file == nullptr)
    return false;
  const std::size_t written =
      bytes.empty() ? 0 : std::fwrite(bytes.data(), 1, bytes.size(), file);
  const int closed = std::fclose(file);
  return written == bytes.size() && closed == 0;
}

std::wstring TempSubdirectoryFileW(const wchar_t *directory_name,
                                   const wchar_t *file_name) {
  if (directory_name == nullptr || *directory_name == L'\0')
    return {};
  std::wstring directory = TempPathW(directory_name);
  if (directory.empty())
    return {};
  if (directory.back() != L'\\')
    directory.push_back(L'\\');
  // ERROR_ALREADY_EXISTS means the directory is usable; only a hard failure
  // (access denied, disk gone) is reported.
  if (!::CreateDirectoryW(directory.c_str(), nullptr) &&
      ::GetLastError() != ERROR_ALREADY_EXISTS) {
    return {};
  }
  if (file_name != nullptr)
    directory.append(file_name);
  return directory;
}

std::string SanitizeFileName(const char *text) {
  std::string out;
  if (text == nullptr)
    return out;
  for (const char *cursor = text; *cursor != '\0'; ++cursor) {
    const char c = *cursor;
    const bool safe = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                      (c >= '0' && c <= '9') || c == '.' || c == '_' ||
                      c == '-';
    out.push_back(safe ? c : '_');
  }
  return out;
}

} // namespace fenv::worker
