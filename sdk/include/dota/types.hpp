#pragma once

#include "dota/detail/spaces_types.hpp"
#include "dota/generated/concommands.gen.hpp"
#include "dota/generated/convars.gen.hpp"
#include "dota/generated/omni_enums.hpp"
#include "dota/generated/orders.gen.hpp"
#include "dota/ui_types.hpp"

#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

#if defined(DOTA_BUILD_DLL) || defined(DOTA_TARGET_DLL)
#define DOTA_EXPORT_ATTR extern "C" __declspec(dllexport)
#elif defined(DOTA_BUILD_COFF) || defined(DOTA_TARGET_COFF)
#define DOTA_EXPORT_ATTR extern "C"
#else
#define DOTA_EXPORT_ATTR extern "C"
#endif

// Legacy scratch storage for the deprecated shared-buffer helpers below.
//
// Deliberately NOT `thread_local`: implicit TLS is unavailable to manually
// mapped plugins (host/src/manual_map.cpp), because ntdll hands the implicit
// TLS index of a module it loads out from its own counter and can therefore
// take over the `TlsAlloc` index a mapped image was given. Every
// `__declspec(thread)` access in that image would then read and write another
// module's TLS block (a 24-byte loader block in practice) and corrupt the
// process heap. COFF modules never had TLS either. These helpers are
// deprecated: use the caller-owned `*Into` / `*Stream` facades instead.
#define DOTA_SCRATCH_TLS static

// Prevent internal-sdk/types.hpp from redefining
// Vec2/Vec3/Vec4/QAngle/Color/CHandle/ViewMatrix
#ifndef SDK_TYPES_DEFINED
#define SDK_TYPES_DEFINED
#endif

namespace dota {

using Hash32 = uint32_t;
using Hash64 = uint64_t;
using TopicId = Hash64;

// Opaque strong time/angle scalars (SAM-62 §3.1). Construction from float is
// explicit and extraction is only via .value() at the verb boundary
// (detail:: or the L0 bridge call). No implicit float conversion, no mixed
// DimensionA + DimensionB arithmetic: Distance + Seconds does not compile.
// Same-type arithmetic/comparison only. Explicit conversions between the
// three clock/scalar times (Seconds <-> Duration <-> GameDur) and between
// Radians <-> AngleDeg are the only cross-type projections.
struct Seconds {
  constexpr Seconds() noexcept = default;
  constexpr explicit Seconds(float s) noexcept : v(s) {}

  constexpr float value() const noexcept { return v; }

  constexpr Seconds operator+(Seconds o) const noexcept { return Seconds{v + o.v}; }
  constexpr Seconds operator-(Seconds o) const noexcept { return Seconds{v - o.v}; }
  constexpr Seconds operator*(float k) const noexcept { return Seconds{v * k}; }
  constexpr Seconds operator/(float k) const noexcept {
    return k != 0.0f ? Seconds{v / k} : Seconds{};
  }
  constexpr Seconds &operator+=(Seconds o) noexcept { v += o.v; return *this; }
  constexpr Seconds &operator-=(Seconds o) noexcept { v -= o.v; return *this; }

  constexpr bool operator==(const Seconds &) const noexcept = default;
  constexpr bool operator<(Seconds o) const noexcept { return v < o.v; }
  constexpr bool operator<=(Seconds o) const noexcept { return v <= o.v; }
  constexpr bool operator>(Seconds o) const noexcept { return v > o.v; }
  constexpr bool operator>=(Seconds o) const noexcept { return v >= o.v; }

 private:
  float v = 0.0f;
};

struct Radians {
  constexpr Radians() noexcept = default;
  constexpr explicit Radians(float r) noexcept : v(r) {}

  constexpr float value() const noexcept { return v; }

  constexpr Radians operator+(Radians o) const noexcept { return Radians{v + o.v}; }
  constexpr Radians operator-(Radians o) const noexcept { return Radians{v - o.v}; }
  constexpr Radians operator-() const noexcept { return Radians{-v}; }
  constexpr Radians operator*(float k) const noexcept { return Radians{v * k}; }
  constexpr Radians operator/(float k) const noexcept {
    return k != 0.0f ? Radians{v / k} : Radians{};
  }
  constexpr Radians &operator+=(Radians o) noexcept { v += o.v; return *this; }
  constexpr Radians &operator-=(Radians o) noexcept { v -= o.v; return *this; }

  constexpr bool operator==(const Radians &) const noexcept = default;
  constexpr bool operator<(Radians o) const noexcept { return v < o.v; }
  constexpr bool operator<=(Radians o) const noexcept { return v <= o.v; }
  constexpr bool operator>(Radians o) const noexcept { return v > o.v; }
  constexpr bool operator>=(Radians o) const noexcept { return v >= o.v; }

