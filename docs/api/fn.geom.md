# API: `sdk/include/fn/geom.hpp`

## `fn::Vec2::Dot`

```cpp
constexpr float Dot(Vec2 o) const noexcept { return x * o.x + y * o.y; }
```

- **What:** What: скалярное произведение.
- **Low-level:** Low-level: два умножения и сложение, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::Cross`

```cpp
constexpr float Cross(Vec2 o) const noexcept { return x * o.y - y * o.x; }
```

- **What:** What: z-компонента векторного произведения (знак — сторона поворота).
- **Low-level:** Low-level: два умножения и вычитание, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::LengthSqr`

```cpp
constexpr float LengthSqr() const noexcept { return x * x + y * y; }
```

- **What:** What: квадрат длины (без корня — для сравнений расстояний).
- **Low-level:** Low-level: два умножения и сложение, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::Length`

```cpp
constexpr float Length() const noexcept { return Sqrt(x * x + y * y); }
```

- **What:** What: длина через детерминированный fn::Sqrt (ноль даёт ноль).
- **Low-level:** Low-level: fn::Sqrt над суммой квадратов, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::Dist`

```cpp
constexpr float Dist(Vec2 o) const noexcept { return (*this - o).Length(); }
```

- **What:** What: расстояние до другого вектора.
- **Low-level:** Low-level: fn::Sqrt над квадратом разности, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::Normalized`

```cpp
constexpr Vec2 Normalized() const noexcept {
```

- **What:** What: единичный вектор того же направления (ноль даёт ноль).
- **Low-level:** Low-level: деление на длину с порогом 1e-9, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::Lerp`

```cpp
constexpr Vec2 Lerp(Vec2 to, float t) const noexcept {
```

- **What:** What: покомпонентная линейная интерполяция.
- **Low-level:** Low-level: fn::Lerp по каждой компоненте, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::Project`

```cpp
constexpr Vec2 Project(Vec2 onto) const noexcept {
```

- **What:** What: проекция на ненулевое направление (ноль даёт ноль).
- **Low-level:** Low-level: dot/len2 с защитой от деления на ноль, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::Reflect`

```cpp
constexpr Vec2 Reflect(Vec2 normal) const noexcept {
```

- **What:** What: отражение от нормали (нормаль обязана быть единичной).
- **Low-level:** Low-level: v - 2*dot*n, только mul+add.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec2::Rotate`

```cpp
constexpr Vec2 Rotate(float rad) const noexcept {
```

- **What:** What: поворот на угол в радианах против часовой.
- **Low-level:** Low-level: fn::Cos/fn::Sin, детерминированные.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::Dot`

```cpp
constexpr float Dot(Vec3 o) const noexcept {
```

- **What:** What: скалярное произведение.
- **Low-level:** Low-level: три умножения и сложения, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::Cross`

```cpp
constexpr Vec3 Cross(Vec3 o) const noexcept {
```

- **What:** What: векторное произведение.
- **Low-level:** Low-level: шесть умножений и три вычитания, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::LengthSqr`

```cpp
constexpr float LengthSqr() const noexcept { return x * x + y * y + z * z; }
```

- **What:** What: квадрат длины (без корня — для сравнений расстояний).
- **Low-level:** Low-level: сумма квадратов, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::Length`

```cpp
constexpr float Length() const noexcept { return Sqrt(LengthSqr()); }
```

- **What:** What: длина через детерминированный fn::Sqrt (ноль даёт ноль).
- **Low-level:** Low-level: fn::Sqrt над суммой квадратов, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::Dist`

```cpp
constexpr float Dist(Vec3 o) const noexcept { return (*this - o).Length(); }
```

- **What:** What: расстояние до другого вектора.
- **Low-level:** Low-level: fn::Sqrt над квадратом разности, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::Normalized`

```cpp
constexpr Vec3 Normalized() const noexcept {
```

- **What:** What: единичный вектор того же направления (ноль даёт ноль).
- **Low-level:** Low-level: деление на длину с порогом 1e-9, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::Lerp`

```cpp
constexpr Vec3 Lerp(Vec3 to, float t) const noexcept {
```

- **What:** What: покомпонентная линейная интерполяция.
- **Low-level:** Low-level: fn::Lerp по каждой компоненте, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::Project`

```cpp
constexpr Vec3 Project(Vec3 onto) const noexcept {
```

- **What:** What: проекция на ненулевое направление (ноль даёт ноль).
- **Low-level:** Low-level: dot/len2 с защитой от деления на ноль, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec3::Reflect`

```cpp
constexpr Vec3 Reflect(Vec3 normal) const noexcept {
```

- **What:** What: отражение от нормали (нормаль обязана быть единичной).
- **Low-level:** Low-level: v - 2*dot*n, только mul+add.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec4::Dot`

```cpp
constexpr float Dot(Vec4 o) const noexcept {
```

- **What:** What: скалярное произведение.
- **Low-level:** Low-level: четыре умножения и сложения, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec4::Length`

```cpp
constexpr float Length() const noexcept { return Sqrt(Dot(*this)); }
```

- **What:** What: длина через детерминированный fn::Sqrt (ноль даёт ноль).
- **Low-level:** Low-level: fn::Sqrt над суммой квадратов, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec4::Normalized`

```cpp
constexpr Vec4 Normalized() const noexcept {
```

- **What:** What: единичный вектор того же направления (ноль даёт ноль).
- **Low-level:** Low-level: деление на длину с порогом 1e-9, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec4::Lerp`

```cpp
constexpr Vec4 Lerp(Vec4 to, float t) const noexcept {
```

- **What:** What: покомпонентная линейная интерполяция.
- **Low-level:** Low-level: fn::Lerp по каждой компоненте, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Point2::Dist`

```cpp
constexpr float Dist(Point2 o) const noexcept {
```

- **What:** What: расстояние до другой точки в плоскости.
- **Low-level:** Low-level: fn::Sqrt над квадратом разности, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Point3::Dist`

```cpp
constexpr float Dist(Point3 o) const noexcept {
```

- **What:** What: расстояние до другой точки.
- **Low-level:** Low-level: fn::Sqrt над квадратом разности, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Point3::Dist2D`

```cpp
constexpr float Dist2D(Point3 o) const noexcept {
```

- **What:** What: расстояние в плоскости земли (без высоты).
- **Low-level:** Low-level: fn::Hypot над dx/dy, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Quat::Identity`

```cpp
static constexpr Quat Identity() noexcept { return Quat{0.0f, 0.0f, 0.0f, 1.0f}; }
```

- **What:** What: тождественный поворот.
- **Low-level:** Low-level: константа {0, 0, 0, 1}, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Quat::FromAxisAngle`

```cpp
static constexpr Quat FromAxisAngle(Vec3 axis, float rad) noexcept {
```

- **What:** What: поворот на угол (радианы) вокруг ненулевой оси.
- **Low-level:** Low-level: полуугол + fn::Sin/fn::Cos; нулевая ось даёт Identity.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Quat::Conjugate`

```cpp
constexpr Quat Conjugate() const noexcept { return {-x, -y, -z, w}; }
```

- **What:** What: сопряжённый кватернион (для единичного — обратный поворот).
- **Low-level:** Low-level: смена знака векторной части, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Quat::Normalized`

```cpp
constexpr Quat Normalized() const noexcept {
```

- **What:** What: нормировка к единичной длине (ноль даёт Identity).
- **Low-level:** Low-level: деление на fn::Sqrt нормы с порогом, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Quat::Rotate`

```cpp
constexpr Vec3 Rotate(Vec3 v) const noexcept {
```

- **What:** What: поворот вектора кватернионом (q обязателен единичным).
- **Low-level:** Low-level: q * (v, 0) * conj(q), только mul+add.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Quat::Slerp`

```cpp
static constexpr Quat Slerp(Quat a, Quat b, float t) noexcept {
```

- **What:** What: сферическая интерполяция единичных поворотов (кратчайшая дуга).
- **Low-level:** Low-level: угол через acos-подобный отбор + fn::Sin взвесей; почти
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::NormDeg180`

```cpp
constexpr float NormDeg180(float d) noexcept {
```

- **What:** What: нормализация угла в градусах к [-180, 180) (|d| <= 1e9, иначе NaN).
- **Low-level:** Low-level: округление до целых оборотов + одна коррекция, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::ClosestPointOnSegment`

```cpp
constexpr Point3 ClosestPointOnSegment(Segment s, Point3 p) noexcept {
```

- **What:** What: ближайшая к точке точка отрезка (вырожденный отрезок даёт a).
- **Low-level:** Low-level: проекция на направление с зажимом t в [0, 1], без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::DistanceToSegment`

```cpp
constexpr float DistanceToSegment(Segment s, Point3 p) noexcept {
```

- **What:** What: расстояние от точки до отрезка.
- **Low-level:** Low-level: ClosestPointOnSegment + длина разности через fn::Sqrt.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Contains`

```cpp
constexpr bool Contains(const Circle &c, Point3 p) noexcept {
```

- **What:** What: точка внутри земного круга (строго 2D, z игнорируется).
- **Low-level:** Low-level: квадрат расстояния в XY против квадрата радиуса.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Contains`

```cpp
constexpr bool Contains(const Cone &c, Point3 p) noexcept {
```

- **What:** What: точка внутри 3D-конуса (ось обязана быть единичной).
- **Low-level:** Low-level: угол между d и осью <= half через косинус, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Contains`

```cpp
constexpr bool Contains(const Aabb &b, Point3 p) noexcept {
```

- **What:** What: точка внутри осевого ящика (границы включительно).
- **Low-level:** Low-level: шесть сравнений, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Intersects`

```cpp
constexpr bool Intersects(const Circle &a, const Circle &b) noexcept {
```

- **What:** What: пересечение земных кругов (строго 2D).
- **Low-level:** Low-level: квадрат расстояния центров против квадрата суммы радиусов.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Intersects`

```cpp
constexpr bool Intersects(const Aabb &a, const Aabb &b) noexcept {
```

- **What:** What: пересечение осевых ящиков (границы включительно).
- **Low-level:** Low-level: шесть сравнений на разделение осей, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Intersects`

```cpp
constexpr bool Intersects(Segment s, const Sphere &sp) noexcept {
```

- **What:** What: отрезок задевает шар (луч навылет, коридор урона).
- **Low-level:** Low-level: ближайшая точка отрезка + радиус, без <cmath> кроме Sqrt.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).