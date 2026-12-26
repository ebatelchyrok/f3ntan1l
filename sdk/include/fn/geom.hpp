#pragma once

// fn::geom — векторы, точки, кватернионы и фигуры (SAM-185, план v3 F-11).
//
// Точка и вектор — разные типы: Point3 - Point3 даёт Vec3, Point3 +- Vec3
// даёт Point3, а Point3 + Point3 не компилируется ([SAM185-E01]). Маппинг на
// домен: Point3 <-> dota::WorldPos (та же раскладка x/y/z), Vec3 <->
// dota::Vec3, длина вектора <-> fn::Distance через .Raw()/конструктор.
// Детерминировано (R-18): только fn::Sin/Cos/Sqrt/Atan2/Hypot, без <cmath>;
// FMA-контракции нет (только mul+add), результат бит-в-бит одинаков везде.
// Дегенераты и NaN: пустые фигуры (radius/range <= 0, нулевая ось конуса)
// ничего не содержат и ни с чем не пересекаются; NaN-точка вне всего.

#include "fn/math.hpp"

#include <cstddef>
#include <cstdint>

namespace fn {

// Вектор смещения в плоскости: складывается, масштабируется, измеряется.
struct Vec2 {
  float x = 0.0f;
  float y = 0.0f;

  constexpr Vec2() noexcept = default;
  constexpr Vec2(float x_, float y_) noexcept : x(x_), y(y_) {}

  constexpr Vec2 operator+(Vec2 o) const noexcept { return {x + o.x, y + o.y}; }
  constexpr Vec2 operator-(Vec2 o) const noexcept { return {x - o.x, y - o.y}; }
  constexpr Vec2 operator-() const noexcept { return {-x, -y}; }
  constexpr Vec2 operator*(float s) const noexcept { return {x * s, y * s}; }
  constexpr Vec2 operator/(float s) const noexcept {
    return s != 0.0f ? Vec2{x / s, y / s} : Vec2{};
  }
  constexpr Vec2 &operator+=(Vec2 o) noexcept {
    x += o.x;
    y += o.y;
    return *this;
  }
  constexpr Vec2 &operator-=(Vec2 o) noexcept {
    x -= o.x;
    y -= o.y;
    return *this;
  }
  constexpr bool operator==(const Vec2 &) const noexcept = default;

  // What: скалярное произведение.
  // Low-level: два умножения и сложение, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Dot(Vec2 o) const noexcept { return x * o.x + y * o.y; }
  // What: z-компонента векторного произведения (знак — сторона поворота).
  // Low-level: два умножения и вычитание, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Cross(Vec2 o) const noexcept { return x * o.y - y * o.x; }
  // What: квадрат длины (без корня — для сравнений расстояний).
  // Low-level: два умножения и сложение, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float LengthSqr() const noexcept { return x * x + y * y; }
  // What: длина через детерминированный fn::Sqrt (ноль даёт ноль).
  // Low-level: fn::Sqrt над суммой квадратов, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Length() const noexcept { return Sqrt(x * x + y * y); }
  // What: расстояние до другого вектора.
  // Low-level: fn::Sqrt над квадратом разности, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Dist(Vec2 o) const noexcept { return (*this - o).Length(); }
  // What: единичный вектор того же направления (ноль даёт ноль).
  // Low-level: деление на длину с порогом 1e-9, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec2 Normalized() const noexcept {
    const float l = Length();
    return l > 1e-9f ? Vec2{x / l, y / l} : Vec2{};
  }
  // What: покомпонентная линейная интерполяция.
  // Low-level: fn::Lerp по каждой компоненте, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec2 Lerp(Vec2 to, float t) const noexcept {
    return {fn::Lerp(x, to.x, t), fn::Lerp(y, to.y, t)};
  }
  // What: проекция на ненулевое направление (ноль даёт ноль).
  // Low-level: dot/len2 с защитой от деления на ноль, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec2 Project(Vec2 onto) const noexcept {
    const float l2 = onto.LengthSqr();
    return l2 > 0.0f ? onto * (Dot(onto) / l2) : Vec2{};
  }
  // What: отражение от нормали (нормаль обязана быть единичной).
  // Low-level: v - 2*dot*n, только mul+add.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec2 Reflect(Vec2 normal) const noexcept {
    return *this - normal * (2.0f * Dot(normal));
  }
  // What: поворот на угол в радианах против часовой.
  // Low-level: fn::Cos/fn::Sin, детерминированные.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec2 Rotate(float rad) const noexcept {
    const float c = Cos(rad);
    const float s = Sin(rad);
    return {x * c - y * s, x * s + y * c};
  }
};

