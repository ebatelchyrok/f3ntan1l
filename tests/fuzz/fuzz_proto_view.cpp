// SAM-99: libFuzzer/AFL++ harness for the protobuf-view parser
// (sdk/include/dota/proto_wire.hpp: WireReader + ProtoView).
//
// Header-only target: builds on Windows/MSVC and on Linux with clang
// (-fsanitize=fuzzer,address -I sdk/include). Dual mode like
// fuzz_coff_audit.cpp: LLVMFuzzerTestOneInput for engines, standalone main
// with embedded valid seeds + bounded mutation loop for CI short runs.
// The standalone main compiles only with -DFUZZ_PROTO_VIEW_STANDALONE:
// clang does not define FUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION by itself,
// so a negative guard links two mains under -fsanitize=fuzzer.
// A newly found crasher becomes a regression: paste its bytes into
// kRegressionCases below.

#include <dota/proto_wire.hpp>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#if defined(_WIN32)
#include <Windows.h>
#else
#include <chrono>
#include <filesystem>
#endif

namespace {

using dota::proto::ProtoView;
using dota::proto::Tag;
using dota::proto::WireReader;
using dota::proto::WireType;
using dota::proto::WireWriter;

// Field numbers exercised on every input (small + a large legal one).
constexpr uint32_t kFields[] = {1, 2, 3, 7, 15, 100, 2047, (1u << 29) - 1};

// shortcut: inputs past 64 KiB are truncated; game messages are far smaller.
constexpr size_t kMaxInput = 64u << 10;

[[noreturn]] void Fail(const char *what, const uint8_t *data, size_t size) {
  std::fprintf(stderr, "fuzz_proto_view FAIL: %s (size=%zu)\n", what, size);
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
  const ProtoView v(data, size);
  const bool ok1 = v.Valid();
  // Determinism: identical bytes, identical verdict.
  const ProtoView v2(data, size);
  if (v2.Valid() != ok1)
    Fail("non-deterministic Valid()", data, size);
  // Cross-check: a valid message must be fully consumable by a raw
  // WireReader Next/Skip walk (two independent code paths, same verdict).
  if (ok1) {
    WireReader r(data, size);
    Tag tag{};
    while (!r.Done()) {
      if (!r.Next(tag) || !r.Skip(tag))
        Fail("Valid() but raw walk fails", data, size);
    }
    if (r.Remaining() != 0)
      Fail("raw walk left bytes", data, size);
  }
  // Every getter must fail closed and be deterministic on every input.
  for (uint32_t f : kFields) {
    uint64_t u64a = 0xDEADu, u64b = 0xDEADu;
    uint32_t u32a = 0xDEADu, u32b = 0xDEADu;
    const uint8_t *ptra = nullptr, *ptrb = nullptr;
    size_t lena = 0, lenb = 0;
    const ProtoView w(data, size); // second view over the same bytes
    if (v.FindVarint(f, u64a) != w.FindVarint(f, u64b) || u64a != u64b)
      Fail("non-deterministic FindVarint", data, size);
    if (v.FindVarint32(f, u32a) != w.FindVarint32(f, u32b) || u32a != u32b)
      Fail("non-deterministic FindVarint32", data, size);
    if (v.FindFixed32(f, u32a) != w.FindFixed32(f, u32b) || u32a != u32b)
      Fail("non-deterministic FindFixed32", data, size);
    if (v.FindFixed64(f, u64a) != w.FindFixed64(f, u64b) || u64a != u64b)
      Fail("non-deterministic FindFixed64", data, size);
    const bool ea = v.FindBytes(f, ptra, lena);
    const bool eb = w.FindBytes(f, ptrb, lenb);
    if (ea != eb || ptra != ptrb || lena != lenb)
      Fail("non-deterministic FindBytes", data, size);
    if (ea && (lena > size || ptra < data || ptra + lena > data + size))
      Fail("FindBytes out of bounds", data, size);
  }
}

uint64_t XorShift64(uint64_t &s) {
  s ^= s << 13;
  s ^= s >> 7;
  s ^= s << 17;
  return s;
}

// Valid seeds built with the real WireWriter (varint/fixed/len/nested).
std::vector<std::vector<uint8_t>> ValidSeeds() {
  std::vector<std::vector<uint8_t>> seeds;
  {
    uint8_t buf[256];
    WireWriter w(buf, sizeof(buf));
    w.WriteTag(1, WireType::Varint);
    w.WriteVarint(150);
    w.WriteTag(2, WireType::Fixed32);
    w.WriteFixed32(0xDEADBEEFu);
    w.WriteTag(3, WireType::Fixed64);
    w.WriteFixed64(0x0123456789ABCDEFull);
    const char nested[] = "\x08\x96\x01"; // field 1, varint 150
    w.WriteTag(4, WireType::Len);
    w.WriteBytes(nested, sizeof(nested) - 1);
    if (w.Ok())
      seeds.emplace_back(buf, buf + w.Size());
  }
  {
    uint8_t buf[64];
    WireWriter w(buf, sizeof(buf));
    w.WriteTag(100, WireType::Varint);
    w.WriteVarint(1);
    w.WriteTag(100, WireType::Varint); // repeated: last wins
    w.WriteVarint(2);
    w.WriteTag(7, WireType::Len);
    w.WriteBytes("", 0);
    if (w.Ok())
      seeds.emplace_back(buf, buf + w.Size());
  }
  seeds.emplace_back(); // empty message is valid
  return seeds;
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  FuzzOne(data, size);
  return 0;
}

#ifdef FUZZ_PROTO_VIEW_STANDALONE

namespace {

const std::vector<std::vector<uint8_t>> kRegressionCases = {
    {},
    {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
     0x01}, // 10-byte varint overflow
    {0x08},                                     // tag without value
    {0x3B},                                     // wire type 3 (groups): invalid
    {0x3D, 0x01},                               // fixed32 truncated
    {0x22, 0xFF, 0x01},                         // len past end
};

uint64_t NowMs() {
#if defined(_WIN32)
  return GetTickCount64();
#else
  using namespace std::chrono;
  return (uint64_t)duration_cast<milliseconds>(
             steady_clock::now().time_since_epoch())
      .count();
#endif
}

std::vector<uint8_t> ReadFile(const char *path) {
  std::vector<uint8_t> out;
  FILE *f = nullptr;
#if defined(_WIN32)
  if (fopen_s(&f, path, "rb") != 0)
    return out;
#else
  f = std::fopen(path, "rb");
  if (!f)
    return out;
#endif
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
  uint64_t seconds = 20, iters = 20000, rng = 0x9E3779B9u;
  std::vector<std::string> corpus_paths;
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    if (a == "--seconds" && i + 1 < argc)
      seconds = std::strtoull(argv[++i], nullptr, 10);
    else if (a == "--iters" && i + 1 < argc)
      iters = std::strtoull(argv[++i], nullptr, 10);
    else if (a == "--seed" && i + 1 < argc)
      rng = std::strtoull(argv[++i], nullptr, 10);
    else
      corpus_paths.push_back(a);
  }

