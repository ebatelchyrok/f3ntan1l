#pragma once

// SAM-127: plugin side of the inspector bridge — descriptor generator over
// fn::reflect (SAM-113). The plugin builds its field descriptors once at load
// (zero cost while the inspector window is closed) and hands them to the host
// through Inspector_RegisterPlugin / Inspector_RegisterPluginField.
//
// Hygiene: POD/constexpr only — no throw, no RTTI, no CRT STL containers,
// no stringly domain calls, no macros. Offsets come from live pointer
// subtraction, never from hardcoded constants.

#include "dota/inspector_abi.hpp"
#include "dota/types.hpp"
#include "fn/reflect.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace dota {

namespace inspect_detail {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class F> constexpr InspectorFieldKind FieldKindOf() noexcept {
  using Raw = std::remove_cvref_t<F>;
  if constexpr (std::is_same_v<Raw, bool>) {
    return InspectorFieldKind::Bool;
  } else if constexpr (std::is_floating_point_v<Raw>) {
    return InspectorFieldKind::Float;
  } else if constexpr (std::is_integral_v<Raw>) {
    if constexpr (std::is_signed_v<Raw>) {
      return InspectorFieldKind::Int;
    } else {
      return InspectorFieldKind::UInt;
    }
  } else {
    return InspectorFieldKind::Opaque;
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CopyName(char *dst, size_t cap, std::string_view src) noexcept {
  if (cap == 0)
    return;
  size_t n = src.size() < cap - 1 ? src.size() : cap - 1;
  for (size_t i = 0; i < n; ++i)
    dst[i] = src[i];
  dst[n] = '\0';
}

} // namespace inspect_detail

// Register `instance` under `plugin_name` and describe every reflectable
// field of T via fn::reflect. Returns false when the table is unavailable
// (safe no-op: the plugin keeps running without inspector support).
// T must be an fn::Reflectable aggregate of small POD fields; fields larger
// than 255 bytes are skipped (InspectorFieldDesc::size is one byte).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <class T>
bool RegisterInspectorPlugin(const detail::CoreApiTable *api,
                             const char *plugin_name,
                             const T *instance) noexcept {
  static_assert(fn::Reflectable<T>, "RegisterInspectorPlugin: T must be an "
                                    "fn::Reflectable aggregate (SAM-113)");
  if (!api || !api->Inspector_RegisterPlugin ||
      !api->Inspector_RegisterPluginField || !plugin_name ||
      plugin_name[0] == '\0' || !instance)
    return false;
  api->Inspector_RegisterPlugin(plugin_name, instance);
  const Hash32 plugin_hash = Hash(std::string_view(plugin_name));
  const uintptr_t base = reinterpret_cast<uintptr_t>(instance);
  bool ok = true;
  fn::reflect::ForEachField(*instance, [&](auto fname, const auto &field) {
    using F = std::remove_cvref_t<decltype(field)>;
    if (sizeof(F) == 0 || sizeof(F) > 255)
      return;
    InspectorFieldDesc desc{};
    inspect_detail::CopyName(desc.name, sizeof(desc.name), fname);
    desc.kind = inspect_detail::FieldKindOf<F>();
    desc.size = static_cast<uint8_t>(sizeof(F));
    const uintptr_t faddr = reinterpret_cast<uintptr_t>(&field);
    desc.offset =
        static_cast<uint32_t>(faddr >= base ? faddr - base : 0u);
    api->Inspector_RegisterPluginField(plugin_hash, &desc);
  });
  return ok;
}

} // namespace dota
