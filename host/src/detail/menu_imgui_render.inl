// Included at global scope at the end of schema_bridge.cpp.
// Implements host::RenderMenuImGui / host::ApplyImGuiTheme: draws the
// retained Menu_* widget tree with Dear ImGui. All state is snapshotted
// under g_MenuMtx first; the frame itself runs lock-free and pushes edits
// back through the host_impl::Menu_Set* setters (which fire callbacks).

#include "imgui.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace host {

// dota::Color (uint8 RGBA) <-> ImVec4 helpers.
namespace {

ImVec4 ToImVec4(dota::Color c) {
  constexpr float kInv = 1.0f / 255.0f;
  return {c.r * kInv, c.g * kInv, c.b * kInv, c.a * kInv};
}

dota::Color ToDotaColor(const ImVec4 &v) {
  auto q = [](float x) noexcept {
    if (x < 0.0f)
      x = 0.0f;
    if (x > 1.0f)
      x = 1.0f;
    return static_cast<uint8_t>(x * 255.0f + 0.5f);
  };
  return {q(v.x), q(v.y), q(v.z), q(v.w)};
}

const char *ThemeSlotName(size_t slot) {
  switch (slot) {
  case 0:
    return "Background";
  case 1:
    return "Text";
  case 2:
    return "Accent";
  case 3:
    return "Danger";
  case 4:
    return "Ok";
  case 5:
    return "Muted";
  case 6:
    return "Slot6";
  default:
    return "Slot7";
  }
}

// Last segment of a container path: tabs are "A/B/C", sub/groups are
// "<parent-id>/name".
std::string MenuDisplayName(const MenuWidgetState &w) {
  if (w.kind != 250)
    return w.name;
  const size_t slash = w.name.rfind('/');
  std::string tail =
      slash == std::string::npos ? w.name : w.name.substr(slash + 1);
  if (tail.empty())
    return w.name;
  return tail;
}

std::string WidgetLabel(const MenuWidgetState &w) {
  std::string base = w.kind == 9 && !w.text.empty() ? w.text : w.name;
  if (base.empty())
    base = "Widget";
  base += "##menu";
  base += std::to_string(w.id);
  return base;
}

bool MatchesQuery(const MenuWidgetState &w, const char *query) {
  if (!query || !query[0])
    return true;
  return host_impl::FoldHas(w.name, query) || host_impl::FoldHas(w.text, query);
}

const char *VkName(int32_t vk) {
  static char buf[16]{};
  switch (vk) {
  case 0:
    return "None";
  case 0x01:
    return "LMB";
  case 0x02:
    return "RMB";
  case 0x04:
    return "MMB";
  case 0x05:
    return "X1";
  case 0x06:
    return "X2";
  case 0x08:
    return "Back";
  case 0x09:
    return "Tab";
  case 0x0D:
    return "Enter";
  case 0x10:
    return "Shift";
  case 0x11:
    return "Ctrl";
  case 0x12:
    return "Alt";
  case 0x1B:
    return "Esc";
  case 0x20:
    return "Space";
  case 0x2D:
    return "Insert";
  case 0x2E:
    return "Delete";
  default:
    break;
  }
  if (vk >= 0x30 && vk <= 0x39) {
    buf[0] = static_cast<char>(vk);
    buf[1] = 0;
    return buf;
  }
  if (vk >= 0x41 && vk <= 0x5A) {
    buf[0] = static_cast<char>(vk);
    buf[1] = 0;
    return buf;
  }
  if (vk >= 0x70 && vk <= 0x87) {
    std::snprintf(buf, sizeof(buf), "F%d", vk - 0x6F);
    return buf;
  }
  std::snprintf(buf, sizeof(buf), "0x%02X", vk & 0xFF);
  return buf;
}

struct MenuFrameSnapshot {
  std::vector<MenuWidgetState> widgets;
  std::array<dota::Color, 8> theme{};
  // Runtime copy for the Status page (never touches live state while drawing).
  int32_t game_state = 0;
  float game_time = 0.0f;
  float dota_time = 0.0f;
  uint32_t tick_count = 0;
  uint64_t local_hero_raw = 0;
  bool local_hero_alive = false;
  float local_hero_hp = 0.0f;
  float local_hero_max_hp = 0.0f;
  size_t hero_count = 0;
  size_t creep_count = 0;
  size_t tree_count = 0;
  size_t rune_count = 0;
  size_t projectile_count = 0;
};

// ---- Persistent menu-shell state (restored from ImGuiLayoutPod) ----
struct MenuShellState {
  bool restored = false;
  bool has_geom = false;
  float pos_x = 0.0f, pos_y = 0.0f;
  float size_x = 920.0f, size_y = 660.0f;
  int tab = 0;
  bool tab_select_pending = false;
  char profile[64] = "default";
  std::chrono::steady_clock::time_point last_save{};
  bool dirty = false;
  // Keybind capture: widget id currently listening for the next key, or
  // kCaptureMenuHotkey for the menu toggle hotkey.
  uint64_t capturing = 0;
};

constexpr uint64_t kCaptureMenuHotkey = 0xFFFFFFFFFFFFFFFEULL;

MenuShellState &Shell() {
  static MenuShellState s;
  return s;
}

void ShellRestoreOnce() {
  MenuShellState &sh = Shell();
  if (sh.restored)
    return;
  sh.restored = true;
  ImGuiLayoutPod pod{};
  if (!ImGuiLayout_Load(pod))
    return;
  if (pod.size_x > 0.0f && pod.size_y > 0.0f) {
    sh.has_geom = true;
    sh.pos_x = pod.pos_x;
    sh.pos_y = pod.pos_y;
    sh.size_x = pod.size_x;
    sh.size_y = pod.size_y;
  }
  if (pod.tab >= 0 && pod.tab < 6)
    sh.tab = pod.tab;
  if (pod.profile[0] != '\0') {
    std::strncpy(sh.profile, pod.profile, sizeof(sh.profile) - 1);
    sh.profile[sizeof(sh.profile) - 1] = '\0';
  }
  if (pod.toggle_vk != 0)
    ImGui_SetToggleVk(pod.toggle_vk);
  sh.tab_select_pending = true;
}

void ShellMarkDirty() { Shell().dirty = true; }

// Throttled save: at most ~2Hz, only when something changed. Never fails:
// ImGuiLayout_Save is in-memory + best-effort disk.
void ShellMaybeSave(float win_x, float win_y, float win_w, float win_h) {
  MenuShellState &sh = Shell();
  const bool geom_changed = win_w > 0.0f && win_h > 0.0f &&
                            (sh.pos_x != win_x || sh.pos_y != win_y ||
                             sh.size_x != win_w || sh.size_y != win_h);
  if (!sh.dirty && !geom_changed)
    return;
  const auto now = std::chrono::steady_clock::now();
  if (now - sh.last_save < std::chrono::milliseconds(500))
    return;
  sh.last_save = now;
  sh.pos_x = win_x;
  sh.pos_y = win_y;
  sh.size_x = win_w;
  sh.size_y = win_h;
  sh.dirty = false;
  ImGuiLayoutPod pod{};
  pod.pos_x = win_x;
  pod.pos_y = win_y;
  pod.size_x = win_w;
  pod.size_y = win_h;
  pod.tab = sh.tab;
  pod.toggle_vk = ImGui_ToggleVk();
  pod.visible = IsImGuiMenuVisible() ? 1 : 0;
  std::strncpy(pod.profile, sh.profile, sizeof(pod.profile) - 1);
  ImGuiLayout_Save(pod);
}

void ShellSaveNow() {
  MenuShellState &sh = Shell();
  sh.last_save = std::chrono::steady_clock::time_point{};
  const float w = sh.size_x > 0.0f ? sh.size_x : 920.0f;
  const float h = sh.size_y > 0.0f ? sh.size_y : 660.0f;
  ShellMaybeSave(sh.pos_x, sh.pos_y, w, h);
  sh.dirty = false;
}

// Maps a freshly pressed ImGuiKey/mouse button to a Win32 VK. Returns 0 when
// nothing new was pressed. Esc never maps (callers treat it as cancel).
int32_t ScanPressedVk() {
  ImGuiIO &io = ImGui::GetIO();
  for (int b = 0; b < 5; ++b) {
    if (ImGui::IsMouseClicked(b)) {
      constexpr int32_t kMouseVk[5] = {0x01, 0x02, 0x04, 0x05, 0x06};
      return kMouseVk[b];
    }
  }
  struct KeyMap {
    ImGuiKey key;
    int32_t vk;
  };
  static constexpr KeyMap kMap[] = {
      {ImGuiKey_Tab, 0x09},        {ImGuiKey_Enter, 0x0D},
      {ImGuiKey_Backspace, 0x08},  {ImGuiKey_Space, 0x20},
      {ImGuiKey_Delete, 0x2E},     {ImGuiKey_Insert, 0x2D},
      {ImGuiKey_Home, 0x24},       {ImGuiKey_End, 0x23},
      {ImGuiKey_LeftArrow, 0x25},  {ImGuiKey_UpArrow, 0x26},
      {ImGuiKey_RightArrow, 0x27}, {ImGuiKey_DownArrow, 0x28},
      {ImGuiKey_LeftShift, 0x10},  {ImGuiKey_LeftCtrl, 0x11},
      {ImGuiKey_LeftAlt, 0x12},
  };
  for (const KeyMap &m : kMap) {
    if (ImGui::IsKeyPressed(m.key, false))
      return m.vk;
  }
  for (int k = ImGuiKey_F1; k <= ImGuiKey_F12; ++k) {
    if (ImGui::IsKeyPressed(static_cast<ImGuiKey>(k), false))
      return 0x6F + (k - ImGuiKey_F1);
  }
  for (int k = ImGuiKey_0; k <= ImGuiKey_9; ++k) {
    if (ImGui::IsKeyPressed(static_cast<ImGuiKey>(k), false))
      return 0x30 + (k - ImGuiKey_0);
  }
  for (int k = ImGuiKey_A; k <= ImGuiKey_Z; ++k) {
    if (ImGui::IsKeyPressed(static_cast<ImGuiKey>(k), false))
      return 0x41 + (k - ImGuiKey_A);
  }
  (void)io;
  return 0;
}

// Frame-time ring for the FPS/frame-ms graphs.
struct FrameGraph {
  static constexpr size_t kCap = 120;
  float ms[kCap]{};
  size_t head = 0;
  size_t count = 0;

