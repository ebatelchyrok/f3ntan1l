#!/usr/bin/env python3
"""
Production verification gate for the Fentanyl C++20/23 Dual-Backend SDK.

Stages:
  1. Static regex hygiene scan across sdk/include/ + plugins/ (AGENTS.md p.2/3/5:
     no throw/try/catch, RTTI, CRT STL, hardcoded offsets, stringly domain
     calls, or user syntactic macros).
  2. Full Buck2 build: `buck2 build //... --show-output`.
  3. COFF .obj audit on every `*_obj` target against host/src/coff_loader.cpp LookupSafeCoffExternal.
  4. Headless test execution via //tests:fentanyl_sdk_tests with host/test/farmer .dll and .obj paths.
"""

from __future__ import annotations

import argparse
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

IMAGE_FILE_MACHINE_AMD64 = 0x8664
IMAGE_SYM_UNDEFINED = 0
IMAGE_SYM_CLASS_EXTERNAL = 2
IMAGE_SCN_LNK_NRELOC_OVFL = 0x01000000
# Mirror of IsNotLoaded() in host/src/coff_loader.cpp: debug records
# (.debug$S/T from /Zi) and linker directives (.drectve) are never mapped
# or relocated, so their SECREL/SECTION fixups are not audited either.
IMAGE_SCN_LNK_REMOVE = 0x0800
IMAGE_SCN_MEM_DISCARDABLE = 0x02000000
VALID_AMD64_RELOCS = {0, 1, 3, 4, 5, 6, 7, 8, 9}

REQUIRED_TARGETS: tuple[tuple[str, str], ...] = (
    ("//host:fentanyl_host", ".dll"),
    ("//tests:fentanyl_sdk_tests", ".exe"),
    ("//tests:test_omni_plugin_dll", ".dll"),
    ("//tests:test_omni_plugin_obj", ".obj"),
    ("//plugins:safe_auto_farmer_dll", ".dll"),
    ("//plugins:safe_auto_farmer_obj", ".obj"),
)


# Shared scratch buffers are racy in COFF (DOTA_SCRATCH_TLS degrades to plain
# `static`) and alias across re-entrant calls. Public query APIs must write
# into caller-provided std::span (XxxInto) or return caller-owned values
# (XxxStream / UnitStream / fn::Vec). What remains is legacy-only:
# every DOTA_SCRATCH_TLS / function-local `static std::array|span` in
# sdk/include/dota/** must carry a justification marker ("legacy",
# "deprecated", or "intentional singleton") on the same line or within the 4
# lines above it (covers [[deprecated]] attributes + `// legacy:` comments).
# New unjustified uses fail the gate.
SCRATCH_STATIC_RE: re.Pattern[str] = re.compile(
    r"\bDOTA_SCRATCH_TLS\b|\bstatic\s+std::(?:array|span)\b"
)
SCRATCH_EXCUSE_MARKERS: tuple[str, ...] = (
    "legacy",
    "deprecated",
    "intentional singleton",
)
SCRATCH_EXCUSE_WINDOW = 4


def _scratch_has_excuse(lines: list[str], lineno: int) -> bool:
    start = max(0, lineno - 1 - SCRATCH_EXCUSE_WINDOW)
    window = "\n".join(lines[start:lineno])
    lowered = window.lower()
    return any(m in lowered for m in SCRATCH_EXCUSE_MARKERS)


def run_scratch_checks(
    sdk_include_dir: Path,
) -> tuple[list[str], int]:
    """Fail on new unjustified shared scratch buffers. Returns (errors, allowed)."""
    violations: list[str] = []
    allowed = 0
    dota_dir = sdk_include_dir / "dota"
    if not dota_dir.is_dir():
        return [f"missing sdk dota directory: {dota_dir}"], 0

    for path in sorted(dota_dir.rglob("*.hpp")):
        rel = path.relative_to(sdk_include_dir.parent.parent).as_posix()
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
        for lineno, line in enumerate(lines, start=1):
            stripped = line.lstrip()
            if stripped.startswith(("//", "*", "/*")):
                continue
            if stripped.startswith("#"):
                # Macro definition site (types.hpp), not a use.
                continue
            if not SCRATCH_STATIC_RE.search(line):
                continue
            if re.search(r"\bstatic\s+constexpr\b", line):
                # Read-only tables: no race.
                continue
            if re.search(
                r"\bstatic\s+std::(?:array|span)\s*<[^;()]*>\s*\w+\s*\(",
                line,
            ):
                # Static member function returning span/array, not a buffer.
                continue
            if _scratch_has_excuse(lines, lineno):
                allowed += 1
                continue
            violations.append(f"{rel}:{lineno} [shared-scratch] {line.strip()}")
    return violations, allowed


