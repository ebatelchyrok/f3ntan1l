/**
 * fenv-schema worker — minimal file logger (implementation)
 *
 * Single dump thread only. Every line is flushed so a crash in the game keeps
 * the trace that led to it.
 */
#include "worker_log.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>

#include "worker_paths.hpp"

namespace fenv::worker {
namespace {

bool g_enabled = true;
std::FILE *g_file = nullptr;
LogSink g_sink = nullptr;
void *g_sink_context = nullptr;

} // namespace

void SetLogEnabled(bool enabled) { g_enabled = enabled; }

bool LogEnabled() { return g_enabled; }

void SetLogSink(LogSink sink, void *context) {
  g_sink = sink;
  g_sink_context = context;
}

void LogInit(const char *name) {
  if (!g_enabled || g_file != nullptr || name == nullptr)
    return;

  // Log names are compile-time ASCII identifiers; widening byte by byte keeps
  // the path identical to the host's wide `%TEMP%` resolution without a code
  // page conversion.
  std::wstring file_name(name, name + std::strlen(name));
  file_name += L".log";
  const std::wstring path = TempPathW(file_name.c_str());
  if (path.empty())
    return;
  g_file = ::_wfopen(path.c_str(), L"w");
}

void LogShutdown() {
  if (g_file != nullptr) {
    std::fclose(g_file);
    g_file = nullptr;
  }
}

void LogLine(const char *format, ...) {
  char buffer[1024];
  va_list args;
  va_start(args, format);
  const int written = std::vsnprintf(buffer, sizeof(buffer), format, args);
  va_end(args);
  if (written <= 0)
    return;

  if (g_sink != nullptr)
    g_sink(buffer, g_sink_context);
  if (!g_enabled)
    return;

  ::OutputDebugStringA(buffer);
  ::OutputDebugStringA("\n");

  if (g_file != nullptr) {
    std::fputs(buffer, g_file);
    std::fputc('\n', g_file);
    std::fflush(g_file);
  }
}

} // namespace fenv::worker