  void Push(float dt) {
    ms[head] = dt * 1000.0f;
    head = (head + 1) % kCap;
    if (count < kCap)
      ++count;
  }

  size_t CopyOrdered(float *out, size_t max_n) const {
    const size_t n = count < max_n ? count : max_n;
    for (size_t i = 0; i < n; ++i) {
      const size_t idx = (head + kCap - n + i) % kCap;
      out[i] = ms[idx];
    }
    return n;
  }
};

FrameGraph &Graph() {
  static FrameGraph g;
  return g;
}

MenuFrameSnapshot SnapMenuFrame() {
  MenuFrameSnapshot snap{};
  {
    std::lock_guard<std::mutex> lock(g_MenuMtx);
    snap.widgets.reserve(g_MenuWidgets.size());
    for (const auto &kv : g_MenuWidgets)
      snap.widgets.push_back(kv.second);
    snap.theme = g_Theme;
  }
  {
    std::lock_guard<std::recursive_mutex> lock(g_Runtime.mtx);
    snap.game_state = static_cast<int32_t>(g_Runtime.game_state);
    snap.game_time = g_Runtime.game_time;
    snap.dota_time = g_Runtime.dota_time;
    snap.tick_count = g_Runtime.tick_count;
    snap.local_hero_raw = g_Runtime.local_hero.raw;
    snap.hero_count = g_Runtime.all_heroes.size();
    snap.creep_count = g_Runtime.all_creeps.size();
    snap.tree_count = g_Runtime.trees.size();
    snap.rune_count = g_Runtime.runes.size();
    snap.projectile_count = g_Runtime.tracking_projectiles.size() +
                            g_Runtime.linear_projectiles.size();
  }
  if (snap.local_hero_raw != 0) {
    if (const dota::HeroInfo *info =
            host_impl::Entity_GetSnapshot(dota::Handle{snap.local_hero_raw})) {
      snap.local_hero_alive = info->is_alive;
      snap.local_hero_hp = info->hp;
      snap.local_hero_max_hp = info->max_hp;
    }
  }
  return snap;
}

struct MenuTree {
  std::unordered_map<uint64_t, size_t> index;
  std::unordered_map<uint64_t, std::vector<size_t>> children;
  std::vector<size_t> roots; // kind==250 with no known parent, stable order
};

MenuTree BuildMenuTree(const std::vector<MenuWidgetState> &widgets) {
  MenuTree tree{};
  for (size_t i = 0; i < widgets.size(); ++i)
    tree.index[widgets[i].id] = i;
  for (size_t i = 0; i < widgets.size(); ++i) {
    const auto &w = widgets[i];
    if (w.kind == 250 &&
        (w.parent == 0 || tree.index.find(w.parent) == tree.index.end())) {
      tree.roots.push_back(i);
      continue;
    }
    if (tree.index.find(w.parent) != tree.index.end())
      tree.children[w.parent].push_back(i);
    else
      tree.roots.push_back(i); // orphan widget: keep visible at top level
  }
  auto by_name = [&](size_t a, size_t b) {
    return widgets[a].name < widgets[b].name;
  };
  std::sort(tree.roots.begin(), tree.roots.end(), by_name);
  for (auto &[parent, kids] : tree.children)
    std::sort(kids.begin(), kids.end(), by_name);
  return tree;
}

// True when the widget itself matches, or any descendant does (containers).
bool SubtreeVisible(const MenuTree &tree,
                    const std::vector<MenuWidgetState> &widgets, size_t at,
                    const char *query) {
  const auto &w = widgets[at];
  if (MatchesQuery(w, query))
    return true;
  auto it = tree.children.find(w.id);
  if (it == tree.children.end())
    return false;
  for (size_t kid : it->second) {
    if (SubtreeVisible(tree, widgets, kid, query))
      return true;
  }
  return false;
}

void RenderMenuWidget(const MenuWidgetState &w);

void RenderMenuContainerKids(const MenuTree &tree,
                             const std::vector<MenuWidgetState> &widgets,
                             uint64_t container_id, const char *query,
                             int depth);

void RenderMenuContainerKids(const MenuTree &tree,
                             const std::vector<MenuWidgetState> &widgets,
                             uint64_t container_id, const char *query,
                             int depth) {
  auto it = tree.children.find(container_id);
  if (it == tree.children.end())
    return;
  // Containers first, then leaf widgets (matches the retained tree layout).
  for (size_t kid : it->second) {
    const auto &w = widgets[kid];
    if (w.kind != 250)
      continue;
    if (!SubtreeVisible(tree, widgets, kid, query))
      continue;
    std::string title = MenuDisplayName(w);
    if (query[0]) {
      // Search mode: flatten into an always-open tree.
      if (ImGui::TreeNodeEx(title.c_str(),
                            ImGuiTreeNodeFlags_DefaultOpen |
                                ImGuiTreeNodeFlags_OpenOnArrow)) {
        RenderMenuContainerKids(tree, widgets, w.id, query, depth + 1);
        ImGui::TreePop();
      }
    } else if (ImGui::CollapsingHeader(title.c_str())) {
      RenderMenuContainerKids(tree, widgets, w.id, query, depth + 1);
    }
  }
  for (size_t kid : it->second) {
    const auto &w = widgets[kid];
    if (w.kind == 250)
      continue;
    if (!SubtreeVisible(tree, widgets, kid, query))
      continue;
    RenderMenuWidget(w);
  }
}

void RenderMenuWidget(const MenuWidgetState &w) {
  if (!w.visible)
    return;
  const bool disabled = w.disabled;
  // Optional icon prefix (unicode glyph or short tag set via meta kind 0).
  if (!w.icon.empty()) {
    ImGui::TextUnformatted(w.icon.c_str());
    ImGui::SameLine();
  }
  if (disabled)
    ImGui::BeginDisabled(true);
  const std::string label = WidgetLabel(w);
  switch (w.kind) {
  case 0: {
    bool v = w.bval;
    if (ImGui::Checkbox(label.c_str(), &v) && v != w.bval)
      host_impl::Menu_SetBool(w.id, v);
    break;
  }
  case 1: {
    // No min/max is retained host-side; use a drag control.
    int v = w.ival;
    if (ImGui::DragInt(label.c_str(), &v) && v != w.ival)
      host_impl::Menu_SetInt(w.id, v);
    break;
  }
  case 2: {
    float v = w.fval;
    if (ImGui::DragFloat(label.c_str(), &v, 0.01f) && v != w.fval)
      host_impl::Menu_SetFloat(w.id, v);
    break;
  }
  case 3: {
    float col[4];
    const ImVec4 cur = ToImVec4(w.cval);
    col[0] = cur.x;
    col[1] = cur.y;
    col[2] = cur.z;
    col[3] = cur.w;
    if (ImGui::ColorEdit4(label.c_str(), col) &&
        (col[0] != cur.x || col[1] != cur.y || col[2] != cur.z ||
         col[3] != cur.w))
      host_impl::Menu_SetColor(w.id,
                               ToDotaColor({col[0], col[1], col[2], col[3]}));
    break;
  }
  case 4: {
    // Keybind: button shows the bound key, combo edits the trigger mode.
    // Click the button to capture the next key/mouse button (Esc cancels).
    // No ABI setter exists for binds, so edits go straight through
    // g_MenuMtx (same lock the setters use); no callbacks fire under it.
    MenuShellState &sh = Shell();
    const bool capturing = (sh.capturing == w.id);
    std::string btn = std::string(capturing ? "press key..." : VkName(w.vk)) +
                      "###kbbind" + std::to_string(w.id);
    if (ImGui::Button(btn.c_str()))
      sh.capturing = capturing ? 0 : w.id;
    if (capturing) {
      if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
        sh.capturing = 0; // cancel
      } else if (const int32_t vk = ScanPressedVk()) {
        std::lock_guard<std::mutex> lock(g_MenuMtx);
        if (auto it = g_MenuWidgets.find(w.id);
            it != g_MenuWidgets.end() && it->second.kind == 4)
          it->second.vk = vk;
        sh.capturing = 0;
      }
    }
    if (!w.name.empty()) {
      ImGui::SameLine();
      ImGui::TextUnformatted(w.name.c_str());
    }
    const char *modes[2] = {"Hold", "Toggle"};
    int mode = w.key_mode == 1 ? 1 : 0;
    std::string combo_id = "##kbmode" + std::to_string(w.id);
    if (ImGui::Combo(combo_id.c_str(), &mode, modes, 2) &&
        mode != (w.key_mode == 1 ? 1 : 0)) {
      std::lock_guard<std::mutex> lock(g_MenuMtx);
      if (auto it = g_MenuWidgets.find(w.id);
          it != g_MenuWidgets.end() && it->second.kind == 4)
        it->second.key_mode = mode == 1 ? 1 : 0;
    }
    break;
  }
  case 5: {
    if (w.combo_items.empty()) {
      ImGui::TextDisabled("%s: <empty>", w.name.c_str());
      break;
    }
    std::vector<const char *> items;
    items.reserve(w.combo_items.size());
    for (const auto &s : w.combo_items)
      items.push_back(s.c_str());
    int cur = (std::clamp)(w.ival, 0, static_cast<int32_t>(items.size()) - 1);
    if (ImGui::Combo(label.c_str(), &cur, items.data(),
                     static_cast<int>(items.size())) &&
        cur != w.ival)
      host_impl::Menu_SetInt(w.id, cur);
    break;
  }
  case 6: {
    if (w.multi_ids.empty()) {
      ImGui::TextDisabled("%s: <empty>", w.name.c_str());
      break;
    }
    if (ImGui::TreeNode(label.c_str())) {
      for (size_t i = 0; i < w.multi_ids.size() && i < 64; ++i) {
        char item[48]{};
        std::snprintf(item, sizeof(item), "0x%08X##ms%llu_%zu",
                      static_cast<unsigned>(w.multi_ids[i]),
                      static_cast<unsigned long long>(w.id), i);
        const bool selected = ((w.multi_mask >> i) & 1ULL) != 0;
        bool sel = selected;
        if (ImGui::Selectable(item, &sel) && sel != selected) {
          uint64_t mask = w.multi_mask;
          if (sel)
            mask |= (1ULL << i);
          else
            mask &= ~(1ULL << i);
          host_impl::Menu_SetMultiSelectMask(w.id, mask);
        }
      }
      ImGui::TreePop();
    }
    break;
  }
  case 7: {
    if (w.priority_order.empty()) {
      ImGui::TextDisabled("%s: <empty>", w.name.c_str());
      break;
    }
    if (ImGui::TreeNode(label.c_str())) {
      for (size_t i = 0; i < w.priority_order.size(); ++i) {
        char item[48]{};
        std::snprintf(item, sizeof(item), "%zu: 0x%08X", i,
                      static_cast<unsigned>(w.priority_order[i]));
        ImGui::Selectable(item, false);
        ImGui::SameLine();
        char up[32]{}, down[32]{};
        std::snprintf(up, sizeof(up), "Up##%llu_%zu",
                      static_cast<unsigned long long>(w.id), i);
        std::snprintf(down, sizeof(down), "Down##%llu_%zu",
                      static_cast<unsigned long long>(w.id), i);
        if (i > 0 && ImGui::SmallButton(up)) {
          std::vector<dota::Hash32> order = w.priority_order;
          std::swap(order[i - 1], order[i]);
          host_impl::Menu_SetPriorityOrder(w.id, order);
        }
        if (i > 0)
          ImGui::SameLine();
        if (i + 1 < w.priority_order.size() && ImGui::SmallButton(down)) {
          std::vector<dota::Hash32> order = w.priority_order;
          std::swap(order[i], order[i + 1]);
          host_impl::Menu_SetPriorityOrder(w.id, order);
        }
      }
      ImGui::TreePop();
    }
    break;
  }
  case 8: {
    // Button callbacks fire through Menu_SetBool (same path the SDK tests
    // exercise via api->Menu_SetBool(btn.Id(), true)).
    if (ImGui::Button(label.c_str()))
      host_impl::Menu_SetBool(w.id, true);
    break;
  }
  case 9: {
    char buf[256]{};
    std::strncpy(buf, w.text.c_str(), sizeof(buf) - 1);
    if (ImGui::InputText(label.c_str(), buf, sizeof(buf),
                         ImGuiInputTextFlags_EnterReturnsTrue))
      host_impl::Menu_SetText(w.id, buf);
    break;
  }
  default:
    ImGui::TextDisabled("%s: <kind %u>", w.name.c_str(), w.kind);
    break;
  }
  // Tooltip: author tip (meta kind 1) first, then the id/kind line so every
  // widget stays identifiable. Works while disabled too.
  if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal |
                           ImGuiHoveredFlags_AllowWhenDisabled)) {
    if (!w.tip.empty())
      ImGui::SetTooltip("%s", w.tip.c_str());
    else {
      char tip[96]{};
      std::snprintf(tip, sizeof(tip), "id=%llu kind=%u",
                    static_cast<unsigned long long>(w.id), w.kind);
      ImGui::SetTooltip("%s", tip);
    }
  }
  if (disabled)
    ImGui::EndDisabled();
}

