#!/usr/bin/env python3
"""Offline localization + icon codegen from the Dota 2 VPK.

Reads ``resource/localization/{abilities,dota}_english.txt`` and gameplay
scripts (``scripts/npc/items.txt``, ``scripts/npc/npc_abilities.txt``,
``scripts/npc/npc_heroes.txt``, ``scripts/npc/heroes/npc_dota_hero_*.txt``)
from ``pak01_dir.vpk`` and emits two headers:

1. Host-only ``host/include/generated/localization.gen.hpp``: a sorted
   lookup table ``host::loc::Find(Hash32) -> string_view`` used by the
   ``Localizer_*`` host functions, plus a sorted icon table
   ``host::loc::FindIcon(icon_hash) -> string_view``. No ABI change.

2. SDK ``sdk/include/dota/generated/loc_tokens.gen.hpp``:
   ``dota::loc::TokenId`` (FNV-1a 32 of the full localization token),
   ``struct Entry { TokenId token; uint32_t internal_hash; uint8_t kind; }``
   with ``Kind::{Name,Description,Icon}``, sorted by ``(kind,
   internal_hash)``, ``FindByKind(kind, internal_hash)`` and
   ``IconPathHash(ItemId/HeroId/AbilityId)`` overloads. Icon paths stay
   host-only; the SDK only ever handles their hashes.

Key coverage (host table collects every key with these prefixes):
  ``DOTA_Tooltip_ability_*``, ``DOTA_Tooltip_Ability_*`` (names,
  ``*_Description``, ``*_Note*``, ``*_Lore``, shard/facet variants),
  ``DOTA_Tooltip_item_*`` / ``DOTA_Tooltip_Ability_item_*``,
  ``DOTA_Tooltip_npc_dota_hero_*``, ``npc_dota_hero_*`` (names ``:n``,
  bios ``*_hype``, taglines ``*_npedesc1``).
Non-ASCII values are skipped (counted). Duplicate keys: last wins.
Duplicate hashes (FNV-1a 32 collision): last wins.

Icon paths come from explicit script fields (``image_inventory``,
``icon``, ``AbilityIcon``, ``MinimapIcon``; hero ``Model`` as a last
resort) plus the conventional panorama asset verified to exist in the VPK
tree (``panorama/images/items/<bare>_png.vtex_c``,
``panorama/images/spellicons/<ability>_png.vtex_c``,
``panorama/images/heroes/<hero>_png.vtex_c``). ``items_game.txt`` is
deliberately NOT parsed: it is keyed by cosmetic defindex with display
``name`` fields, so nothing in it maps to gameplay internal names.
Normalized form: lowercase, ``/`` separators, no ``s2r://``/``file://``
scheme. Only verified entries are emitted -- no fake entries.

CLI:
  python tools/gen/gen_localization.py [--vpk <dir-with-pak01_dir.vpk>]
                                    [--out <host-header>]
                                    [--loc-out <host-header>]
                                    [--sdk-out <sdk-header>]

Missing VPK / missing archives: warn to stderr and exit 0 without touching
either output, so `just regen` never breaks on machines without Dota
installed (SDK facades fall back to internal names and compile either way).
"""

from __future__ import annotations

import argparse
import os
import re
import struct
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

WANTED_LOCALIZATION = (
    "resource/localization/abilities_english.txt",
    "resource/localization/dota_english.txt",
)

WANTED_SCRIPTS = (
    "scripts/npc/items.txt",
    "scripts/npc/npc_abilities.txt",
    "scripts/npc/npc_heroes.txt",
)

HERO_FILE_PREFIX = "scripts/npc/heroes/npc_dota_hero_"

KEY_PREFIXES = (
    "DOTA_Tooltip_ability_",
    "DOTA_Tooltip_Ability_",
    "DOTA_Tooltip_item_",
    "DOTA_Tooltip_Ability_item_",
    "DOTA_Tooltip_npc_dota_hero_",
    "npc_dota_hero_",
)

# Spot-check tokens; reported, never fatal.
REQUIRED_TOKENS = (
    "DOTA_Tooltip_ability_lion_finger_of_death",
    "DOTA_Tooltip_Ability_item_blink",
    "npc_dota_hero_lina:n",
)

