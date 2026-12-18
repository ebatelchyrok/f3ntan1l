# API: `sdk/include/fn/clock.hpp`

## `fn::GameTime::FromSeconds`

```cpp
static constexpr GameTime FromSeconds(float seconds) noexcept {
```

- **What:** What: точка из секунд матча (чтение GameRules_GetGameTime на стороне хоста).
- **Low-level:** Low-level: тонкая обёртка, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated.

## `fn::GameTime::ToTick`

```cpp
constexpr Tick ToTick() const noexcept {
```

- **What:** What: точка в номер тика через частоту тика хоста (округление RoundToTicks).
- **Low-level:** Low-level: чистое constexpr-умножение, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated.

## `fn::GameTime::FromTick`

```cpp
static constexpr GameTime FromTick(Tick t) noexcept {
```

- **What:** What: номер тика в точку матча (тик k = k/30 с).
- **Low-level:** Low-level: чистое constexpr-деление, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated.

## `fn::EngineTime::FromSeconds`

```cpp
static constexpr EngineTime FromSeconds(float seconds) noexcept {
```

- **What:** What: точка из секунд движка (чтение Clock_GetEngineTime на стороне хоста).
- **Low-level:** Low-level: тонкая обёртка, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated.

## `fn::WallTime::FromSeconds`

```cpp
static constexpr WallTime FromSeconds(double seconds) noexcept {
```

- **What:** What: точка из секунд монотонных часов ОС (чтение NanoTime на стороне хоста).
- **Low-level:** Low-level: тонкая обёртка, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any (обычно поток профайлера/логов); constant-evaluated.
