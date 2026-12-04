#!/usr/bin/env python3
"""Offline game-event codegen from the Dota 2 VPK.

Reads ``resource/game.gameevents`` from ``pak01_dir.vpk`` and emits
``host/include/generated/game_events.gen.hpp``: a sorted, host-only lookup
table ``host::game_events`` of game events with their key names/types
(``GameEventId`` hash + per-key hashes). No ABI change, no host wiring --
generation only. Also emits the plugin-side typed header
``sdk/include/dota/generated/game_events.gen.hpp`` (``dota::game_events``)
from the same table: ``GameEventId`` / ``GameEventKey`` / ``GameEventKeyType``
enums, sorted ``kGameEventKeys`` spec table and constexpr lookups; plus
``sdk/include/dota/generated/game_event_payloads.gen.hpp``
(``dota::events::payload``) with typed ``View`` wrappers for PAYLOAD_EVENTS
(top-40 events by frequency/usefulness).

The VPK directory walk and the KeyValues parser are copied from
``tools/gen/gen_localization.py`` (same file layout, same warn+skip policy)
so this generator stays self-contained.

CLI:
  python tools/gen/gen_game_events.py [--vpk <dir-with-pak01_dir.vpk>]
                                  [--out <header-path>]
                                  [--sdk-out <sdk-header-path>]

If no VPK is available, the table is reconstructed from the existing host
header (bootstrap mode) so the SDK header is still refreshed.
Missing VPK / missing archive / missing gameevents file with no host header
to bootstrap from: warn to stderr and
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

REPO_ROOT = Path(__file__).resolve().parents[2]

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


def _read_vpk_file(vpk_dir: Path, wanted: str) -> str | None:
    # Copied from tools/gen/gen_localization.py (single-file variant): walks the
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


def _render_header(
    events: dict[str, list[tuple[str, str]]],
    source: str = "VPK %s" % "resource/game.gameevents",
) -> str:
    # events: name -> sorted [(key, type)]; outer dict sorted by event id.
    by_id = sorted(((fnv1a_32(name), name) for name in events))
    total_keys = sum(len(events[name]) for _, name in by_id)
    lines: list[str] = []
    lines.append("// Auto-generated by tools/gen/gen_game_events.py. Do not edit.")
    lines.append("// Offline game-event table, source: %s." % source)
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
    lines.append(
        "    const char* type;  // gameevents value type: string/bool/byte/..."
    )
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


# ---------------------------------------------------------------------------
# Plugin-side typed header (sdk/include/dota/generated/game_events.gen.hpp)
# ---------------------------------------------------------------------------

SDK_OUT_DEFAULT = (
    REPO_ROOT / "sdk" / "include" / "dota" / "generated" / "game_events.gen.hpp"
)

PAYLOAD_OUT_DEFAULT = (
    REPO_ROOT / "sdk" / "include" / "dota" / "generated" / "game_event_payloads.gen.hpp"
)

# Every event gets a typed payload view (codegen increment B3). The tuple
# below is the curated high-frequency subset used by docs/examples only; it
# no longer limits generation. Unknown names are still tolerated elsewhere.
PAYLOAD_EVENTS: tuple[str, ...] = (
    "dota_player_kill",
    "dota_player_killed",
    "dota_player_gained_level",
    "dota_player_learned_ability",
    "dota_item_purchased",
    "item_purchased",
    "dota_rune_pickup",
    "dota_rune_activated_server",
    "dota_rune_spotted",
    "dota_rune_deny",
    "dota_roshan_kill",
    "dota_barracks_kill",
    "dota_tower_kill",
    "dota_tower_deny",
    "dota_courier_lost",
    "dota_courier_respawned",
    "dota_chat_event",
    "dota_chat_kill_streak",
    "dota_chat_first_blood",
    "dota_bounty",
    "dota_combatlog",
    "entity_hurt",
    "last_hit",
    "dota_player_deny",
    "dota_team_kill_credit",
    "dota_assist_earned",
    "dota_glyph_used",
    "dota_item_used",
    "dota_item_picked_up",
    "dota_item_combined",
    "dota_item_purchase",
    "dota_buyback",
    "bought_back",
    "dota_player_pick_hero",
    "dota_player_used_ability",
    "dota_player_begin_cast",
    "dota_non_player_used_ability",
    "dota_ability_channel_finished",
    "dota_ward_killed",
    "dota_miniboss_kill",
)

# gameevents value-type string -> GameEventKeyType enumerator.
# `int` (32-bit Source field) shares `Long`; `player_controller` shares
# `Player`. Anything else maps to `None` and is reported, never silent.
TYPE_MAP: dict[str, str] = {
    "string": "String",
    "bool": "Bool",
    "byte": "Byte",
    "short": "Short",
    "long": "Long",
    "float": "Float",
    "uint64": "UInt64",
    "player": "Player",
    "int": "Long",
    "player_controller": "Player",
}

CPP_KEYWORDS = frozenset(
    """
    alignas alignof and and_eq asm auto bitand bitor bool break case catch char
    char8_t char16_t char32_t class compl concept const consteval constexpr
    constinit const_cast continue co_await co_return co_yield decltype default
    delete do double dynamic_cast else enum explicit export extern false float
    for friend goto if inline int long mutable namespace new noexcept not
    not_eq nullptr operator or or_eq private protected public register
    reinterpret_cast requires return short signed sizeof static static_assert
    static_cast struct switch template this thread_local throw true try typedef
    typeid typename union unsigned using virtual void volatile wchar_t while
    xor xor_eq
    """.split()
)


def _pascal_case(name: str) -> str:
    parts = re.split(r"[^0-9A-Za-z]+", name)
    out = "".join(p[:1].upper() + p[1:] for p in parts if p)
    return out or "_"


def _dedup_idents(want: dict[str, str]) -> dict[str, str]:
    # want: original name -> desired identifier. Returns original -> unique
    # identifier, deterministic: originals processed in sorted order.
    used: set[str] = set()
    result: dict[str, str] = {}
    for original in sorted(want):
        base = want[original] or "_"
        if base[:1].isdigit():
            base = "_" + base
        if base in CPP_KEYWORDS:
            base += "_"
        ident = base
        suffix = 2
        while ident in used:
            ident = "%s_%d" % (base, suffix)
            suffix += 1
        used.add(ident)
        result[original] = ident
    return result


def _sdk_idents(
    events: dict[str, list[tuple[str, str]]],
) -> tuple[
    list[tuple[int, str]],
    list[str],
    dict[str, str],
    dict[str, str],
]:
    # Shared identifier assignment for the plugin-side headers so
    # game_events.gen.hpp and game_event_payloads.gen.hpp always agree.
    by_id = sorted((fnv1a_32(name), name) for name in events)
    key_names = sorted({key for pairs in events.values() for key, _ in pairs})
    event_idents = _dedup_idents({name: _pascal_case(name) for name in events})
    key_idents = _dedup_idents({key: _pascal_case(key) for key in key_names})
    return by_id, key_names, event_idents, key_idents


def _render_sdk_header(
    events: dict[str, list[tuple[str, str]]],
    source: str = "VPK %s" % "resource/game.gameevents",
) -> str:
    # events: name -> sorted [(key, type)].
    by_id, key_names, event_idents, key_idents = _sdk_idents(events)

    # Deterministic collision guards: FNV-1a must stay injective here.
    seen_event_hashes: dict[int, str] = {}
    for eid, name in by_id:
        if eid in seen_event_hashes:
            raise ValueError(
                "FNV-1a collision: %r and %r share 0x%08x"
                % (seen_event_hashes[eid], name, eid)
            )
        seen_event_hashes[eid] = name
    seen_key_hashes: dict[int, str] = {}
    for key in key_names:
        h = fnv1a_32(key)
        if h in seen_key_hashes:
            raise ValueError(
                "FNV-1a collision: %r and %r share 0x%08x"
                % (seen_key_hashes[h], key, h)
            )
        seen_key_hashes[h] = key

    unknown_types = sorted(
        {typ for pairs in events.values() for _, typ in pairs if typ not in TYPE_MAP}
    )
    for typ in unknown_types:
        print(
            "WARN: unmapped gameevents type %r -> GameEventKeyType::None" % typ,
            file=sys.stderr,
        )

    specs: list[tuple[int, int, str, str, str]] = []  # (eid, khash, type, ev, key)
    for eid, name in by_id:
        for key, typ in events[name]:
            specs.append((eid, fnv1a_32(key), TYPE_MAP.get(typ, "None"), name, key))
    specs.sort(key=lambda s: (s[0], s[1]))

    lines: list[str] = []
    lines.append("// Auto-generated by tools/gen/gen_game_events.py. Do not edit.")
    lines.append("// Typed game-event ids/keys, source: %s." % source)
    lines.append("// Plugin ABI surface: all constexpr, no dynamic init, COFF-safe.")
    lines.append("#pragma once")
    lines.append("")
    lines.append("#include <array>")
    lines.append("#include <cstdint>")
    lines.append("#include <string_view>")
    lines.append("")
    lines.append("namespace dota::game_events {")
    lines.append("")
    lines.append("enum class GameEventId : uint32_t {")
    for eid, name in by_id:
        lines.append('    %s = 0x%08xu,  // "%s"' % (event_idents[name], eid, name))
    lines.append("};")
    lines.append("")
    lines.append("enum class GameEventKey : uint32_t {")
    for key in key_names:
        lines.append(
            '    %s = 0x%08xu,  // "%s"' % (key_idents[key], fnv1a_32(key), key)
        )
    lines.append("};")
    lines.append("")
    lines.append("enum class GameEventKeyType : uint8_t {")
    lines.append("    None = 0,")
    lines.append("    String = 1,")
    lines.append("    Bool = 2,")
    lines.append("    Byte = 3,")
    lines.append("    Short = 4,")
    lines.append("    Long = 5,")
    lines.append("    Float = 6,")
    lines.append("    UInt64 = 7,")
    lines.append("    Player = 8,")
    lines.append("};")
    lines.append("")
    lines.append("struct GameEventKeySpec {")
    lines.append("    uint32_t event_id;")
    lines.append("    uint32_t key_hash;")
    lines.append("    GameEventKeyType type;")
    lines.append("};")
    lines.append("")
    lines.append(
        "inline constexpr std::array<GameEventKeySpec, %d> kGameEventKeys = {"
        % len(specs)
    )
    if not specs:
        lines[-1] += "};"
    else:
        lines.append("{")
        for eid, khash, typ, ev_name, key_name in specs:
            lines.append(
                "    {0x%08xu, 0x%08xu, GameEventKeyType::%s},  // %s / %s"
                % (eid, khash, typ, ev_name, key_name)
            )
        lines.append("}};")
    lines.append("")
    lines.append("struct GameEventNameEntry {")
    lines.append("    GameEventId id;")
    lines.append("    const char* name;")
    lines.append("};")
    lines.append("")
    lines.append(
        "inline constexpr std::array<GameEventNameEntry, %d> kGameEventNames = {"
        % len(by_id)
    )
    if not by_id:
        lines[-1] += "};"
    else:
        lines.append("{")
        for eid, name in by_id:
            lines.append(
                '    {GameEventId::%s, "%s"},' % (event_idents[name], _cpp_escape(name))
            )
        lines.append("}};")
    lines.append("")
    lines.append("struct GameEventKeyNameEntry {")
    lines.append("    GameEventKey key;")
    lines.append("    const char* name;")
    lines.append("};")
    lines.append("")
    lines.append(
        "inline constexpr std::array<GameEventKeyNameEntry, %d> kGameEventKeyNames = {"
        % len(key_names)
    )
    if not key_names:
        lines[-1] += "};"
    else:
        lines.append("{")
        for key in key_names:
            lines.append(
                '    {GameEventKey::%s, "%s"},' % (key_idents[key], _cpp_escape(key))
            )
        lines.append("}};")
    lines.append("")
    lines.append(
        "constexpr const GameEventKeySpec* FindGameEventKey(GameEventId event,"
    )
    lines.append(
        "                                                 GameEventKey key) noexcept {"
    )
    lines.append("    const uint32_t want_event = static_cast<uint32_t>(event);")
    lines.append("    const uint32_t want_key = static_cast<uint32_t>(key);")
    lines.append("    for (const auto& spec : kGameEventKeys) {")
    lines.append(
        "        if (spec.event_id == want_event && spec.key_hash == want_key)"
    )
    lines.append("            return &spec;")
    lines.append("    }")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append(
        "constexpr std::string_view GameEventName(GameEventId event) noexcept {"
    )
    lines.append("    for (const auto& entry : kGameEventNames) {")
    lines.append("        if (entry.id == event)")
    lines.append("            return std::string_view(entry.name);")
    lines.append("    }")
    lines.append("    return std::string_view{};")
    lines.append("}")
    lines.append("")
    lines.append(
        "constexpr std::string_view GameEventKeyName(GameEventKey key) noexcept {"
    )
    lines.append("    for (const auto& entry : kGameEventKeyNames) {")
    lines.append("        if (entry.key == key)")
    lines.append("            return std::string_view(entry.name);")
    lines.append("    }")
    lines.append("    return std::string_view{};")
    lines.append("}")
    lines.append("")
    lines.append("}  // namespace dota::game_events")
    lines.append("")
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# Typed payload views (sdk/include/dota/generated/game_event_payloads.gen.hpp)
# ---------------------------------------------------------------------------

# Method names that would collide with View members get a trailing underscore.
_PAYLOAD_MEMBER_GUARD = frozenset({"Valid", "Entity", "From", "View", "Raw"})


def _payload_method_ident(key_ident: str) -> str:
    if key_ident in _PAYLOAD_MEMBER_GUARD:
        return key_ident + "_"
    return key_ident


def _render_payload_header(
    events: dict[str, list[tuple[str, str]]],
    source: str = "VPK %s" % "resource/game.gameevents",
) -> str:
    # Emits dota::events::payload::<EventPascal>::View for EVERY game event in
    # the table (see type map below for value decoding). Events with no keys
    # still get a View (identity + Entity only) so the payload namespace is a
    # complete mirror of GameEventId.
    by_id, _key_names, event_idents, key_idents = _sdk_idents(events)
    missing = [name for name in events if name not in event_idents]
    if missing:
        raise ValueError("unidentified events: %r" % missing[:5])

    selected = sorted(events, key=lambda n: event_idents[n])
    if len(selected) != len(by_id):
        raise ValueError(
            "payload coverage mismatch: %d events vs %d ids"
            % (len(selected), len(by_id))
        )

    lines: list[str] = []
    lines.append("// Auto-generated by tools/gen/gen_game_events.py. Do not edit.")
    lines.append("// Source: %s." % source)
    lines.append(
        "// Typed payload views over GameEventExAbi for all %d Dota game events"
        % len(selected)
    )
    lines.append(
        "// (%d key slots, %d distinct keys). Use payload::ViewFor<GameEventId::X>::Type"
        % (sum(len(v) for v in events.values()), len(key_idents))
    )
    lines.append("// or events::From<payload::DotaPlayerKill::View>(view).")
    lines.append("// Plugin ABI surface: all constexpr/inline, no dynamic init,")
    lines.append("// no strings, no CRT, COFF-safe. No new ABI: views only read")
    lines.append("// GameEventExAbi payloads posted through the existing Ex ring.")
    lines.append("#pragma once")
    lines.append("")
    lines.append("#include <cstdint>")
    lines.append("#include <type_traits>")
    lines.append("")
    lines.append('#include "dota/generated/game_events.gen.hpp"')
    lines.append('#include "dota/types.hpp"')
    lines.append('#include "fn/core_stl.hpp"')
    lines.append("")
    lines.append("namespace dota::events::payload {")
    lines.append("")
    lines.append("// game_events enums live in dota::game_events; events.hpp only")
    lines.append("// re-exports them after this header, so import them here.")
    lines.append("using game_events::GameEventId;")
    lines.append("using game_events::GameEventKey;")
    lines.append("using game_events::GameEventKeyType;")
    lines.append("")
    lines.append("namespace detail {")
    lines.append("")
    lines.append("constexpr const GameEventValueAbi* FindPayloadSlot(")
    lines.append("    const GameEventExAbi* ev, GameEventKey key) noexcept {")
    lines.append("    if (ev == nullptr)")
    lines.append("        return nullptr;")
    lines.append("    const uint32_t want = static_cast<uint32_t>(key);")
    lines.append("    uint8_t n = ev->value_count;")
    lines.append("    if (n > kMaxGameEventValues)")
    lines.append("        n = kMaxGameEventValues;")
    lines.append("    for (uint8_t k = 0; k < n; ++k) {")
    lines.append("        if (ev->values[k].key_hash == want)")
    lines.append("            return &ev->values[k];")
    lines.append("    }")
    lines.append("    return nullptr;")
    lines.append("}")
    lines.append("")
    lines.append("constexpr bool IsIntCarried(uint8_t t) noexcept {")
    lines.append("    return t != static_cast<uint8_t>(GameEventKeyType::Float) &&")
    lines.append("           t != static_cast<uint8_t>(GameEventKeyType::String) &&")
    lines.append("           t != static_cast<uint8_t>(GameEventKeyType::None);")
    lines.append("}")
    lines.append("")
    lines.append(
        "inline fn::Option<Hash32> ReadString(const GameEventExAbi* ev,"
        " GameEventKey key) noexcept {"
    )
    lines.append("    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);")
    lines.append("    if (slot == nullptr ||")
    lines.append(
        "        slot->type != static_cast<uint8_t>(GameEventKeyType::String))"
    )
    lines.append("        return {};")
    lines.append("    return fn::Option<Hash32>{static_cast<Hash32>(slot->i)};")
    lines.append("}")
    lines.append("")
    lines.append(
        "inline fn::Option<float> ReadFloat(const GameEventExAbi* ev,"
        " GameEventKey key) noexcept {"
    )
    lines.append("    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);")
    lines.append("    if (slot == nullptr ||")
    lines.append("        slot->type != static_cast<uint8_t>(GameEventKeyType::Float))")
    lines.append("        return {};")
    lines.append("    return fn::Option<float>{slot->f};")
    lines.append("}")
    lines.append("")
    lines.append(
        "inline fn::Option<bool> ReadBool(const GameEventExAbi* ev,"
        " GameEventKey key) noexcept {"
    )
    lines.append("    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);")
    lines.append("    if (slot == nullptr ||")
    lines.append("        slot->type != static_cast<uint8_t>(GameEventKeyType::Bool))")
    lines.append("        return {};")
    lines.append("    return fn::Option<bool>{slot->i != 0};")
    lines.append("}")
    lines.append("")
    lines.append(
        "inline fn::Option<uint8_t> ReadByte(const GameEventExAbi* ev,"
        " GameEventKey key) noexcept {"
    )
    lines.append("    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);")
    lines.append("    if (slot == nullptr ||")
    lines.append("        slot->type != static_cast<uint8_t>(GameEventKeyType::Byte))")
    lines.append("        return {};")
    lines.append("    return fn::Option<uint8_t>{static_cast<uint8_t>(slot->i)};")
    lines.append("}")
    lines.append("")
    lines.append("// short/long/int/uint64/player/player_controller all ride the")
    lines.append("// int64 slot; Float/String/None are rejected instead of aliased.")
    lines.append(
        "inline fn::Option<int64_t> ReadInt(const GameEventExAbi* ev,"
        " GameEventKey key) noexcept {"
    )
    lines.append("    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);")
    lines.append("    if (slot == nullptr || !IsIntCarried(slot->type))")
    lines.append("        return {};")
    lines.append("    return fn::Option<int64_t>{slot->i};")
    lines.append("}")
    lines.append("")
    lines.append("}  // namespace detail")
    lines.append("")

    def _read_expr(typ: str, ident: str) -> str:
        if typ == "string":
            return "detail::ReadString(raw_, k%s)" % ident
        if typ == "float":
            return "detail::ReadFloat(raw_, k%s)" % ident
        if typ == "bool":
            return "detail::ReadBool(raw_, k%s)" % ident
        if typ == "byte":
            return "detail::ReadByte(raw_, k%s)" % ident
        return "detail::ReadInt(raw_, k%s)" % ident

    def _option_type(typ: str) -> str:
        if typ == "string":
            return "fn::Option<Hash32>"
        if typ == "float":
            return "fn::Option<float>"
        if typ == "bool":
            return "fn::Option<bool>"
        if typ == "byte":
            return "fn::Option<uint8_t>"
        return "fn::Option<int64_t>"

    for name in selected:
        ns = event_idents[name]
        pairs = events[name]
        lines.append("namespace %s {" % ns)
        lines.append(
            "inline constexpr GameEventId kEvent = GameEventId::%s;"
            % event_idents[name]
        )
        lines.append("inline constexpr uint32_t kKeyCount = %du;" % len(pairs))
        for key, _typ in pairs:
            ident = key_idents[key]
            lines.append(
                "inline constexpr GameEventKey k%s = GameEventKey::%s;" % (ident, ident)
            )
        lines.append("")
        lines.append("struct View {")
        lines.append("    const GameEventExAbi* raw_ = nullptr;")
        lines.append("    constexpr View() noexcept = default;")
        lines.append("    constexpr explicit View(const GameEventExAbi* raw) noexcept")
        lines.append("        : raw_(raw) {}")
        lines.append(
            "    static constexpr View From(const GameEventExAbi* raw) noexcept {"
        )
        lines.append("        return View(raw);")
        lines.append("    }")
        lines.append("    constexpr bool Valid() const noexcept {")
        lines.append("        return raw_ != nullptr &&")
        lines.append("               raw_->name == static_cast<uint32_t>(kEvent);")
        lines.append("    }")
        lines.append("    constexpr Handle Entity() const noexcept {")
        lines.append("        return raw_ != nullptr ? raw_->entity : Handle{};")
        lines.append("    }")
        for key, typ in pairs:
            ident = key_idents[key]
            method = _payload_method_ident(ident)
            lines.append(
                "    %s %s() const noexcept { return %s; }"
                % (_option_type(typ), method, _read_expr(typ, ident))
            )
        lines.append("};")
        lines.append("")
        lines.append("static_assert(std::is_trivially_copyable_v<View>);")
        lines.append("")
        lines.append("}  // namespace %s" % ns)
        lines.append("")

    # Complete id -> View table: every GameEventId member must resolve.
    lines.append("template <GameEventId Id> struct ViewFor;")
    lines.append("")
    for name in selected:
        ns = event_idents[name]
        lines.append(
            "template <> struct ViewFor<GameEventId::%s> { using Type = %s::View; };"
            % (ns, ns)
        )
    lines.append("")
    lines.append("template <GameEventId Id> using ViewOf = typename ViewFor<Id>::Type;")
    lines.append("")
    lines.append("inline constexpr uint32_t kPayloadEventCount = %du;" % len(selected))
    lines.append(
        "inline constexpr uint32_t kPayloadKeySlotCount = %du;"
        % sum(len(v) for v in events.values())
    )
    lines.append("")
    for name in selected:
        ns = event_idents[name]
        lines.append(
            "static_assert(std::is_same_v<ViewFor<GameEventId::%s>::Type, %s::View>);"
            % (ns, ns)
        )
    lines.append("")
    lines.append("}  // namespace dota::events::payload")
    lines.append("")
    return "\n".join(lines)


def _parse_host_header(path: Path) -> dict[str, list[tuple[str, str]]]:
    # Bootstrap: reconstruct the events table from an existing host header.
    text = path.read_text(encoding="utf-8")
    key_rows = re.findall(
        r'\{0x[0-9a-fA-F]+u,\s*0x[0-9a-fA-F]+u,\s*"((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)"\}',
        text,
    )
    event_rows = re.findall(
        r'\{0x([0-9a-fA-F]+)u,\s*"((?:[^"\\]|\\.)*)",\s*(\d+)u,\s*(\d+)u\}',
        text,
    )
    if not event_rows or not key_rows:
        raise ValueError("no gameevents tables found in %s" % path)
    events: dict[str, list[tuple[str, str]]] = {}
    for _eid_hex, _name, begin_s, count_s in event_rows:
        begin, count = int(begin_s), int(count_s)
        name = _name
        pairs = [(k, t) for k, t in key_rows[begin : begin + count]]
        events[name] = sorted(pairs)
    return events


def main() -> int:
    ap = argparse.ArgumentParser(description="Generate game-events headers from VPK")
    ap.add_argument("--vpk", default="", help="dir containing pak01_dir.vpk")
    ap.add_argument(
        "--out",
        default=str(
            REPO_ROOT / "host" / "include" / "generated" / "game_events.gen.hpp"
        ),
        help="host output header path",
    )
    ap.add_argument(
        "--sdk-out",
        default=str(SDK_OUT_DEFAULT),
        help="plugin-side typed output header path",
    )
    ap.add_argument(
        "--payload-out",
        default=str(PAYLOAD_OUT_DEFAULT),
        help="typed payload views output header path",
    )
    args = ap.parse_args()

    out_path = Path(args.out)
    sdk_out_path = Path(args.sdk_out)
    payload_out_path = Path(args.payload_out)

    explicit = Path(args.vpk).expanduser() if args.vpk else None
    vpk_dir = resolve_vpk_dir(explicit)

    events: dict[str, list[tuple[str, str]]] = {}
    skipped = 0
    from_bootstrap = False
    if vpk_dir is None:
        # Bootstrap mode: reuse the committed host header as the table.
        if out_path.is_file():
            try:
                events = _parse_host_header(out_path)
                from_bootstrap = True
                print(
                    "WARN: pak01_dir.vpk not found (--vpk, $FENTANYL_VPK_DIR, Steam); "
                    "reconstructing table from %s" % out_path,
                    file=sys.stderr,
                )
            except ValueError as exc:
                print("WARN: %s; output untouched" % exc, file=sys.stderr)
                return 0
        else:
            print(
                "WARN: pak01_dir.vpk not found (--vpk, $FENTANYL_VPK_DIR, Steam); "
                "leaving existing headers untouched",
                file=sys.stderr,
            )
            return 0
    else:
        text = _read_vpk_file(vpk_dir, WANTED_FILE)
        if not text:
            print(
                "WARN: gameevents file not readable; output untouched", file=sys.stderr
            )
            return 0

        root = _parse_kv_text(text)
        section = root.get("gameevents")
        if not isinstance(section, dict) or not section:
            print(
                "WARN: no 'gameevents' section in %s; output untouched" % WANTED_FILE,
                file=sys.stderr,
            )
            return 0

        skipped = 0
        skipped = 0
        for name, keys in section.items():
            if not isinstance(keys, dict):
                skipped += 1
                continue
            pairs = sorted(
                (str(k), str(v)) for k, v in keys.items() if isinstance(v, str)
            )
            events[str(name)] = pairs

    source = (
        "BOOTSTRAP (reconstructed from committed header — NOT fresh VPK data)"
        if from_bootstrap
        else "VPK %s" % WANTED_FILE
    )
    if not from_bootstrap:
        out_path.parent.mkdir(parents=True, exist_ok=True)
        out_path.write_text(
            _render_header(events, source), encoding="utf-8", newline="\n"
        )
    sdk_out_path.parent.mkdir(parents=True, exist_ok=True)
    sdk_out_path.write_text(
        _render_sdk_header(events, source), encoding="utf-8", newline="\n"
    )
    payload_out_path.parent.mkdir(parents=True, exist_ok=True)
    payload_out_path.write_text(
        _render_payload_header(events, source), encoding="utf-8", newline="\n"
    )

    print("vpk=%s" % (vpk_dir if vpk_dir is not None else "(bootstrap)"))
    print(
        "events=%d keys=%d skipped_non_dict=%d"
        % (len(events), sum(len(v) for v in events.values()), skipped)
    )
    for tok in REQUIRED_EVENTS:
        print("event %-28s id=0x%08x present=%s" % (tok, fnv1a_32(tok), tok in events))
    if not from_bootstrap:
        print("wrote %s (%d bytes)" % (out_path, out_path.stat().st_size))
    print("wrote %s (%d bytes)" % (sdk_out_path, sdk_out_path.stat().st_size))
    print("wrote %s (%d bytes)" % (payload_out_path, payload_out_path.stat().st_size))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
