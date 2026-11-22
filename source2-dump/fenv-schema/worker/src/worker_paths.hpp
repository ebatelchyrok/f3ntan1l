/**
 * fenv-schema worker — `%TEMP%` paths shared with the host tool
 *
 * The host (`src/injector.cpp`, `TempPath`) resolves `%TEMP%` with
 * `GetTempPathW` and then waits on exactly that path. The worker must resolve
 * the same directory: `GetTempPathA` converts through the ANSI code page, so on
 * a profile whose `%TEMP%` is not representable there it either fails or yields
 * a different (short 8.3) spelling, and the host never sees
 * `fenv-ir.json`/`fenv-schema-done`. Files are therefore opened through the
 * wide CRT (`_wfopen`) using the wide path.
 */
#pragma once
#ifndef FENV_WORKER_PATHS_HPP
#define FENV_WORKER_PATHS_HPP

#include <cstddef>
#include <string>

namespace fenv::worker {

// `<GetTempPathW()>\file_name` (the API result already ends with a backslash).
// Returns an empty string when GetTempPathW fails or `file_name` is null.
std::wstring TempPathW(const wchar_t *file_name);

// Writes `text` to `path` as binary, truncating any previous content. Returns
// false when the path is empty, the file cannot be opened or the write is
// short.
bool WriteTextFileW(const std::wstring &path, const std::string &text);

// Writes raw bytes (descriptor blobs) to `path`.
bool WriteBinaryFileW(const std::wstring &path, const std::string &bytes);

// `<GetTempPathW()>\directory_name\file_name`, creating `directory_name` when
// it is absent. Returns an empty string on failure. An empty `file_name`
// resolves the directory itself (with a trailing backslash).
std::wstring TempSubdirectoryFileW(const wchar_t *directory_name,
                                   const wchar_t *file_name);

// Replaces every character that is not `[A-Za-z0-9._-]` with `_`, so a
// descriptor name can be used as a file name component.
std::string SanitizeFileName(const char *text);

} // namespace fenv::worker

#endif // FENV_WORKER_PATHS_HPP
