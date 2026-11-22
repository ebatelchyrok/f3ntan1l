// tools/live_probe/um_oracle.cpp
//
// READ-ONLY live memory oracle for the Source 2 UserMessage (UM) registry.
//
// Purpose: resolve the CDOTAUserMsg id -> implementation-name mapping without
// hooks, injection, or process mutation. It opens the target with
// PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ only (never VM_WRITE,
// never CREATE_THREAD), enumerates module bases through Toolhelp32, and performs
// bounded, fault-closed reads of the UM table described in
// docs/dota_internals/actuation_paths.md section 2:
//
//   client: RVA 0x3EE4560 (VA 0x183EE4560), stride 0x20, 171 entries
//   server: RVA 0x30E55D0 (VA 0x1830E55D0) neighbourhood for 471/472
//
// Addresses live here as *experiment inputs* supplied on the command line, not
// as SDK constants: nothing under sdk/include or plugins/ learns them, and the
// generated headers stay pattern/Schema-driven per AGENTS.md.
//
// Every read is independent: a failed ReadProcessMemory marks that individual
// field as unreadable instead of aborting or retrying, so a stale table slot
// can never produce bogus data silently.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>

namespace {

constexpr size_t kMaxStringProbe = 96;   // bounded ASCII probe per pointer
constexpr size_t kMinPrintableRun = 4;   // "Looks like a name" threshold
constexpr size_t kMaxRows = 4096;        // hard row bound for a single run

struct Remote {
  HANDLE process = nullptr;

  bool Attach(DWORD pid) {
    process = ::OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ,
                            FALSE, pid);
    return process != nullptr;
  }
  ~Remote() {
    if (process)
      ::CloseHandle(process);
  }
  // Fault-closed read: returns false instead of partial/exception on failure.
  bool Read(uint64_t address, void *dst, size_t size) const noexcept {
    if (!process || !dst || size == 0)
      return false;
    SIZE_T got = 0;
    return ::ReadProcessMemory(process, reinterpret_cast<const void *>(address),
                               dst, size, &got) != FALSE && got == size;
  }
};

struct ModuleInfo {
  uint64_t base = 0;
  uint64_t size = 0;
};

bool FindModule(DWORD pid, const char *name, ModuleInfo *out) {
  HANDLE snap = ::CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
  if (snap == INVALID_HANDLE_VALUE)
    return false;
  MODULEENTRY32W entry{};
  entry.dwSize = sizeof(entry);
  bool found = false;
  if (::Module32FirstW(snap, &entry)) {
    do {
      char narrow[MAX_MODULE_NAME32 + 1]{};
      ::WideCharToMultiByte(CP_UTF8, 0, entry.szModule, -1, narrow,
                            static_cast<int>(sizeof(narrow)), nullptr, nullptr);
      if (::_stricmp(narrow, name) == 0) {
        out->base = reinterpret_cast<uint64_t>(entry.modBaseAddr);
        out->size = static_cast<uint64_t>(entry.modBaseSize);
        found = true;
        break;
      }
    } while (::Module32NextW(snap, &entry));
  }
  ::CloseHandle(snap);
  return found;
}

bool IsPrintableAscii(int c) {
  return c >= 0x20 && c < 0x7F;
}

// Returns true when at least kMinPrintableRun consecutive printable bytes were
// seen before a NUL; prints the run. Never throws, never reads past bound.
bool ProbeAscii(const Remote &remote, uint64_t address, char *storage,
                size_t storage_size) {
  ::memset(storage, 0, storage_size);
  if (!remote.Read(address, storage, storage_size - 1))
    return false;
  size_t run = 0;
  size_t best = 0;
  bool terminated = false;
  for (size_t i = 0; i < storage_size - 1; ++i) {
    const int c = static_cast<unsigned char>(storage[i]);
    if (c == 0) {
      terminated = true;
      break;
    }
    if (IsPrintableAscii(c)) {
      ++run;
      if (run > best)
        best = run;
    } else {
      run = 0;
    }
  }
  if (!terminated && best < kMinPrintableRun)
    return false;
  if (best < kMinPrintableRun)
    return false;
  return true;
}

