#pragma once

// SAM-127: Inspector ABI — entity schema fields + plugin Config/state fields.
//
// Pure POD, no includes beyond <cstdint>: safe for Direct DLL, CRT-free COFF
// .obj plugins and the host. Names are copied by the host at registration, so
// plugin-side pointers only need to stay valid for the duration of the call.

#include <cstdint>

namespace dota {

// Value kind of one inspectable field. Only Bool/Int/UInt/Float/Unit are
// editable from the plugin inspector; everything else is display-only.
enum class InspectorFieldKind : uint8_t {
  Opaque = 0,
  Bool = 1,
  Int = 2,   // signed integer, size bytes (1/2/4/8)
  UInt = 3,  // unsigned integer, size bytes (1/2/4/8)
  Float = 4, // float (4) or double (8); Unit reads as float
  Unit = 5,  // dota unit type (Distance/Duration/...): float payload + unit tag
  String = 6,
  Handle = 7,
};

// One schema field of a live entity (out-param of Inspector_GetEntityFieldAt).
struct InspectorFieldInfo {
  char name[64] = {};
  char type[64] = {};
  uint32_t name_hash = 0;
  int32_t offset = -1; // schema offset; -1 in MockWorld (no SchemaSystem)
  uint32_t size = 0;
  InspectorFieldKind kind = InspectorFieldKind::Opaque;
  uint8_t reserved[3] = {};
};

// Class + hierarchy of a live entity (out-param of Inspector_GetEntityClass).
struct InspectorClassInfo {
  char class_name[64] = {};
  char bases[8][64] = {};
  uint8_t base_count = 0;
  uint8_t reserved[3] = {};
  uint32_t field_count = 0;
};

// One field of a plugin Config/state tree (in-param of
// Inspector_RegisterPluginField). `name` is the dotted path, e.g.
// "cfg.aggression"; `offset` is bytes from the registered instance pointer.
struct InspectorFieldDesc {
  char name[96] = {};
  InspectorFieldKind kind = InspectorFieldKind::Opaque;
  uint8_t size = 0;
  uint8_t reserved[2] = {};
  uint32_t offset = 0;
};

} // namespace dota
