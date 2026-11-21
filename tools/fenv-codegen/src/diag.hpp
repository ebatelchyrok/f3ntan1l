#pragma once
#ifndef FENTANYL_CODEGEN_DIAG_HPP
#define FENTANYL_CODEGEN_DIAG_HPP

// Diagnostics sink.
//
// Degraded inputs (missing dump, unreadable VPK shard, absent fallback header)
// are warnings plus skip counters, never silent drops and never exceptions. The
// sink keeps insertion order so the two-process determinism check sees the same
// stderr sequence for identical inputs. Nothing here records wall-clock time,
// absolute paths beyond what the caller passes, or environment data.

#include <cstddef>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace fentanyl::codegen {

enum class Severity { Info, Warning, Error };

struct Diagnostic {
  Severity severity = Severity::Warning;
  std::string message;
};

class DiagSink {
public:
  void Info(std::string message) {
    rows_.push_back({Severity::Info, std::move(message)});
  }
  void Warn(std::string message) {
    rows_.push_back({Severity::Warning, std::move(message)});
  }
  void Error(std::string message) {
    rows_.push_back({Severity::Error, std::move(message)});
  }

  const std::vector<Diagnostic> &rows() const noexcept { return rows_; }

  std::size_t Count(Severity severity) const noexcept {
    std::size_t count = 0;
    for (const Diagnostic &row : rows_) {
      if (row.severity == severity) {
        ++count;
      }
    }
    return count;
  }

  std::size_t errors() const noexcept { return Count(Severity::Error); }

  void PrintTo(std::FILE *stream, const char *tool) const {
    for (const Diagnostic &row : rows_) {
      const char *label = "INFO";
      switch (row.severity) {
      case Severity::Warning:
        label = "WARN";
        break;
      case Severity::Error:
        label = "ERROR";
        break;
      case Severity::Info:
        break;
      }
      std::fprintf(stream, "[%s] %s: %s\n", tool, label, row.message.c_str());
    }
  }

private:
  std::vector<Diagnostic> rows_;
};

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_DIAG_HPP
