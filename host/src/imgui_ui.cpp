// Immediate-mode Ui_* overlay implementation (host-DLL only).
//
// Every entry point is a thin POD translation over the already-running host
// Dear ImGui context (see imgui_runtime.cpp). Plugins (.dll and CRT-free
// COFF .obj) never see imgui.h: they call these through CoreApiTable +
// the dota::ui facade, so this file is the only place ImGui symbols appear
// for the overlay path.
//
// Frame discipline: all widget calls are strict no-ops outside an active
// ImGui frame (between host::ImGui_NewFrame and host::ImGui_Render) or off
// the ImGui thread. In particular Ui_End*/Ui_Pop* never touch ImGui when
// their matching Begin/Push did not run, which keeps the facade RAII
// guards balanced by construction.

#include "host_core.hpp"

#include "imgui.h"

#include <algorithm>
#include <cstring>

namespace host_impl {
namespace {

constexpr size_t kUiLabelCap = 512;
constexpr size_t kUiComboCap = 64;
constexpr size_t kUiPlotCap = 256;

size_t CopyLabel(std::string_view sv, char (&buf)[kUiLabelCap]) {
  const size_t n = sv.size() < kUiLabelCap - 1 ? sv.size() : kUiLabelCap - 1;
  if (n != 0)
    std::memcpy(buf, sv.data(), n);
  buf[n] = '\0';
  return n;
}

bool UiFrameOk() { return host::IsImGuiFrameActive() && host::IsImGuiThread(); }

dota::UiResponse MakeResponse(bool changed, bool pressed) {
  dota::UiResponse r{};
  r.changed = changed;
  r.pressed = pressed;
  r.hovered = ImGui::IsItemHovered();
  r.active = ImGui::IsItemActive();
  return r;
}

ImVec4 ToImVec4(dota::Color c) {
  constexpr float kInv = 1.0f / 255.0f;
  return {c.r * kInv, c.g * kInv, c.b * kInv, c.a * kInv};
}

dota::Color ToDotaColor(float x, float y, float z, float w) {
  auto q = [](float v) {
    if (v < 0.0f)
      v = 0.0f;
    if (v > 1.0f)
      v = 1.0f;
    return static_cast<uint8_t>(v * 255.0f + 0.5f);
  };
  return {q(x), q(y), q(z), q(w)};
}

ImGuiWindowFlags MapWindowFlags(uint32_t f) {
  ImGuiWindowFlags out = ImGuiWindowFlags_None;
  if (f & static_cast<uint32_t>(dota::UiWindowFlags::NoTitleBar))
    out |= ImGuiWindowFlags_NoTitleBar;
  if (f & static_cast<uint32_t>(dota::UiWindowFlags::NoResize))
    out |= ImGuiWindowFlags_NoResize;
  if (f & static_cast<uint32_t>(dota::UiWindowFlags::NoMove))
    out |= ImGuiWindowFlags_NoMove;
  if (f & static_cast<uint32_t>(dota::UiWindowFlags::AutoResize))
    out |= ImGuiWindowFlags_AlwaysAutoResize;
  if (f & static_cast<uint32_t>(dota::UiWindowFlags::NoBackground))
    out |= ImGuiWindowFlags_NoBackground;
  if (f & static_cast<uint32_t>(dota::UiWindowFlags::MenuBar))
    out |= ImGuiWindowFlags_MenuBar;
  return out;
}

ImGuiTableFlags MapTableFlags(uint32_t f) {
  ImGuiTableFlags out = ImGuiTableFlags_None;
  if (f & static_cast<uint32_t>(dota::UiTableFlags::RowBg))
    out |= ImGuiTableFlags_RowBg;
  if (f & static_cast<uint32_t>(dota::UiTableFlags::Borders))
    out |= ImGuiTableFlags_Borders;
  if (f & static_cast<uint32_t>(dota::UiTableFlags::Resizable))
    out |= ImGuiTableFlags_Resizable;
  return out;
}

// Pushes one style var; returns false for an unknown kind (no-op).
bool PushStyleVarByKind(uint8_t kind, float v) {
  using SV = dota::UiStyleVar;
  switch (static_cast<SV>(kind)) {
  case SV::Alpha:
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, v);
    return true;
  case SV::WindowRounding:
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, v);
    return true;
  case SV::FrameRounding:
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, v);
    return true;
  case SV::ItemSpacingX: {
    const ImVec2 cur = ImGui::GetStyle().ItemSpacing;
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(v, cur.y));
    return true;
  }
  case SV::ItemSpacingY: {
    const ImVec2 cur = ImGui::GetStyle().ItemSpacing;
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(cur.x, v));
    return true;
  }
  case SV::IndentSpacing:
    ImGui::PushStyleVar(ImGuiStyleVar_IndentSpacing, v);
    return true;
  }
  return false;
}

