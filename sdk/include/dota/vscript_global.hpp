#pragma once

// Header-only equivalents for the safe client-VM Global slice.
//
// The Lua VM also registers server-authoritative commands (spawn, entity I/O,
// sound emits, precache, remove, and similar). Those are deliberately absent:
// this facade never turns a client registration into simulation authority.
// Functions that need live engine state use existing CoreApiTable or Schema
// rows only; no RVA, vtable slot, mutable static, CRT allocation, exception,
// RTTI, or user macro is introduced here.

#include "dota/entities.hpp"
#include "dota/services.hpp"
#include "fn/strbuf.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace dota::vscript {

namespace detail {

inline constexpr float kDegreesToRadians = 0.01745329251994329577f;
inline constexpr float kRadiansToDegrees = 57.29577951308232088f;
inline constexpr float kGeometryEpsilon = 1.0e-6f;

inline float Clamp01(float value) noexcept {
  return value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
}

inline float SmoothStep01(float value) noexcept {
  const float t = Clamp01(value);
  return t * t * (3.0f - 2.0f * t);
}

// COFF's external whitelist intentionally has no expf/logf. These bounded
// range-reduced series keep ExponentialDecay header-only and allocation-free.
inline float NaturalLog(float value) noexcept {
  if (!(value == value))
    return std::numeric_limits<float>::quiet_NaN();
  if (value == 0.0f)
    return -std::numeric_limits<float>::infinity();
  if (value < 0.0f)
    return std::numeric_limits<float>::quiet_NaN();
  if (!(value < std::numeric_limits<float>::infinity()))
    return std::numeric_limits<float>::infinity();
  int32_t exponent = 0;
  while (value >= 2.0f) {
    value *= 0.5f;
    ++exponent;
  }
  while (value < 1.0f) {
    value *= 2.0f;
    --exponent;
  }
  const float y = (value - 1.0f) / (value + 1.0f);
  const float y_sqr = y * y;
  float term = y;
  float sum = y;
  for (int32_t i = 1; i < 16; ++i) {
    term *= y_sqr;
    sum += term / static_cast<float>(2 * i + 1);
  }
  constexpr float kLn2 = 0.69314718055994530942f;
  return static_cast<float>(exponent) * kLn2 + 2.0f * sum;
}

inline float NaturalExp(float value) noexcept {
  if (!(value == value))
    return std::numeric_limits<float>::quiet_NaN();
  if (value >= 88.722839f)
    return std::numeric_limits<float>::infinity();
  if (value <= -87.336545f)
    return 0.0f;
  constexpr float kLn2 = 0.69314718055994530942f;
  const float scaled = value / kLn2;
  const int32_t exponent =
      static_cast<int32_t>(scaled >= 0.0f ? scaled + 0.5f : scaled - 0.5f);
  const float reduced = value - static_cast<float>(exponent) * kLn2;
  float term = 1.0f;
  float sum = 1.0f;
  for (int32_t i = 1; i < 18; ++i) {
    term *= reduced / static_cast<float>(i);
    sum += term;
  }
  for (int32_t i = 0; i < exponent; ++i)
    sum *= 2.0f;
  for (int32_t i = exponent; i < 0; ++i)
    sum *= 0.5f;
  return sum;
}

inline Quaternion QuaternionFromAngles(QAngle angles) noexcept {
  const float p = angles.pitch * 0.5f * kDegreesToRadians;
  const float y = angles.yaw * 0.5f * kDegreesToRadians;
  const float r = angles.roll * 0.5f * kDegreesToRadians;
  const float sp = std::sin(p), cp = std::cos(p);
  const float sy = std::sin(y), cy = std::cos(y);
  const float sr = std::sin(r), cr = std::cos(r);
  return {sr * cp * cy - cr * sp * sy, cr * sp * cy + sr * cp * sy,
          cr * cp * sy - sr * sp * cy, cr * cp * cy + sr * sp * sy};
}

inline QAngle QuaternionToAngles(const Quaternion &q) noexcept {
  // Source-style basis matrix: forward is the transformed +Z axis.
  const float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
  const float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
  const float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;
  const float m00 = 1.0f - 2.0f * (yy + zz);
  const float m02 = 2.0f * (xz + wy);
  const float m10 = 2.0f * (xy + wz);
  const float m11 = 1.0f - 2.0f * (xx + zz);
  const float m20 = 2.0f * (xz - wy);
  const float m21 = 2.0f * (yz + wx);
  const float m22 = 1.0f - 2.0f * (xx + yy);
  const float horizontal = std::hypot(m00, m10);
  if (horizontal <= kGeometryEpsilon) {
    return {m20 > 0.0f ? 90.0f : -90.0f, 0.0f,
            std::atan2(-m02, m22) * kRadiansToDegrees};
  }
  return {std::atan2(m20, horizontal) * kRadiansToDegrees,
          std::atan2(m10, m00) * kRadiansToDegrees,
          std::atan2(m21, m11) * kRadiansToDegrees};
}

inline Vec3 RotateVector(const Quaternion &q, Vec3 value) noexcept {
  const Vec3 axis{q.x, q.y, q.z};
  const Vec3 cross = axis.Cross(value);
  return value + cross * (2.0f * q.w) + axis.Cross(cross) * 2.0f;
}

inline Quaternion RotationBetween(QAngle from, QAngle to) noexcept {
  const Quaternion q_from = QuaternionFromAngles(from);
  const Quaternion q_to = QuaternionFromAngles(to);
  const float norm_sqr = q_from.x * q_from.x + q_from.y * q_from.y +
                         q_from.z * q_from.z + q_from.w * q_from.w;
  const Quaternion inverse =
      norm_sqr > kGeometryEpsilon
          ? Quaternion{-q_from.x / norm_sqr, -q_from.y / norm_sqr,
                       -q_from.z / norm_sqr, q_from.w / norm_sqr}
          : Quaternion{};
  return (q_to * inverse).Normalized();
}

inline Color DebugColor(int32_t r, int32_t g, int32_t b, int32_t a) noexcept {
  const auto byte = [](int32_t value) constexpr noexcept -> uint8_t {
    return static_cast<uint8_t>(value < 0 ? 0 : (value > 255 ? 255 : value));
  };
  return {byte(r), byte(g), byte(b), byte(a)};
}

inline void DebugBoxEdges(const std::array<Vec3, 8> &corners,
                          Color color) noexcept {
  constexpr int kEdges[12][2] = {{0, 1}, {0, 2}, {0, 4}, {1, 3},
                                 {1, 5}, {2, 3}, {2, 6}, {3, 7},
                                 {4, 5}, {4, 6}, {5, 7}, {6, 7}};
  for (const auto &edge : kEdges)
    Render::Line3D(corners[edge[0]], corners[edge[1]], color);
}

struct Obb {
  Vec3 center{};
  Vec3 half_extent{};
  Quaternion orientation{};
};

inline bool ReadObb(CEntity entity, Obb &out) noexcept {
  if (!entity.IsValid())
    return false;
  const auto center =
      entity.TryRead<schema::FieldId::m_vPrecomputedOBBOrigin>();
  const auto extent =
      entity.TryRead<schema::FieldId::m_vPrecomputedOBBExtent>();
  const auto angles =
      entity.TryRead<schema::FieldId::m_vPrecomputedOBBAngles>();
  if (!center.has_value() || !extent.has_value() || !angles.has_value())
    return false;
  if (extent->x < 0.0f || extent->y < 0.0f || extent->z < 0.0f)
    return false;
  out.center = Vec3{*center};
  out.half_extent = Vec3{*extent};
  out.orientation = QuaternionFromAngles(*angles);
  return true;
}

inline std::array<Vec3, 3> ObbAxes(const Obb &box) noexcept {
  const Quaternion q = box.orientation;
  return {RotateVector(q, Vec3{1.0f, 0.0f, 0.0f}),
          RotateVector(q, Vec3{0.0f, 1.0f, 0.0f}),
          RotateVector(q, Vec3{0.0f, 0.0f, 1.0f})};
}

inline std::array<Vec3, 8> ObbCorners(const Obb &box) noexcept {
  const auto axes = ObbAxes(box);
  std::array<Vec3, 8> corners{};
  for (size_t i = 0; i < corners.size(); ++i) {
    const float sx = (i & 1u) != 0 ? 1.0f : -1.0f;
    const float sy = (i & 2u) != 0 ? 1.0f : -1.0f;
    const float sz = (i & 4u) != 0 ? 1.0f : -1.0f;
    corners[i] = box.center + axes[0] * (sx * box.half_extent.x) +
                 axes[1] * (sy * box.half_extent.y) +
                 axes[2] * (sz * box.half_extent.z);
  }
  return corners;
}

inline float PointObbDistanceSqr(Vec3 point, const Obb &box) noexcept {
  const Quaternion inverse = box.orientation.Conjugated().Normalized();
  const Vec3 local = RotateVector(inverse, point - box.center);
  const float dx = std::max(std::fabs(local.x) - box.half_extent.x, 0.0f);
  const float dy = std::max(std::fabs(local.y) - box.half_extent.y, 0.0f);
  const float dz = std::max(std::fabs(local.z) - box.half_extent.z, 0.0f);
  return dx * dx + dy * dy + dz * dz;
}

inline bool ObbSeparatedOnAxis(Vec3 axis, const Obb &a, const Obb &b) noexcept {
  const float axis_len_sqr = axis.length_sqr();
  if (axis_len_sqr <= kGeometryEpsilon)
    return false;
  const auto a_axes = ObbAxes(a);
  const auto b_axes = ObbAxes(b);
  const float a_radius = a.half_extent.x * std::fabs(axis.Dot(a_axes[0])) +
                         a.half_extent.y * std::fabs(axis.Dot(a_axes[1])) +
                         a.half_extent.z * std::fabs(axis.Dot(a_axes[2]));
  const float b_radius = b.half_extent.x * std::fabs(axis.Dot(b_axes[0])) +
                         b.half_extent.y * std::fabs(axis.Dot(b_axes[1])) +
                         b.half_extent.z * std::fabs(axis.Dot(b_axes[2]));
  return std::fabs((b.center - a.center).Dot(axis)) >
         a_radius + b_radius + kGeometryEpsilon;
}

inline float SegmentDistanceSqr(Vec3 p1, Vec3 q1, Vec3 p2, Vec3 q2) noexcept {
  const Vec3 d1 = q1 - p1;
  const Vec3 d2 = q2 - p2;
  const Vec3 r = p1 - p2;
  const float a = d1.length_sqr();
  const float e = d2.length_sqr();
  const float f = d2.Dot(r);
  if (a <= kGeometryEpsilon && e <= kGeometryEpsilon)
    return r.length_sqr();
  if (a <= kGeometryEpsilon) {
    const float t = Clamp01(f / e);
    return (p1 - (p2 + d2 * t)).length_sqr();
  }
  const float c = d1.Dot(r);
  if (e <= kGeometryEpsilon) {
    const float s = Clamp01(-c / a);
    return (p2 - (p1 + d1 * s)).length_sqr();
  }
  const float b = d1.Dot(d2);
  const float denominator = a * e - b * b;
  float s = denominator != 0.0f ? Clamp01((b * f - c * e) / denominator) : 0.0f;
  float t = (b * s + f) / e;
  if (t < 0.0f) {
    t = 0.0f;
    s = Clamp01(-c / a);
  } else if (t > 1.0f) {
    t = 1.0f;
    s = Clamp01((b - c) / a);
  }
  return (p1 + d1 * s - (p2 + d2 * t)).length_sqr();
}

inline float ObbDistanceSqr(const Obb &a, const Obb &b) noexcept {
  const auto a_axes = ObbAxes(a);
  const auto b_axes = ObbAxes(b);
  bool separated = false;
  for (const Vec3 &axis : a_axes)
    separated = separated || ObbSeparatedOnAxis(axis, a, b);
  for (const Vec3 &axis : b_axes)
    separated = separated || ObbSeparatedOnAxis(axis, a, b);
  for (const Vec3 &a_axis : a_axes)
    for (const Vec3 &b_axis : b_axes)
      separated = separated || ObbSeparatedOnAxis(a_axis.Cross(b_axis), a, b);
  if (!separated)
    return 0.0f;

  const auto a_corners = ObbCorners(a);
  const auto b_corners = ObbCorners(b);
  float best = std::numeric_limits<float>::infinity();
  for (const Vec3 &point : a_corners)
    best = std::min(best, PointObbDistanceSqr(point, b));
  for (const Vec3 &point : b_corners)
    best = std::min(best, PointObbDistanceSqr(point, a));

  constexpr int kEdges[12][2] = {{0, 1}, {0, 2}, {0, 4}, {1, 3},
                                 {1, 5}, {2, 3}, {2, 6}, {3, 7},
                                 {4, 5}, {4, 6}, {5, 7}, {6, 7}};
  for (const auto &a_edge : kEdges)
    for (const auto &b_edge : kEdges)
      best = std::min(
          best, SegmentDistanceSqr(a_corners[a_edge[0]], a_corners[a_edge[1]],
                                   b_corners[b_edge[0]], b_corners[b_edge[1]]));
  return best;
}

} // namespace detail

