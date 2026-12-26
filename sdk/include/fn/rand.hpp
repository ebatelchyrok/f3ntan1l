#pragma once

#include "fn/hash.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>

namespace fn {

class Pcg32 {
  uint64_t state_ = 0x853c49e6748fea9bULL;
  uint64_t inc_ = 0xda3e39cb94b95bdbULL;

public:
  constexpr Pcg32() noexcept = default;

  constexpr explicit Pcg32(uint64_t seed, uint64_t seq = 1ULL) noexcept {
    Seed(seed, seq);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr void Seed(uint64_t seed, uint64_t seq = 1ULL) noexcept {
    state_ = 0ULL;
    inc_ = (seq << 1) | 1ULL;
    NextU32();
    state_ += seed;
    NextU32();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t NextU32() noexcept {
    const uint64_t old = state_;
    state_ = old * 6364136223846793005ULL + inc_;
    const uint32_t xorshifted =
        static_cast<uint32_t>(((old >> 18) ^ old) >> 27);
    const uint32_t rot = static_cast<uint32_t>(old >> 59);
    return (xorshifted >> rot) | (xorshifted << ((rot == 0) ? 0 : (32 - rot)));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint64_t NextU64() noexcept {
    const uint64_t hi = static_cast<uint64_t>(NextU32());
    const uint64_t lo = static_cast<uint64_t>(NextU32());
    return (hi << 32) | lo;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float NextFloat01() noexcept {
    return static_cast<float>(NextU32() >> 8) * (1.0f / 16777216.0f);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float NextFloat(float lo, float hi) noexcept {
    return lo + (hi - lo) * NextFloat01();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t Range(uint32_t lo, uint32_t hi) noexcept {
    if (lo >= hi)
      return lo;
    const uint32_t n = hi - lo;
    return lo +
           static_cast<uint32_t>((static_cast<uint64_t>(NextU32()) * n) >> 32);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t RangeN(size_t n) noexcept {
    if (n == 0)
      return 0;
    if (n <= 0xFFFFFFFFULL) {
      return static_cast<size_t>(static_cast<uint32_t>(
          (static_cast<uint64_t>(NextU32()) * static_cast<uint64_t>(n)) >> 32));
    }
    return static_cast<size_t>(NextU64() % static_cast<uint64_t>(n));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename T>
  constexpr void
  Shuffle(std::span<T> s) noexcept(std::is_nothrow_move_constructible_v<T> &&
                                   std::is_nothrow_move_assignable_v<T>) {
    for (size_t i = s.size(); i > 1; --i) {
      const size_t j = RangeN(i);
      T tmp = std::move(s[i - 1]);
      s[i - 1] = std::move(s[j]);
      s[j] = std::move(tmp);
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint64_t Stream() const noexcept { return inc_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint64_t State() const noexcept { return state_; }
};

// Состояние генератора для сохранения в replay (тривиально копируемое).
struct RngState {
  uint64_t s[4]{};
};

// xoshiro256++ (SAM-185, план v3 F-13): быстрый детерминированный генератор
// для ветвей мира и сэмплирования. Явный сид, Fork("branch") даёт независимый
// поток ветки, Save/Load — детерминированный replay. Без <random>, без CRT.
class Rng {
  uint64_t s_[4]{};

  static constexpr uint64_t kGolden = 0x9E3779B97F4A7C15ULL;

  // What: циклический сдвиг влево (ядро xoshiro).
  // Low-level: два сдвига и or, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  static constexpr uint64_t RotL(uint64_t x, int k) noexcept {
    return (x << k) | (x >> (64 - k));
  }
  // What: один шаг splitmix64 (наполнение состояния из сида).
  // Low-level: xor-mul-xor над копией счётчика, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  static constexpr uint64_t SplitMix64(uint64_t z) noexcept {
    z += kGolden;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
  }
  // What: наполнение 4 слов состояния из сида (защита от нуля внутри).
  // Low-level: 4 x SplitMix64 + проверка всех-нулей, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr void Fill(uint64_t z) noexcept {
    for (int i = 0; i < 4; ++i) {
      z = SplitMix64(z);
      s_[i] = z;
    }
    if (s_[0] == 0u && s_[1] == 0u && s_[2] == 0u && s_[3] == 0u)
      s_[3] = 1u; // xoshiro застревает на нуле: запрещаем его конструкцией
  }

public:
  // Дефолт детерминированно сидирован фиксированной константой (не ноль):
  // нулевое состояние xoshiro256++ застревает навсегда (NextU64 всегда 0).
  constexpr Rng() noexcept : Rng(kGolden) {}

  constexpr explicit Rng(uint64_t seed) noexcept { Seed(seed); }

  // What: перезапуск потока с явным сидом.
  // Low-level: 4 x splitmix64 + защита от нулевого состояния.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr void Seed(uint64_t seed) noexcept { Fill(seed); }
  // What: следующее случайное uint64 (ядро xoshiro256++).
  // Low-level: ротации/xor над 4 словами состояния, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr uint64_t NextU64() noexcept {
    const uint64_t r = RotL(s_[0] + s_[3], 23) + s_[0];
    const uint64_t t = s_[1] << 17;
    s_[2] ^= s_[0];
    s_[3] ^= s_[1];
    s_[1] ^= s_[2];
    s_[0] ^= s_[3];
    s_[2] ^= t;
    s_[3] = RotL(s_[3], 45);
    return r;
  }
  // What: следующее случайное uint32 (старшие биты NextU64).
  // Low-level: один NextU64 + сдвиг, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr uint32_t NextU32() noexcept {
    return static_cast<uint32_t>(NextU64() >> 32);
  }
  // What: равномерное [0, 1) с 24 битами точности.
  // Low-level: старшие 24 бита NextU64, умноженные на 2^-24 в float32:
  // степень двойки точна, максимум (2^24-1)/2^24 < 1 строго.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float NextFloat01() noexcept {
    return static_cast<float>(NextU64() >> 40) * (1.0f / 16777216.0f);
  }
  // What: равномерное [lo, hi).
  // Low-level: NextFloat01, масштабированный на интервал.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float NextFloat(float lo, float hi) noexcept {
    return lo + (hi - lo) * NextFloat01();
  }
  // What: равномерное целое [lo, hi) без modulo-смещения.
  // Low-level: старший-битный multiply-high от NextU32 (как у Pcg32::Range).
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr uint32_t Range(uint32_t lo, uint32_t hi) noexcept {
    if (lo >= hi)
      return lo;
    const uint32_t n = hi - lo;
    return lo +
           static_cast<uint32_t>((static_cast<uint64_t>(NextU32()) * n) >> 32);
  }
  // What: равномерное целое [0, n) (n == 0 даёт 0; без modulo-смещения
  // при n <= 2^32, при большем n — остаток от NextU64 со смещением).
  // Low-level: multiply-high для n <= 2^32, иначе остаток от NextU64.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr size_t RangeN(size_t n) noexcept {
    if (n == 0)
      return 0;
    if (n <= 0xFFFFFFFFULL) {
      return static_cast<size_t>(static_cast<uint32_t>(
          (static_cast<uint64_t>(NextU32()) * static_cast<uint64_t>(n)) >> 32));
    }
    return static_cast<size_t>(NextU64() % static_cast<uint64_t>(n));
  }
  // What: независимый поток ветки: тот же branch даёт тот же поток.
  // Low-level: FNV-1a(branch) мешает состояние через splitmix64-наполнение.
  // Cost: без аллокаций; регистры.
  // Thread: any (родитель и ветка принадлежат вызывающему);
  // constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Rng Fork(std::string_view branch) const noexcept {
    Rng r;
    const uint64_t b = static_cast<uint64_t>(Fnv1a32(branch));
    r.Fill(s_[0] ^ (b * kGolden) ^ (s_[3] + (b | 1ULL)));
    return r;
  }
  // What: снимок состояния для replay.
  // Low-level: копия 4 слов, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr RngState Save() const noexcept {
    RngState st{};
    for (int i = 0; i < 4; ++i)
      st.s[i] = s_[i];
    return st;
  }
  // What: восстановление состояния из снимка.
  // Low-level: копия 4 слов + та же защита от нуля, что в Seed.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr void Load(RngState st) noexcept {
    for (int i = 0; i < 4; ++i)
      s_[i] = st.s[i];
    if (s_[0] == 0u && s_[1] == 0u && s_[2] == 0u && s_[3] == 0u)
      s_[3] = 1u;
  }
};

} // namespace fn

