#!/usr/bin/env python3
"""Scan the installed client.dll for the entity-system semantic cluster.

This is the live counterpart of ``tools/check/check_patterns.py``: that script proves
the generated headers contain every key from ``source2-dump/patterns.json``;
this one proves the three entity patterns still resolve, exactly once, to the
instructions documented in ``docs/ida_contracts/entity_system.md`` section 9.2.

For each resolver it asserts:

* the pattern matches exactly one location in the PE image;
* that location is the documented anchor RVA;
* the displacement byte at ``disp_offset`` equals the semantic expectation
  (chunk table 0x10, identity stride 0x70, handle 0x10);
* the bytes at the anchor still carry the documented cluster.

The RVAs below are test fixtures copied from the contract document, not SDK
constants. They are never emitted into ``third_party/internal-sdk``.

CLI:
  python tools/check/check_entity_patterns.py [--client-dll <path>]
                                        [--patterns <patterns.json>]
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import struct
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from lib.fentanyl_paths import dota_game_bin_dir as _dota_game_bin_dir

DEFAULT_PATTERNS = REPO_ROOT / "source2-dump" / "patterns.json"


def _default_client_dll() -> Path | None:
    game_bin = _dota_game_bin_dir()
    if game_bin is not None:
        return game_bin / "client.dll"
    return None

DEFAULT_CLIENT_DLL = _default_client_dll()
DOC_SHA256 = "168a577bca2ae36008a4787c1bd4b51bff42508b4b09feeb8251a4a1051c47c7"

# name -> (documented anchor RVA, expected displacement, documented cluster)
# Anchor RVAs come from docs/ida_contracts/entity_system.md section 9.2;
# the cluster is the instruction sequence that must stay intact.
# 7004 (SR 11300839): cluster moved vs 6996 (unique pattern matches at
# 0x5C6222/0x5C6241/0x5C6250, same bytes and displacements, preflight
# VERIFIED). 6996 anchors were 0x50C912/0x50C931/0x50C940.
ENTITY_FIXTURES = {
    "EntityChunkTableDisp": (
        0x5C6222,
        0x10,
        "C1 FA 09 83 FA 3F",
        "index >> 9 ; cmp chunk, 0x3F",
    ),
    "EntityIdentityStride": (
        0x5C6241,
        0x70,
        "81 E1 FF 01 00 00 48 6B C9 70",
        "index & 0x1FF ; imul stride, 0x70",
    ),
    "EntityIdentityHandleDisp": (
        0x5C6250,
        0x10,
        "8B 49 10 81 E1 FF 7F 00 00",
        "handle at +0x10 ; index mask 0x7FFF",
    ),
}


class PeImage:
    """Minimal PE parser: only what the scanner needs, no third-party deps."""

    def __init__(self, path: Path) -> None:
        self.path = path
        self.data = path.read_bytes()
        if len(self.data) < 0x40 or self.data[:2] != b"MZ":
            raise ValueError(f"{path} is not a PE file")
        e_lfanew = struct.unpack_from("<I", self.data, 0x3C)[0]
        if self.data[e_lfanew : e_lfanew + 4] != b"PE\0\0":
            raise ValueError(f"{path} has no PE signature")
        coff = e_lfanew + 4
        machine, nsections = struct.unpack_from("<HH", self.data, coff)
        opt_size = struct.unpack_from("<H", self.data, coff + 16)[0]
        opt = coff + 20
        magic = struct.unpack_from("<H", self.data, opt)[0]
        if magic not in (0x10B, 0x20B):
            raise ValueError(f"unsupported optional header magic {magic:#x}")
        self.image_base = (
            struct.unpack_from("<Q", self.data, opt + 24)[0]
            if magic == 0x20B
            else struct.unpack_from("<I", self.data, opt + 28)[0]
        )
        self.size_of_image = struct.unpack_from("<I", self.data, opt + 56)[0]
        self.machine = machine
        self.sections: list[tuple[str, int, int, int, int]] = []
        section_table = opt + opt_size
        for index in range(nsections):
            off = section_table + index * 40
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


def parse_ida_pattern(text: str) -> tuple[bytes, bytes]:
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


def scan_sections(pe: PeImage, values: bytes, mask: bytes) -> list[tuple[int, str]]:
    """Return (rva, section name) for every match inside a raw-backed section."""
    hits: list[tuple[int, str]] = []
    size = len(values)
    for name, vaddr, _vsize, raddr, rsize in pe.sections:
        blob = pe.data[raddr : raddr + rsize]
        if len(blob) < size:
            continue
        first = values[0]
        pos = blob.find(bytes([first]))
        while pos >= 0:
            if all(not mask[j] or blob[pos + j] == values[j] for j in range(size)):
                hits.append((vaddr + pos, name))
            pos = blob.find(bytes([first]), pos + 1)
    return hits


def wildcard_width(tokens: list[str], offset: int) -> int:
    if offset < 0 or offset >= len(tokens) or tokens[offset] != "??":
        raise ValueError(f"disp_offset {offset} is not a wildcard")
    width = 0
    while offset + width < len(tokens) and tokens[offset + width] == "??":
        width += 1
    if width not in (1, 4):
        raise ValueError(f"unsupported displacement width {width}")
    return width


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--client-dll",
        type=Path,
        default=(
            Path(os.environ["FENTANYL_CLIENT_DLL"])
            if os.environ.get("FENTANYL_CLIENT_DLL")
            else DEFAULT_CLIENT_DLL
        ),
    )
    parser.add_argument("--patterns", type=Path, default=DEFAULT_PATTERNS)
    args = parser.parse_args()

    if args.client_dll is None or not args.client_dll.is_file():
        print(
            f"ERROR: client.dll not found: {args.client_dll} "
            "(set --client-dll, FENTANYL_CLIENT_DLL, FENTANYL_STEAM_DOTA_DIR "
            "or FENTANYL_DOTA2_BIN_DIR)",
            file=sys.stderr,
        )
        return 2
    try:
        entries = {
            entry["name"]: entry
            for entry in json.loads(args.patterns.read_text(encoding="utf-8")).get(
                "entries", []
            )
            if entry.get("name") in ENTITY_FIXTURES
            and entry.get("game", "dota2") == "dota2"
        }
    except (OSError, json.JSONDecodeError, KeyError) as exc:
        print(f"ERROR: cannot read {args.patterns}: {exc}", file=sys.stderr)
        return 1
    missing = sorted(set(ENTITY_FIXTURES) - set(entries))
    if missing:
        print(f"ERROR: patterns.json is missing: {', '.join(missing)}", file=sys.stderr)
        return 1

    try:
        pe = PeImage(args.client_dll)
    except (OSError, ValueError, struct.error) as exc:
        print(f"ERROR: cannot parse {args.client_dll}: {exc}", file=sys.stderr)
        return 1

    digest = hashlib.sha256(pe.data).hexdigest()
    print(f"client.dll: {args.client_dll}")
    print(f"  size={len(pe.data)} sha256={digest}")
    if digest != DOC_SHA256:
        print(
            f"  WARNING: build differs from docs/ida_contracts/entity_system.md "
            f"({DOC_SHA256}); anchor checks below are authoritative"
        )

    failures: list[str] = []
    for name, (anchor, expected, cluster_hex, meaning) in ENTITY_FIXTURES.items():
        entry = entries[name]
        pattern = str(entry.get("pattern", ""))
        if not pattern:
            failures.append(f"{name}: patterns.json has no pattern")
            continue
        tokens = pattern.split()
        try:
            values, mask = parse_ida_pattern(pattern)
            disp_offset = int(entry["disp_offset"])
            width = wildcard_width(tokens, disp_offset)
        except (ValueError, KeyError) as exc:
            failures.append(f"{name}: invalid patterns.json entry ({exc})")
            continue

        hits = scan_sections(pe, values, mask)
        if len(hits) != 1:
            locations = ", ".join(f"{section}+0x{rva:X}" for rva, section in hits[:8])
            failures.append(
                f"{name}: expected exactly 1 match, got {len(hits)} "
                f"({locations or 'none'})"
            )
            continue

        rva, section = hits[0]
        if rva != anchor:
            failures.append(
                f"{name}: unique match is {section}+0x{rva:X}, "
                f"documented anchor is 0x{anchor:X}"
            )
            continue

        cluster = bytes.fromhex(cluster_hex)
        actual_cluster = pe.read_rva(anchor, len(cluster))
        if actual_cluster != cluster:
            failures.append(
                f"{name}: cluster at 0x{anchor:X} is "
                f"{actual_cluster.hex(' ') if actual_cluster else 'unreadable'}, "
                f"expected {cluster_hex}"
            )
            continue

        disp_bytes = pe.read_rva(rva, disp_offset + width)
        if disp_bytes is None:
            failures.append(f"{name}: displacement bytes are outside the image")
            continue
        value = (
            disp_bytes[disp_offset]
            if width == 1
            else struct.unpack_from("<I", disp_bytes, disp_offset)[0]
        )
        expect_json = entry.get("expect")
        if expect_json is not None and int(expect_json) != expected:
            failures.append(
                f"{name}: patterns.json expect={int(expect_json)} disagrees with "
                f"documented {expected:#x}"
            )
            continue
        if value != expected:
            failures.append(
                f"{name}: displacement at {section}+0x{rva:X} is {value:#x}, "
                f"expected {expected:#x}"
            )
            continue

        print(f"  OK {name}: {section}+0x{rva:X} disp={value:#x} ({meaning})")

    if failures:
        for failure in failures:
            print(f"  FAIL {failure}", file=sys.stderr)
        return 1
    print("entity patterns OK: unique match, documented anchor, expected displacement")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