void RenderFrameGraph(const char *id = "##framegraph") {
  float ordered[FrameGraph::kCap]{};
  const size_t n = Graph().CopyOrdered(ordered, FrameGraph::kCap);
  if (n != 0)
    ImGui::PlotLines(id, ordered, static_cast<int>(n), 0, nullptr, 0.0f, 50.0f,
                     ImVec2(0.0f, 40.0f));
}

void RenderStatusPage(const MenuFrameSnapshot &snap) {
  const ImGuiIO &io = ImGui::GetIO();
  ImGui::Text("FPS: %.1f (%.2f ms)", io.Framerate,
              io.Framerate > 0.0f ? 1000.0f / io.Framerate : 0.0f);
  ImGui::SameLine();
  RenderFrameGraph();
  ImGui::Text("Game state: %d  time: %.1f  dota: %.1f  tick: %u",
              snap.game_state, snap.game_time, snap.dota_time, snap.tick_count);
  if (snap.local_hero_raw != 0) {
    ImGui::Text("Local hero: 0x%llX  alive: %s  HP: %.0f/%.0f",
                static_cast<unsigned long long>(snap.local_hero_raw),
                snap.local_hero_alive ? "yes" : "no", snap.local_hero_hp,
                snap.local_hero_max_hp);
  } else {
    ImGui::TextDisabled("Local hero: <none>");
  }
  ImGui::Separator();
  ImGui::Text("Units: %zu heroes / %zu creeps", snap.hero_count,
              snap.creep_count);
  ImGui::Text("World: %zu trees / %zu runes / %zu projectiles", snap.tree_count,
              snap.rune_count, snap.projectile_count);
  ImGui::Text("Render calls: %llu",
              static_cast<unsigned long long>(GetRenderCallCount()));
  ImGui::Text("Plugins loaded: %zu", GetModuleManager().PluginCount());
  // SAM-125: статусы плагинов + перезагрузка упавшего из меню.
  {
    std::vector<PluginStatusInfo> plugins;
    GetModuleManager().PluginStatuses(plugins);
    for (const PluginStatusInfo &p : plugins) {
      std::string stem;
      stem.reserve(p.path.size());
      const size_t slash = p.path.find_last_of(L"/\\");
      for (size_t i = (slash == std::wstring::npos) ? 0 : slash + 1;
           i < p.path.size(); ++i) {
        const wchar_t c = p.path[i];
        stem.push_back(c < 128 ? static_cast<char>(c) : '?');
      }
      if (p.faulted) {
        ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f),
                           "FAULTED %s (0x%08X, tick %u)", stem.c_str(),
                           static_cast<unsigned>(p.fault_code),
                           static_cast<unsigned>(p.fault_tick));
        if (!p.report_path.empty()) {
          ImGui::SameLine();
          ImGui::TextDisabled("%s", p.report_path.c_str());
        }
        ImGui::SameLine();
        const std::string btn = "Reload##" + stem;
        if (ImGui::Button(btn.c_str()))
          GetModuleManager().ReloadPlugin(p.path);
      } else if (p.loaded) {
        ImGui::TextDisabled("ok %s", stem.c_str());
      }
    }
  }
  // SAM-123 [R11]: запись replay для выбранного плагина.
  ImGui::Separator();
  ImGui::Text("Replay (R11):");
  if (ReplayIsRecording()) {
    ImGui::SameLine();
    ImGui::TextDisabled("%s -> %s (%u ticks)", ReplayActivePlugin().c_str(),
                        ReplayActivePath().c_str(), ReplayTicksWritten());
    if (ImGui::Button("Stop recording")) {
      ReplayStopRecording();
      ImGui_Notify(1, "replay: recording stopped");
    }
    const std::string err = ReplayLastError();
    if (!err.empty())
      ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "replay: %s",
                         err.c_str());
  } else {
    std::vector<PluginStatusInfo> plugins;
    GetModuleManager().PluginStatuses(plugins);
    std::vector<const char *> names;
    std::string storage;
    for (const PluginStatusInfo &p : plugins) {
      if (!p.loaded || p.faulted)
        continue;
      const size_t slash = p.path.find_last_of(L"/\\");
      std::string stem;
      for (size_t i = (slash == std::wstring::npos) ? slash + 1 : slash + 1;
           i < p.path.size(); ++i) {
        const wchar_t c = p.path[i];
        stem.push_back(c < 128 ? static_cast<char>(c) : '?');
      }
      const size_t dot = stem.find_last_of('.');
      if (dot != std::string::npos)
        stem.resize(dot);
      if (stem.size() > 16)
        stem.resize(16);
      storage.append(stem);
      storage.push_back('\0');
    }
    for (const char *s = storage.c_str(); s < storage.c_str() + storage.size();
         s += std::strlen(s) + 1)
      names.push_back(s);
    static int sel = 0;
    static char path_buf[260] = "fentanyl_replay.fdrp";
    if (!names.empty()) {
      if (sel >= static_cast<int>(names.size()))
        sel = 0;
      ImGui::Combo("Plugin", &sel, names.data(),
                   static_cast<int>(names.size()));
    } else {
      ImGui::TextDisabled("no loaded plugins (record needs a plugin name)");
    }
    ImGui::InputText("File", path_buf, sizeof(path_buf));
    if (ImGui::Button("Start recording") && !names.empty()) {
      const bool ok = ReplayStartRecording(path_buf, names[sel], 0);
      ImGui_Notify(ok ? 1 : 3, ok ? "replay: recording started"
                                   : "replay: failed to start (see log)");
    }
  }
}

