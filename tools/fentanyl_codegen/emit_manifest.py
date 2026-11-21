#!/usr/bin/env python3
"""PROTOTYPE / SPEC ONLY -- render deterministic manifest v2 and diff manifests.

Production implementation is C++20. This module pins the manifest schema and
byte-stability rules (sorted keys, ASCII, LF, trailing newline) the C++ port
must match; it is not wired into ``just``/``regen``.

The manifest carries the pinned ``kSchemaDumpId`` (same fingerprint as
``tools/schema_manifest.py``), per-module build/interface/count rows and every
skip/collision counter so a later stage can decide what to generate without
re-reading the dump.
"""

from __future__ import annotations

import json
from pathlib import Path

from .ir import (
    GENERATOR_NAME,
    GENERATOR_VERSION,
    IR_VERSION,
    MANIFEST_VERSION,
    DumpIR,
)
from .normalize import NormalizeReport


def build_manifest(ir: DumpIR, report: NormalizeReport) -> dict:
    """Build the manifest dictionary (pure function of the IR/report)."""
    module_rows: list[dict] = []
    fields_ir_by_module: dict[str, int] = {}
    enums_ir_by_module: dict[str, int] = {}
    for field in ir.fields:
        if not field.static:
            fields_ir_by_module[field.module] = (
                fields_ir_by_module.get(field.module, 0) + 1
            )
    for enum in ir.enums:
        enums_ir_by_module[enum.module] = enums_ir_by_module.get(enum.module, 0) + 1

    for module in ir.modules:
        module_rows.append(
            {
                "build": module.build,
                "counts": {
                    "classes": module.class_count,
                    "classes_ir": len(module.classes),
                    "enums": module.enum_count,
                    "enums_ir": enums_ir_by_module.get(module.name, 0),
                    # -1 means "this source does not carry per-module fields"
                    # (committed manifest header fallback); rendered as null.
                    "fields": module.field_count if module.field_count >= 0 else None,
                    "fields_ir": fields_ir_by_module.get(module.name, 0),
                    "globals": module.global_count,
                    "interfaces": len(module.interfaces),
                    "vtables": module.vtable_count
                    if module.vtable_count >= 0
                    else None,
                },
                "interfaces": list(module.interfaces),
                "name": module.name,
            }
        )

    vdata_by_table: dict[str, int] = {}
    for entry in ir.vdata:
        vdata_by_table[entry.table] = vdata_by_table.get(entry.table, 0) + 1

    counts = {
        "classes": ir.meta.total_classes,
        "classes_ir": len(ir.classes),
        "collisions": len(report.collisions),
        "enumerators": ir.meta.total_enumerators,
        "enums": ir.meta.total_enums,
        "enums_ir": len(ir.enums),
        "event_keys": sum(len(event.keys) for event in ir.events),
        "events": len(ir.events),
        "fields": ir.meta.total_fields,
        "fields_ir": sum(1 for field in ir.fields if not field.static),
        "globals": len(ir.globals),
        "loc_tokens": len(ir.loc),
        "modules": len(ir.modules),
        "netprops": len(ir.netprops),
        "static_fields": ir.meta.total_static_fields,
        "static_fields_ir": sum(1 for field in ir.fields if field.static),
        "vdata_entries": len(ir.vdata),
        "vdata_tables": dict(sorted(vdata_by_table.items())),
    }

    return {
        "collisions": [
            {
                "hash": collision.hash,
                "hash_hex": "0x%08x" % collision.hash,
                "kind": collision.kind,
                "names": list(collision.names),
            }
            for collision in report.collisions
        ],
        "counts": counts,
        "generator": {
            "ir_version": IR_VERSION,
            "manifest_version": MANIFEST_VERSION,
            "name": GENERATOR_NAME,
            "version": GENERATOR_VERSION,
        },
        "modules": module_rows,
        "problems": list(report.problems),
        "schema": {
            "dump_timestamp": ir.meta.dump_timestamp,
            "kSchemaDumpId": ir.meta.schema_dump_id,
            "kSchemaDumpIdHex": "0x%08x" % ir.meta.schema_dump_id,
        },
        "skips": {key: value for key, value in ir.meta.skips},
        "sources": {key: value for key, value in ir.meta.sources},
    }


