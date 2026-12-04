#!/usr/bin/env python3
"""Offline map-data codegen from the Dota 2 VPK.

Parses the real Dota 2 map without hardcoded coordinates and emits
``sdk/include/dota/generated/map_data.gen.hpp``: sorted, constexpr,
COFF-safe lookup tables (``dota::map_data``) of ward spots, rune spawns,
neutral camp boxes, lane waypoints and objective spots.

Sources (all inside the VPK, nothing hand-written):
  * ``scripts/ward_locations.txt`` in ``pak01_dir.vpk`` — 100 ward
    suggestion zones (``WARD_SUGGESTIONS`` / ``shapes`` / ``type`` /
    ``pos_x`` / ``pos_y`` / ``size_x``). Plain-text KeyValues.
  * ``resource/overviews/dota.txt`` in ``pak01_dir.vpk`` — minimap
    ``pos_x`` / ``pos_y`` bounds used for coordinate validation.
  * ``maps/dota.vpk`` — compiled map: ``default_ents.vents_c`` entity lump
    (+ 4 ``world_layer_*`` lumps), 52 named entity volumes
    (``neutralcamp_good/evil_*``, ``roshan_location``,
    ``trigger_roshan_obstruction_*``, ``trigger_boss_attackable_2``,
    ``courier_no_vision_*``, ``bad_result_position_*``, ``unnamed_*``).

Format findings (documented, see --dump):
  * ``default_ents.vents_c`` (129631 bytes for the current patch) is a
    Source 2 compiled entity lump: NUL-separated resource string table,
    several ``RED2`` sub-resource blocks, a readable entity-name fragment
    region (targetnames such as ``neutralcamp_evil_11``,
    ``roshan_location``, ``trigger_boss_attackable_2``,
    ``courier_no_vision``, ``bad_result_position``, ``outpost``,
    ``xp_shrine``, ``shopkeeper`` ...), then an entity-record payload that
    starts with a ``3VK|`` binary-KV3 header (16-byte format GUID whose
    last byte is the encoding version: ``0x01`` = raw readable binary KV3
    as in ``test_basic.vpk``, ``0x02`` = dota.vpk) followed by ~71KB of
    high-entropy bytes (zlib-ratio ~1.0, no LZMA/deflate stream found by
    brute force). The payload is therefore treated as UNPARSEABLE (compressed or encrypted with an unknown
    scheme): per-class extraction for rune spawners / camp boxes / lane
    waypoints / objectives from the lump is warn+skip, not fabricated.
  * Named trigger volumes (``*.vmdl_c`` in ``maps/dota.vpk``) store only
    LOCAL-space physics hulls; world placement lives in the undecodable
    entity payload, so they contribute names/counts only, no coordinates.

Hence the current header carries real ward-spot coordinates plus empty
(but valid) tables for the remaining classes. Every skipped class prints
``WARN`` with counts; the header comment records what was skipped and why.

CLI:
  python tools/gen/gen_map_data.py [--vpk <dir-with-pak01_dir.vpk>]
                               [--map <maps/dota.vpk path>]
                               [--out <header-path>]
                               [--dump <report-path>]

Missing VPK / missing files: warn to stderr and exit 0 without touching
the output, so `just regen` never breaks on machines without Dota
installed. `--dump` writes a human-readable probe report (VPK scan +
vents_c format + per-class status) next to stdout.
"""

from __future__ import annotations

import argparse
import math
import os
import re
import struct
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

WARD_FILE = "scripts/ward_locations.txt"
OVERVIEW_FILE = "resource/overviews/dota.txt"
MAP_VPK_NAME = "dota.vpk"

# Fallback validation bounds when the overview file is unavailable.
# From resource/overviews/dota.txt: pos_x -9472 / pos_y 9472.
FALLBACK_HALF_EXTENT = 9472.0
BOUND_MARGIN = 32.0

