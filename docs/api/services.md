# API: `sdk/include/dota/services.hpp`

## `dota::InterceptContext::Mutate`

```cpp
EventPayload& Mutate() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::InterceptContext::Block`

```cpp
void Block() noexcept { flow_ = InterceptFlow::Block; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::InterceptContext::State`

```cpp
InterceptFlow State() const noexcept { return flow_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::NetPacketEvent::As`

```cpp
template <typename ProtoStruct> ProtoStruct* As() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Spatial::IsTraversable`

```cpp
inline bool IsTraversable(Vector pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Spatial::BuildPath`

```cpp
inline std::span<const Vector> BuildPath( Vector start, Vector end, bool ignore_trees = false, const NpcMap* map = nullptr) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::SimWorld::Capture`

```cpp
public: static SimWorld Capture(CEntity center, Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::SimWorld::Capture`

```cpp
static SimWorld Capture(CEntity center, float radius = 2200.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::SimWorld::Fork`

```cpp
SimWorld Fork() const noexcept { return *this; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::SimWorld::InjectAction`

```cpp
void InjectAction(Handle act, Handle target, Vec3 pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::SimWorld::Step`

```cpp
void Step(Duration d, uint8_t adversary_lvl = 1) noexcept { Step(d.seconds, adversary_lvl); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::SimWorld::Step`

```cpp
void Step(float duration, uint8_t adversary_lvl = 1) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::LoadFont`

```cpp
inline FontHandle LoadFont( std::string_view name, Enum::FontCreate flags = Enum::FontCreate::AntiAlias, int32_t weight = 400) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::LoadSystemFont`

```cpp
inline FontHandle LoadSystemFont( Enum::FontFamily family = Enum::FontFamily::MuseoSansEx, Enum::FontCreate flags = Enum::FontCreate::AntiAlias, Enum::FontWeight weight = Enum::FontWeight::Regular) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::WorldToScreen`

```cpp
inline ScreenPoint WorldToScreen(Vector world_pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::ScreenSize`

```cpp
inline Vec2 ScreenSize() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::TextSize`

```cpp
inline Vec2 TextSize(FontHandle font, float size, std::string_view text) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Text`

```cpp
inline void Text(FontHandle font, float size, std::string_view text, Vec2 pos, Color col) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::FilledRect`

```cpp
inline void FilledRect(Vec2 start, Vec2 end, Color col, float rounding = 0.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Circle`

```cpp
inline void Circle(Vec2 center, float radius, Color col, float thickness = 1.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Circle3D`

```cpp
inline void Circle3D(Vec3 center, float radius, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Circle3D`

```cpp
inline void Circle3D(Vec3 center, Distance radius, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Line3D`

```cpp
inline void Line3D(Vec3 p1, Vec3 p2, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Line2D`

```cpp
inline void Line2D(Vec2 a, Vec2 b, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::RectOutline`

```cpp
inline void RectOutline(Vec2 min_pt, Vec2 max_pt, Color col, float thickness = 1.0f, float rounding = 0.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::GradientRect`

```cpp
inline void GradientRect(Vec2 min_pt, Vec2 max_pt, Color c_tl, Color c_tr, Color c_br, Color c_bl) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Arc2D`

```cpp
inline void Arc2D( Vec2 center, float radius, float start_deg, float sweep_deg, Color col, float thickness = 2.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Arc2D`

```cpp
inline void Arc2D( Vec2 center, float radius, AngleDeg start_deg, AngleDeg sweep_deg, Color col, float thickness = 2.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::ProgressRing`

```cpp
inline void ProgressRing( Vec2 center, float radius, float fraction_0_to_1, Color fg, Color bg = Color(0, 0, 0, 140), float thickness = 3.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Polyline2D`

```cpp
inline void Polyline2D( std::span<const Vec2> pts, Color col, float thickness = 1.5f, bool closed = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Polyline3D`

```cpp
inline void Polyline3D( std::span<const WorldPos> pts, Color col, float thickness = 1.5f, bool closed = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::HeroIcon`

