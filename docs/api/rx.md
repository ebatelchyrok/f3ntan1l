# API: `sdk/include/dota/rx.hpp`

## `dota::rx::Computed::Invalidate`

```cpp
void Invalidate() noexcept { evaluated_ = false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::rx::BakedCanvas::Invalidate`

```cpp
void Invalidate() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::rx::BakedCanvas::Render`

```cpp
template <typename BakeFn> void Render(ScreenPos pos, BakeFn&& bake_commands, float opacity = 1.0f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::rx::BakedCanvas::ApplyGaussianBlur`

```cpp
void ApplyGaussianBlur(float radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::rx::ChangedSender::Op::Start`

```cpp
void Start() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::rx::ChangedSender::Op::Dispatch`

```cpp
static void Dispatch(void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::rx::ChangedSender::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::rx::ChangedSender::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::rx::WhenChanged`

```cpp
template <typename T> inline ChangedSender<T> WhenChanged(const Signal<T>& sig) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