 private:
  float v = 0.0f;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr Hash32 Hash(std::string_view s) noexcept {
  Hash32 h = 2166136261u;
  for (char c : s) {
    h ^= static_cast<uint8_t>(c);
    h *= 16777619u;
  }
  return h;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr Hash64 Hash64Str(std::string_view s) noexcept {
  Hash64 h = 14695981039346656037ULL;
  for (char c : s) {
    h ^= static_cast<uint8_t>(c);
    h *= 1099511628211ULL;
  }
  return h;
}

// Canonical schema class-name hashes (SAM-89): the single place holding these
// literals. Call sites use the constants via IsA<k...>(), never raw names.
namespace schema_class {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kBaseEntity = Hash("C_BaseEntity");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kBaseNPC = Hash("C_DOTA_BaseNPC");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kBaseAbility = Hash("C_DOTABaseAbility");
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kPlayerController = Hash("C_DOTAPlayerController");
} // namespace schema_class

struct Handle {
  uint64_t raw = 0;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept { return raw != 0; }
  constexpr explicit operator bool() const noexcept { return raw != 0; }
  constexpr bool operator==(const Handle &) const noexcept = default;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t Index() const noexcept {
    return static_cast<uint32_t>(raw & 0x7FFFULL);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t Serial() const noexcept {
    return static_cast<uint32_t>((raw >> 32) & 0xFFFFFFFFULL);
  }
};

using EntityId = Handle;
using UnitId = Handle;
using ActionId = Handle;

struct Vec2 {
  float x = 0.0f;
  float y = 0.0f;

  constexpr Vec2() noexcept = default;
  constexpr Vec2(float x_, float y_) noexcept : x(x_), y(y_) {}

  constexpr Vec2 operator+(const Vec2 &o) const noexcept {
    return {x + o.x, y + o.y};
  }
  constexpr Vec2 operator-(const Vec2 &o) const noexcept {
    return {x - o.x, y - o.y};
  }
  constexpr Vec2 operator*(float s) const noexcept { return {x * s, y * s}; }
  constexpr Vec2 operator/(float s) const noexcept {
    return s != 0.0f ? Vec2{x / s, y / s} : Vec2{};
  }
  constexpr Vec2 &operator+=(const Vec2 &o) noexcept {
    x += o.x;
    y += o.y;
    return *this;
  }
  constexpr Vec2 &operator-=(const Vec2 &o) noexcept {
    x -= o.x;
    y -= o.y;
    return *this;
  }
  constexpr Vec2 &operator*=(float s) noexcept {
    x *= s;
    y *= s;
    return *this;
  }
  constexpr Vec2 &operator/=(float s) noexcept {
    if (s != 0.0f) {
      x /= s;
      y /= s;
    } else {
      x = 0.0f;
      y = 0.0f;
    }
    return *this;
  }
  constexpr bool operator==(const Vec2 &) const noexcept = default;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Length() const noexcept { return std::hypot(x, y); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Dist(Vec2 o) const noexcept { return std::hypot(x - o.x, y - o.y); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float DistSqr(Vec2 o) const noexcept {
    float dx = x - o.x, dy = y - o.y;
    return dx * dx + dy * dy;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec2 Lerp(Vec2 to, float t) const noexcept {
    return {x + (to.x - x) * t, y + (to.y - y) * t};
  }
};

struct Rect {
  Vec2 min{};
  Vec2 max{};

  constexpr Rect() noexcept = default;
  constexpr Rect(Vec2 tl, Vec2 br) noexcept : min(tl), max(br) {}
  constexpr Rect(float x, float y, float w, float h) noexcept
      : min{x, y}, max{x + w, y + h} {}

  constexpr Vec2 TopLeft() const noexcept { return min; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec2 TopRight() const noexcept { return {max.x, min.y}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec2 BottomLeft() const noexcept { return {min.x, max.y}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec2 BottomRight() const noexcept { return max; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec2 Center() const noexcept {
    return {(min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float Width() const noexcept { return max.x - min.x; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float Height() const noexcept { return max.y - min.y; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec2 Size() const noexcept { return {Width(), Height()}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Contains(Vec2 pt) const noexcept {
    return pt.x >= min.x && pt.x <= max.x && pt.y >= min.y && pt.y <= max.y;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept {
    return Width() > 0.0f && Height() > 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Rect Expand(float pad) const noexcept {
    return {{min.x - pad, min.y - pad}, {max.x + pad, max.y + pad}};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Rect Shrink(float pad) const noexcept { return Expand(-pad); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Rect Offset(Vec2 delta) const noexcept {
    return {min + delta, max + delta};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec2 LerpPoint(float u, float v) const noexcept {
    return {min.x + (max.x - min.x) * u, min.y + (max.y - min.y) * v};
  }
};

struct ScreenPoint {
  Vec2 pos{};
  bool visible = false;
  constexpr explicit operator bool() const noexcept { return visible; }
};

struct Vec3 {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;

  constexpr Vec3() noexcept = default;
  constexpr Vec3(float x_, float y_, float z_ = 0.0f) noexcept
      : x(x_), y(y_), z(z_) {}
  constexpr Vec3(WorldPos p) noexcept : x(p.x), y(p.y), z(p.z) {}
  constexpr operator WorldPos() const noexcept { return {x, y, z}; }

  constexpr Vec3 operator+(const Vec3 &o) const noexcept {
    return {x + o.x, y + o.y, z + o.z};
  }
  constexpr Vec3 operator-(const Vec3 &o) const noexcept {
    return {x - o.x, y - o.y, z - o.z};
  }
  constexpr Vec3 operator*(float s) const noexcept {
    return {x * s, y * s, z * s};
  }
  constexpr Vec3 operator/(float s) const noexcept {
    return s != 0.0f ? Vec3{x / s, y / s, z / s} : Vec3{};
  }
  constexpr Vec3 &operator+=(const Vec3 &o) noexcept {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  constexpr Vec3 &operator-=(const Vec3 &o) noexcept {
    x -= o.x;
    y -= o.y;
    z -= o.z;
    return *this;
  }
  constexpr Vec3 &operator*=(float s) noexcept {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  constexpr bool operator==(const Vec3 &) const noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float length_sqr() const noexcept { return x * x + y * y + z * z; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float length_2d_sqr() const noexcept { return x * x + y * y; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float Dot(const Vec3 &o) const noexcept {
    return x * o.x + y * o.y + z * o.z;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float Dot2D(const Vec3 &o) const noexcept {
    return x * o.x + y * o.y;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec3 Cross(const Vec3 &o) const noexcept {
    return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Length() const noexcept { return std::sqrt(length_sqr()); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Length2D() const noexcept { return std::hypot(x, y); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Dist3D(const Vec3 &o) const noexcept { return (*this - o).Length(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Dist2D(const Vec3 &o) const noexcept {
    return std::hypot(x - o.x, y - o.y);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float Distance2D(const Vec3 &o) const noexcept { return Dist2D(o); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float DistanceSqr2D(const Vec3 &o) const noexcept {
    float dx = x - o.x, dy = y - o.y;
    return dx * dx + dy * dy;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsInRange2D(const Vec3 &o, float range) const noexcept {
    return DistanceSqr2D(o) <= range * range;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec3 Lerp(const Vec3 &to, float t) const noexcept {
    return {x + (to.x - x) * t, y + (to.y - y) * t, z + (to.z - z) * t};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec3 WithZ(float new_z) const noexcept { return {x, y, new_z}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Vec2 To2D() const noexcept { return {x, y}; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vec3 Normalized() const noexcept {
    float l = std::hypot(x, y, z);
    return l > 1e-5f ? Vec3{x / l, y / l, z / l} : Vec3{};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vec3 DirTo2D(const Vec3 &target) const noexcept {
    float dx = target.x - x, dy = target.y - y;
    float l = std::hypot(dx, dy);
    return l > 1e-5f ? Vec3{dx / l, dy / l, 0.0f} : Vec3{};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vec3 Extend2D(const Vec3 &target, float dist) const noexcept {
    float dx = target.x - x, dy = target.y - y;
    float l = std::hypot(dx, dy);
    return l > 1e-5f ? Vec3{x + dx / l * dist, y + dy / l * dist, z} : *this;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vec3 MoveTowards2D(const Vec3 &target, float max_step) const noexcept {
    if (max_step <= 0.0f)
      return *this;
    float dx = target.x - x, dy = target.y - y;
    float d = std::hypot(dx, dy);
    if (d <= max_step || d <= 1e-5f)
      return {target.x, target.y, z};
    return {x + dx / d * max_step, y + dy / d * max_step, z};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  float AngleTo2D(const Vec3 &target) const noexcept {
    return std::atan2(target.y - y, target.x - x) *
           (180.0f / 3.14159265358979323846f);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Vec3 RotatedAround(const Vec3 &center, float deg) const noexcept {
    float rad = deg * (3.14159265358979323846f / 180.0f);
    float c = std::cos(rad), s = std::sin(rad);
    float dx = x - center.x, dy = y - center.y;
    return {center.x + dx * c - dy * s, center.y + dx * s + dy * c, z};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  inline ScreenPoint ToScreen() const noexcept;
};

using Vector = Vec3;

// ---------------------------------------------------------------------------
// Canonical map geometry (single source of truth).
//
// Facades (query/prediction/map_aware/services) must not re-declare these
// values: a live CNPC::AttackRange() always wins, and the constants below
// are the documented fallback for reads that return 0 / are unavailable
// (headless or mock paths). Changing a number here changes every consumer.
// ---------------------------------------------------------------------------
namespace map {

// Team fountains (2D-extent reference points used for retreat/safe-spot math).
inline constexpr Vector kRadiantFountain{-7000.0f, -6600.0f, 384.0f};
inline constexpr Vector kDireFountain{7000.0f, 6400.0f, 384.0f};

// Fallback tower attack range. Matches the radius the last-hit/aggro
// prediction already assumes, so tower-relative decisions agree everywhere.
inline constexpr float kTowerAttackRange = 900.0f;

} // namespace map

struct Vec4 {
  float x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
};

// Canonical unit quaternion value type. The default is identity; callers may
// also pass non-unit values (the VM's axis-angle helper preserves axis scale).
struct Quaternion {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
  float w = 1.0f;

  constexpr Quaternion() noexcept = default;
  constexpr Quaternion(float x_, float y_, float z_, float w_) noexcept
      : x(x_), y(y_), z(z_), w(w_) {}

  constexpr bool operator==(const Quaternion &) const noexcept = default;

  constexpr Quaternion operator-() const noexcept { return {-x, -y, -z, -w}; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Quaternion Conjugated() const noexcept { return {-x, -y, -z, w}; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float Dot(const Quaternion &other) const noexcept {
    return x * other.x + y * other.y + z * other.z + w * other.w;
  }

  constexpr Quaternion operator*(const Quaternion &other) const noexcept {
    return {w * other.x + x * other.w + y * other.z - z * other.y,
            w * other.y - x * other.z + y * other.w + z * other.x,
            w * other.z + x * other.y - y * other.x + z * other.w,
            w * other.w - x * other.x - y * other.y - z * other.z};
  }

  constexpr Quaternion operator*(float scale) const noexcept {
    return {x * scale, y * scale, z * scale, w * scale};
  }

  constexpr Quaternion operator+(const Quaternion &other) const noexcept {
    return {x + other.x, y + other.y, z + other.z, w + other.w};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Quaternion Normalized() const noexcept {
    const float norm_sqr = Dot(*this);
    if (!(norm_sqr > 1e-12f))
      return {};
    const float inverse_norm = 1.0f / std::sqrt(norm_sqr);
    return {x * inverse_norm, y * inverse_norm, z * inverse_norm,
            w * inverse_norm};
  }
};

static_assert(sizeof(Quaternion) == 16,
              "Quaternion must match the VM's four-float value layout");
static_assert(std::is_trivially_copyable_v<Quaternion>,
              "Quaternion must remain a COFF-safe value type");

struct QAngle {
  float pitch = 0.0f;
  float yaw = 0.0f;
  float roll = 0.0f;

  constexpr QAngle() noexcept = default;
  constexpr QAngle(float p, float y, float r) noexcept
      : pitch(p), yaw(y), roll(r) {}
};

struct Color {
  uint8_t r = 255;
  uint8_t g = 255;
  uint8_t b = 255;
  uint8_t a = 255;

  constexpr Color() noexcept = default;
  constexpr Color(uint8_t r_, uint8_t g_, uint8_t b_, uint8_t a_ = 255) noexcept
      : r(r_), g(g_), b(b_), a(a_) {}
  constexpr bool operator==(const Color &) const noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Color AlphaModulate(float alpha_0_1) const noexcept {
    return {r, g, b, static_cast<uint8_t>(alpha_0_1 * 255.0f)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Color WithAlpha(uint8_t new_a) const noexcept {
    return {r, g, b, new_a};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Color Lerp(Color to, float t) const noexcept {
    float ct = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    auto mix = [ct](uint8_t ca, uint8_t cb) constexpr noexcept -> uint8_t {
      float v = static_cast<float>(ca) +
                (static_cast<float>(cb) - static_cast<float>(ca)) * ct + 0.5f;
      return static_cast<uint8_t>(v < 0.0f ? 0.0f : (v > 255.0f ? 255.0f : v));
    };
    return {mix(r, to.r), mix(g, to.g), mix(b, to.b), mix(a, to.a)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Hex(uint32_t rgba) noexcept {
    return {static_cast<uint8_t>((rgba >> 24) & 0xFF),
            static_cast<uint8_t>((rgba >> 16) & 0xFF),
            static_cast<uint8_t>((rgba >> 8) & 0xFF),
            static_cast<uint8_t>(rgba & 0xFF)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color White() noexcept { return {255, 255, 255, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Black() noexcept { return {0, 0, 0, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Red() noexcept { return {255, 0, 0, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Green() noexcept { return {0, 255, 0, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Blue() noexcept { return {0, 0, 255, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Yellow() noexcept { return {255, 255, 0, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Cyan() noexcept { return {0, 255, 255, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Orange() noexcept { return {255, 165, 0, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Purple() noexcept { return {128, 0, 128, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Gold() noexcept { return {255, 215, 0, 255}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color Transparent() noexcept { return {0, 0, 0, 0}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color ReadyGreen() noexcept { return {40, 180, 90, 190}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color CooldownRed() noexcept { return {180, 50, 60, 190}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color DangerOutline() noexcept { return {255, 50, 70, 220}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color DangerFill() noexcept { return {255, 50, 70, 45}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color TinkerGreen() noexcept { return Hex(0x3CE678FFu); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color TinkerCyan() noexcept { return Hex(0x78C8FFAAu); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color TinkerText() noexcept { return Hex(0x78FF96FFu); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr Color AccentPink() noexcept { return {255, 85, 110, 230}; }
};

// Wire CHandle is 4 bytes (index:15 | serial:17); the SDK-facing Handle is
// 8 bytes (index:15 | serial:32). Every schema read/write of a Handle field
// must therefore go through CHandle, never through a raw sizeof(Handle) copy:
// the engine only owns 4 bytes on the wire.
struct CHandle {
  uint32_t value = 0xFFFFFFFFu;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool is_valid() const noexcept {
    return value != 0xFFFFFFFFu && value != 0u;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsValid() const noexcept { return is_valid(); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t index() const noexcept { return value & 0x7FFFu; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr uint32_t serial() const noexcept { return value >> 15; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Handle to_handle() const noexcept {
    if (!is_valid())
      return {};
    return {(static_cast<uint64_t>(serial()) << 32) |
            static_cast<uint64_t>(index())};
  }
  // Inverse of to_handle(). The wire keeps 17 serial bits, so a Handle whose
  // serial exceeds that width is truncated to its low bits (real engine
  // serials stay far below it); an invalid Handle maps to the null CHandle.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr CHandle FromHandle(Handle h) noexcept {
    if (!h.IsValid())
      return {};
    return CHandle{static_cast<uint32_t>((h.Serial() & 0x1FFFFu) << 15) |
                   (h.Index() & 0x7FFFu)};
  }
};

static_assert(sizeof(CHandle) == 4, "wire CHandle must stay 4 bytes");
static_assert(sizeof(Handle) == 8, "SDK Handle must stay 8 bytes");

struct ViewMatrix {
  float m[4][4]{};

  // What: clip-space x/y/z/w of a world point (row-vector view matrix).
  // Low-level: four dot products with rows m[0..3].
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure math.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr Vec4 Transform(Vec3 p) const noexcept {
    return {m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3],
            m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3],
            m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3],
            m[3][0] * p.x + m[3][1] * p.y + m[3][2] * p.z + m[3][3]};
  }

  // What: 2D screen projection in a screen of screen_size pixels.
  // Low-level: same formula as host Render_WorldToScreen: w < 0.001 is
  // invisible, nx = (W/2)(1 + x/w), ny = (H/2)(1 - y/w).
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure math.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr ScreenPoint Project(Vec3 p, Vec2 screen_size) const noexcept {
    const Vec4 c = Transform(p);
    if (!(c.w >= 0.001f))
      return {};
    const float nx = (screen_size.x * 0.5f) * (1.0f + c.x / c.w);
    const float ny = (screen_size.y * 0.5f) * (1.0f - c.y / c.w);
    if (!(nx == nx) || !(ny == ny))
      return {};
    return {{nx, ny}, true};
  }
};

namespace Enum {

enum class TeamNum : uint8_t { None = 0, Radiant = 2, Dire = 3, Neutral = 4 };
enum class TeamType : uint8_t { Enemy = 0, Friend = 1, Both = 2 };

enum class ChatChannel : uint8_t {
  All = 0,
  Team = 1,
  Party = 2,
  Coach = 3,
  Spectator = 4,
  Custom = 5
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr std::string_view ChatChannelName(ChatChannel c) noexcept {
  switch (c) {
  case ChatChannel::Team:
    return "team";
  case ChatChannel::Party:
    return "party";
  case ChatChannel::Coach:
    return "coach";
  case ChatChannel::Spectator:
    return "spectator";
  case ChatChannel::Custom:
    return "custom";
  case ChatChannel::All:
  default:
    return "all";
  }
}

enum class ModifierState : uint32_t {
  Rooted = 0,
  Disarmed = 1,
  AttackImmune = 2,
  Silenced = 3,
  Muted = 4,
  Stunned = 5,
  Hexed = 6,
  Invisible = 7,
  Invulnerable = 8,
  MagicImmune = 9,
  DebuffImmune = 56
};

enum class UnitState : uint64_t {
  None = 0,
  Rooted = 1ULL << 0,
  Disarmed = 1ULL << 1,
  AttackImmune = 1ULL << 2,
  Silenced = 1ULL << 3,
  Muted = 1ULL << 4,
  Stunned = 1ULL << 5,
  Hexed = 1ULL << 6,
  Invisible = 1ULL << 7,
  Invulnerable = 1ULL << 8,
  MagicImmune = 1ULL << 9,
  DebuffImmune = 1ULL << 56
};

enum class AbilityBehavior : uint64_t {
  None = 0,
  Hidden = 1ULL << 0,
  Passive = 1ULL << 1,
  NoTarget = 1ULL << 2,
  UnitTarget = 1ULL << 3,
  Point = 1ULL << 4,
  AoE = 1ULL << 5,
  Channelled = 1ULL << 7,
  Item = 1ULL << 8,
  Toggle = 1ULL << 9,
  AutoCast = 1ULL << 12,
  VectorTarget = 1ULL << 30
};

enum class ParticleAttachment : uint32_t {
  AbsOrigin = 0,
  AbsOriginFollow = 1,
  CustomOrigin = 2,
  CustomOriginFollow = 3,
  Point = 4,
  PointFollow = 5,
  OverheadFollow = 7,
  WorldOrigin = 8
};

enum class FontCreate : uint32_t {
  None = 0,
  Italic = 1,
  AntiAlias = 16,
  DropShadow = 128,
  Outline = 512
};

enum class ButtonCode : int32_t {
  Invalid = -1,
  None = 0,
  Space = 0x20,
  Mouse1 = 119
};

enum class KeyCode : uint32_t {
  None = 0,
  Mouse1 = 0x01,
  Mouse2 = 0x02,
  Mouse3 = 0x04,
  Mouse4 = 0x05,
  Mouse5 = 0x06,
  Tab = 0x09,
  Shift = 0x10,
  Ctrl = 0x11,
  Alt = 0x12,
  Escape = 0x1B,
  Space = 0x20,
  D0 = '0',
  D1 = '1',
  D2 = '2',
  D3 = '3',
  D4 = '4',
  D5 = '5',
  D6 = '6',
  D7 = '7',
  D8 = '8',
  D9 = '9',
  A = 'A',
  B = 'B',
  C = 'C',
  D = 'D',
  E = 'E',
  F = 'F',
  G = 'G',
  H = 'H',
  I = 'I',
  J = 'J',
  K = 'K',
  L = 'L',
  M = 'M',
  N = 'N',
  O = 'O',
  P = 'P',
  Q = 'Q',
  R = 'R',
  S = 'S',
  T = 'T',
  U = 'U',
  V = 'V',
  W = 'W',
  X = 'X',
  Y = 'Y',
  Z = 'Z',
  F1 = 0x70,
  F2 = 0x71,
  F3 = 0x72,
  F4 = 0x73,
  F5 = 0x74,
  F6 = 0x75,
  F7 = 0x76,
  F8 = 0x77,
  F9 = 0x78,
  F10 = 0x79,
  F11 = 0x7A,
  F12 = 0x7B,
};

enum class MouseButton : uint8_t {
  Left = 0,
  Right = 1,
  Middle = 2,
  X1 = 3,
  X2 = 4
};

enum class OrderPriority : int32_t {
  Idle = 10,
  Move = 50,
  Patrol = 60,
  Hold = 70,
  Reposition = 75,
  Refill = 80,
  StandardCast = 85,
  ComboCast = 90,
  EscapeMove = 95,
  PanicInterrupt = 100,
  OrbwalkMove = 150,
  InstantPhase = 200,
};

enum class CampTier : uint8_t {
  Small = 0,
  Medium = 1,
  Large = 2,
  Ancient = 3,
};

enum class AbilitySlot : int32_t {
  Q = 0,
  W = 1,
  E = 2,
  D = 3,
  F = 4,
  R = 5,
};

inline constexpr std::array<AbilitySlot, 4> kBasicAbilitySlots = {
    AbilitySlot::Q, AbilitySlot::W, AbilitySlot::E, AbilitySlot::D};

enum class InventorySlot : int32_t {
  Slot1 = 0,
  Slot2 = 1,
  Slot3 = 2,
  Slot4 = 3,
  Slot5 = 4,
  Slot6 = 5,
  Backpack1 = 6,
  Backpack2 = 7,
  Backpack3 = 8,
  Stash1 = 9,
  Stash2 = 10,
  Stash3 = 11,
  Stash4 = 12,
  Stash5 = 13,
  Stash6 = 14,
  TeleportScroll = 15,
  NeutralItem = 16
};

inline constexpr std::array<InventorySlot, 6> kActiveInventorySlots = {
    InventorySlot::Slot1, InventorySlot::Slot2, InventorySlot::Slot3,
    InventorySlot::Slot4, InventorySlot::Slot5, InventorySlot::Slot6};

inline constexpr std::array<InventorySlot, 3> kBackpackSlots = {
    InventorySlot::Backpack1, InventorySlot::Backpack2,
    InventorySlot::Backpack3};

enum class FontWeight : int32_t {
  Light = 300,
  Regular = 400,
  Medium = 500,
  SemiBold = 600,
  Bold = 700,
};

enum class FontFamily : uint8_t {
  MuseoSansEx = 0,
  Default = 1,
};

// UnitOrder lives in dota/generated/orders.gen.hpp (rendered from
// tools/codegen-cue/canonical_orders.cue against the schema enum).
// The generated enum owns all members, including post-patch additions.

enum class GameState : int32_t {
  Init = 0,
  WaitForPlayersToLoad = 1,
  HeroSelection = 2,
  StrategyTime = 3,
  PreGame = 4,
  GameInProgress = 5,
  PostGame = 6,
  Disconnect = 7,
  TeamShowcase = 8,
  CustomGameSetup = 9,
  WaitForMapToLoad = 10,
  ScenarioSetup = 11
};

enum class ShopType : int32_t {
  None = 0,
  Home = 1,
  Side = 2,
  Secret = 3,
  Neutral = 4
};

enum class CourierState : int32_t {
  Init = -1,
  Idle = 0,
  AtBase = 1,
  Moving = 2,
  DeliveringItems = 3,
  ReturningToBase = 4,
  Dead = 5
};

enum class RuneType : int32_t {
  Invalid = -1,
  DoubleDamage = 0,
  Haste = 1,
  Illusion = 2,
  Invisibility = 3,
  Regeneration = 4,
  Bounty = 5,
  Arcane = 6,
  Water = 7,
  Wisdom = 8,
  Shield = 9,
};

enum class Attribute : int32_t {
  Strength = 0,
  Intelligence = 1,
  Agility = 2,
  Intellect = Intelligence,
};

enum class DamageType : uint8_t {
  Physical = 1,
  Magical = 2,
  Pure = 4,
  // SAM-205 (plan_v3 O-07): снятие здоровья — без усиления, сопротивления
  // и барьеров; останавливают только неуязвимость, смерть и Linken.
  HPRemoval = 8
};

enum class HumanizerMode : uint8_t {
  StrictLegit = 0,
  ComboBurst = 1,
  Bypass = 2
};

enum class EntityKind : uint8_t {
  Unknown = 0,
  Hero = 1,
  Creep = 2,
  Tower = 3,
  Ward = 4,
  Courier = 5,
  Building = 6,
  Tree = 7,
  Rune = 8,
  PhysicalItem = 9,
  Thinker = 10,
  Roshan = 11,
  Objective = 12
};

enum class AttackCapability : int32_t {
  None = 0,
  Melee = 1,
  Ranged = 2,
  Directional = 4,
};

enum class UnitRole : uint32_t {
  None = 0,
  MainHero = 1u << 0,
  HeroClone = 1u << 1,
  CreepHero = 1u << 2,
  Illusion = 1u << 3,
  Summon = 1u << 4,
  Dominated = 1u << 5,
  SpiritOrProjection = 1u << 6,
  WardOrTrap = 1u << 7,
  Courier = 1u << 8
};

inline constexpr UnitRole kAllUnitRoles = static_cast<UnitRole>(0x1FFu);

enum class InButton : uint64_t {
  None = 0,
  Attack = 1ULL << 0,
  Jump = 1ULL << 1,
  Duck = 1ULL << 2,
  Forward = 1ULL << 3,
  Back = 1ULL << 4,
  Use = 1ULL << 5,
  Cancel = 1ULL << 6,
  Left = 1ULL << 7,
  Right = 1ULL << 8,
  Move = 1ULL << 9,
  Attack2 = 1ULL << 11,
  Run = 1ULL << 12,
  Reload = 1ULL << 13,
  Score = 1ULL << 16,
  Speed = 1ULL << 17,
  Walk = 1ULL << 18,
  Zoom = 1ULL << 19
};

enum class Flow : uint8_t { Continue = 0, Consume = 1 };

enum class InterceptFlow : uint8_t { Pass = 0, Mutated = 1, Block = 2 };

enum class PropType : uint8_t {
  Unknown = 0,
  Bool,
  Int32,
  Int64,
  UInt32,
  UInt64,
  Float,
  Vec2,
  Vec3,
  Handle,
  StringPtr
};

enum class IconKind : uint8_t { Hero = 0, Ability = 1, Item = 2 };

enum class TargetTeam : uint32_t {
  None = 0,
  Friendly = 1,
  Enemy = 2,
  Both = 3,
  Custom = 4
};

enum class TargetType : uint32_t {
  None = 0,
  Hero = 1u << 0,
  Basic = 1u << 1,
  Building = 1u << 2,
  Tree = 1u << 3,
  Custom = 1u << 4,
  All = 0xFFFFu
};

enum class TargetFlags : uint32_t {
  None = 0,
  NotMagicImmuneAllies = 1u << 1,
  NotAttackImmune = 1u << 2,
  Invulnerable = 1u << 3,
  MagicImmuneEnemies = 1u << 4,
  Dead = 1u << 5,
  MeleeOnly = 1u << 6,
  RangedOnly = 1u << 7,
  NotCreepHero = 1u << 8,
  ManaOnly = 1u << 9,
  CheckDisableHelp = 1u << 10,
  NotIllusions = 1u << 13,
  OutOfWorld = 1u << 14,
  PlayerControlled = 1u << 15
};

enum class ImmunityType : int32_t {
  None = 0,
  EnemiesYes = 1,
  EnemiesNo = 2,
  AlliesYes = 3,
  AlliesNo = 4,
  AllYes = 5
};

enum class DispellableType : int32_t {
  None = 0,
  YesStrong = 1,
  YesSoft = 2,
  No = 3
};

enum class UnitTypeFlags : uint32_t {
  None = 0,
  Hero = 1u << 0,
  ConsideredHero = 1u << 1,
  Tower = 1u << 2,
  Structure = 1u << 3,
  Fort = 1u << 4,
  Ancient = 1u << 5,
  Barracks = 1u << 6,
  Creep = 1u << 7,
  Courier = 1u << 8,
  Shop = 1u << 9,
  LaneCreep = 1u << 10,
  Boss = 1u << 11,
  Ward = 1u << 12,
  Roshan = 1u << 13,
  Tormentor = 1u << 14
};

enum class PingType : int32_t {
  Normal = 0,
  Danger = 1,
  Attack = 2,
  Defend = 3,
  OnMyWay = 4,
  EnemyVision = 5,
  AllyVision = 6
};

enum class DormancyType : int32_t { EnterDormant = 0, ExitDormant = 1 };

enum class KeyEvent : int32_t {
  KeyDown = 0,
  KeyUp = 1,
  ScrollDown = 2,
  ScrollUp = 3
};

enum class DrawFlags : uint32_t {
  None = 0,
  Closed = 1u << 0,
  RoundCornersTopLeft = 1u << 4,
  RoundCornersTopRight = 1u << 5,
  RoundCornersBottomLeft = 1u << 6,
  RoundCornersBottomRight = 1u << 7,
  RoundCornersTop = 0x30u,
  RoundCornersBottom = 0xC0u,
  RoundCornersLeft = 0x50u,
  RoundCornersRight = 0xA0u,
  RoundCornersAll = 0xF0u,
  ShadowCutOutShapeBackground = 1u << 8
};

enum class DrunkenBrawlerState : int32_t {
  Earth = 0,
  Storm = 1,
  Fire = 2,
  Void = 3
};

enum class UIState : int32_t {
  None = 0,
  Dashboard = 1,
  GameHUD = 2,
  Loading = 3
};

enum class GameMode : int32_t {
  None = 0,
  AllPick = 1,
  CaptainsMode = 2,
  RandomDraft = 3,
  SingleDraft = 4,
  AllRandom = 5,
  Demo = 15,
  AbilityDraft = 18,
  AllPickRanked = 22,
  Turbo = 23
};

enum class PlayerOrderIssuer : int32_t {
  SelectedUnits = 0,
  CurrentUnitOnly = 1,
  HeroOnly = 2,
  PassedUnitOnly = 3
};

enum class LaneId : uint8_t { Unknown = 0, Top = 1, Mid = 2, Bot = 3 };

enum class AttachmentId : uint32_t {
  Origin = Hash("attach_origin"),
  HitLoc = Hash("attach_hitloc"),
  Head = Hash("attach_head"),
  Attack1 = Hash("attach_attack1"),
  Attack2 = Hash("attach_attack2"),
  Eyes = Hash("attach_eyes"),
  Mouth = Hash("attach_mouth"),
  Weapon = Hash("attach_weapon"),
  Sword = Hash("attach_sword"),
  Staff = Hash("attach_staff"),
  Totem = Hash("attach_totem"),
  Tail = Hash("attach_tail"),
  Fx = Hash("attach_fx")
};

// Enum::ConVarId, ConVarSpec, kConVarSpecs and the Find helpers live in
// dota/generated/convars.gen.hpp (included at the top of this file).
// The generated enum owns all members, including post-patch additions.

// Permission tiers mirror the "sys_maxed" model: plugins start as User, may be
// elevated through configuration, and only Maxed may touch cheat-protected
// ConVars (and even then only while sv_cheats is enabled).
enum class PermissionTier : uint8_t { User = 0, Elevated = 1, Maxed = 2 };

enum class PanelId : uint32_t {
  Shop = Hash("shop"),
  Scoreboard = Hash("scoreboard"),
  HudChat = Hash("HudChat"),
  Chat = Hash("Chat"),
  Minimap = Hash("minimap_block"),
  TopBar = Hash("topbar"),
  Dashboard = Hash("Dashboard")
};

enum class SaveKind : uint32_t {
  None = 0,
  Invuln = 1u << 0,
  DispelBasic = 1u << 1,
  DispelStrong = 1u << 2,
  MagicImmune = 1u << 3,
  MagicBarrier = 1u << 4,
  MagicResist = 1u << 5,
  ReflectTarget = 1u << 6,
  Invis = 1u << 7,
  DamageBlock = 1u << 8,
  DamageReturn = 1u << 9,
  PhysicalImmune = 1u << 10,
  DisplacementPerp = 1u << 11,
  DisplacementFar = 1u << 12,
  DisplacementBlink = 1u << 13,
  DisplacementAtSource = 1u << 14,
  ChannelBreak = 1u << 15,
  Phase = 1u << 16
};

// Planner/order channel mask bits (Planner_SubmitIntent channel_mask,
// FlightRecordEntry.channel_mask). Typed so call sites name channels
// instead of hardcoding bit numbers. Host side arbitrates four anonymous
// lanes (channels[4], bits 0..3); names below cover the two lanes used here.
enum class ResourceChannel : uint8_t {
  None = 0,
  Movement = 1u << 0,
  InstantAction = 1u << 3,
};

template <typename E>
concept BitmaskEnum =
    std::is_enum_v<E> &&
    (std::is_same_v<E, UnitState> || std::is_same_v<E, AbilityBehavior> ||
     std::is_same_v<E, FontCreate> || std::is_same_v<E, UnitRole> ||
     std::is_same_v<E, InButton> || std::is_same_v<E, TargetType> ||
     std::is_same_v<E, TargetFlags> || std::is_same_v<E, UnitTypeFlags> ||
     std::is_same_v<E, DrawFlags> || std::is_same_v<E, SaveKind> ||
     std::is_same_v<E, ResourceChannel>);

template <BitmaskEnum E> constexpr E operator|(E a, E b) noexcept {
  using U = std::underlying_type_t<E>;
  return static_cast<E>(static_cast<U>(a) | static_cast<U>(b));
}

template <BitmaskEnum E> constexpr E &operator|=(E &a, E b) noexcept {
  a = a | b;
  return a;
}

template <BitmaskEnum E> constexpr E operator&(E a, E b) noexcept {
  using U = std::underlying_type_t<E>;
  return static_cast<E>(static_cast<U>(a) & static_cast<U>(b));
}

template <BitmaskEnum E> constexpr E &operator&=(E &a, E b) noexcept {
  a = a & b;
  return a;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <BitmaskEnum E> constexpr bool HasFlag(E value, E flag) noexcept {
  using U = std::underlying_type_t<E>;
  return (static_cast<U>(value) & static_cast<U>(flag)) != 0;
}

} // namespace Enum

// Compile-time ConVar registry (ConVarSpec, kConVarSpecs, FindConVarSpec,
// ConVarName, IsConVarChildOf, ConVarKindOf) lives in
// dota/generated/convars.gen.hpp — the single place where ConVar names
// live. The safe ABI layer (ConVar_FindVar/SetVar*) resolves names from
// here by Hash32, so plugins and COFF modules never embed magic strings.

// Read-only ConVar enumeration payload (host fills caller-owned buffer).
// Names resolve SDK-side via FindConVarSpec/ConVarName; hashes absent from
// the registry are mock- or session-local overrides.
struct ConVarInfoAbi {
  Hash32 name_hash = 0;
  bool cheat_protected = false;
  bool has_override = false;
};

using Team = Enum::TeamNum;
using TeamType = Enum::TeamType;
using ModifierState = Enum::ModifierState;
using UnitState = Enum::UnitState;
using AbilityBehavior = Enum::AbilityBehavior;
using OrderType = Enum::UnitOrder;
using DamageType = Enum::DamageType;
using HumanizerMode = Enum::HumanizerMode;
using EntityKind = Enum::EntityKind;
using AttackCapability = Enum::AttackCapability;
using UnitRole = Enum::UnitRole;
using Flow = Enum::Flow;
using InterceptFlow = Enum::InterceptFlow;
using PropType = Enum::PropType;
using EventResult = Enum::Flow;
using KeyCode = Enum::KeyCode;
using MouseButton = Enum::MouseButton;
using GameState = Enum::GameState;
using ShopType = Enum::ShopType;
using CourierState = Enum::CourierState;
using OrderPriority = Enum::OrderPriority;
using CampTier = Enum::CampTier;
using AbilitySlot = Enum::AbilitySlot;
using InventorySlot = Enum::InventorySlot;
using InButton = Enum::InButton;
using FontWeight = Enum::FontWeight;
using FontFamily = Enum::FontFamily;
using Enum::HasFlag;
using Enum::IconKind;

struct OrderEvent {
  OrderType order = OrderType::None;
  Handle issuer{};
  Handle target_unit{};
  Vec3 target_pos{};
  Handle ability{};
  bool queue = false;
  bool show_effects = false;
  bool execute_fast = false;
  bool is_from_script = true;
  Vec3 vector_direction{};
  int32_t int_param = 0;
};

struct RiskProfile {
  float min_ev_percent = 0.0f;
  float risk_aversion = 1.0f;
};

struct EvalMetrics {
  float expected_value = 0.0f;
  float kill_prob = 0.0f;
  float survival_prob = 1.0f;
};

struct HeroInfo {
  Handle id{};
  Hash32 name_hash = 0;
  EntityKind kind = EntityKind::Hero;
  Team team = Team::None;
  uint8_t life_state = 0;
  bool is_alive = false;
  bool is_dormant = true;
  bool is_illusion = false;
  bool is_clone = false;
  Handle real_hero_id{};
  Vec3 pos{};
  float yaw = 0.0f;
  float hp = 0.0f;
  float max_hp = 0.0f;
  float hp_regen = 0.0f;
  float mana = 0.0f;
  float max_mana = 0.0f;
  float mana_regen = 0.0f;
  float armor = 0.0f;
  float magic_resist = 0.0f;
  float move_speed = 0.0f;
  float attack_range = 0.0f;
  uint8_t level = 0;
  float str = 0.0f;
  float agi = 0.0f;
  float intel = 0.0f;
  UnitState states = UnitState::None;
  uint32_t visible_by_teams = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float HealthPct() const noexcept {
    return max_hp > 0.0f ? (hp / max_hp) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr float ManaPct() const noexcept {
    return max_mana > 0.0f ? (mana / max_mana) : 0.0f;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool HasState(Enum::UnitState st) const noexcept {
    return Enum::HasFlag(states, st);
  }
};

using UnitInfo = HeroInfo;
using EntityInfo = HeroInfo;

// Derived vitals computed ONCE from a single snapshot (core layer): one
// read of hp/max_hp/mana/max_mana, percentages derived locally — instead of
// N independent raw reads scattered per call site. Pass the pointer from
// CEntity::Snapshot(); null reads as all-zero, never UB.
struct VitalDerived {
  float hp = 0.0f;
  float max_hp = 0.0f;
  float pct = 0.0f; // 0..1, 0 when max_hp <= 0
  float mana = 0.0f;
  float max_mana = 0.0f;
  float mana_pct = 0.0f; // 0..1, 0 when max_mana <= 0
  bool alive = false;

  constexpr bool operator==(const VitalDerived &) const noexcept = default;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr VitalDerived DeriveVitals(const HeroInfo *snap) noexcept {
  VitalDerived d{};
  if (!snap)
    return d;
  d.hp = snap->hp;
  d.max_hp = snap->max_hp;
  d.pct = snap->HealthPct();
  d.mana = snap->mana;
  d.max_mana = snap->max_mana;
  d.mana_pct = snap->ManaPct();
  d.alive = snap->is_alive;
  return d;
}

struct ActionInfo {
  Handle id{};
  Handle owner{};
  Hash32 name_hash = 0;
  uint8_t slot = 0;
  uint8_t level = 0;
  bool is_learned = false;
  bool is_ready = false;
  bool is_toggled = false;
  bool is_in_phase = false;
  bool is_hidden = false;
  bool is_autocast = false;
  bool is_in_backpack = false;
  bool is_in_stash = false;
  float cd_rem = 0.0f;
  float cd_max = 0.0f;
  float mana_cost = 0.0f;
  float cast_range = 0.0f;
  float cast_point = 0.0f;
  float delay = 0.0f;
  float stun_duration = 0.0f;
  AbilityBehavior behavior = AbilityBehavior::None;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool HasBehavior(Enum::AbilityBehavior b) const noexcept {
    return Enum::HasFlag(behavior, b);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool IsItem() const noexcept {
    return HasBehavior(Enum::AbilityBehavior::Item);
  }
};

struct AbilityVData {
  std::string_view name{};
  float cast_point = 0.0f;
  float cast_range[4]{};
  float cooldown[4]{};
  float mana_cost[4]{};
  bool pierces_immunity = false;
  bool breaks_channel = false;
};

struct SpatialAoEResult {
  Vec3 cast_pos{};
  Vec3 end_pos{};
  int32_t hit_count = 0;
};

struct TraitDescriptor {
  bool is_nuke = false;
  bool is_disable = false;
  bool is_shield_or_save = false;
  bool is_displacement = false;
  bool is_heal = false;
  bool is_mana_restore = false;
  float raw_damage = 0.0f;
  Enum::DamageType damage_type = Enum::DamageType::Magical;
  float projectile_speed = 0.0f;
  float cast_delay = 0.0f;
  float disable_duration = 0.0f;
  bool breaks_channel = false;
  bool pierces_debuff_immunity = false;
  bool is_instant_hex_or_silence = false;
  bool dispels_basic = false;
  bool dispels_strong = false;
  bool grants_invulnerability = false;
  float absorb_capacity = 0.0f;
  float max_reach = 0.0f;
  bool dodges_projectiles = false;
  float heal_amount = 0.0f;
  float mana_restore_amount = 0.0f;
};

struct CUserCmd {
  int32_t command_number = 0;
  int32_t tick_count = 0;
  QAngle view_angles{};
  Vec3 move{};
  uint64_t buttons = 0;
  uint8_t impulse = 0;
  Vec2 mouse_dx_dy{};
  Vec3 cursor_world_pos{};
  Handle crosshair_entity{};
  uint32_t subtick_count = 0;
  float subtick_fraction = 0.0f;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool HasButton(Enum::InButton btn) const noexcept {
    return (buttons & static_cast<uint64_t>(btn)) != 0;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr void PressButton(Enum::InButton btn) noexcept {
    buttons |= static_cast<uint64_t>(btn);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr void ReleaseButton(Enum::InButton btn) noexcept {
    buttons &= ~static_cast<uint64_t>(btn);
  }
};

struct StructuredOrderAbi {
  Enum::UnitOrder order = Enum::UnitOrder::None;
  std::array<Handle, 16> issuers{};
  uint32_t issuer_count = 0;
  Handle target{};
  Vec3 position{};
  Vec3 vector_direction{};
  Handle ability{};
  Enum::ForcedType forced_input = Enum::ForcedType::None;
  bool queue = false;
  bool bypass_humanizer = false;
};

struct RoshanStatusAbi {
  bool is_alive = true;
  float estimated_hp = 6000.0f;
  Vec3 current_pit_pos{};
  Enum::RoshanLocation location = Enum::RoshanLocation::TopPit;
  float min_respawn_time = 0.0f;
  float max_respawn_time = 0.0f;
};

struct TeleportInfoAbi {
  Handle hero{};
  Vec3 start_pos{};
  Vec3 end_pos{};
  Color player_color{};
  float end_game_time = 0.0f;
};

struct CampInfoAbi {
  uint32_t id = 0;
  uint8_t tier = 0;
  Vec3 pos{};
  bool is_stacked = false;
};

struct FocusFireAlertAbi {
  Handle victim{};
  std::array<Handle, 16> attackers{};
  uint32_t attacker_count = 0;
  float incoming_lethal_damage_in_1s = 0.0f;
};

struct LinearProjectileEventAbi {
  Handle source{};
  Handle ability{};
  Vec3 origin{};
  Vec3 velocity{};
  float max_dist = 0.0f;
  float max_speed = 0.0f;
  float fow_radius = 0.0f;
  uint32_t handle_id = 0;
};

struct SemVer {
  uint16_t major = 1;
  uint16_t minor = 0;
  uint16_t patch = 0;
  uint16_t reserved = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Satisfies(SemVer req) const noexcept {
    if (major != req.major)
      return false;
    if (minor != req.minor)
      return minor > req.minor;
    return patch >= req.patch;
  }
  constexpr auto operator<=>(const SemVer &) const = default;
};

struct SoAEntityView {
  static constexpr uint32_t kFlagAlive = 1u << 0;
  static constexpr uint32_t kFlagDormant = 1u << 1;
  static constexpr uint32_t kFlagIllusion = 1u << 2;
  static constexpr uint32_t kFlagClone = 1u << 3;
  static constexpr uint32_t kFlagHero = 1u << 4;

  const Handle *handles = nullptr;
  const Vec3 *positions = nullptr;
  const float *healths = nullptr;
  const float *max_healths = nullptr;
  const float *manas = nullptr;
  const uint8_t *teams = nullptr;
  const uint32_t *flags = nullptr;
  size_t count = 0;
};

// SAM-124: POD-описание fused цепочки фильтров над SoA-колонками снапшота.
// Один проход: радиус (квадрат расстояния, без sqrt), команда, флаги
// alive/dormant/illusion/clone/hero. visible и битсеты модификаторов в SoA
// колонках отсутствуют — они остаются вторым Where-проходом по малому
// кандидатному множеству (см. dota::simd::SnapshotFilterRows).
struct FilterSpec {
  static constexpr uint8_t kTeamAny = 0;
  static constexpr uint8_t kTeamEqual = 1;
  static constexpr uint8_t kTeamNotEqual = 2;

  bool has_radius = false;
  float center_x = 0.0f;
  float center_y = 0.0f;
  float radius = 0.0f;
  uint8_t team_mode = kTeamAny;
  uint8_t team = 0;
  // SAM-124: EnemiesOf скалярно отбрасывает и TeamNum::None, а голый
  // kTeamNotEqual — нет; флаг держит fused-путь бит-в-бит со скаляром.
  bool exclude_none_team = false;
  uint32_t required_flags = 0u;
  uint32_t forbidden_flags = 0u;
};

static_assert(std::is_trivially_copyable_v<FilterSpec>,
              "dota::FilterSpec must stay POD for the host verb");
static_assert(sizeof(FilterSpec) <= 32, "dota::FilterSpec must stay tiny");

struct FlightRecordEntry {
  uint32_t tick = 0;
  float game_time = 0.0f;
  uint8_t category = 0;
  uint8_t channel_mask = 0;
  uint16_t priority = 0;
  uint32_t tag_hash = 0;
  Handle actor{};
  Vec3 pos{};
  // SAM-208 (plan_v3 A-19): цепочка «событие → решение → ордер».
  // 0 = вне цепочки (старые записи); ненулевой id связывает записи одного
  // решения. Поле в конце: смещения старых полей не меняются, старые плагины
  // отсекаются бампом версии таблицы (abi_autogen).
  uint64_t chain_id = 0;
};

// Provenance bits for PlayerEconomyAbi::valid_mask. A bit is set only when the
// matching value was read from a resolved schema field on this tick (or derived
// from such values, for GpmXpm/BuybackReady). A zeroed field without its bit
// means "unknown in this build", never "the value is zero".
enum class EconomyValid : uint32_t {
  None = 0,
  TeamData = 1u << 0,     // C_DOTA_PlayerResource::m_vecPlayerTeamData record
  Gold = 1u << 1,         // reliable + unreliable (>0 sales means it resolved)
  NetWorth = 1u << 2,     // DataTeamPlayer_t::m_iNetWorth
  Farm = 1u << 3,         // DataTeamPlayer_t last hits / denies
  Earned = 1u << 4,       // DataTeamPlayer_t total earned gold / XP
  GpmXpm = 1u << 5,       // derived from Earned + DOTATime (never synthetic)
  BuybackCost = 1u << 6,  // a real buyback cost field resolved
  BuybackReady = 1u << 7, // cooldown elapsed and total gold covers the cost
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr bool HasEconomyValid(uint32_t mask,
                                      EconomyValid bit) noexcept {
  return (mask & static_cast<uint32_t>(bit)) != 0u;
}

constexpr EconomyValid operator|(EconomyValid a, EconomyValid b) noexcept {
  return static_cast<EconomyValid>(static_cast<uint32_t>(a) |
                                   static_cast<uint32_t>(b));
}

// Widens a provenance-bit set for assignment into PlayerEconomyAbi::valid_mask.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint32_t Mask(EconomyValid bits) noexcept {
  return static_cast<uint32_t>(bits);
}

struct PlayerEconomyAbi {
  int32_t player_id = -1;
  Enum::TeamNum team = Enum::TeamNum::None;
  Handle hero{};
  int32_t reliable_gold = 0;
  int32_t unreliable_gold = 0;
  int32_t total_gold = 0;
  int32_t net_worth = 0;
  int32_t last_hits = 0;
  int32_t denies = 0;
  int32_t kills = 0;
  int32_t deaths = 0;
  int32_t assists = 0;
  int32_t buyback_cost = 0;
  float buyback_cooldown = 0.0f;
  bool can_buyback = false;
  float gpm = 0.0f;
  float xpm = 0.0f;

  // --- Extended scoreboard block (API 0x000D+) ---
  // Bits come from EconomyValid. See valid_mask semantics above.
  uint32_t valid_mask = 0;
  int32_t level = 0;
  int32_t streak = 0;
  int32_t respawn_seconds = 0;
  int32_t total_earned_gold = 0;
  int32_t total_earned_xp = 0;
  float hero_damage = 0.0f;
  float tower_damage = 0.0f;
};

// Read mask bits for TeamStatsAbi::read_mask.
enum class TeamStatField : uint8_t {
  None = 0,
  Score = 1u << 0,         // C_Team::m_iScore
  HeroKills = 1u << 1,     // C_DOTATeam::m_iHeroKills
  TowerKills = 1u << 2,    // C_DOTATeam::m_iTowerKills
  BarracksKills = 1u << 3, // C_DOTATeam::m_iBarracksKills
  Name = 1u << 4,          // C_Team::m_szTeamname (non-empty)
};

constexpr TeamStatField operator|(TeamStatField a, TeamStatField b) noexcept {
  return static_cast<TeamStatField>(static_cast<uint8_t>(a) |
                                    static_cast<uint8_t>(b));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint8_t Mask(TeamStatField bits) noexcept {
  return static_cast<uint8_t>(bits);
}

// Live C_DOTATeam/C_Team scoreboard. `valid` is true ONLY when the host
// resolved the team entity and every numeric field was read from a resolved
// schema offset on this tick; otherwise all numbers stay zero and read_mask
// reports which fields (if any) did resolve. Never a summed approximation.
struct TeamStatsAbi {
  Enum::TeamNum team = Enum::TeamNum::None;
  Handle team_entity{};
  bool valid = false;
  uint8_t read_mask = 0;
  int32_t score = 0;
  int32_t hero_kills = 0;
  int32_t tower_kills = 0;
  int32_t barracks_kills = 0;
  Hash32 name_hash = 0;
};

// One row of the live entity class census. Filled from the identity-stream
// walk that already resolves CEntityIdentity -> schema class info, so the
// census adds no extra scan and no string-table sweep.
struct ClassCensusEntryAbi {
  Hash32 class_hash = 0;
  uint32_t count = 0;
  uint8_t sample_count = 0;
  uint8_t reserved0 = 0;
  uint16_t reserved1 = 0;
  Handle samples[4]{};
};

// Aggregate census counters for the current tick. `distinct_classes` is the
// full number of distinct class hashes seen; `dropped_classes` is the number
// that did not fit the host's bounded table (0 in any normal match).
struct WorldCensusAbi {
  uint32_t live_entities = 0;
  uint32_t distinct_classes = 0;
  uint32_t unclassified_entities = 0;
  uint32_t dropped_classes = 0;
  uint32_t class_cache_hits = 0;
  uint32_t class_cache_misses = 0;
};

// Per-tick provenance counters for the live economy/team readers. Every field
// counts records or field reads for THIS tick; zero means the source was
// absent (no match, no entity, schema field missing), never "value is zero".
struct EconomyDiagnosticsAbi {
  uint32_t player_team_data_records = 0;
  uint32_t player_data_records = 0;
  uint32_t data_team_records = 0;
  uint32_t data_team_joined = 0;
  uint32_t data_team_unjoined = 0;
  uint32_t data_team_steamid_missing = 0;
  uint32_t team_entities = 0;
  uint32_t team_entities_attributed = 0;
  uint32_t team_entities_unverified = 0;
  uint32_t economy_records = 0;
  uint32_t unverified_field_reads = 0;
  uint32_t unresolved_schema_offsets = 0;
};

// Per-player identity resolved by the host (Player_GetPlayerInfo).
// `has_identity == false` means only the team (and hero, via
// PlayerEconomyAbi) is known: name_hash/xuid/userid are never synthesized.
// `xuid` is the SteamID64 from the controller/PlayerResource record;
// `userid` is the engine connection slot and is -1 when no verified source
// exists (there is none in the current host build).
struct PlayerInfoAbi {
  int32_t player_id = -1;
  Enum::TeamNum team = Enum::TeamNum::None;
  Hash32 name_hash = 0;
  uint64_t xuid = 0;
  int32_t userid = -1;
  bool is_bot = false;
  bool is_hltv = false;
  bool has_identity = false;
};

struct TreeInfoAbi {
  Handle id{};
  uint32_t tree_id = 0;
  Vec3 pos{};
  bool is_alive = true;
  bool is_temp = false;
};

struct RuneInfoAbi {
  Handle id{};
  Enum::RuneType type = Enum::RuneType::Invalid;
  Vec3 pos{};
  float spawn_time = 0.0f;
};

struct PhysicalItemInfoAbi {
  Handle id{};
  Handle item_handle{};
  Hash32 item_id_hash = 0;
  Vec3 pos{};
  float spawn_time = 0.0f;
};

struct ThinkerInfoAbi {
  Handle id{};
  Handle caster{};
  Handle ability{};
  Hash32 modifier_hash = 0;
  Vec3 pos{};
  float radius = 0.0f;
  float create_time = 0.0f;
  float expire_time = 0.0f;
};

struct WardInfoAbi {
  Handle id{};
  Handle owner{};
  Enum::TeamNum team = Enum::TeamNum::None;
  Vec3 pos{};
  bool is_sentry = false;
  float vision_range = 0.0f;
  float spawn_time = 0.0f;
  float expire_time = 0.0f;
};

struct TrackingProjectileAbi {
  Handle source{};
  Handle target{};
  Handle ability{};
  Vec3 pos{};
  Vec3 target_pos{};
  float speed = 0.0f;
  bool dodgeable = true;
  bool is_attack = false;
  uint32_t handle_id = 0;
};

struct AttackEventAbi {
  Handle source{};
  Handle target{};
  Vec3 source_pos{};
  Vec3 target_pos{};
  float start_time = 0.0f;
  float attack_point = 0.0f;
  float impact_time = 0.0f;
  float damage = 0.0f;
  bool is_ranged = false;
  bool is_crit = false;
};

struct CameraStateAbi {
  Vec3 pos{};
  QAngle angles{};
  float distance = 1200.0f;
  float fov = 60.0f;
};

struct RayCastResultAbi {
  bool hit = false;
  float fraction = 1.0f;
  Vec3 end_pos{};
  Vec3 normal{};
  Handle entity{};
};

struct SoundEventAbi {
  Hash32 sound_hash = 0;
  Handle source{};
  Vec3 pos{};
  float volume = 1.0f;
  float game_time = 0.0f;
  uint32_t guid = 0;
};

struct GameStateChangeAbi {
  Enum::GameState old_state = Enum::GameState::Init;
  Enum::GameState new_state = Enum::GameState::Init;
  float game_time = 0.0f;
};

struct LastSeenInfoAbi {
  Handle hero{};
  Vec3 last_pos{};
  Vec3 last_velocity{};
  float last_seen_game_time = 0.0f;
  float fow_duration = 0.0f;
  float max_reach_radius = 0.0f;
  float last_hp = 0.0f;
  float last_mana = 0.0f;
  bool is_in_fow = false;
  bool is_valid = false;
};

struct TrackedParticleAbi {
  int32_t index = -1;
  Hash32 name_hash = 0;
  Handle entity{};
  Handle modifier_entity{};
  Enum::ParticleAttachment attach_type = Enum::ParticleAttachment::AbsOrigin;
  std::array<Vec3, 16> cp{};
  uint16_t cp_mask = 0;
  float create_time = 0.0f;
  bool active = false;
};

struct UnitAnimationStateAbi {
  Handle unit{};
  Enum::GameActivity activity = Enum::GameActivity::Idle;
  int32_t sequence_variant = 0;
  float playback_rate = 1.0f;
  float cast_point = 0.0f;
  float start_time = 0.0f;
  float duration = 0.0f;
  Hash32 sequence_hash = 0;
  bool is_active = false;
};

struct EntityHurtEventAbi {
  Handle source{};
  Handle target{};
  Handle ability{};
  float damage = 0.0f;
  float game_time = 0.0f;
};

// SAM-31: attributed damage event from the `entity_hurt` game event.
// attacker/victim/inflictor are resolved from entindex_attacker /
// entindex_killed / entindex_inflictor; an absent or stale index stays an
// empty Handle (world damage has no attacker, plain attacks no inflictor).
struct DamageEventAbi {
  Handle attacker{};
  Handle victim{};
  Handle inflictor{};
  float damage = 0.0f;
  uint32_t damage_bits = 0; // entity_hurt damagebits bitmask
  float game_time = 0.0f;
};

static_assert(std::is_trivially_copyable_v<DamageEventAbi>);
static_assert(sizeof(DamageEventAbi) == 40);
static_assert(alignof(DamageEventAbi) == 8);

struct EntityKilledEventAbi {
  Handle source{};
  Handle target{};
  Handle ability{};
  float game_time = 0.0f;
};

struct KeyEventAbi {
  Enum::KeyCode key = Enum::KeyCode::None;
  Enum::KeyEvent event = Enum::KeyEvent::KeyDown;
};

// Доменная структура колбэка OnKeyEvent (§4.1, SAM-63): автор получает
// домен, Abi-транспорт остаётся только на границе AutoWire (legacy-ветка,
// гейт G11).
struct KeyEvent {
  Enum::KeyCode key = Enum::KeyCode::None;
  Enum::KeyEvent event = Enum::KeyEvent::KeyDown;
};

struct TaggedOrderAbi {
  OrderEvent order{};
  Hash32 tag_hash = 0;
  int32_t priority = 85;
  uint32_t ttl_ms = 250;
  float dedup_window_sec = 0.05f;
  bool force_minimap = false;
};

struct CampBoxInfoAbi {
  uint32_t id = 0;
  uint8_t tier = 0;
  Vec3 center{};
  Vec3 box_min{};
  Vec3 box_max{};
  int32_t known_stacks = 0;
  bool is_known_clear = false;
};

struct LaneWaveInfoAbi {
  uint32_t wave_id = 0;
  Enum::LaneId lane = Enum::LaneId::Unknown;
  Enum::TeamNum team = Enum::TeamNum::None;
  Vec3 centroid{};
  Vec3 velocity{};
  Vec3 mirrored_enemy_pos{};
  uint32_t creep_count = 0;
  float total_hp = 0.0f;
  float progress_0_to_1 = 0.0f;
};

struct LaneClashPredictionAbi {
  Enum::LaneId lane = Enum::LaneId::Unknown;
  Vec3 clash_pos{};
  float eta_seconds = 0.0f;
  float progress_0_to_1 = 0.5f;
  bool is_valid = false;
};

struct PlayerNeutralInfoAbi {
  int32_t player_id = -1;
  std::array<Hash32, 5> selected_trinkets{};
  std::array<Hash32, 5> selected_enhancements{};
  std::array<Hash32, 4> current_tier_choices{};
  uint8_t highest_unlocked_tier = 0;
};

// Network channel snapshot (Net_GetChannelStats).
// `valid == false` means the host has no callable channel source; every other
// field is then zero and must not be interpreted as a measurement.
struct NetChannelStatsAbi {
  float avg_latency_ms = 0.0f;
  float stddev_latency_ms = 0.0f;
  float avg_loss = 0.0f;
  float time_connected_s = 0.0f;
  bool overflowed = false;
  bool timing_out = false;
  bool valid = false;
};

enum class ThemeSlot : uint8_t {
  Background = 0,
  Text,
  Accent,
  Danger,
  Ok,
  Muted,
  Count = 8,
};

struct DormantEvent {
  Handle unit{};
  bool dormant = false;
};

struct GestureEvent {
  Handle unit{};
  int32_t activity = 0;
  float playback_rate = 1.0f;
};

struct ChatLineEvent {
  Hash32 channel = 0;
  Handle sender{};
  char text[96]{};
};

struct OverheadEvent {
  Handle unit{};
  Hash32 alert = 0;
  int32_t value = 0;
};

struct TextInputEvent {
  uint32_t codepoint = 0;
  uint16_t vk = 0;
};

struct GameEventAbi {
  Hash32 name = 0;
  Handle entity{};
  int32_t n = 0;
  float f = 0.0f;
};

// Typed game-event payload (GameEventExAbi): up to kMaxGameEventValues
// key/value pairs. Covers the largest known event (dota_combatlog, 19 keys)
// with headroom; see sdk/include/dota/generated/game_events.gen.hpp and
// host/include/generated/game_events.gen.hpp (276 events / 481 keys).
// Layout rules: String carries the FNV-1a Hash32 of the text in `i` (never a
// pointer); Bool/Byte/Short/Long/Player carry their value in `i`; Float
// carries its value in `f`; UInt64 is transported as static_cast<int64_t>.
inline constexpr uint8_t kMaxGameEventValues = 24;
// Capacity of the host Ex ring (newest events kept; see
// host::FeedPushGameEx). Shared so plugin-side traversal buffers match it.
inline constexpr size_t kGameEventExRingCap = 64;

struct GameEventValueAbi {
  uint32_t key_hash = 0; // FNV-1a of the key name (GameEventKey code)
  uint8_t type = 0;      // dota::game_events::GameEventKeyType code
  uint8_t _pad0[3]{};
  int64_t i = 0;
  float f = 0.0f;
};

struct GameEventExAbi {
  Hash32 name = 0; // FNV-1a of the event name (GameEventId code)
  Handle entity{};
  uint8_t value_count = 0; // clamped to kMaxGameEventValues by the host
  uint8_t _pad0[7]{};
  GameEventValueAbi values[kMaxGameEventValues]{};
};

static_assert(std::is_trivially_copyable_v<GameEventValueAbi>);
static_assert(std::is_trivially_copyable_v<GameEventExAbi>);
static_assert(std::is_trivially_copyable_v<GameEventAbi>);
static_assert(sizeof(GameEventValueAbi) == 24);
static_assert(alignof(GameEventValueAbi) == 8);
static_assert(offsetof(GameEventValueAbi, key_hash) == 0);
static_assert(offsetof(GameEventValueAbi, type) == 4);
static_assert(offsetof(GameEventValueAbi, i) == 8);
static_assert(offsetof(GameEventValueAbi, f) == 16);
static_assert(sizeof(GameEventExAbi) ==
              24 + kMaxGameEventValues * sizeof(GameEventValueAbi));
static_assert(offsetof(GameEventExAbi, name) == 0);
static_assert(offsetof(GameEventExAbi, entity) == 8);
static_assert(offsetof(GameEventExAbi, value_count) == 16);
static_assert(offsetof(GameEventExAbi, values) == 24);

using Enum::AttachmentId;
using Enum::ConVarId;
using Enum::DispellableType;
using Enum::DormancyType;
using Enum::DrawFlags;
using Enum::DrunkenBrawlerState;
using Enum::GameMode;
using Enum::ImmunityType;
// NB: no `using Enum::KeyEvent` — `dota::KeyEvent` is the domain callback
// struct above (SAM-63); the enumerators stay qualified as `Enum::KeyEvent`.
using Enum::PanelId;
using Enum::PingType;
using Enum::PlayerOrderIssuer;
using Enum::SaveKind;
using Enum::TargetFlags;
using Enum::TargetTeam;
using Enum::TargetType;
using Enum::UIState;
using Enum::UnitTypeFlags;

} // namespace dota

// Expose geometry/color/handle primitives in ::sdk so internal-sdk shares exact
// ABI layout
namespace sdk {
using ::dota::CHandle;
using ::dota::Color;
using ::dota::QAngle;
using ::dota::Quaternion;
using ::dota::Rect;
using ::dota::ScreenPoint;
using ::dota::Vec2;
using ::dota::Vec3;
using ::dota::Vec4;
using ::dota::ViewMatrix;
} // namespace sdk
