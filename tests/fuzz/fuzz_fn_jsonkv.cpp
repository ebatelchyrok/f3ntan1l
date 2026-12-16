// SAM-186: libFuzzer/AFL++ harness for the fn::json + fn::kv parsers
// (SAX/Dom, KeyValues1, KV3 — sdk/include/fn/json.hpp, fn/kv.hpp).
//
// Header-only targets: builds on Windows/MSVC and on Linux with clang
// (-fsanitize=fuzzer,address -I sdk/include). Dual mode like
// fuzz_proto_view.cpp: LLVMFuzzerTestOneInput for engines, standalone main
// with embedded regression seeds + bounded mutation loop for CI short runs.
// The standalone main compiles only with -DFUZZ_FN_JSONKV_STANDALONE:
// clang does not define FUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION by itself,
// so a negative guard links two mains under -fsanitize=fuzzer.
// A newly found crasher becomes a regression: paste its bytes into
// kRegressionCases below.
//
// Properties (all must hold on every input, no crash/no hang by design):
//   json: Parse is deterministic; a parsed tree re-emits (WriteDoc) to a
//     text that re-parses to the same tree (JsonWriter comma slots cover
//     the full parser depth: 32 containers + leaf, see kWriteBackMaxDepth).
//   kv1: ParseKeyValues is deterministic; emit -> parse -> emit is a
//     text fixpoint.
//   kv3: ParseKv3 is deterministic; a parsed tree re-emits (WriteKv3) to
//     a text that re-parses to the same tree.
// Bounds: inputs past 64 KiB are truncated; node/arena caps fail closed
// with Overflow (no allocation, no recursion past 32 levels).

#include <fn/json.hpp>
#include <fn/kv.hpp>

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

// shortcut: inputs past 64 KiB are truncated; configs are far smaller.
constexpr size_t kMaxInput = 64u << 10;

[[noreturn]] void Fail(const char *what, const uint8_t *data, size_t size) {
  std::fprintf(stderr, "fuzz_fn_jsonkv FAIL: %s (size=%zu)\n", what, size);
  std::fprintf(stderr, "first bytes:");
  for (size_t i = 0; i < size && i < 32; ++i)
    std::fprintf(stderr, " %02x", data[i]);
  std::fprintf(stderr, "\n");
  std::fflush(stderr);
  std::abort();
}

// Unbounded buffer for JsonWriter (the harness may use CRT/STL: only
// sdk/include and plugins/ are CRT-free, tests are not).
struct FuzzBuf {
  std::string s;
  FuzzBuf &Append(std::string_view v) {
    s.append(v);
    return *this;
  }
  FuzzBuf &AppendInt(int64_t v) {
    s += std::to_string(v);
    return *this;
  }
  FuzzBuf &AppendUInt(uint64_t v) {
    s += std::to_string(v);
    return *this;
  }
};

bool DocEqual(const fn::json::Doc<64, 4096> &a, uint32_t na,
              const fn::json::Doc<64, 4096> &b, uint32_t nb) {
  const fn::json::Node *x = a.At(na);
  const fn::json::Node *y = b.At(nb);
  if (x == nullptr || y == nullptr)
    return x == y;
  if (x->type != y->type || x->key != y->key || x->str != y->str ||
      x->integer != y->integer || x->boolean != y->boolean)
    return false;
  if (std::memcmp(&x->number, &y->number, sizeof(double)) != 0)
    return false;
  if (a.Children(na) != b.Children(nb))
    return false;
  for (uint32_t i = 0, n = a.Children(na); i < n; ++i)
    if (!DocEqual(a, a.ChildAt(na, i), b, b.ChildAt(nb, i)))
      return false;
  return true;
}

uint32_t DocDepth(const fn::json::Doc<64, 4096> &d, uint32_t n) {
  uint32_t sub = 0;
  for (uint32_t i = 0, c = d.Children(n); i < c; ++i) {
    const uint32_t k = DocDepth(d, d.ChildAt(n, i));
    if (k > sub)
      sub = k;
  }
  return sub + 1;
}

// Deepest tree the parser/DomBuilder accept: 32 nested containers
// (kMaxDepth) plus a leaf. WriteDoc/WriteKv3 must round-trip all of it.
constexpr uint32_t kWriteBackMaxDepth = 33;