namespace fn::detail_smoke {

constexpr bool PcgDeterminismSmoke() {
  ::fn::Pcg32 a(42ULL, 54ULL);
  ::fn::Pcg32 b(42ULL, 54ULL);
  for (int i = 0; i < 4; ++i) {
    if (a.NextU32() != b.NextU32())
      return false;
  }
  return true;
}

constexpr bool PcgRangeSmoke() {
  ::fn::Pcg32 r(1234ULL, 1ULL);
  for (int i = 0; i < 16; ++i) {
    uint32_t v = r.Range(5u, 10u);
    if (v < 5u || v >= 10u)
      return false;
    float f = r.NextFloat01();
    if (f < 0.0f || f >= 1.0f)
      return false;
  }
  if (r.Range(7u, 7u) != 7u)
    return false;
  return true;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::PcgDeterminismSmoke(),
              "fn::Pcg32 determinism smoke");
static_assert(::fn::detail_smoke::PcgRangeSmoke(), "fn::Pcg32 range smoke");
static_assert(::fn::Pcg32(42ULL, 54ULL).NextU32() == 0xA15C02B7u,
              "fn::Pcg32 reference vector");

namespace fn::detail_smoke {

constexpr bool RngDeterminismSmoke() {
  ::fn::Rng a(42ULL);
  ::fn::Rng b(42ULL);
  for (int i = 0; i < 4; ++i) {
    if (a.NextU64() != b.NextU64())
      return false;
  }
  return true;
}

constexpr bool RngRangeSmoke() {
  ::fn::Rng r(1234ULL);
  for (int i = 0; i < 16; ++i) {
    uint32_t v = r.Range(5u, 10u);
    if (v < 5u || v >= 10u)
      return false;
    float f = r.NextFloat01();
    if (f < 0.0f || f >= 1.0f)
      return false;
  }
  if (r.Range(7u, 7u) != 7u)
    return false;
  if (r.RangeN(0u) != 0u)
    return false;
  return true;
}

constexpr bool RngForkSmoke() {
  ::fn::Rng r(99ULL);
  ::fn::Rng f1 = r.Fork("branch");
  ::fn::Rng f2 = r.Fork("branch");
  for (int i = 0; i < 4; ++i) {
    if (f1.NextU64() != f2.NextU64())
      return false; // тот же branch обязан дать тот же поток
  }
  // Save/Load продолжает поток с того же места.
  ::fn::Rng g(7ULL);
  (void)g.NextU64();
  const ::fn::RngState st = g.Save();
  const uint64_t want = g.NextU64();
  ::fn::Rng h(7ULL);
  (void)h.NextU64();
  h.Load(st);
  return h.NextU64() == want;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::RngDeterminismSmoke(),
              "fn::Rng determinism smoke");
static_assert(::fn::detail_smoke::RngRangeSmoke(), "fn::Rng range smoke");
static_assert(::fn::detail_smoke::RngForkSmoke(), "fn::Rng fork/save smoke");
