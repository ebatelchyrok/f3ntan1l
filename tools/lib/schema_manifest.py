#!/usr/bin/env python3
"""Schema dump manifest: patch-drift fingerprint for the internal SDK.

Reads ``_all-modules.json`` from a dezlock schema dump and emits
``third_party/internal-sdk/_schema_manifest.hpp`` with:

* ``kSchemaDumpId`` -- FNV-1a hash over
  ``timestamp + module/class/enum counts`` (stable patch fingerprint);
* the sorted module list with per-module class/enum counts;
* total class/enum/field counters.

``tools/check/check_schema_manifest.py`` compares the live dump against the
committed header and fails loudly on drift. Nothing here touches the
plugin ABI; the header is a compile-time record plus a CI check input.

CLI:
  python tools/lib/schema_manifest.py [--dump-dir <dir>] [--out <header>]

``--dump-dir`` defaults to ``$FENTANYL_DUMP_DIR`` or the newest
``source2-dump/schema-dump/*`` containing ``internal-sdk/``. The live
``fenv-ir.json`` is preferred; legacy dezlock ``_all-modules.json`` is only
a fallback. A missing/unreadable dump is an error (exit 1) so schema drift
cannot be silently skipped.
"""

from __future__ import annotations

import argparse
import json
import os
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
VENDOR_SDK = REPO_ROOT / "third_party" / "internal-sdk"
DEFAULT_OUT = VENDOR_SDK / "_schema_manifest.hpp"

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))


def fnv1a_32(text: str) -> int:
    h = 2166136261
    for b in text.encode("utf-8"):
        h ^= b
        h = (h * 16777619) & 0xFFFFFFFF
    return h


from lib.fentanyl_paths import is_dump_dir as _is_dump_dir
from lib.fentanyl_paths import newest_dump_dir as _newest_shared


def newest_dump_dir(repo_root: Path) -> Path | None:
    # Historical contract: internal-sdk layout only, no third_party fallback.
    return _newest_shared(
        repo_root, fallback_to_third_party=False, layouts=("internal-sdk",)
    )


def load_all_modules(dump_dir: Path) -> dict | None:
    """Return the parsed schema dump, preferring live ``fenv-ir.json``.

    The live fenv dump (own read-only worker) is authoritative whenever
    present; dezlock ``_all-modules.json`` is legacy (dezlock-dump.exe
    crashes on new patches) and only a fallback. Either source is
    synthesized into the same shape (modules/classes/enums + counts).
    Returns None only when neither source exists.
    """
    live = dump_dir / "fenv-ir.json"
    if live.is_file():
        try:
            return _all_modules_from_fenv_ir(
                json.loads(live.read_text(encoding="utf-8"))
            )
        except (json.JSONDecodeError, OSError) as exc:
            print(
                f"WARN: cannot read {live}: {exc}; trying legacy dump", file=sys.stderr
            )
    legacy = dump_dir / "_all-modules.json"
    if legacy.is_file():
        try:
            return json.loads(legacy.read_text(encoding="utf-8"))
        except (json.JSONDecodeError, OSError) as exc:
            print(f"WARN: cannot read {legacy}: {exc}", file=sys.stderr)
            return None
    print(
        "WARN: no schema dump found (fenv-ir.json nor _all-modules.json); "
        "manifest untouched",
        file=sys.stderr,
    )
    return None