void RenderPluginsPage(const MenuTree &tree,
                       const std::vector<MenuWidgetState> &widgets,
                       const char *query) {
  bool any = false;
  for (size_t r : tree.roots) {
    const auto &w = widgets[r];
    if (w.kind == 250) {
      if (!SubtreeVisible(tree, widgets, r, query))
        continue;
      any = true;
      const std::string title = MenuDisplayName(w);
      // Tabs render their children inline; sub-containers use a nested bar.
      if (ImGui::BeginTabItem(title.c_str())) {
        auto it = tree.children.find(w.id);
        bool nested = false;
        if (it != tree.children.end()) {
          for (size_t kid : it->second) {
            if (widgets[kid].kind == 250 &&
                SubtreeVisible(tree, widgets, kid, query)) {
              nested = true;
              break;
            }
          }
        }
        if (nested && !query[0]) {
          std::string bar = "Sub##" + std::to_string(w.id);
          if (ImGui::BeginTabBar(bar.c_str())) {
            for (size_t kid : it->second) {
              const auto &sub = widgets[kid];
              if (sub.kind != 250 || !SubtreeVisible(tree, widgets, kid, query))
                continue;
              if (ImGui::BeginTabItem(MenuDisplayName(sub).c_str())) {
                RenderMenuContainerKids(tree, widgets, sub.id, query, 2);
                ImGui::EndTabItem();
              }
            }
            ImGui::EndTabBar();
          }
          // Leaf widgets directly under the tab.
          for (size_t kid : it->second) {
            const auto &leaf = widgets[kid];
            if (leaf.kind == 250 || !SubtreeVisible(tree, widgets, kid, query))
              continue;
            RenderMenuWidget(leaf);
          }
        } else {
          RenderMenuContainerKids(tree, widgets, w.id, query, 1);
        }
        ImGui::EndTabItem();
      }
    } else {
      if (!SubtreeVisible(tree, widgets, r, query))
        continue;
      any = true;
      RenderMenuWidget(w);
    }
  }
  if (!any)
    ImGui::TextDisabled("No menu widgets registered.");
}

void RenderConfigPage() {
  static char profile[64] = "default";
  static char status[128]{};
  MenuShellState &sh = Shell();

  ImGui::InputText("Profile", profile, sizeof(profile));
  ImGui::SameLine();
  if (ImGui::Button("Save")) {
    const bool ok = host_impl::Config_SaveProfile(profile);
    std::snprintf(status, sizeof(status), "Save '%s': %s", profile,
                  ok ? "ok" : "failed");
    if (ok) {
      std::strncpy(sh.profile, profile, sizeof(sh.profile) - 1);
      ShellMarkDirty();
      ImGui_Notify(1, "Config profile saved");
    } else {
      ImGui_Notify(3, "Config profile save failed");
    }
  }
  ImGui::SameLine();
  if (ImGui::Button("Load")) {
    // Auto-save the currently active profile before switching, so a reload
    // never loses in-session edits.
    if (sh.profile[0] != '\0')
      host_impl::Config_SaveProfile(sh.profile);
    const bool ok = host_impl::Config_LoadProfile(profile);
    std::snprintf(status, sizeof(status), "Load '%s': %s", profile,
                  ok ? "ok" : "failed");
    if (ok) {
      std::strncpy(sh.profile, profile, sizeof(sh.profile) - 1);
      ShellMarkDirty();
      ImGui_Notify(1, "Config profile loaded");
    } else {
      ImGui_Notify(2, "Config profile not found");
    }
  }
  if (status[0])
    ImGui::TextUnformatted(status);
  ImGui::Separator();
  ImGui::Text("Active profile: %s", sh.profile);
  ImGui::TextWrapped("Profiles persist under the Storage layer "
                     "(Config::StorageKey) when a game root is available; "
                     "otherwise they live for the session only.");

  // Menu toggle hotkey (default INSERT), persisted with the layout.
  ImGui::Separator();
  ImGui::Text("Menu hotkey: %s",
              VkName(static_cast<int32_t>(ImGui_ToggleVk())));
  ImGui::SameLine();
  const bool capturing = (sh.capturing == kCaptureMenuHotkey);
  if (ImGui::Button(capturing ? "press key..." : "Change")) {
    sh.capturing = capturing ? 0 : kCaptureMenuHotkey;
  }
  if (capturing) {
    if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
      sh.capturing = 0;
    } else if (const int32_t vk = ScanPressedVk()) {
      ImGui_SetToggleVk(static_cast<uint32_t>(vk));
      sh.capturing = 0;
      ShellMarkDirty();
    }
  }

  // Known profiles with Load/Delete.
  ImGui::Separator();
  ImGui::Text("Saved profiles:");
  std::vector<std::string> names;
  {
    std::lock_guard<std::mutex> lock(g_MenuMtx);
    names.reserve(g_ConfigProfiles.size());
    for (const auto &[name, snap] : g_ConfigProfiles) {
      (void)snap;
      names.push_back(name);
    }
  }
  std::sort(names.begin(), names.end());
  if (names.empty()) {
    ImGui::TextDisabled("<none yet>");
  }
  for (const std::string &name : names) {
    const bool active = (name == sh.profile);
    if (active)
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.4f, 1.0f, 0.5f, 1.0f));
    ImGui::BulletText("%s%s", name.c_str(), active ? "  (active)" : "");
    if (active)
      ImGui::PopStyleColor();
    ImGui::SameLine();
    std::string load_id = "Load##cfg" + name;
    if (ImGui::SmallButton(load_id.c_str())) {
      if (sh.profile[0] != '\0')
        host_impl::Config_SaveProfile(sh.profile);
      if (host_impl::Config_LoadProfile(name.c_str())) {
        std::strncpy(sh.profile, name.c_str(), sizeof(sh.profile) - 1);
        ShellMarkDirty();
        ImGui_Notify(1, "Config profile loaded");
      }
    }
    ImGui::SameLine();
    std::string del_id = "Delete##cfg" + name;
    if (ImGui::SmallButton(del_id.c_str())) {
      {
        std::lock_guard<std::mutex> lock(g_MenuMtx);
        g_ConfigProfiles.erase(name);
      }
      // Overwrite the disk blob with an empty one so a later Load keeps
      // reporting "not found" instead of resurrecting the profile.
      host_impl::Storage_Set(
          static_cast<uint32_t>(dota::Config::StorageKey(name)), nullptr, 0);
      if (active)
        sh.profile[0] = '\0';
      ShellMarkDirty();
      ImGui_Notify(1, "Config profile deleted");
    }
  }
}