// Вектор смещения в мире: складывается, масштабируется, измеряется.
struct Vec3 {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;

  constexpr Vec3() noexcept = default;
  constexpr Vec3(float x_, float y_, float z_ = 0.0f) noexcept
      : x(x_), y(y_), z(z_) {}

  constexpr Vec3 operator+(Vec3 o) const noexcept {
    return {x + o.x, y + o.y, z + o.z};
  }
  constexpr Vec3 operator-(Vec3 o) const noexcept {
    return {x - o.x, y - o.y, z - o.z};
  }
  constexpr Vec3 operator-() const noexcept { return {-x, -y, -z}; }
  constexpr Vec3 operator*(float s) const noexcept {
    return {x * s, y * s, z * s};
  }
  constexpr Vec3 operator/(float s) const noexcept {
    return s != 0.0f ? Vec3{x / s, y / s, z / s} : Vec3{};
  }
  constexpr Vec3 &operator+=(Vec3 o) noexcept {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  constexpr Vec3 &operator-=(Vec3 o) noexcept {
    x -= o.x;
    y -= o.y;
    z -= o.z;
    return *this;
  }
  constexpr bool operator==(const Vec3 &) const noexcept = default;

  // What: скалярное произведение.
  // Low-level: три умножения и сложения, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Dot(Vec3 o) const noexcept {
    return x * o.x + y * o.y + z * o.z;
  }
  // What: векторное произведение.
  // Low-level: шесть умножений и три вычитания, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec3 Cross(Vec3 o) const noexcept {
    return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x};
  }
  // What: квадрат длины (без корня — для сравнений расстояний).
  // Low-level: сумма квадратов, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float LengthSqr() const noexcept { return x * x + y * y + z * z; }
  // What: длина через детерминированный fn::Sqrt (ноль даёт ноль).
  // Low-level: fn::Sqrt над суммой квадратов, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Length() const noexcept { return Sqrt(LengthSqr()); }
  // What: расстояние до другого вектора.
  // Low-level: fn::Sqrt над квадратом разности, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Dist(Vec3 o) const noexcept { return (*this - o).Length(); }
  // What: единичный вектор того же направления (ноль даёт ноль).
  // Low-level: деление на длину с порогом 1e-9, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec3 Normalized() const noexcept {
    const float l = Length();
    return l > 1e-9f ? Vec3{x / l, y / l, z / l} : Vec3{};
  }
  // What: покомпонентная линейная интерполяция.
  // Low-level: fn::Lerp по каждой компоненте, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec3 Lerp(Vec3 to, float t) const noexcept {
    return {fn::Lerp(x, to.x, t), fn::Lerp(y, to.y, t), fn::Lerp(z, to.z, t)};
  }
  // What: проекция на ненулевое направление (ноль даёт ноль).
  // Low-level: dot/len2 с защитой от деления на ноль, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec3 Project(Vec3 onto) const noexcept {
    const float l2 = onto.LengthSqr();
    return l2 > 0.0f ? onto * (Dot(onto) / l2) : Vec3{};
  }
  // What: отражение от нормали (нормаль обязана быть единичной).
  // Low-level: v - 2*dot*n, только mul+add.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec3 Reflect(Vec3 normal) const noexcept {
    return *this - normal * (2.0f * Dot(normal));
  }
};

// Однородный вектор (направления с весом, кватернионные пары): измеряется.
struct Vec4 {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
  float w = 0.0f;

  constexpr Vec4() noexcept = default;
  constexpr Vec4(float x_, float y_, float z_, float w_ = 0.0f) noexcept
      : x(x_), y(y_), z(z_), w(w_) {}

