#pragma once

// fn::Estimate<T> и fn::Distribution<T> (SAM-171, план v3 F-13/F-14).
//
// Estimate — значение с доверием и источником модели: точечная оценка
// с честностью (откуда число и насколько ему верить). Арифметика доверие
// не теряет: скалярные операции его сохраняют, слияние берёт минимум.
// Явное чтение — через Value(min_confidence) -> fn::Option<T>.
// Модель — uint32_t (обычно fn::Fnv1a32("имя")); смешанные источники
// при слиянии дают 0 (источник неизвестен).
//
// Distribution — минимум под Eta (волна 5) и ветви (волна 6): кольцо
// последних Cap выборок, среднее, квантиль, выборка через fn::Pcg32.
// T — float-подобное или fn::Quantity (нужны T+T, T*float, T/float,
// сравнение и default-конструируемость); пустые выборки дают None.

#include "fn/option.hpp"
#include "fn/rand.hpp"
#include "fn/detail/json_writer.hpp"
#include "fn/units.hpp"

#include <compare>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace fn {

namespace detail_est {

// Доверие всегда в [0, 1]; NaN превращается в 0 (сравнение ложно).
constexpr float Clamp01(float c) noexcept {
  if (!(c >= 0.0f))
    return 0.0f;
  if (c > 1.0f)
    return 1.0f;
  return c;
}

// Значение в JSON-число: арифметика — напрямую, Quantity и друзья — через
// .Raw(). В отдельном перечне по типам нет нужды: ветвь выбирается при
// компиляции, в .obj попадает одна строка.
template <typename Buf, typename T>
void WriteEstValue(JsonWriter<Buf>& w, const T& v) noexcept {
  if constexpr (std::is_floating_point_v<T>) {
    w.value(static_cast<double>(v), 3);
  } else if constexpr (std::is_same_v<T, bool>) {
    w.value(v);
  } else if constexpr (std::is_signed_v<T>) {
    w.value(static_cast<int64_t>(v));
  } else if constexpr (std::is_unsigned_v<T>) {
    w.value(static_cast<uint64_t>(v));
  } else {
    w.value(static_cast<double>(v.Raw()), 3);
  }
}

} // namespace detail_est

template <typename T>
struct Estimate {
  T value_{};
  float confidence_ = 0.0f;
  uint32_t model_ = 0;

  constexpr Estimate() noexcept = default;

  constexpr Estimate(T v, float confidence, uint32_t model = 0u) noexcept(
      std::is_nothrow_copy_constructible_v<T>)
      : value_(v), confidence_(detail_est::Clamp01(confidence)), model_(model) {}

  // What: значение голым T (единственный явный выход из обёртки).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  constexpr const T& Raw() const noexcept { return value_; }

  // What: доверие оценки в [0, 1] (NaN на входе хранится как 0).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr float Confidence() const noexcept { return confidence_; }

  // What: источник модели (0 = неизвестен/смешанный).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr uint32_t Model() const noexcept { return model_; }

  // What: значение, только если доверия хватает (иначе None).
  // Low-level: сравнение float + копия T, ни во что не lowers.
  // Cost: одна копия T при Some; без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — одна копия T при Some; без аллокаций.
  // Source: —
  // Since: —
  constexpr Option<T> Value(float min_confidence) const
      noexcept(std::is_nothrow_copy_constructible_v<T>) {
    if (!(confidence_ >= min_confidence))
      return Option<T>{};
    return Option<T>{value_};
  }

  // What: слияние двух независимых оценок: среднее взвешенное по доверию,
  // доверие 1-(1-a)(1-b), модель общая или 0 при разных источниках.
  // Low-level: константное число операций над T, ни во что не lowers.
  // Cost: 0 байт в .obj; несколько регистров.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; несколько регистров.
  // Source: —
  // Since: —
  static constexpr Estimate Combine(const Estimate& a, const Estimate& b) noexcept {
    const float w = a.confidence_ + b.confidence_;
    const uint32_t model = (a.model_ == b.model_) ? a.model_ : 0u;
    if (w <= 0.0f)
      return Estimate{a.value_, 0.0f, model};
    const T v = static_cast<T>(a.value_ * (a.confidence_ / w) +
                               b.value_ * (b.confidence_ / w));
    return Estimate{v, a.confidence_ + b.confidence_ - a.confidence_ * b.confidence_,
                    model};
  }

