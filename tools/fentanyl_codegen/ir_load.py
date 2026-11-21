#!/usr/bin/env python3
"""PROTOTYPE / SPEC ONLY -- load the generator IR from dump, VPK or headers.

Production implementation is C++20; this module is the executable reference for
the source-precedence and parsing contract. Not wired into ``just``/``regen``.

Source precedence (each step degrades gracefully, never raises on a missing
machine-specific input):

1. ``<dump>/_all-modules.json`` from a dezlock schema dump -- the full
   contract documented by ``tools/import_schema.py``/``tools/schema_manifest.py``
   and emitted by ``source2-dump/dezlock-dump/worker.cpp``;
2. committed ``third_party/internal-sdk/_schema_manifest.hpp`` (+
   ``_netprops.hpp``/``_globals.hpp``) -- pinned patch fingerprint and counts
   on machines without the multi-GB dump;
3. VPK-derived tables read live from ``pak01_dir.vpk`` (env
   ``FENTANYL_VPK_DIR`` or Steam) or from an extracted snapshot
   (``FENTANYL_VPK_CACHE``/``source2-dump/vpk``);
4. committed generated headers for events/localization when no VPK exists.

Every skipped input is counted, never silently dropped.
"""

from __future__ import annotations

import json
import os
import re
import struct
from dataclasses import dataclass
from pathlib import Path

from .ir import (
    ClassIR,
    DumpIR,
    EnumIR,
    EnumValueIR,
    EventIR,
    FieldIR,
    GlobalIR,
    LocTokenIR,
    MetaIR,
    ModuleIR,
    NetPropIR,
    VDataEntryIR,
    canonical_type,
    classify_build,
    fnv1a_32,
    module_stem,
)

# VPK path constants mirror tools/gen_localization.py and
# tools/gen_game_events.py; parsing rules stay identical to those tools.
VPK_LOCALIZATION_FILES: tuple[str, ...] = (
    "resource/localization/abilities_english.txt",
    "resource/localization/dota_english.txt",
)
VPK_SCRIPT_FILES: tuple[str, ...] = (
    "scripts/npc/items.txt",
    "scripts/npc/npc_abilities.txt",
    "scripts/npc/npc_heroes.txt",
    "scripts/npc/npc_units.txt",
    "scripts/npc/npc_ability_ids.txt",
)
VPK_HERO_PREFIX = "scripts/npc/heroes/npc_dota_hero_"
VPK_GAMEEVENTS_FILE = "resource/game.gameevents"
VPK_LOC_KEY_PREFIXES: tuple[str, ...] = (
    "DOTA_Tooltip_ability_",
    "DOTA_Tooltip_Ability_",
    "DOTA_Tooltip_item_",
    "DOTA_Tooltip_Ability_item_",
    "DOTA_Tooltip_npc_dota_hero_",
    "npc_dota_hero_",
)

DEFAULT_OUT_MANIFEST = Path("tools") / "fentanyl_codegen" / "manifest.json"

_HEX_RE = re.compile(r"kSchemaDumpId\s*=\s*0x([0-9a-fA-F]{1,8})u")
_TS_RE = re.compile(r'kDumpTimestamp\[\]\s*=\s*"([^"]*)"')
_UINT_RE = re.compile(
    r"k(TotalClasses|TotalEnums|TotalFields|ModuleCount)\s*=\s*(\d+)u"
)
_MODULE_RE = re.compile(r'\{\s*"([^"]+)"\s*,\s*(\d+)u\s*,\s*(\d+)u\s*\}')
_NETPROP_RE = re.compile(
    r"\{0x([0-9a-fA-F]{8})u,\s*0x([0-9a-fA-F]{8})u,\s*0x([0-9a-fA-F]{8})u,\s*"
    r'"((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)"\}'
)
_LOC_ROW_RE = re.compile(r"\{0x([0-9a-fA-F]+)u,\s*0x([0-9a-fA-F]+)u,\s*(\d+)u\}")
_EVENT_ROW_RE = re.compile(
    r'\{\s*0x([0-9a-fA-F]+)u,\s*"((?:[^"\\]|\\.)*)",\s*(\d+)u,\s*(\d+)u\s*\}'
)
_EVENT_KEY_RE = re.compile(
    r"\{\s*0x([0-9a-fA-F]+)u,\s*0x([0-9a-fA-F]+)u,\s*"
    r'"((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)"\s*\}'
)
_NS_OPEN_RE = re.compile(r"^namespace\s+(\w+)\s*\{")
_NS_CLOSE_RE = re.compile(r"^\}\s*//\s*namespace\s+(\w+)")
_RESOLVE_RE = re.compile(r"^inline uintptr_t resolve_(\w+)\(\)")
_USING_INTERFACE_RE = re.compile(r"^using\s+(\w+)\s*=\s*InterfaceDescriptor<")
_D2D_PTRDIFF_RE = re.compile(r"constexpr\s+std::ptrdiff_t\s+(\w+)\s*=")


# ---------------------------------------------------------------------------
# Path resolution
# ---------------------------------------------------------------------------


def _env_path(name: str) -> Path | None:
    raw = os.environ.get(name)
    if not raw:
        return None
    path = Path(raw).expanduser()
    return path if path.exists() else None


def _is_dump_dir(path: Path | None) -> bool:
    return bool(path) and (path / "internal-sdk").is_dir()


