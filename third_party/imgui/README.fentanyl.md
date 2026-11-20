# Dear ImGui — vendored for Fentanyl (host-only)

- **Version:** 1.93.0 (`IMGUI_VERSION_NUM 19300`)
- **Upstream tag:** `v1.93.0` (commit `c1aaac65e896a45f81f47a4d68f9959e0f86c859`), published 2026-10-14
- **License:** MIT — see `LICENSE.txt` (Copyright (c) 2014-2026 Omar Cornut)
- **Buck target:** `//third_party/imgui:imgui` (static, linked into `//host:fentanyl_host`)

## Vendored files

Core (from repo root):

- `imgui.cpp`, `imgui_draw.cpp`, `imgui_tables.cpp`, `imgui_widgets.cpp`
- `imgui.h`, `imgui_internal.h`, `imconfig.h`
- `imstb_rectpack.h`, `imstb_textedit.h`, `imstb_truetype.h` (required by the core `.cpp` files)
- `imgui_demo.cpp` — vendored for reference, **excluded from the build**
- `LICENSE.txt`

Backends (from `backends/`):

- `imgui_impl_win32.h` / `imgui_impl_win32.cpp`
- `imgui_impl_dx11.h` / `imgui_impl_dx11.cpp`

Deliberately **not** vendored: `examples/`, `docs/`, `.github/`, `.git/`,
`misc/fonts/`, `misc/debuggers/`, and all other backends.
Upstream has no root `README.md` in this tag, so none is vendored.

The DX11 backend uses the current texture API (`ImTextureData`,
`draw_data->Textures`), matching the vendored core.

## Update procedure

```powershell
git clone --depth 1 --branch <tag> https://github.com/ocornut/imgui $env:TEMP\imgui-update
Copy-Item $env:TEMP\imgui-update\imgui.cpp, ... third_party/imgui\ -Force
Copy-Item $env:TEMP\imgui-update\backends\imgui_impl_win32.*,
          $env:TEMP\imgui-update\backends\imgui_impl_dx11.* third_party/imgui/backends\ -Force
```

Copy the same file set listed above (core + `imstb_*.h` + win32/dx11
backends + `LICENSE.txt`, plus `imgui_demo.cpp` as reference-only), then
rebuild `//third_party/imgui:imgui` and `//host:fentanyl_host`, and update
the version/tag/commit line at the top of this file.

## Host-only invariant

ImGui is **host-only**. It uses CRT, STL, RTTI and exceptions, so it must
never appear in any `deps` of a COFF (`.obj`) plugin target — that would
fail the `CoffLoader` purity audit (external-symbol whitelist,
no `__CxxFrameHandler4` unwind tables). Only `//host:fentanyl_host`
(a Direct-DLL, CRT-permitted target) may depend on `//third_party/imgui:imgui`.
UI code and any ABI surface built on ImGui are intentionally out of scope
for this vendoring step.
