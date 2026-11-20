// Included at global scope at the end of schema_bridge.cpp.
// Implements host::RenderMenuImGui / host::ApplyImGuiTheme: draws the
// retained Menu_* widget tree with Dear ImGui. All state is snapshotted
// under g_MenuMtx first; the frame itself runs lock-free and pushes edits
// back through the host_impl::Menu_Set* setters (which fire callbacks).

#include "imgui.h"

#include <algorithm>
#include <array>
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
    // No ABI setter exists for binds, so mode edits go straight through
    // g_MenuMtx (same lock the setters use).
    std::string btn =
        std::string(VkName(w.vk)) + "###kbbind" + std::to_string(w.id);
    ImGui::Button(btn.c_str());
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
  if (!disabled && ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
    char tip[96]{};
    std::snprintf(tip, sizeof(tip), "id=%llu kind=%u",
                  static_cast<unsigned long long>(w.id), w.kind);
    ImGui::SetTooltip("%s", tip);
  }
  if (disabled)
    ImGui::EndDisabled();
}

void RenderStatusPage(const MenuFrameSnapshot &snap) {
  const ImGuiIO &io = ImGui::GetIO();
  ImGui::Text("FPS: %.1f (%.2f ms)", io.Framerate,
              io.Framerate > 0.0f ? 1000.0f / io.Framerate : 0.0f);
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
  ImGui::InputText("Profile", profile, sizeof(profile));
  if (ImGui::Button("Save")) {
    const bool ok = host_impl::Config_SaveProfile(profile);
    std::snprintf(status, sizeof(status), "Save '%s': %s", profile,
                  ok ? "ok" : "failed");
  }
  ImGui::SameLine();
  if (ImGui::Button("Load")) {
    const bool ok = host_impl::Config_LoadProfile(profile);
    std::snprintf(status, sizeof(status), "Load '%s': %s", profile,
                  ok ? "ok" : "failed");
  }
  if (status[0])
    ImGui::TextUnformatted(status);
  ImGui::Separator();
  ImGui::TextWrapped("Profiles persist under the Storage layer "
                     "(Config::StorageKey) when a game root is available; "
                     "otherwise they live for the session only.");
}

void RenderThemePage(const std::array<dota::Color, 8> &theme) {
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
  if (ImGui::Button("Reset to defaults")) {
    const dota::Color defaults[8] = {
        {18, 18, 22, 255},    {230, 230, 235, 255}, {90, 160, 255, 255},
        {220, 70, 70, 255},   {70, 190, 120, 255},  {140, 140, 150, 255},
        {255, 255, 255, 255}, {0, 0, 0, 0},
    };
    for (size_t slot = 0; slot < 8; ++slot)
      host_impl::Menu_SetThemeColor(static_cast<uint8_t>(slot), defaults[slot]);
  }
}

void RenderPerfPage() {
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
}

void RenderAboutPage() {
  const ImGuiIO &io = ImGui::GetIO();
  ImGui::TextUnformatted("Fentanyl ImGui overlay (host-DLL only)");
  ImGui::Text("ImGui version: %s", ImGui::GetVersion());
  ImGui::Text("Platform backend: %s",
              io.BackendPlatformName ? io.BackendPlatformName : "<none>");
  ImGui::Text("Renderer backend: %s",
              io.BackendRendererName ? io.BackendRendererName : "<none>");
  ImGui::Separator();
  ImGui::TextWrapped("Toggle this menu with INSERT. "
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
}

void RenderMenuImGui() {
  if (ImGui::GetCurrentContext() == nullptr)
    return;
  const MenuFrameSnapshot snap = SnapMenuFrame();
  const MenuTree tree = BuildMenuTree(snap.widgets);
  // Window position/size persistence is intentionally not implemented (P0):
  // ImGui manages placement; FirstUseEver gives a sane default.
  ImGui::SetNextWindowSize(ImVec2(920, 660), ImGuiCond_FirstUseEver);
  if (!ImGui::Begin("Fentanyl")) {
    ImGui::End();
    return;
  }
  const ImGuiIO &io = ImGui::GetIO();
  ImGui::Text("FPS %.1f | game %.1fs | tick %u | render %llu | plugins %zu",
              io.Framerate, snap.game_time, snap.tick_count,
              static_cast<unsigned long long>(GetRenderCallCount()),
              GetModuleManager().PluginCount());
  static char search[128]{};
  ImGui::SameLine();
  ImGui::SetNextItemWidth(220.0f);
  ImGui::InputTextWithHint("##menusearch", "Search menu...", search,
                           sizeof(search));
  ImGui::Separator();
  if (ImGui::BeginTabBar("FentanylTabs")) {
    if (ImGui::BeginTabItem("Status")) {
      RenderStatusPage(snap);
      ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Plugins")) {
      RenderPluginsPage(tree, snap.widgets, search);
      ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Config")) {
      RenderConfigPage();
      ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Theme")) {
      RenderThemePage(snap.theme);
      ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Perf")) {
      RenderPerfPage();
      ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("About")) {
      RenderAboutPage();
      ImGui::EndTabItem();
    }
    ImGui::EndTabBar();
  }
  ImGui::End();
}

} // namespace host
