# API: `sdk/include/dota/engine_io.hpp`

## `dota::Input::CursorScreenPos`

```cpp
inline Vec2 CursorScreenPos() noexcept {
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

## `dota::Input::CursorWorldPos`

```cpp
inline WorldPos CursorWorldPos() noexcept {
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

## `dota::Input::EntityUnderCursor`

```cpp
inline CEntity EntityUnderCursor() noexcept {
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

## `dota::Input::IsKeyDown`

```cpp
inline bool IsKeyDown(Enum::KeyCode key) noexcept {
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

## `dota::Input::WasKeyPressed`

```cpp
inline bool WasKeyPressed(Enum::KeyCode key) noexcept {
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

## `dota::Input::IsKeyDownOnce`

```cpp
inline bool IsKeyDownOnce(Enum::KeyCode key) noexcept {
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

## `dota::Input::IsCursorInRect`

```cpp
inline bool IsCursorInRect(Rect rect) noexcept {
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

## `dota::Input::IsCaptured`

```cpp
inline bool IsCaptured() noexcept {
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

## `dota::Input::IsMouseDown`

```cpp
inline bool IsMouseDown(Enum::MouseButton button) noexcept {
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

## `dota::Camera::State`

```cpp
inline CameraStateAbi State() noexcept {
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

## `dota::Camera::Position`

```cpp
inline Vec3 Position() noexcept { return State().pos; }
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

## `dota::Camera::Angles`

```cpp
inline QAngle Angles() noexcept { return State().angles; }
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

## `dota::Camera::Distance`

```cpp
inline float Distance() noexcept { return State().distance; }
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

## `dota::Camera::Fov`

```cpp
inline float Fov() noexcept { return State().fov; }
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

## `dota::Camera::SetDistance`

```cpp
inline void SetDistance(float dist) noexcept {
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

## `dota::Camera::SetDistance`

```cpp
inline void SetDistance(::dota::Distance dist) noexcept {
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

## `dota::ConVar::GetFloat`

```cpp
inline float GetFloat(Hash32 cvar_hash, float fallback = 0.0f) noexcept {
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

## `dota::ConVar::GetInt`

```cpp
inline int32_t GetInt(Hash32 cvar_hash, int32_t fallback = 0) noexcept {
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

## `dota::ConVar::GetBool`

```cpp
inline bool GetBool(Hash32 cvar_hash, bool fallback = false) noexcept {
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

## `dota::ConVar::GetString`

```cpp
inline std::string_view GetString(Hash32 cvar_hash) noexcept {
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

## `dota::ConVar::GetFloat`

```cpp
[[deprecated()]] inline float GetFloat(std::string_view name, float fallback = 0.0f) noexcept {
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

## `dota::ConVar::GetInt`

```cpp
[[deprecated()]] inline int32_t GetInt(std::string_view name, int32_t fallback = 0) noexcept {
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

## `dota::ConVar::GetBool`

```cpp
[[deprecated()]] inline bool GetBool(std::string_view name, bool fallback = false) noexcept {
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

## `dota::ConVar::GetString`

```cpp
[[deprecated()]] inline std::string_view GetString(std::string_view name) noexcept {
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

## `dota::ConVar::Exists`

```cpp
inline bool Exists(Hash32 cvar_hash) noexcept {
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

## `dota::ConVar::SetFloat`

```cpp
inline bool SetFloat(Hash32 cvar_hash, float value) noexcept {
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

## `dota::ConVar::SetInt`

```cpp
inline bool SetInt(Hash32 cvar_hash, int32_t value) noexcept {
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

## `dota::ConVar::SetBool`

```cpp
inline bool SetBool(Hash32 cvar_hash, bool value) noexcept {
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

## `dota::ConVar::SetString`

```cpp
inline bool SetString(Hash32 cvar_hash, std::string_view value) noexcept {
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

## `dota::ConVar::HasChildCommand`

```cpp
inline bool HasChildCommand(Hash32 parent_hash, Hash32 child_hash) noexcept {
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

## `dota::ConVar::Exists`

```cpp
inline bool Exists(Enum::ConVarId id) noexcept {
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

## `dota::ConVar::SetFloat`

```cpp
inline bool SetFloat(Enum::ConVarId id, float value) noexcept {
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

## `dota::ConVar::SetInt`

```cpp
inline bool SetInt(Enum::ConVarId id, int32_t value) noexcept {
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

## `dota::ConVar::SetBool`

```cpp
inline bool SetBool(Enum::ConVarId id, bool value) noexcept {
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

## `dota::ConVar::GetFloat`

```cpp
inline float GetFloat(Enum::ConVarId id, float fallback = 0.0f) noexcept {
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

## `dota::ConVar::GetInt`

```cpp
inline int32_t GetInt(Enum::ConVarId id, int32_t fallback = 0) noexcept {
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

## `dota::ConVar::GetBool`

```cpp
inline bool GetBool(Enum::ConVarId id, bool fallback = false) noexcept {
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

## `dota::ConVar::GetString`

```cpp
inline std::string_view GetString(Enum::ConVarId id) noexcept {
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

## `dota::ConVar::HasChildCommand`

```cpp
inline bool HasChildCommand(Enum::ConVarId parent, Enum::ConVarId child) noexcept {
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

## `dota::ConVar::Count`

```cpp
inline size_t Count() noexcept {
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

## `dota::ConVar::EnumerateInto`

```cpp
inline size_t EnumerateInto(std::span<ConVarInfoAbi> out) noexcept {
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

## `dota::Permission::GetTier`

```cpp
inline Enum::PermissionTier GetTier() noexcept {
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

## `dota::Permission::SetTier`

```cpp
inline bool SetTier(Enum::PermissionTier tier) noexcept {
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

## `dota::Permission::IsMaxed`

```cpp
inline bool IsMaxed() noexcept {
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

## `dota::Permission::IsSvCheatsEnabled`

```cpp
inline bool IsSvCheatsEnabled() noexcept {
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

## `dota::Permission::CanWriteConVars`

```cpp
inline bool CanWriteConVars() noexcept {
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

## `dota::Panorama::IsPanelVisible`

```cpp
inline bool IsPanelVisible(Hash32 panel_id_hash) noexcept {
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

## `dota::Panorama::GetPanelRect`

```cpp
inline Rect GetPanelRect(Hash32 panel_id_hash) noexcept {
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

## `dota::Panorama::IsShopOpen`

```cpp
inline bool IsShopOpen() noexcept {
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

## `dota::Panorama::IsScoreboardOpen`

```cpp
inline bool IsScoreboardOpen() noexcept {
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

## `dota::Panorama::IsChatOpen`

```cpp
inline bool IsChatOpen() noexcept {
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

## `dota::Panorama::HudPanelId`

```cpp
inline Hash32 HudPanelId(HudPanel panel) noexcept {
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

## `dota::Panorama::Visible`

```cpp
inline bool Visible(HudPanel panel) noexcept {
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

## `dota::Panorama::Bounds`

```cpp
inline Rect Bounds(HudPanel panel) noexcept {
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

## `dota::Panorama::Panel::Parent`

```cpp
Panel Parent() const noexcept {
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

## `dota::Panorama::Panel::Child`

```cpp
Panel Child(Hash32 name) const noexcept {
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

## `dota::Panorama::Panel::ChildCount`

```cpp
size_t ChildCount() const noexcept {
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

## `dota::Panorama::Panel::ChildAt`

```cpp
Panel ChildAt(size_t index) const noexcept {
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

## `dota::Panorama::Panel::Visible`

```cpp
bool Visible() const noexcept {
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

## `dota::Panorama::Panel::Bounds`

```cpp
Rect Bounds() const noexcept {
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

## `dota::Panorama::Panel::Text`

```cpp
fn::StrBuf<96> Text() const noexcept {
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

## `dota::Panorama::Panel::SetText`

```cpp
void SetText(std::string_view text) const noexcept {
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

## `dota::Panorama::Find`

```cpp
inline Panel Find(Hash32 id) noexcept {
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

## `dota::Panorama::Find`

```cpp
inline Panel Find(HudPanel panel) noexcept { return Find(HudPanelId(panel)); }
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

## `dota::feed::Chat`

```cpp
inline void Chat(Hash32 channel, Handle sender, std::string_view text) noexcept {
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

## `dota::feed::Overhead`

```cpp
inline void Overhead(Handle unit, Hash32 alert, int32_t value) noexcept {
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

## `dota::feed::Text`

```cpp
inline void Text(uint32_t codepoint, uint16_t vk = 0) noexcept {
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

## `dota::feed::Game`

```cpp
inline void Game(Hash32 name, Handle entity, int32_t n = 0, float f = 0.0f) noexcept {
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

## `dota::feed::Gesture`

```cpp
inline void Gesture(Handle unit, int32_t activity, float rate = 1.0f) noexcept {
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

## `dota::feed::RecentChat`

```cpp
inline size_t RecentChat(ChatLineEvent *out, size_t max_count) noexcept {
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

## `dota::feed::RecentOverhead`

```cpp
inline size_t RecentOverhead(OverheadEvent *out, size_t max_count) noexcept {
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

## `dota::feed::RecentText`

```cpp
inline size_t RecentText(TextInputEvent *out, size_t max_count) noexcept {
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

## `dota::feed::RecentGame`

```cpp
inline size_t RecentGame(GameEventAbi *out, size_t max_count) noexcept {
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

## `dota::feed::RecentGesture`

```cpp
inline size_t RecentGesture(GestureEvent *out, size_t max_count) noexcept {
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

## `dota::feed::RecentSpawned`

```cpp
inline size_t RecentSpawned(Handle *out, size_t max_count) noexcept {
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

## `dota::feed::RecentDying`

```cpp
inline size_t RecentDying(Handle *out, size_t max_count) noexcept {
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

## `dota::feed::Ping`

```cpp
inline void Ping(Handle source, Vec3 pos, Enum::PingType type = Enum::PingType::Normal, float game_time = 0.0f) noexcept {
```

- **What:** публикует пинг в кольцо RecentPings и топик OnPing (инъекция хоста/мока; живой перехват входящих пингов союзников не подтверждён).
- **Low-level:** Events_PostPing, один верб на вызов.
- **Cost:** один верб; мьютекс кольца и публикация в EventBus.
- **Thread:** игровой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, любая фаза тика.
- **Price:** один верб; мьютекс кольца и публикация в EventBus.
- **Source:** —
- **Since:** —

## `dota::feed::RecentPings`

```cpp
inline size_t RecentPings(PingEventAbi *out, size_t max_count) noexcept {
```

- **What:** последние пинги из кольца (старые первыми; локальные MiniMap_Ping и инъекции Events_PostPing).
- **Low-level:** Events_CopyPings, один верб на вызов.
- **Cost:** один верб; копия под мьютексом кольца.
- **Thread:** игровой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, любая фаза тика.
- **Price:** один верб; копия под мьютексом кольца.
- **Source:** —
- **Since:** —

## `dota::feed::RecentSounds`

```cpp
inline size_t RecentSounds(SoundEventAbi *out, size_t max_count) noexcept {
```

- **What:** последние звуки локального кольца (старые первыми; в mock — Sound_Play; живого наблюдаемого источника OnGameSound нет).
- **Low-level:** Events_CopySounds, один верб на вызов.
- **Cost:** один верб; копия под мьютексом кольца.
- **Thread:** игровой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, любая фаза тика.
- **Price:** один верб; копия под мьютексом кольца.
- **Source:** —
- **Since:** —

## `dota::Trace::GroundHeight`

```cpp
inline float GroundHeight(Vec2 xy) noexcept {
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

## `dota::Trace::SnapToGround`

```cpp
inline WorldPos SnapToGround(WorldPos pos) noexcept {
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

## `dota::Trace::HasLineOfSight`

```cpp
inline bool HasLineOfSight(WorldPos a, WorldPos b, bool ignore_trees = false) noexcept {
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

## `dota::Trace::IsHighGround`

```cpp
inline bool IsHighGround(WorldPos pos, float threshold_z = 256.0f) noexcept {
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

## `dota::Trace::HasHeightAdvantage`

```cpp
inline bool HasHeightAdvantage(WorldPos attacker_pos, WorldPos target_pos, float min_delta_z = 64.0f) noexcept {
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

## `dota::Trace::RayCastWorld`

```cpp
inline RayCastResultAbi RayCastWorld(WorldPos origin, Vec3 dir, Distance max_dist) noexcept {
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

## `dota::Engine::InterfaceStatus`

```cpp
inline uint32_t InterfaceStatus(Hash32 interface_hash) noexcept {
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

## `dota::Engine::AcquireInterface`

```cpp
inline void *AcquireInterface(Hash32 interface_hash) noexcept {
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

## `dota::Engine::CallByHash`

```cpp
inline bool CallByHash(Hash32 interface_hash, Hash32 method_hash, const void *args_blob, size_t args_size, void *out_ret, size_t ret_size) noexcept {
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

## `dota::Engine::Global`

```cpp
inline void *Global(Hash32 global_hash) noexcept {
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

## `dota::Engine::Resource`

```cpp
inline void *Resource(Hash32 resource_hash) noexcept {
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

## `dota::Schema::ResolveOffsetByHash`

```cpp
inline int32_t ResolveOffsetByHash(Hash32 mod_hash, Hash32 class_hash, Hash32 field_hash) noexcept {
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

## `dota::Schema::GetStatic`

```cpp
inline bool GetStatic(Hash32 mod_hash, Hash32 class_hash, Hash32 field_hash, void *out_bytes, size_t size) noexcept {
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

## `dota::CvarProbe::FindConVar`

```cpp
inline bool FindConVar(const char *name, bool allow_hidden, uint16_t &out_handle) noexcept {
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

## `dota::CvarProbe::FindCommand`

```cpp
inline bool FindCommand(const char *name, bool allow_hidden, uint32_t &out_handle) noexcept {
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

## `dota::CvarProbe::CommandBase`

```cpp
inline void *CommandBase(uint16_t handle) noexcept {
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

## `dota::Localize::Find`

```cpp
inline std::string_view Find(Hash32 token_hash, bool safe = true) noexcept {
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

## `dota::Localize::FindSafe`

```cpp
inline std::string_view FindSafe(const char *token) noexcept {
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

## `dota::Localize::FindToken`

```cpp
inline std::string_view FindToken(const char *token) noexcept {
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

## `dota::Localize::Language`

```cpp
inline std::string_view Language() noexcept {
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

## `dota::Input::RawButtonState`

```cpp
inline bool RawButtonState(int32_t set_index, int32_t button) noexcept {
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

## `dota::Input::CursorPosition`

```cpp
inline bool CursorPosition(float &out_x, float &out_y, void *hwnd = nullptr) noexcept {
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

## `dota::Input::CursorBias`

```cpp
inline bool CursorBias(void *&out_hwnd, int32_t &out_x, int32_t &out_y, int32_t &out_scale_x, int32_t &out_scale_y) noexcept {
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

## `dota::Input::SetCursorBias`

```cpp
inline bool SetCursorBias(void *hwnd, float x, float y, float scale_x, float scale_y) noexcept {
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

## `dota::ParticleFx::FindSystem`

```cpp
inline bool FindSystem(const char *name, bool allow_missing, void *&out_collection) noexcept {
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

## `dota::ParticleFx::CreateCollection`

```cpp
inline bool CreateCollection(const char *name, void *&out_effect) noexcept {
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

## `dota::Engine::SetQuickBuy`

```cpp
inline void SetQuickBuy(ItemId id, bool reset = true) noexcept {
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

## `dota::Panorama::IsPanelVisible`

```cpp
inline bool IsPanelVisible(Enum::PanelId id) noexcept {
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

## `dota::Panorama::GetPanelRect`

```cpp
inline Rect GetPanelRect(Enum::PanelId id) noexcept {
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

## `dota::Sound::Play`

```cpp
inline uint32_t Play(Hash32 sound_hash, Vector pos, float volume = 1.0f, CEntity source = CEntity()) noexcept {
```

- **What:** проиграть звук по кодоген-ID; в mock публикует событие в ленту/топик OnGameSound, вне mock живой вызов движка не подтверждён (NoteLiveDrop).
- **Low-level:** Sound_Play, один верб на вызов.
- **Cost:** один верб; мьютекс GUID, чтение game_time, публикация в mock.
- **Thread:** поток отрисовки, фаза отрисовки/действия пользователя.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** поток отрисовки, фаза отрисовки/действия пользователя.
- **Price:** один верб; мьютекс GUID, чтение game_time, публикация в mock.
- **Source:** —
- **Since:** —

## `dota::MiniMap::Ping`

```cpp
inline void Ping(Vector world_pos, Enum::PingType type = Enum::PingType::Normal) noexcept {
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

## `dota::MiniMap::DrawCircle`

```cpp
inline void DrawCircle(Vector world_pos, Color col, float size = 6.0f) noexcept {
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

## `dota::MiniMap::Line`

```cpp
inline void Line(Vector from, Vector to, Color col, float thickness = 2.0f) noexcept {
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

## `dota::MiniMap::DrawHeroIcon`

```cpp
inline void DrawHeroIcon(HeroId hero_id, Vector world_pos, Color col = Color::White(), float size = 24.0f) noexcept {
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

## `dota::MiniMap::IsCursorOnMinimap`

```cpp
inline bool IsCursorOnMinimap() noexcept {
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

## `dota::MiniMap::WorldToMinimap`

```cpp
inline Vec2 WorldToMinimap(Vector world_pos) noexcept {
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

## `dota::MiniMap::MinimapToWorld`

```cpp
inline Vector MinimapToWorld(Vec2 screen_pt) noexcept {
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

## `dota::GameLocalizer::FindToken`

```cpp
inline std::string_view FindToken(Hash32 token_hash) noexcept {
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

## `dota::GameLocalizer::FindAbilityName`

```cpp
inline std::string_view FindAbilityName(AbilityId id) noexcept {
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

## `dota::GameLocalizer::FindItemName`

```cpp
inline std::string_view FindItemName(ItemId id) noexcept {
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

## `dota::GameLocalizer::FindNpcName`

```cpp
inline std::string_view FindNpcName(HeroId id) noexcept {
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

## `dota::GameLocalizer::FindNpcName`

```cpp
inline std::string_view FindNpcName(UnitClassId id) noexcept {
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

## `dota::Chat::PrintClient`

```cpp
inline void PrintClient(std::string_view channel, std::string_view text) noexcept {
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

## `dota::Chat::Say`

```cpp
inline void Say(std::string_view channel, std::string_view text) noexcept {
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

## `dota::Chat::PrintClient`

```cpp
inline void PrintClient(Enum::ChatChannel channel, std::string_view text) noexcept {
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

## `dota::Chat::Say`

```cpp
inline void Say(Enum::ChatChannel channel, std::string_view text) noexcept {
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

## `dota::Chat::Roll`

```cpp
inline void Roll(int32_t min_val, int32_t max_val) noexcept {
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

## `dota::Chat::Flip`

```cpp
inline void Flip() noexcept {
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
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).