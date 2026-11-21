/**
 * fenv-schema - process lookup and manual-map DLL injection
 *
 * Ports the proven manual-map path of `source2-dump/dezlock-dump`
 * (`src/injector.cpp`) into the fenv-schema tool:
 *
 *   1. the worker DLL is parsed and validated as an untrusted x64 PE image;
 *   2. the image is allocated and written into the target process;
 *   3. a position-independent shellcode stub applies base relocations, resolves
 *      imports, runs TLS callbacks, registers `.pdata` with
 *      `RtlAddFunctionTable` (SEH) and calls `DllMain(DLL_PROCESS_ATTACH)`;
 *   4. an optional second stub releases the image later.
 *
 * Design rules:
 *   - no C++ exceptions, no RTTI and no CRT allocation inside the shellcode;
 *   - every byte range used by the shellcode is bounded by `SizeOfImage`;
 *   - the shellcode lives in its own code section (`fenvshl`) so the injector
 *     copies exactly the mapped code instead of guessing a function length.
 *
 * The manual map assumes the loader-visible system DLLs (`kernel32.dll`,
 * `ntdll.dll`) are mapped at the same address in both processes. That is the
 * normal per-boot layout for KnownDLLs, but it is verified before injection by
 * `SystemModuleBasesMatch` instead of being trusted.
 */
#pragma once
#ifndef FENV_INJECTOR_HPP
#define FENV_INJECTOR_HPP

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

namespace fenv::inject {

struct PeSection {
  std::string name;
  std::uint32_t virtual_address = 0;
  std::uint32_t virtual_size = 0;
  std::uint32_t raw_offset = 0;
  std::uint32_t raw_size = 0;
  std::uint32_t characteristics = 0;
};

struct PeDataDirectory {
  std::uint32_t rva = 0;
  std::uint32_t size = 0;
};

// A file image parsed with bounds-checked reads. `bytes` owns the file.
struct PeImage {
  std::filesystem::path path;
  std::vector<std::byte> bytes;

  std::uint16_t machine = 0;
  std::uint16_t characteristics = 0;
  std::uint32_t timestamp = 0;
  std::uint32_t size_of_headers = 0;
  std::uint32_t size_of_image = 0;
  std::uint32_t entry_point_rva = 0;
  std::uint64_t preferred_base = 0;

  PeDataDirectory relocations; // IMAGE_DIRECTORY_ENTRY_BASERELOC
  PeDataDirectory imports;     // IMAGE_DIRECTORY_ENTRY_IMPORT
  PeDataDirectory exceptions;  // IMAGE_DIRECTORY_ENTRY_EXCEPTION (.pdata)
  PeDataDirectory tls;         // IMAGE_DIRECTORY_ENTRY_TLS

  std::vector<PeSection> sections;

  // Parser bookkeeping, exposed so the self-test can mutate copies of a real
  // worker image and prove that validation rejects each malformed variant.
  std::uint32_t nt_offset = 0;
  std::uint32_t optional_offset = 0;
  std::uint32_t section_table_offset = 0;
  std::uint32_t data_dir_offset = 0;
  std::uint32_t data_dir_count = 0;
};

// Reads `path` and parses it as a PE image. Returns false with `error` on I/O
// failure or malformed headers; never maps or executes anything.
bool LoadPeImage(const std::filesystem::path &path, PeImage &out,
                 std::string &error);

// Validates the properties the manual map depends on: x64 DLL, page-aligned
// SizeOfImage, in-image sections/directories, file-backed relocation blocks,
// a usable entry point and a consistent `.pdata` table. Returns false with a
// diagnostic instead of leaving a partially valid image to the injector.
bool ValidatePeImage(const PeImage &image, std::string &error);

struct SelfTestCheck {
  std::string name;
  bool ok = false;
  std::string detail;
};

// Host-side verification of the injector without touching any game:
// worker path resolution, PE validation, synthetic malformed variants, the
// `fenvshl` shellcode section (size, entry offsets, position independence).
std::vector<SelfTestCheck> SelfTest(const std::filesystem::path &worker_path);

// `%TEMP%\file_name`; empty when GetTempPathW fails.
std::filesystem::path TempPath(const wchar_t *file_name);

struct WorkerLocation {
  std::filesystem::path path;     // empty when nothing was found
  std::vector<std::string> tried; // provenance trail, "origin: path"
};

// Resolves `fenv-schema-worker.dll` from, in order: an explicit `--worker`
// path, `$FENV_SCHEMA_WORKER`, the directory holding fenv-schema.exe, and the
// CMake build output directory baked in at configure time.
WorkerLocation ResolveWorkerDll(const std::filesystem::path &explicit_path);

// Case-insensitive executable-name lookup. Returns 0 when not running.
DWORD FindProcess(const std::wstring &image_name);

// True when the current process token is elevated (manual map into another
// process needs admin for a game that runs elevated).
bool IsProcessElevated();

// Compares the target's kernel32.dll / ntdll.dll base addresses with ours, the
// precondition the shellcode relies on for its function pointers.
bool SystemModuleBasesMatch(DWORD pid, std::string &detail);

struct InjectOptions {
  bool register_seh = true; // RtlAddFunctionTable for .pdata
  std::uint32_t thread_timeout_ms = 20000;
  std::vector<std::string> *log = nullptr; // optional step log
};

struct InjectResult {
  bool ok = false;
  std::string error;
  std::uint64_t image_base = 0;
  std::uint32_t shellcode_exit = 0;
  bool seh_registered = false;
};

// Manual-maps `image` into `pid` and runs DllMain. The image stays mapped: a
// manual map is not owned by the loader, so "unload" is an explicit decision
// (see ReleaseRemoteImage).
InjectResult Inject(DWORD pid, const PeImage &image,
                    const InjectOptions &options = {});

// Best-effort release of a manual-mapped image: waits `delay_ms` inside the
// target, unregisters the `.pdata` table, then calls VirtualFree. The delay is
// measured from the call, so callers should only use it after the worker
// signalled completion. Returns false with `error` when cleanup could not run.
bool ReleaseRemoteImage(DWORD pid, std::uint64_t image_base,
                        const PeImage &image, bool seh_registered,
                        std::uint32_t delay_ms, std::string &error);

} // namespace fenv::inject

#endif // FENV_INJECTOR_HPP
