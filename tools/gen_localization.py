#!/usr/bin/env python3
"""Offline display-name localization codegen from the Dota 2 VPK.

Reads ``resource/localization/abilities_english.txt`` and
``resource/localization/dota_english.txt`` from ``pak01_dir.vpk`` and emits
``host/include/generated/localization.gen.hpp``: a sorted, host-only lookup
table ``host::loc::Find(Hash32) -> string_view`` used by the
``Localizer_*`` host functions. No ABI change, no SDK/generated changes.

Only keys with the prefixes ``DOTA_Tooltip_ability_``,
``DOTA_Tooltip_Ability_`` and ``npc_dota_hero_`` are collected (display
names only; descriptions ride along only if they share a prefix and are
ASCII -- lookups always target the exact display-name token).
Non-ASCII values are skipped (counted). Duplicate keys: last wins.
Duplicate hashes (FNV-1a 32 collision): last wins.

CLI:
  python tools/gen_localization.py [--vpk <dir-with-pak01_dir.vpk>]
                                   [--out <header-path>]

Missing VPK / missing archives: warn to stderr and exit 0 without touching
the output, so `just regen` never breaks on machines without Dota installed.
"""

from __future__ import annotations

import argparse
import os
import re
import struct
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

WANTED_FILES = (
    "resource/localization/abilities_english.txt",
    "resource/localization/dota_english.txt",
)

KEY_PREFIXES = (
    "DOTA_Tooltip_ability_",
    "DOTA_Tooltip_Ability_",
    "npc_dota_hero_",
)

# Spot-check tokens; reported, never fatal.
REQUIRED_TOKENS = (
    "DOTA_Tooltip_ability_lion_finger_of_death",
    "DOTA_Tooltip_Ability_item_blink",
    "npc_dota_hero_lina:n",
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


def _read_vpk_texts(vpk_dir: Path) -> dict[str, str]:
    data = (vpk_dir / "pak01_dir.vpk").read_bytes()
    if len(data) < 12:
        return {}
    sig, ver, tree_size = struct.unpack_from("<III", data, 0)
    if sig != 0x55AA1234:
        return {}
    p = 12 + (16 if ver == 2 else 0)
    tree_end = min(len(data), p + tree_size)

    def read_str(pos: int) -> tuple[str, int]:
        end = data.index(b"\x00", pos)
        return data[pos:end].decode("utf-8", "ignore"), end + 1

    entries: dict[str, tuple[int, int, int, bytes]] = {}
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
                if full in WANTED_FILES:
                    entries[full] = (arch, off, length, pre)

    texts: dict[str, str] = {}
    for full in WANTED_FILES:
        if full not in entries:
            print("WARN: %s not found in VPK tree" % full, file=sys.stderr)
            continue
        arch, off, length, pre = entries[full]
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
    return texts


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


def _render_header(by_hash: dict[int, tuple[str, str]]) -> str:
    lines: list[str] = []
    lines.append("// Auto-generated by tools/gen_localization.py. Do not edit.")
    lines.append("// Offline display-name table parsed from the Dota 2 VPK")
    lines.append("// (resource/localization/{abilities,dota}_english.txt).")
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
    n = len(by_hash)
    lines.append("inline constexpr std::array<Entry, %d> kEntries = {" % n)
    if n == 0:
        lines[-1] += "};"
    else:
        lines.append("{")
        for h in sorted(by_hash):
            _, text = by_hash[h]
            lines.append('    {0x%08xu, "%s"},' % (h, _cpp_escape(text)))
        lines.append("}};")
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
    lines.append("}  // namespace host::loc")
    lines.append("")
    return "\n".join(lines)


def main() -> int:
    ap = argparse.ArgumentParser(description="Generate host localization header from VPK")
    ap.add_argument("--vpk", default="", help="dir containing pak01_dir.vpk")
    ap.add_argument(
        "--out",
        default=str(REPO_ROOT / "host" / "include" / "generated" / "localization.gen.hpp"),
        help="output header path",
    )
    args = ap.parse_args()

    explicit = Path(args.vpk).expanduser() if args.vpk else None
    vpk_dir = resolve_vpk_dir(explicit)
    if vpk_dir is None:
        print(
            "WARN: pak01_dir.vpk not found (--vpk, $FENTANYL_VPK_DIR, Steam); "
            "leaving existing header untouched",
            file=sys.stderr,
        )
        return 0

    texts = _read_vpk_texts(vpk_dir)
    if not texts:
        print("WARN: no localization files readable; output untouched", file=sys.stderr)
        return 0

    collected: dict[str, str] = {}
    for full in WANTED_FILES:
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

    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    header = _render_header(by_hash)
    out_path.write_text(header, encoding="utf-8", newline="\n")

    print("vpk=%s" % vpk_dir)
    print(
        "collected=%d skipped_non_ascii=%d skipped_empty=%d hash_collisions=%d entries=%d"
        % (len(collected), skipped_non_ascii, skipped_empty, collisions, len(by_hash))
    )
    for tok in REQUIRED_TOKENS:
        print(
            "token %-55s hash=0x%08x present=%s"
            % (tok, fnv1a_32(tok), fnv1a_32(tok) in by_hash)
        )
    print("wrote %s (%d bytes)" % (out_path, out_path.stat().st_size))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
