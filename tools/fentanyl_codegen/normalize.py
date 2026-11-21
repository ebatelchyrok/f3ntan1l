#!/usr/bin/env python3
"""PROTOTYPE / SPEC ONLY -- deterministic ordering, dedupe, FNV collision audit.

Production implementation is C++20. This module pins the normalization and
collision policy the C++ port must reproduce byte-for-byte; it is not wired into
``just``/``regen``.

The loader preserves source order (JSON object order, VPK tree order). That is
not stable enough for byte-identical manifests, so every table is sorted by an
explicit key here. Exact duplicates are dropped and counted; *hash* collisions
(different names, same FNV-1a 32) are reported, never dropped -- the artifact
compiler must see them.
"""

from __future__ import annotations

from dataclasses import dataclass, replace

from .ir import (
    ClassIR,
    DumpIR,
    EnumIR,
    EventIR,
    FieldIR,
    GlobalIR,
    LocTokenIR,
    ModuleIR,
    NetPropIR,
    VDataEntryIR,
    fnv1a_32,
)


@dataclass(frozen=True, slots=True)
class CollisionIR:
    kind: str
    hash: int
    names: tuple[str, ...]


@dataclass(frozen=True, slots=True)
class NormalizeReport:
    collisions: tuple[CollisionIR, ...] = ()
    problems: tuple[str, ...] = ()


class _Counts:
    def __init__(self, initial: tuple[tuple[str, int], ...]) -> None:
        self._counts = dict(initial)

    def bump(self, key: str, count: int = 1) -> None:
        if count:
            self._counts[key] = self._counts.get(key, 0) + count

    def items(self) -> tuple[tuple[str, int], ...]:
        return tuple(sorted(self._counts.items()))


def _dedup_sorted(items: list, key) -> tuple[list, int]:
    """Sort by ``key`` then drop exact duplicates (same key), first wins."""
    ordered = sorted(items, key=key)
    out: list = []
    last = None
    duplicates = 0
    for item in ordered:
        marker = key(item)
        if out and marker == last:
            duplicates += 1
            continue
        out.append(item)
        last = marker
    return out, duplicates


def _collisions(kind: str, pairs: list[tuple[int, str]]) -> list[CollisionIR]:
    by_hash: dict[int, set[str]] = {}
    for value_hash, name in pairs:
        by_hash.setdefault(value_hash, set()).add(name)
    return [
        CollisionIR(kind=kind, hash=value_hash, names=tuple(sorted(names)))
        for value_hash, names in sorted(by_hash.items())
        if len(names) > 1
    ]