HYGIENE_PATTERNS: tuple[tuple[str, re.Pattern[str]], ...] = (
    ("throw", re.compile(r"\bthrow\b")),
    ("try_catch", re.compile(r"\btry\b|\bcatch\b")),
    ("dynamic_cast", re.compile(r"\bdynamic_cast\b")),
    ("typeid", re.compile(r"\btypeid\b")),
    (
        "crt_stl",
        re.compile(r"\b(?:std::vector|std::string|std::unordered_map|std::function)\b"),
    ),
    ("hardcoded_ptrdiff", re.compile(r"\bptrdiff_t\b[^;\n]*=\s*0x")),
    # Schema reads must go through the typed schema::FieldId registry so that
    # a lost/renamed field fails at compile time instead of silently falling
    # back at runtime.
    (
        "raw_schema_hash",
        re.compile(r"ReadSchemaField\s*<[^>]*>\s*\(\s*0x[0-9A-Fa-f]"),
    ),
    # Raw pointer shifts (AGENTS.md p.2: no hardcoded field offsets).
    (
        "raw_ptr_shift",
        re.compile(
            r"reinterpret_cast\s*<[^>]*>\s*\([^)]*\+\s*0x[0-9A-Fa-f]"
        ),
    ),
    # New stringly-typed domain calls (AGENTS.md p.2: FNV-1a enum ids only).
    (
        "domain_string_call",
        re.compile(r"(?:Get(?:Item|Ability|Modifier)|Special)\s*\(\s*\""),
    ),
    # User syntactic macros (AGENTS.md p.5: only FN_ASSERT may be defined).
    (
        "syntactic_macro",
        re.compile(r"#\s*define\s+FN_(?!ASSERT\b)[A-Z][A-Z0-9_]*"),
    ),
)


def find_buck2() -> str:
    """Resolve buck2 from PATH, $BUCK2, $FENTANYL_TOOLCHAIN_ROOT, or tools/buck2.exe."""
    for root in os.environ.get("PATH", "").split(os.pathsep):
        p = Path(root) / "buck2.exe"
        if p.is_file():
            return str(p)
    explicit = os.environ.get("BUCK2")
    if explicit and Path(explicit).is_file():
        return explicit
    toolchain = os.environ.get("FENTANYL_TOOLCHAIN_ROOT")
    if toolchain:
        for p in Path(toolchain).rglob("buck2*"):
            if p.is_file():
                return str(p)
    local = find_repo_root() / "tools" / "buck2.exe"
    if local.is_file():
        return str(local)
    return "buck2"


def find_repo_root() -> Path:
    here = Path(__file__).resolve()
    for parent in here.parents:
        if (parent / ".buckroot").is_file() or (
            (parent / "host" / "src" / "coff_loader.cpp").is_file()
            and (parent / "sdk" / "include").is_dir()
        ):
            return parent
    raise RuntimeError(f"Unable to locate Fentanyl repository root from {here}")


def run_step(cmd: list[str], cwd: Path, label: str) -> subprocess.CompletedProcess[str]:
    print(f"[verify] {label}: {' '.join(cmd)}")
    proc = subprocess.run(
        cmd,
        cwd=str(cwd),
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
    )
    if proc.stdout:
        print(proc.stdout.rstrip())
    if proc.stderr:
        print(proc.stderr.rstrip(), file=sys.stderr)
    if proc.returncode != 0:
        raise RuntimeError(f"{label} failed with exit code {proc.returncode}")
    return proc