def render_manifest(manifest: dict) -> str:
    """Byte-stable JSON: sorted keys, ASCII, LF, trailing newline."""
    return json.dumps(manifest, indent=2, sort_keys=True, ensure_ascii=True) + "\n"


def write_manifest(path: Path, manifest: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(render_manifest(manifest), encoding="utf-8", newline="\n")


def load_manifest(path: Path) -> dict | None:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return None


def _count_diff(label: str, expected: object, actual: object) -> list[str]:
    if expected == actual:
        return []
    return [f"{label}: {expected!r} != {actual!r}"]


def diff_manifests(expected: dict, actual: dict, limit: int = 200) -> list[str]:
    """Human-readable drift rows between two manifests (expected -> actual)."""
    diffs: list[str] = []

    expected_schema = expected.get("schema", {})
    actual_schema = actual.get("schema", {})
    for key in ("kSchemaDumpIdHex", "dump_timestamp"):
        diffs += _count_diff(
            f"schema.{key}", expected_schema.get(key), actual_schema.get(key)
        )

    expected_sources = expected.get("sources", {})
    actual_sources = actual.get("sources", {})
    for key in sorted(set(expected_sources) | set(actual_sources)):
        diffs += _count_diff(
            f"sources.{key}", expected_sources.get(key), actual_sources.get(key)
        )

    expected_counts = expected.get("counts", {})
    actual_counts = actual.get("counts", {})
    for key in sorted(set(expected_counts) | set(actual_counts)):
        if key == "vdata_tables":
            continue
        diffs += _count_diff(
            f"counts.{key}", expected_counts.get(key), actual_counts.get(key)
        )
    expected_tables = expected_counts.get("vdata_tables", {})
    actual_tables = actual_counts.get("vdata_tables", {})
    for table in sorted(set(expected_tables) | set(actual_tables)):
        diffs += _count_diff(
            f"counts.vdata_tables.{table}",
            expected_tables.get(table),
            actual_tables.get(table),
        )

    expected_modules = {row["name"]: row for row in expected.get("modules", [])}
    actual_modules = {row["name"]: row for row in actual.get("modules", [])}
    for name in sorted(set(expected_modules) | set(actual_modules)):
        left, right = expected_modules.get(name), actual_modules.get(name)
        if left is None:
            right_counts = right.get("counts", {}) if right else {}
            diffs.append(
                "module added: %s (classes=%s enums=%s)"
                % (name, right_counts.get("classes"), right_counts.get("enums"))
            )
            continue
        if right is None:
            diffs.append(f"module removed: {name}")
            continue
        diffs += _count_diff(
            f"module {name}.build", left.get("build"), right.get("build")
        )
        left_counts = left.get("counts", {})
        right_counts = right.get("counts", {})
        for key in sorted(set(left_counts) | set(right_counts)):
            diffs += _count_diff(
                f"module {name}.{key}", left_counts.get(key), right_counts.get(key)
            )
        left_ifaces = set(left.get("interfaces", []))
        right_ifaces = set(right.get("interfaces", []))
        for added in sorted(right_ifaces - left_ifaces):
            diffs.append(f"module {name}.interface added: {added}")
        for removed in sorted(left_ifaces - right_ifaces):
            diffs.append(f"module {name}.interface removed: {removed}")

    expected_skips = expected.get("skips", {})
    actual_skips = actual.get("skips", {})
    for key in sorted(set(expected_skips) | set(actual_skips)):
        if expected_skips.get(key) != actual_skips.get(key):
            diffs.append(
                f"skips.{key}: {expected_skips.get(key)} -> {actual_skips.get(key)}"
            )

    if len(expected.get("collisions", [])) != len(actual.get("collisions", [])):
        diffs.append(
            "collisions: %d -> %d"
            % (len(expected.get("collisions", [])), len(actual.get("collisions", [])))
        )
    if expected.get("problems", []) != actual.get("problems", []):
        diffs.append(
            "problems: %r -> %r"
            % (expected.get("problems", []), actual.get("problems", []))
        )

    if len(diffs) > limit:
        extra = len(diffs) - limit
        diffs = diffs[:limit] + [f"... and {extra} more difference(s)"]
    return diffs


__all__ = [
    "build_manifest",
    "diff_manifests",
    "load_manifest",
    "render_manifest",
    "write_manifest",
]