def resolve_dump_dir(
    repo_root: Path, explicit: Path | None = None, *, allow_env: bool = True
) -> Path | None:
    """Explicit dir, ``$FENTANYL_DUMP_DIR`` or newest schema-dump child."""
    if explicit is not None:
        return explicit if explicit.is_dir() else None
    candidates: list[Path] = []
    env_dir = _env_path("FENTANYL_DUMP_DIR") if allow_env else None
    if env_dir and _is_dump_dir(env_dir):
        candidates.append(env_dir)
    schema_root = repo_root / "source2-dump" / "schema-dump"
    if schema_root.is_dir():
        candidates.extend(p for p in schema_root.iterdir() if _is_dump_dir(p))
    if not candidates:
        return None
    return max(candidates, key=lambda p: p.stat().st_mtime)


def _steam_roots() -> list[Path]:
    roots: list[Path] = []
    if os.name != "nt":
        return roots
    try:
        import winreg

        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam") as key:
            steam_root = Path(winreg.QueryValueEx(key, "SteamPath")[0])
        roots.append(steam_root)
        library_file = steam_root / "steamapps" / "libraryfolders.vdf"
        if library_file.is_file():
            text = library_file.read_text(encoding="utf-8", errors="ignore")
            roots.extend(Path(m) for m in re.findall(r'"path"\s+"([^"]+)"', text))
    except OSError:
        pass
    return roots


def resolve_vpk_dir(
    repo_root: Path, explicit: Path | None = None, *, allow_env: bool = True
) -> Path | None:
    """Directory containing ``pak01_dir.vpk`` (explicit, env, Steam)."""
    candidates: list[Path] = []
    if explicit is not None:
        candidates.append(explicit)
    else:
        env_dir = _env_path("FENTANYL_VPK_DIR") if allow_env else None
        if env_dir:
            candidates.append(env_dir)
        if allow_env:
            for library in _steam_roots():
                candidates.append(
                    library / "steamapps" / "common" / "dota 2 beta" / "game" / "dota"
                )
    for candidate in candidates:
        if (candidate / "pak01_dir.vpk").is_file():
            return candidate
    return None


def resolve_vpk_cache(
    repo_root: Path, explicit: Path | None = None, *, allow_env: bool = True
) -> Path | None:
    """Extracted VPK snapshot root (``scripts/npc/...`` lives directly here)."""
    candidates: list[Path] = []
    if explicit is not None:
        candidates.append(explicit)
    else:
        env_dir = _env_path("FENTANYL_VPK_CACHE") if allow_env else None
        if env_dir:
            candidates.append(env_dir)
        candidates.append(repo_root / "source2-dump" / "vpk")
    for candidate in candidates:
        if candidate.is_dir() and any(candidate.rglob("scripts/npc/items.txt")):
            return candidate
    return None


# ---------------------------------------------------------------------------
# Skip counters
# ---------------------------------------------------------------------------


class _Skips:
    def __init__(self) -> None:
        self._counts: dict[str, int] = {}

    def bump(self, key: str, count: int = 1) -> None:
        if count:
            self._counts[key] = self._counts.get(key, 0) + count

    def merge(self, pairs: tuple[tuple[str, int], ...]) -> None:
        for key, count in pairs:
            self.bump(key, count)

    def items(self) -> tuple[tuple[str, int], ...]:
        return tuple(sorted(self._counts.items()))


# ---------------------------------------------------------------------------
# Dump JSON
# ---------------------------------------------------------------------------


def compute_schema_dump_id(data: dict) -> int:
    """Same fingerprint as tools/schema_manifest.py:compute_manifest.

    Kept local so the loader works standalone; test_fentanyl_ir asserts the
    value equals the tool's ``compute_manifest`` on the same data.
    """
    modules: list[tuple[str, int, int]] = []
    for entry in data.get("modules", []):
        modules.append(
            (
                str(entry.get("name", "?")),
                int(entry.get("class_count", len(entry.get("classes", [])))),
                int(entry.get("enum_count", len(entry.get("enums", [])))),
            )
        )
    modules.sort(key=lambda m: m[0])
    timestamp = str(data.get("timestamp", ""))
    total_classes = int(data.get("total_classes", sum(m[1] for m in modules)))
    total_enums = int(data.get("total_enums", sum(m[2] for m in modules)))
    total_fields = int(data.get("total_fields", 0))
    canonical = "|".join(
        [timestamp]
        + [f"{name}:{classes}:{enums}" for name, classes, enums in modules]
        + [f"totals:{total_classes}:{total_enums}:{total_fields}"]
    )
    return fnv1a_32(canonical)


def _int(value: object, default: int = 0) -> int:
    try:
        return int(value)  # type: ignore[arg-type]
    except (TypeError, ValueError):
        return default


def _rva(value: object) -> int:
    if isinstance(value, str):
        try:
            return int(value, 16) if value.lower().startswith("0x") else int(value)
        except ValueError:
            return 0
    return _int(value)


def _meta_names(entries: object) -> tuple[str, ...]:
    names: list[str] = []
    if isinstance(entries, (list, tuple)):
        for entry in entries:
            name: str | None = None
            if isinstance(entry, str):
                name = entry
            elif isinstance(entry, dict):
                raw = entry.get("name")
                if raw:
                    name = str(raw)
            if name:
                names.append(name)
    return tuple(names)


def _sorted_pairs(mapping: object) -> tuple[tuple[str, str], ...]:
    if not isinstance(mapping, dict):
        return ()
    return tuple(
        sorted(
            (str(k), str(v))
            for k, v in mapping.items()
            if isinstance(k, str) and isinstance(v, str)
        )
    )


@dataclass(slots=True)
class _SchemaBundle:
    modules: list[ModuleIR]
    classes: list[ClassIR]
    fields: list[FieldIR]
    enums: list[EnumIR]
    globals: list[GlobalIR]
    netprops: list[NetPropIR]
    meta: MetaIR
    source: str


def _enum_sizes(data: dict, skips: _Skips) -> dict[str, int]:
    sizes: dict[str, set[int]] = {}
    for module in sorted(data.get("modules", []), key=lambda m: str(m.get("name", ""))):
        for enum in sorted(
            module.get("enums", []), key=lambda e: str(e.get("name", ""))
        ):
            name = str(enum.get("name", ""))
            if not name:
                skips.bump("enum_unnamed")
                continue
            sizes.setdefault(name, set()).add(_int(enum.get("size")))
    resolved: dict[str, int] = {}
    for name, values in sizes.items():
        if len(values) == 1:
            resolved[name] = next(iter(values))
        else:
            skips.bump("enum_size_conflict")
    return resolved


def _load_dump_json(data: dict, skips: _Skips) -> _SchemaBundle:
    enum_sizes = _enum_sizes(data, skips)
    modules: list[ModuleIR] = []
    classes: list[ClassIR] = []
    fields: list[FieldIR] = []
    enums: list[EnumIR] = []
    globals_out: list[GlobalIR] = []
    netprops: list[NetPropIR] = []

    for raw_module in data.get("modules", []):
        module_name = str(raw_module.get("name", "?"))
        vtables = raw_module.get("vtables") or []
        vtable_by_class: dict[str, tuple[int, int]] = {}
        for vtable in vtables:
            if not isinstance(vtable, dict):
                continue
            functions = vtable.get("functions") or []
            vtable_by_class[str(vtable.get("class", ""))] = (
                _rva(vtable.get("vtable_rva")),
                len(functions) if isinstance(functions, list) else 0,
            )
        module_classes: list[ClassIR] = []
        for raw_class in raw_module.get("classes", []):
            class_name = str(raw_class.get("name", ""))
            if not class_name:
                skips.bump("class_unnamed")
                continue
            class_hash = fnv1a_32(class_name)

            def _fields(raw_fields: object, static: bool) -> tuple[FieldIR, ...]:
                out: list[FieldIR] = []
                if not isinstance(raw_fields, (list, tuple)):
                    return ()
                for raw_field in raw_fields:
                    if not isinstance(raw_field, dict):
                        skips.bump("field_non_dict")
                        continue
                    field_name = str(raw_field.get("name", ""))
                    if not field_name:
                        skips.bump("field_unnamed")
                        continue
                    type_name = str(raw_field.get("type", ""))
                    canonical = canonical_type(type_name, enum_sizes)
                    if canonical.kind == "unknown":
                        skips.bump("field_type_unknown")
                    out.append(
                        FieldIR(
                            name=field_name,
                            hash=fnv1a_32(field_name),
                            type_name=type_name,
                            canonical=canonical,
                            offset=_int(raw_field.get("offset")),
                            wire_size=_int(raw_field.get("size")),
                            module=module_name,
                            class_name=class_name,
                            metadata=_meta_names(raw_field.get("metadata")),
                            static=static,
                        )
                    )
                return tuple(out)

            instance_fields = _fields(raw_class.get("fields"), static=False)
            static_fields = _fields(raw_class.get("static_fields"), static=True)
            fields.extend(instance_fields)
            fields.extend(static_fields)

            components = tuple(
                (str(component.get("name", "")), _int(component.get("offset")))
                for component in (raw_class.get("components") or [])
                if isinstance(component, dict)
            )
            vtable_rva, vtable_functions = vtable_by_class.get(class_name, (0, 0))
            classes.append(
                ClassIR(
                    name=class_name,
                    hash=class_hash,
                    module=module_name,
                    size=_int(raw_class.get("size")),
                    parent=str(raw_class.get("parent") or ""),
                    inheritance=tuple(
                        str(item) for item in (raw_class.get("inheritance") or [])
                    ),
                    metadata=_meta_names(raw_class.get("metadata")),
                    components=components,
                    fields=instance_fields,
                    static_fields=static_fields,
                    vtable_rva=vtable_rva,
                    vtable_functions=vtable_functions,
                )
            )
            module_classes.append(classes[-1])

            # Netprops mirror tools/import_schema.py: one row per
            # (class, field, metadata flag); class-level rows use field "".
            for meta in _meta_names(raw_class.get("metadata")):
                netprops.append(
                    NetPropIR(class_name, class_hash, "", 0, meta, fnv1a_32(meta))
                )
            for field in instance_fields:
                for meta in field.metadata:
                    netprops.append(
                        NetPropIR(
                            class_name,
                            class_hash,
                            field.name,
                            field.hash,
                            meta,
                            fnv1a_32(meta),
                        )
                    )

        module_enums: list[EnumIR] = []
        for raw_enum in raw_module.get("enums", []):
            enum_name = str(raw_enum.get("name", ""))
            if not enum_name:
                skips.bump("enum_unnamed")
                continue
            values = tuple(
                EnumValueIR(
                    name=str(value.get("name", "")),
                    hash=fnv1a_32(str(value.get("name", ""))),
                    value=_int(value.get("value")),
                )
                for value in (raw_enum.get("values") or [])
                if isinstance(value, dict) and value.get("name")
            )
            module_enums.append(
                EnumIR(
                    name=enum_name,
                    hash=fnv1a_32(enum_name),
                    module=module_name,
                    size=_int(raw_enum.get("size")),
                    values=values,
                )
            )
        enums.extend(module_enums)

        vtables = raw_module.get("vtables") or []
        modules.append(
            ModuleIR(
                name=module_name,
                build="external",  # classified once engine modules are known
                class_count=_int(
                    raw_module.get("class_count", len(raw_module.get("classes", [])))
                ),
                enum_count=_int(
                    raw_module.get("enum_count", len(raw_module.get("enums", [])))
                ),
                field_count=sum(len(c.fields) for c in module_classes),
                vtable_count=len(vtables) if isinstance(vtables, list) else 0,
                interfaces=(),
                classes=tuple(module_classes),
            )
        )

    for module_name, entries in (data.get("globals") or {}).items():
        if not isinstance(entries, list):
            skips.bump("global_bucket_non_list")
            continue
        for entry in entries:
            if not isinstance(entry, dict):
                skips.bump("global_entry_non_dict")
                continue
            name = str(entry.get("class", ""))
            if not name:
                skips.bump("global_unnamed")
                continue
            globals_out.append(
                GlobalIR(
                    name=name,
                    hash=fnv1a_32(name),
                    module=str(module_name),
                    kind=str(entry.get("type", "static")),
                    rva=_rva(entry.get("rva")),
                    vtable_rva=_rva(entry.get("vtable_rva")),
                    has_schema=bool(entry.get("has_schema", False)),
                    parent=str(entry.get("parent") or ""),
                    function_count=_int(entry.get("function_count")),
                )
            )
    for module_name, entries in (data.get("pattern_globals") or {}).items():
        if not isinstance(entries, dict):
            skips.bump("pattern_global_bucket_non_dict")
            continue
        for name, entry in entries.items():
            if not isinstance(entry, dict):
                skips.bump("pattern_global_entry_non_dict")
                continue
            globals_out.append(
                GlobalIR(
                    name=str(name),
                    hash=fnv1a_32(str(name)),
                    module=str(module_name),
                    kind="pattern",
                    rva=_rva(entry.get("rva")),
                )
            )

    meta = MetaIR(
        dump_timestamp=str(data.get("timestamp", "")),
        schema_dump_id=compute_schema_dump_id(data),
        total_classes=_int(data.get("total_classes")),
        total_enums=_int(data.get("total_enums")),
        total_fields=_int(data.get("total_fields")),
        total_enumerators=_int(data.get("total_enumerators")),
        total_static_fields=_int(data.get("total_static_fields")),
    )
    return _SchemaBundle(
        modules=modules,
        classes=classes,
        fields=fields,
        enums=enums,
        globals=globals_out,
        netprops=netprops,
        meta=meta,
        source="dump_json",
    )


# ---------------------------------------------------------------------------
# Committed-header fallbacks
# ---------------------------------------------------------------------------


def parse_schema_manifest_header(path: Path) -> dict | None:
    """Parse the pinned fingerprint header (same shape as schema_manifest)."""
    try:
        text = path.read_text(encoding="utf-8")
    except OSError:
        return None
    match = _HEX_RE.search(text)
    if not match:
        return None
    timestamp = _TS_RE.search(text)
    totals = dict(_UINT_RE.findall(text))
    modules = [
        {"name": name, "classes": int(classes), "enums": int(enums)}
        for name, classes, enums in _MODULE_RE.findall(text)
    ]
    return {
        "dump_id": int(match.group(1), 16),
        "timestamp": timestamp.group(1) if timestamp else "",
        "modules": modules,
        "total_classes": int(totals.get("TotalClasses", 0)),
        "total_enums": int(totals.get("TotalEnums", 0)),
        "total_fields": int(totals.get("TotalFields", 0)),
    }


def _json_string(raw: str) -> str:
    try:
        return json.loads('"' + raw + '"')
    except json.JSONDecodeError:
        return raw


def load_netprops_header(path: Path, skips: _Skips) -> list[NetPropIR]:
    try:
        text = path.read_text(encoding="utf-8")
    except OSError:
        return []
    rows: list[NetPropIR] = []
    for match in _NETPROP_RE.finditer(text):
        class_hash, field_hash, meta_hash = (int(g, 16) for g in match.groups()[:3])
        rows.append(
            NetPropIR(
                class_name=_json_string(match.group(4)),
                class_hash=class_hash,
                field_name=_json_string(match.group(5)),
                field_hash=field_hash,
                meta=_json_string(match.group(6)),
                meta_hash=meta_hash,
            )
        )
    if not rows:
        skips.bump("netprops_header_rows_missing")
    return rows


def load_globals_header(path: Path, skips: _Skips) -> list[GlobalIR]:
    try:
        text = path.read_text(encoding="utf-8")
    except OSError:
        return []
    out: list[GlobalIR] = []
    current: str | None = None
    for line in text.splitlines():
        stripped = line.strip()
        opened = _NS_OPEN_RE.match(stripped)
        if opened:
            current = opened.group(1)
            continue
        closed = _NS_CLOSE_RE.match(stripped)
        if closed:
            if current == closed.group(1):
                current = None
            continue
        if current is None or current in ("globals", "detail"):
            continue
        resolver = _RESOLVE_RE.match(stripped)
        if resolver:
            name = resolver.group(1)
            out.append(
                GlobalIR(name=name, hash=fnv1a_32(name), module=current, kind="pattern")
            )
    if not out:
        skips.bump("globals_header_rows_missing")
    return out


def _load_manifest_header(repo_root: Path, skips: _Skips) -> _SchemaBundle:
    header = repo_root / "third_party" / "internal-sdk" / "_schema_manifest.hpp"
    pinned = parse_schema_manifest_header(header)
    if pinned is None:
        skips.bump("schema_source_missing")
        return _SchemaBundle([], [], [], [], [], [], MetaIR(), "none")
    modules = [
        ModuleIR(
            name=entry["name"],
            build="external",
            class_count=entry["classes"],
            enum_count=entry["enums"],
            field_count=-1,
            vtable_count=-1,
            interfaces=(),
        )
        for entry in pinned["modules"]
    ]
    netprops = load_netprops_header(
        repo_root / "third_party" / "internal-sdk" / "_netprops.hpp", skips
    )
    globals_out = load_globals_header(
        repo_root / "third_party" / "internal-sdk" / "_globals.hpp", skips
    )
    meta = MetaIR(
        dump_timestamp=pinned["timestamp"],
        schema_dump_id=pinned["dump_id"],
        total_classes=pinned["total_classes"],
        total_enums=pinned["total_enums"],
        total_fields=pinned["total_fields"],
    )
    return _SchemaBundle(
        modules=modules,
        classes=[],
        fields=[],
        enums=[],
        globals=globals_out,
        netprops=netprops,
        meta=meta,
        source="manifest_header",
    )


# ---------------------------------------------------------------------------
# KeyValues / VPK readers
# ---------------------------------------------------------------------------


def parse_kv_text(text: str) -> dict:
    """Tokenize quoted/unquoted KeyValues into nested dicts.

    Copied behaviourally from tools/gen_localization.py / gen_game_events.py
    so the IR sees exactly the tables those generators see.
    """
    tokens: list[str] = []
    i = 0
    n = len(text)
    while i < n:
        char = text[i]
        if char in " \t\r\n\ufeff":
            i += 1
        elif char == "/" and i + 1 < n and text[i + 1] == "/":
            newline = text.find("\n", i)
            i = n if newline == -1 else newline + 1
        elif char in "{}":
            tokens.append(char)
            i += 1
        elif char == '"':
            j = i + 1
            buf: list[str] = []
            while j < n:
                inner = text[j]
                if inner == "\\" and j + 1 < n:
                    buf.append(text[j + 1])
                    j += 2
                elif inner == '"':
                    j += 1
                    break
                else:
                    buf.append(inner)
                    j += 1
            tokens.append("".join(buf))
            i = j
        else:
            j = i
            while j < n and text[j] not in ' \t\r\n{}"':
                j += 1
            tokens.append(text[i:j])
            i = j

    stack: list[dict] = [{}]
    key: str | None = None
    for token in tokens:
        if token == "{":
            child: dict = {}
            if key is not None:
                stack[-1][key] = child
                key = None
            stack.append(child)
        elif token == "}":
            if len(stack) > 1:
                stack.pop()
            key = None
        elif key is None:
            key = token
        else:
            stack[-1][key] = token
            key = None
    return stack[0]


def _wanted_vpk_file(full: str) -> bool:
    if full in VPK_LOCALIZATION_FILES or full in VPK_SCRIPT_FILES:
        return True
    if full == VPK_GAMEEVENTS_FILE:
        return True
    return full.startswith(VPK_HERO_PREFIX) and full.endswith(".txt")


def read_vpk_texts(vpk_dir: Path) -> dict[str, str]:
    """Read wanted texts out of ``pak01_dir.vpk`` + its archive shards."""
    try:
        data = (vpk_dir / "pak01_dir.vpk").read_bytes()
    except OSError:
        return {}
    if len(data) < 12:
        return {}
    signature, version, tree_size = struct.unpack_from("<III", data, 0)
    if signature != 0x55AA1234:
        return {}
    pos = 12 + (16 if version == 2 else 0)
    tree_end = min(len(data), pos + tree_size)

    def read_str(at: int) -> tuple[str, int]:
        end = data.index(b"\x00", at)
        return data[at:end].decode("utf-8", "ignore"), end + 1

    entries: dict[str, tuple[int, int, int, bytes]] = {}
    while pos < tree_end:
        ext, pos = read_str(pos)
        if not ext:
            break
        while pos < tree_end:
            path, pos = read_str(pos)
            if not path:
                break
            while pos < tree_end:
                name, pos = read_str(pos)
                if not name:
                    break
                _, preload, archive, offset, length, _ = struct.unpack_from(
                    "<IHHIIH", data, pos
                )
                pos += 18
                pre = data[pos : pos + preload] if preload else b""
                pos += preload
                full = "%s/%s.%s" % (path, name, ext)
                if _wanted_vpk_file(full):
                    entries[full] = (archive, offset, length, pre)

    texts: dict[str, str] = {}
    for full, (archive, offset, length, pre) in entries.items():
        blob = bytes(pre)
        if archive != 0x7FFF:
            archive_path = vpk_dir / ("pak01_%03d.vpk" % archive)
            if not archive_path.is_file():
                continue
            with archive_path.open("rb") as handle:
                handle.seek(offset)
                blob += handle.read(length)
        texts[full] = blob.decode("utf-8", "ignore")
    return texts


def read_cache_texts(cache_dir: Path) -> dict[str, str]:
    """Read the same logical files from an extracted VPK snapshot."""
    texts: dict[str, str] = {}
    for path in sorted(cache_dir.rglob("*")):
        if not path.is_file():
            continue
        full = path.relative_to(cache_dir).as_posix()
        if not _wanted_vpk_file(full):
            continue
        try:
            texts[full] = path.read_text(encoding="utf-8", errors="ignore")
        except OSError:
            continue
    return texts


# ---------------------------------------------------------------------------
# VPK-derived IR
# ---------------------------------------------------------------------------


def _table_entries(
    block: object,
    table: str,
    skips: _Skips,
) -> list[VDataEntryIR]:
    out: list[VDataEntryIR] = []
    if not isinstance(block, dict):
        skips.bump(f"vdata_{table}_root_non_dict")
        return out
    for name in sorted(block):
        if not isinstance(name, str) or not name or name.startswith("#"):
            skips.bump("vdata_unnamed_entry")
            continue
        value = block[name]
        if not isinstance(value, dict):
            skips.bump("vdata_entry_non_dict")
            continue
        nested = sum(1 for item in value.values() if isinstance(item, dict))
        if nested:
            skips.bump("vdata_nested_blocks_skipped", nested)
        out.append(
            VDataEntryIR(
                table=table,
                name=name,
                hash=fnv1a_32(name),
                fields=_sorted_pairs(value),
            )
        )
    return out


def _flatten_ability_ids(node: object, out: dict[str, str]) -> None:
    if not isinstance(node, dict):
        return
    for key, value in node.items():
        if isinstance(value, dict):
            _flatten_ability_ids(value, out)
        elif isinstance(value, str) and isinstance(key, str):
            out[key] = value


def load_vdata(texts: dict[str, str], skips: _Skips) -> list[VDataEntryIR]:
    entries: list[VDataEntryIR] = []

    def _parse(full: str, root_key: str) -> dict:
        text = texts.get(full)
        if text is None:
            skips.bump("vdata_file_missing")
            return {}
        root = parse_kv_text(text).get(root_key)
        return root if isinstance(root, dict) else {}

    entries += _table_entries(
        _parse("scripts/npc/items.txt", "DOTAAbilities"), "items", skips
    )
    entries += _table_entries(
        _parse("scripts/npc/npc_abilities.txt", "DOTAAbilities"), "abilities", skips
    )

    heroes: dict = {}
    if "scripts/npc/npc_heroes.txt" in texts:
        root = parse_kv_text(texts["scripts/npc/npc_heroes.txt"]).get("DOTAHeroes")
        if isinstance(root, dict):
            heroes.update(root)
    else:
        skips.bump("vdata_file_missing")
    for full in sorted(texts):
        if not (full.startswith(VPK_HERO_PREFIX) and full.endswith(".txt")):
            continue
        root = parse_kv_text(texts[full]).get("DOTAHeroes")
        if isinstance(root, dict):
            for name, value in root.items():
                if isinstance(name, str) and not name.startswith("#"):
                    heroes.setdefault(name, value)
    entries += _table_entries(heroes, "heroes", skips)

    entries += _table_entries(
        _parse("scripts/npc/npc_units.txt", "DOTAUnits"), "units", skips
    )

    ability_ids: dict[str, str] = {}
    text = texts.get("scripts/npc/npc_ability_ids.txt")
    if text is None:
        skips.bump("vdata_file_missing")
    else:
        _flatten_ability_ids(parse_kv_text(text).get("DOTAAbilityIDs"), ability_ids)
    entries += [
        VDataEntryIR(
            table="ability_ids",
            name=name,
            hash=fnv1a_32(name),
            fields=(("id", ability_ids[name]),),
        )
        for name in sorted(ability_ids)
    ]
    return entries


def load_events_vpk(texts: dict[str, str], skips: _Skips) -> list[EventIR]:
    text = texts.get(VPK_GAMEEVENTS_FILE)
    if text is None:
        skips.bump("events_file_missing")
        return []
    section = parse_kv_text(text).get("gameevents")
    if not isinstance(section, dict) or not section:
        skips.bump("events_section_missing")
        return []
    events: list[EventIR] = []
    for name in sorted(section):
        keys = section[name]
        if not isinstance(keys, dict):
            skips.bump("events_entry_non_dict")
            continue
        events.append(
            EventIR(
                name=str(name),
                hash=fnv1a_32(str(name)),
                keys=_sorted_pairs(keys),
            )
        )
    return events


def load_events_header(repo_root: Path, skips: _Skips) -> tuple[list[EventIR], str]:
    """Reconstruct events from the committed host header (no VPK needed)."""
    host = repo_root / "host" / "include" / "generated" / "game_events.gen.hpp"
    sdk = repo_root / "sdk" / "include" / "dota" / "generated" / "game_events.gen.hpp"
    path = host if host.is_file() else sdk
    try:
        text = path.read_text(encoding="utf-8")
    except OSError:
        skips.bump("events_source_missing")
        return [], "none"

    keys_by_event: dict[int, list[tuple[str, str]]] = {}
    for match in _EVENT_KEY_RE.finditer(text):
        event_id = int(match.group(1), 16)
        keys_by_event.setdefault(event_id, []).append(
            (_json_string(match.group(3)), _json_string(match.group(4)))
        )
    events: list[EventIR] = []
    for match in _EVENT_ROW_RE.finditer(text):
        event_id = int(match.group(1), 16)
        name = _json_string(match.group(2))
        events.append(
            EventIR(
                name=name,
                hash=event_id,
                keys=tuple(sorted(keys_by_event.get(event_id, []))),
            )
        )
    if events:
        return events, ("host_header" if path == host else "sdk_header")
    skips.bump("events_header_rows_missing")
    return [], "none"


def _loc_kind(token: str) -> int:
    lowered = token.lower()
    if lowered.endswith(("_description", "_hype", "_npedesc1")):
        return 1
    return 0


def load_loc_vpk(texts: dict[str, str], skips: _Skips) -> list[LocTokenIR]:
    tokens: dict[str, int] = {}

    def collect(node: object) -> None:
        if not isinstance(node, dict):
            return
        for key, value in node.items():
            if isinstance(value, dict):
                collect(value)
            elif isinstance(value, str) and isinstance(key, str):
                if key.startswith(VPK_LOC_KEY_PREFIXES):
                    tokens[key] = _loc_kind(key)

    for full in VPK_LOCALIZATION_FILES:
        text = texts.get(full)
        if text is None:
            skips.bump("loc_file_missing")
            continue
        collect(parse_kv_text(text))
    return [
        LocTokenIR(token=token, hash=fnv1a_32(token), kind=tokens[token])
        for token in sorted(tokens)
    ]


def load_loc_header(repo_root: Path, skips: _Skips) -> tuple[list[LocTokenIR], str]:
    path = repo_root / "sdk" / "include" / "dota" / "generated" / "loc_tokens.gen.hpp"
    try:
        text = path.read_text(encoding="utf-8")
    except OSError:
        skips.bump("loc_source_missing")
        return [], "none"
    rows = [
        LocTokenIR(
            token="",
            hash=int(match.group(1), 16),
            kind=int(match.group(3)),
            internal_hash=int(match.group(2), 16),
        )
        for match in _LOC_ROW_RE.finditer(text)
    ]
    if not rows:
        skips.bump("loc_header_rows_missing")
        return [], "none"
    return rows, "loc_header"


# ---------------------------------------------------------------------------
# Engine interfaces
# ---------------------------------------------------------------------------


def _interfaces_from_generated(repo_root: Path, skips: _Skips) -> dict[str, list[str]]:
    path = (
        repo_root
        / "sdk"
        / "include"
        / "dota"
        / "generated"
        / "engine_interfaces.gen.hpp"
    )
    try:
        text = path.read_text(encoding="utf-8")
    except OSError:
        return {}
    grouped: dict[str, list[str]] = {}
    current: str | None = None
    for line in text.splitlines():
        stripped = line.strip()
        opened = _NS_OPEN_RE.match(stripped)
        if opened:
            current = opened.group(1)
            continue
        closed = _NS_CLOSE_RE.match(stripped)
        if closed:
            if current == closed.group(1):
                current = None
            continue
        if current is None or not current.endswith("_dll"):
            continue
        using = _USING_INTERFACE_RE.match(stripped)
        if using:
            grouped.setdefault(module_stem(current[:-4]), []).append(using.group(1))
    return grouped


def _interfaces_from_d2d(
    repo_root: Path, skips: _Skips, allow_env: bool
) -> dict[str, list[str]]:
    candidates: list[Path] = []
    env_dir = _env_path("FENTANYL_DOTA2DUMPED_DIR") if allow_env else None
    if env_dir:
        if (env_dir / "interfaces.hpp").is_file():
            candidates.append(env_dir)
        elif (env_dir / "hpp" / "interfaces.hpp").is_file():
            candidates.append(env_dir / "hpp")
    candidates.append(repo_root / "dota2dumped-main" / "hpp")
    path = next(
        (p / "interfaces.hpp" for p in candidates if (p / "interfaces.hpp").is_file()),
        None,
    )
    if path is None:
        return {}
    text = path.read_text(encoding="utf-8", errors="ignore")
    body = re.search(r"namespace\s+interfaces\s*\{(.*)\}\s*$", text, re.S)
    scope = body.group(1) if body else text
    grouped: dict[str, list[str]] = {}
    for sub_ns, sub_body in re.findall(r"namespace\s+(\w+)\s*\{(.*?)\}", scope, re.S):
        names = _D2D_PTRDIFF_RE.findall(sub_body)
        if names:
            grouped.setdefault(module_stem(sub_ns), []).extend(names)
    return grouped


def load_interfaces(
    repo_root: Path, skips: _Skips, allow_env: bool = True
) -> tuple[dict[str, list[str]], str]:
    grouped = _interfaces_from_d2d(repo_root, skips, allow_env)
    source = "d2d_header"
    if not grouped:
        grouped = _interfaces_from_generated(repo_root, skips)
        source = "generated_header"
    if not grouped:
        skips.bump("interfaces_source_missing")
        return {}, "none"
    return {stem: sorted(set(names)) for stem, names in sorted(grouped.items())}, source


# ---------------------------------------------------------------------------
# Assembly
# ---------------------------------------------------------------------------


def _engine_modules(repo_root: Path) -> frozenset[str]:
    root = repo_root / "third_party" / "internal-sdk"
    if not root.is_dir():
        return frozenset()
    return frozenset(path.name.lower() for path in root.iterdir() if path.is_dir())


