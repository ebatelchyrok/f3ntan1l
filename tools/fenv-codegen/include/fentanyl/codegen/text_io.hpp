#pragma once
#ifndef FENTANYL_CODEGEN_TEXT_IO_HPP
#define FENTANYL_CODEGEN_TEXT_IO_HPP

// File helpers for the host-side tool.
//
// Everything returns false plus an error string instead of throwing: the tool
// is built with /EHsc- and never uses exceptions for control flow. All reads
// are binary, so no CRLF translation can alter the bytes the deterministic
// writer and the fingerprint see.

#include <filesystem>
#include <string>
#include <string_view>

namespace fentanyl::codegen {

namespace fs = std::filesystem;

bool PathIsFile(const fs::path &path) noexcept;
bool PathIsDirectory(const fs::path &path) noexcept;

// Binary read of the whole file.
bool ReadFileBytes(const fs::path &path, std::string &out, std::string &error);

// Binary read followed by SanitizeUtf8 (Python `errors="ignore"` semantics).
bool ReadTextFileUtf8(const fs::path &path, std::string &out,
                      std::string &error);

// Writes bytes with LF endings. Creates parent directories if needed.
bool WriteFileBytes(const fs::path &path, std::string_view bytes,
                    std::string &error);

// Python text-mode newline translation (CRLF/CR -> LF). Used when comparing
// against a committed baseline, because the prototype reads it with
// `read_text()`; generated output is always written with LF regardless.
std::string NormalizeNewlines(std::string_view text);

// Narrow native spelling for diagnostics; never part of generated artifacts.
std::string PathForLog(const fs::path &path);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_TEXT_IO_HPP