  uint64_t ran = 0;
  for (const auto &c : kRegressionCases) {
    FuzzOne(c.data(), c.size());
    ++ran;
  }
  std::vector<std::vector<uint8_t>> seeds = ValidSeeds();
  seeds.insert(seeds.end(), kRegressionCases.begin(), kRegressionCases.end());
  for (const auto &p : corpus_paths) {
#if !defined(_WIN32)
    std::error_code ec;
    if (std::filesystem::is_directory(p, ec)) {
      for (const auto &e : std::filesystem::directory_iterator(p, ec)) {
        if (!e.is_regular_file(ec))
          continue;
        auto bytes = ReadFile(e.path().c_str());
        if (!bytes.empty()) {
          FuzzOne(bytes.data(), bytes.size());
          ++ran;
          seeds.push_back(std::move(bytes));
        }
      }
    } else {
      auto bytes = ReadFile(p.c_str());
      if (!bytes.empty()) {
        FuzzOne(bytes.data(), bytes.size());
        ++ran;
        seeds.push_back(std::move(bytes));
      }
    }
#else
    auto bytes = ReadFile(p.c_str());
    if (!bytes.empty()) {
      FuzzOne(bytes.data(), bytes.size());
      ++ran;
      seeds.push_back(std::move(bytes));
    }
#endif
  }
  const uint64_t t0 = NowMs();
  std::vector<uint8_t> buf;
  for (uint64_t i = 0; i < iters; ++i) {
    if (seconds > 0 && NowMs() - t0 >= seconds * 1000)
      break;
    const auto &s = seeds[(size_t)(XorShift64(rng) % seeds.size())];
    buf = s;
    if (!buf.empty()) {
      switch (XorShift64(rng) % 4) {
      case 0:
        buf[(size_t)(XorShift64(rng) % buf.size())] =
            (uint8_t)XorShift64(rng);
        break;
      case 1:
        buf.resize((size_t)(XorShift64(rng) % (buf.size() + 1)));
        break;
      case 2:
        buf.insert(buf.begin() + (XorShift64(rng) % (buf.size() + 1)),
                   (uint8_t)XorShift64(rng));
        break;
      default: {
        const auto &t = seeds[(size_t)(XorShift64(rng) % seeds.size())];
        if (!t.empty() && buf.size() + 4 <= kMaxInput) {
          const size_t at = (size_t)(XorShift64(rng) % (buf.size() + 1));
          for (int k = 0; k < 4; ++k)
            buf.insert(buf.begin() + at, t[(size_t)(XorShift64(rng) % t.size())]);
        }
        break;
      }
      }
    } else {
      buf.push_back((uint8_t)XorShift64(rng));
    }
    FuzzOne(buf.data(), buf.size());
    ++ran;
  }
  std::printf("fuzz_proto_view ok: %llu inputs\n", (unsigned long long)ran);
  return 0;
}

#endif // FUZZ_PROTO_VIEW_STANDALONE