def normalize_target(raw_target: str) -> str:
    t = raw_target.strip()
    if t.startswith("root//"):
        return t[len("root") :]
    return t


def parse_show_output(stdout: str, repo_root: Path) -> dict[str, list[Path]]:
    outputs: dict[str, list[Path]] = {}
    for line in stdout.splitlines():
        s = line.strip()
        if not s:
            continue
        if not (s.startswith("//") or s.startswith("root//")):
            continue
        parts = s.split(None, 1)
        if len(parts) != 2:
            continue
        target = normalize_target(parts[0])
        raw_path = parts[1].strip().strip('"')
        p = Path(raw_path)
        if not p.is_absolute():
            p = (repo_root / p).resolve()
        outputs.setdefault(target, []).append(p)
    return outputs


def pick_output(
    outputs: dict[str, list[Path]], target: str, preferred_ext: str
) -> Path:
    candidates = outputs.get(target)
    if not candidates:
        raise RuntimeError(f"Missing Buck2 output for required target {target}")
    for c in candidates:
        if c.suffix.lower() == preferred_ext.lower() and c.exists():
            return c
    for c in candidates:
        if c.suffix.lower() == preferred_ext.lower():
            return c
    return candidates[0]


def load_safe_coff_externals(coff_loader_path: Path) -> set[str]:
    text = coff_loader_path.read_text(encoding="utf-8", errors="replace")
    allowed: set[str] = set()
    # Legacy format: explicit std::strcmp(name, "...") chain inside
    # LookupSafeCoffExternal.
    m = re.search(
        r"void\*\s+LookupSafeCoffExternal\s*\([^)]*\)[^{]*\{(.*?)\n\}",
        text,
        re.DOTALL,
    )
    if m:
        allowed |= set(
            re.findall(r'std::strcmp\s*\(\s*name\s*,\s*"([^"]+)"\s*\)', m.group(1))
        )
    # Current format: COFF_EXT("name", Category, ...) table rows driving
    # the lookup. Accept both so either representation verifies.
    allowed |= set(re.findall(r"COFF_EXT\(\s*\"([^\"]+)\"", text))
    if not allowed:
        raise RuntimeError(
            f"Extracted empty safe external list from {coff_loader_path}"
        )
    allowed.add("__ImageBase")
    return allowed


def read_coff_symbol_name(sym_bytes: bytes, str_tab: bytes) -> str:
    short_tag = struct.unpack_from("<I", sym_bytes, 0)[0]
    if short_tag != 0:
        return sym_bytes[:8].split(b"\x00", 1)[0].decode("utf-8", errors="replace")
    str_off = struct.unpack_from("<I", sym_bytes, 4)[0]
    if str_off >= len(str_tab):
        return ""
    return str_tab[str_off:].split(b"\x00", 1)[0].decode("utf-8", errors="replace")


