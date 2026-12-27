#pragma once

// Immediate-mode overlay types for the Ui_* ABI (dota::ui facade).
// POD / trivially copyable only: safe to cross the host/plugin boundary in
// both Direct .dll and CRT-free COFF .obj modules. No exceptions, no RTTI,
// no CRT STL containers.

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace dota {

using UiId = uint64_t;

enum class UiWindowFlags : uint32_t {
  None = 0,
  NoTitleBar = 1u << 0,
  NoResize = 1u << 1,
  NoMove = 1u << 2,
  AutoResize = 1u << 3,
  NoBackground = 1u << 4,
  MenuBar = 1u << 5,
};

constexpr UiWindowFlags operator|(UiWindowFlags a, UiWindowFlags b) noexcept {
  using U = std::underlying_type_t<UiWindowFlags>;
  return static_cast<UiWindowFlags>(static_cast<U>(a) | static_cast<U>(b));
}

constexpr UiWindowFlags &operator|=(UiWindowFlags &a,
                                    UiWindowFlags b) noexcept {
  a = a | b;
  return a;
}

constexpr UiWindowFlags operator&(UiWindowFlags a, UiWindowFlags b) noexcept {
  using U = std::underlying_type_t<UiWindowFlags>;
  return static_cast<UiWindowFlags>(static_cast<U>(a) & static_cast<U>(b));
}

constexpr UiWindowFlags &operator&=(UiWindowFlags &a,
                                    UiWindowFlags b) noexcept {
  a = a & b;
  return a;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool HasUiWindowFlag(UiWindowFlags value,
                               UiWindowFlags flag) noexcept {
  using U = std::underlying_type_t<UiWindowFlags>;
  return (static_cast<U>(value) & static_cast<U>(flag)) != 0;
}

enum class UiStyleVar : uint8_t {
  Alpha = 0,
  WindowRounding,
  FrameRounding,
  ItemSpacingX,
  ItemSpacingY,
  IndentSpacing,
};

enum class UiStyleColor : uint8_t {
  Text = 0,
  WindowBg,
  FrameBg,
  FrameBgHovered,
  FrameBgActive,
  Button,
  Accent,
  Border,
};

enum class UiNotifyLevel : uint8_t {
  Info = 0,
  Ok = 1,
  Warn = 2,
  Error = 3,
};

struct UiResponse {
  bool changed = false;
  bool pressed = false;
  bool hovered = false;
  bool active = false;

  constexpr bool operator==(const UiResponse &) const noexcept = default;
};

enum class UiTableFlags : uint32_t {
  None = 0,
  RowBg = 1u << 0,
  Borders = 1u << 1,
  Resizable = 1u << 2,
};

constexpr UiTableFlags operator|(UiTableFlags a, UiTableFlags b) noexcept {
  using U = std::underlying_type_t<UiTableFlags>;
  return static_cast<UiTableFlags>(static_cast<U>(a) | static_cast<U>(b));
}

constexpr UiTableFlags &operator|=(UiTableFlags &a, UiTableFlags b) noexcept {
  a = a | b;
  return a;
}

constexpr UiTableFlags operator&(UiTableFlags a, UiTableFlags b) noexcept {
  using U = std::underlying_type_t<UiTableFlags>;
  return static_cast<UiTableFlags>(static_cast<U>(a) & static_cast<U>(b));
}

constexpr UiTableFlags &operator&=(UiTableFlags &a, UiTableFlags b) noexcept {
  a = a & b;
  return a;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool HasUiTableFlag(UiTableFlags value, UiTableFlags flag) noexcept {
  using U = std::underlying_type_t<UiTableFlags>;
  return (static_cast<U>(value) & static_cast<U>(flag)) != 0;
}

static_assert(std::is_trivially_copyable_v<UiResponse>);
static_assert(std::is_trivially_copyable_v<UiWindowFlags>);
static_assert(std::is_trivially_copyable_v<UiStyleVar>);
static_assert(std::is_trivially_copyable_v<UiStyleColor>);
static_assert(std::is_trivially_copyable_v<UiTableFlags>);
static_assert(std::is_trivially_copyable_v<UiNotifyLevel>);
static_assert(sizeof(UiResponse) == 4);

} // namespace dota