# (kind, internal, expected token string or icon substring); reported, never fatal.
REQUIRED_SDK_SPOTS = (
    ("Name", "item_blink", "DOTA_Tooltip_Ability_item_blink"),
    ("Description", "item_blink", "DOTA_Tooltip_ability_item_blink_Description"),
    ("Name", "lion_finger_of_death", "DOTA_Tooltip_ability_lion_finger_of_death"),
    (
        "Description",
        "lion_finger_of_death",
        "DOTA_Tooltip_ability_lion_finger_of_death_Description",
    ),
    ("Name", "lina_laguna_blade", "DOTA_Tooltip_ability_lina_laguna_blade"),
    ("Name", "npc_dota_hero_lina", "npc_dota_hero_lina:n"),
    ("Description", "npc_dota_hero_lina", "npc_dota_hero_lina_hype"),
    ("Icon", "item_blink", "panorama/images/items/blink_png.vtex_c"),
    ("Icon", "npc_dota_hero_lina", "panorama/images/heroes/npc_dota_hero_lina_png.vtex_c"),
    ("Icon", "lion_finger_of_death", "panorama/images/spellicons/lion_finger_of_death_png.vtex_c"),
)

KIND_NAME = 0
KIND_DESCRIPTION = 1
KIND_ICON = 2
KIND_BY_LABEL = {"Name": KIND_NAME, "Description": KIND_DESCRIPTION, "Icon": KIND_ICON}

ICON_FIELD_NAMES = frozenset(
    {"image_inventory", "icon", "abilityicon", "minimapicon", "itemicon"}
)


def fnv1a_32(text: str) -> int:
    h = 2166136261
    for b in text.encode("utf-8"):
        h ^= b
        h = (h * 16777619) & 0xFFFFFFFF
    return h


def _env_path(name: str) -> Path | None:
    raw = os.environ.get(name)
    if not raw:
        return None
    path = Path(raw).expanduser()
    return path if path.exists() else None


def _steam_library_roots() -> list[Path]:
    roots: list[Path] = []
    if os.name == "nt":
        try:
            import winreg

            with winreg.OpenKey(
                winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam"
            ) as key:
                steam_root = Path(winreg.QueryValueEx(key, "SteamPath")[0])
            roots.append(steam_root)
            library_file = steam_root / "steamapps" / "libraryfolders.vdf"
            if library_file.is_file():
                text = library_file.read_text(encoding="utf-8", errors="ignore")
                roots.extend(Path(m) for m in re.findall(r'"path"\s+"([^"]+)"', text))
        except OSError:
            pass
    return roots


def _vpk_candidates() -> tuple[Path, ...]:
    candidates: list[Path] = []
    env_dir = _env_path("FENTANYL_VPK_DIR")
    if env_dir:
        candidates.append(env_dir)
    for library in _steam_library_roots():
        candidates.append(
            library / "steamapps" / "common" / "dota 2 beta" / "game" / "dota"
        )
    return tuple(candidates)


def resolve_vpk_dir(explicit: Path | None) -> Path | None:
    if explicit is not None:
        if (explicit / "pak01_dir.vpk").exists():
            return explicit
        print(
            "WARN: --vpk %s has no pak01_dir.vpk; leaving existing headers untouched"
            % explicit,
            file=sys.stderr,
        )
        return None
    for c in _vpk_candidates():
        if (c / "pak01_dir.vpk").exists():
            return c
    return None


def _parse_kv_text(text: str) -> dict:
    tokens: list[str] = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c in " \t\r\n\ufeff":
            i += 1
        elif c == "/" and i + 1 < n and text[i + 1] == "/":
            nl = text.find("\n", i)
            i = n if nl == -1 else nl + 1
        elif c in "{}":
            tokens.append(c)
            i += 1
        elif c == '"':
            j = i + 1
            buf: list[str] = []
            while j < n:
                ch = text[j]
                if ch == "\\" and j + 1 < n:
                    buf.append(text[j + 1])
                    j += 2
                elif ch == '"':
                    j += 1
                    break
                else:
                    buf.append(ch)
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
    for tok in tokens:
        if tok == "{":
            d: dict = {}
            if key is not None:
                stack[-1][key] = d
                key = None
            stack.append(d)
        elif tok == "}":
            if len(stack) > 1:
                stack.pop()
            key = None
        else:
            if key is None:
                key = tok
            else:
                stack[-1][key] = tok
                key = None
    return stack[0]