  constexpr Vec4 operator+(Vec4 o) const noexcept {
    return {x + o.x, y + o.y, z + o.z, w + o.w};
  }
  constexpr Vec4 operator-(Vec4 o) const noexcept {
    return {x - o.x, y - o.y, z - o.z, w - o.w};
  }
  constexpr Vec4 operator-() const noexcept { return {-x, -y, -z, -w}; }
  constexpr Vec4 operator*(float s) const noexcept {
    return {x * s, y * s, z * s, w * s};
  }
  constexpr bool operator==(const Vec4 &) const noexcept = default;

  // What: скалярное произведение.
  // Low-level: четыре умножения и сложения, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Dot(Vec4 o) const noexcept {
    return x * o.x + y * o.y + z * o.z + w * o.w;
  }
  // What: длина через детерминированный fn::Sqrt (ноль даёт ноль).
  // Low-level: fn::Sqrt над суммой квадратов, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Length() const noexcept { return Sqrt(Dot(*this)); }
  // What: единичный вектор того же направления (ноль даёт ноль).
  // Low-level: деление на длину с порогом 1e-9, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec4 Normalized() const noexcept {
    const float l = Length();
    return l > 1e-9f ? Vec4{x / l, y / l, z / l, w / l} : Vec4{};
  }
  // What: покомпонентная линейная интерполяция.
  // Low-level: fn::Lerp по каждой компоненте, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec4 Lerp(Vec4 to, float t) const noexcept {
    return {fn::Lerp(x, to.x, t), fn::Lerp(y, to.y, t), fn::Lerp(z, to.z, t),
            fn::Lerp(w, to.w, t)};
  }
};

// Точка плоскости: вычитается в вектор, сдвигается на вектор.
// Сложение двух точек запрещено ([SAM185-E01]): у суммы точек нет смысла.
struct Point2 {
  float x = 0.0f;
  float y = 0.0f;

  constexpr Point2() noexcept = default;
  constexpr Point2(float x_, float y_) noexcept : x(x_), y(y_) {}
  constexpr explicit Point2(Vec2 v) noexcept : x(v.x), y(v.y) {}

  constexpr Point2 operator+(Vec2 v) const noexcept {
    return {x + v.x, y + v.y};
  }
  constexpr Point2 operator-(Vec2 v) const noexcept {
    return {x - v.x, y - v.y};
  }
  constexpr Vec2 operator-(Point2 o) const noexcept {
    return {x - o.x, y - o.y};
  }
  // Ловушка сложения точек: точное совпадение проигрывает нешаблонным
  // перегрузкам выше, сюда попадают только бессмысленные пары.
  template <typename T>
  friend constexpr Point2 operator+(Point2, T) noexcept {
    static_assert(sizeof(T) == 0,
                  "[SAM185-E01] Point2 + Point2 запрещено: складывать две "
                  "точки бессмысленно (точка минус точка даёт вектор, точка "
                  "плюс вектор даёт точку).");
    return Point2{};
  }
  constexpr bool operator==(const Point2 &) const noexcept = default;

  // What: расстояние до другой точки в плоскости.
  // Low-level: fn::Sqrt над квадратом разности, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Dist(Point2 o) const noexcept {
    return (*this - o).Length();
  }
};

// Точка мира: вычитается в вектор, сдвигается на вектор.
// Сложение двух точек запрещено ([SAM185-E01]): у суммы точек нет смысла.
struct Point3 {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;

  constexpr Point3() noexcept = default;
  constexpr Point3(float x_, float y_, float z_ = 0.0f) noexcept
      : x(x_), y(y_), z(z_) {}
  constexpr explicit Point3(Vec3 v) noexcept : x(v.x), y(v.y), z(v.z) {}

  constexpr Point3 operator+(Vec3 v) const noexcept {
    return {x + v.x, y + v.y, z + v.z};
  }
  constexpr Point3 operator-(Vec3 v) const noexcept {
    return {x - v.x, y - v.y, z - v.z};
  }
  constexpr Vec3 operator-(Point3 o) const noexcept {
    return {x - o.x, y - o.y, z - o.z};
  }
  // Ловушка сложения точек: точное совпадение проигрывает нешаблонным
  // перегрузкам выше, сюда попадают только бессмысленные пары.
  template <typename T>
  friend constexpr Point3 operator+(Point3, T) noexcept {
    static_assert(sizeof(T) == 0,
                  "[SAM185-E01] Point3 + Point3 запрещено: складывать две "
                  "точки бессмысленно (точка минус точка даёт вектор, точка "
                  "плюс вектор даёт точку).");
    return Point3{};
  }
  constexpr bool operator==(const Point3 &) const noexcept = default;

