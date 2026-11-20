#pragma once

// Immediate-mode overlay facade (namespace dota::ui) over the host Ui_* ABI.
//
// Plugins (.dll and CRT-free COFF .obj) include this header instead of
// imgui.h: every call below forwards through dota::detail::g_Api, so no
// ImGui symbol ever enters a plugin module. All functions are noexcept and
// safe to call outside an ImGui frame (host side turns them into no-ops).
//
// Pairing is RAII by default:
//
//   if (ui::Window win{"Panel"}) {
//     ui::Text("hello");
//   } // EndWindow runs automatically, even when Begin returned false.
//
// Manual pairing without RAII (discouraged, prefer the guards above):
//
//   if (dota::ui::BeginWindow("Raw")) {
//     auto end = fn::Defer([] noexcept { dota::ui::EndWindow(); });
//     dota::ui::Text("hello");
//   }

#include "dota/detail/abi_autogen.hpp"
#include "dota/types.hpp"
#include "dota/ui_types.hpp"
#include "dota/units.hpp"

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <span>
#include <string_view>

namespace dota::ui {

inline bool BeginWindow(std::string_view label, bool *p_open = nullptr,
                        UiWindowFlags flags = UiWindowFlags::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->Ui_BeginWindow)
    return false;
  return detail::g_Api->Ui_BeginWindow(label, p_open,
                                       static_cast<uint32_t>(flags));
}

inline void EndWindow() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndWindow)
    detail::g_Api->Ui_EndWindow();
}

inline bool BeginChild(std::string_view id, Vec2 size = {}) noexcept {
  if (!detail::g_Api || !detail::g_Api->Ui_BeginChild)
    return false;
  return detail::g_Api->Ui_BeginChild(id, size);
}

inline void EndChild() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndChild)
    detail::g_Api->Ui_EndChild();
}

inline bool TreeNode(std::string_view label) noexcept {
  return detail::g_Api && detail::g_Api->Ui_TreeNode
             ? detail::g_Api->Ui_TreeNode(label)
             : false;
}

inline void TreePop() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TreePop)
    detail::g_Api->Ui_TreePop();
}

inline bool CollapsingHeader(std::string_view label) noexcept {
  return detail::g_Api && detail::g_Api->Ui_CollapsingHeader
             ? detail::g_Api->Ui_CollapsingHeader(label)
             : false;
}

inline void Text(std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_Text)
    detail::g_Api->Ui_Text(text);
}

inline void TextColored(Color color, std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TextColored)
    detail::g_Api->Ui_TextColored(color, text);
}

inline void Separator() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_Separator)
    detail::g_Api->Ui_Separator();
}

inline void SameLine(float offset_x = 0.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_SameLine)
    detail::g_Api->Ui_SameLine(offset_x);
}

inline void NewLine() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_NewLine)
    detail::g_Api->Ui_NewLine();
}

inline void Spacing() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_Spacing)
    detail::g_Api->Ui_Spacing();
}

inline UiResponse Button(std::string_view label, Vec2 size = {}) noexcept {
  return detail::g_Api && detail::g_Api->Ui_Button
             ? detail::g_Api->Ui_Button(label, size)
             : UiResponse{};
}

inline UiResponse Checkbox(std::string_view label, bool *value) noexcept {
  return detail::g_Api && detail::g_Api->Ui_Checkbox
             ? detail::g_Api->Ui_Checkbox(label, value)
             : UiResponse{};
}

inline UiResponse Checkbox(std::string_view label, bool &value) noexcept {
  return Checkbox(label, &value);
}

inline UiResponse SliderInt(std::string_view label, int32_t *value,
                            int32_t min_v, int32_t max_v) noexcept {
  return detail::g_Api && detail::g_Api->Ui_SliderInt
             ? detail::g_Api->Ui_SliderInt(label, value, min_v, max_v)
             : UiResponse{};
}

inline UiResponse SliderInt(std::string_view label, int32_t &value,
                            int32_t min_v, int32_t max_v) noexcept {
  return SliderInt(label, &value, min_v, max_v);
}

inline UiResponse SliderFloat(std::string_view label, float *value, float min_v,
                              float max_v) noexcept {
  return detail::g_Api && detail::g_Api->Ui_SliderFloat
             ? detail::g_Api->Ui_SliderFloat(label, value, min_v, max_v)
             : UiResponse{};
}