def _collect_prefixed(node: object, out: dict[str, str]) -> None:
    if isinstance(node, dict):
        for k, v in node.items():
            if isinstance(v, dict):
                _collect_prefixed(v, out)
            elif isinstance(v, str) and isinstance(k, str):
                if k.startswith(KEY_PREFIXES):
                    out[k] = v  # last wins


def _wanted_vpk_file(full: str) -> bool:
    if full in WANTED_LOCALIZATION or full in WANTED_SCRIPTS:
        return True
    return full.startswith(HERO_FILE_PREFIX) and full.endswith(".txt")


def _read_vpk_texts(vpk_dir: Path) -> tuple[dict[str, str], set[str]]:
    """Read wanted texts; also return the full VPK file set for icon checks."""
    data = (vpk_dir / "pak01_dir.vpk").read_bytes()
    if len(data) < 12:
        return {}, set()
    sig, ver, tree_size = struct.unpack_from("<III", data, 0)
    if sig != 0x55AA1234:
        return {}, set()
    p = 12 + (16 if ver == 2 else 0)
    tree_end = min(len(data), p + tree_size)

    def read_str(pos: int) -> tuple[str, int]:
        end = data.index(b"\x00", pos)
        return data[pos:end].decode("utf-8", "ignore"), end + 1

    entries: dict[str, tuple[int, int, int, bytes]] = {}
    all_files: set[str] = set()
    while p < tree_end:
        ext, p = read_str(p)
        if not ext:
            break
        while p < tree_end:
            path, p = read_str(p)
            if not path:
                break
            while p < tree_end:
                name, p = read_str(p)
                if not name:
                    break
                _, preload, arch, off, length, _ = struct.unpack_from(
                    "<IHHIIH", data, p
                )
                p += 18
                pre = data[p : p + preload] if preload else b""
                p += preload
                full = "%s/%s.%s" % (path, name, ext)
                all_files.add(full)
                if _wanted_vpk_file(full):
                    entries[full] = (arch, off, length, pre)

    texts: dict[str, str] = {}
    for full, (arch, off, length, pre) in entries.items():
        blob = bytes(pre)
        if arch != 0x7FFF:
            arch_path = vpk_dir / ("pak01_%03d.vpk" % arch)
            if not arch_path.exists():
                print(
                    "WARN: archive %s missing, skipping %s"
                    % (arch_path.name, full),
                    file=sys.stderr,
                )
                continue
            with arch_path.open("rb") as af:
                af.seek(off)
                blob += af.read(length)
        texts[full] = blob.decode("utf-8", "ignore")
    for full in list(WANTED_LOCALIZATION) + list(WANTED_SCRIPTS):
        if full not in texts:
            print("WARN: %s not found in VPK tree" % full, file=sys.stderr)
    return texts, all_files


def _normalize_icon_path(value: str) -> str:
    v = value.strip().lower().replace("\\", "/")
    for scheme in ("s2r://", "file://"):
        if v.startswith(scheme):
            v = v[len(scheme):]
    return v.lstrip("/")


def _explicit_icon(entry: object, *, hero_fallback_model: bool) -> str | None:
    """First path-like explicit icon field in a script entry dict."""
    if not isinstance(entry, dict):
        return None
    model: str | None = None
    for k, v in entry.items():
        if not isinstance(v, str) or not isinstance(k, str):
            continue
        kl = k.lower()
        if kl in ICON_FIELD_NAMES and "/" in v:
            norm = _normalize_icon_path(v)
            if norm:
                return norm
        elif hero_fallback_model and kl == "model" and "/" in v:
            norm = _normalize_icon_path(v)
            if norm and model is None:
                model = norm
    return model


