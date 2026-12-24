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
- **Since:** —

## `dota::InterceptContext::Block`

```cpp
void Block() noexcept { flow_ = InterceptFlow::Block; }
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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::Spatial::BestCircleAoE`

```cpp
template <typename UnitT> requires std::derived_from<UnitT, CEntity> inline AoESolution BestCircleAoE( Vector origin, float cast_range, float radius, std::span<const UnitT> candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestCircleAoE`

```cpp
template <typename UnitT> requires std::derived_from<UnitT, CEntity> inline AoESolution BestCircleAoE( Vector origin, Distance cast_range, Distance radius, std::span<const UnitT> candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestCircleAoEInto`

```cpp
template <detail_spatial::EntityRange RangeT> inline AoESolution BestCircleAoEInto( Vector origin, float cast_range, float radius, const RangeT& candidates, std::span<CNPC> out_targets) noexcept {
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
- **Since:** —

## `dota::Spatial::BestCircleAoEInto`

```cpp
template <detail_spatial::EntityRange RangeT> inline AoESolution BestCircleAoEInto( Vector origin, Distance cast_range, Distance radius, const RangeT& candidates, std::span<CNPC> out_targets) noexcept {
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
- **Since:** —

## `dota::Spatial::BestCircleAoE`

```cpp
template <detail_spatial::EntityRange RangeT> [[deprecated( )]] inline AoESolution BestCircleAoE( Vector origin, float cast_range, float radius, const RangeT& candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestCircleAoE`

```cpp
template <detail_spatial::EntityRange RangeT> [[deprecated( )]] inline AoESolution BestCircleAoE( Vector origin, Distance cast_range, Distance radius, const RangeT& candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestRectAoE`

```cpp
template <typename UnitT> requires std::derived_from<UnitT, CEntity> inline AoESolution BestRectAoE( Vector origin, float cast_range, float length, float width, std::span<const UnitT> candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestRectAoE`

```cpp
template <typename UnitT> requires std::derived_from<UnitT, CEntity> inline AoESolution BestRectAoE( Vector origin, Distance cast_range, Distance length, Distance width, std::span<const UnitT> candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestRectAoEInto`

```cpp
template <detail_spatial::EntityRange RangeT> inline AoESolution BestRectAoEInto( Vector origin, float cast_range, float length, float width, const RangeT& candidates, std::span<CNPC> out_targets) noexcept {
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
- **Since:** —

## `dota::Spatial::BestRectAoEInto`

```cpp
template <detail_spatial::EntityRange RangeT> inline AoESolution BestRectAoEInto( Vector origin, Distance cast_range, Distance length, Distance width, const RangeT& candidates, std::span<CNPC> out_targets) noexcept {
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
- **Since:** —

## `dota::Spatial::BestRectAoE`

```cpp
template <detail_spatial::EntityRange RangeT> [[deprecated( )]] inline AoESolution BestRectAoE( Vector origin, float cast_range, float length, float width, const RangeT& candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestRectAoE`

```cpp
template <detail_spatial::EntityRange RangeT> [[deprecated( )]] inline AoESolution BestRectAoE( Vector origin, Distance cast_range, Distance length, Distance width, const RangeT& candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestVectorAoE`

```cpp
template <typename UnitT> requires std::derived_from<UnitT, CEntity> inline std::pair<Vector, Vector> BestVectorAoE( Vector origin, float cast_range, float length, float width, std::span<const UnitT> candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestVectorAoE`

```cpp
template <typename UnitT> requires std::derived_from<UnitT, CEntity> inline std::pair<Vector, Vector> BestVectorAoE( Vector origin, Distance cast_range, Distance length, Distance width, std::span<const UnitT> candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestVectorAoE`

```cpp
template <detail_spatial::EntityRange RangeT> inline std::pair<Vector, Vector> BestVectorAoE( Vector origin, float cast_range, float length, float width, const RangeT& candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::BestVectorAoE`

```cpp
template <detail_spatial::EntityRange RangeT> inline std::pair<Vector, Vector> BestVectorAoE( Vector origin, Distance cast_range, Distance length, Distance width, const RangeT& candidates) noexcept {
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
- **Since:** —

## `dota::Spatial::FindSafestPointInDisc`

```cpp
inline Vector FindSafestPointInDisc(Vector center, float radius) noexcept {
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
- **Since:** —

## `dota::Spatial::FindSafestPointInDisc`

```cpp
inline Vector FindSafestPointInDisc(Vector center, Distance radius) noexcept {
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
- **Since:** —

## `dota::Jobs::ParallelFor`

```cpp
template <typename Fn> inline void ParallelFor(uint32_t count, Fn&& worker_fn) noexcept {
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
- **Since:** —

## `dota::GridNav::NpcMap::Handle`

```cpp
uint64_t Handle() const noexcept { return map_handle_; }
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
- **Since:** —

## `dota::GridNav::NpcMap::IsTraversable`

```cpp
bool IsTraversable(Vector pos) const noexcept {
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
- **Since:** —

## `dota::GridNav::NpcMap::BuildPath`

```cpp
std::span<const Vector> BuildPath(Vector start, Vector end, bool ignore_trees = false) const noexcept {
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
- **Since:** —

## `dota::GridNav::IsTraversable`

```cpp
inline bool IsTraversable(Vector pos) noexcept {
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
- **Since:** —

## `dota::GridNav::BuildPath`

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::SimWorld::InjectAction`

```cpp
void InjectAction(Handle act, Handle target, Vec3 pos) noexcept {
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
- **Since:** —

## `dota::SimWorld::Step`

```cpp
void Step(Duration d, uint8_t adversary_lvl = 1) noexcept { Step(d.seconds, adversary_lvl); }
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
- **Since:** —

## `dota::SimWorld::Step`

```cpp
void Step(float duration, uint8_t adversary_lvl = 1) noexcept {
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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::Render::Text`

```cpp
inline void Text(FontHandle font, float size, std::string_view text, Vec2 pos, Color col) noexcept {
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
- **Since:** —

## `dota::Render::FilledRect`

```cpp
inline void FilledRect(Vec2 start, Vec2 end, Color col, float rounding = 0.0f) noexcept {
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
- **Since:** —

## `dota::Render::Circle`

```cpp
inline void Circle(Vec2 center, float radius, Color col, float thickness = 1.0f) noexcept {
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
- **Since:** —

## `dota::Render::Circle3D`

```cpp
inline void Circle3D(Vec3 center, float radius, Color col, float thickness = 1.5f) noexcept {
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
- **Since:** —

## `dota::Render::Circle3D`

```cpp
inline void Circle3D(Vec3 center, Distance radius, Color col, float thickness = 1.5f) noexcept {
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
- **Since:** —

## `dota::Render::Line3D`

```cpp
inline void Line3D(Vec3 p1, Vec3 p2, Color col, float thickness = 1.5f) noexcept {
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
- **Since:** —

## `dota::Render::Line2D`

```cpp
inline void Line2D(Vec2 a, Vec2 b, Color col, float thickness = 1.5f) noexcept {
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
- **Since:** —

## `dota::Render::RectOutline`

```cpp
inline void RectOutline(Vec2 min_pt, Vec2 max_pt, Color col, float thickness = 1.0f, float rounding = 0.0f) noexcept {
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
- **Since:** —

## `dota::Render::GradientRect`

```cpp
inline void GradientRect(Vec2 min_pt, Vec2 max_pt, Color c_tl, Color c_tr, Color c_br, Color c_bl) noexcept {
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
- **Since:** —

## `dota::Render::Arc2D`

```cpp
inline void Arc2D( Vec2 center, float radius, float start_deg, float sweep_deg, Color col, float thickness = 2.0f) noexcept {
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
- **Since:** —

## `dota::Render::Arc2D`

```cpp
inline void Arc2D( Vec2 center, float radius, AngleDeg start_deg, AngleDeg sweep_deg, Color col, float thickness = 2.0f) noexcept {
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
- **Since:** —

## `dota::Render::ProgressRing`

```cpp
inline void ProgressRing( Vec2 center, float radius, float fraction_0_to_1, Color fg, Color bg = Color(0, 0, 0, 140), float thickness = 3.0f) noexcept {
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
- **Since:** —

## `dota::Render::Polyline2D`

```cpp
inline void Polyline2D( std::span<const Vec2> pts, Color col, float thickness = 1.5f, bool closed = false) noexcept {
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
- **Since:** —

## `dota::Render::Polyline3D`

```cpp
inline void Polyline3D( std::span<const WorldPos> pts, Color col, float thickness = 1.5f, bool closed = false) noexcept {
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
- **Since:** —

## `dota::Render::HeroIcon`

```cpp
inline void HeroIcon(HeroId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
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
- **Since:** —

## `dota::Render::AbilityIcon`

```cpp
inline void AbilityIcon(AbilityId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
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
- **Since:** —

## `dota::Render::Image`

```cpp
inline void Image(Enum::IconKind kind, Hash32 id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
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
- **Since:** —

## `dota::Render::Dim`

```cpp
inline void Dim(Vec2 min_pt, Vec2 max_pt, Color col) noexcept {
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
- **Since:** —

## `dota::Render::Triangle`

```cpp
inline void Triangle(Vec2 a, Vec2 b, Vec2 c, Color col, float thickness = 1.5f) noexcept {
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
- **Since:** —

## `dota::Render::ItemIcon`

```cpp
inline void ItemIcon(ItemId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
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
- **Since:** —

## `dota::Draw::Circle3D`

```cpp
inline void Circle3D(Vec3 center, float radius, Color col, float thickness = 1.5f) noexcept {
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
- **Since:** —

## `dota::Draw::Circle3D`

```cpp
inline void Circle3D(Vec3 center, Distance radius, Color col, float thickness = 1.5f) noexcept {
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
- **Since:** —

## `dota::Draw::Line3D`

```cpp
inline void Line3D(Vec3 p1, Vec3 p2, Color col, float thickness = 1.5f) noexcept {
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
- **Since:** —

## `dota::Draw::WorldToScreen`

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
- **Since:** —

## `dota::Draw::Text`

```cpp
inline void Text(Vec2 pos, std::string_view text, Color col, float size = 14.0f) noexcept {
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
- **Since:** —

## `dota::CParticle::SetControlPoint`

```cpp
void SetControlPoint(int32_t cp, Vector val) noexcept {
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
- **Since:** —

## `dota::CParticle::SetShouldDraw`

```cpp
void SetShouldDraw(bool should_draw) noexcept {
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
- **Since:** —

## `dota::CParticle::Index`

```cpp
constexpr int32_t Index() const noexcept { return index_; }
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
- **Since:** —

## `dota::CParticle::Destroy`

```cpp
void Destroy() noexcept {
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
- **Since:** —

## `dota::fx::RangeRingParticle::Create`

```cpp
public: void Create(CEntity owner, Distance radius, Color col) noexcept {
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
- **Since:** —

## `dota::fx::RangeRingParticle::SetRadius`

```cpp
void SetRadius(Distance radius) noexcept {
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
- **Since:** —

## `dota::fx::RangeRingParticle::SetColor`

```cpp
void SetColor(Color col) noexcept {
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
- **Since:** —

## `dota::fx::RangeRingParticle::Destroy`

```cpp
void Destroy() noexcept { raw_.Destroy(); }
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
- **Since:** —

## `dota::SDK::Expose`

```cpp
template <typename T> inline bool Expose(const T* impl) noexcept {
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
- **Since:** —

## `dota::SDK::Use`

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
- **Since:** —

## `dota::svc::Handle::Open`

```cpp
public: static Handle Open() noexcept { return Handle{}; }
```

- **What:** What: взять захват сервиса (пустой, пока Get не вернул Ok).
- **Low-level:** Low-level: только zero-init, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::Handle::Get`

```cpp
fn::Result<const T*, SvcFault> Get() const noexcept {
```

- **What:** What: переопросить ядро и вернуть живой интерфейс или причину отказа.
- **Low-level:** Low-level: один верб Service_QueryVersioned через общий detail-хелпер.
- **Cost:** поиск в таблице сервисов под мьютексом, без аллокаций.
- **Thread:** уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — поиск в таблице сервисов под мьютексом, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Handle::Has`

```cpp
bool Has() const noexcept { return Get().IsOk(); }
```

- **What:** What: проверить наличие живого провайдера без открытия.
- **Low-level:** Low-level: сводится к Get().IsOk(), один верб Service_QueryVersioned.
- **Cost:** как один QueryVersioned; без аллокаций.
- **Thread:** уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — как один QueryVersioned; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Need::Get`

```cpp
static const T* Get() noexcept {
```

- **What:** What: открыть обязательный сервис; null — провайдера нет или версия старее.
- **Low-level:** Low-level: один верб Service_QueryVersioned, без копирования.
- **Cost:** поиск в таблице сервисов под мьютексом, без аллокаций.
- **Thread:** уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — поиск в таблице сервисов под мьютексом, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Need::Open`

```cpp
static Handle<T> Open() noexcept { return Handle<T>::Open(); }
```

- **What:** What: взять самопустеющий захват обязательного сервиса.
- **Low-level:** Low-level: только zero-init, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::Want::Get`

```cpp
static const T* Get() noexcept {
```

- **What:** What: открывает необязательный сервис; null — норма (провайдера нет).
- **Low-level:** Low-level: делегирует Need<T>::Get, один верб Service_QueryVersioned.
- **Cost:** поиск в таблице сервисов под мьютексом, без аллокаций.
- **Thread:** любой уровень, где доступна API-таблица.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — поиск в таблице сервисов под мьютексом, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Want::Open`

```cpp
static Handle<T> Open() noexcept { return Handle<T>::Open(); }
```

- **What:** What: взять самопустеющий захват необязательного сервиса.
- **Low-level:** Low-level: только zero-init, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::Want::Has`

```cpp
static bool Has() noexcept { return Open().Has(); }
```

- **What:** What: проверяет наличие провайдера сервиса без открытия.
- **Low-level:** Low-level: сводится к Open().Has(), один верб Service_QueryVersioned.
- **Cost:** как один QueryVersioned; без аллокаций.
- **Thread:** любой уровень, где доступна API-таблица.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — как один QueryVersioned; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Mailbox::TryPush`

```cpp
public: bool TryPush(const T& msg) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: положить сообщение; false — очередь полна (сообщение отброшено).
- **Low-level:** Low-level: копия в слот под счётчиком, без вербов хоста.
- **Cost:** O(1), одна копия T, без аллокаций.
- **Thread:** см. класс: порядок — ответственностью поставщика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), одна копия T, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Mailbox::TryPop`

```cpp
bool TryPop(T& out) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: забрать старейшее сообщение; false — очередь пуста.
- **Low-level:** Low-level: копия из слота под счётчиком, без вербов хоста.
- **Cost:** O(1), одна копия T, без аллокаций.
- **Thread:** см. класс: порядок — ответственностью поставщика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), одна копия T, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Mailbox::Size`

```cpp
size_t Size() const noexcept { return count_; }
```

- **What:** What: число непрочитанных сообщений.
- **Low-level:** Low-level: чтение счётчика, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** см. класс: порядок — ответственностью поставщика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::Mailbox::Clear`

```cpp
void Clear() noexcept { head_ = 0; count_ = 0; }
```

- **What:** What: сбросить очередь без чтения.
- **Low-level:** Low-level: только счётчики, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** см. класс: порядок — ответственностью поставщика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::Mailbox::Receive`

```cpp
MailboxReceive<T, N> Receive(uint32_t timeout_ticks = 150) noexcept;
```

- **What:** What: ожидание сообщения (`co_await mailbox.Receive()` из dota::Task:
- **Low-level:** Low-level: объявление; тело строит сендер, без вербов.
- **Cost:** ноль до постановки; диспетч на тик пока пусто.
- **Thread:** owning thread ящика; постановка — игровой тик внутри Task.
- **Unit:** —
- **Thread level:** Game
- **Phase:** owning thread ящика; постановка — игровой тик внутри Task.
- **Price:** Cheap — ноль до постановки; диспетч на тик пока пусто.
- **Source:** —
- **Since:** —

## `dota::svc::Shared::Publish`

```cpp
public: void Publish(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: опубликовать новую версию снимка.
- **Low-level:** Low-level: копия в ячейку + инкремент поколения под спинлоком.
- **Cost:** одна копия T, без аллокаций.
- **Thread:** единственный писатель (игровой поток).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — одна копия T, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Shared::Snapshot`

```cpp
bool Snapshot(T& out, uint64_t& seen) const noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: забрать снимок, если поколение новее seen; seen обновляется.
- **Low-level:** Low-level: сравнение поколений + копия под спинлоком.
- **Cost:** ноль копий без изменений, одна копия T на новую версию.
- **Thread:** любой поток; конкурентный Publish даёт целое (старое или новое) поколение, но никогда рваную середину записи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль копий без изменений, одна копия T на новую версию.
- **Source:** —
- **Since:** —

## `dota::svc::Shared::Generation`

```cpp
uint64_t Generation() const noexcept {
```

- **What:** What: текущее поколение (для диагностики журнала).
- **Low-level:** Low-level: чтение счётчика под спинлоком, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::Extension::Add`

```cpp
public: bool Add(Hash64 id, Fn* fn) noexcept {
```

- **What:** What: добавить реализацию под id; false — нет места или fn null.
- **Low-level:** Low-level: запись в первый свободный слот, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** уровень Init (регистрация до первого чтения).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Extension::Find`

```cpp
Fn* Find(Hash64 id) const noexcept {
```

- **What:** What: найти реализацию под id; null — не зарегистрирована.
- **Low-level:** Low-level: линейный поиск, без вербов хоста.
- **Cost:** O(N), без аллокаций.
- **Thread:** любой уровень после Init.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(N), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Extension::Size`

```cpp
size_t Size() const noexcept { return count_; }
```

- **What:** What: число зарегистрированных реализаций.
- **Low-level:** Low-level: чтение счётчика, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой уровень после Init.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::Contract::Open`

```cpp
static const Shared<T>* Open() noexcept {
```

- **What:** What: открыть ячейку контракта (null — нет провайдера или версия старше).
- **Low-level:** Low-level: один верб Service_QueryVersioned, без копирования.
- **Cost:** поиск в таблице сервисов под мьютексом, без аллокаций.
- **Thread:** Init (OnLoad), Game и Worker (верб под мьютексом хоста; указатель валиден, пока провайдер загружен — выгрузка только на Game).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — поиск в таблице сервисов под мьютексом, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Contract::Expose`

```cpp
static bool Expose(Shared<T>* cell, SemVer version) noexcept {
```

- **What:** What: опубликовать ячейку контракта под версией (вызывает писатель в OnLoad).
- **Low-level:** Low-level: один верб Service_RegisterVersioned, без копирования значения.
- **Cost:** как регистрация сервиса, без аллокаций значения.
- **Thread:** уровень Init (OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — как регистрация сервиса, без аллокаций значения.
- **Source:** —
- **Since:** —

## `dota::svc::Publish::Write`

```cpp
void Write(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: опубликовать новую версию значения (инкремент поколения).
- **Low-level:** Low-level: копия в ячейку, без вербов хоста.
- **Cost:** одна копия T, без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — одна копия T, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::svc::Publish::Generation`

```cpp
uint64_t Generation() const noexcept { return cell.Generation(); }
```

- **What:** What: текущее поколение (для диагностики журнала).
- **Low-level:** Low-level: чтение счётчика, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** см. Contract.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::Subscribe::Read`

```cpp
bool Read(T& out) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: забрать снимок, если поколение новее seen (seen обновляется).
- **Low-level:** Low-level: Contract<T>::Open + Shared::Snapshot, одна копия новой версии.
- **Cost:** ноль копий без изменений, одна копия T на новую версию.
- **Thread:** любой поток (конкурентный Publish безопасен, см. Shared).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль копий без изменений, одна копия T на новую версию.
- **Source:** —
- **Since:** —

## `dota::svc::Subscribe::Seen`

```cpp
uint64_t Seen() const noexcept { return seen_; }
```

- **What:** What: последнее виденное поколение (для диагностики журнала).
- **Low-level:** Low-level: чтение счётчика, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** см. Read.
- **Unit:** —
- **Thread level:** Any
- **Phase:** см. Read.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::svc::CircuitBreaker::ReportOk`

```cpp
void ReportOk() noexcept {
```

- **What:** What: зафиксировать успех (закрытие; сброс счётчика подряд идущих сбоев).
- **Low-level:** Low-level: обнуление счётчика и флагов, без вербов хоста.
- **Cost:** ноль.
- **Thread:** см. класс.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::svc::CircuitBreaker::ReportFail`

```cpp
void ReportFail(float now_game_time) noexcept {
```

- **What:** What: зафиксировать сбой (размыкание по достижении порога; упавшая
- **Low-level:** Low-level: инкремент счётчика, без вербов хоста.
- **Cost:** ноль.
- **Thread:** см. класс.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::svc::CircuitBreaker::IsOpen`

```cpp
bool IsOpen() const noexcept { return open_; }
```

- **What:** What: разомкнут ли сейчас (для инспектора и метрик).
- **Low-level:** Low-level: чтение флага, без вербов хоста.
- **Cost:** ноль.
- **Thread:** см. класс.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::svc::CircuitBreaker::IsProbing`

```cpp
bool IsProbing() const noexcept { return probing_; }
```

- **What:** What: летит ли единственная полуоткрытая проба (для инспектора).
- **Low-level:** Low-level: чтение флага, без вербов хоста.
- **Cost:** ноль.
- **Thread:** см. класс.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::svc::CircuitBreaker::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: сбросить в закрытое (звать при старте матча / выгрузке).
- **Low-level:** Low-level: обнуление полей, без вербов хоста.
- **Cost:** ноль.
- **Thread:** см. класс.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::svc::CircuitBreaker::BeginMatch`

```cpp
void BeginMatch() noexcept { Reset(); }
```

- **What:** What: начало матча — то же, что Reset (игровое время сброшено в 0).
- **Low-level:** Low-level: см. Reset.
- **Cost:** ноль.
- **Thread:** игровой поток (старт матча).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::svc::GuardedCall`

```cpp
template <typename AttemptFn, typename SleepFn> bool GuardedCall(SvcMetrics& m, CircuitBreaker& br, float now_game_time, AttemptFn&& attempt, const RetryBackoff& cfg, SleepFn&& sleep) noexcept(noexcept(static_cast<bool>(attempt())) && noexc
```

- **What:** What: выполнить синхронный вызов сервиса (attempt возвращает bool):
- **Low-level:** Low-level: Allow/Report* breaker, счётчики, вызовы attempt/sleep; вербы —
- **Cost:** ноль попыток при разомкнутом breaker; иначе <= max_attempts попыток и <= max_attempts - 1 задержек, без аллокаций.
- **Thread:** вызывающий поток (попытки синхронны; на игровом потоке sleep обязан быть неблокирующим — отложка, иначе срыв бюджета кадра).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль попыток при разомкнутом breaker; иначе <= max_attempts попыток и <= max_attempts - 1 задержек, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::Runtime::SetHumanizerMode`

```cpp
inline void SetHumanizerMode(HumanizerMode mode) noexcept {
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
- **Since:** —

## `dota::Runtime::Subscribe`

```cpp
inline uint64_t Subscribe(TopicId topic, EventCallback cb, void* ctx, int32_t priority = 500) noexcept {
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
- **Since:** —

## `dota::IOrderService::Hash64Str`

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
- **Since:** —

## `dota::IOrderService::SubmitNoTarget`

```cpp
void SubmitNoTarget(CEntity issuer, Handle action, Enum::OrderPriority priority) const noexcept {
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
- **Since:** —

## `dota::IOrderService::SubmitTarget`

```cpp
void SubmitTarget(CEntity issuer, Handle action, Handle target, Enum::OrderPriority priority) const noexcept {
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
- **Since:** —

## `dota::IOrderService::SubmitPosition`

```cpp
void SubmitPosition(CEntity issuer, Handle action, Vec3 pos, Enum::OrderPriority priority) const noexcept {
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
- **Since:** —

## `dota::IOrderService::SubmitAttack`

```cpp
void SubmitAttack(CEntity issuer, Handle target, Enum::OrderPriority priority) const noexcept {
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
- **Since:** —

## `dota::IOrderService::SubmitMoveTo`

```cpp
void SubmitMoveTo(CEntity issuer, Vec3 pos, Enum::OrderPriority priority) const noexcept {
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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::FarmSpot::HasAncient`

```cpp
constexpr bool HasAncient() const noexcept {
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
- **Since:** —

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
- **Since:** —

## `dota::Render::RoundedProgressRect`

```cpp
inline void RoundedProgressRect(Vec2 start, Vec2 end, Color col, float pct, float rounding = 4.0f, float thickness = 2.0f) noexcept {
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
- **Since:** —

## `dota::Render::ShadowRect`

```cpp
inline void ShadowRect(Vec2 start, Vec2 end, Color col, float thickness = 8.0f, float rounding = 4.0f) noexcept {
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
- **Since:** —

## `dota::Render::ShadowCircle`

```cpp
inline void ShadowCircle(Vec2 center, float radius, Color col, float thickness = 8.0f) noexcept {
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
- **Since:** —

## `dota::Render::PushClip`

```cpp
inline void PushClip(Vec2 start, Vec2 end, bool intersect = true) noexcept {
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
- **Since:** —

## `dota::Render::PopClip`

```cpp
inline void PopClip() noexcept {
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
- **Since:** —

## `dota::Render::SetGlobalAlpha`

```cpp
inline void SetGlobalAlpha(float alpha) noexcept {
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
- **Since:** —

## `dota::Render::ResetGlobalAlpha`

```cpp
inline void ResetGlobalAlpha() noexcept {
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
- **Since:** —

## `dota::Render::CenteredNotification`

```cpp
inline void CenteredNotification(std::string_view text, float duration_sec = 2.5f) noexcept {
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
- **Since:** —

## `dota::Render::CenteredNotification`

```cpp
inline void CenteredNotification(std::string_view text, Duration dur) noexcept {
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
- **Since:** —

## `dota::Particle::SetControlPoint`

```cpp
inline void SetControlPoint(int32_t index, int32_t cp, Vector val) noexcept {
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
- **Since:** —

## `dota::Particle::SetShouldDraw`

```cpp
inline void SetShouldDraw(int32_t index, bool should_draw) noexcept {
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
- **Since:** —

## `dota::Particle::Destroy`

```cpp
inline void Destroy(int32_t index) noexcept {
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
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).