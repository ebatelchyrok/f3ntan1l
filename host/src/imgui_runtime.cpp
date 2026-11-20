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
#include <cstring>
#include <mutex>
#include <thread>

// ImGui_ImplWin32_WndProcHandler is intentionally declared (not included)
// in imgui_impl_win32.h; forward-declare it for the live path.
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd,
                                                             UINT msg,
                                                             WPARAM wParam,
                                                             LPARAM lParam);

namespace host_impl {
dota::Vec2 Render_ScreenSize();
// Implemented in schema_bridge.cpp (Storage layer).
bool Storage_Set(uint32_t key, const void *data, size_t size);
bool Storage_Get(uint32_t key, void *out, size_t size, size_t *out_size);
} // namespace host_impl

namespace host {
uintptr_t GetClientBase() noexcept;
namespace {

bool ImGuiStorageAvailable() {
  // Mirrors schema_bridge.cpp FindGameRoot: layout hits the disk only when a
  // game root exists, otherwise everything stays in-memory. Headless runs
  // (no client module) never create directories or fail.
  const auto base =
      static_cast<HMODULE>(reinterpret_cast<void *>(GetClientBase()));
  wchar_t path[MAX_PATH]{};
  if (base == nullptr || GetModuleFileNameW(base, path, MAX_PATH) == 0)
    return false;
  std::wstring dir = path;
  const size_t sep = dir.rfind(L'\\');
  if (sep != std::wstring::npos)
    dir.resize(sep);
  for (int depth = 0; depth < 8 && !dir.empty(); ++depth) {
    if (GetFileAttributesW((dir + L"\\dota2.exe").c_str()) !=
        INVALID_FILE_ATTRIBUTES)
      return true;
    const size_t slash = dir.find_last_of(L"/\\");
    if (slash == std::wstring::npos || slash == 0)
      break;
    dir.resize(slash);
  }
  return false;
}

constexpr uint32_t kLayoutMagic = 0x31474D49u;
constexpr uint32_t kLayoutVersion = 1u;

uint32_t LayoutStorageKey() {
  // "fenv.imgui.layout" via the canonical FNV-1a registry (no magic string
  // in plugins: this key never crosses the ABI).
  return dota::Hash("fenv.imgui.layout");
}

constexpr UINT kMsgKeyDown = WM_KEYDOWN;
constexpr UINT kMsgSysKeyDown = WM_SYSKEYDOWN;
constexpr WPARAM kVkMenuToggle = VK_INSERT;

struct ImGuiRuntimeState {
  // Recursive: RenderMenuImGui runs under NewFrame's guard and legitimately
  // calls back into runtime accessors (visible/toggle/layout). Lock order
  // stays consistent (Rt -> Menu only), so recursion is same-thread re-entry,
  // never a cross-mutex cycle.
  std::recursive_mutex mtx;
  ImGuiContext *ctx = nullptr;
  bool ready = false;
  bool live = false; // true when Win32+DX11 backends are active
  ID3D11Device *device = nullptr;
  ID3D11DeviceContext *device_ctx = nullptr;
  std::thread::id init_thread;
  bool init_thread_set = false;
  bool visible = true;
  uint32_t toggle_vk = static_cast<uint32_t>(kVkMenuToggle);
  bool frame_active = false;
  std::chrono::steady_clock::time_point last_frame{};
  uint32_t stat_verts = 0;
  uint32_t stat_idx = 0;
  uint32_t stat_cmds = 0;
  // Pending window size override from OnResize (applied on next NewFrame).
  float pending_w = 0.0f;
  float pending_h = 0.0f;
  bool has_pending_resize = false;
};

// Fixed-cap host notification queue (mutex-guarded, any thread may push).
struct ImGuiNotifyState {
  static constexpr size_t kCap = 16;
  std::mutex mtx;
  struct Entry {
    uint8_t level = 0;
    std::chrono::steady_clock::time_point at{};
    char text[192]{};
    bool used = false;
  };
  Entry slots[kCap]{};
  size_t count = 0;

  void Push(uint8_t level, std::string_view text) {
    if (text.empty())
      return;
    std::lock_guard<std::mutex> lock(mtx);
    // Reuse the oldest slot when full (ring overwrite, never blocks).
    size_t slot = kCap;
    for (size_t i = 0; i < kCap; ++i) {
      if (!slots[i].used) {
        slot = i;
        break;
      }
    }
    if (slot == kCap) {
      auto oldest = slots[0].at;
      slot = 0;
      for (size_t i = 1; i < kCap; ++i) {
        if (slots[i].at < oldest) {
          oldest = slots[i].at;
          slot = i;
        }
      }
    } else {
      ++count;
    }
    Entry &e = slots[slot];
    e.used = true;
    e.level = level > 3 ? 3 : level;
    e.at = std::chrono::steady_clock::now();
    const size_t n =
        text.size() < sizeof(e.text) - 1 ? text.size() : sizeof(e.text) - 1;
    std::memcpy(e.text, text.data(), n);
    e.text[n] = '\0';
  }