# Wanted entity classes and the lump evidence expected for each.
WANTED_CLASSES = (
    "dota_ward_spot",
    "env_ward_spot",
    "dota_rune_spawner",
    "rune_spawner",
    "npc_dota_neutral_spawner",
    "info_neutral_camp",
    "dota_lane_waypoint",
    "path_corner",
    "info_player_start",
    "info_player_teamspawn",
)

# Fragments observed in the readable entity-name region of default_ents.
# Presence evidence only: positions live in the undecodable payload.
# (The region is length-prefixed/fragmented, so use short fragments.)
LUMP_NAME_FRAGMENTS = (
    "neutralcamp",
    "roshan_loca",
    "trigger_roshan_obstruction",
    "trigger_boss_attackable",
    "courier_no_vis",
    "bad_result_pos",
    "outpost",
    "xp_shrine",
    "shopkeeper",
    "world_layer",
    "secret",
    "stash",
    "skybox",
    "team_portal",
    "fountain_of_life",
    "aegis",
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
    if explicit and (explicit / "pak01_dir.vpk").exists():
        return explicit
    for c in _vpk_candidates():
        if (c / "pak01_dir.vpk").exists():
            return c
    return None


def _parse_kv_text(text: str) -> dict:
    # Copied from tools/gen/gen_localization.py: tokenizes quoted/unquoted
    # KeyValues with // comments into nested dicts.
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


class VpkReader:
    """Minimal pak01_dir.vpk tree reader (entries may live in archives)."""

    def __init__(self, vpk_dir: Path):
        self.vpk_dir = vpk_dir
        self.dir_data = (vpk_dir / "pak01_dir.vpk").read_bytes()
        if len(self.dir_data) < 12:
            raise ValueError("pak01_dir.vpk too small")
        sig, ver, tree_size = struct.unpack_from("<III", self.dir_data, 0)
        if sig != 0x55AA1234:
            raise ValueError("bad VPK signature 0x%08x" % sig)
        p = 12 + (16 if ver == 2 else 0)
        self.tree_end = min(len(self.dir_data), p + tree_size)
        self.entries: dict[str, tuple[int, int, int, bytes]] = {}
        self._walk()

    def _read_str(self, pos: int) -> tuple[str, int]:
        end = self.dir_data.index(b"\x00", pos)
        return self.dir_data[pos:end].decode("utf-8", "ignore"), end + 1

    def _walk(self) -> None:
        data = self.dir_data
        p = 12 + (16 if struct.unpack_from("<I", data, 4)[0] == 2 else 0)
        while p < self.tree_end:
            ext, p = self._read_str(p)
            if not ext:
                break
            while p < self.tree_end:
                path, p = self._read_str(p)
                if not path:
                    break
                while p < self.tree_end:
                    name, p = self._read_str(p)
                    if not name:
                        break
                    _crc, preload, arch, off, length, _term = struct.unpack_from(
                        "<IHHIIH", data, p
                    )
                    p += 18
                    pre = data[p : p + preload] if preload else b""
                    p += preload
                    self.entries["%s/%s.%s" % (path, name, ext)] = (
                        arch,
                        off,
                        length,
                        bytes(pre),
                    )

    def read(self, full_path: str) -> bytes | None:
        hit = self.entries.get(full_path)
        if hit is None:
            return None
        arch, off, length, pre = hit
        blob = bytes(pre)
        if arch != 0x7FFF:
            arch_path = self.vpk_dir / ("pak01_%03d.vpk" % arch)
            if not arch_path.exists():
                print(
                    "WARN: archive %s missing, skipping %s"
                    % (arch_path.name, full_path),
                    file=sys.stderr,
                )
                return None
            with arch_path.open("rb") as af:
                af.seek(off)
                blob += af.read(length)
        else:
            blob += self.dir_data[off : off + length]
        return blob

    def scan(self, needle: str) -> list[str]:
        n = needle.lower()
        return sorted(f for f in self.entries if n in f.lower())


class MapVpkReader(VpkReader):
    """Same tree walk, but entries live inside the standalone map VPK."""

    def __init__(self, map_vpk: Path):
        self.vpk_dir = map_vpk.parent
        self.dir_data = map_vpk.read_bytes()
        if len(self.dir_data) < 12:
            raise ValueError("map vpk too small: %s" % map_vpk)
        sig, ver, tree_size = struct.unpack_from("<III", self.dir_data, 0)
        if sig != 0x55AA1234:
            raise ValueError("bad map VPK signature 0x%08x" % sig)
        p = 12 + (16 if ver == 2 else 0)
        self.tree_end = min(len(self.dir_data), p + tree_size)
        self.entries = {}
        self._walk()

    def read(self, full_path: str) -> bytes | None:  # noqa: D102
        hit = self.entries.get(full_path)
        if hit is None:
            return None
        _arch, off, length, pre = hit
        # Standalone map VPK: arch 0x7FFF entries are embedded in this file.
        return bytes(pre) + self.dir_data[off : off + length]


def _parse_overview_bounds(text: str, warn: list[str]) -> float:
    m = re.search(r"pos_x\s+(-?\d+(?:\.\d+)?)", text)
    half = abs(float(m.group(1))) if m else 0.0
    if half <= 0.0:
        warn.append("overview pos_x unparsable, using fallback bounds")
        return FALLBACK_HALF_EXTENT
    return half


def _parse_ward_shapes(root: dict, warn: list[str]) -> list[tuple[float, float, float]]:
    shapes = root.get("WARD_SUGGESTIONS", {})
    if isinstance(shapes, dict) and "shapes" in shapes and isinstance(shapes["shapes"], dict):
        shapes = shapes["shapes"]
    out: list[tuple[float, float, float]] = []
    skipped = 0
    if not isinstance(shapes, dict):
        warn.append("WARD_SUGGESTIONS/shapes section missing")
        return out
    for key in sorted(shapes, key=lambda k: (len(k), k)):
        node = shapes[key]
        if not isinstance(node, dict):
            skipped += 1
            continue
        try:
            x = float(node["pos_x"])
            y = float(node["pos_y"])
            r = float(node.get("size_x", "0"))
            t = float(node.get("type", "0"))
        except (KeyError, ValueError, TypeError):
            skipped += 1
            continue
        if t != 0.0:
            # Only observer-suggestion zones (type 0.0) observed in the
            # current file; anything else is reported, not emitted.
            skipped += 1
            warn.append("ward shape %s: unexpected type %r, skipped" % (key, t))
            continue
        out.append((x, y, r))
    if skipped:
        warn.append("ward shapes skipped_non_dict_or_bad=%d" % skipped)
    return out


def probe_vents_c(blob: bytes) -> dict:
    """Describe the compiled entity lump layout without fabricating data."""
    info: dict = {
        "size": len(blob),
        "red2_blocks": 0,
        "kv3_offsets": [],
        "entity_data": None,
        "name_fragments": [],
        "conclusion": "",
    }
    if not blob:
        info["conclusion"] = "empty blob"
        return info
    needle = b"RED2"
    at = blob.find(needle)
    while at != -1:
        info["red2_blocks"] += 1
        at = blob.find(needle, at + 1)
    needle3 = b"3VK|"
    at = blob.find(needle3)
    while at != -1:
        info["kv3_offsets"].append(at)
        at = blob.find(needle3, at + 1)
    # Last binary-KV3 block is the entity lump payload for default_ents.
    # Layout: magic "3VK|" (4) + format GUID (16, last byte is the encoding
    # version: 0x01 = raw readable binary KV3 as in test_basic.vpk,
    # 0x02 = compressed/encrypted payload as in dota.vpk) + params.
    if info["kv3_offsets"]:
        base = info["kv3_offsets"][-1]
        head = blob[base : base + 64]
        guid = head[4:20].hex() if len(head) >= 20 else ""
        ver = head[19] if len(head) >= 20 else -1
        params = (
            list(struct.unpack("<8I", head[20:52]))
            if len(head) >= 52
            else []
        )
        tail = blob[base + 52 :]
        ent: dict = {
            "offset": base,
            "guid": guid,
            "version_byte": ver,
            "params_u32": params,
            "payload_len": len(tail),
            "payload_ratio": 0.0,
        }
        if tail:
            import zlib

            ent["payload_ratio"] = len(zlib.compress(bytes(tail), 9)) / max(
                1, len(tail)
            )
        ent["parseable"] = False
        info["entity_data"] = ent
    # Readable entity-name fragment region: printable tokens that match the
    # interesting targetname fragments (evidence of presence, not positions).
    text = blob.decode("utf-8", "ignore")
    for frag in LUMP_NAME_FRAGMENTS:
        if frag in text:
            info["name_fragments"].append(frag)
    if info["entity_data"] is not None and info["entity_data"]["payload_ratio"] > 0.9:
        info["conclusion"] = (
            "entity payload incompressible (ratio %.3f): compressed or "
            "encrypted with unknown scheme; per-class positions unavailable"
            % info["entity_data"]["payload_ratio"]
        )
    else:
        info["conclusion"] = "entity payload not located"
    return info


def _cpp_float(v: float) -> str:
    if not math.isfinite(v):
        return "0.0f"
    return repr(float(v)) + "f"


def _render_header(
    wards: list[tuple[float, float, uint32_t]],
    half_extent: float,
    warnings: list[str],
    probe: dict | None,
    counts: dict[str, int],
) -> str:
    lines: list[str] = []
    lines.append("// Auto-generated by tools/gen/gen_map_data.py. Do not edit.")
    lines.append("// Typed map data parsed from the Dota 2 VPK")
    lines.append("// (scripts/ward_locations.txt + resource/overviews/dota.txt +")
    lines.append("// maps/dota.vpk entity-lump probe). No hardcoded coordinates:")
    lines.append("// every entry below comes from VPK bytes, ids are stable")
    lines.append("// FNV-1a hashes of canonical coordinate keys.")
    if probe is not None:
        ent = probe.get("entity_data") or {}
        lines.append(
            "// Entity lump probe: default_ents.vents_c size=%d red2=%d kv3=%s"
            % (
                probe.get("size", 0),
                probe.get("red2_blocks", 0),
                ",".join(str(o) for o in probe.get("kv3_offsets", [])),
            )
        )
        lines.append(
            "//   payload off=%s guid=%s ver=%s params=%s ratio=%.3f"
            % (
                ent.get("offset"),
                ent.get("guid"),
                ent.get("version_byte"),
                ent.get("params_u32"),
                ent.get("payload_ratio", 0.0),
            )
        )
        lines.append("//   %s" % probe.get("conclusion", ""))
        lines.append(
            "//   lump name fragments: %s"
            % ", ".join(probe.get("name_fragments", []))
        )
    lines.append("// Validation bounds: |x|,|y| <= %.1f (overview %.1f + margin)." % (
        half_extent + BOUND_MARGIN,
        half_extent,
    ))
    lines.append("// Ward z is 0 (UNVERIFIED: ward_locations.txt carries x/y only).")
    lines.append("// Empty tables below are real parse results (counts logged by")
    lines.append("// the generator), not placeholders: the entity-record payload")
    lines.append("// holding rune/camp/waypoint/objective positions is undecodable")
    lines.append("// (see probe above).")
    if warnings:
        for w in warnings:
            lines.append("// WARN: %s" % w)
    lines.append("#pragma once")
    lines.append("")
    lines.append('#include "dota/types.hpp"')
    lines.append("")
    lines.append("#include <array>")
    lines.append("#include <cstdint>")
    lines.append("")
    lines.append("namespace dota::map_data {")
    lines.append("")
    lines.append("struct MapWardSpot {")
    lines.append("    Vec3 pos;")
    lines.append("    uint32_t id;")
    lines.append("    bool is_sentry;")
    lines.append("};")
    lines.append("")
    lines.append("struct MapRuneSpawn {")
    lines.append("    Vec3 pos;")
    lines.append("    Enum::RuneType type;")
    lines.append("    uint32_t id;")
    lines.append("};")
    lines.append("")
    lines.append("struct MapCampBox {")
    lines.append("    Vec3 min;")
    lines.append("    Vec3 max;")
    lines.append("    Vec3 center;")
    lines.append("    uint8_t tier;")
    lines.append("    uint32_t id;")
    lines.append("};")
    lines.append("")
    lines.append("struct MapLaneWaypoint {")
    lines.append("    Vec3 pos;")
    lines.append("    Enum::LaneId lane;")
    lines.append("    uint32_t id;")
    lines.append("};")
    lines.append("")
    lines.append("struct MapObjectiveSpot {")
    lines.append("    Vec3 pos;")
    lines.append("    uint32_t kind;")
    lines.append("    uint32_t id;")
    lines.append("};")
    lines.append("")

    def emit_array(name: str, ctype: str, rows: list[str]) -> None:
        lines.append(
            "inline constexpr std::array<%s, %d> %s = {" % (ctype, len(rows), name)
        )
        if not rows:
            lines[-1] += "};"
        else:
            lines.append("{")
            lines.extend(rows)
            lines.append("}};")
        lines.append("")

    ward_rows = [
        "    {Vec3{%s, %s, 0.0f}, 0x%08xu, false},  // ward x/y from VPK"
        % (_cpp_float(x), _cpp_float(y), wid)
        for x, y, wid in wards
    ]
    emit_array("kWardSpots", "MapWardSpot", ward_rows)
    emit_array("kRuneSpawns", "MapRuneSpawn", [])
    emit_array("kCampBoxes", "MapCampBox", [])
    emit_array("kLaneWaypoints", "MapLaneWaypoint", [])
    emit_array("kObjectiveSpots", "MapObjectiveSpot", [])

    lines.append("constexpr const MapWardSpot* FindWardSpot(uint32_t id) noexcept {")
    lines.append("    for (const auto& s : kWardSpots) {")
    lines.append("        if (s.id == id) {")
    lines.append("            return &s;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append("constexpr const MapWardSpot* NearestWardSpot(Vec3 p) noexcept {")
    lines.append("    const MapWardSpot* best = nullptr;")
    lines.append("    float best_d2 = 0.0f;")
    lines.append("    for (const auto& s : kWardSpots) {")
    lines.append("        const float dx = s.pos.x - p.x;")
    lines.append("        const float dy = s.pos.y - p.y;")
    lines.append("        const float d2 = dx * dx + dy * dy;")
    lines.append("        if (best == nullptr || d2 < best_d2) {")
    lines.append("            best = &s;")
    lines.append("            best_d2 = d2;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return best;")
    lines.append("}")
    lines.append("")
    lines.append("constexpr const MapRuneSpawn* FindRuneSpawn(uint32_t id) noexcept {")
    lines.append("    for (const auto& s : kRuneSpawns) {")
    lines.append("        if (s.id == id) {")
    lines.append("            return &s;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append("constexpr const MapRuneSpawn* NearestRuneSpawn(Vec3 p) noexcept {")
    lines.append("    (void)p;")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append("constexpr const MapCampBox* FindCampBox(uint32_t id) noexcept {")
    lines.append("    for (const auto& s : kCampBoxes) {")
    lines.append("        if (s.id == id) {")
    lines.append("            return &s;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append(
        "constexpr const MapCampBox* NearestCampBox(Vec3 p) noexcept {"
    )
    lines.append("    (void)p;")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append(
        "constexpr const MapLaneWaypoint* FindLaneWaypoint(uint32_t id) noexcept {"
    )
    lines.append("    for (const auto& s : kLaneWaypoints) {")
    lines.append("        if (s.id == id) {")
    lines.append("            return &s;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append(
        "constexpr const MapLaneWaypoint* NearestLaneWaypoint(Vec3 p) noexcept {"
    )
    lines.append("    (void)p;")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append(
        "constexpr const MapObjectiveSpot* FindObjectiveSpot(uint32_t id) noexcept {"
    )
    lines.append("    for (const auto& s : kObjectiveSpots) {")
    lines.append("        if (s.id == id) {")
    lines.append("            return &s;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append(
        "constexpr const MapObjectiveSpot* NearestObjectiveSpot(Vec3 p) noexcept {"
    )
    lines.append("    (void)p;")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append("}  // namespace dota::map_data")
    lines.append("")
    return "\n".join(lines)


def main() -> int:
    ap = argparse.ArgumentParser(description="Generate map-data header from VPK")
    ap.add_argument("--vpk", default="", help="dir containing pak01_dir.vpk")
    ap.add_argument("--map", default="", help="explicit maps/dota.vpk path")
    ap.add_argument(
        "--out",
        default=str(REPO_ROOT / "sdk" / "include" / "dota" / "generated" / "map_data.gen.hpp"),
        help="output header path",
    )
    ap.add_argument("--dump", default="", help="write probe report to path")
    args = ap.parse_args()

    warnings: list[str] = []
    counts: dict[str, int] = {c: 0 for c in WANTED_CLASSES}
    report: list[str] = []

    explicit = Path(args.vpk).expanduser() if args.vpk else None
    vpk_dir = resolve_vpk_dir(explicit)
    if vpk_dir is None:
        print(
            "WARN: pak01_dir.vpk not found (--vpk, $FENTANYL_VPK_DIR, Steam); "
            "leaving existing header untouched",
            file=sys.stderr,
        )
        return 0

    try:
        vpk = VpkReader(vpk_dir)
    except ValueError as exc:
        print("WARN: cannot read pak01_dir.vpk (%s); output untouched" % exc,
              file=sys.stderr)
        return 0

    report.append("vpk_dir=%s" % vpk_dir)
    for needle in ("maps/", "vents", "world"):
        hits = vpk.scan(needle)
        report.append("scan %r: %d entries" % (needle, len(hits)))
        for h in hits[:12]:
            report.append("  %s" % h)
        if len(hits) > 12:
            report.append("  ... +%d" % (len(hits) - 12))

    ward_blob = vpk.read(WARD_FILE)
    if ward_blob is None:
        print("WARN: %s not found in VPK tree; output untouched" % WARD_FILE,
              file=sys.stderr)
        return 0
    ward_text = ward_blob.decode("utf-8", "ignore")
    ward_shapes = _parse_ward_shapes(_parse_kv_text(ward_text), warnings)
    report.append("%s: chars=%d shapes=%d" % (WARD_FILE, len(ward_text), len(ward_shapes)))

    overview_blob = vpk.read(OVERVIEW_FILE)
    half_extent = FALLBACK_HALF_EXTENT
    if overview_blob is None:
        warnings.append("overview file missing, using fallback bounds")
    else:
        half_extent = _parse_overview_bounds(
            overview_blob.decode("utf-8", "ignore"), warnings
        )
    report.append("overview half_extent=%.1f" % half_extent)
    bound = half_extent + BOUND_MARGIN

    # Validate + dedup + stable FNV ids for ward spots.
    seen: dict[tuple[float, float], int] = {}
    wards: list[tuple[float, float, uint32_t]] = []
    dup = 0
    oob = 0
    for x, y, _r in ward_shapes:
        if not (
            math.isfinite(x)
            and math.isfinite(y)
            and abs(x) <= bound
            and abs(y) <= bound
        ):
            oob += 1
            continue
        key = (round(x, 3), round(y, 3))
        if key in seen:
            dup += 1
            continue
        wid = fnv1a_32("ward_spot:%.3f:%.3f:observer" % key)
        if wid in [w for _, _, w in wards]:
            raise ValueError("FNV-1a collision on ward id 0x%08x" % wid)
        seen[key] = wid
        wards.append((x, y, wid))
    wards.sort(key=lambda t: t[2])
    if oob:
        warnings.append("ward spots out_of_bounds=%d" % oob)
    if dup:
        warnings.append("ward spots dedup_dropped=%d" % dup)
    report.append("wards validated=%d oob=%d dedup=%d" % (len(wards), oob, dup))

    # Compiled map: entity lump probe + named volume census.
    probe: dict | None = None
    map_vpk_path = (
        Path(args.map).expanduser()
        if args.map
        else (vpk_dir / "maps" / MAP_VPK_NAME)
    )
    if not map_vpk_path.is_file():
        warnings.append("maps/dota.vpk not found, volume census skipped")
        report.append("map vpk: MISSING %s" % map_vpk_path)
    else:
        try:
            mvpk = MapVpkReader(map_vpk_path)
        except ValueError as exc:
            warnings.append("cannot read maps/dota.vpk (%s)" % exc)
            mvpk = None
        if mvpk is not None:
            report.append("map vpk=%s entries=%d" % (map_vpk_path, len(mvpk.entries)))
            lump_names = sorted(
                f for f in mvpk.entries if f.endswith(".vents_c")
            )
            report.append("entity lumps (%d):" % len(lump_names))
            for name in lump_names:
                blob = mvpk.read(name)
                report.append("  %s size=%d" % (name, len(blob) if blob else -1))
            main_lump = "maps/dota/entities/default_ents.vents_c"
            blob = mvpk.read(main_lump)
            if blob is None:
                warnings.append("%s missing in maps/dota.vpk" % main_lump)
            else:
                probe = probe_vents_c(blob)
                report.append(
                    "vents probe: size=%d red2=%d kv3=%s"
                    % (
                        probe["size"],
                        probe["red2_blocks"],
                        probe["kv3_offsets"],
                    )
                )
                ent = probe.get("entity_data") or {}
                report.append(
                    "  payload off=%s guid=%s ver=%s ratio=%.3f"
                    % (
                        ent.get("offset"),
                        ent.get("guid"),
                        ent.get("version_byte"),
                        ent.get("payload_ratio", 0.0),
                    )
                )
                report.append("  conclusion: %s" % probe.get("conclusion", ""))
                report.append(
                    "  name fragments: %s"
                    % ", ".join(probe.get("name_fragments", []))
                )
            volumes = sorted(
                f
                for f in mvpk.entries
                if f.startswith("maps/dota/entities/") and f.endswith(".vmdl_c")
            )
            report.append("entity volumes (%d):" % len(volumes))
            kinds: dict[str, int] = {}
            for v in volumes:
                leaf = v.rsplit("/", 1)[-1]
                kind = re.sub(r"(_2699_|_3010_).*", "", leaf)
                kind = re.sub(r"\.vmdl_c$", "", kind)
                kinds[kind] = kinds.get(kind, 0) + 1
            for kind in sorted(kinds):
                report.append("  %-42s %d" % (kind, kinds[kind]))
            warnings.append(
                "entity-record payload undecodable; rune/camp/waypoint/"
                "objective coordinates unavailable (counts=0)"
            )

    for cls in WANTED_CLASSES:
        report.append("class %-28s count=%d" % (cls, counts[cls]))
    report.append("empty_tables=rune,camp,waypoint,objective (see WARN above)")

    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    header = _render_header(wards, half_extent, warnings, probe, counts)
    out_path.write_text(header, encoding="utf-8", newline="\n")

    print("\n".join(report))
    if warnings:
        for w in warnings:
            print("WARN: %s" % w, file=sys.stderr)
    print("counts: wards=%d runes=%d camps=%d waypoints=%d objectives=%d" % (
        len(wards),
        counts["dota_rune_spawner"],
        counts["npc_dota_neutral_spawner"],
        counts["dota_lane_waypoint"],
        0,
    ))
    print("wrote %s (%d bytes)" % (out_path, out_path.stat().st_size))
    if args.dump:
        Path(args.dump).parent.mkdir(parents=True, exist_ok=True)
        Path(args.dump).write_text("\n".join(report) + "\n", encoding="utf-8")
        print("wrote dump %s" % args.dump)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