// Pushes one style color; returns false for an unknown kind (no-op).
bool PushStyleColorByKind(uint8_t kind, dota::Color c) {
  using SC = dota::UiStyleColor;
  const ImVec4 v = ToImVec4(c);
  switch (static_cast<SC>(kind)) {
  case SC::Text:
    ImGui::PushStyleColor(ImGuiCol_Text, v);
    return true;
  case SC::WindowBg:
    ImGui::PushStyleColor(ImGuiCol_WindowBg, v);
    return true;
  case SC::FrameBg:
    ImGui::PushStyleColor(ImGuiCol_FrameBg, v);
    return true;
  case SC::FrameBgHovered:
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, v);
    return true;
  case SC::FrameBgActive:
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, v);
    return true;
  case SC::Button:
    ImGui::PushStyleColor(ImGuiCol_Button, v);
    return true;
  case SC::Accent:
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, v);
    return true;
  case SC::Border:
    ImGui::PushStyleColor(ImGuiCol_Border, v);
    return true;
  }
  return false;
}

} // namespace

bool Ui_BeginWindow(std::string_view label, bool *p_open, uint32_t flags) {
  if (!UiFrameOk())
    return false;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  return ImGui::Begin(buf, p_open, MapWindowFlags(flags));
}

void Ui_EndWindow() {
  if (!UiFrameOk())
    return;
  ImGui::End();
}

bool Ui_BeginChild(std::string_view id, dota::Vec2 size) {
  if (!UiFrameOk())
    return false;
  char buf[kUiLabelCap];
  CopyLabel(id, buf);
  return ImGui::BeginChild(buf, ImVec2(size.x, size.y));
}

void Ui_EndChild() {
  if (!UiFrameOk())
    return;
  ImGui::EndChild();
}

bool Ui_TreeNode(std::string_view label) {
  if (!UiFrameOk())
    return false;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  return ImGui::TreeNode(buf);
}

void Ui_TreePop() {
  if (!UiFrameOk())
    return;
  ImGui::TreePop();
}

bool Ui_CollapsingHeader(std::string_view label) {
  if (!UiFrameOk())
    return false;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  return ImGui::CollapsingHeader(buf);
}

void Ui_Text(std::string_view text) {
  if (!UiFrameOk() || text.empty())
    return;
  ImGui::TextUnformatted(text.data(), text.data() + text.size());
}

void Ui_TextColored(dota::Color color, std::string_view text) {
  if (!UiFrameOk() || text.empty())
    return;
  ImGui::PushStyleColor(ImGuiCol_Text, ToImVec4(color));
  ImGui::TextUnformatted(text.data(), text.data() + text.size());
  ImGui::PopStyleColor();
}

void Ui_Separator() {
  if (!UiFrameOk())
    return;
  ImGui::Separator();
}

void Ui_SameLine(float offset_x) {
  if (!UiFrameOk())
    return;
  ImGui::SameLine(offset_x, -1.0f);
}

void Ui_NewLine() {
  if (!UiFrameOk())
    return;
  ImGui::NewLine();
}

void Ui_Spacing() {
  if (!UiFrameOk())
    return;
  ImGui::Spacing();
}

dota::UiResponse Ui_Button(std::string_view label, dota::Vec2 size) {
  if (!UiFrameOk())
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool pressed = ImGui::Button(buf, ImVec2(size.x, size.y));
  return MakeResponse(pressed, pressed);
}