def _conventional_icon(category: str, internal: str) -> str | None:
    if category == "item":
        bare = internal[5:] if internal.startswith("item_") else internal
        return "panorama/images/items/%s_png.vtex_c" % bare
    if category == "ability":
        return "panorama/images/spellicons/%s_png.vtex_c" % internal
    if category == "hero":
        return "panorama/images/heroes/%s_png.vtex_c" % internal
    return None


def _name_candidates(category: str, internal: str) -> list[str]:
    if category == "item":
        cands = [
            "DOTA_Tooltip_Ability_%s" % internal,
            "DOTA_Tooltip_ability_%s" % internal,
        ]
        if internal.startswith("item_"):
            bare = internal[5:]
            cands.append("DOTA_Tooltip_item_%s" % bare)
            cands.append("DOTA_Tooltip_Ability_item_%s" % bare)
        return cands
    if category == "hero":
        bare = internal[len("npc_dota_hero_"):] if internal.startswith("npc_dota_hero_") else internal
        return [
            "%s:n" % internal,
            "%s__en:n" % internal,
            internal,
            "DOTA_Tooltip_npc_dota_hero_%s" % bare,
        ]
    return [
        "DOTA_Tooltip_ability_%s" % internal,
        "DOTA_Tooltip_Ability_%s" % internal,
    ]


def _desc_candidates(category: str, internal: str) -> list[str]:
    if category == "hero":
        return ["%s_hype" % internal, "%s_npedesc1" % internal]
    if category == "item" and internal.startswith("item_"):
        bare = internal[5:]
        return [
            "DOTA_Tooltip_ability_%s_Description" % internal,
            "DOTA_Tooltip_Ability_%s_Description" % internal,
            "DOTA_Tooltip_item_%s_Description" % bare,
        ]
    return [
        "DOTA_Tooltip_ability_%s_Description" % internal,
        "DOTA_Tooltip_Ability_%s_Description" % internal,
    ]


def _load_script_maps(texts: dict[str, str]) -> tuple[dict, dict, dict, dict]:
    """Parse script files once.

    Returns (items, abilities, hero_ability_defs, heroes):
      items: internal -> entry dict from scripts/npc/items.txt
      abilities: internal -> entry dict from scripts/npc/npc_abilities.txt
      hero_ability_defs: ability internal -> definition dict from hero files
      heroes: hero internal -> hero dict (hero files win over npc_heroes.txt)
    """
    items: dict = {}
    abilities: dict = {}
    hero_ability_defs: dict = {}
    heroes: dict = {}
    if WANTED_SCRIPTS[0] in texts:
        kv = _parse_kv_text(texts[WANTED_SCRIPTS[0]])
        got = kv.get("DOTAAbilities", {})
        if isinstance(got, dict):
            items = got
    if WANTED_SCRIPTS[1] in texts:
        kv = _parse_kv_text(texts[WANTED_SCRIPTS[1]])
        got = kv.get("DOTAAbilities", {})
        if isinstance(got, dict):
            abilities = got
    if WANTED_SCRIPTS[2] in texts:
        kv = _parse_kv_text(texts[WANTED_SCRIPTS[2]])
        got = kv.get("DOTAHeroes", {})
        if isinstance(got, dict):
            heroes = {k: v for k, v in got.items() if isinstance(k, str)}
    hero_files = 0
    for full, text in texts.items():
        if not full.startswith(HERO_FILE_PREFIX):
            continue
        hero_files += 1
        kv = _parse_kv_text(text)
        got = kv.get("DOTAHeroes", {})
        if not isinstance(got, dict):
            continue
        for hero_key, hero_val in got.items():
            if not isinstance(hero_key, str) or hero_key.startswith("#"):
                continue
            if isinstance(hero_val, dict):
                heroes.setdefault(hero_key, hero_val)
                defs = hero_val.get("AbilityDefinitions")
                if isinstance(defs, dict):
                    for ab_key, ab_val in defs.items():
                        if isinstance(ab_key, str) and ab_key:
                            hero_ability_defs.setdefault(ab_key, ab_val)
    return items, abilities, hero_ability_defs, heroes, hero_files