def audit_coff_obj(obj_path: Path, safe_externals: set[str]) -> list[str]:
    errors: list[str] = []
    if not obj_path.is_file():
        return [f"missing .obj file: {obj_path}"]

    data = obj_path.read_bytes()
    if len(data) < 20:
        return [f"truncated COFF header ({len(data)} bytes)"]

    machine, nsec, _ts, ptr_sym, nsym, opt_hdr_sz, _chars = struct.unpack_from(
        "<HHIIIHH", data, 0
    )
    if machine != IMAGE_FILE_MACHINE_AMD64:
        errors.append(
            f"unexpected COFF machine 0x{machine:04X} (expected 0x{IMAGE_FILE_MACHINE_AMD64:04X})"
        )
        return errors

    sec_off = 20 + opt_hdr_sz
    if sec_off + nsec * 40 > len(data):
        errors.append("section header table extends past EOF")
        return errors

    if ptr_sym == 0 or ptr_sym + nsym * 18 > len(data):
        errors.append("invalid or missing COFF symbol table")
        return errors

    str_off = ptr_sym + nsym * 18
    str_tab = b""
    if str_off + 4 <= len(data):
        str_sz = struct.unpack_from("<I", data, str_off)[0]
        if str_off + str_sz <= len(data):
            str_tab = data[str_off : str_off + str_sz]

    defined_externals: set[str] = set()
    undefined_syms: list[str] = []
    has_cxx_frame_handler4 = False

    i = 0
    while i < nsym:
        sym_off = ptr_sym + i * 18
        sym = data[sym_off : sym_off + 18]
        _val, sec_num, _typ, storage_class, num_aux = struct.unpack_from(
            "<IhHBB", sym, 8
        )
        name = read_coff_symbol_name(sym, str_tab)
        if "__CxxFrameHandler4" in name:
            has_cxx_frame_handler4 = True
        if 1 <= sec_num <= nsec and storage_class == IMAGE_SYM_CLASS_EXTERNAL and name:
            defined_externals.add(name)
        elif sec_num == IMAGE_SYM_UNDEFINED and name:
            undefined_syms.append(name)
        i += 1 + num_aux

    if "DotaPluginEntry" not in defined_externals:
        errors.append("missing defined external symbol DotaPluginEntry")
    if has_cxx_frame_handler4:
        errors.append("forbidden unwind symbol __CxxFrameHandler4 present")

    bad_undef = sorted(
        {
            s
            for s in undefined_syms
            if s not in safe_externals and s not in defined_externals
        }
    )
    if bad_undef:
        errors.append(f"disallowed undefined externals: {bad_undef}")

    bad_relocs: set[int] = set()
    for si in range(nsec):
        hdr = data[sec_off + si * 40 : sec_off + (si + 1) * 40]
        _sname, _vsz, _va, _rawsz, _praw, ptr_rel, _plin, nrel, _nlin, sec_chars = (
            struct.unpack_from("<8sIIIIIIHHI", hdr, 0)
        )
        if nrel == 0 or ptr_rel == 0:
            continue
        if sec_chars & (IMAGE_SCN_LNK_REMOVE | IMAGE_SCN_MEM_DISCARDABLE):
            # Same as IsNotLoaded() in the loader: never mapped/relocated.
            continue
        rel_count = nrel
        rel_start = 0
        if nrel == 0xFFFF and (sec_chars & IMAGE_SCN_LNK_NRELOC_OVFL) != 0:
            if ptr_rel + 10 > len(data):
                errors.append(f"section {si} overflow relocation header out of bounds")
                continue
            rel_count = struct.unpack_from("<I", data, ptr_rel)[0]
            rel_start = 1
        if ptr_rel + rel_count * 10 > len(data):
            errors.append(f"section {si} relocation table out of bounds")
            continue
        for ri in range(rel_start, rel_count):
            _rva, _rsym, rtype = struct.unpack_from("<IIH", data, ptr_rel + ri * 10)
            if rtype not in VALID_AMD64_RELOCS:
                bad_relocs.add(rtype)

    if bad_relocs:
        errors.append(f"unsupported AMD64 relocation types: {sorted(bad_relocs)}")

    return errors


HYGIENE_CODE_SUFFIXES = frozenset({".hpp", ".h", ".cpp", ".inl"})


def run_hygiene_checks(scan_dir: Path, repo_root: Path) -> list[str]:
    violations: list[str] = []
    if not scan_dir.is_dir():
        return [f"missing scan directory: {scan_dir}"]

    for path in sorted(scan_dir.rglob("*")):
        if not path.is_file() or path.suffix not in HYGIENE_CODE_SUFFIXES:
            continue
        rel = path.relative_to(repo_root).as_posix()
        text = path.read_text(encoding="utf-8", errors="replace")
        for lineno, line in enumerate(text.splitlines(), start=1):
            stripped = line.lstrip()
            if stripped.startswith(("//", "*", "/*")):
                # Rule names/patterns are about code, not prose in comments.
                continue
            code = line.split("//", 1)[0]
            for rule_name, regex in HYGIENE_PATTERNS:
                if regex.search(code):
                    violations.append(f"{rel}:{lineno} [{rule_name}] {line.strip()}")
    return violations