dota::UiResponse Ui_Checkbox(std::string_view label, bool *value) {
  if (!UiFrameOk() || value == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::Checkbox(buf, value);
  return MakeResponse(changed, changed);
}

dota::UiResponse Ui_SliderInt(std::string_view label, int32_t *value,
                              int32_t min_v, int32_t max_v) {
  if (!UiFrameOk() || value == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::SliderInt(buf, value, min_v, max_v);
  return MakeResponse(changed, changed);
}

dota::UiResponse Ui_SliderFloat(std::string_view label, float *value,
                                float min_v, float max_v) {
  if (!UiFrameOk() || value == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::SliderFloat(buf, value, min_v, max_v);
  return MakeResponse(changed, changed);
}

dota::UiResponse Ui_Combo(std::string_view label, int32_t *current,
                          std::span<const std::string_view> items) {
  if (!UiFrameOk() || current == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const size_t n = items.size() < kUiComboCap ? items.size() : kUiComboCap;
  char preview[kUiLabelCap]{};
  if (*current >= 0 && static_cast<size_t>(*current) < n)
    CopyLabel(items[static_cast<size_t>(*current)], preview);
  bool changed = false;
  if (ImGui::BeginCombo(buf, preview)) {
    for (size_t i = 0; i < n; ++i) {
      char item_buf[kUiLabelCap];
      CopyLabel(items[i], item_buf);
      const bool selected = (static_cast<int32_t>(i) == *current);
      if (ImGui::Selectable(item_buf, selected)) {
        *current = static_cast<int32_t>(i);
        changed = true;
      }
      if (selected)
        ImGui::SetItemDefaultFocus();
    }
    ImGui::EndCombo();
  }
  return MakeResponse(changed, changed);
}

dota::UiResponse Ui_InputText(std::string_view label, char *out, size_t cap,
                              size_t *out_used) {
  if (!UiFrameOk() || out == nullptr || cap == 0)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::InputText(buf, out, cap);
  if (out_used != nullptr)
    *out_used = strnlen(out, cap);
  return MakeResponse(changed, changed);
}

dota::UiResponse Ui_ColorEdit(std::string_view label, dota::Color *color) {
  if (!UiFrameOk() || color == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  constexpr float kInv = 1.0f / 255.0f;
  float col[4] = {color->r * kInv, color->g * kInv, color->b * kInv,
                  color->a * kInv};
  const bool changed = ImGui::ColorEdit4(buf, col);
  if (changed)
    *color = ToDotaColor(col[0], col[1], col[2], col[3]);
  return MakeResponse(changed, changed);
}

void Ui_ProgressBar(float fraction, dota::Vec2 size) {
  if (!UiFrameOk())
    return;
  float frac = fraction;
  if (frac < 0.0f)
    frac = 0.0f;
  if (frac > 1.0f)
    frac = 1.0f;
  ImGui::ProgressBar(frac, ImVec2(size.x, size.y));
}

void Ui_PlotLines(std::string_view label, std::span<const float> values) {
  if (!UiFrameOk() || values.empty())
    return;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  float copy[kUiPlotCap]{};
  const size_t n = values.size() < kUiPlotCap ? values.size() : kUiPlotCap;
  for (size_t i = 0; i < n; ++i)
    copy[i] = values[i];
  ImGui::PlotLines(buf, copy, static_cast<int>(n));
}

void Ui_PushStyleVar(uint8_t kind, float value) {
  if (!UiFrameOk())
    return;
  PushStyleVarByKind(kind, value);
}

void Ui_PopStyleVar() {
  if (!UiFrameOk())
    return;
  ImGui::PopStyleVar();
}

void Ui_PushStyleColor(uint8_t kind, dota::Color color) {
  if (!UiFrameOk())
    return;
  PushStyleColorByKind(kind, color);
}

void Ui_PopStyleColor() {
  if (!UiFrameOk())
    return;
  ImGui::PopStyleColor();
}

void Ui_SetNextWindowPos(dota::Vec2 pos) {
  if (!UiFrameOk())
    return;
  ImGui::SetNextWindowPos(ImVec2(pos.x, pos.y));
}

void Ui_SetNextWindowSize(dota::Vec2 size) {
  if (!UiFrameOk())
    return;
  ImGui::SetNextWindowSize(ImVec2(size.x, size.y));
}

bool Ui_IsItemHovered() { return UiFrameOk() && ImGui::IsItemHovered(); }

bool Ui_IsItemClicked() {
  return UiFrameOk() && ImGui::IsItemClicked(ImGuiMouseButton_Left);
}

dota::Rect Ui_GetItemRect() {
  if (!UiFrameOk())
    return {};
  const ImVec2 mn = ImGui::GetItemRectMin();
  const ImVec2 mx = ImGui::GetItemRectMax();
  return dota::Rect(dota::Vec2(mn.x, mn.y), dota::Vec2(mx.x, mx.y));
}

dota::Vec2 Ui_GetCursorScreenPos() {
  if (!UiFrameOk())
    return {};
  const ImVec2 p = ImGui::GetCursorScreenPos();
  return {p.x, p.y};
}

bool Ui_WantCaptureMouse() {
  if (!UiFrameOk() || !host::IsImGuiMenuVisible())
    return false;
  return ImGui::GetIO().WantCaptureMouse;
}

bool Ui_WantCaptureKeyboard() {
  if (!UiFrameOk() || !host::IsImGuiMenuVisible())
    return false;
  return ImGui::GetIO().WantCaptureKeyboard;
}

void Ui_PushId(std::string_view id) {
  if (!UiFrameOk())
    return;
  char buf[kUiLabelCap];
  CopyLabel(id, buf);
  ImGui::PushID(buf);
}

void Ui_PopId() {
  if (!UiFrameOk())
    return;
  ImGui::PopID();
}

bool Ui_BeginTable(std::string_view label, int32_t columns, uint32_t flags) {
  if (!UiFrameOk() || columns <= 0)
    return false;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  return ImGui::BeginTable(buf, columns, MapTableFlags(flags));
}

void Ui_EndTable() {
  if (!UiFrameOk())
    return;
  ImGui::EndTable();
}

void Ui_TableNextRow() {
  if (!UiFrameOk())
    return;
  ImGui::TableNextRow();
}

void Ui_TableNextColumn() {
  if (!UiFrameOk())
    return;
  ImGui::TableNextColumn();
}

void Ui_TableSetupColumn(std::string_view label, uint32_t flags, float width) {
  if (!UiFrameOk())
    return;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  ImGui::TableSetupColumn(
      buf,
      static_cast<ImGuiTableColumnFlags>(
          flags | (width > 0.0f
                       ? static_cast<uint32_t>(ImGuiTableColumnFlags_WidthFixed)
                       : 0u)),
      width);
}

bool Ui_BeginMenuBar() {
  if (!UiFrameOk())
    return false;
  return ImGui::BeginMenuBar();
}

void Ui_EndMenuBar() {
  if (!UiFrameOk())
    return;
  ImGui::EndMenuBar();
}

bool Ui_BeginMenu(std::string_view label, bool enabled) {
  if (!UiFrameOk())
    return false;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  return ImGui::BeginMenu(buf, enabled);
}

void Ui_EndMenu() {
  if (!UiFrameOk())
    return;
  ImGui::EndMenu();
}

dota::UiResponse Ui_MenuItem(std::string_view label, std::string_view shortcut,
                             bool selected, bool enabled) {
  if (!UiFrameOk())
    return {};
  char lbuf[kUiLabelCap];
  CopyLabel(label, lbuf);
  char sbuf[kUiLabelCap];
  const char *sh = nullptr;
  if (!shortcut.empty()) {
    CopyLabel(shortcut, sbuf);
    sh = sbuf;
  }
  const bool pressed = ImGui::MenuItem(lbuf, sh, selected, enabled);
  return MakeResponse(pressed, pressed);
}

dota::UiResponse Ui_Selectable(std::string_view label, bool *selected) {
  if (!UiFrameOk())
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  if (selected == nullptr) {
    // This Dear ImGui build dereferences p_selected unconditionally, so the
    // null guard must use the by-value overload (button-like, no state).
    const bool pressed = ImGui::Selectable(buf, false);
    return MakeResponse(pressed, pressed);
  }
  bool sel = *selected;
  const bool pressed = ImGui::Selectable(buf, &sel);
  *selected = sel;
  return MakeResponse(pressed, pressed);
}

dota::UiResponse Ui_RadioButton(std::string_view label, bool active) {
  if (!UiFrameOk())
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool pressed = ImGui::RadioButton(buf, active);
  return MakeResponse(pressed, pressed);
}

dota::UiResponse Ui_DragInt(std::string_view label, int32_t *value, float speed,
                            int32_t min_v, int32_t max_v) {
  if (!UiFrameOk() || value == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::DragInt(buf, value, speed, min_v, max_v);
  return MakeResponse(changed, changed);
}

dota::UiResponse Ui_DragFloat(std::string_view label, float *value, float speed,
                              float min_v, float max_v) {
  if (!UiFrameOk() || value == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::DragFloat(buf, value, speed, min_v, max_v);
  return MakeResponse(changed, changed);
}

dota::UiResponse Ui_InputInt(std::string_view label, int32_t *value) {
  if (!UiFrameOk() || value == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::InputInt(buf, value);
  return MakeResponse(changed, changed);
}

dota::UiResponse Ui_InputFloat(std::string_view label, float *value) {
  if (!UiFrameOk() || value == nullptr)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::InputFloat(buf, value);
  return MakeResponse(changed, changed);
}

bool Ui_BeginListBox(std::string_view label, dota::Vec2 size) {
  if (!UiFrameOk())
    return false;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  return ImGui::BeginListBox(buf, ImVec2(size.x, size.y));
}

void Ui_EndListBox() {
  if (!UiFrameOk())
    return;
  ImGui::EndListBox();
}

bool Ui_BeginTabBar(std::string_view id) {
  if (!UiFrameOk())
    return false;
  char buf[kUiLabelCap];
  CopyLabel(id, buf);
  return ImGui::BeginTabBar(buf);
}

void Ui_EndTabBar() {
  if (!UiFrameOk())
    return;
  ImGui::EndTabBar();
}

bool Ui_BeginTabItem(std::string_view label, bool *p_open) {
  if (!UiFrameOk())
    return false;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  return ImGui::BeginTabItem(buf, p_open);
}

void Ui_EndTabItem() {
  if (!UiFrameOk())
    return;
  ImGui::EndTabItem();
}

void Ui_TextWrapped(std::string_view text) {
  if (!UiFrameOk() || text.empty())
    return;
  ImGui::TextWrapped("%.*s", static_cast<int>(text.size()), text.data());
}

void Ui_BulletText(std::string_view text) {
  if (!UiFrameOk() || text.empty())
    return;
  ImGui::BulletText("%.*s", static_cast<int>(text.size()), text.data());
}

void Ui_LabelText(std::string_view label, std::string_view value) {
  if (!UiFrameOk())
    return;
  char lbuf[kUiLabelCap];
  CopyLabel(label, lbuf);
  char vbuf[kUiLabelCap];
  CopyLabel(value, vbuf);
  ImGui::LabelText(lbuf, "%s", vbuf);
}

bool Ui_BeginTooltip() {
  if (!UiFrameOk())
    return false;
  return ImGui::BeginTooltip();
}

void Ui_EndTooltip() {
  if (!UiFrameOk())
    return;
  ImGui::EndTooltip();
}

void Ui_SetTooltip(std::string_view text) {
  if (!UiFrameOk() || text.empty())
    return;
  ImGui::SetTooltip("%.*s", static_cast<int>(text.size()), text.data());
}

dota::UiResponse Ui_InputTextMultiline(std::string_view label, char *out,
                                       size_t cap, size_t *out_used) {
  if (!UiFrameOk() || out == nullptr || cap == 0)
    return {};
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  const bool changed = ImGui::InputTextMultiline(buf, out, cap);
  if (out_used != nullptr)
    *out_used = strnlen(out, cap);
  return MakeResponse(changed, changed);
}

void Ui_SeparatorText(std::string_view label) {
  if (!UiFrameOk())
    return;
  char buf[kUiLabelCap];
  CopyLabel(label, buf);
  ImGui::SeparatorText(buf);
}

} // namespace host_impl
