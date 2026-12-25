# API: `sdk/include/dota/plugin.hpp`

## `dota::WorldView::LocalHero`

```cpp
CHero LocalHero() const noexcept { return ::dota::Heroes::GetLocal(); }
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

## `dota::WorldView::Heroes`

```cpp
auto Heroes() const noexcept { return ::dota::Entities::Heroes(); }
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

## `dota::WorldView::Creeps`

```cpp
auto Creeps() const noexcept { return ::dota::Entities::Creeps(); }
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

## `dota::WorldView::Time`

```cpp
float Time() const noexcept { return GameRules::GetDOTATime(false, true); }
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

## `dota::Tick::OrderEmitter::Submit`

```cpp
bool Submit(const OrderEvent &ev, int32_t priority = 0, uint32_t ttl_ms = 500) const noexcept {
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

## `dota::Tick::Orders`

```cpp
OrderEmitter Orders() const noexcept requires(P == TickPhase::Orders) {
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

## `dota::Tick::Spawn`

```cpp
template <typename Fn> void Spawn(Fn &&fn) const noexcept requires(P != TickPhase::Draw && !detail_plugin::IsTask<std::decay_t<Fn>>::value) {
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

## `dota::Tick::Spawn`

```cpp
void Spawn(Task<void> &&task) const noexcept requires(P != TickPhase::Draw) {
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

## `dota::Plugin::Register`

```cpp
bool Register(const detail::CoreApiTable *api, PluginCallbacks *out_cb) const noexcept {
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

## `dota::RegisterPlugin`

```cpp
template <typename T> bool RegisterPlugin(const detail::CoreApiTable *api, PluginCallbacks *out_cb, const Plugin<T> &desc) noexcept {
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

## `dota::PluginEntry`

```cpp
template <typename T> bool PluginEntry(const detail::CoreApiTable *api, PluginCallbacks *out_cb, const Plugin<T> &desc) noexcept {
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