  // What: запись {"v":..,"c":..,"m":..} в JSON-строитель (вид, совместимый
  // с JSON: число/число/число; Quantity пишется через .Raw()).
  // Low-level: только Append-вызовы JsonWriter, без аллокаций и файлов.
  // Cost: O(1) добавлений; точность вещественных — 3 знака.
  // Thread: any (строитель принадлежит вызывающему).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) добавлений; точность вещественных — 3 знака.
  // Source: —
  // Since: —
  template <typename Buf>
  void WriteJson(JsonWriter<Buf>& w) const {
    w.beginObject();
    w.key("v");
    detail_est::WriteEstValue(w, value_);
    w.key("c");
    w.value(confidence_, 3);
    w.key("m");
    w.value(model_);
    w.endObject();
  }

  constexpr Estimate operator+(Estimate o) const noexcept {
    const float c = confidence_ < o.confidence_ ? confidence_ : o.confidence_;
    return Estimate{static_cast<T>(value_ + o.value_), c,
                    model_ == o.model_ ? model_ : 0u};
  }
  constexpr Estimate operator+(T o) const noexcept {
    return Estimate{static_cast<T>(value_ + o), confidence_, model_};
  }
  friend constexpr Estimate operator+(T a, Estimate b) noexcept { return b + a; }
  constexpr Estimate operator-(Estimate o) const noexcept {
    const float c = confidence_ < o.confidence_ ? confidence_ : o.confidence_;
    return Estimate{static_cast<T>(value_ - o.value_), c,
                    model_ == o.model_ ? model_ : 0u};
  }
  constexpr Estimate operator-(T o) const noexcept {
    return Estimate{static_cast<T>(value_ - o), confidence_, model_};
  }
  friend constexpr Estimate operator-(T a, Estimate b) noexcept {
    return Estimate{static_cast<T>(a - b.value_), b.confidence_, b.model_};
  }
  constexpr Estimate operator-() const noexcept {
    return Estimate{static_cast<T>(-value_), confidence_, model_};
  }
  // Умножение/деление на скаляр доверие сохраняют; деление на ноль даёт
  // нулевое значение (как в fn::Quantity), доверие то же.
  constexpr Estimate operator*(float k) const noexcept {
    return Estimate{static_cast<T>(value_ * k), confidence_, model_};
  }
  friend constexpr Estimate operator*(float k, Estimate e) noexcept { return e * k; }
  constexpr Estimate operator/(float k) const noexcept {
    const T v = (k != 0.0f) ? static_cast<T>(value_ / k) : T{};
    return Estimate{v, confidence_, model_};
  }

  constexpr bool operator==(const Estimate&) const = default;
  constexpr auto operator<=>(const Estimate&) const = default;
};

// Кольцо последних Cap выборок: среднее, квантиль, случайная выборка.
// Пустые выборки возвращают None (fn::Option), а не тихое значение.
template <typename T, size_t Cap = 16>
struct Distribution {
  static_assert(Cap > 0, "fn::Distribution needs Cap > 0 (empty ring stores nothing)");

  T buf_[Cap]{};
  uint32_t head_ = 0;
  uint32_t count_ = 0;

  constexpr Distribution() noexcept = default;