void ApplyThemePreset(int preset) {
  // 0 = Dark (defaults), 1 = Light, 2 = HighContrast.
  static constexpr dota::Color kDark[8] = {
      {18, 18, 22, 255},    {230, 230, 235, 255}, {90, 160, 255, 255},
      {220, 70, 70, 255},   {70, 190, 120, 255},  {140, 140, 150, 255},
      {255, 255, 255, 255}, {0, 0, 0, 0},
  };
  static constexpr dota::Color kLight[8] = {
      {235, 235, 238, 255}, {30, 30, 34, 255},  {40, 110, 220, 255},
      {190, 40, 40, 255},   {30, 140, 70, 255}, {120, 120, 130, 255},
      {255, 255, 255, 255}, {0, 0, 0, 0},
  };
  static constexpr dota::Color kHighContrast[8] = {
      {0, 0, 0, 255},       {255, 255, 255, 255}, {255, 220, 0, 255},
      {255, 60, 60, 255},   {60, 255, 120, 255},  {160, 160, 160, 255},
      {255, 255, 255, 255}, {0, 0, 0, 0},
  };
  const dota::Color *src = kDark;
  if (preset == 1)
    src = kLight;
  else if (preset == 2)
    src = kHighContrast;
  for (size_t slot = 0; slot < 8; ++slot)
    host_impl::Menu_SetThemeColor(static_cast<uint8_t>(slot), src[slot]);
}

constexpr dota::Hash32 kThemeProfileSalt = dota::Hash("fenv.imgui.theme");

dota::Hash32 ThemeStorageKey(std::string_view profile) {
  return dota::Config::StorageKey(profile) ^ kThemeProfileSalt;
}

void RenderThemePage(const std::array<dota::Color, 8> &theme) {
  static std::unordered_map<std::string, std::array<dota::Color, 8>>
      s_theme_profiles;
  static char theme_status[128]{};
  MenuShellState &sh = Shell();

  if (ImGui::Button("Dark"))
    ApplyThemePreset(0);
  ImGui::SameLine();
  if (ImGui::Button("Light"))
    ApplyThemePreset(1);
  ImGui::SameLine();
  if (ImGui::Button("HighContrast"))
    ApplyThemePreset(2);
  ImGui::SameLine();
  if (ImGui::Button("Export to profile")) {
    std::array<dota::Color, 8> cur{};
    for (size_t i = 0; i < 8; ++i)
      cur[i] = host_impl::Menu_GetThemeColor(static_cast<uint8_t>(i));
    s_theme_profiles[sh.profile] = cur;
    host_impl::Storage_Set(static_cast<uint32_t>(ThemeStorageKey(sh.profile)),
                           cur.data(), sizeof(cur));
    std::snprintf(theme_status, sizeof(theme_status), "Exported to '%s'",
                  sh.profile);
    ImGui_Notify(1, "Theme exported to profile");
  }
  ImGui::SameLine();
  if (ImGui::Button("Import from profile")) {
    bool ok = false;
    if (auto it = s_theme_profiles.find(sh.profile);
        it != s_theme_profiles.end()) {
      for (size_t i = 0; i < 8; ++i)
        host_impl::Menu_SetThemeColor(static_cast<uint8_t>(i), it->second[i]);
      ok = true;
    } else {
      std::array<dota::Color, 8> disk{};
      size_t used = 0;
      if (host_impl::Storage_Get(
              static_cast<uint32_t>(ThemeStorageKey(sh.profile)), disk.data(),
              sizeof(disk), &used) &&
          used == sizeof(disk)) {
        s_theme_profiles[sh.profile] = disk;
        for (size_t i = 0; i < 8; ++i)
          host_impl::Menu_SetThemeColor(static_cast<uint8_t>(i), disk[i]);
        ok = true;
      }
    }
    std::snprintf(theme_status, sizeof(theme_status), "Import '%s': %s",
                  sh.profile, ok ? "ok" : "missing");
    ImGui_Notify(ok ? 1 : 2, ok ? "Theme imported" : "No exported theme");
  }
  if (theme_status[0])
    ImGui::TextUnformatted(theme_status);
  ImGui::Separator();
  for (size_t slot = 0; slot < theme.size(); ++slot) {
    float col[4];
    const ImVec4 cur = ToImVec4(theme[slot]);
    col[0] = cur.x;
    col[1] = cur.y;
    col[2] = cur.z;
    col[3] = cur.w;
    char id[32]{};
    std::snprintf(id, sizeof(id), "%s##theme%zu", ThemeSlotName(slot), slot);
    if (ImGui::ColorEdit4(id, col) && (col[0] != cur.x || col[1] != cur.y ||
                                       col[2] != cur.z || col[3] != cur.w))
      host_impl::Menu_SetThemeColor(
          static_cast<uint8_t>(slot),
          ToDotaColor({col[0], col[1], col[2], col[3]}));
  }
  if (ImGui::Button("Reset to defaults"))
    ApplyThemePreset(0);
}

