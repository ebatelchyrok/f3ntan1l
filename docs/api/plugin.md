# API: `sdk/include/dota/plugin.hpp`

## `dota::WorldView::LocalHero`

```cpp
CHero LocalHero() const noexcept { return ::dota::Heroes::GetLocal(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WorldView::Heroes`

```cpp
auto Heroes() const noexcept { return ::dota::Entities::Heroes(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WorldView::Creeps`

```cpp
auto Creeps() const noexcept { return ::dota::Entities::Creeps(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WorldView::Time`

```cpp
float Time() const noexcept { return GameRules::GetDOTATime(false, true); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::RegisterPlugin`

```cpp
template <typename T> bool RegisterPlugin(const detail::CoreApiTable *api, PluginCallbacks *out_cb, const Plugin<T> &desc) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::PluginEntry`

```cpp
template <typename T> bool PluginEntry(const detail::CoreApiTable *api, PluginCallbacks *out_cb, const Plugin<T> &desc) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
