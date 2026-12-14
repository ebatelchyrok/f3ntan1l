// snapshot_filter.cpp — SAM-124: хост-реализация верба
// Snapshot_FilterUnits (fused SoA-фильтр над снапшотом).
//
// Только хост: COFF-таргетам сюда нельзя (интринсики + cpuid).
// Выбор ядра — по cpuid при первом вызове (кэшируется): AVX2-ядро на
// fn::f32x8, если TU собран с /arch:AVX2 И CPU его поддерживает, иначе
// SSE2-ядро SDK (dota::simd::FilterRows) с тем же результатом бит-в-бит.
// FMA нигде не используется (одиночное округление сломало бы совпадение
// со скалярным путём): только mul+add, квадрат дистанции без sqrt.

#ifdef DOTA_BUILD_COFF
#error "snapshot_filter.cpp is host-only (DOTA_HOST_BUILD)."
#endif

#include "dota/simd_soa.hpp"
#include "fn/simd.hpp"

#include <cstddef>
#include <cstdint>

#if defined(_MSC_VER)
#include <intrin.h>
#endif

namespace host_impl {

namespace {

// AVX2 есть только если: бит AVX (leaf1 ECX.28) + OSXSAVE (ECX.27) +
// XMM/YMM включены в XCR0 + бит AVX2 (leaf7 EBX.5).
bool CpuSupportsAvx2() noexcept {
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))
  int info[4] = {};
  __cpuid(info, 1);
  const bool avx = (info[2] & (1 << 28)) != 0;
  const bool osxsave = (info[2] & (1 << 27)) != 0;
  if (!avx || !osxsave)
    return false;
  if ((_xgetbv(0) & 0x6ULL) != 0x6ULL)
    return false;
  __cpuidex(info, 7, 0);
  return (info[1] & (1 << 5)) != 0;
#elif defined(__GNUC__) && (defined(__x86_64__) || defined(__i386__))
  // Портативная ветка: тот же бит, проверяется локальным g++-харнесом
  // эквивалентности (в прод-хосте всегда MSVC выше).
  return __builtin_cpu_supports("avx2");
#else
  return false;
#endif
}

#if defined(__AVX2__)

// 8-wide зеркало dota::simd::detail_simd::EvalMask4: тот же предикат
// (квадрат дистанции, флаги, порядок возрастания), те же ранние выходы.
// Компилируется только в TU с /arch:AVX2.
size_t FilterRowsAvx2(const dota::SoAEntityView &view,
                      const dota::FilterSpec &spec, uint32_t *out_rows,
                      size_t cap) noexcept {
  using dota::simd::detail_simd::FlagsMatch;
  using dota::simd::detail_simd::FlagsMatchRow;
  using dota::simd::detail_simd::SpecNeedsColumns;
  using dota::simd::detail_simd::TeamMatchesRow;
  if (out_rows == nullptr || cap == 0 || !SpecNeedsColumns(view, spec))
    return 0;
  if (!spec.has_radius)
    return dota::simd::FilterRowsScalar(view, spec, out_rows, cap);
  const float r2 = spec.radius * spec.radius;
  const bool use_flags = (view.flags != nullptr) &&
                         (spec.required_flags != 0u ||
                          spec.forbidden_flags != 0u);
  const fn::f32x8 cx = fn::f32x8::splat(spec.center_x);
  const fn::f32x8 cy = fn::f32x8::splat(spec.center_y);
  const fn::f32x8 r2_vec = fn::f32x8::splat(r2);
  const __m256i req_vec =
      _mm256_set1_epi32(static_cast<int>(spec.required_flags));
  const __m256i forb_vec =
      _mm256_set1_epi32(static_cast<int>(spec.forbidden_flags));
  const __m256i zero_vec = _mm256_setzero_si256();

  size_t written = 0;
  size_t i = 0;
  for (; i + 8u <= view.count; i += 8u) {
    const dota::Vec3 *p = view.positions + i;
    const fn::f32x8 px = fn::f32x8::pack(p[0].x, p[1].x, p[2].x, p[3].x,
                                         p[4].x, p[5].x, p[6].x, p[7].x);
    const fn::f32x8 py = fn::f32x8::pack(p[0].y, p[1].y, p[2].y, p[3].y,
                                         p[4].y, p[5].y, p[6].y, p[7].y);
    const fn::f32x8 dx = px - cx;
    const fn::f32x8 dy = py - cy;
    fn::f32x8 cmp = (dx * dx + dy * dy).cmple(r2_vec);
    if (use_flags) {
      const __m256i fl = _mm256_loadu_si256(
          reinterpret_cast<const __m256i *>(view.flags + i));
      const __m256i r_ok =
          _mm256_cmpeq_epi32(_mm256_and_si256(fl, req_vec), req_vec);
      const __m256i f_ok =
          _mm256_cmpeq_epi32(_mm256_and_si256(fl, forb_vec), zero_vec);
      cmp = cmp & fn::f32x8::from_bits(_mm256_and_si256(r_ok, f_ok));
    }
    const int mask = cmp.movemask();
    if (mask == 0)
      continue;
    for (size_t k = 0; k < 8u; ++k) {
      if ((mask & (1 << k)) == 0)
        continue;
      if (!TeamMatchesRow(view.teams, i + k, spec))
        continue;
      if (!FlagsMatchRow(view.flags, i + k, spec))
        continue;
      out_rows[written++] = static_cast<uint32_t>(i + k);
      if (written >= cap)
        return written;
    }
  }

  for (; i < view.count; ++i) {
    const dota::Vec3 &pt = view.positions[i];
    const float ddx = pt.x - spec.center_x;
    const float ddy = pt.y - spec.center_y;
    if ((ddx * ddx + ddy * ddy) > r2)
      continue;
    if (!TeamMatchesRow(view.teams, i, spec))
      continue;
    if (use_flags && !FlagsMatch(view.flags[i], spec.required_flags,
                                 spec.forbidden_flags))
      continue;
    out_rows[written++] = static_cast<uint32_t>(i);
    if (written >= cap)
      break;
  }
  return written;
}

#endif // __AVX2__

using FilterKernelFn = size_t (*)(const dota::SoAEntityView &,
                                  const dota::FilterSpec &, uint32_t *,
                                  size_t) noexcept;

// Таблица ядер: AVX2 — если скомпилировано с /arch:AVX2 и CPU даёт бит,
// иначе null (вызывающий идёт SSE2-путём SDK). Выбирается один раз.
FilterKernelFn ResolveFilterKernel() noexcept {
  const bool cpu_avx2 = CpuSupportsAvx2();
#if defined(__AVX2__)
  if (cpu_avx2)
    return &FilterRowsAvx2;
#else
  (void)cpu_avx2;
#endif
  return nullptr;
}

} // namespace

size_t Snapshot_FilterUnits(const dota::SoAEntityView *view,
                            const dota::FilterSpec *spec, uint32_t *out_rows,
                            size_t cap) {
  if (view == nullptr || spec == nullptr || out_rows == nullptr || cap == 0)
    return 0;
  static const FilterKernelFn kKernel = ResolveFilterKernel();
  if (kKernel != nullptr)
    return kKernel(*view, *spec, out_rows, cap);
  return dota::simd::FilterRows(*view, *spec, out_rows, cap);
}

} // namespace host_impl
