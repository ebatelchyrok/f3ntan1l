#!/usr/bin/env python3
"""Static type classification for the Jinja codegen layer.

Two backends, one contract: an engine type spelling maps to exactly one
``(cpp, size, kind)`` triple, and unknown spellings map to ``("", -1,
"unknown")`` -- never a guessed C++ type.

* libclang backend (optional): parses a header with ``clang.cindex`` and
  reports the canonical spelling of each field, so new engine types are
  discovered instead of hand-listed. Requires the ``clang`` PyPI package
  plus a matching ``libclang.dll``; absence is normal and falls back.
* table backend (always available): the verified engine-spelling tables
  from ``tools/fentanyl_codegen/ir.py`` (ported from
  dezlock-dump ``import-schema.cpp`` RICH_TYPES / PRIMITIVE_MAP /
  ALIAS_TABLE). Single source of truth -- this module re-exports them,
  it does not copy them.

Usage:
  python tools/codegen/classify_types.py --spelling Vector
  python tools/codegen/classify_types.py --header path/to/types.hpp
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from fentanyl_codegen.ir import (  # noqa: E402 single table source
    ALIAS_SCALAR_TYPES,
    ENGINE_PRIMITIVES,
    RICH_TYPES,
)

try:
    from clang import cindex as _cindex

    HAVE_CLANG = True
except ImportError:
    _cindex = None  # type: ignore[assignment]
    HAVE_CLANG = False


def _libclang_candidates() -> list[Path]:
    """Where libclang.dll may live: env, beside clang/llvm-config, PATH."""
    import os
    import shutil

    candidates: list[Path] = []
    env = os.environ.get("LIBCLANG_PATH")
    if env:
        candidates.append(Path(env))
    for tool in ("clang", "clang.exe", "llvm-config", "llvm-config.exe"):
        found = shutil.which(tool)
        if found:
            candidates.append(Path(found).resolve().parent / "libclang.dll")
    for directory in os.environ.get("PATH", "").split(os.pathsep):
        if directory:
            candidates.append(Path(directory) / "libclang.dll")
    return candidates


LIBCLANG_PATH: Path | None = None
if HAVE_CLANG:
    for candidate in _libclang_candidates():
        if candidate.is_file():
            LIBCLANG_PATH = candidate
            try:
                _cindex.Config.set_library_file(str(candidate))
            except Exception:
                LIBCLANG_PATH = None
                continue
            break

HAVE_LIBCLANG = HAVE_CLANG and LIBCLANG_PATH is not None


def _normalize(spelling: str) -> str:
    """Strip libclang canonicalization (std::, const, &) to table keys."""
    text = (spelling or "").strip()
    text = text.replace("std::", "")
    text = text.removeprefix("const ").strip()
    text = text.removesuffix(" &").removesuffix("&").strip()
    text = text.removeprefix("enum ").strip()
    return text


def canonical_of(spelling: str) -> tuple[str, int, str]:
    """Map one engine spelling to (cpp_type, size, kind)."""
    text = _normalize(spelling)
    if text in RICH_TYPES:
        cpp, size = RICH_TYPES[text]
        return cpp, size, "rich"
    if text in ENGINE_PRIMITIVES:
        cpp, size = ENGINE_PRIMITIVES[text]
        return cpp, size, "primitive"
    if text in ALIAS_SCALAR_TYPES:
        cpp, size = ALIAS_SCALAR_TYPES[text]
        return cpp, size, "alias"
    # libclang canonical stdint spelling (uint32_t) back to the engine
    # spelling the tables are keyed by (uint32). Never guessed: only when
    # the stripped key hits the verified table.
    if text.endswith("_t"):
        short = text[: -len("_t")]
        if short in ENGINE_PRIMITIVES:
            cpp, size = ENGINE_PRIMITIVES[short]
            return cpp, size, "primitive"
        if short in ALIAS_SCALAR_TYPES:
            cpp, size = ALIAS_SCALAR_TYPES[short]
            return cpp, size, "alias"
    if text.endswith("]") and "[" in text:
        return "", -1, "array"
    if "*" in text or text.startswith("CStrongHandle"):
        return "", -1, "pointer"
    if text.startswith("CHandle"):
        return "Handle", 4, "handle"
    if text.startswith("CUtlVector") or text.startswith("C_NetworkUtlVectorBase"):
        return "", -1, "template"
    if text.startswith("C_") or text.startswith("C"):
        return "", -1, "unknown"
    return "", -1, "unknown"


def classify_header(path: Path) -> list[dict]:
    """List struct fields of a header via libclang (requires libclang.dll)."""
    if not HAVE_LIBCLANG:
        raise SystemExit(
            "ERROR: libclang backend needs the 'clang' package "
            "(pip install -r tools/codegen/requirements-codegen.txt) and a "
            "matching libclang.dll (LIBCLANG_PATH or next to clang.exe); "
            "table backend (canonical_of) always works without it"
        )
    index = _cindex.Index.create()
    unit = index.parse(str(path), args=["-x", "c++", "-std=c++20"])
    fields: list[dict] = []
    main_file = str(Path(path).resolve()).replace("\\", "/").lower()

    def in_main_file(node) -> bool:
        try:
            loc = node.location
            return (
                loc is not None
                and loc.file is not None
                and loc.file.name.replace("\\", "/").lower() == main_file
            )
        except Exception:
            return False

    def visit(node, parent: str = "") -> None:
        # Filter collection to the main file, but always descend: system
        # headers are skipped as data, never as traversal blockers.
        here = in_main_file(node)
        name = node.spelling or ""
        if node.kind in (
            _cindex.CursorKind.STRUCT_DECL,
            _cindex.CursorKind.CLASS_DECL,
        ):
            parent = name if here else ""
        elif node.kind == _cindex.CursorKind.FIELD_DECL and parent and here:
            spelling = node.type.spelling
            cpp, size, kind = canonical_of(spelling)
            fields.append(
                {
                    "class": parent,
                    "field": name,
                    "spelling": spelling,
                    "cpp": cpp,
                    "size": size,
                    "kind": kind,
                }
            )
        for child in node.get_children():
            visit(child, parent)

    visit(unit.cursor)
    fields.sort(key=lambda f: (f["class"], f["field"]))
    return fields


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--spelling", default=None)
    parser.add_argument("--header", type=Path, default=None)
    args = parser.parse_args()
    if args.header is not None:
        import json

        print(json.dumps(classify_header(args.header), indent=2))
        return 0
    if args.spelling is None:
        print(f"libclang available: {HAVE_LIBCLANG} ({LIBCLANG_PATH})",
              file=sys.stderr)
        parser.print_usage(sys.stderr)
        return 2
    cpp, size, kind = canonical_of(args.spelling)
    print(f"{args.spelling} -> cpp={cpp!r} size={size} kind={kind}")
    return 0 if kind != "unknown" else 3


if __name__ == "__main__":
    raise SystemExit(main())