  // What: положить выборку (переполнение затирает самую старую).
  // Low-level: одна копия T в кольцевой слот, ни во что не lowers.
  // Cost: O(1); без аллокаций.
  // Thread: any (владелец синхронизирует сам).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  constexpr void Push(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
    if (count_ < static_cast<uint32_t>(Cap)) {
      buf_[(head_ + count_) % static_cast<uint32_t>(Cap)] = v;
      ++count_;
    } else {
      buf_[head_] = v;
      head_ = (head_ + 1u) % static_cast<uint32_t>(Cap);
    }
  }

  // What: число хранимых выборок (0..Cap).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr uint32_t Size() const noexcept { return count_; }

  // What: среднее всех хранимых выборок (пусто -> None).
  // Low-level: один проход сложением + деление, ни во что не lowers.
  // Cost: O(n) операций над T; без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n) операций над T; без аллокаций.
  // Source: —
  // Since: —
  constexpr Option<T> Mean() const noexcept {
    if (count_ == 0)
      return Option<T>{};
    T acc{};
    for (uint32_t i = 0; i < count_; ++i)
      acc = static_cast<T>(acc + At(i));
    return Option<T>{static_cast<T>(acc / static_cast<float>(count_))};
  }

  // What: квантиль q в [0, 1] (0 = минимум, 1 = максимум; пусто -> None).
  // Low-level: копия в локальный массив + сортировка вставками, ни во что
  // не lowers (Cap малое, аллокаций нет).
  // Cost: O(n^2) сравнений T; стек O(Cap).
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(n^2) сравнений T; стек O(Cap).
  // Source: —
  // Since: —
  constexpr Option<T> Quantile(float q) const noexcept {
    if (count_ == 0)
      return Option<T>{};
    const float qc = q < 0.0f ? 0.0f : (q > 1.0f ? 1.0f : q);
    T tmp[Cap]{};
    for (uint32_t i = 0; i < count_; ++i)
      tmp[i] = At(i);
    for (uint32_t i = 1; i < count_; ++i) {
      T key = tmp[i];
      uint32_t j = i;
      while (j > 0 && key < tmp[j - 1]) {
        tmp[j] = tmp[j - 1];
        --j;
      }
      tmp[j] = key;
    }
    const uint32_t last = count_ - 1u;
    const uint32_t idx =
        static_cast<uint32_t>(qc * static_cast<float>(last) + 0.5f);
    return Option<T>{tmp[idx < last ? idx : last]};
  }

  // What: случайная хранимая выборка (пусто -> None).
  // Low-level: одно число fn::Pcg32 + чтение слота, ни во что не lowers.
  // Cost: O(1); без аллокаций.
  // Thread: any (генератор принадлежит вызывающему).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  Option<T> Sample(Pcg32& rng) const noexcept {
    if (count_ == 0)
      return Option<T>{};
    return Option<T>{At(rng.Range(0, count_))};
  }

  // What: i-я по порядку вставки выборка (0 = самая старая).
  // Low-level: чтение кольцевого слота, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr const T& At(uint32_t i) const noexcept {
    return buf_[(head_ + i) % static_cast<uint32_t>(Cap)];
  }
};

namespace estimate_checks {
// Проверки без фигурных скобок в строках: api_docs-парсер видит static_assert
// первым словом и пропускает строку целиком (как в fn::unit_checks).
// Нулевая цена в .obj: Estimate — плоская тройка без vtable.
static_assert(sizeof(Estimate<float>) == 12);
static_assert(sizeof(Estimate<Duration>) == 12);
static_assert(std::is_trivially_copyable_v<Estimate<float>>);
static_assert(std::is_trivially_copyable_v<Estimate<Duration>>);
// Distribution — плоский массив + два счётчика.
static_assert(sizeof(Distribution<float, 8>) == 40);
static_assert(std::is_trivially_copyable_v<Distribution<float, 8>>);
constexpr Estimate<float> kClampHi{1.0f, 2.0f};
constexpr Estimate<float> kClampLo{1.0f, -1.0f};
constexpr Estimate<float> kHalfA{1.0f, 0.5f, 7u};
constexpr Estimate<float> kHalfB{2.0f, 0.8f, 7u};
constexpr Estimate<float> kHalfC{2.0f, 0.8f, 9u};
constexpr Estimate<float> kOne{1.0f, 0.5f};
constexpr Estimate<float> kThree{3.0f, 0.5f};
// Доверие хранится в [0, 1]; NaN превращается в 0.
static_assert(kClampHi.Confidence() == 1.0f);
static_assert(kClampLo.Confidence() == 0.0f);
// Арифметика доверие не теряет: скаляры сохраняют, слияние берёт минимум.
static_assert((kHalfA + 2.0f).Confidence() == 0.5f);
static_assert((kHalfA * 3.0f).Confidence() == 0.5f);
static_assert((kHalfA + kHalfB).Confidence() == 0.5f);
static_assert((kHalfA + kHalfC).Model() == 0u);
// Слияние: среднее взвешенное (1*0.5 + 3*0.5)/1 = 2 при равных весах.
static_assert(Estimate<float>::Combine(kOne, kThree).Raw() == 2.0f);
} // namespace estimate_checks

} // namespace fn