  // What: расстояние до другой точки.
  // Low-level: fn::Sqrt над квадратом разности, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Dist(Point3 o) const noexcept {
    return (*this - o).Length();
  }
  // What: расстояние в плоскости земли (без высоты).
  // Low-level: fn::Hypot над dx/dy, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Dist2D(Point3 o) const noexcept {
    return Hypot(x - o.x, y - o.y);
  }
};

// Поворот в пространстве: единичный кватернион {x, y, z, w}.
struct Quat {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
  float w = 1.0f;

  constexpr Quat() noexcept = default;
  constexpr Quat(float x_, float y_, float z_, float w_) noexcept
      : x(x_), y(y_), z(z_), w(w_) {}

  constexpr Quat operator*(Quat o) const noexcept {
    return {w * o.x + x * o.w + y * o.z - z * o.y,
            w * o.y - x * o.z + y * o.w + z * o.x,
            w * o.z + x * o.y - y * o.x + z * o.w,
            w * o.w - x * o.x - y * o.y - z * o.z};
  }
  constexpr bool operator==(const Quat &) const noexcept = default;

  // What: тождественный поворот.
  // Low-level: константа {0, 0, 0, 1}, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  static constexpr Quat Identity() noexcept { return Quat{0.0f, 0.0f, 0.0f, 1.0f}; }
  // What: поворот на угол (радианы) вокруг ненулевой оси.
  // Low-level: полуугол + fn::Sin/fn::Cos; нулевая ось даёт Identity.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  static constexpr Quat FromAxisAngle(Vec3 axis, float rad) noexcept {
    const float l2 = axis.LengthSqr();
    if (!(l2 > 0.0f))
      return Identity();
    const float l = Sqrt(l2);
    const float h = rad * 0.5f;
    const float s = Sin(h) / l;
    return Quat{axis.x * s, axis.y * s, axis.z * s, Cos(h)};
  }
  // What: сопряжённый кватернион (для единичного — обратный поворот).
  // Low-level: смена знака векторной части, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Quat Conjugate() const noexcept { return {-x, -y, -z, w}; }
  // What: нормировка к единичной длине (ноль даёт Identity).
  // Low-level: деление на fn::Sqrt нормы с порогом, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Quat Normalized() const noexcept {
    const float l2 = x * x + y * y + z * z + w * w;
    if (!(l2 > 0.0f))
      return Identity();
    const float l = Sqrt(l2);
    return {x / l, y / l, z / l, w / l};
  }
  // What: поворот вектора кватернионом (q обязателен единичным).
  // Low-level: q * (v, 0) * conj(q), только mul+add.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Vec3 Rotate(Vec3 v) const noexcept {
    const Quat qv{v.x, v.y, v.z, 0.0f};
    const Quat r = (*this) * qv * Conjugate();
    return {r.x, r.y, r.z};
  }
  // What: сферическая интерполяция единичных поворотов (кратчайшая дуга).
  // Low-level: угол через acos-подобный отбор + fn::Sin взвесей; почти
  // совпадающие повороты идут линейно во избежание деления на ноль.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  static constexpr Quat Slerp(Quat a, Quat b, float t) noexcept {
    float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    Quat bb = b;
    if (d < 0.0f) { // кратчайшая дуга: отражаем второй конец
      d = -d;
      bb = {-b.x, -b.y, -b.z, -b.w};
    }
    if (d > 0.9995f) { // почти совпали: линейно + нормировка
      return Quat{fn::Lerp(a.x, bb.x, t), fn::Lerp(a.y, bb.y, t),
                  fn::Lerp(a.z, bb.z, t), fn::Lerp(a.w, bb.w, t)}
          .Normalized();
    }
    // Угол через atan2(sqrt(1-d^2), d): то же, что acos(d), но без acos.
    // (4D-угол нельзя считать через 3D-cross xyz-частей: при a == Identity
    // cross нулевой и интерполяция вырождалась в возврат a.)
    const float c2 = 1.0f - d * d;
    const float ang = Atan2(Sqrt(c2 > 0.0f ? c2 : 0.0f), d);
    const float s = Sin(ang);
    if (!(s > 0.0f))
      return a;
    const float wa = Sin((1.0f - t) * ang) / s;
    const float wb = Sin(t * ang) / s;
    return {a.x * wa + bb.x * wb, a.y * wa + bb.y * wb,
            a.z * wa + bb.z * wb, a.w * wa + bb.w * wb};
  }
};