// Raw hex+ascii dump for one region: used when decoding a struct layout whose
// field offsets are byte-granular (12-byte vectors, byte flags) and the qword
// view would hide them.
void PrintRaw(const Remote &remote, uint64_t address, size_t size) {
  uint8_t bytes[0x100]{};
  const size_t take = size < sizeof(bytes) ? size : sizeof(bytes);
  std::printf("[0x%016llX] %s\n", static_cast<unsigned long long>(address),
              take == 0 ? "(empty)" : "");
  for (size_t row = 0; row < take; row += 16) {
    const size_t span = (take - row) < 16 ? (take - row) : 16;
    uint8_t line[16]{};
    if (!remote.Read(address + row, line, span)) {
      std::printf("  0x%08zX  (unreadable)\n", row);
      continue;
    }
    char hex[16 * 3 + 1]{};
    char text[17]{};
    for (size_t i = 0; i < span; ++i) {
      std::snprintf(hex + i * 3, 4, "%02X ", line[i]);
      text[i] = (line[i] >= 0x20 && line[i] < 0x7F)
                    ? static_cast<char>(line[i])
                    : '.';
    }
    std::printf("  0x%08zX  %-48s %s\n", row, hex, text);
  }
}

void PrintEntry(const Remote &remote, uint64_t table, size_t index, size_t stride) {
  const uint64_t row = table + static_cast<uint64_t>(index) * stride;
  uint8_t bytes[0x40]{};
  const size_t take = stride < sizeof(bytes) ? stride : sizeof(bytes);
  const bool ok = remote.Read(row, bytes, take);
  std::printf("[%3zu] row=0x%016llX %s", index,
              static_cast<unsigned long long>(row), ok ? "" : "(unreadable)");
  if (!ok) {
    std::printf("\n");
    return;
  }

  // Raw 8-byte words: the table mixes ids, counts and pointers, so print all of
  // them and mark which ones resolve to printable ASCII.
  const size_t words = take / 8;
  for (size_t w = 0; w < words; ++w) {
    uint64_t value = 0;
    ::memcpy(&value, bytes + w * 8, 8);
    std::printf(" [%zu]=0x%016llX", w, static_cast<unsigned long long>(value));
  }
  // Also show the low dwords, which is where small message ids live.
  for (size_t w = 0; w < words; ++w) {
    uint32_t lo = 0;
    ::memcpy(&lo, bytes + w * 8, 4);
    if (lo != 0 && lo < 100000u)
      std::printf(" d%zu=%u", w, lo);
  }

  char text[kMaxStringProbe]{};
  for (size_t w = 0; w < words; ++w) {
    uint64_t value = 0;
    ::memcpy(&value, bytes + w * 8, 8);
    // Only user-space canonical pointers are worth probing.
    if (value < 0x10000ull || value > 0x00007FFFFFFFFFFFull)
      continue;
    if (ProbeAscii(remote, value, text, sizeof(text)))
      std::printf(" s%zu=\"%.*s\"", w, static_cast<int>(kMaxStringProbe - 1), text);
  }
  std::printf("\n");
}

uint64_t ParseHex(const char *text) {
  if (!text)
    return 0;
  if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    return ::strtoull(text + 2, nullptr, 16);
  return ::strtoull(text, nullptr, 0);
}

