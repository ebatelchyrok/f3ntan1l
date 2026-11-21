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

namespace fenv::worker {
namespace {

bool g_enabled = true;
std::FILE *g_file = nullptr;

} // namespace

void SetLogEnabled(bool enabled) { g_enabled = enabled; }

bool LogEnabled() { return g_enabled; }

void LogInit(const char *name) {
  if (!g_enabled || g_file != nullptr)
    return;

  char temp_dir[MAX_PATH] = {};
  if (::GetTempPathA(MAX_PATH, temp_dir) == 0)
    return;

  char path[MAX_PATH] = {};
  std::snprintf(path, sizeof(path), "%s%s.log", temp_dir, name);
  g_file = std::fopen(path, "w");
}

void LogShutdown() {
  if (g_file != nullptr) {
    std::fclose(g_file);
    g_file = nullptr;
  }
}

void LogLine(const char *format, ...) {
  if (!g_enabled)
    return;

  char buffer[1024];
  va_list args;
  va_start(args, format);
  const int written = std::vsnprintf(buffer, sizeof(buffer), format, args);
  va_end(args);
  if (written <= 0)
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