// What: нормализация угла в градусах к [-180, 180) (|d| <= 1e9, иначе NaN).
// Low-level: округление до целых оборотов + одна коррекция, без <cmath>.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr float NormDeg180(float d) noexcept {
  if (!(d == d))
    return detail_math::QuietNaN();
  const double dd = static_cast<double>(d);
  if (!(dd > -1.0e9 && dd < 1.0e9))
    return detail_math::QuietNaN();
  const double q = dd / 360.0;
  const long long k =
      static_cast<long long>(q + (q >= 0.0 ? 0.5 : -0.5));
  double r = dd - static_cast<double>(k) * 360.0;
  if (r >= 180.0)
    r -= 360.0;
  return static_cast<float>(r);
}

// What: сдвиг точки на вектор слева (v + p == p + v).
// Low-level: делегирует члену Point3::operator+, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
constexpr Point3 operator+(Vec3 v, Point3 p) noexcept { return p + v; }
// What: сдвиг точки плоскости на вектор слева (v + p == p + v).
// Low-level: делегирует члену Point2::operator+, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
constexpr Point2 operator+(Vec2 v, Point2 p) noexcept { return p + v; }

// Отрезок между двумя точками (луч навылет, снарядный коридор).
struct Segment {
  Point3 a{};
  Point3 b{};
};

// Шар: тело способности, радиус поражения вокруг точки.
struct Sphere {
  Point3 center{};
  float radius = 0.0f; // > 0, иначе шар пуст
};

// Круг на земле: зона способности в плоскости XY (высоту игнорирует).
struct Circle {
  Point3 center{};
  float radius = 0.0f; // > 0, иначе круг пуст
};

// Конус: вершина, единичное направление оси, полуугол и дальность.
struct Cone {
  Point3 apex{};
  Vec3 dir{1.0f, 0.0f, 0.0f}; // обязано быть единичным
  float half_angle_rad = 0.0f; // (0, pi)
  float range = 0.0f;          // > 0
};

// Осевой ящик: минимум и максимум по каждой оси (mn <= mx).
struct Aabb {
  Point3 mn{};
  Point3 mx{};
};

// What: ближайшая к точке точка отрезка (вырожденный отрезок даёт a).
// Low-level: проекция на направление с зажимом t в [0, 1], без <cmath>.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr Point3 ClosestPointOnSegment(Segment s, Point3 p) noexcept {
  const Vec3 ab = s.b - s.a;
  const float len2 = ab.LengthSqr();
  if (!(len2 > 0.0f))
    return s.a;
  const Vec3 ap = p - s.a;
  float t = ap.Dot(ab) / len2;
  t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
  return s.a + ab * t;
}

// What: расстояние от точки до отрезка.
// Low-level: ClosestPointOnSegment + длина разности через fn::Sqrt.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr float DistanceToSegment(Segment s, Point3 p) noexcept {
  return (p - ClosestPointOnSegment(s, p)).Length();
}

// What: точка внутри земного круга (строго 2D, z игнорируется).
// Low-level: квадрат расстояния в XY против квадрата радиуса.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr bool Contains(const Circle &c, Point3 p) noexcept {
  if (!(c.radius > 0.0f))
    return false;
  const float dx = p.x - c.center.x;
  const float dy = p.y - c.center.y;
  return dx * dx + dy * dy <= c.radius * c.radius;
}