void Usage() {
  std::fprintf(stderr,
               "usage: um_oracle --pid <pid> --module <client.dll|server.dll>\n"
               "                 --rva <hex> [--count <n>] [--stride <hex>]\n"
               "                 [--chain] [--expect-vtable-rva <hex>]\n"
               "                 [--expect-module <dll>] [--abs <hex>] [--raw]\n"
               "\n"
               "  --chain               after the table dump, read the qword at\n"
               "                        module+rva as a pointer, then read the\n"
               "                        qword at that address (one dereference).\n"
               "  --expect-vtable-rva   with --chain, compare the dereferenced\n"
               "                        qword against module+this RVA (or\n"
               "                        --expect-module+this RVA) and print\n"
               "                        MATCH/MISMATCH (identity proof).\n"
               "  --abs                 read at an absolute address instead of\n"
               "                        module+rva.\n"
               "  --raw                 print raw hex+ascii rows instead of\n"
               "                        qword/pointer analysis (for struct decode).\n"
               "  --expect-module       with --expect-vtable-rva, resolve the\n"
               "                        expected vtable against this module\n"
               "                        instead of --module (needed when the\n"
               "                        instance lives in another module).\n");
}

} // namespace

int main(int argc, char **argv) {
  DWORD pid = 0;
  const char *module_name = nullptr;
  uint64_t rva = 0;
  size_t count = 32;
  size_t stride = 0x20;
  bool chain = false;
  uint64_t expect_vtable_rva = 0;
  bool has_expect = false;
  uint64_t absolute = 0;
  bool has_absolute = false;
  bool raw = false;
  const char *expect_module = nullptr;

  for (int i = 1; i < argc; ++i) {
    const char *a = argv[i];
    auto next = [&](const char *) -> const char * {
      return (i + 1 < argc) ? argv[++i] : nullptr;
    };
    if (::strcmp(a, "--chain") == 0) {
      chain = true;
    } else if (::strcmp(a, "--raw") == 0) {
      raw = true;
    } else if (::strcmp(a, "--abs") == 0) {
      const char *v = next(a);
      if (!v) { Usage(); return 2; }
      absolute = ParseHex(v);
      has_absolute = true;
    } else if (::strcmp(a, "--expect-vtable-rva") == 0) {
      const char *v = next(a);
      if (!v) { Usage(); return 2; }
      expect_vtable_rva = ParseHex(v);
      has_expect = true;
      chain = true;
    } else if (::strcmp(a, "--expect-module") == 0) {
      expect_module = next(a);
      if (!expect_module) { Usage(); return 2; }
      has_expect = true;
      chain = true;
    } else if (::strcmp(a, "--pid") == 0) {
      const char *v = next(a);
      if (!v) { Usage(); return 2; }
      pid = static_cast<DWORD>(::strtoul(v, nullptr, 10));
    } else if (::strcmp(a, "--module") == 0) {
      module_name = next(a);
      if (!module_name) { Usage(); return 2; }
    } else if (::strcmp(a, "--rva") == 0) {
      const char *v = next(a);
      if (!v) { Usage(); return 2; }
      rva = ParseHex(v);
    } else if (::strcmp(a, "--count") == 0) {
      const char *v = next(a);
      if (!v) { Usage(); return 2; }
      count = static_cast<size_t>(::strtoul(v, nullptr, 0));
    } else if (::strcmp(a, "--stride") == 0) {
      const char *v = next(a);
      if (!v) { Usage(); return 2; }
      stride = static_cast<size_t>(ParseHex(v));
    } else if (::strcmp(a, "--help") == 0 || ::strcmp(a, "-h") == 0) {
      Usage();
      return 0;
    } else {
      std::fprintf(stderr, "unknown argument: %s\n", a);
      Usage();
      return 2;
    }
  }

  if (!pid || stride < 8 || (!has_absolute && (!module_name || !rva))) {
    Usage();
    return 2;
  }
  if (count > kMaxRows)
    count = kMaxRows;

  ModuleInfo mod{};
  uint64_t table = 0;
  if (has_absolute) {
    // Absolute addressing: the caller already resolved the address from a prior
    // run. A module is optional and only used for vtable expectations.
    table = absolute;
    if (module_name)
      FindModule(pid, module_name, &mod);
    std::printf("pid=%lu abs=0x%016llX count=%zu stride=0x%zX\n",
                static_cast<unsigned long>(pid),
                static_cast<unsigned long long>(table), count, stride);
  } else {
    if (!FindModule(pid, module_name, &mod)) {
      std::fprintf(stderr, "module not found in pid %lu: %s\n",
                   static_cast<unsigned long>(pid), module_name);
      return 3;
    }
    table = mod.base + rva;
    std::printf("pid=%lu module=%s base=0x%016llX size=0x%llX rva=0x%llX "
                "table=0x%016llX count=%zu stride=0x%zX\n",
                static_cast<unsigned long>(pid), module_name,
                static_cast<unsigned long long>(mod.base),
                static_cast<unsigned long long>(mod.size),
                static_cast<unsigned long long>(rva),
                static_cast<unsigned long long>(table), count, stride);
    if (rva >= mod.size) {
      std::fprintf(stderr, "rva outside module image (rva=0x%llX size=0x%llX)\n",
                   static_cast<unsigned long long>(rva),
                   static_cast<unsigned long long>(mod.size));
      return 4;
    }
  }

  Remote remote{};
  if (!remote.Attach(pid)) {
    std::fprintf(stderr, "OpenProcess(VM_READ) failed: %lu\n",
                 static_cast<unsigned long>(::GetLastError()));
    return 5;
  }

  size_t readable = 0;
  for (size_t i = 0; i < count; ++i) {
    const uint64_t row = table + static_cast<uint64_t>(i) * stride;
    uint8_t probe[8]{};
    if (!remote.Read(row, probe, sizeof(probe)))
      continue;
    ++readable;
    if (raw)
      PrintRaw(remote, row, stride);
    else
      PrintEntry(remote, table, i, stride);
  }
  std::printf("summary: rows=%zu readable=%zu\n", count, readable);

  if (chain) {
    // One dereference: module+rva holds a pointer to an object; the first qword
    // of that object is its vtable. This proves global -> instance -> vtable
    // identity without calling into the engine.
    uint64_t object = 0;
    if (!remote.Read(table, &object, sizeof(object))) {
      std::printf("chain: primary pointer at 0x%016llX unreadable\n",
                  static_cast<unsigned long long>(table));
      return 6;
    }
    std::printf("chain: global=0x%016llX -> object=0x%016llX\n",
                static_cast<unsigned long long>(table),
                static_cast<unsigned long long>(object));

    if (object < 0x10000ull) {
      std::printf("chain: object pointer is null/low; no dereference\n");
      return 0;
    }
    uint64_t vtable = 0;
    if (!remote.Read(object, &vtable, sizeof(vtable))) {
      std::printf("chain: object 0x%016llX unreadable (stale or not built yet)\n",
                  static_cast<unsigned long long>(object));
      return 0;
    }
    std::printf("chain: object->vtable=0x%016llX\n",
                static_cast<unsigned long long>(vtable));

    if (has_expect) {
      // The --module name resolves the table; the expected vtable may live in
      // a different module (MapUtils: server registry, host implementation).
      ModuleInfo expect_mod = mod;
      const char *expect_name = expect_module ? expect_module : module_name;
      if (expect_name && !FindModule(pid, expect_name, &expect_mod)) {
        std::fprintf(stderr, "expect module not found in pid %lu: %s\n",
                     static_cast<unsigned long>(pid), expect_name);
        return 3;
      }
      const uint64_t expected = expect_mod.base + expect_vtable_rva;
      const bool match = vtable == expected;
      std::printf("chain: expected vtable=0x%016llX (%s+0x%llX) -> %s\n",
                  static_cast<unsigned long long>(expected),
                  expect_name ? expect_name : "(abs)",
                  static_cast<unsigned long long>(expect_vtable_rva),
                  match ? "MATCH" : "MISMATCH");
      return match ? 0 : 7;
    }
  }
  return 0;
}
