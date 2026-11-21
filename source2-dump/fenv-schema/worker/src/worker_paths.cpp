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
  if (path.empty())
    return false;
  std::FILE *file = ::_wfopen(path.c_str(), L"wb");
  if (file == nullptr)
    return false;
  const std::size_t written = std::fwrite(text.data(), 1, text.size(), file);
  const int closed = std::fclose(file);
  return written == text.size() && closed == 0;
}

} // namespace fenv::worker