// ---- Pure math ------------------------------------------------------------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Quaternion AxisAngleToQuaternion(Vec3 axis, AngleDeg angle) noexcept {
  if (angle.degrees == 0.0f ||
      (axis.x == 0.0f && axis.y == 0.0f && axis.z == 0.0f))
    return {};
  const float half = angle.degrees * 0.5f * detail::kDegreesToRadians;
  const float scale = std::sin(half);
  // The VM helper assumes a normalized axis; it does not silently normalize
  // caller data. Zero axis is the documented identity fallback above.
  return {axis.x * scale, axis.y * scale, axis.z * scale, std::cos(half)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Quaternion AxisAngleToQuaternion(Vec3 axis,
                                        float angle_degrees) noexcept {
  return AxisAngleToQuaternion(axis, AngleDeg{angle_degrees});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Quaternion RotateQuaternionByAxisAngle(const Quaternion &orientation,
                                              Vec3 axis,
                                              AngleDeg angle) noexcept {
  return orientation * AxisAngleToQuaternion(axis, angle);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Quaternion RotateQuaternionByAxisAngle(const Quaternion &orientation,
                                              Vec3 axis,
                                              float angle_degrees) noexcept {
  return RotateQuaternionByAxisAngle(orientation, axis,
                                     AngleDeg{angle_degrees});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 SplineVectors(Vec3 from, Vec3 to, float t) noexcept {
  return from.Lerp(to, detail::SmoothStep01(t));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Quaternion SplineQuaternions(const Quaternion &from,
                                    const Quaternion &to, float t) noexcept {
  float factor = detail::SmoothStep01(t);
  if (from.Dot(to) < 0.0f)
    factor = -factor;
  return (to * factor + from * (1.0f - factor)).Normalized();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float ExponentialDecay(float value, float scale,
                              float exponent) noexcept {
  // Verified against the VM helper: exp(log(value) / scale * exponent).
  return detail::NaturalExp(detail::NaturalLog(value) / scale * exponent);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 RotatePosition(Vec3 position, QAngle angles, Vec3 pivot) noexcept {
  return pivot + detail::RotateVector(detail::QuaternionFromAngles(angles),
                                      position - pivot);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline QAngle RotateOrientation(QAngle orientation, QAngle rotation) noexcept {
  return detail::QuaternionToAngles(detail::QuaternionFromAngles(orientation) *
                                    detail::QuaternionFromAngles(rotation));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline QAngle RotationDelta(QAngle from, QAngle to) noexcept {
  return detail::QuaternionToAngles(detail::RotationBetween(from, to));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 RotationDeltaAsAngularVelocity(QAngle from, QAngle to) noexcept {
  const Quaternion delta = detail::RotationBetween(from, to);
  const float axis_len = std::hypot(delta.x, delta.y, delta.z);
  if (axis_len <= detail::kGeometryEpsilon)
    return {};
  const float w = std::fabs(delta.w) > 1.0f ? 1.0f : std::fabs(delta.w);
  float angle = 2.0f * std::acos(w) * detail::kRadiansToDegrees;
  if (delta.w < 0.0f)
    angle = -angle;
  return Vec3{delta.x / axis_len, delta.y / axis_len, delta.z / axis_len} *
         angle;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline QAngle VectorToAngles(Vec3 vector) noexcept {
  if (vector.x == 0.0f && vector.y == 0.0f)
    return {vector.z <= 0.0f ? 90.0f : 270.0f, 0.0f, 0.0f};
  const float horizontal = std::hypot(vector.x, vector.y);
  float pitch = std::atan2(vector.z, horizontal) * detail::kRadiansToDegrees;
  float yaw = std::atan2(vector.y, vector.x) * detail::kRadiansToDegrees;
  if (pitch < 0.0f)
    pitch += 360.0f;
  if (yaw < 0.0f)
    yaw += 360.0f;
  return {pitch, yaw, 0.0f};
}

// ---- Existing-schema / ABI-backed queries --------------------------------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CEntity EntIndexToHScript(int32_t index) noexcept {
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Entity_FromIndex)
    return {};
  return CEntity{::dota::detail::g_Api->Entity_FromIndex(index)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsValidEntity(CEntity entity) noexcept {
  if (!::dota::detail::g_Api || !::dota::detail::g_Api->Entity_FromIndex ||
      !::dota::detail::g_Api->Entity_GetIndex || !entity.IsValid())
    return false;
  const int32_t index = entity.Index();
  return index >= 0 &&
         ::dota::detail::g_Api->Entity_FromIndex(index).raw == entity.Id().raw;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_vecAbsVelocity (server)
// Since: —
inline Vec3 GetPhysVelocity(CEntity entity) noexcept {
  return entity.ReadField<Vec3>(schema::FieldId::m_vecAbsVelocity, Vec3{});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 CalcClosestPointOnEntityOBB(CEntity entity, Vec3 point) noexcept {
  detail::Obb box{};
  if (!detail::ReadObb(entity, box))
    return point;
  const Quaternion inverse = box.orientation.Conjugated().Normalized();
  const Vec3 local = detail::RotateVector(inverse, point - box.center);
  const Vec3 clamped{
      std::clamp(local.x, -box.half_extent.x, box.half_extent.x),
      std::clamp(local.y, -box.half_extent.y, box.half_extent.y),
      std::clamp(local.z, -box.half_extent.z, box.half_extent.z)};
  return box.center + detail::RotateVector(box.orientation, clamped);
}

// Unit: Distance (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Distance CalcDistanceBetweenEntityOBB(CEntity a, CEntity b) noexcept {
  detail::Obb box_a{}, box_b{};
  if (!detail::ReadObb(a, box_a) || !detail::ReadObb(b, box_b))
    return Distance{-1.0f};
  return Distance{std::sqrt(detail::ObbDistanceSqr(box_a, box_b))};
}

// ---- Client context -------------------------------------------------------

// This header is the CLIENT-VM slice. These are VM context facts, not queries
// into server state.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr bool IsClient() noexcept { return true; }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr bool IsServer() noexcept { return false; }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr bool IsDedicatedServer() noexcept { return false; }

// ---- Debug output / immediate-mode overlay facade ------------------------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PrintLinkedConsoleMessage(std::string_view message,
                                      std::string_view command) noexcept {
  fn::StrBuf<512> line{};
  line.Append(message);
  line.Append(" [");
  line.Append(command);
  line.Append("]");
  Log::Info(line.View());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DebugDrawBox(Vec3 origin, Vec3 mins, Vec3 maxs, int32_t r,
                         int32_t g, int32_t b, int32_t a,
                         Duration duration) noexcept {
  (void)duration; // Render_* is immediate-mode; callers own persistence.
  std::array<Vec3, 8> corners{};
  for (size_t i = 0; i < corners.size(); ++i) {
    corners[i] =
        origin + Vec3{(i & 1u) ? maxs.x : mins.x, (i & 2u) ? maxs.y : mins.y,
                      (i & 4u) ? maxs.z : mins.z};
  }
  detail::DebugBoxEdges(corners, detail::DebugColor(r, g, b, a));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DebugDrawBox(Vec3 origin, Vec3 mins, Vec3 maxs, int32_t r,
                         int32_t g, int32_t b, int32_t a,
                         float duration_seconds) noexcept {
  DebugDrawBox(origin, mins, maxs, r, g, b, a, Duration{duration_seconds});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DebugDrawBoxDirection(Vec3 center, Vec3 mins, Vec3 maxs,
                                  Vec3 forward, Vec3 rgb, float alpha,
                                  Duration duration) noexcept {
  (void)duration;
  const QAngle rotation = forward.length_sqr() > detail::kGeometryEpsilon
                              ? VectorToAngles(forward)
                              : QAngle{};
  const Color color = detail::DebugColor(static_cast<int32_t>(rgb.x * 255.0f),
                                         static_cast<int32_t>(rgb.y * 255.0f),
                                         static_cast<int32_t>(rgb.z * 255.0f),
                                         static_cast<int32_t>(alpha * 255.0f));
  std::array<Vec3, 8> corners{};
  for (size_t i = 0; i < corners.size(); ++i) {
    const Vec3 local{(i & 1u) ? maxs.x : mins.x, (i & 2u) ? maxs.y : mins.y,
                     (i & 4u) ? maxs.z : mins.z};
    corners[i] = RotatePosition(local, rotation, center);
  }
  detail::DebugBoxEdges(corners, color);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DebugDrawBoxDirection(Vec3 center, Vec3 mins, Vec3 maxs,
                                  Vec3 forward, Vec3 rgb, float alpha,
                                  float duration_seconds) noexcept {
  DebugDrawBoxDirection(center, mins, maxs, forward, rgb, alpha,
                        Duration{duration_seconds});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DebugDrawText(Vec3 origin, std::string_view text, bool view_check,
                          Duration duration) noexcept {
  (void)duration;
  const ScreenPoint screen = Render::WorldToScreen(origin);
  if (view_check && !screen.visible)
    return;
  Render::Text(0, 14.0f, text, screen.pos, Color{255, 255, 255, 255});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DebugDrawText(Vec3 origin, std::string_view text, bool view_check,
                          float duration_seconds) noexcept {
  DebugDrawText(origin, text, view_check, Duration{duration_seconds});
}

} // namespace dota::vscript