def _collect_internals(maps: tuple) -> dict[str, str]:
    """internal name -> category ('item' | 'ability' | 'hero')."""
    items, abilities, hero_ability_defs, heroes, _ = maps
    internals: dict[str, str] = {}
    for key in items:
        if isinstance(key, str):
            internals.setdefault(
                key, "item" if key.startswith("item_") else "ability"
            )
    for key in abilities:
        if isinstance(key, str):
            internals.setdefault(key, "ability")
    for key in heroes:
        if isinstance(key, str) and not key.startswith("#"):
            internals.setdefault(key, "hero")
    for key in hero_ability_defs:
        if isinstance(key, str) and key:
            internals.setdefault(key, "ability")
    return internals


def _lookup_entry_dict(
    maps: tuple, category: str, internal: str
) -> object | None:
    items, abilities, hero_ability_defs, heroes, _ = maps
    if category == "item":
        hit = items.get(internal)
        if hit is not None:
            return hit
    if category == "ability":
        hit = abilities.get(internal)
        if hit is not None:
            return hit
        if internal in hero_ability_defs:
            return hero_ability_defs[internal]
    if category == "hero":
        if internal in heroes:
            return heroes[internal]
    return None


def _cpp_escape(value: str) -> str:
    out: list[str] = []
    for ch in value:
        o = ord(ch)
        if ch == "\\":
            out.append("\\\\")
        elif ch == '"':
            out.append('\\"')
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\r":
            out.append("\\r")
        elif ch == "\t":
            out.append("\\t")
        elif 0x20 <= o <= 0x7E:
            out.append(ch)
        else:
            out.append("\\x%02x" % o)
    return "".join(out)


def _render_host_header(
    by_hash: dict[int, tuple[str, str]],
    icons: dict[int, str],
) -> str:
    lines: list[str] = []
    lines.append("// Auto-generated by tools/gen/gen_localization.py. Do not edit.")
    lines.append("// Offline display-name table parsed from the Dota 2 VPK")
    lines.append("// (resource/localization/{abilities,dota}_english.txt), plus a")
    lines.append("// host-only icon-path table (scripts + verified panorama assets).")
    lines.append("// Host-only; not part of the plugin ABI.")
    lines.append("#pragma once")
    lines.append("")
    lines.append("#include <array>")
    lines.append("#include <cstdint>")
    lines.append("#include <string_view>")
    lines.append("")
    lines.append("namespace host::loc {")
    lines.append("")
    lines.append("struct Entry {")
    lines.append("    uint32_t hash;")
    lines.append("    const char* text;")
    lines.append("};")
    lines.append("")
    lines.append("inline constexpr std::array<Entry, %d> kEntries = {" % len(by_hash))
    if by_hash:
        lines.append("{")
        for h in sorted(by_hash):
            _, text = by_hash[h]
            lines.append('    {0x%08xu, "%s"},' % (h, _cpp_escape(text)))
        lines.append("}};")
    else:
        lines[-1] += "};"
    lines.append("")
    lines.append("constexpr std::string_view Find(uint32_t hash) noexcept {")
    lines.append("    size_t lo = 0;")
    lines.append("    size_t hi = kEntries.size();")
    lines.append("    while (lo < hi) {")
    lines.append("        const size_t mid = lo + (hi - lo) / 2;")
    lines.append("        if (kEntries[mid].hash < hash) {")
    lines.append("            lo = mid + 1;")
    lines.append("        } else if (hash < kEntries[mid].hash) {")
    lines.append("            hi = mid;")
    lines.append("        } else {")
    lines.append("            return std::string_view{kEntries[mid].text};")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return {};")
    lines.append("}")
    lines.append("")
    lines.append("struct IconEntry {")
    lines.append("    uint32_t hash;  // FNV-1a 32 of the normalized icon path")
    lines.append("    const char* path;")
    lines.append("};")
    lines.append("")
    lines.append(
        "inline constexpr std::array<IconEntry, %d> kIconEntries = {" % len(icons)
    )
    if icons:
        lines.append("{")
        for h in sorted(icons):
            lines.append('    {0x%08xu, "%s"},' % (h, _cpp_escape(icons[h])))
        lines.append("}};")
    else:
        lines[-1] += "};"
    lines.append("")
    lines.append("constexpr std::string_view FindIcon(uint32_t icon_hash) noexcept {")
    lines.append("    size_t lo = 0;")
    lines.append("    size_t hi = kIconEntries.size();")
    lines.append("    while (lo < hi) {")
    lines.append("        const size_t mid = lo + (hi - lo) / 2;")
    lines.append("        if (kIconEntries[mid].hash < icon_hash) {")
    lines.append("            lo = mid + 1;")
    lines.append("        } else if (icon_hash < kIconEntries[mid].hash) {")
    lines.append("            hi = mid;")
    lines.append("        } else {")
    lines.append("            return std::string_view{kIconEntries[mid].path};")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return {};")
    lines.append("}")
    lines.append("")
    lines.append("}  // namespace host::loc")
    lines.append("")
    return "\n".join(lines)