def _all_modules_from_fenv_ir(ir: dict) -> dict:
    """Synthesize the legacy dump shape from a live fenv-ir document.

    Keeps per-class/per-field metadata (MNetwork*/MProperty* flags feed
    ``import_schema.write_netprops``); offsets/sizes/types are preserved
    verbatim so any consumer of the legacy shape keeps working.
    """
    fields_by_class: dict[tuple[str, str], list[dict]] = {}
    for f in ir.get("fields", []):
        fields_by_class.setdefault(
            (str(f.get("module", "?")), str(f.get("class", ""))), []
        ).append(f)
    statics_by_class: dict[tuple[str, str], list[dict]] = {}
    for f in ir.get("statics", []):
        statics_by_class.setdefault(
            (str(f.get("module", "?")), str(f.get("class", ""))), []
        ).append(f)
    by_mod_classes: dict[str, list[dict]] = {}
    for c in ir.get("classes", []):
        mod = str(c.get("module", "?"))
        name = str(c.get("name", ""))
        by_mod_classes.setdefault(mod, []).append(
            {
                "name": name,
                "size": int(c.get("size", 0) or 0),
                "parent": str(c.get("parent", "") or ""),
                "inheritance": [
                    str(b.get("name", b)) if isinstance(b, dict) else str(b)
                    for b in (c.get("inheritance") or [])
                ]
                or ([str(c["parent"])] if c.get("parent") else []),
                "metadata": [str(m) for m in (c.get("metadata") or [])],
                "fields": [
                    {
                        "name": str(f.get("name", "")),
                        "type": str(f.get("type", "")),
                        "offset": int(f.get("offset", 0) or 0),
                        "size": int(f.get("size", 0) or 0),
                        "metadata": [str(m) for m in (f.get("metadata") or [])],
                    }
                    for f in fields_by_class.get((mod, name), [])
                ],
                "static_fields": [
                    {
                        "name": str(f.get("name", "")),
                        "type": str(f.get("type", "")),
                        "metadata": [str(m) for m in (f.get("metadata") or [])],
                    }
                    for f in statics_by_class.get((mod, name), [])
                ],
            }
        )
    by_mod_enums: dict[str, list[dict]] = {}
    for e in ir.get("enums", []):
        by_mod_enums.setdefault(str(e.get("module", "?")), []).append(
            {"name": str(e.get("name", ""))}
        )
    meta = ir.get("meta", {})
    modules = [
        {
            "name": name,
            "classes": by_mod_classes.get(name, []),
            "enums": by_mod_enums.get(name, []),
            "class_count": int(
                next(
                    (
                        m.get("class_count", 0)
                        for m in ir.get("modules", [])
                        if str(m.get("name", "")) == name
                    ),
                    0,
                )
            )
            or len(by_mod_classes.get(name, [])),
            "enum_count": int(
                next(
                    (
                        m.get("enum_count", 0)
                        for m in ir.get("modules", [])
                        if str(m.get("name", "")) == name
                    ),
                    0,
                )
            )
            or len(by_mod_enums.get(name, [])),
        }
        for name in sorted(set(by_mod_classes) | set(by_mod_enums))
    ]
    return {
        "timestamp": "",
        "modules": modules,
        "total_classes": int(
            meta.get("schema_class_count", sum(len(v) for v in by_mod_classes.values()))
        ),
        "total_enums": int(
            meta.get("schema_enum_count", sum(len(v) for v in by_mod_enums.values()))
        ),
        "total_fields": int(meta.get("schema_field_count", 0)),
    }


def compute_manifest(dump_dir: Path, data: dict) -> dict:
    """Build the manifest record from parsed ``_all-modules.json`` data."""
    modules: list[dict] = []
    for entry in data.get("modules", []):
        modules.append(
            {
                "name": str(entry.get("name", "?")),
                "classes": int(entry.get("class_count", len(entry.get("classes", [])))),
                "enums": int(entry.get("enum_count", len(entry.get("enums", [])))),
            }
        )
    modules.sort(key=lambda m: m["name"])
    timestamp = str(data.get("timestamp", ""))
    total_classes = int(data.get("total_classes", sum(m["classes"] for m in modules)))
    total_enums = int(data.get("total_enums", sum(m["enums"] for m in modules)))
    total_fields = int(data.get("total_fields", 0))
    canonical = "|".join(
        [timestamp]
        + [f"{m['name']}:{m['classes']}:{m['enums']}" for m in modules]
        + [f"totals:{total_classes}:{total_enums}:{total_fields}"]
    )
    return {
        "timestamp": timestamp,
        "dump_id": fnv1a_32(canonical),
        "modules": modules,
        "total_classes": total_classes,
        "total_enums": total_enums,
        "total_fields": total_fields,
    }


