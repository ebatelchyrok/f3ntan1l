// Dear ImGui runtime for the host DLL (host-only: CRT/STL permitted, never
// linked into COFF .obj plugins). Headless-capable: with a null swapchain no
// Win32/DX11 backends are initialized and frames run off Render_ScreenSize().

#include "host_core.hpp"

#include "backends/imgui_impl_dx11.h"
#include "backends/imgui_impl_win32.h"
#include "imgui.h"

#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <mutex>
#include <thread>

// ImGui_ImplWin32_WndProcHandler is intentionally declared (not included)
// in imgui_impl_win32.h; forward-declare it for the live path.
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd,
                                                             UINT msg,
                                                             WPARAM wParam,
                                                             LPARAM lParam);

namespace host_impl {
// Implemented in schema_bridge.cpp.
dota::Vec2 Render_ScreenSize();
} // namespace host_impl

namespace host {
namespace {

constexpr UINT kMsgKeyDown = WM_KEYDOWN;
constexpr UINT kMsgSysKeyDown = WM_SYSKEYDOWN;
constexpr WPARAM kVkMenuToggle = VK_INSERT;

struct ImGuiRuntimeState {
  std::mutex mtx;
  ImGuiContext *ctx = nullptr;
  bool ready = false;
  bool live = false; // true when Win32+DX11 backends are active
  ID3D11Device *device = nullptr;
  ID3D11DeviceContext *device_ctx = nullptr;
  std::thread::id init_thread;
  bool init_thread_set = false;
  bool visible = true;
  bool frame_active = false;
  std::chrono::steady_clock::time_point last_frame{};
  uint32_t stat_verts = 0;
  uint32_t stat_idx = 0;
  uint32_t stat_cmds = 0;
};

ImGuiRuntimeState &Rt() {
  static ImGuiRuntimeState s;
  return s;
}

void ReleaseLiveResourcesLocked(ImGuiRuntimeState &s) {
  if (s.live) {
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    s.live = false;
  }
  if (s.device_ctx) {
    s.device_ctx->Release();
    s.device_ctx = nullptr;
  }
  if (s.device) {
    s.device->Release();
    s.device = nullptr;
  }
}

void StoreDrawStatsLocked(ImGuiRuntimeState &s) {
  s.stat_verts = 0;
  s.stat_idx = 0;
  s.stat_cmds = 0;
  const ImDrawData *dd = ImGui::GetDrawData();
  if (!dd)
    return;
  for (int n = 0; n < dd->CmdListsCount; ++n) {
    const ImDrawList *dl = dd->CmdLists[n];
    if (!dl)
      continue;
    s.stat_verts += static_cast<uint32_t>(dl->VtxBuffer.Size);
    s.stat_idx += static_cast<uint32_t>(dl->IdxBuffer.Size);
    s.stat_cmds += static_cast<uint32_t>(dl->CmdBuffer.Size);
  }
}

} // namespace

bool ImGui_Init(void *swapchain, void *hwnd) {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  if (s.ready)
    return true; // double Init is a no-op
  s.ctx = ImGui::CreateContext();
  if (!s.ctx)
    return false;
  ImGui::SetCurrentContext(s.ctx);
  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  // P0: no .ini/.log persistence (window layout persistence is out of scope).
  // This also keeps frames deterministic: a stale imgui.ini would otherwise
  // clear FirstUseEver and silently disable our SetNextWindowSize, hiding
  // the first frame, and pollute the working directory on Shutdown.
  io.IniFilename = nullptr;
  io.LogFilename = nullptr;
  ImGui::StyleColorsDark();

  s.live = false;
  s.device = nullptr;
  s.device_ctx = nullptr;
  if (swapchain != nullptr) {
    IDXGISwapChain *sc = static_cast<IDXGISwapChain *>(swapchain);
    ID3D11Device *dev = nullptr;
    if (SUCCEEDED(sc->GetDevice(__uuidof(ID3D11Device),
                                reinterpret_cast<void **>(&dev))) &&
        dev != nullptr) {
      ID3D11DeviceContext *ictx = nullptr;
      dev->GetImmediateContext(&ictx);
      const bool win32_ok = (hwnd != nullptr) && ImGui_ImplWin32_Init(hwnd);
      const bool dx11_ok = (ictx != nullptr) && ImGui_ImplDX11_Init(dev, ictx);
      if (win32_ok && dx11_ok) {
        s.live = true;
        s.device = dev;
        s.device_ctx = ictx;
      } else {
        if (dx11_ok)
          ImGui_ImplDX11_Shutdown();
        if (win32_ok)
          ImGui_ImplWin32_Shutdown();
        if (ictx)
          ictx->Release();
        if (dev)
          dev->Release();
      }
    }
    // A null/foreign swapchain degrades to headless: context stays valid.
  }

  s.init_thread = std::this_thread::get_id();
  s.init_thread_set = true;
  s.visible = true;
  s.last_frame = std::chrono::steady_clock::time_point{};
  s.stat_verts = s.stat_idx = s.stat_cmds = 0;
  // Headless has no renderer backend to upload fonts; build the atlas
  // up-front so frames never trip the missing-textures assert. Harmless
  // on the live path (the DX11 backend re-uploads on demand).
  {
    unsigned char *px = nullptr;
    int w = 0, h = 0;
    io.Fonts->GetTexDataAsRGBA32(&px, &w, &h);
  }
  s.ready = true;
  ApplyImGuiTheme();
  return true;
}

void ImGui_Shutdown() {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  if (!s.ready)
    return; // double Shutdown is a no-op
  ReleaseLiveResourcesLocked(s);
  if (s.ctx) {
    ImGui::SetCurrentContext(s.ctx);
    ImGui::DestroyContext(s.ctx);
    s.ctx = nullptr;
  }
  ImGui::SetCurrentContext(nullptr);
  s.ready = false;
  s.init_thread_set = false;
  s.visible = true;
  s.frame_active = false;
  s.stat_verts = s.stat_idx = s.stat_cmds = 0;
}

bool ImGui_IsReady() noexcept {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  return s.ready;
}

bool IsImGuiFrameActive() noexcept {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  return s.ready && s.frame_active;
}

bool IsImGuiThread() noexcept {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  return s.init_thread_set && std::this_thread::get_id() == s.init_thread;
}

bool IsImGuiMenuVisible() noexcept {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  return s.visible;
}

void ImGui_NewFrame() {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  if (!s.ready || !s.init_thread_set ||
      std::this_thread::get_id() != s.init_thread)
    return; // wrong thread: no-op guard
  ImGui::SetCurrentContext(s.ctx);
  ImGuiIO &io = ImGui::GetIO();
  const auto now = std::chrono::steady_clock::now();
  if (s.last_frame.time_since_epoch().count() == 0) {
    io.DeltaTime = 1.0f / 60.0f;
  } else {
    const auto dt = std::chrono::duration<float>(now - s.last_frame).count();
    io.DeltaTime = (std::clamp)(dt, 0.0001f, 0.1f);
  }
  s.last_frame = now;

  if (s.live) {
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
  } else {
    // Headless/null path: drive the frame off the retained screen size
    // (1920x1080 fallback when no engine is attached).
    const dota::Vec2 scr = host_impl::Render_ScreenSize();
    io.DisplaySize = {scr.x > 0.0f ? scr.x : 1920.0f,
                      scr.y > 0.0f ? scr.y : 1080.0f};
  }
  ApplyImGuiTheme();
  ImGui::NewFrame();
  s.frame_active = true;
  if (s.visible)
    RenderMenuImGui();
}

void ImGui_Render() {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  if (!s.ready || !s.init_thread_set ||
      std::this_thread::get_id() != s.init_thread)
    return; // wrong thread: no-op guard
  ImGui::SetCurrentContext(s.ctx);
  ImGui::Render();
  s.frame_active = false;
  if (s.live)
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
  StoreDrawStatsLocked(s);
}

int ImGui_WndProc(void *hwnd, unsigned msg, size_t w, size_t l) {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  if (!s.ready)
    return 0;
  if ((msg == kMsgKeyDown || msg == kMsgSysKeyDown) && w == kVkMenuToggle) {
    s.visible = !s.visible;
    return 1;
  }
  if (s.live) {
    ImGui::SetCurrentContext(s.ctx);
    ImGui_ImplWin32_WndProcHandler(
        static_cast<HWND>(hwnd), static_cast<UINT>(msg), static_cast<WPARAM>(w),
        static_cast<LPARAM>(l));
  }
  if (s.visible) {
    ImGui::SetCurrentContext(s.ctx);
    const ImGuiIO &io = ImGui::GetIO();
    if (io.WantCaptureMouse || io.WantCaptureKeyboard)
      return 1;
  }
  return 0;
}

void ImGui_GetDrawStats(uint32_t *verts, uint32_t *idx, uint32_t *cmds) {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::mutex> lock(s.mtx);
  if (verts)
    *verts = s.ready ? s.stat_verts : 0;
  if (idx)
    *idx = s.ready ? s.stat_idx : 0;
  if (cmds)
    *cmds = s.ready ? s.stat_cmds : 0;
}

} // namespace host