def _render_sdk_header(entries: list[tuple[int, int, int]]) -> str:
    # entries: (token_or_icon_hash, internal_hash, kind), sorted by (kind, internal).
    lines: list[str] = []
    lines.append("// Auto-generated by tools/gen/gen_localization.py. Do not edit.")
    lines.append("// Token index into the host localization table (host::loc::Find)")
    lines.append("// plus icon-path hashes resolved host-side via host::loc::FindIcon.")
    lines.append("// SDK side only ever handles hashes; icon paths stay host-only.")
    lines.append("// CRT-free: <array>/<cstdint> only beside domain_ids.")
    lines.append("#pragma once")
    lines.append("")
    lines.append("#include <array>")
    lines.append("#include <cstdint>")
    lines.append("")
    lines.append('#include "dota/generated/domain_ids.gen.hpp"')
    lines.append("")
    lines.append("namespace dota::loc {")
    lines.append("")
    lines.append("// FNV-1a 32 of the full localization token string, e.g.")
    lines.append('// Hash("DOTA_Tooltip_Ability_item_blink"). 0 = no entry.')
    lines.append("using TokenId = uint32_t;")
    lines.append("")
    lines.append("enum class Kind : uint8_t {")
    lines.append("    Name = 0,")
    lines.append("    Description = 1,")
    lines.append("    Icon = 2,")
    lines.append("};")
    lines.append("")
    lines.append("struct Entry {")
    lines.append("    TokenId token;  // loc token hash (Name/Description)")
    lines.append("                    // or icon-path hash (Icon)")
    lines.append("    uint32_t internal_hash;  // Hash(\"item_blink\") etc.")
    lines.append("    uint8_t kind;")
    lines.append("};")
    lines.append("")
    lines.append(
        "inline constexpr std::array<Entry, %d> kEntries = {" % len(entries)
    )
    if entries:
        lines.append("{")
        for tok, internal, kind in entries:
            lines.append(
                "    {0x%08xu, 0x%08xu, %du}," % (tok, internal, kind)
            )
        lines.append("}};")
    else:
        lines[-1] += "};"
    lines.append("")
    lines.append("constexpr TokenId FindByKind(Kind kind, uint32_t internal_hash) noexcept {")
    lines.append("    const uint64_t want = (static_cast<uint64_t>(kind) << 32u) |")
    lines.append("                            static_cast<uint64_t>(internal_hash);")
    lines.append("    size_t lo = 0;")
    lines.append("    size_t hi = kEntries.size();")
    lines.append("    while (lo < hi) {")
    lines.append("        const size_t mid = lo + (hi - lo) / 2;")
    lines.append("        const uint64_t cur =")
    lines.append("            (static_cast<uint64_t>(kEntries[mid].kind) << 32u) |")
    lines.append("            static_cast<uint64_t>(kEntries[mid].internal_hash);")
    lines.append("        if (cur < want) {")
    lines.append("            lo = mid + 1;")
    lines.append("        } else if (want < cur) {")
    lines.append("            hi = mid;")
    lines.append("        } else {")
    lines.append("            return kEntries[mid].token;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return 0u;")
    lines.append("}")
    lines.append("")
    lines.append("constexpr uint32_t IconPathHash(ItemId id) noexcept {")
    lines.append("    return FindByKind(Kind::Icon, static_cast<uint32_t>(id));")
    lines.append("}")
    lines.append("")
    lines.append("constexpr uint32_t IconPathHash(HeroId id) noexcept {")
    lines.append("    return FindByKind(Kind::Icon, static_cast<uint32_t>(id));")
    lines.append("}")
    lines.append("")
    lines.append("constexpr uint32_t IconPathHash(AbilityId id) noexcept {")
    lines.append("    return FindByKind(Kind::Icon, static_cast<uint32_t>(id));")
    lines.append("}")
    lines.append("")
    lines.append("}  // namespace dota::loc")
    lines.append("")
    return "\n".join(lines)