  size_t Pull(ImGuiToast *out, size_t max_count) {
    if (out == nullptr || max_count == 0)
      return 0;
    std::lock_guard<std::mutex> lock(mtx);
    const auto now = std::chrono::steady_clock::now();
    size_t n = 0;
    for (size_t i = 0; i < kCap && n < max_count; ++i) {
      Entry &e = slots[i];
      if (!e.used)
        continue;
      const float age = std::chrono::duration<float>(now - e.at).count();
      if (age >= 5.0f) {
        // Auto-expire after ~5s.
        e.used = false;
        --count;
        continue;
      }
      ImGuiToast &t = out[n++];
      t.level = e.level;
      t.age_sec = age;
      std::memcpy(t.text, e.text, sizeof(t.text));
    }
    return n;
  }

  void Clear() {
    std::lock_guard<std::mutex> lock(mtx);
    for (auto &slot : slots)
      slot.used = false;
    count = 0;
  }
};

ImGuiNotifyState &Notify() {
  static ImGuiNotifyState s;
  return s;
}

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

struct ImGuiLayoutMem {
  ImGuiLayoutPod pod{};
  bool valid = false;
};

ImGuiLayoutMem &LayoutMem() {
  static ImGuiLayoutMem s;
  return s;
}

} // namespace

// ---- host:: API (declared in host_core.hpp; defined here at host scope so
// dllmain exports and the menu renderer link against them) ----
bool ImGui_InstallHooks(void *swapchain, void *hwnd);
void ImGui_UninstallHooks();

void ImGuiLayout_Save(const ImGuiLayoutPod &pod) {
  ImGuiLayoutPod tagged = pod;
  tagged.magic = kLayoutMagic;
  tagged.version = kLayoutVersion;
  LayoutMem().pod = tagged;
  LayoutMem().valid = true;
  // Disk is best-effort and only when a game root exists; headless runs stay
  // in-memory and never fail.
  if (ImGuiStorageAvailable()) {
    host_impl::Storage_Set(LayoutStorageKey(), &tagged, sizeof(tagged));
  }
}

bool ImGuiLayout_Load(ImGuiLayoutPod &out) {
  // Prefer the in-session copy (set by an earlier Save in this process).
  ImGuiLayoutMem &mem = LayoutMem();
  if (mem.valid && mem.pod.magic == kLayoutMagic &&
      mem.pod.version == kLayoutVersion) {
    out = mem.pod;
    return true;
  }
  if (!ImGuiStorageAvailable())
    return false;
  ImGuiLayoutPod disk{};
  size_t used = 0;
  if (!host_impl::Storage_Get(LayoutStorageKey(), &disk, sizeof(disk), &used) ||
      used != sizeof(disk) || disk.magic != kLayoutMagic ||
      disk.version != kLayoutVersion) {
    return false;
  }
  mem.pod = disk;
  mem.valid = true;
  out = disk;
  return true;
}

void ImGui_Notify(uint8_t level, std::string_view text) {
  Notify().Push(level, text);
}

size_t ImGui_PullToasts(ImGuiToast *out, size_t max_count) {
  return Notify().Pull(out, max_count);
}

void ImGui_DismissToasts() { Notify().Clear(); }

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

bool ImGui_Init(void *swapchain, void *hwnd) {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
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
  s.toggle_vk = static_cast<uint32_t>(kVkMenuToggle);
  s.pending_w = s.pending_h = 0.0f;
  s.has_pending_resize = false;
  // Restore persisted layout (no-op when nothing was ever saved: defaults
  // above stay in force and headless runs never fail).
  {
    ImGuiLayoutPod pod{};
    if (ImGuiLayout_Load(pod)) {
      s.visible = pod.visible != 0;
      if (pod.toggle_vk != 0)
        s.toggle_vk = pod.toggle_vk;
    }
  }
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
  // Restore any installed Present/WndProc hooks before touching runtime
  // state (uninstall takes only the hook mutex: no Rt -> hook lock nesting).
  ImGui_UninstallHooks();
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  if (!s.ready)
    return; // double Shutdown is a no-op
  // Persist visibility + toggle key; geometry/tab/profile are merged in by
  // the menu renderer through ImGuiLayout_Save before Shutdown runs.
  {
    ImGuiLayoutPod pod{};
    if (!ImGuiLayout_Load(pod)) {
      pod = ImGuiLayoutPod{};
    }
    pod.visible = s.visible ? 1 : 0;
    pod.toggle_vk = s.toggle_vk;
    ImGuiLayout_Save(pod);
  }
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
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  return s.ready;
}

bool IsImGuiFrameActive() noexcept {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  return s.ready && s.frame_active;
}

bool IsImGuiThread() noexcept {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  return s.init_thread_set && std::this_thread::get_id() == s.init_thread;
}

bool IsImGuiMenuVisible() noexcept {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  return s.visible;
}

void ImGui_SetMenuVisible(bool visible) {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  s.visible = visible;
}

void ImGui_ToggleMenuVisible() {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  s.visible = !s.visible;
}

uint32_t ImGui_ToggleVk() noexcept {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  return s.toggle_vk;
}

void ImGui_SetToggleVk(uint32_t vk) {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  if (vk != 0)
    s.toggle_vk = vk;
}

void ImGui_OnResize(int w, int h) {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  if (w > 0 && h > 0) {
    s.pending_w = static_cast<float>(w);
    s.pending_h = static_cast<float>(h);
    s.has_pending_resize = true;
  }
}

void ImGui_OnDeviceLost() {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  if (!s.ready)
    return; // headless / uninitialized: no-op
  if (s.live) {
    ImGui::SetCurrentContext(s.ctx);
    ImGui_ImplDX11_InvalidateDeviceObjects();
  }
}

void ImGui_OnDeviceRestored() {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  if (!s.ready)
    return; // headless / uninitialized: no-op
  if (s.live) {
    ImGui::SetCurrentContext(s.ctx);
    ImGui_ImplDX11_CreateDeviceObjects();
  }
}

void ImGui_NewFrame() {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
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
  if (s.has_pending_resize) {
    io.DisplaySize = {s.pending_w, s.pending_h};
    s.has_pending_resize = false;
  }
  ApplyImGuiTheme();
  ImGui::NewFrame();
  s.frame_active = true;
  if (s.visible)
    RenderMenuImGui();
}

void ImGui_Render() {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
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
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  if (!s.ready)
    return 0;
  // Toggle key is configurable (default INSERT); the toggle itself always
  // works, even while the menu is hidden.
  if ((msg == kMsgKeyDown || msg == kMsgSysKeyDown) &&
      (w == s.toggle_vk || w == kVkMenuToggle)) {
    s.visible = !s.visible;
    return 1;
  }
  // Hidden menu: never capture game input (except the toggle above).
  if (!s.visible)
    return 0;
  if (s.live) {
    ImGui::SetCurrentContext(s.ctx);
    ImGui_ImplWin32_WndProcHandler(
        static_cast<HWND>(hwnd), static_cast<UINT>(msg), static_cast<WPARAM>(w),
        static_cast<LPARAM>(l));
  }
  {
    ImGui::SetCurrentContext(s.ctx);
    const ImGuiIO &io = ImGui::GetIO();
    if (io.WantCaptureMouse || io.WantCaptureKeyboard)
      return 1;
  }
  return 0;
}

void ImGui_GetDrawStats(uint32_t *verts, uint32_t *idx, uint32_t *cmds) {
  ImGuiRuntimeState &s = Rt();
  std::lock_guard<std::recursive_mutex> lock(s.mtx);
  if (verts)
    *verts = s.ready ? s.stat_verts : 0;
  if (idx)
    *idx = s.ready ? s.stat_idx : 0;
  if (cmds)
    *cmds = s.ready ? s.stat_cmds : 0;
}

// ---- DX11 Present / ResizeBuffers + WndProc hook (live-only, optional) ----

namespace {

constexpr size_t kPresentSlot = 8;        // IDXGISwapChain::Present
constexpr size_t kResizeBuffersSlot = 13; // IDXGISwapChain::ResizeBuffers
constexpr size_t kHookProbeSlots = 14;    // slots validated before patching

struct ImGuiHookState {
  std::mutex mtx;
  bool installed = false;
  void **vtable = nullptr; // borrowed swapchain vtable, never owned
  void *orig_present = nullptr;
  void *orig_resize = nullptr;
  void *hwnd = nullptr;
  WNDPROC orig_wndproc = nullptr;
};

ImGuiHookState &HookState() {
  static ImGuiHookState s;
  return s;
}

using PresentFn = HRESULT(STDMETHODCALLTYPE *)(IDXGISwapChain *, UINT, UINT);
using ResizeFn = HRESULT(STDMETHODCALLTYPE *)(IDXGISwapChain *, UINT, UINT,
                                              UINT, DXGI_FORMAT, UINT);

// SEH probes live in noexcept helpers without C++ locals (MSVC C2712:
// __try cannot share a function with objects that need unwinding).

void **ReadSwapchainVtable(void *swapchain) noexcept {
  __try {
    return *reinterpret_cast<void ***>(swapchain);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return nullptr;
  }
}

bool ProbeVtableReadable(void **vt, size_t count) noexcept {
  __try {
    for (size_t i = 0; i < count; ++i) {
      volatile void *p = vt[i];
      (void)p;
    }
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool PatchVtableSlots(void **vt, void *present_hook, void *resize_hook,
                      void **orig_present_out,
                      void **orig_resize_out) noexcept {
  DWORD old = 0;
  const size_t bytes = kHookProbeSlots * sizeof(void *);
  if (!VirtualProtect(vt, bytes, PAGE_READWRITE, &old))
    return false;
  bool ok = false;
  __try {
    *orig_present_out = vt[kPresentSlot];
    *orig_resize_out = vt[kResizeBuffersSlot];
    vt[kPresentSlot] = present_hook;
    vt[kResizeBuffersSlot] = resize_hook;
    ok = true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    ok = false;
  }
  DWORD tmp = 0;
  VirtualProtect(vt, bytes, old, &tmp);
  return ok;
}

bool RestoreVtableSlots(void **vt, void *present_hook, void *resize_hook,
                        void *orig_present, void *orig_resize) noexcept {
  DWORD old = 0;
  const size_t bytes = kHookProbeSlots * sizeof(void *);
  if (!VirtualProtect(vt, bytes, PAGE_READWRITE, &old))
    return false;
  __try {
    // Restore only slots we still own; never clobber external changes.
    if (vt[kPresentSlot] == present_hook)
      vt[kPresentSlot] = orig_present;
    if (vt[kResizeBuffersSlot] == resize_hook)
      vt[kResizeBuffersSlot] = orig_resize;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  DWORD tmp = 0;
  VirtualProtect(vt, bytes, old, &tmp);
  return true;
}

HRESULT STDMETHODCALLTYPE HookedPresent(IDXGISwapChain *self, UINT sync,
                                        UINT flags);
HRESULT STDMETHODCALLTYPE HookedResizeBuffers(IDXGISwapChain *self,
                                              UINT buffer_count, UINT width,
                                              UINT height, DXGI_FORMAT format,
                                              UINT flags);
LRESULT CALLBACK HookedWndProc(HWND h, UINT msg, WPARAM w, LPARAM l);

HRESULT STDMETHODCALLTYPE HookedPresent(IDXGISwapChain *self, UINT sync,
                                        UINT flags) {
  PresentFn orig = nullptr;
  {
    ImGuiHookState &hs = HookState();
    std::lock_guard<std::mutex> lock(hs.mtx);
    orig = reinterpret_cast<PresentFn>(hs.orig_present);
  }
  // All frame entry points are thread-guarded no-ops when ImGui is not ready
  // on this thread, so this is harmless headless or pre-Init.
  ImGui_NewFrame();
  GetEventBus().Publish(dota::Hash64Str("OnDraw"), nullptr, 0);
  ImGui_Render();
  if (orig)
    return orig(self, sync, flags);
  return S_OK;
}

HRESULT STDMETHODCALLTYPE HookedResizeBuffers(IDXGISwapChain *self,
                                              UINT buffer_count, UINT width,
                                              UINT height, DXGI_FORMAT format,
                                              UINT flags) {
  ResizeFn orig = nullptr;
  {
    ImGuiHookState &hs = HookState();
    std::lock_guard<std::mutex> lock(hs.mtx);
    orig = reinterpret_cast<ResizeFn>(hs.orig_resize);
  }
  ImGui_OnDeviceLost();
  HRESULT hr = S_OK;
  if (orig)
    hr = orig(self, buffer_count, width, height, format, flags);
  ImGui_OnDeviceRestored();
  ImGui_OnResize(static_cast<int>(width), static_cast<int>(height));
  return hr;
}

LRESULT CALLBACK HookedWndProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
  WNDPROC orig = nullptr;
  {
    ImGuiHookState &hs = HookState();
    std::lock_guard<std::mutex> lock(hs.mtx);
    orig = hs.orig_wndproc;
  }
  if (ImGui_WndProc(h, msg, static_cast<size_t>(w), static_cast<size_t>(l)) ==
      1)
    return 1; // consumed by the menu (mirrors FentanylImGui_WndProc)
  if (orig)
    return CallWindowProcW(orig, h, msg, w, l);
  return DefWindowProcW(h, msg, w, l);
}

void RestoreWndProcNoThrow(void *hwnd, void *hook_proc,
                           void *orig_proc) noexcept {
  __try {
    HWND h = static_cast<HWND>(hwnd);
    if (IsWindow(h)) {
      LONG_PTR cur = GetWindowLongPtrW(h, GWLP_WNDPROC);
      if (cur == reinterpret_cast<LONG_PTR>(hook_proc))
        SetWindowLongPtrW(h, GWLP_WNDPROC,
                          reinterpret_cast<LONG_PTR>(orig_proc));
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void RollbackHookLocked(ImGuiHookState &hs) {
  if (hs.vtable) {
    RestoreVtableSlots(hs.vtable, reinterpret_cast<void *>(&HookedPresent),
                       reinterpret_cast<void *>(&HookedResizeBuffers),
                       hs.orig_present, hs.orig_resize);
    hs.vtable = nullptr;
  }
  hs.orig_present = nullptr;
  hs.orig_resize = nullptr;
  hs.hwnd = nullptr;
  hs.orig_wndproc = nullptr;
  hs.installed = false;
}

} // namespace

bool ImGui_InstallHooks(void *swapchain, void *hwnd) {
  ImGuiHookState &hs = HookState();
  std::lock_guard<std::mutex> lock(hs.mtx);
  if (hs.installed)
    return false; // single instance: no duplicates
  if (!swapchain)
    return false; // Init never auto-hooks; an explicit swapchain is required
  void **vt = ReadSwapchainVtable(swapchain);
  if (!vt || !ProbeVtableReadable(vt, kHookProbeSlots))
    return false;
  void *cur_present = vt[kPresentSlot];
  void *cur_resize = vt[kResizeBuffersSlot];
  if (!cur_present || !cur_resize)
    return false;
  if (cur_present == reinterpret_cast<void *>(&HookedPresent) ||
      cur_resize == reinterpret_cast<void *>(&HookedResizeBuffers))
    return false; // already patched (ours or colliding): never double-patch
  void *saved_present = nullptr;
  void *saved_resize = nullptr;
  if (!PatchVtableSlots(vt, reinterpret_cast<void *>(&HookedPresent),
                        reinterpret_cast<void *>(&HookedResizeBuffers),
                        &saved_present, &saved_resize))
    return false;
  hs.vtable = vt;
  hs.orig_present = saved_present;
  hs.orig_resize = saved_resize;
  hs.hwnd = nullptr;
  hs.orig_wndproc = nullptr;
  if (hwnd) {
    HWND h = static_cast<HWND>(hwnd);
    SetLastError(0);
    WNDPROC prev = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(
        h, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&HookedWndProc)));
    if (!prev && GetLastError() != 0) {
      RollbackHookLocked(hs);
      return false;
    }
    if (prev == &HookedWndProc) {
      // Our subclass is already in place: restore the (no-op) write and
      // refuse to stack a second layer.
      SetWindowLongPtrW(h, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(prev));
      RollbackHookLocked(hs);
      return false;
    }
    hs.hwnd = hwnd;
    hs.orig_wndproc = prev;
  }
  hs.installed = true;
  return true;
}

void ImGui_UninstallHooks() {
  ImGuiHookState &hs = HookState();
  std::lock_guard<std::mutex> lock(hs.mtx);
  if (!hs.installed)
    return;
  if (hs.vtable) {
    RestoreVtableSlots(hs.vtable, reinterpret_cast<void *>(&HookedPresent),
                       reinterpret_cast<void *>(&HookedResizeBuffers),
                       hs.orig_present, hs.orig_resize);
    hs.vtable = nullptr;
  }
  if (hs.hwnd && hs.orig_wndproc) {
    RestoreWndProcNoThrow(hs.hwnd, reinterpret_cast<void *>(&HookedWndProc),
                          reinterpret_cast<void *>(hs.orig_wndproc));
  }
  hs.orig_present = nullptr;
  hs.orig_resize = nullptr;
  hs.hwnd = nullptr;
  hs.orig_wndproc = nullptr;
  hs.installed = false;
}

} // namespace host
