// SAM-99: libFuzzer/AFL++ harness for CoffLoader (.obj validation).
//
// Entry point is the stable C ABI FentanylCoffAuditBuffer (host DLL), the
// same hook the SDK test-suite uses — the harness never links host internals.
// Builds two ways:
//   * libFuzzer/AFL++: clang -fsanitize=fuzzer,address ... (defines
//     FUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION, libFuzzer provides main).
//   * Standalone (MSVC, CI short run): normal main below feeds the embedded
//     regression vectors, then corpus files, then a bounded deterministic
//     mutation loop (--seconds/--iters).
// Corpus = real built plugin .obj files (just fuzz-short collects them from
// buck-out); no binaries are committed. A newly found crasher becomes a
// regression: paste its bytes into kRegressionCases below.

#include <Windows.h>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace {

int (*g_audit)(const void *data, size_t size, char *err_buf,
               size_t err_cap) = nullptr;

// host::CoffLoader::AuditCode (host/include/host_core.hpp):
// Ok..WritableExecutable (SAM-159 appended W+X as 11, never renumber).
constexpr int kAuditCodeMax = 11;
// shortcut: inputs past 1 MiB are truncated; real plugin objects are far
// smaller, larger inputs only slow the loop. Raise for the scheduled run.
constexpr size_t kMaxInput = 1u << 20;

[[noreturn]] void Fail(const char *what, const uint8_t *data, size_t size) {
  std::fprintf(stderr, "fuzz_coff_audit FAIL: %s (size=%zu)\n", what, size);
  std::fprintf(stderr, "first bytes:");
  for (size_t i = 0; i < size && i < 32; ++i)
    std::fprintf(stderr, " %02x", data[i]);
  std::fprintf(stderr, "\n");
  std::fflush(stderr);
  std::abort();
}

void FuzzOne(const uint8_t *data, size_t size) {
  if (size > kMaxInput)
    size = kMaxInput;
  char err1[256]{}, err2[256]{};
  const int c1 = g_audit(data, size, err1, sizeof(err1));
  if (c1 < 0 || c1 > kAuditCodeMax)
    Fail("audit code out of range", data, size);
  if (err1[sizeof(err1) - 1] != '\0')
    Fail("err buffer not terminated", data, size);
  // Determinism: same bytes must audit the same way twice.
  const int c2 = g_audit(data, size, err2, sizeof(err2));
  if (c1 != c2 || std::strcmp(err1, err2) != 0)
    Fail("non-deterministic audit", data, size);
}

uint64_t XorShift64(uint64_t &s) {
  s ^= s << 13;
  s ^= s >> 7;
  s ^= s << 17;
  return s;
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  FuzzOne(data, size);
  return 0;
}

#ifndef FUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION

namespace {

// Past crashers, kept as regression vectors (empty = placeholder slot).
const std::vector<std::vector<uint8_t>> kRegressionCases = {
    {},                                     // empty input
    {0x4D, 0x5A, 0x00},                     // MZ stub, not COFF
    {0x64, 0x86, 0x01, 0x00},               // AMD64 machine, truncated header
    {0x4C, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // i386 machine
};

std::vector<uint8_t> ReadFile(const std::filesystem::path &p) {
  std::vector<uint8_t> out;
  FILE *f = nullptr;
  if (_wfopen_s(&f, p.c_str(), L"rb") != 0 || !f)
    return out;
  uint8_t buf[65536];
  size_t n = 0;
  while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) {
    if (out.size() + n > kMaxInput) {
      out.insert(out.end(), buf, buf + (kMaxInput - out.size()));
      break;
    }
    out.insert(out.end(), buf, buf + n);
  }
  std::fclose(f);
  return out;
}

} // namespace

