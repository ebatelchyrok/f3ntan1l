#!/usr/bin/env python3
"""C++23 preview probe (docs/sdk_next_steps.md §9).

Compiles tests/cxx23/*.cpp with MSVC /std:c++23preview twice, with the same
flags as bzl/dota_rules.bzl: the DLL flavour and the CRT-free COFF flavour
(/Zl /GS- /EHs-c- /GR-). Then it reads the symbol table of the COFF objects and
fails when the standard switch pulled a CRT or C++-EH dependency into the .obj.

Needs cl.exe on PATH (vcvars64 / ilammy/msvc-dev-cmd). Exit codes:
  0 all good, 1 compile or COFF-hygiene failure, 2 toolchain too old or missing.

Usage: python tools/cxx23_probe.py [--std /std:c++23preview] [--min-msvc 19.51]
"""
from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# third_party: headers are spelled "internal-sdk/..." (see third_party/internal-sdk/BUCK).
INCLUDES = [ROOT / "sdk" / "include", ROOT / "third_party"]
PROBE = ROOT / "tests" / "cxx23" / "cxx23_probe.cpp"
SDK_TU = ROOT / "tests" / "cxx23" / "sdk_cxx23.cpp"

COMMON = ["/nologo", "/utf-8", "/c", "/O2", "/DWIN32_LEAN_AND_MEAN", "/DNOMINMAX",
          "/D_ITERATOR_DEBUG_LEVEL=0"]
DLL = ["/EHsc", "/Z7", "/DDOTA_BUILD_DLL=1", "/DDOTA_BACKEND_DIRECT=1"]
COFF = ["/Zl", "/GS-", "/EHs-c-", "/GR-", "/Gy", "/Os", "/DDOTA_BUILD_COFF=1",
        "/DDOTA_BACKEND_BRIDGE=1", "/D_HAS_EXCEPTIONS=0", "/D_MSVC_STL_HARDENING=1"]

# Symbols a CRT-free COFF object must never reference (AGENTS.md §3).
FORBIDDEN_EXTERNALS = re.compile(
    # __std_min_element_1 / __std_min_1u / __std_terminate / atexit are CoffLoader
    # sentinels (dota/coff_caps.hpp), not violations.
    r"__CxxFrameHandler|__GSHandler|__security_(cookie|check)|__std_(?!min_element_1|min_1u|terminate)|_RTC_|"
    r"_purecall|__chkstk_ms|_CxxThrowException|__RTDynamicCast|__RTtypeid")


def cl_version(cl: str) -> tuple[int, int, str]:
    out = subprocess.run([cl], capture_output=True, text=True).stderr
    m = re.search(r"Version\s+(\d+)\.(\d+)\.(\d+)", out)
    if not m:
        raise RuntimeError(f"cannot read cl.exe version from: {out.strip()!r}")
    return int(m.group(1)), int(m.group(2)), out.splitlines()[0].strip()


def compile_one(cl: str, std: str, src: Path, flavour: list[str], obj: Path) -> tuple[bool, str]:
    cmd = [cl, std, *COMMON, *flavour]
    for inc in INCLUDES:
        cmd += ["/I", str(inc)]
    cmd += [str(src), f"/Fo{obj}"]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return r.returncode == 0, (r.stdout + r.stderr).strip()


def undefined_externals(obj: Path) -> list[str]:
    dumpbin = shutil.which("dumpbin")
    if not dumpbin:
        raise RuntimeError("dumpbin.exe not on PATH")
    out = subprocess.run([dumpbin, "/SYMBOLS", str(obj)], capture_output=True, text=True).stdout
    names = []
    for line in out.splitlines():
        if "UNDEF" in line and "External" in line:
            names.append(line.rsplit("|", 1)[-1].strip().split(" ")[0])
    return names


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--std", default="auto",
                    help="auto: /std:c++23 on cl >= 19.52, else /std:c++23preview")
    ap.add_argument("--min-msvc", default="19.51", help="cl.exe major.minor (14.51 toolset = 19.51)")
    args = ap.parse_args()

    cl = shutil.which("cl")
    if not cl:
        print("cxx23-probe: cl.exe not on PATH (run from a VS developer shell)", file=sys.stderr)
        return 2
    major, minor, banner = cl_version(cl)
    want = tuple(int(x) for x in args.min_msvc.split("."))
    std = args.std
    if std == "auto":
        # 14.52 ships /std:c++23 and deprecates /std:c++23preview (D9048).
        std = "/std:c++23" if (major, minor) >= (19, 52) else "/std:c++23preview"
    args.std = std
    print(f"cl.exe: {banner}\nrequired: >= {args.min_msvc}, flag: {args.std}")
    if (major, minor) < want:
        print(f"cxx23-probe: toolchain {major}.{minor} is older than {args.min_msvc}: install "
              f"MSVC Build Tools 14.51+ (VS 2026) and pin that toolset", file=sys.stderr)
        return 2

    failures = 0
    with tempfile.TemporaryDirectory() as tmp:
        tmpd = Path(tmp)
        for name, flavour in (("dll", DLL), ("coff", COFF)):
            for src in (PROBE, SDK_TU):
                obj = tmpd / f"{src.stem}.{name}.obj"
                ok, log = compile_one(cl, args.std, src, flavour, obj)
                print(f"[{name}] {src.name}: {'ok' if ok else 'FAIL'}")
                if not ok:
                    print(log)
                    failures += 1
                    continue
                if name == "coff":
                    ext = undefined_externals(obj)
                    bad = [e for e in ext if FORBIDDEN_EXTERNALS.search(e)]
                    print(f"[coff] {src.name}: {len(ext)} undefined externals")
                    for e in ext:
                        print(f"    {'FORBIDDEN ' if e in bad else ''}{e}")
                    if bad:
                        failures += 1
    print("cxx23-probe:", "FAILED" if failures else "ok")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