def normalize_dump(ir: DumpIR) -> tuple[DumpIR, NormalizeReport]:
    counts = _Counts(ir.meta.skips)
    problems: list[str] = []
    collisions: list[CollisionIR] = []

    # ---- modules ----
    modules, duplicates = _dedup_sorted(list(ir.modules), key=lambda m: m.name)
    counts.bump("duplicate_modules", duplicates)

    normalized_modules: list[ModuleIR] = []
    for module in modules:
        module_classes, class_duplicates = _dedup_sorted(
            list(module.classes), key=lambda c: c.name
        )
        counts.bump("duplicate_classes", class_duplicates)
        classes: list[ClassIR] = []
        for class_ir in module_classes:
            instance_fields, instance_duplicates = _dedup_sorted(
                list(class_ir.fields),
                key=lambda f: (f.offset, f.name, f.type_name, f.static),
            )
            static_fields, static_duplicates = _dedup_sorted(
                list(class_ir.static_fields),
                key=lambda f: (f.offset, f.name, f.type_name, f.static),
            )
            counts.bump("duplicate_fields", instance_duplicates + static_duplicates)
            classes.append(
                replace(
                    class_ir,
                    inheritance=tuple(class_ir.inheritance),
                    metadata=tuple(sorted(set(class_ir.metadata))),
                    components=tuple(sorted(class_ir.components)),
                    fields=tuple(instance_fields),
                    static_fields=tuple(static_fields),
                )
            )
        if module.class_count >= 0 and len(classes) > module.class_count:
            counts.bump("module_class_count_understated")
        normalized_modules.append(
            replace(
                module,
                interfaces=tuple(sorted(set(module.interfaces))),
                classes=tuple(classes),
            )
        )

    # ---- classes / fields (flat canonical tables) ----
    flat_classes, duplicates = _dedup_sorted(
        [class_ir for module in normalized_modules for class_ir in module.classes],
        key=lambda c: (c.module, c.name),
    )
    counts.bump("duplicate_classes", duplicates)
    flat_fields, duplicates = _dedup_sorted(
        [
            field
            for class_ir in flat_classes
            for field in class_ir.fields + class_ir.static_fields
        ],
        key=lambda f: (f.module, f.class_name, f.offset, f.name, f.static, f.type_name),
    )
    counts.bump("duplicate_fields", duplicates)

    # ---- enums ----
    enums: list[EnumIR] = []
    for enum in ir.enums:
        values, value_duplicates = _dedup_sorted(
            list(enum.values), key=lambda v: (v.value, v.name)
        )
        counts.bump("duplicate_enum_values", value_duplicates)
        enums.append(replace(enum, values=tuple(values)))
    enums, duplicates = _dedup_sorted(enums, key=lambda e: (e.module, e.name))
    counts.bump("duplicate_enums", duplicates)

    # ---- globals ----
    globals_sorted, duplicates = _dedup_sorted(
        list(ir.globals), key=lambda g: (g.module, g.name, g.kind)
    )
    counts.bump("duplicate_globals", duplicates)

    # ---- netprops ----
    netprops, duplicates = _dedup_sorted(
        list(ir.netprops),
        key=lambda n: (
            n.class_hash,
            n.field_hash,
            n.meta_hash,
            n.class_name,
            n.field_name,
            n.meta,
        ),
    )
    counts.bump("duplicate_netprops", duplicates)

    # ---- VPK tables ----
    vdata, duplicates = _dedup_sorted(list(ir.vdata), key=lambda v: (v.table, v.name))
    counts.bump("duplicate_vdata_entries", duplicates)

    events, duplicates = _dedup_sorted(list(ir.events), key=lambda e: (e.hash, e.name))
    counts.bump("duplicate_events", duplicates)

    loc: list[LocTokenIR] = []
    seen_loc: set[tuple] = set()
    duplicates = 0
    for token in sorted(
        ir.loc, key=lambda t: (t.hash, t.kind, t.internal_hash, t.token)
    ):
        marker = (
            ("token", token.token)
            if token.token
            else ("hash", token.hash, token.kind, token.internal_hash)
        )
        if marker in seen_loc:
            duplicates += 1
            continue
        seen_loc.add(marker)
        loc.append(token)
    counts.bump("duplicate_loc_tokens", duplicates)

    # ---- FNV-1a 32 collision audit ----
    collisions += _collisions("class", [(c.hash, c.name) for c in flat_classes])
    collisions += _collisions("field", [(f.hash, f.name) for f in flat_fields])
    collisions += _collisions("enum", [(e.hash, e.name) for e in enums])
    collisions += _collisions(
        "enum_value", [(v.hash, v.name) for e in enums for v in e.values]
    )
    collisions += _collisions("global", [(g.hash, g.name) for g in globals_sorted])
    collisions += _collisions("event", [(e.hash, e.name) for e in events])
    collisions += _collisions("meta", [(n.meta_hash, n.meta) for n in netprops])
    for table in sorted({entry.table for entry in vdata}):
        collisions += _collisions(
            f"vdata:{table}",
            [(entry.hash, entry.name) for entry in vdata if entry.table == table],
        )
    collisions += _collisions("loc", [(t.hash, t.token) for t in loc if t.token])
    collisions.sort(key=lambda c: (c.kind, c.hash, c.names))

    if ir.meta.schema_dump_id == 0 and ir.meta.total_classes > 0:
        problems.append("schema_dump_id_missing")
    if not flat_classes and ir.meta.total_classes > 0:
        counts.bump("schema_class_details_missing")

    normalized = DumpIR(
        meta=replace(ir.meta, skips=counts.items()),
        modules=tuple(normalized_modules),
        classes=tuple(flat_classes),
        fields=tuple(flat_fields),
        enums=tuple(enums),
        globals=tuple(globals_sorted),
        netprops=tuple(netprops),
        vdata=tuple(vdata),
        events=tuple(events),
        loc=tuple(loc),
    )
    report = NormalizeReport(
        collisions=tuple(collisions), problems=tuple(sorted(problems))
    )
    return normalized, report


def collision_hash(name: str) -> int:
    """Convenience for tests/tooling; keeps hashing in one place."""
    return fnv1a_32(name)


__all__ = [
    "CollisionIR",
    "NormalizeReport",
    "collision_hash",
    "normalize_dump",
]
