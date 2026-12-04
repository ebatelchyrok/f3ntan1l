#!/usr/bin/env python3
"""Check the worker probe signatures against the installed game images.

`source2-dump/patterns.json` carries two arrays:

  * ``entries``       - globals resolved by the generated SDK headers
                        (``tools/check_patterns.py`` owns that side);
  * ``probe_entries`` - the read-only gameplay probes built into
                        ``fenv-schema-worker.dll`` (this script).

The worker is a DLL inside the game process, so it cannot read JSON at run
time: ``worker/src/probe_patterns.hpp`` embeds the same signatures. This script
proves the two sources agree **and** that they still describe the installed
build:

  1. every ``probe_entries`` row appears in the C++ table byte for byte
     (name, module, signature, displacement offset/width/expect);
  2. each signature matches exactly once in its module;
  3. that match sits at the anchor documented in ``docs/ida_contracts`` (the
     anchors below are test fixtures, never SDK constants);
  4. the displacement at ``disp_offset`` equals ``expect``.

Exit 0 when everything lines up; exit 1 with the failing checks otherwise. A
signature that no longer matches is not a script bug: it means the probe must
stay disabled until the signature is refreshed.

CLI:
  python source2-dump/fenv-schema/worker/tools/check_probe_patterns.py \
      [--patterns <patterns.json>] [--header <probe_patterns.hpp>] \
      [--client-dll <path>] [--server-dll <path>]
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import struct
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(REPO_ROOT / "tools"))
from lib.fentanyl_paths import dota_game_bin_dir as _dota_game_bin_dir

DEFAULT_PATTERNS = REPO_ROOT / "source2-dump" / "patterns.json"
DEFAULT_HEADER = (
    REPO_ROOT / "source2-dump" / "fenv-schema" / "worker" / "src" / "probe_patterns.hpp"
)


def _default_game_bin() -> Path | None:
    return _dota_game_bin_dir()

GAME_BIN = _default_game_bin()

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


def parse_header_entries(text: str) -> dict[str, dict]:
    """Extracts the kProbePatterns initializer list into plain dicts."""
    start = text.find("kProbePatterns[kProbePatternCount] = {")
    if start < 0:
        raise ValueError("kProbePatterns table not found in the header")
    body_start = text.find("{", start + len("kProbePatterns[kProbePatternCount] = "))
    body_end = text.find("\n};", body_start)
    if body_end < 0:
        raise ValueError("kProbePatterns table has no closing brace")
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


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--patterns", type=Path, default=DEFAULT_PATTERNS)
    parser.add_argument("--header", type=Path, default=DEFAULT_HEADER)
    parser.add_argument(
        "--client-dll",
        type=Path,
        default=(
            Path(os.environ["FENTANYL_CLIENT_DLL"])
            if os.environ.get("FENTANYL_CLIENT_DLL")
            else (GAME_BIN / "client.dll" if GAME_BIN is not None else None)
        ),
    )
    parser.add_argument(
        "--server-dll",
        type=Path,
        default=(
            Path(os.environ["FENTANYL_SERVER_DLL"])
            if os.environ.get("FENTANYL_SERVER_DLL")
            else (GAME_BIN / "server.dll" if GAME_BIN is not None else None)
        ),
    )
    args = parser.parse_args()

    try:
        data = json.loads(args.patterns.read_text(encoding="utf-8"))
        probe_entries = {
            entry["name"]: entry for entry in data.get("probe_entries", [])
        }
    except (OSError, json.JSONDecodeError, KeyError) as exc:
        print(f"ERROR: cannot read {args.patterns}: {exc}", file=sys.stderr)
        return 1
    if not probe_entries:
        print("ERROR: patterns.json has no probe_entries", file=sys.stderr)
        return 1

    try:
        header_entries = parse_header_entries(args.header.read_text(encoding="utf-8"))
    except (OSError, ValueError) as exc:
        print(f"ERROR: cannot parse {args.header}: {exc}", file=sys.stderr)
        return 1

    failures: list[str] = []
    missing = sorted(set(probe_entries) - set(header_entries))
    extra = sorted(set(header_entries) - set(probe_entries))
    if missing:
        failures.append(f"probe_patterns.hpp is missing: {', '.join(missing)}")
    if extra:
        failures.append(
            f"probe_patterns.hpp has entries not in patterns.json: {', '.join(extra)}"
        )

    images: dict[str, PeImage] = {}
    for module, path in (
        ("client.dll", args.client_dll),
        ("server.dll", args.server_dll),
    ):
        if path is not None and path.is_file():
            images[module] = PeImage(path)
            digest = hashlib.sha256(images[module].data).hexdigest()
            print(f"{module}: {path} size={path.stat().st_size} sha256={digest}")
        else:
            failures.append(
                f"{module} not found: {path} "
                "(set --client-dll/--server-dll, FENTANYL_CLIENT_DLL/ "
                "FENTANYL_SERVER_DLL, FENTANYL_STEAM_DOTA_DIR or "
                "FENTANYL_DOTA2_BIN_DIR)"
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
        f"probe patterns OK: {len(probe_entries)} entries, unique matches at "
        f"documented anchors"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