void RenderPerfPage() {
  RenderFrameGraph("##perfgraph");
  ImGui::Text("Render calls (telemetry): %llu",
              static_cast<unsigned long long>(GetRenderCallCount()));
  ImGui::Text(
      "line2d: %llu  rect: %llu  gradient: %llu",
      static_cast<unsigned long long>(
          g_RenderTelemetry.line2d_calls.load(std::memory_order_relaxed)),
      static_cast<unsigned long long>(
          g_RenderTelemetry.rect_outline_calls.load(std::memory_order_relaxed)),
      static_cast<unsigned long long>(
          g_RenderTelemetry.gradient_rect_calls.load(
              std::memory_order_relaxed)));
  ImGui::Text(
      "arc2d: %llu  poly2d: %llu  poly3d: %llu  icons: %llu",
      static_cast<unsigned long long>(
          g_RenderTelemetry.arc2d_calls.load(std::memory_order_relaxed)),
      static_cast<unsigned long long>(
          g_RenderTelemetry.polyline2d_calls.load(std::memory_order_relaxed)),
      static_cast<unsigned long long>(
          g_RenderTelemetry.polyline3d_calls.load(std::memory_order_relaxed)),
      static_cast<unsigned long long>(
          g_RenderTelemetry.draw_icon_calls.load(std::memory_order_relaxed)));
  ImGui::Text(
      "clip push/pop: %llu/%llu  depth: %u",
      static_cast<unsigned long long>(
          g_RenderTelemetry.clip_push_calls.load(std::memory_order_relaxed)),
      static_cast<unsigned long long>(
          g_RenderTelemetry.clip_pop_calls.load(std::memory_order_relaxed)),
      g_RenderTelemetry.clip_depth.load(std::memory_order_relaxed));
  {
    std::lock_guard<std::mutex> lock(g_RenderTelemetry.mtx);
    ImGui::Text("global alpha: %.2f", g_RenderTelemetry.global_alpha);
  }
  if (const ImDrawData *dd = ImGui::GetDrawData()) {
    size_t vtx = 0, idx = 0, cmds = 0;
    for (int n = 0; n < dd->CmdListsCount; ++n) {
      vtx += dd->CmdLists[n]->VtxBuffer.Size;
      idx += dd->CmdLists[n]->IdxBuffer.Size;
      cmds += dd->CmdLists[n]->CmdBuffer.Size;
    }
    ImGui::Text("ImGui draw: %zu verts / %zu idx / %zu cmds "
                "(%d lists, %dx%d)",
                vtx, idx, cmds, dd->CmdListsCount,
                static_cast<int>(dd->DisplaySize.x),
                static_cast<int>(dd->DisplaySize.y));
  }
  // SAM-147: нагрузка плагинов и счётчики пула. Снапшот собирается только
  // здесь (страница открыта ⇒ при закрытой стоимость нулевая), кэш 500мс.
  ImGui::Separator();
  ImGui::TextUnformatted("Pool load (per plugin)");
  static PoolTraceOwnersSnapshot perf_snap{};
  static double perf_snap_at = -1.0;
  {
    const double now = ImGui::GetTime();
    if (perf_snap_at < 0.0 || now - perf_snap_at > 0.5) {
      perf_snap = g_JobSystem.SnapshotPoolTraceOwners();
      perf_snap_at = now;
    }
  }
  {
    const PoolTraceCountersSnapshot &c = perf_snap.counters;
    ImGui::Text("steals: %llu  parks: %llu  wakes: %llu  "
                "injector overflows: %llu",
                static_cast<unsigned long long>(c.steals),
                static_cast<unsigned long long>(c.parks),
                static_cast<unsigned long long>(c.wakes),
                static_cast<unsigned long long>(c.injector_overflows));
    ImGui::Text("arena: %llu / %llu bytes  tick: %u  budget: %.2f ms",
                static_cast<unsigned long long>(perf_snap.arena_used),
                static_cast<unsigned long long>(perf_snap.arena_cap),
                perf_snap.pool_tick,
                static_cast<double>(perf_snap.tick_budget_ns) / 1e6);
  }
  if (!PoolTraceEnabled())
    ImGui::TextDisabled("(pool trace off — per-task timings unavailable)");
  for (const PoolTraceOwnerRow &row : perf_snap.rows) {
    const char *mod = GetModuleManager().ModuleNameForOwner(row.owner);
    char name[64]{};
    if (mod != nullptr)
      std::snprintf(name, sizeof(name), "%s", mod);
    else
      std::snprintf(name, sizeof(name), "owner#%llx",
                    static_cast<unsigned long long>(row.owner));
    if (row.over_budget)
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.3f, 0.3f, 1.0f));
    ImGui::Text("%s  cpu/tick %.3fms  p50 %.3fms  p99 %.3fms  "
                "q [%u %u %u]  rej %llu  def %llu  late %llu (+%llu ticks)  "
                "quota %llu/%llu",
                name, row.cpu_per_tick_ns / 1e6,
                static_cast<double>(row.p50_ns) / 1e6,
                static_cast<double>(row.p99_ns) / 1e6, row.queued[0],
                row.queued[1], row.queued[2],
                static_cast<unsigned long long>(row.admission_rejects),
                static_cast<unsigned long long>(row.deferred),
                static_cast<unsigned long long>(row.late),
                static_cast<unsigned long long>(row.late_ticks),
                static_cast<unsigned long long>(row.quota_used),
                static_cast<unsigned long long>(row.quota_limit));
    if (row.over_budget)
      ImGui::PopStyleColor();
  }
  // SAM-119: запись трейса пула для ui.perfetto.dev. Кольца пишутся всегда
  // (когда трейс включён), кнопка фиксирует 10-секундное окно [t0, now] и
  // выгружает его через ExportPoolTraceChromeJson. Только кнопка и путь.
  // SAM-119: задачи подписываются именем модуля (owner_token → имя), а не
  // owner#hex: резолвер берёт имя из ModuleManager, экспорт копирует сразу.
  auto trace_owner_name = [](uint64_t owner) -> const char * {
    return GetModuleManager().ModuleNameForOwner(owner);
  };
  ImGui::Separator();
  ImGui::TextUnformatted("Pool trace (Perfetto)");
  static char trace_path[260] = "pool_trace.json";
  static char trace_status[256]{};
  static bool trace_rec = false;
  static uint64_t trace_t0 = 0;
  static double trace_wall_t0 = 0.0;
  ImGui::InputText("Trace file", trace_path, sizeof(trace_path));
  if (!trace_rec) {
    if (ImGui::Button("Record trace 10s")) {
      EnsurePoolTraceCalibrated();
      if (!PoolTraceEnabled())
        SetPoolTraceEnabled(true);
      trace_t0 = PoolTraceRing::ReadTsc();
      trace_wall_t0 = ImGui::GetTime();
      trace_rec = true;
      trace_status[0] = '\0';
    }
  } else {
    const double elapsed = ImGui::GetTime() - trace_wall_t0;
    ImGui::Text("Recording... %.1f s / 10 s", elapsed);
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) {
      trace_rec = false;
      std::snprintf(trace_status, sizeof(trace_status), "Cancelled.");
    } else if (elapsed >= 10.0) {
      trace_rec = false;
      const long long n = ExportPoolTraceChromeJson(
          trace_path, +trace_owner_name, trace_t0, PoolTraceRing::ReadTsc());
      if (n < 0) {
        std::snprintf(trace_status, sizeof(trace_status),
                      "Export failed: '%s'.", trace_path);
      } else {
        std::snprintf(trace_status, sizeof(trace_status),
                      "Wrote %lld events to '%s' (open in ui.perfetto.dev).", n,
                      trace_path);
      }
    }
  }
  if (trace_status[0] != '\0')
    ImGui::TextWrapped("%s", trace_status);
  // SAM-117: замерочный отчёт о потоках процесса (Source 2, §2.4): перечисление
  // потоков, имена, модуль стартового адреса, CPU-циклы с привязкой к тикам.
  // Сессия 10 с идёт в фоне (UI не блокируется), таблица — в лог хоста.
  ImGui::Separator();
  ImGui::TextUnformatted("Thread profile (Source 2)");
  static char thread_status[256]{};
  if (ImGui::Button("Record thread profile 10s")) {
    g_JobSystem.StartThreadProfile();
    std::snprintf(thread_status, sizeof(thread_status),
                  "Profiling 10s in background; table goes to host log "
                  "(OutputDebugString).");
  }
  if (thread_status[0] != '\0')
    ImGui::TextWrapped("%s", thread_status);
}

void RenderAboutPage() {
  const ImGuiIO &io = ImGui::GetIO();
  ImGui::TextUnformatted("Fentanyl ImGui overlay (host-DLL only)");
  ImGui::Text("ImGui version: %s", ImGui::GetVersion());
  ImGui::Text("Platform backend: %s",
              io.BackendPlatformName ? io.BackendPlatformName : "<none>");
  ImGui::Text("Renderer backend: %s",
              io.BackendRendererName ? io.BackendRendererName : "<none>");
  ImGui::Text("Menu hotkey: %s (configurable in Config)",
              VkName(static_cast<int32_t>(ImGui_ToggleVk())));
  ImGui::Separator();
  ImGui::TextWrapped("Toggle this menu with the configured hotkey. "
                     "Live swapchain rendering is UNVERIFIED in headless CI; "
                     "headless mode draws with the default font atlas only.");
}

} // namespace

void ApplyImGuiTheme() {
  if (ImGui::GetCurrentContext() == nullptr)
    return;
  std::array<dota::Color, 8> theme{};
  {
    std::lock_guard<std::mutex> lock(g_MenuMtx);
    theme = g_Theme;
  }
  ImGuiStyle &st = ImGui::GetStyle();
  ImGui::StyleColorsDark();
  st.Colors[ImGuiCol_WindowBg] = ToImVec4(theme[0]);
  st.Colors[ImGuiCol_ChildBg] = ToImVec4(theme[0]);
  st.Colors[ImGuiCol_PopupBg] = ToImVec4(theme[0]);
  st.Colors[ImGuiCol_Text] = ToImVec4(theme[1]);
  st.Colors[ImGuiCol_TextDisabled] = ToImVec4(theme[5]);
  const ImVec4 accent = ToImVec4(theme[2]);
  const ImVec4 accent_active = {accent.x * 0.8f, accent.y * 0.8f,
                                accent.z * 0.8f, accent.w};
  st.Colors[ImGuiCol_Button] = accent;
  st.Colors[ImGuiCol_ButtonHovered] = accent;
  st.Colors[ImGuiCol_ButtonActive] = accent_active;
  st.Colors[ImGuiCol_Header] = accent;
  st.Colors[ImGuiCol_HeaderHovered] = accent;
  st.Colors[ImGuiCol_HeaderActive] = accent_active;
  st.Colors[ImGuiCol_TabActive] = accent;
  st.Colors[ImGuiCol_TabHovered] = accent;
  st.Colors[ImGuiCol_CheckMark] = accent;
  st.Colors[ImGuiCol_SliderGrab] = accent;
  st.Colors[ImGuiCol_SliderGrabActive] = accent_active;
  st.Colors[ImGuiCol_FrameBgHovered] = accent;
  // DPI scale from the current display height (1080p baseline).
  const float scale = ImGui::GetIO().DisplaySize.y > 0.0f
                          ? ImGui::GetIO().DisplaySize.y / 1080.0f
                          : 1.0f;
  const float s = (std::clamp)(scale, 0.75f, 2.0f);
  st.FramePadding = {4.0f * s, 3.0f * s};
  st.ItemSpacing = {8.0f * s, 4.0f * s};
  st.WindowPadding = {8.0f * s, 8.0f * s};
  ImGui::GetIO().FontGlobalScale = s;
}

const char *TabName(int tab) {
  switch (tab) {
  case 0:
    return "Status";
  case 1:
    return "Plugins";
  case 2:
    return "Config";
  case 3:
    return "Theme";
  case 4:
    return "Perf";
  default:
    return "About";
  }
}


