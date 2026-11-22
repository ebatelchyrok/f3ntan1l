/**
 * fenv-schema worker — loaded-module enumeration
 *
 * Read-only enumeration of the host process module list. The worker uses the
 * loaded image range for two things: the schema type-scope lookup key (the
 * engine expects the module file name) and the RTTI scan window.
 */
#pragma once
#ifndef FENV_WORKER_MODULE_LIST_HPP
#define FENV_WORKER_MODULE_LIST_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace fenv::worker {

struct LoadedModule {
  std::string name; // file name only, e.g. "client.dll"
  std::string path; // full path as reported by the loader
  std::uintptr_t base = 0;
  std::size_t size = 0;
};

// Enumerates the host process modules. Returns an empty vector when the API
// fails; the caller treats that as "nothing to dump" rather than guessing.
std::vector<LoadedModule> ListLoadedModules();

// Case-insensitive lookup by file name (e.g. "client.dll"). Returns nullptr
// when the image is not loaded; callers must treat that as "probe unavailable"
// instead of substituting another module.
const LoadedModule *FindLoadedModule(const std::vector<LoadedModule> &modules,
                                     const char *name);

// True for images under a `\Windows\` directory. Those never carry game schema
// data and are skipped by the RTTI pass (same heuristic as the reference).
bool IsSystemModulePath(const std::string &path);

} // namespace fenv::worker

#endif // FENV_WORKER_MODULE_LIST_HPP
