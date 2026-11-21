#!/usr/bin/env python3
"""Pull a dezlock dump into the SDK the project actually compiles.

The raw dump stays in source2-dump/schema-dump/ (gitignored). This script:

  * copies the runtime-resolved internal SDK (schema classes, enums) for every
    game module that the dump described with a `<module>.txt`
  * rebuilds third_party/internal-sdk/_patterns.hpp and _globals.hpp from
    source2-dump/patterns.json
  * emits third_party/internal-sdk/_netprops.hpp (class -> field -> metadata
    flags) and _schema_manifest.hpp (patch-drift fingerprint) from
    `<dump>/_all-modules.json`; a missing aggregated JSON is warn+skip

RVA tables under schema-dump/<game>/sdk/_globals.hpp are intentionally ignored.
Globals are resolved by scanning the signatures in patterns.json.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import schema_manifest

REPO_ROOT = Path(__file__).resolve().parent.parent
VENDOR_SDK = REPO_ROOT / "third_party" / "internal-sdk"
PATTERNS_JSON = REPO_ROOT / "source2-dump" / "patterns.json"
ROOT_HEADERS = ("_all-enums.hpp", "schema_runtime.hpp", "types.hpp")
DETAIL_END = "} // namespace detail"


def _rel(path: Path) -> str:
    """Repo-relative display path; absolute when outside the repo (read-only
    dumps live in another checkout)."""
    try:
        return path.resolve().relative_to(REPO_ROOT.resolve()).as_posix()
    except ValueError:
        return path.as_posix()


def _env_path(name: str) -> Path | None:
    raw = os.environ.get(name)
    if not raw:
        return None
    path = Path(raw).expanduser()
    return path if path.exists() else None


def _is_dump_dir(path: Path | None) -> bool:
    return bool(path) and (path / "internal-sdk").is_dir()


def newest_dump_dir(repo_root: Path) -> Path | None:
    candidates: list[Path] = []
    env_dir = _env_path("FENTANYL_DUMP_DIR")
    if env_dir and _is_dump_dir(env_dir):
        candidates.append(env_dir)
    schema_root = repo_root / "source2-dump" / "schema-dump"
    if schema_root.is_dir():
        candidates.extend(p for p in schema_root.iterdir() if _is_dump_dir(p))
    if not candidates:
        return None
    return max(candidates, key=lambda p: p.stat().st_mtime)


def game_modules(dump_dir: Path) -> list[str]:
    isdk = dump_dir / "internal-sdk"
    names: list[str] = []
    for entry in sorted(isdk.iterdir()):
        if entry.is_dir() and (dump_dir / f"{entry.name}.txt").is_file():
            names.append(entry.name)
    return names


def mirror_tree(src: Path, dst: Path) -> tuple[int, int]:
    """Copy src onto dst. Return (written, removed) file counts."""
    dst.mkdir(parents=True, exist_ok=True)
    keep: set[str] = set()
    written = 0
    for path in src.rglob("*"):
        if not path.is_file():
            continue
        rel = path.relative_to(src).as_posix()
        keep.add(rel)
        target = dst / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        if not target.exists() or target.stat().st_size != path.stat().st_size:
            shutil.copy2(path, target)
            written += 1
        elif path.read_bytes() != target.read_bytes():
            shutil.copy2(path, target)
            written += 1
    removed = 0
    for path in list(dst.rglob("*")):
        if not path.is_file():
            continue
        rel = path.relative_to(dst).as_posix()
        if rel not in keep:
            path.unlink()
            removed += 1
    for dirpath in sorted((p for p in dst.rglob("*") if p.is_dir()), reverse=True):
        if not any(dirpath.iterdir()):
            dirpath.rmdir()
    return written, removed


_INCLUDE_RE = re.compile(r'#include\s+"([^"]+\.hpp)"')


def _headers_by_name(module_dir: Path) -> dict[str, list[Path]]:
    found: dict[str, list[Path]] = {}
    if not module_dir.is_dir():
        return found
    for path in module_dir.rglob("*.hpp"):
        found.setdefault(path.name, []).append(path)
    return found


def _prefer_header(paths: list[Path]) -> Path:
    structs = [path for path in paths if path.parent.name == "structs"]
    return sorted(structs or paths)[0]


def repair_same_module_parents(module: str, foreign: str) -> int:
    """Point a module at its own parent header when the dump linked the other module."""
    own = _headers_by_name(VENDOR_SDK / module)
    if not own:
        return 0
    rewritten = 0
    for header in (VENDOR_SDK / module).rglob("*.hpp"):
        text = header.read_text(encoding="utf-8")

        def replace(match: re.Match[str], header: Path = header) -> str:
            include = match.group(1).replace("\\", "/")
            parts = include.split("/")
            if foreign not in parts:
                return match.group(0)
            name = parts[-1]
            candidates = own.get(name)
            if not candidates:
                return match.group(0)
            target = _prefer_header(candidates)
            if target.resolve() == header.resolve():
                return match.group(0)
            relative = Path(os.path.relpath(target, header.parent)).as_posix()
            return f'#include "{relative}"'

        updated = _INCLUDE_RE.sub(replace, text)
        if updated != text:
            header.write_text(updated, encoding="utf-8", newline="\n")
            rewritten += 1
    if rewritten:
        print(
            f"[import_schema] retargeted {rewritten} {module} includes "
            f"onto {module} instead of {foreign}"
        )
    return rewritten


def repair_schema_runtime() -> None:
    """dezlock's VFUNC macro writes `return ret{}`, which is not C++ when
    ret is a pointer (`return void*{}`). Keep the dump, repair the macro."""
    path = VENDOR_SDK / "schema_runtime.hpp"
    text = path.read_text(encoding="utf-8")
    broken = "if (!_vt) return ret{};"
    fixed = "if (!_vt) { ret _z{}; return _z; }"
    if broken not in text:
        return
    path.write_text(text.replace(broken, fixed), encoding="utf-8", newline="\n")
    print("[import_schema] repaired VFUNC null return in schema_runtime.hpp")


def sync_internal_sdk(dump_dir: Path) -> None:
    src_root = dump_dir / "internal-sdk"
    modules = game_modules(dump_dir)
    if not modules:
        raise SystemExit(f"no game modules under {src_root}")
    print(f"[import_schema] dump={dump_dir}")
    print(f"[import_schema] modules={', '.join(modules)}")
    for name in modules:
        written, removed = mirror_tree(src_root / name, VENDOR_SDK / name)
        print(f"  {name}: {written} updated, {removed} removed")
    for header in ROOT_HEADERS:
        src = src_root / header
        if not src.is_file():
            print(f"  skip missing {header}")
            continue
        dst = VENDOR_SDK / header
        if not dst.exists() or src.read_bytes() != dst.read_bytes():
            shutil.copy2(src, dst)
            print(f"  root {header}: updated")
        else:
            print(f"  root {header}: unchanged")
    repair_schema_runtime()
    repair_same_module_parents("client", "server")
    repair_same_module_parents("server", "client")


def module_ns(module: str) -> str:
    name = module.lower()
    if name.endswith(".dll"):
        name = name[: -len(".dll")]
    if not name.isidentifier():
        raise SystemExit(f"module name is not a C++ identifier: {module}")
    return name


def wildcard_width(pattern: str, offset: int) -> int:
    tokens = pattern.split()
    if offset < 0 or offset >= len(tokens) or tokens[offset] != "??":
        raise SystemExit(
            f"displacement at byte {offset} is not a wildcard in: {pattern}"
        )
    width = 0
    index = offset
    while index < len(tokens) and tokens[index] == "??":
        width += 1
        index += 1
    if width not in (1, 4):
        raise SystemExit(f"unsupported displacement width {width} in: {pattern}")
    return width


def disp_extractor(width: int) -> str:
    return "extract_u8_disp" if width == 1 else "extract_u32_disp"


def fnv1a_32(text: str) -> int:
    h = 2166136261
    for b in text.encode("utf-8"):
        h ^= b
        h = (h * 16777619) & 0xFFFFFFFF
    return h


def _meta_name(entry: object) -> str | None:
    """Normalize one metadata entry to its flag name.

    The dump stores metadata as plain strings (``"MPropertyFriendlyName"``);
    tolerate ``{"name": ...}`` dicts in case a future dump enriches them.
    """
    if isinstance(entry, str):
        return entry
    if isinstance(entry, dict):
        name = entry.get("name")
        return str(name) if name else None
    return None


def _cpp_str(value: str) -> str:
    return json.dumps(value)


def cpp_string(text: str) -> str:
    return _cpp_str(text)


def write_netprops(dump_dir: Path) -> dict | None:
    """Emit ``third_party/internal-sdk/_netprops.hpp`` from the dump.

    One sorted row per (class, field, metadata-name) triple, plus
    class-level metadata rows with an empty field name. ``MNetwork*``
    flags (when a dump carries them) land in the same table and get an
    ``IsNetworkMeta`` predicate; this dump generation is reported in the
    log line so a patch that reintroduces network metadata is visible.
    Returns summary counts, or None on warn+skip (no ``_all-modules.json``).
    """
    data = schema_manifest.load_all_modules(dump_dir)
    if data is None:
        return None
    rows: list[tuple[int, int, int, str, str, str]] = []
    classes_with_meta = 0
    network_rows = 0
    for module in data.get("modules", []):
        for cls in module.get("classes", []):
            class_name = str(cls.get("name", "?"))
            class_hash = fnv1a_32(class_name)
            class_metas = [m for m in (cls.get("metadata") or []) if _meta_name(m)]
            if class_metas:
                classes_with_meta += 1
            for meta in class_metas:
                name = _meta_name(meta)
                rows.append((class_hash, 0, fnv1a_32(name), class_name, "", name))
                network_rows += name.startswith("MNetwork")
            for field in cls.get("fields", []):
                field_name = str(field.get("name", "?"))
                field_hash = fnv1a_32(field_name)
                for meta in field.get("metadata", []) or []:
                    name = _meta_name(meta)
                    if not name:
                        continue
                    rows.append(
                        (class_hash, field_hash, fnv1a_32(name), class_name, field_name, name)
                    )
                    network_rows += name.startswith("MNetwork")
    rows.sort()
    network_names = sorted({r[5] for r in rows if r[5].startswith("MNetwork")})

    lines = [
        "// Generated by tools/import_schema.py — DO NOT EDIT.",
        "// Dump: %s" % _dump_rel(dump_dir),
        "// Per-field schema metadata (class -> field -> metadata flags).",
        "// Rows cover every metadata flag the dump carries (MNetwork* when",
        "// present, MProperty* and friends otherwise); offsets still come from",
        "// the per-module SDK headers, never from this table.",
        "// Host/tooling-only index; not part of the plugin ABI.",
        "#pragma once",
        "#ifndef SDK_GEN_DOTA2_NETPROPS_HPP",
        "#define SDK_GEN_DOTA2_NETPROPS_HPP",
        "",
        "#include <array>",
        "#include <cstdint>",
        "#include <string_view>",
        "",
        "namespace schema_netprops {",
        "",
        "struct FieldMeta {",
        "  uint32_t class_hash;  // FNV-1a of the class name",
        "  uint32_t field_hash;  // FNV-1a of the field name (0 for class-level rows)",
        "  uint32_t meta_hash;   // FNV-1a of the metadata flag name",
        '  const char* class_name; // "" never null; empty field_name == class-level row',
        "  const char* field_name;",
        "  const char* meta;",
        "};",
        "",
        f"inline constexpr std::array<FieldMeta, {len(rows)}> kFieldMeta = {{",
        "{",
    ]
    for ch, fh, mh, cn, fn, mn in rows:
        lines.append(
            f"    {{0x{ch:08x}u, 0x{fh:08x}u, 0x{mh:08x}u, "
            f"{_cpp_str(cn)}, {_cpp_str(fn)}, {_cpp_str(mn)}}},"
        )
    lines += [
        "}};",
        "",
        "constexpr uint32_t Hash(std::string_view text) noexcept {",
        "  uint32_t h = 2166136261u;",
        "  for (char c : text) {",
        "    h ^= static_cast<uint8_t>(c);",
        "    h *= 16777619u;",
        "  }",
        "  return h;",
        "}",
        "",
        "constexpr bool HasMeta(uint32_t class_hash, uint32_t field_hash,",
        "                       uint32_t meta_hash) noexcept {",
        "  size_t lo = 0;",
        "  size_t hi = kFieldMeta.size();",
        "  while (lo < hi) {",
        "    const size_t mid = lo + (hi - lo) / 2;",
        "    const auto& e = kFieldMeta[mid];",
        "    if (e.class_hash < class_hash ||",
        "        (e.class_hash == class_hash &&",
        "         (e.field_hash < field_hash ||",
        "          (e.field_hash == field_hash && e.meta_hash < meta_hash)))) {",
        "      lo = mid + 1;",
        "    } else if (e.class_hash == class_hash && e.field_hash == field_hash &&",
        "               e.meta_hash == meta_hash) {",
        "      return true;",
        "    } else {",
        "      hi = mid;",
        "    }",
        "  }",
        "  return false;",
        "}",
        "",
    ]
    if network_names:
        lines.append("inline constexpr std::array<uint32_t, %d> kNetworkMetaHashes = {{" % len(network_names))
        for name in network_names:
            lines.append(f"    0x{fnv1a_32(name):08x}u, // {name}")
        lines.append("}};")
    else:
        lines.append("// This dump carries no MNetwork* flags; the set is empty by data,")
        lines.append("// not by omission — a future dump reintroduces them automatically.")
        lines.append("inline constexpr std::array<uint32_t, 0> kNetworkMetaHashes = {};")
    lines += [
        "",
        "constexpr bool IsNetworkMeta(uint32_t meta_hash) noexcept {",
        "  for (uint32_t h : kNetworkMetaHashes) {",
        "    if (h == meta_hash)",
        "      return true;",
        "  }",
        "  return false;",
        "}",
        "",
        "} // namespace schema_netprops",
        "",
        "#endif // SDK_GEN_DOTA2_NETPROPS_HPP",
        "",
    ]
    out = VENDOR_SDK / "_netprops.hpp"
    out.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    summary = {
        "rows": len(rows),
        "classes_with_meta": classes_with_meta,
        "network_rows": network_rows,
    }
    print(
        "[import_schema] wrote %s (rows=%d classes_with_meta=%d MNetwork*=%d)"
        % (_rel(out), summary["rows"], summary["classes_with_meta"], summary["network_rows"])
    )
    return summary


def _dump_rel(dump_dir: Path) -> str:
    return _rel(dump_dir)


def selected_entries(game: str) -> list[dict]:
    data = json.loads(PATTERNS_JSON.read_text(encoding="utf-8"))
    selected: list[dict] = []
    for entry in data["entries"]:
        owner = entry.get("game")
        if owner and owner != game:
            continue
        selected.append(entry)
    return selected


def emit_namespace(entry: dict) -> list[str]:
    name = entry["name"]
    mode = entry.get("mode", "rip")
    lines = [f"namespace {name} {{"]
    if mode == "disp":
        lines.append(f"constexpr const char *sig = {cpp_string(entry['pattern'])};")
        lines.append(f"constexpr int disp_offset = {int(entry['disp_offset'])};")
        if "expect" in entry:
            # Semantic guard only: the displacement is still extracted from the
            # matched cluster. A mismatch disables the resolver instead of
            # silently returning a value from a different instruction.
            lines.append(f"constexpr uint32_t expect = {int(entry['expect'])}u;")
    elif mode == "derived":
        lines.append(
            f"constexpr const char *derived_from = {cpp_string(entry['derived_from'])};"
        )
        lines.append(
            f"constexpr const char *chain_pattern = {cpp_string(entry['chain_pattern'])};"
        )
        lines.append(
            f"constexpr int chain_extract_offset = {int(entry['chain_extract_offset'])};"
        )
    else:
        lines.append(f"constexpr const char *sig = {cpp_string(entry['pattern'])};")
        lines.append(f"constexpr int rip_offset = {int(entry['rip_offset'])};")
    lines.append(f"}} // namespace {name}")
    lines.append("")
    return lines


def emit_disp_resolver(entry: dict) -> list[str]:
    name = entry["name"]
    resolver = entry.get("resolver") or f"resolve_{name}"
    width = wildcard_width(entry["pattern"], int(entry["disp_offset"]))
    extract = disp_extractor(width)
    module = entry["module"]
    lines = [
        f"inline uint32_t {resolver}() noexcept {{",
        "  static uint32_t s_value = 0;",
        "  static bool s_checked = false;",
        "  if (!s_checked) {",
        "    s_checked = true;",
        f"    uint32_t value = detail::{extract}({cpp_string(module)}, {name}::sig,",
        f"                                {name}::disp_offset);",
    ]
    if "expect" in entry:
        lines += [
            f"    if (value == {name}::expect)",
            "      s_value = value;",
            "    // mismatch stays 0: fail closed, never fall back to a stale value",
        ]
    else:
        lines += ["    s_value = value;"]
    lines += [
        "  }",
        "  return s_value;",
        "}",
        "",
    ]
    return lines


def keep_scanner(patterns_hpp: Path) -> str:
    if not patterns_hpp.is_file():
        raise SystemExit(f"missing pattern scanner header: {patterns_hpp}")
    text = patterns_hpp.read_text(encoding="utf-8")
    marker = text.find(DETAIL_END)
    if marker < 0:
        raise SystemExit(f"{patterns_hpp} has no {DETAIL_END!r} marker")
    return text[: marker + len(DETAIL_END)]


def write_patterns(entries: list[dict], dump_dir: Path) -> None:
    out = VENDOR_SDK / "_patterns.hpp"
    grouped: dict[str, list[dict]] = {}
    for entry in entries:
        grouped.setdefault(module_ns(entry["module"]), []).append(entry)

    scanner = keep_scanner(out)
    pragma = scanner.find("#pragma once")
    if pragma < 0:
        raise SystemExit(f"{out} has no include guard")
    note = (
        "// Generated by tools/import_schema.py — DO NOT EDIT.\n"
        f"// Dump: {_rel(dump_dir)}\n"
        "// Signatures: source2-dump/patterns.json (no RVA constants)."
    )
    lines = [
        note,
        scanner[pragma:],
        "",
    ]
    for ns, group in grouped.items():
        lines.append(f"namespace {ns} {{")
        lines.append("")
        for entry in group:
            lines.extend(emit_namespace(entry))
        for entry in group:
            if entry.get("mode") == "disp":
                lines.extend(emit_disp_resolver(entry))
        lines.append(f"}} // namespace {ns}")
        lines.append("")
    lines.append("} // namespace patterns")
    lines.append("")
    lines.append("#endif // SDK_GEN_DOTA2_PATTERNS_HPP")
    lines.append("")
    out.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    print(f"[import_schema] wrote {_rel(out)}")


def emit_rip_resolver(ns: str, entry: dict) -> list[str]:
    name = entry["name"]
    return [
        f"inline uintptr_t resolve_{name}() noexcept {{",
        "  static uintptr_t s_addr = 0;",
        "  return detail::resolve_rip_cached(",
        f"      s_addr, {cpp_string(entry['module'])}, "
        f"::patterns::{ns}::{name}::sig,",
        f"      ::patterns::{ns}::{name}::rip_offset);",
        "}",
        "",
    ]


def emit_base_plus(ns: str, entry: dict) -> list[str]:
    name = entry["name"]
    base = entry["derived_from"]
    width = wildcard_width(entry["chain_pattern"], int(entry["chain_extract_offset"]))
    extract = disp_extractor(width)
    return [
        f"inline uintptr_t resolve_{name}() noexcept {{",
        "  static uintptr_t s_addr = 0;",
        "  if (!s_addr) {",
        f"    uintptr_t base = resolve_{base}();",
        "    if (!base)",
        "      return 0;",
        f"    uint32_t disp = ::patterns::detail::{extract}(",
        f"        {cpp_string(entry['module'])}, "
        f"::patterns::{ns}::{name}::chain_pattern,",
        f"        ::patterns::{ns}::{name}::chain_extract_offset);",
        "    if (!disp)",
        "      return 0;",
        "    s_addr = base + static_cast<uintptr_t>(disp);",
        "  }",
        "  return s_addr;",
        "}",
        "",
    ]


def emit_view_matrix(ns: str, entry: dict, by_name: dict[str, dict]) -> list[str]:
    setup_name = entry.get("setup")
    if not setup_name or setup_name not in by_name:
        raise SystemExit(f"{entry['name']} needs a setup pattern")
    setup = by_name[setup_name]
    base = entry["derived_from"]
    setup_width = wildcard_width(
        setup["chain_pattern"], int(setup["chain_extract_offset"])
    )
    matrix_width = wildcard_width(
        entry["chain_pattern"], int(entry["chain_extract_offset"])
    )
    setup_extract = disp_extractor(setup_width)
    matrix_extract = disp_extractor(matrix_width)
    module = entry["module"]
    return [
        f"inline uintptr_t resolve_{base}() noexcept;",
        "",
        f"inline uintptr_t resolve_{entry['name']}() noexcept {{",
        "  static uintptr_t s_addr = 0;",
        "  if (!s_addr) {",
        f"    uintptr_t render_slot = resolve_{base}();",
        "    if (!render_slot)",
        "      return 0;",
        "    uintptr_t render_obj = 0;",
        "    if (!sdk::schema::safe_read<uintptr_t>(render_slot, &render_obj) ||",
        "        !render_obj)",
        "      return 0;",
        "",
        f"    uint32_t setup_off = ::patterns::detail::{setup_extract}(",
        f"        {cpp_string(module)}, ::patterns::{ns}::{setup_name}::chain_pattern,",
        f"        ::patterns::{ns}::{setup_name}::chain_extract_offset);",
        f"    uint32_t matrix_off = ::patterns::detail::{matrix_extract}(",
        f"        {cpp_string(module)}, ::patterns::{ns}::{entry['name']}::chain_pattern,",
        f"        ::patterns::{ns}::{entry['name']}::chain_extract_offset);",
        "    if (!setup_off || !matrix_off)",
        "      return 0;",
        "",
        "    s_addr = render_obj + static_cast<uintptr_t>(setup_off) +",
        "             static_cast<uintptr_t>(matrix_off);",
        "  }",
        "  return s_addr;",
        "}",
        "",
    ]


def write_globals(entries: list[dict], dump_dir: Path) -> None:
    grouped: dict[str, list[dict]] = {}
    for entry in entries:
        grouped.setdefault(module_ns(entry["module"]), []).append(entry)

    lines = [
        "// Generated by tools/import_schema.py — DO NOT EDIT.",
        f"// Dump: {_rel(dump_dir)}",
        "// Pointers are resolved by scanning source2-dump/patterns.json.",
        "// This header contains no module RVAs.",
        "#pragma once",
        "#ifndef SDK_GEN_DOTA2_GLOBALS_HPP",
        "#define SDK_GEN_DOTA2_GLOBALS_HPP",
        "",
        '#include "_patterns.hpp"',
        "#include <cstdint>",
        "",
        "namespace globals {",
        "",
        "namespace detail {",
        "",
        "inline uintptr_t resolve_rip_cached(uintptr_t &cache, const char *module_name,",
        "                                    const char *sig, int rip_offset) noexcept {",
        "  if (!cache) {",
        "    cache =",
        "        ::patterns::detail::resolve_rip_relative(module_name, sig, rip_offset);",
        "  }",
        "  return cache;",
        "}",
        "",
        "} // namespace detail",
        "",
    ]
    for ns, group in grouped.items():
        by_name = {entry["name"]: entry for entry in group}
        lines.append(f"namespace {ns} {{")
        lines.append("")
        rip = [e for e in group if e.get("mode", "rip") == "rip"]
        derived = [e for e in group if e.get("mode") == "derived"]
        # View-matrix forward-declares its base, so emit it before the rip set
        # only when the base resolver is also emitted afterwards.
        view = [e for e in derived if e.get("resolve") == "view_object_matrix"]
        rest = [e for e in derived if e.get("resolve") not in ("none", "view_object_matrix")]
        for entry in view:
            lines.extend(emit_view_matrix(ns, entry, by_name))
        for entry in rip:
            lines.extend(emit_rip_resolver(ns, entry))
        for entry in rest:
            kind = entry.get("resolve", "base_plus_disp")
            if kind != "base_plus_disp":
                raise SystemExit(f"unknown resolve mode {kind} on {entry['name']}")
            lines.extend(emit_base_plus(ns, entry))
        lines.append(f"}} // namespace {ns}")
        lines.append("")
    lines.extend(["} // namespace globals", "", "#endif // SDK_GEN_DOTA2_GLOBALS_HPP", ""])
    out = VENDOR_SDK / "_globals.hpp"
    out.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    print(f"[import_schema] wrote {_rel(out)}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dump-dir", type=Path, default=None)
    parser.add_argument("--game", default="dota2")
    parser.add_argument(
        "--only",
        choices=("all", "netprops", "manifest", "patterns"),
        default="all",
        help="run only one emission step (default: all). "
        "`just netprops` uses --only netprops.",
    )
    args = parser.parse_args()
    dump_dir = args.dump_dir if args.dump_dir else newest_dump_dir(REPO_ROOT)
    if dump_dir is None or not _is_dump_dir(dump_dir):
        raise SystemExit("no schema dump found under source2-dump/schema-dump/")
    dump_dir = dump_dir.resolve()
    if args.only in ("all", "patterns"):
        sync_internal_sdk(dump_dir)
        entries = selected_entries(args.game)
        if not entries:
            raise SystemExit(f"no patterns for game {args.game} in {PATTERNS_JSON}")
        write_patterns(entries, dump_dir)
        write_globals(entries, dump_dir)
    if args.only in ("all", "netprops"):
        write_netprops(dump_dir)
    if args.only in ("all", "manifest"):
        schema_manifest.write_manifest(dump_dir)


if __name__ == "__main__":
    main()
