# API: `sdk/include/fn/geom.hpp`

## `fn::Vec2::Dot`

```cpp
constexpr float Dot(Vec2 o) const noexcept { return x * o.x + y * o.y; }
```

- **What:** скалярное произведение.
- **Low-level:** два умножения и сложение, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::Cross`

```cpp
constexpr float Cross(Vec2 o) const noexcept { return x * o.y - y * o.x; }
```

- **What:** z-компонента векторного произведения (знак — сторона поворота).
- **Low-level:** два умножения и вычитание, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::LengthSqr`

```cpp
constexpr float LengthSqr() const noexcept { return x * x + y * y; }
```

- **What:** квадрат длины (без корня — для сравнений расстояний).
- **Low-level:** два умножения и сложение, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::Length`

```cpp
constexpr float Length() const noexcept { return Sqrt(x * x + y * y); }
```

- **What:** длина через детерминированный fn::Sqrt (ноль даёт ноль).
- **Low-level:** fn::Sqrt над суммой квадратов, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::Dist`

```cpp
constexpr float Dist(Vec2 o) const noexcept { return (*this - o).Length(); }
```

- **What:** расстояние до другого вектора.
- **Low-level:** fn::Sqrt над квадратом разности, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::Normalized`

```cpp
constexpr Vec2 Normalized() const noexcept {
```

- **What:** единичный вектор того же направления (ноль даёт ноль).
- **Low-level:** деление на длину с порогом 1e-9, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::Lerp`

```cpp
constexpr Vec2 Lerp(Vec2 to, float t) const noexcept {
```

- **What:** покомпонентная линейная интерполяция.
- **Low-level:** fn::Lerp по каждой компоненте, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::Project`

```cpp
constexpr Vec2 Project(Vec2 onto) const noexcept {
```

- **What:** проекция на ненулевое направление (ноль даёт ноль).
- **Low-level:** dot/len2 с защитой от деления на ноль, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::Reflect`

```cpp
constexpr Vec2 Reflect(Vec2 normal) const noexcept {
```

- **What:** отражение от нормали (нормаль обязана быть единичной).
- **Low-level:** v - 2*dot*n, только mul+add.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec2::Rotate`

```cpp
constexpr Vec2 Rotate(float rad) const noexcept {
```

- **What:** поворот на угол в радианах против часовой.
- **Low-level:** fn::Cos/fn::Sin, детерминированные.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::Dot`

```cpp
constexpr float Dot(Vec3 o) const noexcept {
```

- **What:** скалярное произведение.
- **Low-level:** три умножения и сложения, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::Cross`

```cpp
constexpr Vec3 Cross(Vec3 o) const noexcept {
```

- **What:** векторное произведение.
- **Low-level:** шесть умножений и три вычитания, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::LengthSqr`

```cpp
constexpr float LengthSqr() const noexcept { return x * x + y * y + z * z; }
```

- **What:** квадрат длины (без корня — для сравнений расстояний).
- **Low-level:** сумма квадратов, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::Length`

```cpp
constexpr float Length() const noexcept { return Sqrt(LengthSqr()); }
```

- **What:** длина через детерминированный fn::Sqrt (ноль даёт ноль).
- **Low-level:** fn::Sqrt над суммой квадратов, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::Dist`

```cpp
constexpr float Dist(Vec3 o) const noexcept { return (*this - o).Length(); }
```

- **What:** расстояние до другого вектора.
- **Low-level:** fn::Sqrt над квадратом разности, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::Normalized`

```cpp
constexpr Vec3 Normalized() const noexcept {
```

- **What:** единичный вектор того же направления (ноль даёт ноль).
- **Low-level:** деление на длину с порогом 1e-9, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::Lerp`

```cpp
constexpr Vec3 Lerp(Vec3 to, float t) const noexcept {
```

- **What:** покомпонентная линейная интерполяция.
- **Low-level:** fn::Lerp по каждой компоненте, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::Project`

```cpp
constexpr Vec3 Project(Vec3 onto) const noexcept {
```

- **What:** проекция на ненулевое направление (ноль даёт ноль).
- **Low-level:** dot/len2 с защитой от деления на ноль, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec3::Reflect`

```cpp
constexpr Vec3 Reflect(Vec3 normal) const noexcept {
```

- **What:** отражение от нормали (нормаль обязана быть единичной).
- **Low-level:** v - 2*dot*n, только mul+add.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec4::Dot`

```cpp
constexpr float Dot(Vec4 o) const noexcept {
```

- **What:** скалярное произведение.
- **Low-level:** четыре умножения и сложения, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec4::Length`

```cpp
constexpr float Length() const noexcept { return Sqrt(Dot(*this)); }
```

- **What:** длина через детерминированный fn::Sqrt (ноль даёт ноль).
- **Low-level:** fn::Sqrt над суммой квадратов, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec4::Normalized`

```cpp
constexpr Vec4 Normalized() const noexcept {
```

- **What:** единичный вектор того же направления (ноль даёт ноль).
- **Low-level:** деление на длину с порогом 1e-9, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Vec4::Lerp`

```cpp
constexpr Vec4 Lerp(Vec4 to, float t) const noexcept {
```

- **What:** покомпонентная линейная интерполяция.
- **Low-level:** fn::Lerp по каждой компоненте, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Point2::Dist`

```cpp
constexpr float Dist(Point2 o) const noexcept {
```

- **What:** расстояние до другой точки в плоскости.
- **Low-level:** fn::Sqrt над квадратом разности, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Point3::Dist`

```cpp
constexpr float Dist(Point3 o) const noexcept {
```

- **What:** расстояние до другой точки.
- **Low-level:** fn::Sqrt над квадратом разности, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Point3::Dist2D`

```cpp
constexpr float Dist2D(Point3 o) const noexcept {
```

- **What:** расстояние в плоскости земли (без высоты).
- **Low-level:** fn::Hypot над dx/dy, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Quat::Identity`

```cpp
static constexpr Quat Identity() noexcept { return Quat{0.0f, 0.0f, 0.0f, 1.0f}; }
```

- **What:** тождественный поворот.
- **Low-level:** константа {0, 0, 0, 1}, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Quat::FromAxisAngle`

```cpp
static constexpr Quat FromAxisAngle(Vec3 axis, float rad) noexcept {
```

- **What:** поворот на угол (радианы) вокруг ненулевой оси.
- **Low-level:** полуугол + fn::Sin/fn::Cos; нулевая ось даёт Identity.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Quat::Conjugate`

```cpp
constexpr Quat Conjugate() const noexcept { return {-x, -y, -z, w}; }
```

- **What:** сопряжённый кватернион (для единичного — обратный поворот).
- **Low-level:** смена знака векторной части, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Quat::Normalized`

```cpp
constexpr Quat Normalized() const noexcept {
```

- **What:** нормировка к единичной длине (ноль даёт Identity).
- **Low-level:** деление на fn::Sqrt нормы с порогом, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Quat::Rotate`

```cpp
constexpr Vec3 Rotate(Vec3 v) const noexcept {
```

- **What:** поворот вектора кватернионом (q обязателен единичным).
- **Low-level:** q * (v, 0) * conj(q), только mul+add.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Quat::Slerp`

```cpp
static constexpr Quat Slerp(Quat a, Quat b, float t) noexcept {
```

- **What:** сферическая интерполяция единичных поворотов (кратчайшая дуга).
- **Low-level:** угол через acos-подобный отбор + fn::Sin взвесей; почти совпадающие повороты идут линейно во избежание деления на ноль.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::NormDeg180`

```cpp
constexpr float NormDeg180(float d) noexcept {
```

- **What:** нормализация угла в градусах к [-180, 180) (|d| <= 1e9, иначе NaN).
- **Low-level:** округление до целых оборотов + одна коррекция, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::ClosestPointOnSegment`

```cpp
constexpr Point3 ClosestPointOnSegment(Segment s, Point3 p) noexcept {
```

- **What:** ближайшая к точке точка отрезка (вырожденный отрезок даёт a).
- **Low-level:** проекция на направление с зажимом t в [0, 1], без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::DistanceToSegment`

```cpp
constexpr float DistanceToSegment(Segment s, Point3 p) noexcept {
```

- **What:** расстояние от точки до отрезка.
- **Low-level:** ClosestPointOnSegment + длина разности через fn::Sqrt.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Contains`

```cpp
constexpr bool Contains(const Circle &c, Point3 p) noexcept {
```

- **What:** точка внутри земного круга (строго 2D, z игнорируется).
- **Low-level:** квадрат расстояния в XY против квадрата радиуса.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Contains`

```cpp
constexpr bool Contains(const Cone &c, Point3 p) noexcept {
```

- **What:** точка внутри 3D-конуса (ось обязана быть единичной).
- **Low-level:** угол между d и осью <= half через косинус, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Contains`

```cpp
constexpr bool Contains(const Aabb &b, Point3 p) noexcept {
```

- **What:** точка внутри осевого ящика (границы включительно).
- **Low-level:** шесть сравнений, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Intersects`

```cpp
constexpr bool Intersects(const Circle &a, const Circle &b) noexcept {
```

- **What:** пересечение земных кругов (строго 2D).
- **Low-level:** квадрат расстояния центров против квадрата суммы радиусов.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Intersects`

```cpp
constexpr bool Intersects(const Aabb &a, const Aabb &b) noexcept {
```

- **What:** пересечение осевых ящиков (границы включительно).
- **Low-level:** шесть сравнений на разделение осей, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Intersects`

```cpp
constexpr bool Intersects(Segment s, const Sphere &sp) noexcept {
```

- **What:** отрезок задевает шар (луч навылет, коридор урона).
- **Low-level:** ближайшая точка отрезка + радиус, без <cmath> кроме Sqrt.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).