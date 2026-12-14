# API: `sdk/include/dota/inspector_plugin.hpp`

## `dota::inspect_detail::FieldKindOf`

```cpp
template <class F> constexpr InspectorFieldKind FieldKindOf() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::inspect_detail::CopyName`

```cpp
inline void CopyName(char *dst, size_t cap, std::string_view src) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::inspect_detail::RegisterInspectorPlugin`

```cpp
} template <class T> bool RegisterInspectorPlugin(const detail::CoreApiTable *api, const char *plugin_name, const T *instance) noexcept { static_assert(fn::Reflectable<T>, );
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::inspect_detail::Inspector_RegisterPlugin`

```cpp
api->Inspector_RegisterPlugin(plugin_name, instance);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::inspect_detail::Hash`

```cpp
const Hash32 plugin_hash = Hash(std::string_view(plugin_name));
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::inspect_detail::ForEachField`

```cpp
fn::reflect::ForEachField(*instance, [&](auto fname, const auto &field) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