// SAM-127 round 2: in-game inspectors (entity + plugin), drawn inside the
// host menu frame when the DevTools inspector flag is set. Entity reads reuse
// SEH-guarded host_impl verbs (read-only: entity writes are out of scope);
// plugin edits are queued and flushed between ticks. Release: no-op.
#ifdef NDEBUG
inline void RenderEntityAndPluginInspectors() {}
#else
namespace {
void InspectorHexDump(char *dst, size_t cap, const uint8_t *bytes, size_t n) {
  size_t p = 0;
  for (size_t i = 0; i < n && p + 3 < cap; ++i)
    p += static_cast<size_t>(std::snprintf(dst + p, cap - p, "%02x", bytes[i]));
  dst[p] = '\0';
}
} // namespace
inline void RenderEntityAndPluginInspectors() {
  if (!host_impl::DevTools_IsInspectorOpen())
    return;
  static char s_entity_filter[64] = {};
  if (ImGui::Begin("Entity Inspector")) {
    // SAM-217: debug-overlay switch (plan_v3 U-11) — plugin Render_* verbs
    // draw only while on; inside the inspector window (not the implicit
    // Debug##Default fallback window), headless/tests read it from JSON.
    bool overlays = host_impl::DebugOverlays_IsEnabled();
    if (ImGui::Checkbox("Debug overlays", &overlays))
      host_impl::DebugOverlays_SetEnabled(overlays);
    const dota::Handle picked = host_impl::Inspector_PickUnitUnderCursor();
    if (!picked.IsValid()) {
      ImGui::TextUnformatted("no unit under cursor");
    } else {
      dota::InspectorClassInfo ci{};
      if (host_impl::Inspector_GetEntityClass(picked, &ci))
        ImGui::Text("%s fields: %u", ci.class_name, ci.field_count);
      ImGui::InputText("search", s_entity_filter, sizeof(s_entity_filter));
      const size_t n = host_impl::Inspector_GetEntityFieldCount(picked);
      for (size_t i = 0; i < n; ++i) {
        dota::InspectorFieldInfo fi{};
        if (!host_impl::Inspector_GetEntityFieldAt(picked, i, &fi))
          continue;
        if (!host_impl::Inspector_MatchFieldFilter(fi.name, s_entity_filter))
          continue;
        ImGui::BulletText("%s : %s", fi.name, fi.type);
        if (fi.has_value) {
          char val[64] = {};
          switch (fi.kind) {
          case dota::InspectorFieldKind::Bool:
            std::snprintf(val, sizeof(val), "%s",
                          fi.value[0] ? "true" : "false");
            break;
          case dota::InspectorFieldKind::Int: {
            int64_t v = 0;
            std::memcpy(&v, fi.value, fi.value_size);
            if (fi.value_size < 8 && (fi.value[fi.value_size - 1] & 0x80) != 0)
              v |= (~0LL << (fi.value_size * 8));
            std::snprintf(val, sizeof(val), "%lld", (long long)v);
            break;
          }
          case dota::InspectorFieldKind::UInt: {
            uint64_t v = 0;
            std::memcpy(&v, fi.value, fi.value_size);
            std::snprintf(val, sizeof(val), "%llu", (unsigned long long)v);
            break;
          }
          case dota::InspectorFieldKind::Float:
            if (fi.value_size == 8) {
              double d = 0;
              std::memcpy(&d, fi.value, 8);
              std::snprintf(val, sizeof(val), "%f", d);
            } else {
              float f = 0;
              std::memcpy(&f, fi.value, 4);
              std::snprintf(val, sizeof(val), "%f", (double)f);
            }
            break;
          default:
            InspectorHexDump(val, sizeof(val), fi.value, fi.value_size);
            break;
          }
          ImGui::SameLine();
          ImGui::TextUnformatted(val);
        }
      }
      const size_t nm = host_impl::Inspector_GetModifierCount(picked);
      if (nm > 0 && ImGui::CollapsingHeader("modifiers")) {
        for (size_t i = 0; i < nm; ++i) {
          char nb[64] = {};
          float dur = 0;
          int32_t st = 0;
          bool deb = false;
          if (!host_impl::Inspector_GetModifierAt(picked, i, nb, sizeof(nb),
                                                 &dur, &st, &deb))
            continue;
          ImGui::BulletText("%s stacks=%d dur=%.1f%s", nb, st, (double)dur,
                            deb ? " debuff" : "");
        }
      }
      dota::Handle abuf[32]{};
      const size_t na = host_impl::NPC_GetAbilities(picked, abuf, 32);
      if (na > 0 && ImGui::CollapsingHeader("abilities")) {
        for (size_t i = 0; i < na && i < 32; ++i) {
          const std::string_view anm = host_impl::Ability_GetName(abuf[i]);
          char anb[64] = {};
          const size_t alen = anm.size() < sizeof(anb) - 1 ? anm.size() : sizeof(anb) - 1;
          std::memcpy(anb, anm.data(), alen);
          const int32_t lvl = host_impl::Ability_GetLevel(abuf[i]);
          ImGui::BulletText("%s level=%d", anb, lvl);
          const size_t ns = host_impl::Inspector_GetAbilitySpecialKeyCount(abuf[i]);
          for (size_t k = 0; k < ns; ++k) {
            dota::Hash32 kh = 0;
            if (!host_impl::Inspector_GetAbilitySpecialKeyAt(abuf[i], k, &kh))
              continue;
            const float sv = host_impl::Inspector_EvalAbilitySpecial(abuf[i], kh, lvl);
            ImGui::BulletText("special %08x = %.2f", kh, (double)sv);
          }
        }
      }
    }
  }
  ImGui::End();
  static char s_plugin_filter[64] = {};
  static uint32_t s_plugin_hash = 0;
  if (ImGui::Begin("Plugin Inspector")) {
    const size_t np = host_impl::Inspector_GetPluginCount();
    for (size_t i = 0; i < np; ++i) {
      dota::InspectorPluginInfo pi{};
      if (!host_impl::Inspector_GetPluginAt(i, &pi))
        continue;
      if (s_plugin_hash == 0)
        s_plugin_hash = pi.hash;
      char lbl[96] = {};
      std::snprintf(lbl, sizeof(lbl), "%s##plug%08x", pi.name, pi.hash);
      if (ImGui::Selectable(lbl, pi.hash == s_plugin_hash))
        s_plugin_hash = pi.hash;
    }
    if (s_plugin_hash != 0) {
      ImGui::InputText("search", s_plugin_filter, sizeof(s_plugin_filter));
      const size_t nf = host_impl::Inspector_GetPluginFieldCount(s_plugin_hash);
      for (size_t i = 0; i < nf; ++i) {
        dota::InspectorFieldDesc fd{};
        if (!host_impl::Inspector_GetPluginFieldAt(s_plugin_hash, i, &fd))
          continue;
        if (!host_impl::Inspector_MatchFieldFilter(fd.name, s_plugin_filter))
          continue;
        size_t nl = 0;
        while (nl < sizeof(fd.name) && fd.name[nl] != '\0')
          ++nl;
        const dota::Hash32 fh =
            dota::Hash(std::string_view(fd.name, nl));
        ImGui::PushID((int)i);
        if (fd.kind == dota::InspectorFieldKind::Bool && fd.size == 1) {
          uint8_t b = 0;
          bool cur = false;
          if (host_impl::Inspector_ReadPluginField(s_plugin_hash, fh, &b, 1))
            cur = b != 0;
          if (ImGui::Checkbox(fd.name, &cur)) {
            const uint8_t v = cur ? 1u : 0u;
            host_impl::Inspector_QueuePluginEdit(s_plugin_hash, fh, &v, 1);
          }
        } else if ((fd.kind == dota::InspectorFieldKind::Int ||
                    fd.kind == dota::InspectorFieldKind::UInt) &&
                   fd.size >= 1 && fd.size <= 8) {
          uint8_t raw[8] = {};
          int64_t v = 0;
          if (host_impl::Inspector_ReadPluginField(s_plugin_hash, fh, raw, fd.size)) {
            std::memcpy(&v, raw, fd.size);
            if (fd.kind == dota::InspectorFieldKind::Int && fd.size < 8 &&
                (raw[fd.size - 1] & 0x80) != 0)
              v |= (~0LL << (fd.size * 8));
          }
          ImGui::Text("%s = %lld", fd.name, (long long)v);
          ImGui::SameLine();
          if (ImGui::Button("+")) {
            ++v;
            std::memcpy(raw, &v, fd.size);
            host_impl::Inspector_QueuePluginEdit(s_plugin_hash, fh, raw, fd.size);
          }
          ImGui::SameLine();
          if (ImGui::Button("-")) {
            --v;
            std::memcpy(raw, &v, fd.size);
            host_impl::Inspector_QueuePluginEdit(s_plugin_hash, fh, raw, fd.size);
          }
        } else if (fd.kind == dota::InspectorFieldKind::Float && fd.size == 4) {
          float f = 0;
          host_impl::Inspector_ReadPluginField(s_plugin_hash, fh, &f, 4);
          ImGui::Text("%s = %.3f", fd.name, (double)f);
          ImGui::SameLine();
          if (ImGui::Button("+")) {
            f += 0.1f;
            host_impl::Inspector_QueuePluginEdit(s_plugin_hash, fh, &f, 4);
          }
          ImGui::SameLine();
          if (ImGui::Button("-")) {
            f -= 0.1f;
            host_impl::Inspector_QueuePluginEdit(s_plugin_hash, fh, &f, 4);
          }
        } else {
          uint8_t raw[8] = {};
          char hex[32] = {};
          if (fd.size <= 8 &&
              host_impl::Inspector_ReadPluginField(s_plugin_hash, fh, raw, fd.size))
            InspectorHexDump(hex, sizeof(hex), raw, fd.size);
          ImGui::Text("%s [%u] %s", fd.name, fd.size, hex);
        }
        ImGui::PopID();
      }
    }
  }
  ImGui::End();
  // SAM-217 U-03/R-16: Tasks window — suspended coroutine async stacks
  // (co_await file:line chains published via fn::AsyncStackTrace).
  if (ImGui::Begin("Tasks")) {
    const size_t nt = host_impl::Inspector_TaskStackCount();
    if (nt == 0) {
      ImGui::TextDisabled("(no suspended coroutine tasks)");
    }
    for (size_t i = 0; i < nt; ++i) {
      host_impl::InspectorTaskView tv{};
      host_impl::InspectorTaskFrameInfo frames[16]{};
      if (!host_impl::Inspector_TaskStackAt(i, &tv, frames, 16))
        continue;
      ImGui::PushID(static_cast<int>(i));
      ImGui::Text("task %016llx owner %016llx (%u frame(s))",
                  static_cast<unsigned long long>(tv.task_key),
                  static_cast<unsigned long long>(tv.owner),
                  tv.frame_count);
      const size_t nf = tv.frame_count < 16 ? tv.frame_count : 16;
      for (size_t k = 0; k < nf; ++k) {
        const char *f = frames[k].file[0] != '\0' ? frames[k].file : "?";
        ImGui::BulletText("%s:%u", f, frames[k].line);
      }
      ImGui::PopID();
    }
  }
  ImGui::End();
}
#endif

