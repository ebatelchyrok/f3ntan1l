#!/usr/bin/env python3
"""Offline game-event codegen from the Dota 2 VPK.

Reads ``resource/game.gameevents`` from ``pak01_dir.vpk`` and emits
``host/include/generated/game_events.gen.hpp``: a sorted, host-only lookup
table ``host::game_events`` of game events with their key names/types
(``GameEventId`` hash + per-key hashes). No ABI change, no host wiring --
generation only.

The VPK directory walk and the KeyValues parser are copied from
``tools/gen_localization.py`` (same file layout, same warn+skip policy)
so this generator stays self-contained.

CLI:
  python tools/gen_game_events.py [--vpk <dir-with-pak01_dir.vpk>]
                                  [--out <header-path>]

Missing VPK / missing archive / missing gameevents file: warn to stderr and
exit 0 without touching the output, so `just regen` never breaks on machines
without Dota installed.
"""

from __future__ import annotations

import argparse
import os
import re
import struct
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

WANTED_FILE = "resource/game.gameevents"

# Spot-check events; reported, never fatal.
REQUIRED_EVENTS = (
    "dota_combatlog",
    "player_connect",
    "dota_game_state_change",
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
    # Copied from tools/gen_localization.py: tokenizes quoted/unquoted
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


def _read_vpk_file(vpk_dir: Path, wanted: str) -> str | None:
    # Copied from tools/gen_localization.py (single-file variant): walks the
    # pak01_dir.vpk tree, then pulls the blob from the right archive.
    data = (vpk_dir / "pak01_dir.vpk").read_bytes()
    if len(data) < 12:
        return None
    sig, ver, tree_size = struct.unpack_from("<III", data, 0)
    if sig != 0x55AA1234:
        return None
    p = 12 + (16 if ver == 2 else 0)
    tree_end = min(len(data), p + tree_size)

    def read_str(pos: int) -> tuple[str, int]:
        end = data.index(b"\x00", pos)
        return data[pos:end].decode("utf-8", "ignore"), end + 1

    target: tuple[int, int, int, bytes] | None = None
    pp = p
    while pp < tree_end:
        ext, pp = read_str(pp)
        if not ext:
            break
        while pp < tree_end:
            path, pp = read_str(pp)
            if not path:
                break
            while pp < tree_end:
                name, pp = read_str(pp)
                if not name:
                    break
                _, preload, arch, off, length, _ = struct.unpack_from(
                    "<IHHIIH", data, pp
                )
                pp += 18
                pre = data[pp : pp + preload] if preload else b""
                pp += preload
                if "%s/%s.%s" % (path, name, ext) == wanted:
                    target = (arch, off, length, pre)
                    pp = tree_end
                    break
    if target is None:
        print("WARN: %s not found in VPK tree" % wanted, file=sys.stderr)
        return None
    arch, off, length, pre = target
    blob = bytes(pre)
    if arch != 0x7FFF:
        arch_path = vpk_dir / ("pak01_%03d.vpk" % arch)
        if not arch_path.exists():
            print(
                "WARN: archive %s missing, skipping %s" % (arch_path.name, wanted),
                file=sys.stderr,
            )
            return None
        with arch_path.open("rb") as af:
            af.seek(off)
            blob += af.read(length)
    return blob.decode("utf-8", "ignore")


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


def _render_header(events: dict[str, list[tuple[str, str]]]) -> str:
    # events: name -> sorted [(key, type)]; outer dict sorted by event id.
    by_id = sorted(((fnv1a_32(name), name) for name in events))
    total_keys = sum(len(events[name]) for _, name in by_id)
    lines: list[str] = []
    lines.append("// Auto-generated by tools/gen_game_events.py. Do not edit.")
    lines.append("// Offline game-event table parsed from the Dota 2 VPK")
    lines.append("// (%s)." % WANTED_FILE)
    lines.append("// Host-only; not part of the plugin ABI.")
    lines.append("#pragma once")
    lines.append("")
    lines.append("#include <array>")
    lines.append("#include <cstdint>")
    lines.append("#include <string_view>")
    lines.append("")
    lines.append("namespace host::game_events {")
    lines.append("")
    lines.append("struct Key {")
    lines.append("    uint32_t event_id;  // FNV-1a of the event name")
    lines.append("    uint32_t key_hash;  // FNV-1a of the key name")
    lines.append("    const char* name;")
    lines.append("    const char* type;  // gameevents value type: string/bool/byte/...")
    lines.append("};")
    lines.append("")
    lines.append("struct Event {")
    lines.append("    uint32_t id;  // FNV-1a of the event name (GameEventId)")
    lines.append("    const char* name;")
    lines.append("    uint32_t key_begin;  // index into kKeys")
    lines.append("    uint32_t key_count;")
    lines.append("};")
    lines.append("")
    lines.append("constexpr uint32_t Hash(std::string_view text) noexcept {")
    lines.append("    uint32_t h = 2166136261u;")
    lines.append("    for (char c : text) {")
    lines.append("        h ^= static_cast<uint8_t>(c);")
    lines.append("        h *= 16777619u;")
    lines.append("    }")
    lines.append("    return h;")
    lines.append("}")
    lines.append("")
    n_ev = len(by_id)
    lines.append("inline constexpr std::array<Event, %d> kEvents = {" % n_ev)
    if n_ev == 0:
        lines[-1] += "};"
    else:
        lines.append("{")
        offset = 0
        for eid, name in by_id:
            count = len(events[name])
            lines.append(
                '    {0x%08xu, "%s", %du, %du},'
                % (eid, _cpp_escape(name), offset, count)
            )
            offset += count
        lines.append("}};")
    lines.append("")
    lines.append("inline constexpr std::array<Key, %d> kKeys = {" % total_keys)
    if total_keys == 0:
        lines[-1] += "};"
    else:
        lines.append("{")
        for eid, name in by_id:
            for key, typ in events[name]:
                lines.append(
                    '    {0x%08xu, 0x%08xu, "%s", "%s"},'
                    % (eid, fnv1a_32(key), _cpp_escape(key), _cpp_escape(typ))
                )
        lines.append("}};")
    lines.append("")
    lines.append("constexpr const Event* FindEvent(uint32_t id) noexcept {")
    lines.append("    size_t lo = 0;")
    lines.append("    size_t hi = kEvents.size();")
    lines.append("    while (lo < hi) {")
    lines.append("        const size_t mid = lo + (hi - lo) / 2;")
    lines.append("        if (kEvents[mid].id < id) {")
    lines.append("            lo = mid + 1;")
    lines.append("        } else if (id < kEvents[mid].id) {")
    lines.append("            hi = mid;")
    lines.append("        } else {")
    lines.append("            return &kEvents[mid];")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append("}  // namespace host::game_events")
    lines.append("")
    return "\n".join(lines)


def main() -> int:
    ap = argparse.ArgumentParser(description="Generate host game-events header from VPK")
    ap.add_argument("--vpk", default="", help="dir containing pak01_dir.vpk")
    ap.add_argument(
        "--out",
        default=str(REPO_ROOT / "host" / "include" / "generated" / "game_events.gen.hpp"),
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

    text = _read_vpk_file(vpk_dir, WANTED_FILE)
    if not text:
        print("WARN: gameevents file not readable; output untouched", file=sys.stderr)
        return 0

    root = _parse_kv_text(text)
    section = root.get("gameevents")
    if not isinstance(section, dict) or not section:
        print(
            "WARN: no 'gameevents' section in %s; output untouched" % WANTED_FILE,
            file=sys.stderr,
        )
        return 0

    events: dict[str, list[tuple[str, str]]] = {}
    skipped = 0
    for name, keys in section.items():
        if not isinstance(keys, dict):
            skipped += 1
            continue
        pairs = sorted(
            (str(k), str(v)) for k, v in keys.items() if isinstance(v, str)
        )
        events[str(name)] = pairs

    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(_render_header(events), encoding="utf-8", newline="\n")

    print("vpk=%s" % vpk_dir)
    print(
        "events=%d keys=%d skipped_non_dict=%d"
        % (len(events), sum(len(v) for v in events.values()), skipped)
    )
    for tok in REQUIRED_EVENTS:
        print(
            "event %-28s id=0x%08x present=%s"
            % (tok, fnv1a_32(tok), tok in events)
        )
    print("wrote %s (%d bytes)" % (out_path, out_path.stat().st_size))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