inline UiResponse SliderFloat(std::string_view label, float &value, float min_v,
                              float max_v) noexcept {
  return SliderFloat(label, &value, min_v, max_v);
}

inline UiResponse SliderDistance(std::string_view label, Distance *value,
                                 Distance min_v, Distance max_v) noexcept {
  if (value == nullptr)
    return {};
  return SliderFloat(label, &value->units, min_v.units, max_v.units);
}

inline UiResponse SliderDistance(std::string_view label, Distance &value,
                                 Distance min_v, Distance max_v) noexcept {
  return SliderDistance(label, &value, min_v, max_v);
}

inline UiResponse Combo(std::string_view label, int32_t *current,
                        std::span<const std::string_view> items) noexcept {
  return detail::g_Api && detail::g_Api->Ui_Combo
             ? detail::g_Api->Ui_Combo(label, current, items)
             : UiResponse{};
}

inline UiResponse Combo(std::string_view label, int32_t &current,
                        std::span<const std::string_view> items) noexcept {
  return Combo(label, &current, items);
}

inline UiResponse
Combo(std::string_view label, int32_t &current,
      std::initializer_list<std::string_view> items) noexcept {
  return Combo(label, &current,
               std::span<const std::string_view>(items.begin(), items.size()));
}

inline UiResponse InputText(std::string_view label, char *out, size_t cap,
                            size_t *out_used = nullptr) noexcept {
  return detail::g_Api && detail::g_Api->Ui_InputText
             ? detail::g_Api->Ui_InputText(label, out, cap, out_used)
             : UiResponse{};
}

template <size_t N>
inline UiResponse InputText(std::string_view label, char (&out)[N],
                            size_t *out_used = nullptr) noexcept {
  return InputText(label, out, N, out_used);
}

inline UiResponse ColorEdit(std::string_view label, Color *color) noexcept {
  return detail::g_Api && detail::g_Api->Ui_ColorEdit
             ? detail::g_Api->Ui_ColorEdit(label, color)
             : UiResponse{};
}

inline UiResponse ColorEdit(std::string_view label, Color &color) noexcept {
  return ColorEdit(label, &color);
}

inline void ProgressBar(float fraction, Vec2 size = {}) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_ProgressBar)
    detail::g_Api->Ui_ProgressBar(fraction, size);
}

inline void PlotLines(std::string_view label,
                      std::span<const float> values) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PlotLines)
    detail::g_Api->Ui_PlotLines(label, values);
}

inline bool PushStyleVar(UiStyleVar kind, float value) noexcept {
  const auto k = static_cast<uint8_t>(kind);
  if (k > static_cast<uint8_t>(UiStyleVar::IndentSpacing))
    return false;
  if (!detail::g_Api || !detail::g_Api->Ui_PushStyleVar)
    return false;
  detail::g_Api->Ui_PushStyleVar(k, value);
  return true;
}

inline void PopStyleVar() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PopStyleVar)
    detail::g_Api->Ui_PopStyleVar();
}

inline bool PushStyleColor(UiStyleColor kind, Color color) noexcept {
  const auto k = static_cast<uint8_t>(kind);
  if (k > static_cast<uint8_t>(UiStyleColor::Border))
    return false;
  if (!detail::g_Api || !detail::g_Api->Ui_PushStyleColor)
    return false;
  detail::g_Api->Ui_PushStyleColor(k, color);
  return true;
}

inline void PopStyleColor() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PopStyleColor)
    detail::g_Api->Ui_PopStyleColor();
}

inline void SetNextWindowPos(Vec2 pos) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_SetNextWindowPos)
    detail::g_Api->Ui_SetNextWindowPos(pos);
}

inline void SetNextWindowSize(Vec2 size) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_SetNextWindowSize)
    detail::g_Api->Ui_SetNextWindowSize(size);
}

inline bool IsItemHovered() noexcept {
  return detail::g_Api && detail::g_Api->Ui_IsItemHovered
             ? detail::g_Api->Ui_IsItemHovered()
             : false;
}

inline bool IsItemClicked() noexcept {
  return detail::g_Api && detail::g_Api->Ui_IsItemClicked
             ? detail::g_Api->Ui_IsItemClicked()
             : false;
}