int main(int argc, char **argv) {
  const char *host_dll = nullptr;
  const char *seconds_arg = nullptr;
  const char *iters_arg = nullptr;
  const char *seed_arg = nullptr;
  std::vector<std::string> corpus_paths;
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    if (a == "--host-dll" && i + 1 < argc)
      host_dll = argv[++i];
    else if (a == "--seconds" && i + 1 < argc)
      seconds_arg = argv[++i];
    else if (a == "--iters" && i + 1 < argc)
      iters_arg = argv[++i];
    else if (a == "--seed" && i + 1 < argc)
      seed_arg = argv[++i];
    else
      corpus_paths.push_back(a);
  }
  if (!host_dll) {
    std::fprintf(stderr, "usage: fuzz_coff_audit --host-dll <path> "
                         "[--seconds N] [--iters N] [--seed N] [corpus...]\n");
    return 2;
  }
  HMODULE mod = LoadLibraryA(host_dll);
  if (!mod) {
    std::fprintf(stderr, "cannot load host dll: %s\n", host_dll);
    return 2;
  }
  g_audit = reinterpret_cast<decltype(g_audit)>(
      GetProcAddress(mod, "FentanylCoffAuditBuffer"));
  if (!g_audit) {
    std::fprintf(stderr, "host dll has no FentanylCoffAuditBuffer\n");
    return 2;
  }

  uint64_t seconds = seconds_arg ? std::strtoull(seconds_arg, nullptr, 10) : 20;
  uint64_t iters = iters_arg ? std::strtoull(iters_arg, nullptr, 10) : 20000;
  uint64_t rng = seed_arg ? std::strtoull(seed_arg, nullptr, 10) : 0x9E3779B9u;

  uint64_t ran = 0;
  for (const auto &c : kRegressionCases) {
    FuzzOne(c.data(), c.size());
    ++ran;
  }
  // nullptr input must fail closed, never crash (mirrors suite 21b).
  {
    char err[256]{};
    const int c = g_audit(nullptr, 0, err, sizeof(err));
    if (c < 0 || c > kAuditCodeMax || err[sizeof(err) - 1] != '\0')
      Fail("nullptr input misbehaved", nullptr, 0);
    ++ran;
  }

  std::vector<std::vector<uint8_t>> seeds = kRegressionCases;
  for (const auto &p : corpus_paths) {
    std::error_code ec;
    if (std::filesystem::is_directory(p, ec)) {
      for (const auto &e : std::filesystem::directory_iterator(p, ec)) {
        if (!e.is_regular_file(ec))
          continue;
        auto bytes = ReadFile(e.path());
        if (!bytes.empty()) {
          FuzzOne(bytes.data(), bytes.size());
          ++ran;
          seeds.push_back(std::move(bytes));
        }
      }
    } else {
      auto bytes = ReadFile(p);
      if (!bytes.empty()) {
        FuzzOne(bytes.data(), bytes.size());
        ++ran;
        seeds.push_back(std::move(bytes));
      }
    }
  }
  if (seeds.empty())
    seeds.emplace_back();

  const uint64_t t0 = GetTickCount64();
  std::vector<uint8_t> buf;
  for (uint64_t i = 0; i < iters; ++i) {
    if (seconds > 0 && GetTickCount64() - t0 >= seconds * 1000)
      break;
    const auto &s = seeds[XorShift64(rng) % seeds.size()];
    buf = s;
    if (!buf.empty()) {
      switch (XorShift64(rng) % 4) {
      case 0: // byte flip
        buf[XorShift64(rng) % buf.size()] =
            static_cast<uint8_t>(XorShift64(rng));
        break;
      case 1: // truncation
        buf.resize(XorShift64(rng) % (buf.size() + 1));
        break;
      case 2: // insertion
        buf.insert(buf.begin() + (XorShift64(rng) % (buf.size() + 1)),
                   static_cast<uint8_t>(XorShift64(rng)));
        break;
      default: { // splice from another seed
        const auto &t = seeds[XorShift64(rng) % seeds.size()];
        if (!t.empty() && buf.size() + 8 <= kMaxInput) {
          const size_t at = XorShift64(rng) % (buf.size() + 1);
          const size_t n = (size_t)(XorShift64(rng) % 8) + 1;
          for (size_t k = 0; k < n; ++k)
            buf.insert(buf.begin() + at, t[XorShift64(rng) % t.size()]);
        }
        break;
      }
      }
    } else {
      buf.push_back(static_cast<uint8_t>(XorShift64(rng)));
    }
    FuzzOne(buf.data(), buf.size());
    ++ran;
  }
  std::printf("fuzz_coff_audit ok: %llu inputs\n",
              (unsigned long long)ran);
  return 0;
}

#endif // FUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION
