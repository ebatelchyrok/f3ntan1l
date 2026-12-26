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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool BeginWindow(std::string_view label, bool *p_open = nullptr,
                        UiWindowFlags flags = UiWindowFlags::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->Ui_BeginWindow)
    return false;
  return detail::g_Api->Ui_BeginWindow(label, p_open,
                                       static_cast<uint32_t>(flags));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndWindow() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndWindow)
    detail::g_Api->Ui_EndWindow();
}

inline bool BeginChild(std::string_view id, Vec2 size = {}) noexcept {
  if (!detail::g_Api || !detail::g_Api->Ui_BeginChild)
    return false;
  return detail::g_Api->Ui_BeginChild(id, size);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndChild() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndChild)
    detail::g_Api->Ui_EndChild();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TreeNode(std::string_view label) noexcept {
  return detail::g_Api && detail::g_Api->Ui_TreeNode
             ? detail::g_Api->Ui_TreeNode(label)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void TreePop() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TreePop)
    detail::g_Api->Ui_TreePop();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CollapsingHeader(std::string_view label) noexcept {
  return detail::g_Api && detail::g_Api->Ui_CollapsingHeader
             ? detail::g_Api->Ui_CollapsingHeader(label)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Text(std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_Text)
    detail::g_Api->Ui_Text(text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void TextColored(::dota::Color color, std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TextColored)
    detail::g_Api->Ui_TextColored(color, text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Separator() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_Separator)
    detail::g_Api->Ui_Separator();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SameLine(float offset_x = 0.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_SameLine)
    detail::g_Api->Ui_SameLine(offset_x);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void NewLine() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_NewLine)
    detail::g_Api->Ui_NewLine();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Spacing() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_Spacing)
    detail::g_Api->Ui_Spacing();
}