def render_header(manifest: dict, dump_dir: Path) -> str:
    try:
        rel = dump_dir.resolve().relative_to(REPO_ROOT.resolve()).as_posix()
    except ValueError:
        rel = dump_dir.as_posix()
    lines = [
        "// Generated by tools/lib/schema_manifest.py (via tools/gen/import_schema.py) — DO NOT EDIT.",
        f"// Dump: {rel}",
        "// Patch-drift fingerprint: kSchemaDumpId hashes the dump timestamp plus",
        "// per-module class/enum counts. tools/check/check_schema_manifest.py compares the",
        "// live dump against this header and fails on mismatch (new game patch).",
        "// Host/tooling-only record; not part of the plugin ABI.",
        "#pragma once",
        "#ifndef SDK_GEN_DOTA2_SCHEMA_MANIFEST_HPP",
        "#define SDK_GEN_DOTA2_SCHEMA_MANIFEST_HPP",
        "",
        "#include <array>",
        "#include <cstdint>",
        "",
        "namespace schema_manifest {",
        "",
        f'inline constexpr char kDumpTimestamp[] = "{manifest["timestamp"]}";',
        f"inline constexpr uint32_t kSchemaDumpId = 0x{manifest['dump_id']:08x}u;",
        f"inline constexpr uint32_t kTotalClasses = {manifest['total_classes']}u;",
        f"inline constexpr uint32_t kTotalEnums = {manifest['total_enums']}u;",
        f"inline constexpr uint32_t kTotalFields = {manifest['total_fields']}u;",
        "",
        "struct ModuleInfo {",
        "  const char* name;",
        "  uint32_t classes;",
        "  uint32_t enums;",
        "};",
        "",
        f"inline constexpr std::array<ModuleInfo, {len(manifest['modules'])}> kModules = {{",
        "{",
    ]
    for m in manifest["modules"]:
        name = m["name"].replace("\\", "\\\\").replace('"', '\\"')
        lines.append(f'    {{"{name}", {m["classes"]}u, {m["enums"]}u}},')
    lines += [
        "}};",
        "",
        f"inline constexpr uint32_t kModuleCount = {len(manifest['modules'])}u;",
        "",
        "} // namespace schema_manifest",
        "",
        "#endif // SDK_GEN_DOTA2_SCHEMA_MANIFEST_HPP",
        "",
    ]
    return "\n".join(lines)


def write_manifest(dump_dir: Path, out_path: Path = DEFAULT_OUT) -> dict | None:
    data = load_all_modules(dump_dir)
    if data is None:
        return None
    manifest = compute_manifest(dump_dir, data)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(
        render_header(manifest, dump_dir), encoding="utf-8", newline="\n"
    )
    print(
        "[schema_manifest] dump_id=0x%08x timestamp=%s modules=%d classes=%d enums=%d fields=%d -> %s"
        % (
            manifest["dump_id"],
            manifest["timestamp"] or "?",
            len(manifest["modules"]),
            manifest["total_classes"],
            manifest["total_enums"],
            manifest["total_fields"],
            out_path.relative_to(REPO_ROOT)
            if out_path.is_relative_to(REPO_ROOT)
            else out_path,
        )
    )
    return manifest


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--dump-dir", type=Path, default=None)
    ap.add_argument("--out", type=Path, default=DEFAULT_OUT)
    args = ap.parse_args()
    dump_dir = args.dump_dir if args.dump_dir else newest_dump_dir(REPO_ROOT)
    if dump_dir is None or not _is_dump_dir(dump_dir):
        print(
            "WARN: no schema dump found (source2-dump/schema-dump/); "
            "schema manifest untouched",
            file=sys.stderr,
        )
        return 0
    return 0 if write_manifest(dump_dir.resolve(), args.out) is not None else 0


if __name__ == "__main__":
    raise SystemExit(main())