```cpp
inline void HeroIcon(HeroId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::AbilityIcon`

```cpp
inline void AbilityIcon(AbilityId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Image`

```cpp
inline void Image(Enum::IconKind kind, Hash32 id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Dim`

```cpp
inline void Dim(Vec2 min_pt, Vec2 max_pt, Color col) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Triangle`

```cpp
inline void Triangle(Vec2 a, Vec2 b, Vec2 c, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::ItemIcon`

```cpp
inline void ItemIcon(ItemId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Circle3D`

```cpp
} namespace Draw { inline void Circle3D(Vec3 center, float radius, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Circle3D`

```cpp
inline void Circle3D(Vec3 center, Distance radius, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Line3D`

```cpp
inline void Line3D(Vec3 p1, Vec3 p2, Color col, float thickness = 1.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::WorldToScreen`

```cpp
inline std::optional<Vec2> WorldToScreen(Vec3 world_pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Text`

```cpp
inline void Text(Vec2 pos, std::string_view text, Color col, float size = 14.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::CParticle`

```cpp
constexpr explicit CParticle(int32_t idx) noexcept : index_(idx) {} static CParticle Create( std::string_view vpcf, Enum::ParticleAttachment attach, CEntity owner = {}) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::SetControlPoint`

```cpp
void SetControlPoint(int32_t cp, Vector val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::SetShouldDraw`

```cpp
void SetShouldDraw(bool should_draw) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Index`

```cpp
constexpr int32_t Index() const noexcept { return index_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::Destroy`

```cpp
void Destroy() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::RangeRingParticle::Create`

```cpp
public: void Create(CEntity owner, Distance radius, Color col) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::RangeRingParticle::SetRadius`

```cpp
void SetRadius(Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::RangeRingParticle::SetColor`

```cpp
void SetColor(Color col) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::RangeRingParticle::Destroy`

```cpp
void Destroy() noexcept { raw_.Destroy(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Expose`

```cpp
} namespace SDK { template <typename T> inline bool Expose(const T* impl) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Use`

```cpp
template <typename T> inline const T* Use() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Handle::Open`

```cpp
public: static Handle Open() noexcept { return Handle{}; }
```