inline UiResponse Button(std::string_view label, Vec2 size = {}) noexcept {
  return detail::g_Api && detail::g_Api->Ui_Button
             ? detail::g_Api->Ui_Button(label, size)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse Checkbox(std::string_view label, bool *value) noexcept {
  return detail::g_Api && detail::g_Api->Ui_Checkbox
             ? detail::g_Api->Ui_Checkbox(label, value)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse Checkbox(std::string_view label, bool &value) noexcept {
  return Checkbox(label, &value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse SliderInt(std::string_view label, int32_t *value,
                            int32_t min_v, int32_t max_v) noexcept {
  return detail::g_Api && detail::g_Api->Ui_SliderInt
             ? detail::g_Api->Ui_SliderInt(label, value, min_v, max_v)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse SliderInt(std::string_view label, int32_t &value,
                            int32_t min_v, int32_t max_v) noexcept {
  return SliderInt(label, &value, min_v, max_v);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse SliderFloat(std::string_view label, float *value, float min_v,
                              float max_v) noexcept {
  return detail::g_Api && detail::g_Api->Ui_SliderFloat
             ? detail::g_Api->Ui_SliderFloat(label, value, min_v, max_v)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse SliderFloat(std::string_view label, float &value, float min_v,
                              float max_v) noexcept {
  return SliderFloat(label, &value, min_v, max_v);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse SliderDistance(std::string_view label, Distance *value,
                                 Distance min_v, Distance max_v) noexcept {
  if (value == nullptr)
    return {};
  return SliderFloat(label, &value->units, min_v.units, max_v.units);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse SliderDistance(std::string_view label, Distance &value,
                                 Distance min_v, Distance max_v) noexcept {
  return SliderDistance(label, &value, min_v, max_v);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse Combo(std::string_view label, int32_t *current,
                        std::span<const std::string_view> items) noexcept {
  return detail::g_Api && detail::g_Api->Ui_Combo
             ? detail::g_Api->Ui_Combo(label, current, items)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse Combo(std::string_view label, int32_t &current,
                        std::span<const std::string_view> items) noexcept {
  return Combo(label, &current, items);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse
Combo(std::string_view label, int32_t &current,
      std::initializer_list<std::string_view> items) noexcept {
  return Combo(label, &current,
               std::span<const std::string_view>(items.begin(), items.size()));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse InputText(std::string_view label, char *out, size_t cap,
                            size_t *out_used = nullptr) noexcept {
  return detail::g_Api && detail::g_Api->Ui_InputText
             ? detail::g_Api->Ui_InputText(label, out, cap, out_used)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <size_t N>
inline UiResponse InputText(std::string_view label, char (&out)[N],
                            size_t *out_used = nullptr) noexcept {
  return InputText(label, out, N, out_used);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse ColorEdit(std::string_view label, ::dota::Color *color) noexcept {
  return detail::g_Api && detail::g_Api->Ui_ColorEdit
             ? detail::g_Api->Ui_ColorEdit(label, color)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse ColorEdit(std::string_view label, ::dota::Color &color) noexcept {
  return ColorEdit(label, &color);
}

inline void ProgressBar(float fraction, Vec2 size = {}) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_ProgressBar)
    detail::g_Api->Ui_ProgressBar(fraction, size);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PlotLines(std::string_view label,
                      std::span<const float> values) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PlotLines)
    detail::g_Api->Ui_PlotLines(label, values);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool PushStyleVar(UiStyleVar kind, float value) noexcept {
  const auto k = static_cast<uint8_t>(kind);
  if (k > static_cast<uint8_t>(UiStyleVar::IndentSpacing))
    return false;
  if (!detail::g_Api || !detail::g_Api->Ui_PushStyleVar)
    return false;
  detail::g_Api->Ui_PushStyleVar(k, value);
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PopStyleVar() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PopStyleVar)
    detail::g_Api->Ui_PopStyleVar();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool PushStyleColor(UiStyleColor kind, ::dota::Color color) noexcept {
  const auto k = static_cast<uint8_t>(kind);
  if (k > static_cast<uint8_t>(UiStyleColor::Border))
    return false;
  if (!detail::g_Api || !detail::g_Api->Ui_PushStyleColor)
    return false;
  detail::g_Api->Ui_PushStyleColor(k, color);
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PopStyleColor() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PopStyleColor)
    detail::g_Api->Ui_PopStyleColor();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetNextWindowPos(Vec2 pos) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_SetNextWindowPos)
    detail::g_Api->Ui_SetNextWindowPos(pos);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetNextWindowSize(Vec2 size) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_SetNextWindowSize)
    detail::g_Api->Ui_SetNextWindowSize(size);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsItemHovered() noexcept {
  return detail::g_Api && detail::g_Api->Ui_IsItemHovered
             ? detail::g_Api->Ui_IsItemHovered()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsItemClicked() noexcept {
  return detail::g_Api && detail::g_Api->Ui_IsItemClicked
             ? detail::g_Api->Ui_IsItemClicked()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Rect GetItemRect() noexcept {
  return detail::g_Api && detail::g_Api->Ui_GetItemRect
             ? detail::g_Api->Ui_GetItemRect()
             : Rect{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec2 GetCursorScreenPos() noexcept {
  return detail::g_Api && detail::g_Api->Ui_GetCursorScreenPos
             ? detail::g_Api->Ui_GetCursorScreenPos()
             : Vec2{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool WantCaptureMouse() noexcept {
  return detail::g_Api && detail::g_Api->Ui_WantCaptureMouse
             ? detail::g_Api->Ui_WantCaptureMouse()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool WantCaptureKeyboard() noexcept {
  return detail::g_Api && detail::g_Api->Ui_WantCaptureKeyboard
             ? detail::g_Api->Ui_WantCaptureKeyboard()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PushId(std::string_view id) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PushId)
    detail::g_Api->Ui_PushId(id);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PopId() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_PopId)
    detail::g_Api->Ui_PopId();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool BeginTable(std::string_view label, int32_t columns,
                       UiTableFlags flags = UiTableFlags::None) noexcept {
  if (!detail::g_Api || !detail::g_Api->Ui_BeginTable)
    return false;
  return detail::g_Api->Ui_BeginTable(label, columns,
                                      static_cast<uint32_t>(flags));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndTable() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndTable)
    detail::g_Api->Ui_EndTable();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void TableNextRow() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TableNextRow)
    detail::g_Api->Ui_TableNextRow();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void TableNextColumn() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TableNextColumn)
    detail::g_Api->Ui_TableNextColumn();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void TableSetupColumn(std::string_view label, uint32_t flags = 0,
                             float width = 0.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TableSetupColumn)
    detail::g_Api->Ui_TableSetupColumn(label, flags, width);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool BeginMenuBar() noexcept {
  return detail::g_Api && detail::g_Api->Ui_BeginMenuBar
             ? detail::g_Api->Ui_BeginMenuBar()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndMenuBar() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndMenuBar)
    detail::g_Api->Ui_EndMenuBar();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool BeginMenu(std::string_view label, bool enabled = true) noexcept {
  return detail::g_Api && detail::g_Api->Ui_BeginMenu
             ? detail::g_Api->Ui_BeginMenu(label, enabled)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndMenu() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndMenu)
    detail::g_Api->Ui_EndMenu();
}

inline UiResponse MenuItem(std::string_view label,
                           std::string_view shortcut = {},
                           bool selected = false,
                           bool enabled = true) noexcept {
  return detail::g_Api && detail::g_Api->Ui_MenuItem
             ? detail::g_Api->Ui_MenuItem(label, shortcut, selected, enabled)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse Selectable(std::string_view label, bool *selected) noexcept {
  return detail::g_Api && detail::g_Api->Ui_Selectable
             ? detail::g_Api->Ui_Selectable(label, selected)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse Selectable(std::string_view label, bool &selected) noexcept {
  return Selectable(label, &selected);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse RadioButton(std::string_view label, bool active) noexcept {
  return detail::g_Api && detail::g_Api->Ui_RadioButton
             ? detail::g_Api->Ui_RadioButton(label, active)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse DragInt(std::string_view label, int32_t *value, float speed,
                          int32_t min_v, int32_t max_v) noexcept {
  return detail::g_Api && detail::g_Api->Ui_DragInt
             ? detail::g_Api->Ui_DragInt(label, value, speed, min_v, max_v)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse DragInt(std::string_view label, int32_t &value, float speed,
                          int32_t min_v, int32_t max_v) noexcept {
  return DragInt(label, &value, speed, min_v, max_v);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse DragFloat(std::string_view label, float *value, float speed,
                            float min_v, float max_v) noexcept {
  return detail::g_Api && detail::g_Api->Ui_DragFloat
             ? detail::g_Api->Ui_DragFloat(label, value, speed, min_v, max_v)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse DragFloat(std::string_view label, float &value, float speed,
                            float min_v, float max_v) noexcept {
  return DragFloat(label, &value, speed, min_v, max_v);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse InputInt(std::string_view label, int32_t *value) noexcept {
  return detail::g_Api && detail::g_Api->Ui_InputInt
             ? detail::g_Api->Ui_InputInt(label, value)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse InputInt(std::string_view label, int32_t &value) noexcept {
  return InputInt(label, &value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse InputFloat(std::string_view label, float *value) noexcept {
  return detail::g_Api && detail::g_Api->Ui_InputFloat
             ? detail::g_Api->Ui_InputFloat(label, value)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse InputFloat(std::string_view label, float &value) noexcept {
  return InputFloat(label, &value);
}

inline bool BeginListBox(std::string_view label, Vec2 size = {}) noexcept {
  return detail::g_Api && detail::g_Api->Ui_BeginListBox
             ? detail::g_Api->Ui_BeginListBox(label, size)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndListBox() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndListBox)
    detail::g_Api->Ui_EndListBox();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool BeginTabBar(std::string_view id) noexcept {
  return detail::g_Api && detail::g_Api->Ui_BeginTabBar
             ? detail::g_Api->Ui_BeginTabBar(id)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndTabBar() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndTabBar)
    detail::g_Api->Ui_EndTabBar();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool BeginTabItem(std::string_view label,
                         bool *p_open = nullptr) noexcept {
  return detail::g_Api && detail::g_Api->Ui_BeginTabItem
             ? detail::g_Api->Ui_BeginTabItem(label, p_open)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndTabItem() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndTabItem)
    detail::g_Api->Ui_EndTabItem();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void TextWrapped(std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_TextWrapped)
    detail::g_Api->Ui_TextWrapped(text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void BulletText(std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_BulletText)
    detail::g_Api->Ui_BulletText(text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void LabelText(std::string_view label, std::string_view value) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_LabelText)
    detail::g_Api->Ui_LabelText(label, value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool BeginTooltip() noexcept {
  return detail::g_Api && detail::g_Api->Ui_BeginTooltip
             ? detail::g_Api->Ui_BeginTooltip()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void EndTooltip() noexcept {
  if (detail::g_Api && detail::g_Api->Ui_EndTooltip)
    detail::g_Api->Ui_EndTooltip();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetTooltip(std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_SetTooltip)
    detail::g_Api->Ui_SetTooltip(text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline UiResponse InputTextMultiline(std::string_view label, char *out,
                                     size_t cap,
                                     size_t *out_used = nullptr) noexcept {
  return detail::g_Api && detail::g_Api->Ui_InputTextMultiline
             ? detail::g_Api->Ui_InputTextMultiline(label, out, cap, out_used)
             : UiResponse{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <size_t N>
inline UiResponse InputTextMultiline(std::string_view label, char (&out)[N],
                                     size_t *out_used = nullptr) noexcept {
  return InputTextMultiline(label, out, N, out_used);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SeparatorText(std::string_view label) noexcept {
  if (detail::g_Api && detail::g_Api->Ui_SeparatorText)
    detail::g_Api->Ui_SeparatorText(label);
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
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool IsOpen() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

class Child {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
  StyleColor(UiStyleColor kind, ::dota::Color color) noexcept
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

class MenuBar {
public:
  MenuBar() noexcept : opened_(BeginMenuBar()) {}

  ~MenuBar() noexcept {
    if (opened_)
      EndMenuBar();
  }

  MenuBar(const MenuBar &) = delete;
  MenuBar &operator=(const MenuBar &) = delete;

  explicit operator bool() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

class Menu {
public:
  explicit Menu(std::string_view label, bool enabled = true) noexcept
      : opened_(BeginMenu(label, enabled)) {}

  ~Menu() noexcept {
    if (opened_)
      EndMenu();
  }

  Menu(const Menu &) = delete;
  Menu &operator=(const Menu &) = delete;

  explicit operator bool() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

class TabBar {
public:
  explicit TabBar(std::string_view id) noexcept : opened_(BeginTabBar(id)) {}

  ~TabBar() noexcept {
    if (opened_)
      EndTabBar();
  }

  TabBar(const TabBar &) = delete;
  TabBar &operator=(const TabBar &) = delete;

  explicit operator bool() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

class TabItem {
public:
  explicit TabItem(std::string_view label, bool *p_open = nullptr) noexcept
      : opened_(BeginTabItem(label, p_open)) {}

  ~TabItem() noexcept {
    if (opened_)
      EndTabItem();
  }

  TabItem(const TabItem &) = delete;
  TabItem &operator=(const TabItem &) = delete;

  explicit operator bool() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

class ListBox {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  explicit ListBox(std::string_view label, Vec2 size = {}) noexcept
      : opened_(BeginListBox(label, size)) {}

  ~ListBox() noexcept {
    if (opened_)
      EndListBox();
  }

  ListBox(const ListBox &) = delete;
  ListBox &operator=(const ListBox &) = delete;

  explicit operator bool() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

class Tooltip {
public:
  Tooltip() noexcept : opened_(BeginTooltip()) {}

  ~Tooltip() noexcept {
    if (opened_)
      EndTooltip();
  }

  Tooltip(const Tooltip &) = delete;
  Tooltip &operator=(const Tooltip &) = delete;

  explicit operator bool() const noexcept { return opened_; }

private:
  bool opened_ = false;
};

} // namespace dota::ui