def _module_index(
    modules: list[ModuleIR],
) -> tuple[dict[str, ModuleIR], dict[str, str]]:
    exact = {module.name: module for module in modules}
    by_stem: dict[str, str] = {}
    for module in sorted(modules, key=lambda m: m.name):
        by_stem.setdefault(module_stem(module.name), module.name)
    return exact, by_stem


def _match_module(
    raw: str, index: tuple[dict[str, ModuleIR], dict[str, str]]
) -> str | None:
    exact, by_stem = index
    if raw in exact:
        return raw
    return by_stem.get(module_stem(raw))


def load_ir(
    repo_root: Path,
    *,
    dump_dir: Path | None = None,
    vpk_dir: Path | None = None,
    vpk_cache: Path | None = None,
    allow_env: bool = True,
) -> DumpIR:
    """Load, classify and assemble the IR. Never raises for missing inputs."""
    repo_root = repo_root.resolve()
    skips = _Skips()

    resolved_dump = resolve_dump_dir(repo_root, dump_dir, allow_env=allow_env)
    bundle: _SchemaBundle | None = None
    if resolved_dump is not None:
        json_path = resolved_dump / "_all-modules.json"
        if json_path.is_file():
            try:
                data = json.loads(json_path.read_text(encoding="utf-8"))
                bundle = _load_dump_json(data, skips)
            except (json.JSONDecodeError, OSError):
                skips.bump("dump_json_unreadable")
        else:
            skips.bump("dump_json_missing")
    if bundle is None:
        bundle = _load_manifest_header(repo_root, skips)

    interfaces, interfaces_source = load_interfaces(repo_root, skips, allow_env)

    engine_modules = _engine_modules(repo_root)
    modules = [
        ModuleIR(
            name=module.name,
            build=classify_build(module.name, engine_modules),
            class_count=module.class_count,
            enum_count=module.enum_count,
            field_count=module.field_count,
            vtable_count=module.vtable_count,
            global_count=0,
            interfaces=(),
            classes=module.classes,
        )
        for module in bundle.modules
    ]

    resolved_vpk = resolve_vpk_dir(repo_root, vpk_dir, allow_env=allow_env)
    resolved_cache = (
        None
        if resolved_vpk
        else resolve_vpk_cache(repo_root, vpk_cache, allow_env=allow_env)
    )
    texts: dict[str, str] = {}
    vpk_source = "none"
    if resolved_vpk is not None:
        texts = read_vpk_texts(resolved_vpk)
        vpk_source = "vpk" if texts else "none"
    elif resolved_cache is not None:
        texts = read_cache_texts(resolved_cache)
        vpk_source = "cache" if texts else "none"

    if texts:
        vdata = load_vdata(texts, skips)
        events = load_events_vpk(texts, skips)
        events_source = "vpk" if events else "none"
        loc = load_loc_vpk(texts, skips)
        loc_source = "vpk" if loc else "none"
        if not events:
            events, events_source = load_events_header(repo_root, skips)
        if not loc:
            loc, loc_source = load_loc_header(repo_root, skips)
    else:
        vdata = []
        skips.bump("vdata_source_missing")
        events, events_source = load_events_header(repo_root, skips)
        loc, loc_source = load_loc_header(repo_root, skips)

    # Attach interfaces and globals to their modules (declared counts stay).
    index = _module_index(modules)
    ifaces_by_module: dict[str, list[str]] = {}
    for stem, names in interfaces.items():
        target = _match_module(stem, index)
        if target is None:
            skips.bump("interface_module_unknown")
            continue
        ifaces_by_module.setdefault(target, []).extend(names)
    globals_by_module: dict[str, int] = {}
    for global_ir in bundle.globals:
        target = _match_module(global_ir.module, index)
        if target is None:
            skips.bump("global_module_unknown")
            continue
        globals_by_module[target] = globals_by_module.get(target, 0) + 1

    modules = [
        ModuleIR(
            name=module.name,
            build=module.build,
            class_count=module.class_count,
            enum_count=module.enum_count,
            field_count=module.field_count,
            vtable_count=module.vtable_count,
            global_count=globals_by_module.get(module.name, 0),
            interfaces=tuple(sorted(set(ifaces_by_module.get(module.name, ())))),
            classes=module.classes,
        )
        for module in modules
    ]

    sources = {
        "schema": bundle.source,
        "netprops": (
            "dump_json"
            if bundle.source == "dump_json"
            else ("netprops_header" if bundle.netprops else "none")
        ),
        "globals": (
            "dump_json"
            if bundle.source == "dump_json"
            else ("globals_header" if bundle.globals else "none")
        ),
        "interfaces": interfaces_source,
        "vdata": vpk_source,
        "events": events_source,
        "loc": loc_source,
    }
    meta = MetaIR(
        dump_timestamp=bundle.meta.dump_timestamp,
        schema_dump_id=bundle.meta.schema_dump_id,
        total_classes=bundle.meta.total_classes,
        total_enums=bundle.meta.total_enums,
        total_fields=bundle.meta.total_fields,
        total_enumerators=bundle.meta.total_enumerators,
        total_static_fields=bundle.meta.total_static_fields,
        sources=tuple(sorted(sources.items())),
        skips=skips.items(),
    )
    return DumpIR(
        meta=meta,
        modules=tuple(modules),
        classes=tuple(bundle.classes),
        fields=tuple(bundle.fields),
        enums=tuple(bundle.enums),
        globals=tuple(bundle.globals),
        netprops=tuple(bundle.netprops),
        vdata=tuple(vdata),
        events=tuple(events),
        loc=tuple(loc),
    )