// What: точка внутри 3D-конуса (ось обязана быть единичной).
// Low-level: угол между d и осью <= half через косинус, без <cmath>.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr bool Contains(const Cone &c, Point3 p) noexcept {
  if (!(c.range > 0.0f) ||
      !(c.half_angle_rad > 0.0f && c.half_angle_rad < kPi))
    return false;
  if (!(c.dir.LengthSqr() > 0.0f))
    return false; // нулевая ось: вырожден, не содержит ничего
  const Vec3 d = p - c.apex;
  const float dist2 = d.LengthSqr();
  if (!(dist2 <= c.range * c.range))
    return false;
  if (dist2 == 0.0f)
    return true; // вершина принадлежит любому невырожденному конусу
  const float along = d.Dot(c.dir);
  const float cos_h = Cos(c.half_angle_rad);
  if (cos_h >= 0.0f) {
    // Острый конус: along >= 0 и along^2 >= |d|^2 * cos^2(half).
    if (!(along >= 0.0f))
      return false;
    return along * along >= dist2 * cos_h * cos_h;
  }
  // Широкий конус (half > 90°): спереди всё внутри (угол <= 90° < half),
  // сзади — along >= |d| * cos(half): along^2 <= |d|^2 * cos^2(half).
  if (along >= 0.0f)
    return true;
  return along * along <= dist2 * cos_h * cos_h;
}

// What: точка внутри осевого ящика (границы включительно).
// Low-level: шесть сравнений, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr bool Contains(const Aabb &b, Point3 p) noexcept {
  return p.x >= b.mn.x && p.x <= b.mx.x && p.y >= b.mn.y &&
         p.y <= b.mx.y && p.z >= b.mn.z && p.z <= b.mx.z;
}

// What: пересечение земных кругов (строго 2D).
// Low-level: квадрат расстояния центров против квадрата суммы радиусов.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr bool Intersects(const Circle &a, const Circle &b) noexcept {
  if (!(a.radius > 0.0f) || !(b.radius > 0.0f))
    return false;
  const float dx = a.center.x - b.center.x;
  const float dy = a.center.y - b.center.y;
  const float rr = a.radius + b.radius;
  return dx * dx + dy * dy <= rr * rr;
}

// What: пересечение осевых ящиков (границы включительно).
// Low-level: шесть сравнений на разделение осей, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr bool Intersects(const Aabb &a, const Aabb &b) noexcept {
  return a.mn.x <= b.mx.x && a.mx.x >= b.mn.x && a.mn.y <= b.mx.y &&
         a.mx.y >= b.mn.y && a.mn.z <= b.mx.z && a.mx.z >= b.mn.z;
}

// What: отрезок задевает шар (луч навылет, коридор урона).
// Low-level: ближайшая точка отрезка + радиус, без <cmath> кроме Sqrt.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr bool Intersects(Segment s, const Sphere &sp) noexcept {
  if (!(sp.radius > 0.0f))
    return false;
  const Point3 c = ClosestPointOnSegment(s, sp.center);
  const Vec3 d = sp.center - c;
  return d.LengthSqr() <= sp.radius * sp.radius;
}