inline Rect GetItemRect() noexcept {
  return detail::g_Api && detail::g_Api->Ui_GetItemRect
             ? detail::g_Api->Ui_GetItemRect()
             : Rect{};
}

inline Vec2 GetCursorScreenPos() noexcept {
  return detail::g_Api && detail::g_Api->Ui_GetCursorScreenPos
             ? detail::g_Api->Ui_GetCursorScreenPos()
             : Vec2{};
}

inline bool WantCaptureMouse() noexcept {
  return detail::g_Api && detail::g_Api->Ui_WantCaptureMouse
             ? detail::g_Api->Ui_WantCaptureMouse()
             : false;
}

inline bool WantCaptureKeyboard() noexcept {
  return detail::g_Api && detail::g_Api->Ui_WantCaptureKeyboard
             ? detail::g_Api->Ui_WantCaptureKeyboard()
             : false;
}

inline void PushId(std::string_view id) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PushId)
    detail::g_Api->Ui_PushId(id);
}

inline void PopId() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PopId)
    detail::g_Api->Ui_PopId();
}

inline bool BeginTable(std::string_view label, int32_t columns,
                       UiTableFlags flags = UiTableFlags::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->Ui_BeginTable)
    return false;
  return detail::g_Api->Ui_BeginTable(label, columns,
                                      static_cast<uint32_t>(flags));
}

inline void EndTable() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndTable)
    detail::g_Api->Ui_EndTable();
}

inline void TableNextRow() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TableNextRow)
    detail::g_Api->Ui_TableNextRow();
}

inline void TableNextColumn() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TableNextColumn)
    detail::g_Api->Ui_TableNextColumn();
}

inline void TableSetupColumn(std::string_view label, uint32_t flags = 0,
                             float width = 0.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TableSetupColumn)
    detail::g_Api->Ui_TableSetupColumn(label, flags, width);
}

// RAII guards. Each guard pairs exactly one Begin/Push with its End/Pop,
// safe to construct outside a frame (host calls degrade to no-ops and the
// matching release skips ImGui the same way).

class Window {
public:
  Window(std::string_view label, bool *p_open = nullptr,
         UiWindowFlags flags = UiWindowFlags::None) noexcept
      : opened_(BeginWindow(label, p_open, flags)) {}

  ~Window() noexcept { EndWindow(); }

  Window(const Window &) = delete;
  Window &operator=(const Window &) = delete;

  explicit operator bool() const noexcept { return opened_; }
  bool IsOpen() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

class Child {
public:
  Child(std::string_view id, Vec2 size = {}) noexcept
      : begun_(BeginChild(id, size)) {}

  ~Child() noexcept {
    if (begun_)
      EndChild();
  }

  Child(const Child &) = delete;
  Child &operator=(const Child &) = delete;

  explicit operator bool() const noexcept { return begun_; }

private:
  bool begun_ = false;
};

class Tree {
public:
  explicit Tree(std::string_view label) noexcept : opened_(TreeNode(label)) {}

  ~Tree() noexcept {
    if (opened_)
      TreePop();
  }

  Tree(const Tree &) = delete;
  Tree &operator=(const Tree &) = delete;

  explicit operator bool() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

class StyleVar {
public:
  StyleVar(UiStyleVar kind, float value) noexcept
      : pushed_(PushStyleVar(kind, value)) {}

  ~StyleVar() noexcept {
    if (pushed_)
      PopStyleVar();
  }

  StyleVar(const StyleVar &) = delete;
  StyleVar &operator=(const StyleVar &) = delete;

private:
  bool pushed_ = false;
};

class StyleColor {
public:
  StyleColor(UiStyleColor kind, Color color) noexcept
      : pushed_(PushStyleColor(kind, color)) {}

  ~StyleColor() noexcept {
    if (pushed_)
      PopStyleColor();
  }

  StyleColor(const StyleColor &) = delete;
  StyleColor &operator=(const StyleColor &) = delete;

private:
  bool pushed_ = false;
};

class Table {
public:
  Table(std::string_view label, int32_t columns,
        UiTableFlags flags = UiTableFlags::None) noexcept
      : opened_(BeginTable(label, columns, flags)) {}

  ~Table() noexcept {
    if (opened_)
      EndTable();
  }

  Table(const Table &) = delete;
  Table &operator=(const Table &) = delete;

  explicit operator bool() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

} // namespace dota::ui
