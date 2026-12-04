#!/usr/bin/env python3
"""Render dezlock-compatible internal-sdk mirror from our live fenv-ir.json.

Replaces the dead dezlock-dump.exe dependency for the Python codegen path:
`just dump` (fenv-schema, read-only worker) produces ``fenv-ir.json``; this
script renders the ``internal-sdk/<module>/{structs/,}*.hpp`` tree plus the
per-module ``<module>.txt`` files that ``import_schema.py`` /
``gen_domain_sdk.py`` / ``generate_omni_types.py`` consume.

Format fidelity (verified against the dezlock 6993 mirror):
  * one file per schema class under ``structs/``; ``::`` becomes ``__``;
    the dezlock root-vs-structs split is intentionally NOT replicated —
    every consumer (parse_schema_fields globs, parse_dump_enum rglob,
    game_modules) covers structs/, so a single deterministic layout is
    behavior-preserving;
  * base clause + same-dir parent include only when the parent resolves
    inside the same module (mirrors the dezlock CBodyComponent precedent);
  * ``FIELD(name, ctype)`` only for the canonical scalar spellings Python
    understands (see _FIELD_SCALARS); ``X*`` becomes ``FIELD_PTR(name, void*)``;
    fixed ``T[N]`` arrays become ``FIELD_ARRAY(name, elem, N)``; ``bitfield:*``
    and everything else becomes ``FIELD_BLOB(name, size)``;
  * trailing comment is always ``// <original fenv type> (<size>)`` — it feeds
    ``_bind_scalar_alias`` / ``_bind_field_enum`` in gen_domain_sdk.py;
  * vtable comment from the rtti table when available; no VFUNC lines
    (fenv-ir carries no function bytes);
  * per-module ``_enums.hpp`` (sdk::enums::<mod>) and ``<mod>.txt`` with
    CLASSES / ENUMS sections; client.txt additionally carries TS-style
    ``enum modifierfunction`` / ``enum GameActivity_t`` blocks (primary source
    for generate_omni_types.py).

Everything is deterministic (sorted, LF); the banner carries the fenv-ir tool
version instead of a timestamp so re-renders are byte-stable.
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]


# Evidence-derived mapping: dezlock dump's FIELD spelling per exact fenv
# canonical type string (506 entries, zero conflicts — the 6993 mirror is
# fully deterministic). Primary source: verbatim 6993 behavior.
# Structural rules below cover only types unseen in 6993 (e.g. brand-new
# 6996 engine types).
def _load_evidence() -> dict[str, str]:
    try:
        data = json.loads(
            (REPO_ROOT / "tools" / "field_type_evidence.json").read_text(
                encoding="utf-8"
            )
        )
        return {str(k): str(v) for k, v in data.items()}
    except OSError:
        return {}


_EVIDENCE: dict[str, str] = _load_evidence()

# fenv canonical type -> FIELD scalar spelling (must stay within the keys of
# _CANONICAL_SCHEMA_CPP_TYPES in gen_domain_sdk.py, plus 'char' for arrays).
# Only consulted for types absent from the evidence table.
_FIELD_SCALARS: dict[str, str] = {
    "float32": "float",
    "float64": "double",
    "int32": "int32_t",
    "uint32": "uint32_t",
    "int16": "int16_t",
    "uint16": "uint16_t",
    "int8": "int8_t",
    "uint8": "uint8_t",
    "int64": "int64_t",
    "uint64": "uint64_t",
    "bool": "bool",
    "Vector": "Vec3",
    "VectorWS": "Vec3",
    "Vector2D": "Vec2",
    "Vector4D": "Vec4",
    "QAngle": "QAngle",
    "Color": "Color",
    "GameTime_t": "float",
    "HeroID_t": "int32_t",
    "GameTick_t": "int32_t",
    "HSequence": "int32_t",
    "ModelConfigHandle_t": "uint16_t",
    "CUtlString": "void*",
    "CUtlSymbolLarge": "void*",
    "CEntityHandle": "CHandle",
    "char": "char",
}

_ARRAY_RE = re.compile(r"^(?P<elem>.+)\[(?P<count>\d+)\]$")


def _sanitize(name: str) -> str:
    name = name.replace("::", "__")
    return re.sub(r"[^A-Za-z0-9_.]", "_", name)


def _guard(name: str) -> str:
    return "ISDK_" + re.sub(r"[^A-Za-z0-9]", "_", name).upper() + "_HPP"


def _moddir(module: str) -> str:
    return module[:-4] if module.lower().endswith(".dll") else module


def _resolve_scalar(ftype: str) -> str | None:
    """FIELD spelling for a scalar fenv type, or None if opaque."""
    if ftype in _EVIDENCE:
        return _EVIDENCE[ftype]
    if ftype.startswith("CHandle<") or ftype == "CEntityHandle":
        return "CHandle"
    return _FIELD_SCALARS.get(ftype)


def _field_line(
    ftype: str, fname: str, size: int, enum_names: set[str] | None = None
) -> str:
    # Enum-typed fields: width spelling from evidence, else int32_t
    # (binding comes from the trailing comment either way).
    if enum_names is not None and ftype in enum_names:
        return f"FIELD({fname}, {_EVIDENCE.get(ftype, 'int32_t')});", ftype
    if ftype.startswith("CHandle<"):
        return f"FIELD({fname}, CHandle);", ftype
    if ftype in _EVIDENCE:
        return f"FIELD({fname}, {_EVIDENCE[ftype]});", ftype
    if ftype in _FIELD_SCALARS:
        return f"FIELD({fname}, {_FIELD_SCALARS[ftype]});", ftype
    if ftype.endswith("*"):
        return f"FIELD_PTR({fname}, void*);", ftype
    m = _ARRAY_RE.match(ftype)
    if m and fname.startswith("m_"):
        elem = m.group("elem").strip()
        elem_mapped = _resolve_scalar(elem)
        if elem_mapped is not None:
            return (
                f"FIELD_ARRAY({fname}, {elem_mapped}, {m.group('count')});",
                ftype,
            )
    if ftype.startswith("bitfield"):
        return f"FIELD_BLOB({fname}, {size});", ftype
    return f"FIELD_BLOB({fname}, {size});", ftype


def _render_header(
    cls: dict,
    fields: list[dict],
    rtti: dict | None,
    same_dir_parent: str | None,
    tool_version: str,
    enum_names: set[str] | frozenset = frozenset(),
) -> str:
    name = cls["name"]
    module = cls["module"]
    parent = cls.get("parent", "")
    lines = [
        "// Auto-generated by fenv-schema render_internal_sdk (from live fenv-ir.json) - DO NOT EDIT",
        f"// Class: {name} (runtime-resolved offsets)",
        f"// Module: {module}",
    ]
    if parent:
        lines.append(f"// Parent: {parent}")
    lines.append(f"// fenv-codegen: {tool_version}")
    lines.append("#pragma once")
    lines.append(f"#ifndef {_guard(name)}")
    lines.append(f"#define {_guard(name)}")
    lines.append("")
    lines.append('#include "../../schema_runtime.hpp"')
    if same_dir_parent:
        lines.append(f'#include "{_sanitize(same_dir_parent)}.hpp"')
    lines.append("")
    lines.append("namespace sdk {")
    lines.append("")
    if same_dir_parent:
        lines.append(f"struct {name} : {parent} {{")
    else:
        lines.append(f"struct {name} {{")
    lines.append(f'    SCHEMA_CLASS("{module}", "{name}");')
    lines.append("")
    for f in sorted(fields, key=lambda f: (f["offset"], f["name"])):
        emit, orig = _field_line(f["type"], f["name"], f["size"], enum_names)
        lines.append(f"    {emit:<70} // {orig} ({f['size']})")
    lines.append("")
    if rtti is not None:
        lines.append(
            f"    // --- Virtual functions (vtable RVA: 0x{rtti['vtable_rva']:X}, "
            f"{rtti['function_count']} total) ---"
        )
        lines.append("")
    lines.append("};")
    lines.append("")
    lines.append("} // namespace sdk")
    lines.append("")
    lines.append(f"#endif // {_guard(name)}")
    lines.append("")
    return "\n".join(lines)


def _render_enums_hpp(
    modbase: str,
    module: str,
    enums: list[dict],
    carried_names: set[str] | frozenset = frozenset(),
) -> str:
    lines = [
        "// Auto-generated by fenv-schema render_internal_sdk (from live fenv-ir.json) - DO NOT EDIT",
        f"// Enums for module: {module}",
        "#pragma once",
        f"#ifndef ISDK_{re.sub(r'[^A-Za-z0-9]', '_', modbase).upper()}_ENUMS_HPP",
        f"#define ISDK_{re.sub(r'[^A-Za-z0-9]', '_', modbase).upper()}_ENUMS_HPP",
        "",
        "#include <cstdint>",
        "",
        f"namespace sdk::enums::{modbase} {{",
        "",
    ]
    # NOTE: always signed by size. Both consumers (Python
    # _schema_enum_width, C++ SchemaEnumWidth) normalize in-range values to
    # int32/uint32 identically; the underlying spelling only surfaces for
    # out-of-32-bit values, where it MUST match the C++ fenv path (signed)
    # or the committed-header parity gate fails.
    width = {1: "int8_t", 2: "int16_t", 4: "int32_t", 8: "int64_t"}
    for e in enums:
        if e.get("underlying") in ("int8_t", "int16_t", "int32_t", "int64_t"):
            w = e["underlying"]
        else:
            w = width.get(int(e.get("size", 4) or 4), "int32_t")
        if e["name"] in carried_names:
            lines.append(
                "// CARRIED from 6993 dezlock mirror (fenv-ir has no "
                "such enum; runbook coverage gap, verify on full-state dump)."
            )
        lines.append(f"enum class {e['name']} : {w} {{")
        for v in e.get("values", []):
            lines.append(f"    {v['name']} = {int(v.get('value', 0))},")
        lines.append("};")
        lines.append("")
    lines.append(f"}} // namespace sdk::enums::{modbase}")
    lines.append("")
    lines.append("#endif")
    lines.append("")
    return "\n".join(lines)


def _render_module_txt(
    modbase: str,
    module: str,
    classes: list[dict],
    fields_by_class: dict[str, list[dict]],
    enums: list[dict],
    tool_version: str,
    with_ts_blocks: bool,
) -> str:
    lines = [
        f"# fenv-schema render_internal_sdk - {module}",
        f"# fenv-codegen: {tool_version}",
        "#",
        "# Sections:",
        "#   CLASSES    - Each class with its own fields",
        "#   FLATTENED  - Full memory layout (own + inherited fields)",
        "#   ENUMS      - Enum definitions and values",
        "#",
        "",
        "# ================================================================",
        "# CLASSES - own fields per class",
        "# Format: class_name.field_name = 0xOFFSET (type, size) [metadata...]",
        "# ================================================================",
        "",
    ]
    for c in classes:
        lines.append(
            f"# --- {c['name']} (size=0x{c.get('size', 0):X}, "
            f"parent={c.get('parent', '')})"
        )
        for f in sorted(
            fields_by_class.get(c["name"], []), key=lambda f: (f["offset"], f["name"])
        ):
            lines.append(
                f"{c['name']}.{f['name']} = 0x{f['offset']:X} "
                f"({f['type']}, {f['size']})"
            )
        lines.append("")
    lines += [
        "# ================================================================",
        "# FLATTENED - own fields (no inherited expansion; no consumer parses",
        "# this section - kept for structural parity with dezlock dumps)",
        "# ================================================================",
        "",
    ]
    for c in classes:
        for f in sorted(
            fields_by_class.get(c["name"], []), key=lambda f: (f["offset"], f["name"])
        ):
            lines.append(
                f"{c['name']}.{f['name']} = 0x{f['offset']:X} "
                f"({f['type']}, {f['size']})"
            )
    lines += [
        "",
        "# ================================================================",
        "# ENUMS",
        "# Format: enum_name::VALUE_NAME = value",
        "# ================================================================",
        "",
    ]
    for e in enums:
        lines.append(
            f"# --- {e['name']} (size={e.get('size', 4)} bytes, "
            f"{len(e.get('values', []))} values)"
        )
        for v in e.get("values", []):
            lines.append(f"{e['name']}::{v['name']} = {int(v.get('value', 0))}")
        lines.append("")
    if with_ts_blocks:
        lines += [
            "# ================================================================",
            "# TS-ENUMS (fenv-rendered, primary source for generate_omni_types)",
            "# ================================================================",
            "",
        ]
    # Carried entries are merged by render(): fenv-ir is primary, carried
    # files only fill modules/classes the live dump cannot see (runbook §8).
    # A carried entry that reappears in fenv-ir is dropped automatically.
    if with_ts_blocks:
        # TS blocks are appended by render() from the global enum table
        # (wanted enums may live in another module).
        pass
    return "\n".join(lines)


def _head_sdk_files() -> dict[str, bytes]:
    """Tracked third_party/internal-sdk tree at HEAD, as {relpath: bytes}."""
    import io
    import subprocess
    import tarfile

    try:
        r = subprocess.run(
            ["git", "archive", "HEAD:third_party/internal-sdk"],
            capture_output=True,
            cwd=str(REPO_ROOT),
            timeout=300,
        )
    except (OSError, subprocess.SubprocessError):
        return {}
    if r.returncode != 0 or not r.stdout:
        return {}
    out: dict[str, bytes] = {}
    try:
        with tarfile.open(fileobj=io.BytesIO(r.stdout)) as tf:
            for m in tf.getmembers():
                if m.isfile() and m.name.endswith(".hpp"):
                    f = tf.extractfile(m)
                    if f is not None:
                        out[m.name] = f.read()
    except (tarfile.TarError, EOFError, OSError):
        return {}
    return out


def _parse_carried_enums(text: str) -> list[tuple[str, str, list[tuple[str, int]]]]:
    """Extract `enum class Name : Type { V = N, ... };` blocks (dezlock format)."""
    out = []
    for m in re.finditer(
        r"enum\s+class\s+([\w:]+)\s*:\s*(\w+)\s*\{(.*?)\}\s*;", text, re.S
    ):
        raw_name, underlying, body = m.group(1), m.group(2), m.group(3)
        members: list[tuple[str, int]] = []
        for line in body.splitlines():
            line = re.sub(r"//.*$", "", line).strip().rstrip(",").strip()
            if not line:
                continue
            mm = re.match(
                r"^([A-Za-z_]\w*)\s*(?:=\s*(-?(?:0x[0-9A-Fa-f]+|\d+)))?$", line
            )
            if not mm:
                continue
            members.append(
                (mm.group(1), int(mm.group(2), 0) if mm.group(2) is not None else 0)
            )
        if members:
            # Keep the full qualified name: truncating "::" qualifiers
            # creates phantom short enums that collide with nothing and
            # break parity on both sides.
            out.append((raw_name, underlying, members))
    return out


def render(dump_dir: Path) -> dict[str, int]:
    ir_path = dump_dir / "fenv-ir.json"
    ir = json.loads(ir_path.read_text(encoding="utf-8"))
    tool_version = str(ir.get("meta", {}).get("tool_version", "?"))

    classes_by_mod: dict[str, list[dict]] = {}
    for c in ir.get("classes", []):
        classes_by_mod.setdefault(c["module"], []).append(c)
    fields_by_class: dict[tuple[str, str], list[dict]] = {}
    for f in ir.get("fields", []):
        fields_by_class.setdefault((f["module"], f["class"]), []).append(f)
    enums_by_mod: dict[str, list[dict]] = {}
    for e in ir.get("enums", []):
        enums_by_mod.setdefault(e.get("module", ""), []).append(e)
    rtti: dict[tuple[str, str], dict] = {}
    for r in ir.get("rtti_classes", []):
        rtti.setdefault((r.get("module", ""), r.get("name", "")), r)

    sdk_root = dump_dir / "internal-sdk"
    # global enum lookup for TS blocks (enums live in their own module)
    all_enums = {e["name"]: e for e in ir.get("enums", [])}
    fenv_enum_by_mod: dict[str, set[str]] = {}
    for e in ir.get("enums", []):
        mod = e.get("module", "")
        fenv_enum_by_mod.setdefault(_moddir(mod), set()).add(e["name"])

    # ---- carry-over from the last committed mirror (HEAD) ----
    # fenv-ir misses whole classes and whole module enum tables that the
    # live game still has (worker coverage gaps, runbook section 8). Restore
    # them verbatim from HEAD so the Python codegen does not regress; any
    # entry that reappears in fenv-ir is reclaimed automatically.
    # {dump-relpath: bytes} for carried class headers.
    carried_files: dict[str, bytes] = {}
    # {modbase: [(name, underlying, members)]} for carried enums.
    carried_enums: dict[str, list[tuple[str, str, list[tuple[str, int]]]]] = {}
    head_files = _head_sdk_files()
    if head_files:
        # class headers: HEAD files whose (module, stem) is absent from fenv.
        fenv_stems: set[tuple[str, str]] = set()
        for mod, clist in classes_by_mod.items():
            mb = _moddir(mod)
            for c in clist:
                fenv_stems.add((mb, _sanitize(c["name"])))
        for rel, data in head_files.items():
            parts = rel.split("/")
            if len(parts) < 2 or parts[-1] == "_enums.hpp":
                continue
            mod, leaf = parts[0], parts[-1]
            if not leaf.endswith(".hpp"):
                continue
            if (mod, leaf[:-4]) not in fenv_stems:
                carried_files[rel] = data
        # enum tables: HEAD enum names missing from fenv, per module.
        by_mod_head: dict[str, list[str]] = {}
        for rel in head_files:
            parts = rel.split("/")
            if len(parts) == 2 and parts[1] == "_enums.hpp":
                by_mod_head.setdefault(parts[0], []).append(rel)
        for mod, rels in by_mod_head.items():
            for rel in rels:
                try:
                    text = head_files[rel].decode("utf-8", errors="ignore")
                except (UnicodeDecodeError, ValueError):
                    continue
                for nm, uw, members in _parse_carried_enums(text):
                    if nm not in fenv_enum_by_mod.get(mod, set()):
                        carried_enums.setdefault(mod, []).append((nm, uw, members))
        # drop duplicates within a module, keep first, sorted for stability
        for mod in list(carried_enums):
            seen: set[str] = set()
            uniq = []
            for nm, uw, members in sorted(carried_enums[mod]):
                if nm not in seen:
                    seen.add(nm)
                    uniq.append((nm, uw, members))
            carried_enums[mod] = uniq
    stats = {
        "headers": 0,
        "removed": 0,
        "txt": 0,
        "carried_classes": len(carried_files),
        "carried_enums": sum(len(v) for v in carried_enums.values()),
    }
    if carried_files or carried_enums:
        print(
            f"[render_internal_sdk] CARRY-OVER from HEAD (fenv-ir blind spots): "
            f"{len(carried_files)} class headers, "
            f"{stats['carried_enums']} enums in {sorted(carried_enums)}"
        )

    # Modules that fenv-ir never covers (no classes AND no enums from it)
    # still get a mirror tree slice when carried data exists for them, so
    # game_modules() keeps working and downstream tools see a union, not a
    # hole. Currently: panorama (carried enums only, no schema classes).
    for modbase in sorted(set(carried_enums) - {_moddir(m) for m in classes_by_mod}):
        classes_by_mod[modbase + ".dll"] = []

    for module in sorted(classes_by_mod):
        modbase = _moddir(module)
        mod_classes = sorted(classes_by_mod[module], key=lambda c: c["name"])
        names_here = set(c["name"] for c in mod_classes)
        mod_dir = sdk_root / modbase
        structs_dir = mod_dir / "structs"
        structs_dir.mkdir(parents=True, exist_ok=True)

        wanted: set[str] = set()
        for c in mod_classes:
            parent = c.get("parent", "")
            same_dir_parent = parent if parent in names_here else None
            # Single deterministic layout: everything under structs/.
            path = structs_dir / (_sanitize(c["name"]) + ".hpp")
            wanted.add(path.name)
            text = _render_header(
                c,
                fields_by_class.get((module, c["name"]), []),
                rtti.get((module, c["name"])),
                same_dir_parent,
                tool_version,
                frozenset(all_enums),
            )
            if not path.is_file() or path.read_bytes() != text.encode():
                path.write_bytes(text.encode())
            stats["headers"] += 1

        # Restore carried class headers verbatim (fenv-ir blind spots).
        # They are spared by cleanup below and reclaimed when fenv-ir
        # starts covering them (see carried-manifest handling after the loop).
        for rel, data in carried_files.items():
            if not rel.startswith(modbase + "/"):
                continue
            dst = sdk_root / rel
            dst.parent.mkdir(parents=True, exist_ok=True)
            if not dst.is_file() or dst.read_bytes() != data:
                dst.write_bytes(data)
                stats["headers"] += 1

        # _enums.hpp for the module: fenv enums first, carried names appended.
        enums = sorted(enums_by_mod.get(module, []), key=lambda e: e["name"])
        carried_here = carried_enums.get(modbase, [])
        merged_enums = list(enums) + [
            {
                "name": nm,
                "underlying": uw,
                "values": [{"name": m, "value": v} for m, v in members],
            }
            for nm, uw, members in carried_here
        ]
        enums_path = mod_dir / "_enums.hpp"
        enums_text = _render_enums_hpp(
            modbase, module, merged_enums, carried_names={n for n, _, _ in carried_here}
        )
        if not enums_path.is_file() or enums_path.read_bytes() != enums_text.encode():
            enums_path.write_bytes(enums_text.encode())

        # remove stale headers (patch deletions propagate). The dezlock
        # root-vs-structs split is normalized away: stale root duplicates go,
        # only _enums.hpp survives at the module root. Carried files (runbook
        # coverage gaps) are spared explicitly.
        carried_here_names = {
            rel.split("/")[-1] for rel in carried_files if rel.startswith(modbase + "/")
        }
        for p in list(structs_dir.glob("*.hpp")):
            if p.name not in wanted and p.name not in carried_here_names:
                p.unlink()
                stats["removed"] += 1
        for p in list(mod_dir.glob("*.hpp")):
            if p.name == "_enums.hpp":
                continue
            if p.name in carried_here_names:
                continue
            p.unlink()
            stats["removed"] += 1

        # per-module .txt (existence gates game_modules(); ENUMS feed parsers).
        # Carried enums are included so the .txt stays a faithful union.
        merged_for_txt = list(enums) + [
            {
                "name": nm,
                "size": 4,
                "values": [{"name": m, "value": v} for m, v in members],
            }
            for nm, _, members in carried_here
        ]
        txt = _render_module_txt(
            modbase,
            module,
            mod_classes,
            {
                (c["name"]): fields_by_class.get((module, c["name"]), [])
                for c in mod_classes
            },
            merged_for_txt,
            tool_version,
            with_ts_blocks=(modbase == "client"),
        )
        # TS blocks need server.dll's enums inside client.txt: append them.
        if modbase == "client":
            extra = []
            for want in ("modifierfunction", "GameActivity_t"):
                e = all_enums.get(want)
                if e is None:
                    continue
                extra.append(
                    f"# --- TS {want} (source module: {e.get('module', '?')}) ---"
                )
                extra.append(f"enum {want} {{")
                for v in e.get("values", []):
                    extra.append(f"  {v['name']} = {int(v.get('value', 0))},")
                extra.append("}")
                extra.append("")
            if extra:
                txt += "\n" + "\n".join(extra) + "\n"
        txt_path = dump_dir / f"{modbase}.txt"
        if (
            not txt_path.is_file()
            or txt_path.read_text(encoding="utf-8", errors="ignore") != txt
        ):
            txt_path.write_text(txt, encoding="utf-8")
            stats["txt"] += 1

    # Carried-only modules: fenv-ir sees no classes there, but carried enums
    # exist (worker enum-coverage gaps). Emit their _enums.hpp + .txt so the
    # mirror (and downstream tools) see a union, not a hole. Currently this
    # is panorama (layout enums); the same path covers any future gap.
    for modbase in sorted(set(carried_enums) - {_moddir(m) for m in classes_by_mod}):
        mod_dir = sdk_root / modbase
        mod_dir.mkdir(parents=True, exist_ok=True)
        merged = [
            {
                "name": nm,
                "underlying": uw,
                "values": [{"name": m, "value": v} for m, v in members],
            }
            for nm, uw, members in carried_enums[modbase]
        ]
        enums_path = mod_dir / "_enums.hpp"
        enums_text = _render_enums_hpp(
            modbase,
            modbase + ".dll",
            merged,
            carried_names={nm for nm, _, _ in carried_enums[modbase]},
        )
        if not enums_path.is_file() or enums_path.read_bytes() != enums_text.encode():
            enums_path.write_bytes(enums_text.encode())
            stats["headers"] += 1
        txt = _render_module_txt(
            modbase,
            modbase + ".dll",
            [],
            {},
            merged,
            tool_version,
            with_ts_blocks=False,
        )
        txt_path = dump_dir / f"{modbase}.txt"
        if (
            not txt_path.is_file()
            or txt_path.read_text(encoding="utf-8", errors="ignore") != txt
        ):
            txt_path.write_text(txt, encoding="utf-8")
            stats["txt"] += 1

    # carried-manifest: observable record of every HEAD-restore. A class or
    # enum that reappears in fenv-ir drops out here (and its restored files
    # are reclaimed by cleanup above) — review this diff at pin-update time.
    manifest = {
        "tool": "render_internal_sdk carry-over",
        "fenv_tool_version": tool_version,
        "reason": (
            "HEAD verbatim restore for schema the live fenv dump cannot "
            "see (worker coverage gaps, runbook section 8). Byte-identical "
            "to the last committed mirror; reclaimed automatically when "
            "fenv-ir starts covering the entry."
        ),
        "classes": sorted(carried_files),
        "enums": {
            mod: sorted(nm for nm, _, _ in rows)
            for mod, rows in sorted(carried_enums.items())
        },
    }
    manifest_path = dump_dir / "carried.json"
    prev = None
    if manifest_path.is_file():
        try:
            prev = json.loads(manifest_path.read_text(encoding="utf-8"))
        except (json.JSONDecodeError, OSError):
            prev = None
    manifest_text = json.dumps(manifest, indent=1, sort_keys=True)
    if (
        not manifest_path.is_file()
        or manifest_path.read_text(encoding="utf-8", errors="ignore") != manifest_text
    ):
        manifest_path.write_text(manifest_text, encoding="utf-8")
    if isinstance(prev, dict):
        prev_c, prev_e = (
            set(prev.get("classes", [])),
            set((m, n) for m, ns in prev.get("enums", {}).items() for n in ns),
        )
        new_c = set(manifest["classes"])
        new_e = set((m, n) for m, ns in manifest["enums"].items() for n in ns)
        for rel in sorted(prev_c - new_c):
            print(f"[render_internal_sdk] RECLAIMED by fenv-ir: {rel}")
            stats["reclaimed"] = stats.get("reclaimed", 0) + 1
        for mod, nm in sorted(prev_e - new_e):
            print(f"[render_internal_sdk] RECLAIMED enum by fenv-ir: {mod}::{nm}")
            stats["reclaimed"] = stats.get("reclaimed", 0) + 1
        for rel in sorted(new_c - prev_c):
            print(f"[render_internal_sdk] NEWLY carried (not in fenv-ir): {rel}")
        for mod, nm in sorted(new_e - prev_e):
            print(
                f"[render_internal_sdk] NEWLY carried enum (not in fenv-ir): {mod}::{nm}"
            )

    return stats


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--dump-dir", type=Path, default=None)
    args = ap.parse_args()
    dump_dir = args.dump_dir or (REPO_ROOT / "source2-dump" / "schema-dump" / "dota2")
    stats = render(dump_dir)
    print(
        f"[render_internal_sdk] headers={stats['headers']} "
        f"removed={stats['removed']} txt={stats['txt']} "
        f"carried_classes={stats.get('carried_classes', 0)} "
        f"carried_enums={stats.get('carried_enums', 0)} "
        f"reclaimed={stats.get('reclaimed', 0)}"
    )


if __name__ == "__main__":
    main()