# SAM-87: ABI-отпечаток из DOTA_SDK_API_TABLE (зеркало constexpr-алгоритма
# из sdk/include/dota/detail/abi_autogen.hpp: FNV-1a по "ret|name|args"
# каждого X-записа в порядке таблицы; `\`-newline удаляется до схлопывания
# пробелов — как фазы 2-4 препроцессора C++).
ABI_FNV_OFFSET = 2166136261
ABI_FNV_PRIME = 16777619

_WS_RUN_RE: re.Pattern[str] = re.compile(r"\s+")


def _abi_norm_ws(s: str) -> str:
    return _WS_RUN_RE.sub(" ", s).strip()


def _abi_fnv1a(data: bytes) -> int:
    h = ABI_FNV_OFFSET
    for b in data:
        h ^= b
        h = (h * ABI_FNV_PRIME) & 0xFFFFFFFF
    return h


def _abi_parse_entries(bridge_text: str) -> list[str]:
    entries: list[str] = []
    for m in re.finditer(r"(?m)^[ \t]*X\(", bridge_text):
        i = m.end() - 1
        depth = 0
        j = i
        while j < len(bridge_text):
            ch = bridge_text[j]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        if depth != 0:
            raise RuntimeError("unbalanced X(...) entry in bridge_def.hpp")
        inner = bridge_text[i + 1 : j]
        inner = inner.replace("\\\r\n", "").replace("\\\n", "")
        parts: list[str] = []
        paren = angle = 0
        cur: list[str] = []
        for ch in inner:
            if ch == "(":
                paren += 1
            elif ch == ")":
                paren -= 1
            elif ch == "<":
                angle += 1
            elif ch == ">":
                angle -= 1
            if ch == "," and paren == 0 and angle == 0:
                parts.append("".join(cur))
                cur = []
            else:
                cur.append(ch)
        parts.append("".join(cur))
        if len(parts) != 3:
            raise RuntimeError(
                "X(...) entry is not a (ret, name, args) triple: "
                + inner.strip()[:80]
            )
        ret, name, args = (_abi_norm_ws(p) for p in parts)
        entries.append(f"{ret}|{name}|{args}")
    return entries


def _abi_combine_pin(entries: list[str]) -> int:
    h = ABI_FNV_OFFSET
    for e in entries:
        h ^= _abi_fnv1a(e.encode("utf-8"))
        h = (h * ABI_FNV_PRIME) & 0xFFFFFFFF
    return h


_ABI_BASE_REFS: tuple[str, ...] = ("origin/master", "origin/dev", "master", "dev")


def _abi_git_file(repo_root: Path, rev: str, rel: str) -> str | None:
    try:
        r = subprocess.run(
            ["git", "show", f"{rev}:{rel}"],
            cwd=repo_root,
            capture_output=True,
            timeout=30,
        )
    except (OSError, subprocess.SubprocessError):
        return None
    if r.returncode != 0:
        return None
    return r.stdout.decode("utf-8", errors="replace")


def _abi_base_table(repo_root: Path) -> tuple[list[str] | None, str | None]:
    """(X-записи, литерал kCurrentApiVersion) из merge-base с базовой веткой.

    (None, None), если базу определить нельзя (нет git/refs) — тогда
    проверку бампа пропускаем, pin/count-литералы всё равно сверяются.
    """
    for ref in _ABI_BASE_REFS:
        try:
            b = subprocess.run(
                ["git", "merge-base", "HEAD", ref],
                cwd=repo_root,
                capture_output=True,
                timeout=30,
            )
        except (OSError, subprocess.SubprocessError):
            continue
        if b.returncode != 0:
            continue
        rev = b.stdout.decode("utf-8", errors="replace").strip()
        if not rev:
            continue
        bridge = _abi_git_file(
            repo_root, rev, "sdk/include/dota/detail/bridge_def.hpp"
        )
        auto = _abi_git_file(
            repo_root, rev, "sdk/include/dota/detail/abi_autogen.hpp"
        )
        if bridge is None or auto is None:
            continue
        m = re.search(r"kCurrentApiVersion\s*=\s*(0[xX][0-9A-Fa-f']+)", auto)
        if not m:
            continue
        try:
            return _abi_parse_entries(bridge), m.group(1)
        except RuntimeError:
            continue
    return None, None