- **What:** What: взять захват сервиса (пустой, пока Get не вернул Ok).
- **Low-level:** Low-level: только zero-init, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Handle::Get`

```cpp
fn::Result<const T*, SvcFault> Get() const noexcept {
```

- **What:** What: переопросить ядро и вернуть живой интерфейс или причину отказа.
- **Low-level:** Low-level: один верб Service_QueryVersioned через общий detail-хелпер.
- **Cost:** Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
- **Thread:** Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** поиск в таблице сервисов под мьютексом, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Handle::Has`

```cpp
bool Has() const noexcept { return Get().IsOk(); }
```

- **What:** What: проверить наличие живого провайдера без открытия.
- **Low-level:** Low-level: сводится к Get().IsOk(), один верб Service_QueryVersioned.
- **Cost:** Cost: как один QueryVersioned; без аллокаций.
- **Thread:** Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** как один QueryVersioned; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Need::Get`

```cpp
static const T* Get() noexcept {
```

- **What:** What: открыть обязательный сервис; null — провайдера нет или версия старее.
- **Low-level:** Low-level: один верб Service_QueryVersioned, без копирования.
- **Cost:** Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
- **Thread:** Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** поиск в таблице сервисов под мьютексом, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Need::Open`

```cpp
static Handle<T> Open() noexcept { return Handle<T>::Open(); }
```

- **What:** What: взять самопустеющий захват обязательного сервиса.
- **Low-level:** Low-level: только zero-init, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Want::Get`

```cpp
static const T* Get() noexcept {
```

- **What:** What: открывает необязательный сервис; null — норма (провайдера нет).
- **Low-level:** Low-level: делегирует Need<T>::Get, один верб Service_QueryVersioned.
- **Cost:** Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
- **Thread:** Thread: любой уровень, где доступна API-таблица.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** поиск в таблице сервисов под мьютексом, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Want::Open`

```cpp
static Handle<T> Open() noexcept { return Handle<T>::Open(); }
```

- **What:** What: взять самопустеющий захват необязательного сервиса.
- **Low-level:** Low-level: только zero-init, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Want::Has`

```cpp
static bool Has() noexcept { return Open().Has(); }
```

- **What:** What: проверяет наличие провайдера сервиса без открытия.
- **Low-level:** Low-level: сводится к Open().Has(), один верб Service_QueryVersioned.
- **Cost:** Cost: как один QueryVersioned; без аллокаций.
- **Thread:** Thread: любой уровень, где доступна API-таблица.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** как один QueryVersioned; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Mailbox::TryPush`

```cpp
public: bool TryPush(const T& msg) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: положить сообщение; false — очередь полна (сообщение отброшено).
- **Low-level:** Low-level: копия в слот под счётчиком, без вербов хоста.
- **Cost:** Cost: O(1), одна копия T, без аллокаций.
- **Thread:** Thread: см. класс: порядок — ответственностью поставщика.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), одна копия T, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Mailbox::TryPop`

```cpp
bool TryPop(T& out) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: забрать старейшее сообщение; false — очередь пуста.
- **Low-level:** Low-level: копия из слота под счётчиком, без вербов хоста.
- **Cost:** Cost: O(1), одна копия T, без аллокаций.
- **Thread:** Thread: см. класс: порядок — ответственностью поставщика.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), одна копия T, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Mailbox::Size`

```cpp
size_t Size() const noexcept { return count_; }
```

- **What:** What: число непрочитанных сообщений.
- **Low-level:** Low-level: чтение счётчика, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: см. класс: порядок — ответственностью поставщика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Mailbox::Clear`

```cpp
void Clear() noexcept { head_ = 0; count_ = 0; }
```

- **What:** What: сбросить очередь без чтения.
- **Low-level:** Low-level: только счётчики, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: см. класс: порядок — ответственностью поставщика.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Mailbox::Receive`

```cpp
MailboxReceive<T, N> Receive(uint32_t timeout_ticks = 150) noexcept;
```

- **What:** What: ожидание сообщения (`co_await mailbox.Receive()` из dota::Task:
- **Low-level:** Low-level: объявление; тело строит сендер, без вербов.
- **Cost:** Cost: ноль до постановки; диспетч на тик пока пусто.
- **Thread:** Thread: owning thread ящика; постановка — игровой тик внутри Task.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль до постановки; диспетч на тик пока пусто.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Shared::Publish`

```cpp
public: void Publish(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: опубликовать новую версию снимка.
- **Low-level:** Low-level: копия в ячейку + инкремент поколения под спинлоком.
- **Cost:** Cost: одна копия T, без аллокаций.
- **Thread:** Thread: единственный писатель (игровой поток).
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия T, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Shared::Snapshot`

```cpp
bool Snapshot(T& out, uint64_t& seen) const noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: забрать снимок, если поколение новее seen; seen обновляется.
- **Low-level:** Low-level: сравнение поколений + копия под спинлоком.
- **Cost:** Cost: ноль копий без изменений, одна копия T на новую версию.
- **Thread:** Thread: любой поток; конкурентный Publish даёт целое (старое или новое)
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль копий без изменений, одна копия T на новую версию.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Shared::Generation`

```cpp
uint64_t Generation() const noexcept {
```

- **What:** What: текущее поколение (для диагностики журнала).
- **Low-level:** Low-level: чтение счётчика под спинлоком, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток.
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Extension::Add`

```cpp
public: bool Add(Hash64 id, Fn* fn) noexcept {
```

- **What:** What: добавить реализацию под id; false — нет места или fn null.
- **Low-level:** Low-level: запись в первый свободный слот, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: уровень Init (регистрация до первого чтения).
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Extension::Find`

```cpp
Fn* Find(Hash64 id) const noexcept {
```

- **What:** What: найти реализацию под id; null — не зарегистрирована.
- **Low-level:** Low-level: линейный поиск, без вербов хоста.
- **Cost:** Cost: O(N), без аллокаций.
- **Thread:** Thread: любой уровень после Init.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(N), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Extension::Size`

```cpp
size_t Size() const noexcept { return count_; }
```

- **What:** What: число зарегистрированных реализаций.
- **Low-level:** Low-level: чтение счётчика, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой уровень после Init.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Contract::Open`

```cpp
static const Shared<T>* Open() noexcept {
```

- **What:** What: открыть ячейку контракта (null — нет провайдера или версия старше).
- **Low-level:** Low-level: один верб Service_QueryVersioned, без копирования.
- **Cost:** Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
- **Thread:** Thread: Init (OnLoad), Game и Worker (верб под мьютексом хоста;
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** поиск в таблице сервисов под мьютексом, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Contract::Expose`

```cpp
static bool Expose(Shared<T>* cell, SemVer version) noexcept {
```

- **What:** What: опубликовать ячейку контракта под версией (вызывает писатель в OnLoad).
- **Low-level:** Low-level: один верб Service_RegisterVersioned, без копирования значения.
- **Cost:** Cost: как регистрация сервиса, без аллокаций значения.
- **Thread:** Thread: уровень Init (OnLoad).
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** как регистрация сервиса, без аллокаций значения.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Publish::Write`

```cpp
void Write(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: опубликовать новую версию значения (инкремент поколения).
- **Low-level:** Low-level: копия в ячейку, без вербов хоста.
- **Cost:** Cost: одна копия T, без аллокаций.
- **Thread:** Thread: игровой поток.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия T, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Publish::Generation`

```cpp
uint64_t Generation() const noexcept { return cell.Generation(); }
```

- **What:** What: текущее поколение (для диагностики журнала).
- **Low-level:** Low-level: чтение счётчика, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: см. Contract.
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Subscribe::Read`

```cpp
bool Read(T& out) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: забрать снимок, если поколение новее seen (seen обновляется).
- **Low-level:** Low-level: Contract<T>::Open + Shared::Snapshot, одна копия новой версии.
- **Cost:** Cost: ноль копий без изменений, одна копия T на новую версию.
- **Thread:** Thread: любой поток (конкурентный Publish безопасен, см. Shared).
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль копий без изменений, одна копия T на новую версию.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Subscribe::Seen`

```cpp
uint64_t Seen() const noexcept { return seen_; }
```

- **What:** What: последнее виденное поколение (для диагностики журнала).
- **Low-level:** Low-level: чтение счётчика, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: см. Read.
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::CircuitBreaker::ReportOk`

```cpp
void ReportOk() noexcept {
```

- **What:** What: зафиксировать успех (закрытие; сброс счётчика подряд идущих сбоев).
- **Low-level:** Low-level: обнуление счётчика и флагов, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: см. класс.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::CircuitBreaker::ReportFail`

```cpp
void ReportFail(float now_game_time) noexcept {
```

- **What:** What: зафиксировать сбой (размыкание по достижении порога; упавшая
- **Low-level:** Low-level: инкремент счётчика, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: см. класс.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::CircuitBreaker::IsOpen`

```cpp
bool IsOpen() const noexcept { return open_; }
```

- **What:** What: разомкнут ли сейчас (для инспектора и метрик).
- **Low-level:** Low-level: чтение флага, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: см. класс.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::CircuitBreaker::IsProbing`

```cpp
bool IsProbing() const noexcept { return probing_; }
```

- **What:** What: летит ли единственная полуоткрытая проба (для инспектора).
- **Low-level:** Low-level: чтение флага, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: см. класс.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::CircuitBreaker::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: сбросить в закрытое (звать при старте матча / выгрузке).
- **Low-level:** Low-level: обнуление полей, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: см. класс.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::CircuitBreaker::BeginMatch`

```cpp
void BeginMatch() noexcept { Reset(); }
```

- **What:** What: начало матча — то же, что Reset (игровое время сброшено в 0).
- **Low-level:** Low-level: см. Reset.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой поток (старт матча).
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::fx::GuardedCall`

```cpp
template <typename AttemptFn, typename SleepFn> bool GuardedCall(SvcMetrics& m, CircuitBreaker& br, float now_game_time, AttemptFn&& attempt, const RetryBackoff& cfg, SleepFn&& sleep) noexcept(noexcept(static_cast<bool>(attempt())) && noexc
```

- **What:** What: выполнить синхронный вызов сервиса (attempt возвращает bool):
- **Low-level:** Low-level: Allow/Report* breaker, счётчики, вызовы attempt/sleep; вербы —
- **Cost:** Cost: ноль попыток при разомкнутом breaker; иначе <= max_attempts попыток
- **Thread:** Thread: вызывающий поток (попытки синхронны; на игровом потоке sleep
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль попыток при разомкнутом breaker; иначе <= max_attempts попыток
- **Source:** —
- **Since:** build 11300839

## `dota::fx::SetHumanizerMode`

```cpp
} namespace Runtime { inline void SetHumanizerMode(HumanizerMode mode) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Subscribe`

```cpp
inline uint64_t Subscribe(TopicId topic, EventCallback cb, void* ctx, int32_t priority = 500) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::Hash64Str`

```cpp
} struct IOrderService { static constexpr Hash64 ID = Hash64Str();
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::SubmitNoTarget`

```cpp
void SubmitNoTarget(CEntity issuer, Handle action, Enum::OrderPriority priority) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::SubmitTarget`

```cpp
void SubmitTarget(CEntity issuer, Handle action, Handle target, Enum::OrderPriority priority) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::SubmitPosition`

```cpp
void SubmitPosition(CEntity issuer, Handle action, Vec3 pos, Enum::OrderPriority priority) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::SubmitAttack`

```cpp
void SubmitAttack(CEntity issuer, Handle target, Enum::OrderPriority priority) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::fx::SubmitMoveTo`

```cpp
void SubmitMoveTo(CEntity issuer, Vec3 pos, Enum::OrderPriority priority) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::FarmSpot::Tier`

```cpp
constexpr Enum::CampTier Tier() const noexcept { return static_cast<Enum::CampTier>(camp_type); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::FarmSpot::PartnerTier`

```cpp
constexpr Enum::CampTier PartnerTier() const noexcept { return static_cast<Enum::CampTier>(stand_spot.partner_type); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::FarmSpot::HasAncient`

```cpp
constexpr bool HasAncient() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::ITinkerBrainService::Hash64Str`

```cpp
static constexpr Hash64 ID = Hash64Str();
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::RoundedProgressRect`

```cpp
inline void RoundedProgressRect(Vec2 start, Vec2 end, Color col, float pct, float rounding = 4.0f, float thickness = 2.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::ShadowRect`

```cpp
inline void ShadowRect(Vec2 start, Vec2 end, Color col, float thickness = 8.0f, float rounding = 4.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::ShadowCircle`

```cpp
inline void ShadowCircle(Vec2 center, float radius, Color col, float thickness = 8.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::PushClip`

```cpp
inline void PushClip(Vec2 start, Vec2 end, bool intersect = true) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::PopClip`

```cpp
inline void PopClip() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::SetGlobalAlpha`

```cpp
inline void SetGlobalAlpha(float alpha) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::ResetGlobalAlpha`

```cpp
inline void ResetGlobalAlpha() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::CenteredNotification`

```cpp
inline void CenteredNotification(std::string_view text, float duration_sec = 2.5f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Render::CenteredNotification`

```cpp
inline void CenteredNotification(std::string_view text, Duration dur) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Particle::SetControlPoint`

```cpp
inline void SetControlPoint(int32_t index, int32_t cp, Vector val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Particle::SetShouldDraw`

```cpp
inline void SetShouldDraw(int32_t index, bool should_draw) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Particle::Destroy`

```cpp
inline void Destroy(int32_t index) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*