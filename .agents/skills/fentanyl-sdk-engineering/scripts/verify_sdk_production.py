#!/usr/bin/env python3
"""
Production verification gate for the Fentanyl C++20/23 Dual-Backend SDK.

Stages:
  1. Static regex hygiene scan across sdk/include/ (no exceptions, RTTI, CRT STL, or hardcoded offsets).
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
IMAGE_SCN_CNT_UNINITIALIZED_DATA = 0x80
VALID_AMD64_RELOCS = {0, 1, 3, 4, 5, 6, 7, 8, 9}

REQUIRED_TARGETS: tuple[tuple[str, str], ...] = (
    ("//host:fentanyl_host", ".dll"),
    ("//tests:fentanyl_sdk_tests", ".exe"),
    ("//tests:test_omni_plugin_dll", ".dll"),
    ("//tests:test_omni_plugin_obj", ".obj"),
    ("//plugins:safe_auto_farmer_dll", ".dll"),
    ("//plugins:safe_auto_farmer_obj", ".obj"),
    # SAM-68 сьюты — те же флаги, что `just test`: полный прогон явный,
    # а не через FindArtifactFallback (тот молча пропускает сьюты, если
    # раскладка buck-out не совпала с подстроками поиска).
    ("//plugins:sam68_tinker_farm_dll", ".dll"),
    ("//plugins:sam68_tinker_farm_obj", ".obj"),
    ("//plugins:sam68_stacker_dll", ".dll"),
    ("//plugins:sam68_stacker_obj", ".obj"),
    ("//plugins:sam68_ward_tri_dll", ".dll"),
    ("//plugins:sam68_ward_tri_obj", ".obj"),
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
    ("dynamic_cast", re.compile(r"\bdynamic_cast\b")),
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


COFF_OBJECTS_DIRNAME = "__objects__"

# Группы dota_plugin: :<name>_dll + :<name>_coff + :<name>_obj.
COFF_GROUP_KINDS: tuple[str, ...] = ("_dll", "_coff", "_obj")

# Агрегаты без собственных объектов; в группы не входят.
COFF_AGGREGATE_TARGETS: frozenset[str] = frozenset(
    {
        "//plugins:all_plugins_dll",
        "//plugins:all_plugins_coff",
    }
)


def coff_group_key(target: str) -> tuple[str, str, str] | None:
    """Разобрать нормализованный таргет в (package, base, kind).

    `//plugins:safe_auto_farmer_coff` -> (`//plugins`, `safe_auto_farmer`,
    `_coff`). None для не-dota_plugin таргетов и агрегатов.
    """
    t = normalize_target(target)
    if t in COFF_AGGREGATE_TARGETS:
        return None
    if ":" not in t:
        return None
    package, name = t.split(":", 1)
    for kind in COFF_GROUP_KINDS:
        if name.endswith(kind) and len(name) > len(kind):
            return (package, name[: -len(kind)], kind)
    return None


def discover_coff_groups(
    outputs: dict[str, list[Path]], packages: tuple[str, ...]
) -> dict[tuple[str, str], dict[str, str]]:
    """Сгруппировать dota_plugin-выходы по (package, имя плагина).

    Новые плагины подхватываются автоматически (через `//plugins/...` в
    show-output); цели вне dota_plugin под суффикс не подпадают.
    """
    groups: dict[tuple[str, str], dict[str, str]] = {}
    for target in outputs:
        key = coff_group_key(target)
        if key is None:
            continue
        package, base, kind = key
        if package not in packages:
            continue
        groups.setdefault((package, base), {})[kind] = normalize_target(target)
    return groups


def resolve_group_obj(
    outputs: dict[str, list[Path]],
    package: str,
    base: str,
    group: dict[str, str],
) -> Path:
    """Разрешить единственный COFF .obj одной dota_plugin-группы.

    Объединение (без дублей): (a) .obj-строки show-output под ключами
    группы `_obj` / `_coff` и (б) рекурсивно `__objects__/**/*.obj` рядом
    с sibling
    `_coff`-библиотекой. show-output НЕ отдаёт строк для `:name_obj`-алиасов
    (`:coff[objects]`) и filegroup поверх них (у цепочки нет DefaultInfo
    default outputs): билд завершается с кодом 0 и пустым листингом. Сами
    объекты при этом скомпилированы и материализованы (иначе не собрался бы
    архив `:name_coff`, у которого default output есть всегда), лежат в
    `<target-dir>/__objects__/` (prelude `_OBJECTS_FOLDER`).

    Ровно один .obj на группу (single-source инвариант dota_plugin); иначе —
    громкая ошибка, а не молча суженный аудит.
    """
    candidates: list[Path] = []
    for kind in ("_obj", "_coff"):
        target = group.get(kind)
        if not target:
            continue
        for p in outputs.get(target, []):
            if p.suffix.lower() == ".obj":
                candidates.append(p)
    coff_target = group.get("_coff")
    if coff_target is None:
        raise RuntimeError(
            f"{package}:{base}: no _coff build output "
            f"(have kinds {sorted(group)}); refusing to audit a plugin "
            "without its COFF static library"
        )
    lib_outputs = outputs.get(coff_target, [])
    if len(lib_outputs) != 1:
        raise RuntimeError(
            f"{coff_target} must map to exactly one build output, "
            f"got {len(lib_outputs)}"
        )
    obj_dir = lib_outputs[0].parent / COFF_OBJECTS_DIRNAME
    if not obj_dir.is_dir():
        try:
            siblings = sorted(p.name for p in lib_outputs[0].parent.iterdir())
        except OSError:
            siblings = []
        raise RuntimeError(
            f"{coff_target}: missing {COFF_OBJECTS_DIRNAME} directory under "
            f"{lib_outputs[0].parent} (contents: {siblings}); "
            "the _coff objects were not materialized"
        )
    # Рекурсивно: prelude именует объекты по qualified short_path
    # (<pkg>/<src>.cpp.obj), поэтому .obj лежит во вложенном каталоге,
    # а не плоско. Инвариант тот же — ровно один .obj на группу.
    derived = sorted(obj_dir.rglob("*.obj"))
    if len(derived) != 1:
        raise RuntimeError(
            f"{coff_target} must map to exactly one .obj "
            f"(dota_plugin single-source invariant), got {len(derived)}: "
            f"{[str(p.relative_to(obj_dir)) for p in derived]}"
        )
    candidates.extend(derived)
    uniq: list[Path] = []
    seen: set[str] = set()
    for p in candidates:
        key = str(p.resolve())
        if key not in seen:
            seen.add(key)
            uniq.append(p)
    if len(uniq) != 1:
        raise RuntimeError(
            f"{package}:{base}: expected exactly one COFF .obj, "
            f"got {len(uniq)}: {[str(p) for p in uniq]}"
        )
    return uniq[0]


def resolve_required_obj(outputs: dict[str, list[Path]], obj_target: str) -> Path:
    """Разрешить REQUIRED-запись `//pkg:name_obj` в файл .obj."""
    t = normalize_target(obj_target)
    if ":" not in t or not t.split(":", 1)[1].endswith("_obj"):
        raise RuntimeError(f"not an _obj target: {obj_target}")
    package, name = t.split(":", 1)
    base = name[: -len("_obj")]
    groups = discover_coff_groups(outputs, (package,))
    group = groups.get((package, base))
    if group is None:
        raise RuntimeError(
            f"Missing Buck2 output for required target {obj_target} "
            f"(no _dll/_coff/_obj lines for {package}:{base})"
        )
    return resolve_group_obj(outputs, package, base, group)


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
        # Как AuditParsed: только EXTERNAL-класс; weak/static-неопределённые
        # символы лоадер игнорирует, их должен игнорировать и аудит.
        if storage_class != IMAGE_SYM_CLASS_EXTERNAL or not name:
            pass
        elif 1 <= sec_num <= nsec:
            defined_externals.add(name)
        elif sec_num == IMAGE_SYM_UNDEFINED:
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

    # Section rules mirror AuditParsed in host/src/coff_loader.cpp step by
    # step: the audit must reject what the loader rejects, otherwise green
    # here != loadable there. Order matters: AuditParsed does NOT skip a
    # section after the .CRT$XCU payload check (zero payload is tolerated
    # but the section still goes through the overflow/truncation/reloc-type
    # checks), and it checks relocations whenever NumberOfRelocations != 0
    # even if PointerToRelocations == 0 (reading offset 0, usually a reject).
    bad_relocs: set[int] = set()
    for si in range(nsec):
        hdr = data[sec_off + si * 40 : sec_off + (si + 1) * 40]
        raw_name, _vsz, _va, raw_sz, raw_ptr, ptr_rel, _plin, nrel, _nlin, sec_chars = (
            struct.unpack_from("<8sIIIIIIHHI", hdr, 0)
        )
        sname = raw_name.split(b"\x00", 1)[0].decode("utf-8", "replace")
        if (
            sname == ".tls"
            or sname.startswith(".tls$")
            or sname in ("$TSS", ".tdata", ".tbss")
        ):
            errors.append(f"section '{sname}' rejected: COFF modules must not carry TLS")
            continue
        if sname.startswith(".CRT$XCU"):
            if (
                raw_ptr != 0
                and raw_ptr + raw_sz <= len(data)
                and (sec_chars & IMAGE_SCN_CNT_UNINITIALIZED_DATA) == 0
                and any(b != 0 for b in data[raw_ptr : raw_ptr + raw_sz])
            ):
                errors.append(
                    f"section '{sname}' rejected: non-zero .CRT$XCU payload means "
                    "dynamic initialization the loader would silently skip"
                )
            # No continue: like AuditParsed, a tolerated (zero-payload) .CRT$XCU
            # section still goes through the overflow/truncation/reloc checks.
        if sec_chars & IMAGE_SCN_LNK_NRELOC_OVFL:
            errors.append(
                f"section '{sname}' uses extended relocation counts (unsupported)"
            )
            continue
        if nrel == 0:
            continue
        if ptr_rel + nrel * 10 > len(data):
            errors.append(f"section '{sname}' has a truncated relocation table")
            continue
        for ri in range(nrel):
            _rva, _rsym, rtype = struct.unpack_from("<IIH", data, ptr_rel + ri * 10)
            if rtype not in VALID_AMD64_RELOCS:
                bad_relocs.add(rtype)

    if bad_relocs:
        errors.append(f"unsupported AMD64 relocation types: {sorted(bad_relocs)}")

    return errors


def run_hygiene_checks(sdk_include_dir: Path) -> list[str]:
    violations: list[str] = []
    if not sdk_include_dir.is_dir():
        return [f"missing sdk include directory: {sdk_include_dir}"]

    for path in sorted(sdk_include_dir.rglob("*")):
        if not path.is_file():
            continue
        rel = path.relative_to(sdk_include_dir.parent.parent).as_posix()
        text = path.read_text(encoding="utf-8", errors="replace")
        for lineno, line in enumerate(text.splitlines(), start=1):
            stripped = line.lstrip()
            if stripped.startswith(("//", "*", "/*")):
                # Rule names/patterns are about code, not prose in comments.
                continue
            for rule_name, regex in HYGIENE_PATTERNS:
                if regex.search(line):
                    violations.append(f"{rel}:{lineno} [{rule_name}] {line.strip()}")
    return violations


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Verify Fentanyl SDK codegen, Buck2 build, COFF .obj purity, tests, and header hygiene."
    )
    args = parser.parse_args()

    repo_root = find_repo_root()
    print(f"[verify] Repository root: {repo_root}")

    hygiene_errors = run_hygiene_checks(repo_root / "sdk" / "include")
    if hygiene_errors:
        print("[verify] SDK hygiene check FAILED:", file=sys.stderr)
        for v in hygiene_errors:
            print(f"  - {v}", file=sys.stderr)
        return 1
    print("[verify] SDK hygiene check PASSED (0 violations in sdk/include/)")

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

    build_proc = run_step(
        [find_buck2(), "build", "-j", "4", "//...", "--show-output"],
        cwd=repo_root,
        label="Buck2 build all targets",
    )
    outputs = parse_show_output(build_proc.stdout, repo_root)

    resolved: dict[str, Path] = {}
    for target, ext in REQUIRED_TARGETS:
        if ext == ".obj":
            # :<name>_obj — alias на :<name>_coff[objects]; show-output строк
            # для него не отдаёт (см. resolve_group_obj), путь выводится из
            # sibling :<name>_coff-библиотеки.
            p = resolve_required_obj(outputs, target)
        else:
            p = pick_output(outputs, target, ext)
        if not p.exists():
            raise RuntimeError(f"Output path for {target} does not exist: {p}")
        resolved[target] = p
        print(f"[verify] Output {target} -> {p}")

    groups = discover_coff_groups(outputs, ("//plugins", "//tests"))
    if not groups:
        raise RuntimeError(
            "No COFF plugin groups found in buck2 build --show-output"
        )

    safe_externals = load_safe_coff_externals(
        repo_root / "host" / "src" / "coff_loader.cpp"
    )
    coff_failures: list[tuple[str, Path, list[str]]] = []
    for package, base in sorted(groups):
        # Гейт инварианта dota_plugin (SAM-70): :<name>_coff собирается ровно из одного
        # исходника — resolve_group_obj требует ровно один .obj на группу и громко
        # падает иначе. Молча брать первый из нескольких нельзя: аудит занизил
        # бы покрытие.
        t = f"{package}:{base}"
        obj_path = resolve_group_obj(outputs, package, base, groups[(package, base)])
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
        "--sam68-tinker-dll",
        str(resolved["//plugins:sam68_tinker_farm_dll"]),
        "--sam68-tinker-obj",
        str(resolved["//plugins:sam68_tinker_farm_obj"]),
        "--sam68-stacker-dll",
        str(resolved["//plugins:sam68_stacker_dll"]),
        "--sam68-stacker-obj",
        str(resolved["//plugins:sam68_stacker_obj"]),
        "--sam68-ward-dll",
        str(resolved["//plugins:sam68_ward_tri_dll"]),
        "--sam68-ward-obj",
        str(resolved["//plugins:sam68_ward_tri_obj"]),
    ]
    run_step(test_cmd, cwd=repo_root, label="Run fentanyl_sdk_tests")

    print(
        f"[verify] ALL CHECKS PASSED ({len(groups)} COFF .obj audited, tests green, hygiene clean)"
    )
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        print(f"[verify] ERROR: {exc}", file=sys.stderr)
        sys.exit(1)