namespace detail_geom_checks {
static_assert(Vec3{1.0f, 2.0f, 3.0f}.Dot(Vec3{4.0f, -5.0f, 6.0f}) == 12.0f);
static_assert(Vec3{1.0f, 0.0f, 0.0f}.Cross(Vec3{0.0f, 1.0f, 0.0f}) ==
              Vec3{0.0f, 0.0f, 1.0f});
static_assert(Vec3{3.0f, 4.0f, 0.0f}.Length() == 5.0f);
static_assert(Vec3{10.0f, 0.0f, 0.0f}.Normalized() == Vec3{1.0f, 0.0f, 0.0f});
static_assert(Vec3{1.0f, 0.0f, 0.0f}.Reflect(Vec3{0.0f, 1.0f, 0.0f}) ==
              Vec3{1.0f, 0.0f, 0.0f});
static_assert(Vec2{1.0f, 0.0f}.Rotate(kHalfPi).Dist(Vec2{0.0f, 1.0f}) < 1e-5f);
static_assert((Point3{1.0f, 2.0f, 3.0f} - Point3{1.0f, 1.0f, 1.0f}) ==
              Vec3{0.0f, 1.0f, 2.0f});
static_assert((Point3{1.0f, 1.0f, 1.0f} + Vec3{0.0f, 1.0f, 2.0f}) ==
              Point3{1.0f, 2.0f, 3.0f});
static_assert(Point3{0.0f, 0.0f, 0.0f}.Dist2D(Point3{3.0f, 4.0f, 9.0f}) == 5.0f);
static_assert(NormDeg180(270.0f) == -90.0f);
static_assert(NormDeg180(180.0f) == -180.0f);
static_assert(NormDeg180(-270.0f) == 90.0f);
static_assert(NormDeg180(30.0f) == 30.0f);
static_assert(Quat::Slerp(Quat::Identity(), Quat::Identity(), 0.3f) ==
              Quat::Identity());
static_assert(Quat::FromAxisAngle(Vec3{0.0f, 0.0f, 1.0f}, kHalfPi)
                  .Rotate(Vec3{1.0f, 0.0f, 0.0f})
                  .Dist(Vec3{0.0f, 1.0f, 0.0f}) < 1e-5f);
static_assert(Quat::Slerp(Quat::Identity(),
                           Quat::FromAxisAngle(Vec3{0.0f, 0.0f, 1.0f}, kHalfPi),
                           0.0f)
                  .Rotate(Vec3{1.0f, 0.0f, 0.0f})
                  .Dist(Vec3{1.0f, 0.0f, 0.0f}) < 1e-4f);
static_assert(Quat::Slerp(Quat::Identity(),
                           Quat::FromAxisAngle(Vec3{0.0f, 0.0f, 1.0f}, kHalfPi),
                           1.0f)
                  .Rotate(Vec3{1.0f, 0.0f, 0.0f})
                  .Dist(Vec3{0.0f, 1.0f, 0.0f}) < 1e-4f);
static_assert(ClosestPointOnSegment(
                  Segment{{0.0f, 0.0f, 0.0f}, {10.0f, 0.0f, 0.0f}},
                  Point3{5.0f, 3.0f, 0.0f}) == Point3{5.0f, 0.0f, 0.0f});
static_assert(DistanceToSegment(
                  Segment{{0.0f, 0.0f, 0.0f}, {10.0f, 0.0f, 0.0f}},
                  Point3{5.0f, 3.0f, 4.0f}) == 5.0f);
static_assert(Contains(Circle{{0.0f, 0.0f, 0.0f}, 5.0f},
                         Point3{3.0f, 4.0f, 7.0f}));
static_assert(!Contains(Circle{{0.0f, 0.0f, 0.0f}, 5.0f},
                         Point3{3.0f, 4.0f, 7.0f} + Vec3{0.1f, 0.0f, 0.0f}));
static_assert(Contains(Cone{{0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, 0.5f, 10.0f},
                       Point3{5.0f, 0.0f, 0.0f}));
static_assert(!Contains(Cone{{0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, 0.5f, 10.0f},
                        Point3{0.0f, 5.0f, 0.0f}));
static_assert(Contains(Aabb{{0.0f, 0.0f, 0.0f}, {10.0f, 10.0f, 10.0f}},
                       Point3{5.0f, 5.0f, 5.0f}));
static_assert(Intersects(Circle{{0.0f, 0.0f, 0.0f}, 2.0f},
                         Circle{{3.0f, 0.0f, 0.0f}, 2.0f}));
static_assert(!Intersects(Circle{{0.0f, 0.0f, 0.0f}, 1.0f},
                          Circle{{3.0f, 0.0f, 0.0f}, 1.0f}));
static_assert(Intersects(Aabb{{0.0f, 0.0f, 0.0f}, {5.0f, 5.0f, 5.0f}},
                         Aabb{{4.0f, 4.0f, 4.0f}, {9.0f, 9.0f, 9.0f}}));
static_assert(!Intersects(Aabb{{0.0f, 0.0f, 0.0f}, {5.0f, 5.0f, 5.0f}},
                          Aabb{{6.0f, 0.0f, 0.0f}, {9.0f, 9.0f, 9.0f}}));
static_assert(Intersects(Segment{{0.0f, 0.0f, 0.0f}, {10.0f, 0.0f, 0.0f}},
                         Sphere{{5.0f, 1.0f, 0.0f}, 2.0f}));
static_assert(!Intersects(Segment{{0.0f, 0.0f, 0.0f}, {10.0f, 0.0f, 0.0f}},
                          Sphere{{5.0f, 3.0f, 0.0f}, 2.0f}));
} // namespace detail_geom_checks

} // namespace fn