void RenderMenuImGui() {
  if (ImGui::GetCurrentContext() == nullptr)
    return;
  RenderEntityAndPluginInspectors();
  ShellRestoreOnce();
  MenuShellState &sh = Shell();
  Graph().Push(ImGui::GetIO().DeltaTime);

  const MenuFrameSnapshot snap = SnapMenuFrame();
  const MenuTree tree = BuildMenuTree(snap.widgets);

  // Pull (but do not consume) the current toasts for the bell + overlay.
  ImGuiToast toasts[16]{};
  const size_t toast_count = ImGui_PullToasts(toasts, 16);

  // Window placement: restored geometry wins; otherwise FirstUseEver.
  if (sh.has_geom) {
    ImGui::SetNextWindowPos(ImVec2(sh.pos_x, sh.pos_y), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(sh.size_x, sh.size_y),
                             ImGuiCond_FirstUseEver);
  } else {
    ImGui::SetNextWindowSize(ImVec2(920, 660), ImGuiCond_FirstUseEver);
  }
  if (!ImGui::Begin("Fentanyl", nullptr, ImGuiWindowFlags_MenuBar)) {
    ImGui::End();
    return;
  }

  // ---- Menu bar: File / View / Help ----
  if (ImGui::BeginMenuBar()) {
    if (ImGui::BeginMenu("File")) {
      if (ImGui::MenuItem("Save layout now")) {
        ShellSaveNow();
        ImGui_Notify(1, "Layout saved");
      }
      if (ImGui::MenuItem("Reset layout")) {
        sh.has_geom = false;
        sh.tab = 0;
        sh.tab_select_pending = true;
        ShellMarkDirty();
      }
      if (ImGui::MenuItem("Hide menu")) {
        ImGui_SetMenuVisible(false);
        ShellMarkDirty();
      }
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View")) {
      for (int t = 0; t < 6; ++t) {
        if (ImGui::MenuItem(TabName(t), nullptr, sh.tab == t)) {
          sh.tab = t;
          sh.tab_select_pending = true;
          ShellMarkDirty();
        }
      }
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Help")) {
      if (ImGui::MenuItem("About")) {
        sh.tab = 5;
        sh.tab_select_pending = true;
        ShellMarkDirty();
      }
      ImGui::EndMenu();
    }
    ImGui::EndMenuBar();
  }

  // ---- Top bar: FPS + frame graph, game state, search, bell ----
  const ImGuiIO &io = ImGui::GetIO();
  ImGui::Text("FPS %.1f | game %.1fs | tick %u | render %llu | plugins %zu",
              io.Framerate, snap.game_time, snap.tick_count,
              static_cast<unsigned long long>(GetRenderCallCount()),
              GetModuleManager().PluginCount());
  {
    float ordered[FrameGraph::kCap]{};
    const size_t n = Graph().CopyOrdered(ordered, FrameGraph::kCap);
    if (n != 0) {
      ImGui::SameLine();
      ImGui::PlotLines("##topfps", ordered, static_cast<int>(n), 0, nullptr,
                       0.0f, 50.0f, ImVec2(120.0f, 0.0f));
    }
  }
  // Search: Ctrl+F focuses, Esc clears + releases capture.
  if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_F, false))
    ImGui::SetKeyboardFocusHere(-1);
  ImGui::SetNextItemWidth(180.0f);
  static char search[128]{};
  ImGui::InputTextWithHint("##menusearch", "Search menu... (Ctrl+F)", search,
                           sizeof(search));
  if (ImGui::IsItemFocused() && ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
    search[0] = '\0';
    ImGui::SetWindowFocus(nullptr); // release keyboard capture
  }
  // Notifications bell with popup listing; clicking a toast dismisses all.
  ImGui::SameLine();
  char bell[32]{};
  std::snprintf(bell, sizeof(bell), "Bell (%zu)###bell", toast_count);
  if (ImGui::Button(bell))
    ImGui::OpenPopup("Notifications");
  if (ImGui::BeginPopup("Notifications")) {
    if (toast_count == 0) {
      ImGui::TextDisabled("No notifications.");
    }
    for (size_t i = 0; i < toast_count; ++i) {
      const char *lvl = toasts[i].level == 1   ? "[ok] "
                        : toasts[i].level == 2 ? "[warn] "
                        : toasts[i].level == 3 ? "[ERR] "
                                               : "[info] ";
      if (ImGui::Selectable((std::string(lvl) + toasts[i].text).c_str()))
        ImGui_DismissToasts();
    }
    ImGui::EndPopup();
  }
  ImGui::Separator();

  if (ImGui::BeginTabBar("FentanylTabs")) {
    for (int t = 0; t < 6; ++t) {
      ImGuiTabItemFlags flags = ImGuiTabItemFlags_None;
      if (sh.tab_select_pending && sh.tab == t)
        flags |= ImGuiTabItemFlags_SetSelected;
      if (ImGui::BeginTabItem(TabName(t), nullptr, flags)) {
        if (sh.tab != t) {
          sh.tab = t;
          ShellMarkDirty();
        }
        switch (t) {
        case 0:
          RenderStatusPage(snap);
          break;
        case 1:
          RenderPluginsPage(tree, snap.widgets, search);
          break;
        case 2:
          RenderConfigPage();
          break;
        case 3:
          RenderThemePage(snap.theme);
          break;
        case 4:
          RenderPerfPage();
          break;
        default:
          RenderAboutPage();
          break;
        }
        ImGui::EndTabItem();
      }
    }
    ImGui::EndTabBar();
  }
  sh.tab_select_pending = false;

  // ---- Toasts: top-right overlay, click any to dismiss ----
  if (toast_count != 0) {
    const ImVec2 vp = ImGui::GetMainViewport()->WorkPos;
    const ImVec2 vsz = ImGui::GetMainViewport()->WorkSize;
    ImGui::SetNextWindowPos(ImVec2(vp.x + vsz.x - 330.0f, vp.y + 30.0f),
                            ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(310.0f, 0.0f), ImGuiCond_Always);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.08f, 0.08f, 0.1f, 0.92f));
    if (ImGui::Begin("##toasts", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                         ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_NoSavedSettings |
                         ImGuiWindowFlags_AlwaysAutoResize)) {
      for (size_t i = 0; i < toast_count; ++i) {
        ImVec4 col(0.7f, 0.7f, 0.7f, 1.0f);
        const char *lvl = "info";
        if (toasts[i].level == 1) {
          col = ImVec4(0.4f, 1.0f, 0.5f, 1.0f);
          lvl = "ok";
        } else if (toasts[i].level == 2) {
          col = ImVec4(1.0f, 0.85f, 0.3f, 1.0f);
          lvl = "warn";
        } else if (toasts[i].level == 3) {
          col = ImVec4(1.0f, 0.4f, 0.4f, 1.0f);
          lvl = "error";
        }
        ImGui::PushStyleColor(ImGuiCol_Text, col);
        ImGui::BulletText("[%s] %s", lvl, toasts[i].text);
        ImGui::PopStyleColor();
      }
      if (ImGui::IsWindowHovered() &&
          ImGui::IsMouseClicked(ImGuiMouseButton_Left))
        ImGui_DismissToasts();
    }
    ImGui::End();
    ImGui::PopStyleColor();
  }

  // Persist geometry/tab when they moved (throttled inside).
  {
    const ImVec2 wp = ImGui::GetWindowPos();
    const ImVec2 wsz = ImGui::GetWindowSize();
    ImGui::End();
    ShellMaybeSave(wp.x, wp.y, wsz.x, wsz.y);
  }
}

} // namespace host