def run_abi_pin_gate(repo_root: Path) -> tuple[list[str], dict[str, int]]:
    """SAM-87: таблица менялась — pin/count обязаны обновиться с версией."""
    errors: list[str] = []
    bridge = repo_root / "sdk" / "include" / "dota" / "detail" / "bridge_def.hpp"
    auto = repo_root / "sdk" / "include" / "dota" / "detail" / "abi_autogen.hpp"
    if not bridge.is_file():
        return [f"missing ABI table: {bridge}"], {}
    if not auto.is_file():
        return [f"missing ABI autogen: {auto}"], {}
    entries = _abi_parse_entries(
        bridge.read_text(encoding="utf-8", errors="replace")
    )
    pin = _abi_combine_pin(entries)
    info = {"entries": len(entries), "pin": pin}
    auto_text = auto.read_text(encoding="utf-8", errors="replace")

    m_count = re.search(r"kPinnedApiCount\s*=\s*(\d+)\s*u?", auto_text)
    if not m_count:
        errors.append("abi_autogen.hpp: missing kPinnedApiCount literal")
    elif int(m_count.group(1)) != len(entries):
        errors.append(
            f"ABI table drift: {len(entries)} X entries, "
            f"kPinnedApiCount={m_count.group(1)} — update kPinnedApiCount "
            "and bump kCurrentApiVersion (AGENTS.md p.4)"
        )

    m_pin = re.search(
        r"kPinnedApiPin\s*=\s*(0[xX][0-9A-Fa-f]+)\s*u?", auto_text
    )
    if not m_pin:
        errors.append(
            "abi_autogen.hpp: missing kPinnedApiPin hex literal — set "
            f"kPinnedApiPin = 0x{pin:08X}u and bump kCurrentApiVersion "
            "(AGENTS.md p.4)"
        )
    elif int(m_pin.group(1), 16) != pin:
        errors.append(
            f"stale kPinnedApiPin {m_pin.group(1)} (recomputed "
            f"0x{pin:08X}) — refresh kPinnedApiPin and bump "
            "kCurrentApiVersion (AGENTS.md p.4)"
        )

    m_ver = re.search(
        r"kCurrentApiVersion\s*=\s*(0[xX][0-9A-Fa-f']+)", auto_text
    )
    if not m_ver:
        errors.append("abi_autogen.hpp: missing kCurrentApiVersion literal")
    else:
        base_entries, base_ver = _abi_base_table(repo_root)
        if base_entries is not None and base_ver is not None:
            cur_ver = int(m_ver.group(1).replace("'", ""), 16)
            if base_entries != entries and cur_ver == int(
                base_ver.replace("'", ""), 16
            ):
                errors.append(
                    "ABI table changed without kCurrentApiVersion bump "
                    f"(table {len(base_entries)} -> {len(entries)} X entries, "
                    "version still "
                    f"{m_ver.group(1)}) — bump kCurrentApiVersion "
                    "(AGENTS.md p.4)"
                )

    m_struct = re.search(r"struct CoreApiTable \{(.*?)\};", auto_text, re.DOTALL)
    if not m_struct:
        errors.append("abi_autogen.hpp: cannot find struct CoreApiTable")
    else:
        for line in m_struct.group(1).splitlines():
            code = line.split("//", 1)[0].strip()
            if not code or code.startswith("#"):
                continue
            if code.startswith("uint32_t version") or code.startswith(
                "uint32_t pin"
            ):
                continue
            if "DOTA_SDK_API_TABLE" in code:
                continue
            errors.append(
                "CoreApiTable has a hand-written member "
                f"({code.strip()}): extend ABI only via "
                "DOTA_SDK_API_TABLE X-Macro (AGENTS.md p.4)"
            )
    return errors, info


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Verify Fentanyl SDK codegen, Buck2 build, COFF .obj purity, tests, and header hygiene."
    )
    args = parser.parse_args()

    repo_root = find_repo_root()
    print(f"[verify] Repository root: {repo_root}")

    hygiene_errors = run_hygiene_checks(
        repo_root / "sdk" / "include", repo_root
    )
    hygiene_errors += run_hygiene_checks(repo_root / "plugins", repo_root)
    if hygiene_errors:
        print("[verify] SDK hygiene check FAILED:", file=sys.stderr)
        for v in hygiene_errors:
            print(f"  - {v}", file=sys.stderr)
        return 1
    print("[verify] SDK hygiene check PASSED (0 violations in sdk/include/ + plugins/)")

    # NOTE: the generated-header structure gate (tools/check/) was removed
    # with the Python layer; layout is frozen with the committed headers.
    scratch_errors, scratch_allowed = run_scratch_checks(repo_root / "sdk" / "include")
    if scratch_errors:
        print("[verify] SDK scratch-buffer check FAILED:", file=sys.stderr)
        for v in scratch_errors:
            print(f"  - {v}", file=sys.stderr)
        return 1
    print(
        f"[verify] SDK scratch-buffer check PASSED "
        f"({scratch_allowed} legacy/intentional uses documented in "
        f"sdk/include/dota/**, 0 new shared buffers)"
    )

    pin_errors, pin_info = run_abi_pin_gate(repo_root)
    if pin_errors:
        print("[verify] ABI pin check FAILED:", file=sys.stderr)
        for v in pin_errors:
            print(f"  - {v}", file=sys.stderr)
        return 1
    print(
        f"[verify] ABI pin check PASSED "
        f"(entries={pin_info.get('entries')} "
        f"pin=0x{pin_info.get('pin', 0):08X})"
    )

    build_proc = run_step(
        [find_buck2(), "build", "-j", "4", "//...", "--show-output"],
        cwd=repo_root,
        label="Buck2 build all targets",
    )
    outputs = parse_show_output(build_proc.stdout, repo_root)

    resolved: dict[str, Path] = {}
    for target, ext in REQUIRED_TARGETS:
        p = pick_output(outputs, target, ext)
        if not p.exists():
            raise RuntimeError(f"Output path for {target} does not exist: {p}")
        resolved[target] = p
        print(f"[verify] Output {target} -> {p}")

    obj_targets = sorted(
        t for t in outputs if ":" in t and t.split(":", 1)[1].endswith("_obj")
    )
    if not obj_targets:
        raise RuntimeError("No *_obj targets found in buck2 build --show-output")

    safe_externals = load_safe_coff_externals(
        repo_root / "host" / "src" / "coff_loader.cpp"
    )
    coff_failures: list[tuple[str, Path, list[str]]] = []
    for t in obj_targets:
        obj_path = pick_output(outputs, t, ".obj")
        errs = audit_coff_obj(obj_path, safe_externals)
        if errs:
            coff_failures.append((t, obj_path, errs))
        else:
            print(f"[verify] COFF audit OK: {t} ({obj_path.name})")

    if coff_failures:
        print("[verify] COFF .obj audit FAILED:", file=sys.stderr)
        for t, p, errs in coff_failures:
            print(f"  - {t} ({p}): {'; '.join(errs)}", file=sys.stderr)
        return 1

    test_cmd = [
        str(resolved["//tests:fentanyl_sdk_tests"]),
        "--host-dll",
        str(resolved["//host:fentanyl_host"]),
        "--test-dll",
        str(resolved["//tests:test_omni_plugin_dll"]),
        "--test-obj",
        str(resolved["//tests:test_omni_plugin_obj"]),
        "--farmer-dll",
        str(resolved["//plugins:safe_auto_farmer_dll"]),
        "--farmer-obj",
        str(resolved["//plugins:safe_auto_farmer_obj"]),
    ]
    run_step(test_cmd, cwd=repo_root, label="Run fentanyl_sdk_tests")

    print(
        f"[verify] ALL CHECKS PASSED ({len(obj_targets)} COFF .obj audited, tests green, hygiene clean)"
    )
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        print(f"[verify] ERROR: {exc}", file=sys.stderr)
        sys.exit(1)