def main() -> int:
    ap = argparse.ArgumentParser(description="Generate host/SDK localization headers from VPK")
    ap.add_argument("--vpk", default="", help="dir containing pak01_dir.vpk")
    ap.add_argument(
        "--out",
        default="",
        help="legacy host output header path "
        "(default host/include/generated/localization.gen.hpp)",
    )
    ap.add_argument(
        "--loc-out",
        default="",
        help="host output header path "
        "(default host/include/generated/localization.gen.hpp)",
    )
    ap.add_argument(
        "--sdk-out",
        default="",
        help="SDK token output header path "
        "(default sdk/include/dota/generated/loc_tokens.gen.hpp)",
    )
    args = ap.parse_args()

    loc_out = (
        Path(args.loc_out or args.out)
        if (args.loc_out or args.out)
        else (REPO_ROOT / "host" / "include" / "generated" / "localization.gen.hpp")
    )
    sdk_out = (
        Path(args.sdk_out)
        if args.sdk_out
        else (REPO_ROOT / "sdk" / "include" / "dota" / "generated" / "loc_tokens.gen.hpp")
    )

    explicit = Path(args.vpk).expanduser() if args.vpk else None
    vpk_dir = resolve_vpk_dir(explicit)
    if vpk_dir is None:
        if not args.vpk:
            print(
                "WARN: pak01_dir.vpk not found (--vpk, $FENTANYL_VPK_DIR, Steam); "
                "leaving existing headers untouched",
                file=sys.stderr,
            )
        return 0

    texts, all_files = _read_vpk_texts(vpk_dir)
    if not texts:
        print("WARN: no VPK files readable; outputs untouched", file=sys.stderr)
        return 0

    loc_texts = {
        full: texts[full] for full in WANTED_LOCALIZATION if full in texts
    }
    if not loc_texts:
        print("WARN: no localization files readable; outputs untouched", file=sys.stderr)
        return 0

    collected: dict[str, str] = {}
    for full in WANTED_LOCALIZATION:
        if full in texts:
            before = len(collected)
            _collect_prefixed(_parse_kv_text(texts[full]), collected)
            print("%s: chars=%d keys+=%d" % (full, len(texts[full]), len(collected) - before))

    skipped_non_ascii = 0
    skipped_empty = 0
    by_hash: dict[int, tuple[str, str]] = {}
    collisions = 0
    for key, value in collected.items():
        if not value:
            skipped_empty += 1
            continue
        if any(ord(c) >= 128 for c in value):
            skipped_non_ascii += 1
            continue
        h = fnv1a_32(key)
        if h in by_hash and by_hash[h][0] != key:
            collisions += 1
        by_hash[h] = (key, value)  # last wins

    maps = _load_script_maps(texts)
    _, _, _, _, hero_files = maps
    internals = _collect_internals(maps)

    by_icon: dict[int, str] = {}
    icon_sources = {"explicit": 0, "conventional": 0, "model_fallback": 0}
    sdk_entries: list[tuple[int, int, int]] = []
    sdk_missing_name = 0
    sdk_missing_desc = 0
    sdk_missing_icon = 0
    for internal in sorted(internals):
        category = internals[internal]
        internal_hash = fnv1a_32(internal)
        for cand in _name_candidates(category, internal):
            h = fnv1a_32(cand)
            if h in by_hash:
                sdk_entries.append((h, internal_hash, KIND_NAME))
                break
        else:
            sdk_missing_name += 1
        for cand in _desc_candidates(category, internal):
            h = fnv1a_32(cand)
            if h in by_hash:
                sdk_entries.append((h, internal_hash, KIND_DESCRIPTION))
                break
        else:
            sdk_missing_desc += 1
        entry_dict = _lookup_entry_dict(maps, category, internal)
        explicit = _explicit_icon(
            entry_dict, hero_fallback_model=(category == "hero")
        )
        icon_path: str | None = None
        if explicit is not None and not explicit.endswith(".vmdl"):
            icon_sources["explicit"] += 1
            icon_path = explicit
        else:
            conventional = _conventional_icon(category, internal)
            if conventional is not None and conventional in all_files:
                icon_sources["conventional"] += 1
                icon_path = conventional
            elif explicit is not None:
                icon_sources["model_fallback"] += 1
                icon_path = explicit
        if icon_path is None:
            sdk_missing_icon += 1
            continue
        icon_hash = fnv1a_32(icon_path)
        if icon_hash == 0:
            sdk_missing_icon += 1
            continue
        if icon_hash in by_icon and by_icon[icon_hash] != icon_path:
            print(
                "WARN: icon hash collision 0x%08x: %r vs %r"
                % (icon_hash, by_icon[icon_hash], icon_path),
                file=sys.stderr,
            )
            continue
        by_icon[icon_hash] = icon_path
        sdk_entries.append((icon_hash, internal_hash, KIND_ICON))

    sdk_entries.sort(key=lambda e: ((e[2] << 32) | e[1]))
    assert all(tok != 0 for tok, _, _ in sdk_entries), "zero token hash emitted"

    loc_out.parent.mkdir(parents=True, exist_ok=True)
    loc_out.write_text(_render_host_header(by_hash, by_icon), encoding="utf-8", newline="\n")
    sdk_out.parent.mkdir(parents=True, exist_ok=True)
    sdk_out.write_text(_render_sdk_header(sdk_entries), encoding="utf-8", newline="\n")

    print("vpk=%s" % vpk_dir)
    print("hero_files=%d internals=%d" % (hero_files, len(internals)))
    print(
        "collected=%d skipped_non_ascii=%d skipped_empty=%d hash_collisions=%d entries=%d"
        % (len(collected), skipped_non_ascii, skipped_empty, collisions, len(by_hash))
    )
    print(
        "icons=%d (explicit=%d conventional=%d model_fallback=%d)"
        % (
            len(by_icon),
            icon_sources["explicit"],
            icon_sources["conventional"],
            icon_sources["model_fallback"],
        )
    )
    print(
        "sdk_entries=%d missing_name=%d missing_desc=%d missing_icon=%d"
        % (len(sdk_entries), sdk_missing_name, sdk_missing_desc, sdk_missing_icon)
    )
    by_token = {(internal, kind): tok for tok, internal, kind in sdk_entries}
    for label, internal, expected in REQUIRED_SDK_SPOTS:
        kind = KIND_BY_LABEL[label]
        if label == "Icon":
            got = by_token.get((fnv1a_32(internal), kind))
            if got is None:
                print("spot %-11s %-28s present=False" % (label, internal))
                continue
            print(
                "spot %-11s %-28s present=%s"
                % (label, internal, expected in by_icon.get(got, ""))
            )
        else:
            print(
                "spot %-11s %-28s hash=0x%08x present=%s"
                % (
                    label,
                    internal,
                    fnv1a_32(expected),
                    by_token.get((fnv1a_32(internal), kind)) == fnv1a_32(expected),
                )
            )
    for tok in REQUIRED_TOKENS:
        print(
            "token %-55s hash=0x%08x present=%s"
            % (tok, fnv1a_32(tok), fnv1a_32(tok) in by_hash)
        )
    print("wrote %s (%d bytes)" % (loc_out, loc_out.stat().st_size))
    print("wrote %s (%d bytes)" % (sdk_out, sdk_out.stat().st_size))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())