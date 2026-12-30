#!/usr/bin/env python3
"""Live signature gate for the worker probes and RIP-relative globals.

`source2-dump/patterns.json` carries two arrays:

  * ``entries``       - globals resolved by the generated SDK headers; the
                        RIP-relative globals (``dwEntityList``, ``dwViewRender``,
                        ``dwGameRules``, ...) and entity displacement entries
                        are scanned live here;
  * ``probe_entries`` - the read-only gameplay probes built into
                        ``fenv-schema-worker.dll`` (this script).

The worker is a DLL inside the game process, so it cannot read JSON at run
time: ``worker/src/probe_patterns.hpp`` embeds the same signatures. This script
proves the two sources agree **and** that they still describe the installed
build:

  1. every embedded table row (``probe_entries`` and the three worker RIP
     globals) matches ``patterns.json`` byte for byte;
  2. every Dota-relevant ``entries`` signature matches exactly once in its
     installed module, and a ``disp`` entry carries its expected displacement;
  3. every probe signature matches exactly once in its module;
  4. that match sits at the anchor documented in ``docs/ida_contracts`` (the
     anchors below are test fixtures, never SDK constants);
  5. the displacement at ``disp_offset`` equals ``expect``.

Exit 0 when everything lines up; exit 1 with the failing checks otherwise. A
signature that no longer matches is not a script bug: it means the probe or
global must stay disabled until the signature is refreshed.

CLI:
  python source2-dump/fenv-schema/worker/tools/check_probe_patterns.py \
      [--patterns <patterns.json>] [--header <probe_patterns.hpp>] \
      [--bin-dir <dir>] [--client-dll <path>] [--server-dll <path>] \
      [--engine2-dll <path>]
  python source2-dump/fenv-schema/worker/tools/check_probe_patterns.py --self-test

Install layout contract (same as fenv-schema and the retired
tools/lib/fentanyl_paths.py): ``<dota>`` is the ``dota 2 beta`` directory.
``engine2.dll`` lives in ``<dota>/game/bin/win64`` (the directory
``FENTANYL_DOTA2_BIN_DIR`` and fenv-schema's ``--bin-dir`` name);
``client.dll``/``server.dll`` live in ``<dota>/game/dota/bin/win64``.
``--bin-dir`` accepts either of the two bin dirs or the Dota root itself.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import struct
import sys
import tempfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[4]

DEFAULT_PATTERNS = REPO_ROOT / "source2-dump" / "patterns.json"
DEFAULT_HEADER = (
    REPO_ROOT / "source2-dump" / "fenv-schema" / "worker" / "src" / "probe_patterns.hpp"
)


RIP_GLOBAL_NAMES = ("dwEntityList", "dwViewRender", "dwGameRules")


def _env_path(name: str) -> Path | None:
    raw = os.environ.get(name)
    if not raw:
        return None
    path = Path(raw).expanduser()
    return path if path.exists() else None


def _steam_roots_from_registry() -> list[Path]:
    roots: list[Path] = []
    try:
        import winreg
    except ImportError:
        return roots
    for hive, subkey, value_name in (
        (winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam", "SteamPath"),
        (winreg.HKEY_LOCAL_MACHINE, r"SOFTWARE\Valve\Steam", "InstallPath"),
        (
            winreg.HKEY_LOCAL_MACHINE,
            r"SOFTWARE\Wow6432Node\Valve\Steam",
            "InstallPath",
        ),
    ):
        try:
            with winreg.OpenKey(hive, subkey) as key:
                value, _ = winreg.QueryValueEx(key, value_name)
        except OSError:
            continue
        if value:
            roots.append(Path(value))
    return roots


def _libraries_from_vdf(steam_root: Path) -> list[Path]:
    libs: list[Path] = [steam_root]
    vdf = steam_root / "steamapps" / "libraryfolders.vdf"
    try:
        text = vdf.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return libs
    for match in re.finditer(r'"path"\s+"([^"]+)"', text):
        libs.append(Path(match.group(1).replace("\\\\", "\\")))
    for match in re.finditer(r'"(\d+)"\s+"([^"]+)"', text):
        candidate = Path(match.group(2).replace("\\\\", "\\"))
        if candidate.is_dir() and candidate not in libs:
            libs.append(candidate)
    return libs


def _install_root(candidate: Path) -> Path | None:
    """Maps a Dota root or either bin dir to the ``dota 2 beta`` root."""
    p = Path(candidate)
    for root in (p, *p.parents):
        if (root / "game" / "dota" / "steam.inf").is_file():
            return root
    # Layout fallback when steam.inf is absent (same shape as the install):
    # <root>/game/bin/win64 or <root>/game/dota/bin/win64.
    if p.name.lower() == "win64" and p.parent.name.lower() == "bin":
        parents = p.parents
        if len(parents) > 2 and parents[1].name.lower() == "game":
            return parents[2]  # <root>/game/bin/win64
        if (
            len(parents) > 3
            and parents[1].name.lower() == "dota"
            and parents[2].name.lower() == "game"
        ):
            return parents[3]  # <root>/game/dota/bin/win64
    return None


def resolve_dota_dirs(
    bin_dir: Path | None = None,
) -> tuple[Path | None, Path | None]:
    """Resolves (engine bin dir, dota game bin dir) for the installed game.

    Precedence: explicit ``bin_dir`` (--bin-dir), then
    FENTANYL_STEAM_DOTA_DIR, then FENTANYL_DOTA2_BIN_DIR / FENTANYL_BIN_DIR
    (canonical value: ``<dota>/game/bin/win64``), then the Windows Steam
    registry plus ``steamapps/libraryfolders.vdf``.
    """
    root: Path | None = None
    if bin_dir is not None:
        root = _install_root(bin_dir)
        if root is None:
            return None, None
    if root is None:
        for name in ("FENTANYL_STEAM_DOTA_DIR", "FENTANYL_DOTA2_BIN_DIR", "FENTANYL_BIN_DIR"):
            env_dir = _env_path(name)
            if env_dir is not None:
                root = _install_root(env_dir)
                if root is not None:
                    break
    if root is None:
        for steam_root in _steam_roots_from_registry():
            for library in _libraries_from_vdf(steam_root):
                candidate = library / "steamapps" / "common" / "dota 2 beta"
                if (candidate / "game" / "dota" / "steam.inf").is_file():
                    root = candidate
                    break
            if root is not None:
                break
    if root is None:
        return None, None
    return root / "game" / "bin" / "win64", root / "game" / "dota" / "bin" / "win64"


def _pick_dll(explicit: Path | None, env_name: str, derived: Path | None) -> Path | None:
    if explicit is not None:
        return explicit
    raw = os.environ.get(env_name)
    if raw:
        return Path(raw)
    return derived


# name -> (module, documented anchor RVA). Fixtures copied from the contracts
# named in patterns.json `probe_entries[].source`.
# 7004 (SR 11300839): unique pattern matches moved vs 6996 (preflight
# VERIFIED, same signatures and disp expectations). 6996 anchors were
# 0x1C1A0C1/0x1C1A15C/0x1C1A1FA/0x1BED2B0/0x2C957C0/0x2C96F10/0x187741B.
PROBE_ANCHORS = {
    "OrderQueueCount": ("client.dll", 0x1FA7021),
    "OrderQueueEntries": ("client.dll", 0x1FA70BC),
    "OrderQueueAppend": ("client.dll", 0x1FA715A),
    "ProjectileSpawnCore": ("client.dll", 0x1F7C8F0),
    "NavMeshGetGroundHeight": ("server.dll", 0x331E0B0),
    "NavMeshGetNearestNav": ("server.dll", 0x331F800),
    "GameEntitySystem": ("client.dll", 0x1C0267B),
}


class PeImage:
    """Minimal PE parser: section table + RVA reads, no dependencies."""

    def __init__(self, path: Path) -> None:
        self.path = path
        self.data = path.read_bytes()
        if len(self.data) < 0x40 or self.data[:2] != b"MZ":
            raise ValueError(f"{path} is not a PE file")
        e_lfanew = struct.unpack_from("<I", self.data, 0x3C)[0]
        if self.data[e_lfanew : e_lfanew + 4] != b"PE\0\0":
            raise ValueError(f"{path} has no PE signature")
        coff = e_lfanew + 4
        nsections = struct.unpack_from("<H", self.data, coff + 2)[0]
        opt_size = struct.unpack_from("<H", self.data, coff + 16)[0]
        opt = coff + 20
        magic = struct.unpack_from("<H", self.data, opt)[0]
        if magic not in (0x10B, 0x20B):
            raise ValueError(f"unsupported optional header magic {magic:#x}")
        self.sections: list[tuple[str, int, int, int, int]] = []
        st = opt + opt_size
        for index in range(nsections):
            off = st + index * 40
            name = self.data[off : off + 8].rstrip(b"\0").decode("ascii", "replace")
            vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", self.data, off + 8)
            self.sections.append((name, vaddr, vsize, raddr, rsize))

    def rva_to_offset(self, rva: int) -> int | None:
        for _name, vaddr, vsize, raddr, rsize in self.sections:
            if vaddr <= rva < vaddr + max(vsize, rsize):
                return raddr + (rva - vaddr)
        return None

    def read_rva(self, rva: int, size: int) -> bytes | None:
        offset = self.rva_to_offset(rva)
        if offset is None or offset + size > len(self.data):
            return None
        return self.data[offset : offset + size]

    def scan(self, values: bytes, mask: bytes) -> list[int]:
        hits: list[int] = []
        size = len(values)
        for _name, vaddr, _vsize, raddr, rsize in self.sections:
            blob = self.data[raddr : raddr + rsize]
            if len(blob) < size:
                continue
            first = values[0]
            pos = blob.find(bytes([first]))
            while pos >= 0:
                if all(not mask[j] or blob[pos + j] == values[j] for j in range(size)):
                    hits.append(vaddr + pos)
                pos = blob.find(bytes([first]), pos + 1)
        return hits


def parse_pattern(text: str) -> tuple[bytes, bytes]:
    values = bytearray()
    mask = bytearray()
    for token in text.split():
        if token == "??":
            values.append(0)
            mask.append(0)
        else:
            values.append(int(token, 16))
            mask.append(1)
    if not values:
        raise ValueError("empty pattern")
    return bytes(values), bytes(mask)


def parse_header_entries(
    text: str, marker: str = "kProbePatterns[kProbePatternCount] = {"
) -> dict[str, dict]:
    """Extracts an initializer list of ProbePattern rows into plain dicts."""
    start = text.find(marker)
    if start < 0:
        raise ValueError(f"{marker} table not found in the header")
    body_start = text.find("{", start)
    body_end = text.find("\n};", body_start)
    if body_end < 0:
        raise ValueError(f"{marker} table has no closing brace")
    body = text[body_start + 1 : body_end]

    entries: dict[str, dict] = {}
    for raw in body.split("},"):
        # Entries are `{ ... },` and may be preceded by comment lines that also
        # mention offsets, so anchor on the quoted name rather than on `{`.
        quote = raw.find('{"')
        if quote < 0:
            continue
        chunk = raw[quote + 1 :]
        strings = re.findall(r'"((?:[^"\\]|\\.)*)"', chunk)
        if len(strings) < 3:
            continue
        name, module = strings[0], strings[1]
        signature = " ".join(strings[2:]).strip()
        tail = chunk[chunk.rfind('"') :]
        ints = re.findall(r"0x[0-9A-Fa-f]+|(?<![\w.])-?\d+", tail)
        tail_ints = [int(token, 0) for token in ints[-3:]]
        if len(tail_ints) != 3:
            raise ValueError(f"entry {name} has no 3 trailing integers")
        entries[name] = {
            "name": name,
            "module": module,
            "pattern": " ".join(signature.split()),
            "disp_offset": tail_ints[0],
            "disp_width": tail_ints[1],
            "expect": tail_ints[2],
        }
    return entries


def relevant_global_entries(entries: list[dict], game: str = "dota2") -> list[dict]:
    """Entries whose live signature must resolve, including the RIP gate."""
    out: list[dict] = []
    for entry in entries:
        owner = entry.get("game")
        if owner and owner != game:
            continue
        if not entry.get("pattern"):
            continue
        out.append(entry)
    return out


def validate_global_entries(
    entries: list[dict], images: dict[str, "PeImage"]
) -> tuple[list[str], list[str]]:
    """Checks every Dota-relevant entries pattern against its installed module.

    Returns (failures, ok_lines). The three RIP globals are mandatory: a
    missing name means the patterns table was trimmed without updating the
    live gate, not that the build is fine.
    """
    failures: list[str] = []
    lines: list[str] = []
    relevant = relevant_global_entries(entries)
    by_name = {entry.get("name"): entry for entry in relevant}
    for required in RIP_GLOBAL_NAMES:
        if required not in by_name:
            failures.append(f"{required}: missing from patterns.json Dota entries")
    for entry in sorted(relevant, key=lambda item: str(item.get("name", ""))):
        name = str(entry.get("name", "?"))
        module = str(entry.get("module", ""))
        image = images.get(module)
        if image is None:
            failures.append(f"{name}: module {module} not loaded")
            continue
        try:
            values, mask = parse_pattern(str(entry["pattern"]))
        except (ValueError, KeyError) as exc:
            failures.append(f"{name}: invalid pattern ({exc})")
            continue
        hits = image.scan(values, mask)
        if len(hits) != 1:
            failures.append(
                f"{name}: expected exactly 1 match in {module}, got {len(hits)}"
            )
            continue
        rva = hits[0]
        ok_line = f"  OK {name}: {module}+0x{rva:X}"
        disp_offset = entry.get("disp_offset")
        if entry.get("mode") == "disp" or disp_offset is not None:
            if disp_offset is None:
                failures.append(f"{name}: disp entry has no disp_offset")
                continue
            tokens = str(entry["pattern"]).split()
            offset = int(disp_offset)
            if offset < 0 or offset >= len(tokens) or tokens[offset] != "??":
                failures.append(f"{name}: disp_offset {offset} is not a wildcard")
                continue
            width = 0
            while offset + width < len(tokens) and tokens[offset + width] == "??":
                width += 1
            if width not in (1, 4):
                failures.append(f"{name}: unsupported displacement width {width}")
                continue
            raw = image.read_rva(rva + offset, width)
            if raw is None:
                failures.append(f"{name}: displacement is outside the image")
                continue
            value = raw[0] if width == 1 else struct.unpack("<I", raw)[0]
            expect = entry.get("expect")
            if expect is None:
                failures.append(f"{name}: disp entry has no expect")
                continue
            if value != int(expect):
                failures.append(
                    f"{name}: displacement 0x{value:X} != expect 0x{int(expect):X}"
                )
                continue
            ok_line += f" disp[{offset}]={value:#x}"
        rip_offset = entry.get("rip_offset")
        if rip_offset is not None:
            offset = int(rip_offset)
            if offset < 0 or offset + 4 > len(values):
                failures.append(f"{name}: rip_offset {offset} is outside the pattern")
                continue
            if image.read_rva(rva + offset, 4) is None:
                failures.append(f"{name}: RIP displacement is outside the image")
                continue
            ok_line += " rip"
        lines.append(ok_line)
    return failures, lines


def validate_embedded_tables(
    entries: list[dict],
    probe_entries: dict[str, dict],
    header_text: str,
) -> list[str]:
    """Proves the C++ embedded tables match patterns.json byte for byte."""
    failures: list[str] = []
    header_entries = parse_header_entries(header_text)
    missing = sorted(set(probe_entries) - set(header_entries))
    extra = sorted(set(header_entries) - set(probe_entries))
    if missing:
        failures.append(f"probe_patterns.hpp is missing: {', '.join(missing)}")
    if extra:
        failures.append(
            f"probe_patterns.hpp has entries not in patterns.json: {', '.join(extra)}"
        )
    for name, entry in sorted(probe_entries.items()):
        head = header_entries.get(name)
        if head is None:
            continue
        pattern = str(entry.get("pattern", ""))
        for field, head_field in (
            ("module", "module"),
            ("pattern", "pattern"),
            ("disp_offset", "disp_offset"),
            ("disp_width", "disp_width"),
            ("expect", "expect"),
        ):
            expected = pattern if field == "pattern" else entry.get(field)
            if field == "pattern":
                expected = " ".join(str(expected).split())
            actual = head[head_field]
            if field == "pattern":
                actual = " ".join(str(actual).split())
            if expected is None:
                expected = -1 if field == "disp_offset" else 0
            if actual != expected:
                failures.append(
                    f"{name}: header {field}={actual!r} != patterns.json {expected!r}"
                )

    rip_header = parse_header_entries(
        header_text, "kRipGlobalPatterns[kRipGlobalPatternCount] = {"
    )
    by_name = {entry.get("name"): entry for entry in relevant_global_entries(entries)}
    for required in RIP_GLOBAL_NAMES:
        if required not in rip_header:
            failures.append(f"probe_patterns.hpp RIP table is missing: {required}")
            continue
        entry = by_name.get(required)
        if entry is None:
            continue
        head = rip_header[required]
        if head["module"] != entry.get("module"):
            failures.append(
                f"{required}: RIP table module {head['module']!r} != "
                f"patterns.json {entry.get('module')!r}"
            )
        expected_pattern = " ".join(str(entry.get("pattern", "")).split())
        if head["pattern"] != expected_pattern:
            failures.append(f"{required}: RIP table pattern differs from patterns.json")
    extra_rip = sorted(set(rip_header) - set(RIP_GLOBAL_NAMES))
    if extra_rip:
        failures.append(
            f"probe_patterns.hpp RIP table has unexpected rows: {', '.join(extra_rip)}"
        )
    return failures


def build_synthetic_pe(payload: bytes) -> bytes:
    """Minimal one-section PE32+ image accepted by PeImage."""
    header = bytearray(0x200)
    header[0:2] = b"MZ"
    struct.pack_into("<I", header, 0x3C, 0x40)
    header[0x40:0x44] = b"PE\0\0"
    coff = 0x44
    opt_size = 0xF0
    struct.pack_into("<HHIIIHH", header, coff, 0x8664, 1, 0, 0, 0, opt_size, 0x2022)
    opt = coff + 20
    struct.pack_into("<H", header, opt, 0x20B)
    struct.pack_into("<I", header, opt + 56, 0x1000 + len(payload))
    section = opt + opt_size
    header[section : section + 8] = b".text\0\0\0"
    struct.pack_into(
        "<IIII", header, section + 8, len(payload), 0x1000, len(payload), 0x200
    )
    return bytes(header) + payload


def run_self_test(patterns_path: Path) -> int:
    """Offline negative + positive test for the RIP-global live gate."""
    failures: list[str] = []
    checks = 0

    def check(ok: bool, what: str, detail: str = "") -> None:
        nonlocal checks
        checks += 1
        print(f"  {'OK' if ok else 'FAIL'} {what}{f' ({detail})' if detail else ''}")
        if not ok:
            failures.append(what)

    try:
        data = json.loads(patterns_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"ERROR: cannot read {patterns_path}: {exc}", file=sys.stderr)
        return 1
    entries = data.get("entries", [])
    by_name = {entry.get("name"): entry for entry in relevant_global_entries(entries)}
    check(
        all(name in by_name for name in RIP_GLOBAL_NAMES),
        "patterns.json carries the three RIP globals",
        ", ".join(RIP_GLOBAL_NAMES),
    )

    # Fill wildcards with fixed non-zero bytes so the match is realistic.
    concrete = {
        "dwEntityList": bytes.fromhex("48 89 0D 11 22 33 44 E9 55 66 77 88 CC"),
        "dwViewRender": bytes.fromhex("48 89 05 11 22 33 44 48 8B C8 48 85 C0"),
        "dwGameRules": bytes.fromhex("48 89 1D 11 22 33 44 FF 15 55 66 77 88 84 C0"),
    }
    image_specs = [
        {
            "name": name,
            "module": "client.dll",
            "pattern": by_name[name]["pattern"],
            "rip_offset": by_name[name].get("rip_offset", 0),
        }
        for name in RIP_GLOBAL_NAMES
        if name in by_name
    ]
    with tempfile.TemporaryDirectory(prefix="fenv-rip-gate-") as tmp:
        payload = bytearray(0x1000)
        for index, name in enumerate(RIP_GLOBAL_NAMES):
            body = concrete[name]
            offset = 0x100 + index * 0x100
            payload[offset : offset + len(body)] = body
        pe_path = Path(tmp) / "client.dll"
        pe_path.write_bytes(build_synthetic_pe(bytes(payload)))
        image = PeImage(pe_path)

        gate_failures, ok_lines = validate_global_entries(
            image_specs, {"client.dll": image}
        )
        check(
            not gate_failures and len(ok_lines) == 3,
            "unique RIP-global matches pass the live gate",
            "; ".join(gate_failures),
        )

        # Stale global: one changed signature byte must fail, never pass.
        stale_payload = bytearray(payload)
        stale_payload[0x100] = 0x49
        stale_path = Path(tmp) / "stale.dll"
        stale_path.write_bytes(build_synthetic_pe(bytes(stale_payload)))
        stale = PeImage(stale_path)
        stale_failures, _ = validate_global_entries(image_specs, {"client.dll": stale})
        check(
            any(
                "dwEntityList" in line and "expected exactly 1 match" in line
                for line in stale_failures
            ),
            "stale RIP global fails the live gate",
            "; ".join(stale_failures),
        )

        # Ambiguous global: two copies must fail too.
        dup_payload = bytearray(payload)
        body = concrete["dwViewRender"]
        dup_payload[0x700 : 0x700 + len(body)] = body
        dup_path = Path(tmp) / "dup.dll"
        dup_path.write_bytes(build_synthetic_pe(bytes(dup_payload)))
        dup = PeImage(dup_path)
        dup_failures, _ = validate_global_entries(image_specs, {"client.dll": dup})
        check(
            any("dwViewRender" in line and "got 2" in line for line in dup_failures),
            "ambiguous RIP global fails the live gate",
            "; ".join(dup_failures),
        )

    # disp entry: expected displacement passes, a different one fails.
    disp_body = bytes.fromhex("8B 05 78 56 34 12 48 8B C8")
    disp_spec = [
        {
            "name": "SyntheticDisp",
            "module": "client.dll",
            "pattern": "8B 05 ?? ?? ?? ?? 48 ?? ??",
            "mode": "disp",
            "disp_offset": 2,
            "expect": 0x12345678,
        }
    ]
    disp_payload = bytearray(0x1000)
    for index, name in enumerate(RIP_GLOBAL_NAMES):
        body = concrete[name]
        off = 0x100 + index * 0x100
        disp_payload[off : off + len(body)] = body
    disp_payload[0x600 : 0x600 + len(disp_body)] = disp_body
    with tempfile.TemporaryDirectory(prefix="fenv-disp-gate-") as tmp:
        disp_pe = Path(tmp) / "client.dll"
        disp_pe.write_bytes(build_synthetic_pe(bytes(disp_payload)))
        disp_failures, disp_lines = validate_global_entries(
            image_specs + disp_spec, {"client.dll": PeImage(disp_pe)}
        )
        check(
            not disp_failures
            and any("SyntheticDisp" in line and "disp[2]=0x12345678" in line for line in disp_lines),
            "disp entry passes when displacement matches expect",
            "; ".join(disp_failures) or "; ".join(disp_lines),
        )
        bad_spec = [dict(disp_spec[0], expect=0x12345679)]
        bad_failures, _ = validate_global_entries(
            image_specs + bad_spec, {"client.dll": PeImage(disp_pe)}
        )
        check(
            any("displacement" in line for line in bad_failures),
            "disp entry fails when displacement differs from expect",
            "; ".join(bad_failures),
        )

    with tempfile.TemporaryDirectory(prefix="fenv-dirs-") as tmp:
        root = Path(tmp) / "dota 2 beta"
        engine_bin = root / "game" / "bin" / "win64"
        game_bin = root / "game" / "dota" / "bin" / "win64"
        engine_bin.mkdir(parents=True)
        game_bin.mkdir(parents=True)
        (root / "game" / "dota" / "steam.inf").write_text("ClientVersion=1\n")
        for path in (
            engine_bin / "schemasystem.dll",
            engine_bin / "engine2.dll",
            game_bin / "client.dll",
            game_bin / "server.dll",
        ):
            path.write_bytes(b"")
        for label, candidate in (
            ("root", root),
            ("game/bin/win64", engine_bin),
            ("game/dota/bin/win64", game_bin),
        ):
            got_engine, got_game = resolve_dota_dirs(candidate)
            check(
                got_engine == engine_bin and got_game == game_bin,
                f"--bin-dir {label} resolves engine and dota bin dirs",
                f"engine={got_engine} game={got_game}",
            )
        # Layout fallback without steam.inf.
        (root / "game" / "dota" / "steam.inf").unlink()
        got_engine, got_game = resolve_dota_dirs(engine_bin)
        check(
            got_engine == engine_bin and got_game == game_bin,
            "bin dir resolves without steam.inf",
            f"engine={got_engine} game={got_game}",
        )
        # Canonical env value is <dota>/game/bin/win64; client/server must come
        # from <dota>/game/dota/bin/win64.
        saved = {k: os.environ.get(k) for k in (
            "FENTANYL_STEAM_DOTA_DIR", "FENTANYL_DOTA2_BIN_DIR", "FENTANYL_BIN_DIR"
        )}
        try:
            for key in saved:
                os.environ.pop(key, None)
            os.environ["FENTANYL_DOTA2_BIN_DIR"] = str(engine_bin)
            got_engine, got_game = resolve_dota_dirs()
        finally:
            for key, value in saved.items():
                if value is None:
                    os.environ.pop(key, None)
                else:
                    os.environ[key] = value
        check(
            got_engine == engine_bin and got_game == game_bin,
            "FENTANYL_DOTA2_BIN_DIR=game/bin/win64 maps DLLs to both dirs",
            f"engine={got_engine} game={got_game}",
        )

    if failures:
        print(f"self-test FAILED: {len(failures)} of {checks} checks", file=sys.stderr)
        return 1
    print(f"self-test OK: {checks} checks")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--patterns", type=Path, default=DEFAULT_PATTERNS)
    parser.add_argument("--header", type=Path, default=DEFAULT_HEADER)
    parser.add_argument("--self-test", action="store_true")
    parser.add_argument(
        "--bin-dir",
        type=Path,
        default=None,
        help="Dota bin dir (game/bin/win64 or game/dota/bin/win64) or Dota root",
    )
    parser.add_argument("--client-dll", type=Path, default=None)
    parser.add_argument("--server-dll", type=Path, default=None)
    parser.add_argument("--engine2-dll", type=Path, default=None)
    args = parser.parse_args()

    if args.self_test:
        return run_self_test(args.patterns)

    try:
        data = json.loads(args.patterns.read_text(encoding="utf-8"))
        probe_entries = {
            entry["name"]: entry for entry in data.get("probe_entries", [])
        }
        global_entries = data.get("entries", [])
    except (OSError, json.JSONDecodeError, KeyError) as exc:
        print(f"ERROR: cannot read {args.patterns}: {exc}", file=sys.stderr)
        return 1
    if not probe_entries:
        print("ERROR: patterns.json has no probe_entries", file=sys.stderr)
        return 1

    try:
        header_text = args.header.read_text(encoding="utf-8")
        header_entries = parse_header_entries(header_text)
    except (OSError, ValueError) as exc:
        print(f"ERROR: cannot parse {args.header}: {exc}", file=sys.stderr)
        return 1

    failures: list[str] = []
    try:
        failures.extend(
            validate_embedded_tables(global_entries, probe_entries, header_text)
        )
    except ValueError as exc:
        failures.append(f"cannot parse embedded signature tables: {exc}")

    engine_bin, game_bin = resolve_dota_dirs(args.bin_dir)
    client_dll = _pick_dll(
        args.client_dll, "FENTANYL_CLIENT_DLL", game_bin / "client.dll" if game_bin else None
    )
    server_dll = _pick_dll(
        args.server_dll, "FENTANYL_SERVER_DLL", game_bin / "server.dll" if game_bin else None
    )
    engine2_dll = _pick_dll(
        args.engine2_dll, "FENTANYL_ENGINE2_DLL", engine_bin / "engine2.dll" if engine_bin else None
    )
    images: dict[str, PeImage] = {}
    for module, path in (
        ("client.dll", client_dll),
        ("server.dll", server_dll),
        ("engine2.dll", engine2_dll),
    ):
        if path is not None and path.is_file():
            images[module] = PeImage(path)
            digest = hashlib.sha256(images[module].data).hexdigest()
            print(f"{module}: {path} size={path.stat().st_size} sha256={digest}")
        elif path is None:
            failures.append(
                f"{module} not found: Dota 2 install not located "
                "(pass --bin-dir <dota>/game/bin/win64, set "
                "FENTANYL_DOTA2_BIN_DIR or FENTANYL_STEAM_DOTA_DIR, or pass "
                f"--{module.removesuffix('.dll')}-dll / FENTANYL_*_DLL)"
            )
        else:
            failures.append(
                f"{module} not found: {path} "
                "(set --bin-dir, --client-dll/--server-dll/--engine2-dll, "
                "FENTANYL_CLIENT_DLL/ FENTANYL_SERVER_DLL/ "
                "FENTANYL_ENGINE2_DLL, FENTANYL_STEAM_DOTA_DIR or "
                "FENTANYL_DOTA2_BIN_DIR=<dota>/game/bin/win64)"
            )

    global_failures, global_lines = validate_global_entries(global_entries, images)
    failures.extend(global_failures)
    for line in global_lines:
        print(line)

    for name, entry in sorted(probe_entries.items()):
        head = header_entries.get(name)
        if head is None:
            continue

        anchor = PROBE_ANCHORS.get(name)
        if anchor is None:
            failures.append(f"{name}: no documented anchor fixture")
            continue
        anchor_module, anchor_rva = anchor
        if anchor_module != head["module"]:
            failures.append(
                f"{name}: module {head['module']} disagrees with anchor module {anchor_module}"
            )
            continue
        image = images.get(anchor_module)
        if image is None:
            continue

        values, mask = parse_pattern(head["pattern"])
        hits = image.scan(values, mask)
        if len(hits) != 1:
            failures.append(
                f"{name}: expected exactly 1 match in {anchor_module}, got {len(hits)}"
            )
            continue
        if hits[0] != anchor_rva:
            failures.append(
                f"{name}: unique match at +0x{hits[0]:X}, documented anchor +0x{anchor_rva:X}"
            )
            continue
        actual_bytes = image.read_rva(anchor_rva, len(values))
        if actual_bytes is None:
            failures.append(f"{name}: anchor bytes are outside the image")
            continue
        if any(mask[i] and actual_bytes[i] != values[i] for i in range(len(values))):
            failures.append(f"{name}: bytes at the anchor differ from the signature")
            continue

        disp_offset = head["disp_offset"]
        if disp_offset >= 0:
            width = head["disp_width"]
            raw = image.read_rva(anchor_rva + disp_offset, width)
            if raw is None:
                failures.append(f"{name}: displacement is outside the image")
                continue
            value = raw[0] if width == 1 else struct.unpack("<I", raw)[0]
            if value != head["expect"]:
                failures.append(
                    f"{name}: displacement 0x{value:X} != expect 0x{head['expect']:X}"
                )
                continue
            print(
                f"  OK {name}: {anchor_module}+0x{anchor_rva:X} "
                f"disp[{disp_offset}]={value:#x}"
            )
        else:
            print(
                f"  OK {name}: {anchor_module}+0x{anchor_rva:X} (no displacement pinned)"
            )

    if failures:
        for failure in failures:
            print(f"  FAIL {failure}", file=sys.stderr)
        return 1
    print(
        f"patterns OK: {len(probe_entries)} probes at documented anchors, "
        f"RIP/entity globals unique"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