void FuzzOne(const uint8_t *data, size_t size) {
  if (size > kMaxInput)
    size = kMaxInput;
  const std::string_view text(reinterpret_cast<const char *>(data), size);

  // --- JSON: determinism + write-back stability.
  {
    fn::json::Doc<64, 4096> a, b;
    const auto ea = a.Parse(text);
    const auto eb = b.Parse(text);
    if (ea.code != eb.code)
      Fail("non-deterministic json error", data, size);
    if (ea.code == fn::json::Err::None) {
      if (!DocEqual(a, a.Root(), b, b.Root()))
        Fail("non-deterministic json tree", data, size);
      if (DocDepth(a, a.Root()) <= kWriteBackMaxDepth) {
        FuzzBuf out;
        fn::JsonWriter<FuzzBuf> jw(out);
        fn::json::WriteDoc(jw, a, a.Root());
        fn::json::Doc<64, 4096> c;
        if (c.Parse(out.s).code != fn::json::Err::None)
          Fail("json write-back unparseable", data, size);
        if (!DocEqual(a, a.Root(), c, c.Root()))
          Fail("json write-back unstable", data, size);
      }
    }
  }

  // --- KV1: determinism + emit fixpoint.
  {
    fn::json::Doc<64, 4096> a, b;
    const auto ea = fn::ParseKeyValues(a, text);
    const auto eb = fn::ParseKeyValues(b, text);
    if (ea.code != eb.code)
      Fail("non-deterministic kv1 error", data, size);
    if (ea.code == fn::json::Err::None) {
      if (!DocEqual(a, a.Root(), b, b.Root()))
        Fail("non-deterministic kv1 tree", data, size);
      FuzzBuf t1;
      fn::WriteKeyValues(a, t1);
      fn::json::Doc<64, 4096> c;
      if (fn::ParseKeyValues(c, t1.s).code != fn::json::Err::None)
        Fail("kv1 write-back unparseable", data, size);
      FuzzBuf t2;
      fn::WriteKeyValues(c, t2);
      if (t1.s != t2.s)
        Fail("kv1 emit not a fixpoint", data, size);
    }
  }

  // --- KV3: determinism + write-back stability.
  {
    fn::json::Doc<64, 4096> a, b;
    const auto ea = fn::ParseKv3(a, text);
    const auto eb = fn::ParseKv3(b, text);
    if (ea.code != eb.code)
      Fail("non-deterministic kv3 error", data, size);
    if (ea.code == fn::json::Err::None) {
      if (!DocEqual(a, a.Root(), b, b.Root()))
        Fail("non-deterministic kv3 tree", data, size);
      if (DocDepth(a, a.Root()) <= kWriteBackMaxDepth) {
        FuzzBuf out;
        fn::WriteKv3(a, out);
        fn::json::Doc<64, 4096> c;
        if (fn::ParseKv3(c, out.s).code != fn::json::Err::None)
          Fail("kv3 write-back unparseable", data, size);
        if (!DocEqual(a, a.Root(), c, c.Root()))
          Fail("kv3 write-back unstable", data, size);
      }
    }
  }
}

uint64_t XorShift64(uint64_t &s) {
  s ^= s << 13;
  s ^= s >> 7;
  s ^= s << 17;
  return s;
}

// Valid seeds built by hand (parsed by all three grammars where possible).
std::vector<std::vector<uint8_t>> ValidSeeds() {
  const char *seeds[] = {
      "{}",
      "[]",
      "null",
      "123",
      "-0.0",
      "1e308",
      "\"s\"",
      "{\"a\":1,\"b\":[true,null],\"s\":\"x\\\"y\\\\z\\n\\t\"}",
      "{\"u\":\"A\\u00e9\\uD83D\\uDE00\",\"d\":1.7976931348623157e308}",
      "{\"n\":{\"n\":{\"n\":{\"n\":{\"n\":{\"n\":1}}}}}}",
      "\"root\"\n{\n\"k\" \"v\"\n\"sub\"\n{\n\"0\" \"x\"\n}\n}\n",
      "\"a\" \"b\\\\c\\\"d\" // comment\n\"e\"\n{\n\"f\" \"g\"\n}\n",
      "<!-- kv3 encoding:text:version{fn-kv3:1} -->\n{\"a\":1}",
      "<!-- kv3 encoding:text:version{fn-kv3:1} -->\n[1,2,{\"k\":null}]",
  };
  std::vector<std::vector<uint8_t>> out;
  for (const char *s : seeds)
    out.emplace_back(s, s + std::strlen(s));
  return out;
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  FuzzOne(data, size);
  return 0;
}

#ifdef FUZZ_FN_JSONKV_STANDALONE

namespace {

const std::vector<std::vector<uint8_t>> kRegressionCases = {
    {},
    {'"'},
    {'"', 'a', '"', ':', '}'},
    {'"', 'a', '"', ':', '"', '\\', 'u', '1', '2', 'z', 'z', '"', '}'},
    {'"', '\\', 'u', 'D', '8', '0', '0', '"'},
    {'{', '"', 'n', '"', ':', '1', 'e', '9', '9', '9', '}'},
    {'"', 'a', '"', ' ', '"', 'b'},
    {'"', 'a', '"', '\n', '{', '\n', '"', 'b', '"', ' ', '"', 'c', '"', '\n'},
    {'<', '!', '-', '-', ' ', 'x', ' ', '-', '-', '>', '\n', '{', '}'},
    {'"', 'a', '"', ' ', '"', 'u', 'n', 't', 'e', 'r', 'm', 'i', 'n', 'a',
     't', 'e', 'd'},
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
  // Deep nesting past the 32-level cap (TooDeep, no stack growth).
  {
    std::string deep;
    for (int i = 0; i < 40; ++i)
      deep += "{\"a\":";
    deep += "1";
    for (int i = 0; i < 40; ++i)
      deep += "}";
    FuzzOne(reinterpret_cast<const uint8_t *>(deep.data()), deep.size());
    ++ran;
    std::string deep_kv;
    for (int i = 0; i < 40; ++i)
      deep_kv += "\"k\"\n{\n";
    for (int i = 0; i < 40; ++i)
      deep_kv += "}\n";
    FuzzOne(reinterpret_cast<const uint8_t *>(deep_kv.data()),
            deep_kv.size());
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
  std::printf("fuzz_fn_jsonkv ok: %llu inputs\n", (unsigned long long)ran);
  return 0;
}

#endif // FUZZ_FN_JSONKV_STANDALONE
