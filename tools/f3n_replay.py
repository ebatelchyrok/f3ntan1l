#!/usr/bin/env python3
"""SAM-214 (plan v3 B4-2): записи матчей без игры — `f3n replay`.

Reads .fdrp files written by the host recorder (docs/sdk_v4_replay_format.md,
codec mirror of host/include/replay.hpp — same field order, same error
strings) without the game running:

  python3 tools/f3n_replay.py info FILE            # header + per-tick sizes
  python3 tools/f3n_replay.py verify FILE          # structural + full decode
  python3 tools/f3n_replay.py show FILE --tick N [--chain C]
  python3 tools/f3n_replay.py diff A.fdrp B.fdrp   # orders per tick
  python3 tools/f3n_replay.py golden FILE EXPECTED  # SAM-221 golden test
  python3 tools/f3n_replay.py prune DIR [--max-bytes N] [--max-age-days D]
  python3 tools/f3n_replay.py run FILE             # determinism re-encode run
  python3 tools/f3n_replay.py --self-test          # codec/CLI cases, no files

Recording itself stays opt-in (host menu button / FentanylReplayStart only,
off by default) and local-only: prune deletes plain files under one
directory (plus .journal sidecars), nothing is ever uploaded by this tool.
"""

from __future__ import annotations

import argparse
import copy
import os
import struct
import sys
import tempfile
import time

MAGIC = b"FDRP"
# 36 = 4 magic + 2 version + 2 flags + 4 tick_count + 4 rate + 16 plugin
# + 4 reserved (matches EncodeHeader; SAM-123 wrongly documented 40).
HEADER_SIZE = 36
MAX_PLUGIN_NAME = 16
K_VERSION = 2
TICK_RATE_HZ = 30

MAX_STR = 1024
MAX_BYTES = 1 << 20
MAX_VEC = 65536
MAX_GAMEEX_VALUES = 24
MAX_ORDERS = 4096


class ReplayError(ValueError):
    pass


class Reader:
    def __init__(self, data: bytes):
        self.d = data
        self.p = 0

    def need(self, n: int) -> None:
        if len(self.d) - self.p < n:
            raise ReplayError("truncated")

    def u8(self) -> int:
        self.need(1)
        v = self.d[self.p]
        self.p += 1
        return v

    def u16(self) -> int:
        self.need(2)
        v = struct.unpack_from("<H", self.d, self.p)[0]
        self.p += 2
        return v

    def u32(self) -> int:
        self.need(4)
        v = struct.unpack_from("<I", self.d, self.p)[0]
        self.p += 4
        return v

    def u64(self) -> int:
        self.need(8)
        v = struct.unpack_from("<Q", self.d, self.p)[0]
        self.p += 8
        return v

    def i32(self) -> int:
        self.need(4)
        v = struct.unpack_from("<i", self.d, self.p)[0]
        self.p += 4
        return v

    def i64(self) -> int:
        self.need(8)
        v = struct.unpack_from("<q", self.d, self.p)[0]
        self.p += 8
        return v

    def f32(self) -> float:
        self.need(4)
        v = struct.unpack_from("<f", self.d, self.p)[0]
        self.p += 4
        return v

    def f32x3(self):
        return (self.f32(), self.f32(), self.f32())

    def string(self, cap: int = MAX_STR) -> str:
        n = self.u32()
        if n > cap:
            raise ReplayError("string too long")
        self.need(n)
        try:
            v = self.d[self.p:self.p + n].decode("utf-8", errors="strict")
        except UnicodeDecodeError:
            raise ReplayError("bad utf-8")
        self.p += n
        return v

    def raw_bytes(self, cap: int = MAX_BYTES) -> bytes:
        n = self.u32()
        if n > cap:
            raise ReplayError("bytes too long")
        self.need(n)
        v = self.d[self.p:self.p + n]
        self.p += n
        return bytes(v)

    def count(self, cap: int = MAX_VEC) -> int:
        n = self.u32()
        if n > cap:
            raise ReplayError("vec too long")
        return n

    def u64vec(self):
        return [self.u64() for _ in range(self.count())]


class Writer:
    def __init__(self):
        self.o = bytearray()

    def put(self, fmt: str, *vals) -> None:
        self.o += struct.pack("<" + fmt, *vals)

    def bytes(self) -> bytes:
        return bytes(self.o)


def w_str(w: Writer, s: str | bytes) -> None:
    b = s.encode("utf-8") if isinstance(s, str) else bytes(s)
    w.put("I", len(b))
    w.o += b


def w_vec_u64(w: Writer, v) -> None:
    w.put("I", len(v))
    for h in v:
        w.put("Q", h)


def decode_header(data: bytes):
    if len(data) < HEADER_SIZE:
        raise ReplayError(
            f"truncated header (need {HEADER_SIZE} bytes, have {len(data)})")
    if data[0:4] != MAGIC:
        raise ReplayError("not a replay file")
    version, flags, tick_count, rate = struct.unpack_from("<HHII", data, 4)
    if flags != 0:
        raise ReplayError(f"unsupported replay flags {flags} (expected 0)")
    if version != 1 and version != K_VERSION:
        raise ReplayError(
            f"unsupported replay version {version} (expected {K_VERSION})")
    try:
        plugin = data[16:16 + MAX_PLUGIN_NAME].split(b"\x00")[0].decode(
            "utf-8", errors="strict")
    except UnicodeDecodeError:
        raise ReplayError("bad utf-8")
    return {"version": version, "tick_count": tick_count, "rate": rate,
            "plugin": plugin}


def decode_unit(r: Reader):
    u = {"handle": r.u64(), "is_local": r.u8(), "name": r.string(),
         "class": r.string(), "class_hash": r.u32(), "name_hash": r.u32(),
         "kind": r.u8(), "team": r.u8(), "life_state": r.u8(),
         "is_alive": r.u8(), "is_dormant": r.u8(), "is_illusion": r.u8(),
         "is_clone": r.u8(), "real_hero": r.u64(), "pos": r.f32x3(),
         "yaw": r.f32(), "hp": r.f32(), "max_hp": r.f32(),
         "hp_regen": r.f32(), "mana": r.f32(), "max_mana": r.f32(),
         "mana_regen": r.f32(), "armor": r.f32(), "magic_resist": r.f32(),
         "move_speed": r.f32(), "attack_range": r.f32(), "level": r.u8(),
         "str": r.f32(), "agi": r.f32(), "intel": r.f32(),
         "states": r.u64(), "visible_by_teams": r.u32(),
         "abilities": r.u64vec(), "items": r.u64vec(), "buffs": r.u64vec()}
    return u


def decode_action(r: Reader):
    a = {"handle": r.u64(), "owner": r.u64(), "name": r.string(),
         "charges": r.i32(), "cost": r.i32(), "is_item": r.u8(),
         "info_id": r.u64(), "info_owner": r.u64(), "name_hash": r.u32(),
         "slot": r.u8(), "level": r.u8(), "is_learned": r.u8(),
         "is_ready": r.u8(), "is_toggled": r.u8(), "is_in_phase": r.u8(),
         "is_hidden": r.u8(), "is_autocast": r.u8(), "is_in_backpack": r.u8(),
         "is_in_stash": r.u8(), "cd_rem": r.f32(), "cd_max": r.f32(),
         "mana_cost": r.f32(), "cast_range": r.f32(), "cast_point": r.f32(),
         "delay": r.f32(), "stun_duration": r.f32(), "behavior": r.u64()}
    a["specials"] = [(r.u32(), r.f32()) for _ in range(r.count())]
    return a


def decode_buff(r: Reader):
    return {"handle": r.u64(), "parent": r.u64(), "name": r.string(),
            "name_hash": r.u32(), "duration": r.f32(), "die_time": r.f32(),
            "stacks": r.i32(), "is_debuff": r.u8(), "caster": r.u64(),
            "ability": r.u64()}


def decode_track(r: Reader):
    return {"source": r.u64(), "target": r.u64(), "ability": r.u64(),
            "pos": r.f32x3(), "target_pos": r.f32x3(), "speed": r.f32(),
            "dodgeable": r.u8(), "is_attack": r.u8(),
            "handle_id": r.u32()}


def decode_linear(r: Reader):
    return {"source": r.u64(), "ability": r.u64(), "origin": r.f32x3(),
            "velocity": r.f32x3(), "max_dist": r.f32(),
            "max_speed": r.f32(), "fow_radius": r.f32(),
            "handle_id": r.u32()}


def decode_attack(r: Reader):
    return {"source": r.u64(), "target": r.u64(),
            "source_pos": r.f32x3(), "target_pos": r.f32x3(),
            "start_time": r.f32(), "attack_point": r.f32(),
            "impact_time": r.f32(), "damage": r.f32(),
            "is_ranged": r.u8(), "is_crit": r.u8()}


def decode_economy(r: Reader):
    return {"player_id": r.i32(), "team": r.u8(), "hero": r.u64(),
            "reliable_gold": r.i32(), "unreliable_gold": r.i32(),
            "total_gold": r.i32(), "net_worth": r.i32(),
            "last_hits": r.i32(), "denies": r.i32(), "kills": r.i32(),
            "deaths": r.i32(), "assists": r.i32(), "buyback_cost": r.i32(),
            "buyback_cooldown": r.f32(), "can_buyback": r.u8(),
            "gpm": r.f32(), "xpm": r.f32(), "valid_mask": r.u32(),
            "level": r.i32(), "streak": r.i32(), "respawn_seconds": r.i32(),
            "total_earned_gold": r.i32(), "total_earned_xp": r.i32(),
            "hero_damage": r.f32(), "tower_damage": r.f32()}


def decode_identity(r: Reader):
    return {"player_id": r.i32(), "team": r.u8(), "name_hash": r.u32(),
            "xuid": r.u64(), "userid": r.i32(), "is_bot": r.u8(),
            "is_hltv": r.u8(), "has_identity": r.u8()}


def decode_team_stats(r: Reader):
    return {"team": r.u8(), "entity": r.u64(), "valid": r.u8(),
            "read_mask": r.u8(), "score": r.i32(), "hero_kills": r.i32(),
            "tower_kills": r.i32(), "barracks_kills": r.i32(),
            "name_hash": r.u32()}


def decode_chat(r: Reader):
    channel = r.u32()
    sender = r.u64()
    r.need(96)
    raw = r.d[r.p:r.p + 96]
    r.p += 96
    try:
        text = raw.split(b"\x00")[0].decode("utf-8", errors="strict")
    except UnicodeDecodeError:
        raise ReplayError("bad utf-8")
    return {"channel": channel, "sender": sender, "text": text}


def decode_gameex(r: Reader):
    e = {"name": r.u32(), "entity": r.u64()}
    n = r.u8()
    if n > MAX_GAMEEX_VALUES:
        raise ReplayError("gameex too long")
    e["values"] = [{"key_hash": r.u32(), "type": r.u8(), "i": r.i64(),
                    "f": r.f32()} for _ in range(n)]
    return e


def decode_order(r: Reader):
    return {"order": r.u32(), "issuer": r.u64(), "target_unit": r.u64(),
            "target_pos": r.f32x3(), "ability": r.u64(), "queue": r.u8(),
            "show_effects": r.u8(), "execute_fast": r.u8(),
            "is_from_script": r.u8(), "vector_direction": r.f32x3(),
            "int_param": r.i32()}


def decode_decision(r: Reader):
    return {"tick": r.u32(), "game_time": r.f32(), "category": r.u8(),
            "channel_mask": r.u8(), "priority": r.u16(),
            "tag_hash": r.u32(), "actor": r.u64(), "pos": r.f32x3(),
            "chain_id": r.u64()}


def decode_tick(payload: bytes, version: int, tick_idx: int, have: int):
    def trunc():
        return (f"truncated at tick {t.get('tick_no', tick_idx)} "
                f"(need {len(payload)} bytes, have {have})")

    t = {}
    try:
        r = Reader(payload)
        t["tick_no"] = r.u32()
        t["game_time"] = r.f32()
        t["dota_time"] = r.f32()
        t["game_state"] = r.i32()
        t["is_daytime"] = r.u8()
        t["game_paused"] = r.u8()
        t["input_captured"] = r.u8()
        r.u8()  # pad
        t["time_of_day"] = r.f32()
        t["local_hero"] = r.u64()
        t["local_player_id"] = r.i32()
        t["next_handle_seq"] = r.u64()
        t["glyph_cd"] = [r.f32() for _ in range(15)]
        t["scan_cd"] = [r.f32() for _ in range(15)]
        t["scan_charges"] = [r.i32() for _ in range(15)]
        t["cursor_screen"] = (r.f32(), r.f32())
        t["cursor_world"] = r.f32x3()
        t["under_cursor"] = r.u64()
        t["down_vk"] = 0
        for m in range(3):
            n = r.u32()
            if n > 64:
                raise ReplayError(
                    f"tick {t['tick_no']}: input map too large")
            for i in range(n):
                vk = r.u32()
                v = r.u8()
                if m == 0 and i == 0 and v != 0:
                    t["down_vk"] = vk
        t["cam_pos"] = r.f32x3()
        t["cam_angles"] = r.f32x3()
        t["cam_distance"] = r.f32()
        t["cam_fov"] = r.f32()
        t["units"] = [decode_unit(r) for _ in range(r.count())]
        t["actions"] = [decode_action(r) for _ in range(r.count())]
        t["buffs"] = [decode_buff(r) for _ in range(r.count())]
        t["schema_fields"] = [
            {"target": r.u64(), "key": r.u32(), "bytes": r.raw_bytes()}
            for _ in range(r.count())]
        t["trees"] = [{"id": r.u64(), "tree_id": r.u32(), "pos": r.f32x3(),
                       "is_alive": r.u8(), "is_temp": r.u8()}
                      for _ in range(r.count())]
        t["runes"] = [{"id": r.u64(), "type": r.i32(), "pos": r.f32x3(),
                       "spawn_time": r.f32()} for _ in range(r.count())]
        t["phys_items"] = [{"id": r.u64(), "item": r.u64(),
                            "item_hash": r.u32(), "pos": r.f32x3(),
                            "spawn_time": r.f32()} for _ in range(r.count())]
        t["thinkers"] = [{"id": r.u64(), "caster": r.u64(),
                          "ability": r.u64(), "modifier_hash": r.u32(),
                          "pos": r.f32x3(), "radius": r.f32(),
                          "create_time": r.f32(), "expire_time": r.f32()}
                         for _ in range(r.count())]
        t["wards"] = [{"id": r.u64(), "owner": r.u64(), "team": r.u8(),
                       "pos": r.f32x3(), "is_sentry": r.u8(),
                       "vision_range": r.f32(), "spawn_time": r.f32(),
                       "expire_time": r.f32()} for _ in range(r.count())]
        t["track_projs"] = [decode_track(r) for _ in range(r.count())]
        t["linear_projs"] = [decode_linear(r) for _ in range(r.count())]
        t["attacks"] = [decode_attack(r) for _ in range(r.count())]
        t["pending_track"] = [decode_track(r) for _ in range(r.count())]
        t["pending_attack"] = [decode_attack(r) for _ in range(r.count())]
        t["economies"] = [decode_economy(r) for _ in range(r.count())]
        t["identities"] = [decode_identity(r) for _ in range(r.count())]
        t["team_stats"] = [decode_team_stats(r) for _ in range(r.count())]
        t["quickbuy"] = [{"player_id": r.i32(),
                          "items": [r.u32() for _ in range(r.count())]}
                         for _ in range(r.count())]
        t["item_costs"] = [{"hash": r.u32(), "cost": r.i32()}
                           for _ in range(r.count())]
        t["item_stock"] = [{"hash": r.u32(),
                            "stock": [r.i32() for _ in range(15)]}
                           for _ in range(r.count())]
        t["cvar_floats"] = [{"hash": r.u32(), "value": r.f32()}
                            for _ in range(r.count())]
        t["cvar_ints"] = [{"hash": r.u32(), "value": r.i32()}
                          for _ in range(r.count())]
        t["cvar_strs"] = [{"hash": r.u32(), "value": r.string()}
                          for _ in range(r.count())]
        t["panels"] = [{"hash": r.u32(), "rect": (r.f32(), r.f32(),
                                                  r.f32(), r.f32())}
                       for _ in range(r.count())]
        t["panel_visible"] = [{"hash": r.u32(), "visible": r.u8()}
                              for _ in range(r.count())]
        t["chat"] = [decode_chat(r) for _ in range(r.count())]
        t["overhead"] = [{"unit": r.u64(), "alert": r.u32(),
                          "value": r.i32()} for _ in range(r.count())]
        t["text_ev"] = [{"codepoint": r.u32(), "vk": r.u16()}
                        for _ in range(r.count())]
        t["game_ev"] = [{"name": r.u32(), "entity": r.u64(), "n": r.i32(),
                         "f": r.f32()} for _ in range(r.count())]
        t["gameex"] = [decode_gameex(r) for _ in range(r.count())]
        t["gestures"] = [{"unit": r.u64(), "activity": r.i32(),
                          "rate": r.f32()} for _ in range(r.count())]
        t["spawned"] = r.u64vec()
        t["dying"] = r.u64vec()
        t["roshan"] = {"is_alive": r.u8(), "hp": r.f32(), "pos": r.f32x3(),
                       "loc": r.u8(), "respawn_min": r.f32(),
                       "respawn_max": r.f32()}
        t["tps"] = [{"hero": r.u64(), "start_pos": r.f32x3(),
                     "end_pos": r.f32x3(),
                     "color": (r.u8(), r.u8(), r.u8(), r.u8()),
                     "end_time": r.f32()} for _ in range(r.count())]
        t["camps"] = [{"id": r.u32(), "tier": r.u8(), "pos": r.f32x3(),
                       "stacked": r.u8()} for _ in range(r.count())]
        n_orders = r.u32()
        if n_orders > MAX_ORDERS:
            raise ReplayError(f"tick {t['tick_no']}: bad order count")
        t["orders"] = [decode_order(r) for _ in range(n_orders)]
        t["render_delta"] = r.u64()
        t["decisions"] = []
        if version >= 2:
            t["decisions"] = [decode_decision(r)
                              for _ in range(r.count())]
    except ReplayError as e:
        if str(e) in ("truncated", "string too long", "bytes too long",
                      "vec too long"):
            raise ReplayError(trunc())
        raise
    canonical_tick(t)
    return t


def canonical_tick(t) -> None:
    # Mirror of SortReplayTick: canonical order per section.
    t["units"].sort(key=lambda u: u["handle"])
    t["actions"].sort(key=lambda a: a["handle"])
    t["buffs"].sort(key=lambda b: b["handle"])
    for a in t["actions"]:
        a["specials"].sort(key=lambda kv: kv[0])
    t["schema_fields"].sort(key=lambda f: (f["target"], f["key"]))
    t["trees"].sort(key=lambda e: e["id"])
    t["runes"].sort(key=lambda e: e["id"])
    t["phys_items"].sort(key=lambda e: e["id"])
    t["thinkers"].sort(key=lambda e: e["id"])
    t["wards"].sort(key=lambda e: e["id"])
    t["track_projs"].sort(key=lambda e: e["handle_id"])
    t["linear_projs"].sort(key=lambda e: e["handle_id"])
    t["economies"].sort(key=lambda e: e["player_id"])
    t["identities"].sort(key=lambda e: e["player_id"])
    t["team_stats"].sort(key=lambda e: e["team"])
    t["quickbuy"].sort(key=lambda e: e["player_id"])
    t["item_costs"].sort(key=lambda e: e["hash"])
    t["item_stock"].sort(key=lambda e: e["hash"])
    t["cvar_floats"].sort(key=lambda e: e["hash"])
    t["cvar_ints"].sort(key=lambda e: e["hash"])
    t["cvar_strs"].sort(key=lambda e: e["hash"])
    t["panels"].sort(key=lambda e: e["hash"])
    t["panel_visible"].sort(key=lambda e: e["hash"])
    t["camps"].sort(key=lambda e: e["id"])
    t["decisions"].sort(
        key=lambda d: (d["tick"], d["chain_id"], d["tag_hash"],
                       d["priority"], d["category"], d["channel_mask"],
                       d["actor"], _fkey(d["game_time"]),
                       _fkey(d["pos"][0]), _fkey(d["pos"][1]),
                       _fkey(d["pos"][2])))
    t["orders"].sort(key=lambda o: (
        o["order"], o["issuer"], o["target_unit"], o["ability"],
        _fkey(o["target_pos"][0]), _fkey(o["target_pos"][1]),
        _fkey(o["target_pos"][2]), o["int_param"], o["queue"],
        o["show_effects"], o["execute_fast"], o["is_from_script"],
        _fkey(o["vector_direction"][0]),
        _fkey(o["vector_direction"][1]),
        _fkey(o["vector_direction"][2])))


def _fkey(v: float) -> int:
    # Mirror of FloatOrderKey: total order over f32 bits.
    u = struct.unpack("<I", struct.pack("<f", v))[0]
    if u & 0x80000000:
        return (~u) & 0xFFFFFFFF
    return u ^ 0x80000000


def decode_file(data: bytes):
    header = decode_header(data)
    ticks = []
    off = HEADER_SIZE
    for tick_idx in range(header["tick_count"]):
        if len(data) - off < 4:
            raise ReplayError(
                f"truncated at tick {tick_idx} (need 4 bytes, have "
                f"{len(data) - off})")
        (length,) = struct.unpack_from("<I", data, off)
        off += 4
        if len(data) - off < length:
            raise ReplayError(
                f"truncated at tick {tick_idx} (need {length} bytes, have "
                f"{len(data) - off})")
        ticks.append(decode_tick(data[off:off + length],
                                 header["version"], tick_idx,
                                 len(data) - off))
        off += length
    return header, ticks


def encode_header(plugin: str, tick_count: int, version: int = K_VERSION,
                  rate: int = TICK_RATE_HZ) -> bytes:
    w = Writer()
    w.o += MAGIC
    w.put("HHII", version, 0, tick_count, rate)
    name = plugin.encode("utf-8")[:MAX_PLUGIN_NAME]
    w.o += name + b"\x00" * (MAX_PLUGIN_NAME - len(name))
    w.put("I", 0)
    return w.bytes()


def encode_unit(w: Writer, u) -> None:
    w.put("Q", u["handle"])
    w.put("B", u["is_local"])
    w_str(w, u["name"])
    w_str(w, u["class"])
    w.put("II", u["class_hash"], u["name_hash"])
    w.put("BBBBBBB", u["kind"], u["team"], u["life_state"], u["is_alive"],
          u["is_dormant"], u["is_illusion"], u["is_clone"])
    w.put("Q", u["real_hero"])
    w.put("fff", *u["pos"])
    w.put("f", u["yaw"])
    w.put("ffffffffff", u["hp"], u["max_hp"], u["hp_regen"], u["mana"],
          u["max_mana"], u["mana_regen"], u["armor"], u["magic_resist"],
          u["move_speed"], u["attack_range"])
    w.put("B", u["level"])
    w.put("fff", u["str"], u["agi"], u["intel"])
    w.put("QI", u["states"], u["visible_by_teams"])
    w_vec_u64(w, u["abilities"])
    w_vec_u64(w, u["items"])
    w_vec_u64(w, u["buffs"])


def encode_tick(t, version: int = K_VERSION) -> bytes:
    w = Writer()
    w.put("I", t["tick_no"])
    w.put("ff", t["game_time"], t["dota_time"])
    w.put("i", t["game_state"])
    w.put("BBBB", t["is_daytime"], t["game_paused"],
          t["input_captured"], 0)
    w.put("f", t["time_of_day"])
    w.put("QiQ", t["local_hero"], t["local_player_id"],
          t["next_handle_seq"])
    for v in t["glyph_cd"]:
        w.put("f", v)
    for v in t["scan_cd"]:
        w.put("f", v)
    for v in t["scan_charges"]:
        w.put("i", v)
    w.put("ff", *t["cursor_screen"])
    w.put("fff", *t["cursor_world"])
    w.put("Q", t["under_cursor"])
    for _ in range(3):
        if t["down_vk"]:
            w.put("IIB", 1, t["down_vk"], 1)
        else:
            w.put("I", 0)
    w.put("fff", *t["cam_pos"])
    w.put("fff", *t["cam_angles"])
    w.put("ff", t["cam_distance"], t["cam_fov"])
    w.put("I", len(t["units"]))
    for u in t["units"]:
        encode_unit(w, u)
    w.put("I", len(t["actions"]))
    for a in t["actions"]:
        w.put("QQ", a["handle"], a["owner"])
        w_str(w, a["name"])
        w.put("iiB", a["charges"], a["cost"], a["is_item"])
        w.put("QQI", a["info_id"], a["info_owner"], a["name_hash"])
        w.put("BBBBBBBBBB", a["slot"], a["level"], a["is_learned"],
              a["is_ready"], a["is_toggled"], a["is_in_phase"],
              a["is_hidden"], a["is_autocast"], a["is_in_backpack"],
              a["is_in_stash"])
        w.put("fffffff", a["cd_rem"], a["cd_max"], a["mana_cost"],
              a["cast_range"], a["cast_point"], a["delay"],
              a["stun_duration"])
        w.put("Q", a["behavior"])
        w.put("I", len(a["specials"]))
        for k, v in a["specials"]:
            w.put("If", k, v)
    w.put("I", len(t["buffs"]))
    for b in t["buffs"]:
        w.put("QQ", b["handle"], b["parent"])
        w_str(w, b["name"])
        w.put("I", b["name_hash"])
        w.put("ff", b["duration"], b["die_time"])
        w.put("iB", b["stacks"], b["is_debuff"])
        w.put("QQ", b["caster"], b["ability"])
    w.put("I", len(t["schema_fields"]))
    for f in t["schema_fields"]:
        w.put("QI", f["target"], f["key"])
        w.put("I", len(f["bytes"]))
        w.o += bytes(f["bytes"])
    w.put("I", len(t["trees"]))
    for e in t["trees"]:
        w.put("QI", e["id"], e["tree_id"])
        w.put("fff", *e["pos"])
        w.put("BB", e["is_alive"], e["is_temp"])
    w.put("I", len(t["runes"]))
    for e in t["runes"]:
        w.put("Q", e["id"])
        w.put("i", e["type"])
        w.put("fff", *e["pos"])
        w.put("f", e["spawn_time"])
    w.put("I", len(t["phys_items"]))
    for e in t["phys_items"]:
        w.put("QQI", e["id"], e["item"], e["item_hash"])
        w.put("fff", *e["pos"])
        w.put("f", e["spawn_time"])
    w.put("I", len(t["thinkers"]))
    for e in t["thinkers"]:
        w.put("QQQI", e["id"], e["caster"], e["ability"],
              e["modifier_hash"])
        w.put("fff", *e["pos"])
        w.put("fff", e["radius"], e["create_time"], e["expire_time"])
    w.put("I", len(t["wards"]))
    for e in t["wards"]:
        w.put("QQ", e["id"], e["owner"])
        w.put("B", e["team"])
        w.put("fff", *e["pos"])
        w.put("B", e["is_sentry"])
        w.put("fff", e["vision_range"], e["spawn_time"], e["expire_time"])
    w.put("I", len(t["track_projs"]))
    for e in t["track_projs"]:
        _w_track(w, e)
    w.put("I", len(t["linear_projs"]))
    for e in t["linear_projs"]:
        w.put("QQ", e["source"], e["ability"])
        w.put("fff", *e["origin"])
        w.put("fff", *e["velocity"])
        w.put("fff", e["max_dist"], e["max_speed"], e["fow_radius"])
        w.put("I", e["handle_id"])
    w.put("I", len(t["attacks"]))
    for e in t["attacks"]:
        _w_attack(w, e)
    w.put("I", len(t["pending_track"]))
    for e in t["pending_track"]:
        _w_track(w, e)
    w.put("I", len(t["pending_attack"]))
    for e in t["pending_attack"]:
        _w_attack(w, e)
    w.put("I", len(t["economies"]))
    for e in t["economies"]:
        w.put("i", e["player_id"])
        w.put("B", e["team"])
        w.put("Q", e["hero"])
        w.put("iiiiiiiiii", e["reliable_gold"], e["unreliable_gold"],
              e["total_gold"], e["net_worth"], e["last_hits"], e["denies"],
              e["kills"], e["deaths"], e["assists"], e["buyback_cost"])
        w.put("f", e["buyback_cooldown"])
        w.put("B", e["can_buyback"])
        w.put("ff", e["gpm"], e["xpm"])
        w.put("I", e["valid_mask"])
        w.put("iiiii", e["level"], e["streak"], e["respawn_seconds"],
              e["total_earned_gold"], e["total_earned_xp"])
        w.put("ff", e["hero_damage"], e["tower_damage"])
    w.put("I", len(t["identities"]))
    for e in t["identities"]:
        w.put("i", e["player_id"])
        w.put("B", e["team"])
        w.put("I", e["name_hash"])
        w.put("Q", e["xuid"])
        w.put("i", e["userid"])
        w.put("BBB", e["is_bot"], e["is_hltv"], e["has_identity"])
    w.put("I", len(t["team_stats"]))
    for e in t["team_stats"]:
        w.put("B", e["team"])
        w.put("Q", e["entity"])
        w.put("BB", e["valid"], e["read_mask"])
        w.put("iiii", e["score"], e["hero_kills"], e["tower_kills"],
              e["barracks_kills"])
        w.put("I", e["name_hash"])
    w.put("I", len(t["quickbuy"]))
    for e in t["quickbuy"]:
        w.put("i", e["player_id"])
        w.put("I", len(e["items"]))
        for h in e["items"]:
            w.put("I", h)
    w.put("I", len(t["item_costs"]))
    for e in t["item_costs"]:
        w.put("Ii", e["hash"], e["cost"])
    w.put("I", len(t["item_stock"]))
    for e in t["item_stock"]:
        w.put("I", e["hash"])
        for v in e["stock"]:
            w.put("i", v)
    w.put("I", len(t["cvar_floats"]))
    for e in t["cvar_floats"]:
        w.put("If", e["hash"], e["value"])
    w.put("I", len(t["cvar_ints"]))
    for e in t["cvar_ints"]:
        w.put("Ii", e["hash"], e["value"])
    w.put("I", len(t["cvar_strs"]))
    for e in t["cvar_strs"]:
        w.put("I", e["hash"])
        w_str(w, e["value"])
    w.put("I", len(t["panels"]))
    for e in t["panels"]:
        w.put("I", e["hash"])
        w.put("ffff", *e["rect"])
    w.put("I", len(t["panel_visible"]))
    for e in t["panel_visible"]:
        w.put("IB", e["hash"], e["visible"])
    w.put("I", len(t["chat"]))
    for e in t["chat"]:
        w.put("IQ", e["channel"], e["sender"])
        raw = e["text"].encode("utf-8")[:96]
        w.o += raw + b"\x00" * (96 - len(raw))
    w.put("I", len(t["overhead"]))
    for e in t["overhead"]:
        w.put("QIi", e["unit"], e["alert"], e["value"])
    w.put("I", len(t["text_ev"]))
    for e in t["text_ev"]:
        w.put("IH", e["codepoint"], e["vk"])
    w.put("I", len(t["game_ev"]))
    for e in t["game_ev"]:
        w.put("IQif", e["name"], e["entity"], e["n"], e["f"])
    w.put("I", len(t["gameex"]))
    for e in t["gameex"]:
        vals = e["values"][:MAX_GAMEEX_VALUES]
        w.put("IQB", e["name"], e["entity"], len(vals))
        for v in vals:
            w.put("IB", v["key_hash"], v["type"])
            w.put("q", v["i"])
            w.put("f", v["f"])
    w.put("I", len(t["gestures"]))
    for e in t["gestures"]:
        w.put("Qif", e["unit"], e["activity"], e["rate"])
    w_vec_u64(w, t["spawned"])
    w_vec_u64(w, t["dying"])
    rh = t["roshan"]
    w.put("B", rh["is_alive"])
    w.put("f", rh["hp"])
    w.put("fff", *rh["pos"])
    w.put("B", rh["loc"])
    w.put("ff", rh["respawn_min"], rh["respawn_max"])
    w.put("I", len(t["tps"]))
    for e in t["tps"]:
        w.put("Q", e["hero"])
        w.put("fff", *e["start_pos"])
        w.put("fff", *e["end_pos"])
        w.put("BBBB", *e["color"])
        w.put("f", e["end_time"])
    w.put("I", len(t["camps"]))
    for e in t["camps"]:
        w.put("IB", e["id"], e["tier"])
        w.put("fff", *e["pos"])
        w.put("B", e["stacked"])
    w.put("I", len(t["orders"]))
    for e in t["orders"]:
        w.put("IQQ", e["order"], e["issuer"], e["target_unit"])
        w.put("fff", *e["target_pos"])
        w.put("Q", e["ability"])
        w.put("BBBB", e["queue"], e["show_effects"], e["execute_fast"],
              e["is_from_script"])
        w.put("fff", *e["vector_direction"])
        w.put("i", e["int_param"])
    w.put("Q", t["render_delta"])
    if version >= 2:
        w.put("I", len(t["decisions"]))
        for e in t["decisions"]:
            w.put("If", e["tick"], e["game_time"])
            w.put("BBHIQ", e["category"], e["channel_mask"],
                  e["priority"], e["tag_hash"], e["actor"])
            w.put("fff", *e["pos"])
            w.put("Q", e["chain_id"])
    return w.bytes()


def _w_track(w: Writer, e) -> None:
    w.put("QQQ", e["source"], e["target"], e["ability"])
    w.put("fff", *e["pos"])
    w.put("fff", *e["target_pos"])
    w.put("f", e["speed"])
    w.put("BBI", e["dodgeable"], e["is_attack"], e["handle_id"])


def _w_attack(w: Writer, e) -> None:
    w.put("QQ", e["source"], e["target"])
    w.put("fff", *e["source_pos"])
    w.put("fff", *e["target_pos"])
    w.put("ffff", e["start_time"], e["attack_point"], e["impact_time"],
          e["damage"])
    w.put("BB", e["is_ranged"], e["is_crit"])


def compare_outputs(want, got) -> str:
    # Mirror of CompareOutputs: "" when identical, else first divergence.
    if len(want) != len(got):
        return (f"tick count differs: file has {len(want)}, run has "
                f"{len(got)}")
    for n in range(len(want)):
        a, b = want[n], got[n]
        if a["tick_no"] != b["tick_no"]:
            return (f"tick {n}: tick_no differs (file {a['tick_no']}, run "
                    f"{b['tick_no']})")
        if len(a["orders"]) != len(b["orders"]):
            return (f"tick {a['tick_no']}: order count differs (file "
                    f"{len(a['orders'])}, run {len(b['orders'])})")
        for i in range(len(a["orders"])):
            x, y = a["orders"][i], b["orders"][i]
            field = None
            if x["order"] != y["order"]:
                field = "order"
            elif x["issuer"] != y["issuer"]:
                field = "issuer"
            elif x["target_unit"] != y["target_unit"]:
                field = "target"
            elif (x["target_pos"] != y["target_pos"]):
                field = "target_pos"
            elif x["ability"] != y["ability"]:
                field = "ability"
            elif (x["queue"], x["show_effects"], x["execute_fast"],
                  x["is_from_script"]) != (y["queue"], y["show_effects"],
                                           y["execute_fast"],
                                           y["is_from_script"]):
                field = "flags"
            elif x["vector_direction"] != y["vector_direction"]:
                field = "vector_direction"
            elif x["int_param"] != y["int_param"]:
                field = "int_param"
            if field is not None:
                return (f"tick {a['tick_no']} order {i} "
                        f"field '{field}' differs")
        if a["render_delta"] != b["render_delta"]:
            return (f"tick {a['tick_no']}: render_delta differs (file "
                    f"{a['render_delta']}, run {b['render_delta']})")
    return ""


def encode_file(plugin: str, ticks, version: int = K_VERSION) -> bytes:
    out = bytearray(encode_header(plugin, len(ticks), version))
    for t in ticks:
        payload = encode_tick(t, version)
        out += struct.pack("<I", len(payload))
        out += payload
    return bytes(out)


def _read_bytes(path: str) -> bytes:
    try:
        with open(path, "rb") as f:
            return f.read()
    except OSError as e:
        raise ReplayError(f"cannot read file: {e}")


# SAM-237: a too-new recording tells the user what to do. The ReplayError
# text itself stays byte-identical (C++ tests pin it), the guidance is a
# second line pointing at the shared explainer (tools/formats.py).
_COMPAT_HINT = ("совет: запись новее программы — обновите f3ntan1l, "
                "подробно: python3 tools/formats.py explain recording")


def _invalid(prefix: str, e: ReplayError) -> None:
    if prefix:
        print(f"{prefix}: INVALID: {e}")
    else:
        print(f"INVALID: {e}")
    if str(e).startswith("unsupported replay version"):
        print(_COMPAT_HINT)


def cmd_info(path: str) -> int:
    try:
        data = _read_bytes(path)
        header, ticks = decode_file(data)
    except ReplayError as e:
        _invalid(path, e)
        return 1
    orders = sum(len(t["orders"]) for t in ticks)
    decisions = sum(len(t["decisions"]) for t in ticks)
    chains = sorted({d["chain_id"] for t in ticks for d in t["decisions"]
                     if d["chain_id"]})
    first = ticks[0]["tick_no"] if ticks else "-"
    last = ticks[-1]["tick_no"] if ticks else "-"
    print(f"file: {path} ({len(data)} bytes)")
    print(f"plugin: {header['plugin']!r} version: {header['version']} "
          f"ticks: {len(ticks)} (tick_no {first}..{last})")
    print(f"orders: {orders} decisions: {decisions} chains: {len(chains)}")
    if chains:
        print("chain ids: " + ", ".join(str(c) for c in chains[:16]) +
              ("..." if len(chains) > 16 else ""))
    return 0


def cmd_verify(path: str) -> int:
    try:
        data = _read_bytes(path)
        header, ticks = decode_file(data)
    except ReplayError as e:
        _invalid(path, e)
        return 1
    # Re-encode each tick: a genuine recorder file is canonical, so the
    # bytes must round-trip exactly (codec determinism check).
    off = HEADER_SIZE
    for i, t in enumerate(ticks):
        (length,) = struct.unpack_from("<I", data, off)
        off += 4
        payload = data[off:off + length]
        off += length
        if encode_tick(t, header["version"]) != payload:
            print(f"{path}: INVALID: tick {t['tick_no']} re-encode differs")
            return 1
    print(f"{path}: OK version={header['version']} ticks={len(ticks)}")
    return 0


def tick_summary(t) -> str:
    return (f"tick {t['tick_no']} game_time={t['game_time']:.2f} "
            f"units={len(t['units'])} actions={len(t['actions'])} "
            f"orders={len(t['orders'])} decisions={len(t['decisions'])}")


def cmd_show(path: str, tick_no: int | None, chain: int) -> int:
    try:
        data = _read_bytes(path)
        _, ticks = decode_file(data)
    except ReplayError as e:
        _invalid(path, e)
        return 1
    if not ticks:
        print("empty recording (0 ticks)")
        return 0
    by_no = {t["tick_no"]: t for t in ticks}
    t = by_no.get(tick_no, ticks[-1]) if tick_no is not None else ticks[-1]
    if tick_no is not None and tick_no not in by_no:
        print(f"no tick {tick_no} (have {ticks[0]['tick_no']}.."
              f"{ticks[-1]['tick_no']})")
        return 1
    print(tick_summary(t))
    for u in t["units"][:16]:
        x, y, z = u["pos"]
        print(f"  unit {u['handle']} {u['name']!r} hp={u['hp']:.0f} "
              f"pos=({x:.0f},{y:.0f},{z:.0f})")
    if len(t["units"]) > 16:
        print(f"  ... {len(t['units']) - 16} more units")
    for o in t["orders"]:
        print(f"  order={o['order']} issuer={o['issuer']} "
              f"target={o['target_unit']} int={o['int_param']}")
    ds = [d for d in t["decisions"]
          if chain == 0 or d["chain_id"] == chain]
    for d in ds:
        print(f"  decision tick={d['tick']} chain={d['chain_id']} "
              f"cat={d['category']} tag={d['tag_hash']} prio={d['priority']} "
              f"actor={d['actor']}")
    if chain and not ds:
        print(f"  no decisions with chain={chain} at tick {t['tick_no']}")
        return 1
    return 0


def render_show_all(path: str, ticks) -> str | None:
    """What: show-текст всех тиков для golden-сверки (тот же формат cmd_show).
    Low-level: переиспользует cmd_show через перехват stdout, файл не трогает.
    Cost: один decode + один show на тик.
    Thread: calling thread (CLI)."""
    import io
    from contextlib import redirect_stdout
    buf = io.StringIO()
    for tick in ticks:
        with redirect_stdout(buf):
            if cmd_show(path, tick["tick_no"], 0) != 0:
                return None
    return buf.getvalue()


def cmd_golden(path: str, expected: str) -> int:
    """What: golden-тест записи: verify-каноничность + show против эталона.
    Low-level: decode_file + потиковый re-encode + render_show_all.
    Cost: линейно от размера записи.
    Thread: calling thread (CLI)."""
    import difflib
    try:
        data = _read_bytes(path)
        header, ticks = decode_file(data)
    except ReplayError as e:
        _invalid(path, e)
        return 1
    off = HEADER_SIZE
    for tick in ticks:
        (length,) = struct.unpack_from("<I", data, off)
        off += 4
        payload = data[off:off + length]
        off += length
        if encode_tick(tick, header["version"]) != payload:
            print(f"{path}: INVALID: tick {tick['tick_no']} re-encode differs")
            return 1
    got = render_show_all(path, ticks)
    if got is None:
        print(f"{path}: INVALID: show failed")
        return 1
    try:
        with open(expected, encoding="utf-8") as f:
            want = f.read()
    except OSError as e:
        print(f"golden: cannot read {expected}: {e}")
        return 2
    if got.rstrip("\n") == want.rstrip("\n"):
        print(f"{path}: golden OK ({len(ticks)} ticks)")
        return 0
    print(f"{path}: golden MISMATCH vs {expected}")
    for line in difflib.unified_diff(want.splitlines(), got.splitlines(),
                                     str(expected), path, lineterm=""):
        print(line)
    return 2


def cmd_diff(left: str, right: str) -> int:
    try:
        _, a = decode_file(_read_bytes(left))
        _, b = decode_file(_read_bytes(right))
    except ReplayError as e:
        _invalid("", e)
        return 1
    diff = compare_outputs(a, b)
    if not diff:
        print(f"identical orders ({len(a)} ticks)")
        return 0
    print(diff)
    return 2


def cmd_prune(directory: str, max_bytes: int, max_age_days: float,
              dry_run: bool) -> int:
    # Retention only: plain local files, oldest first. Never uploads.
    if not os.path.isdir(directory):
        print(f"not a directory: {directory}")
        return 1
    now = time.time()
    cands = []
    for name in sorted(os.listdir(directory)):
        if not name.endswith(".fdrp"):
            continue
        path = os.path.join(directory, name)
        try:
            st = os.stat(path)
        except OSError:
            continue
        cands.append((st.st_mtime, st.st_size, path))
    total = sum(s for _, s, _ in cands)
    keep_age = now - max_age_days * 86400.0
    doomed = []
    for mtime, size, path in cands:
        if mtime < keep_age:
            doomed.append((mtime, size, path, "age"))
    cands.sort()
    rest = [(m, s, p) for m, s, p in cands
            if all(p != d[2] for d in doomed)]
    rest_total = sum(s for _, s, _ in rest)
    for mtime, size, path in rest:
        if rest_total <= max_bytes:
            break
        doomed.append((mtime, size, path, "size"))
        rest_total -= size
    for _, _, path, why in sorted(doomed):
        sidecar = path + ".journal"
        if dry_run:
            print(f"would delete ({why}): {path}")
        else:
            try:
                os.remove(path)
                print(f"deleted ({why}): {path}")
            except OSError as e:
                print(f"keep (unlink failed): {path}: {e}")
                continue
            try:
                if os.path.exists(sidecar):
                    os.remove(sidecar)
            except OSError:
                pass
    if not doomed:
        print(f"nothing to prune ({len(cands)} files, {total} bytes)")
    return 0


def cmd_run(path: str) -> int:
    # Deterministic verification run without the game: decode, re-encode
    # every tick byte-exactly (orders included), verify chain integrity
    # (every nonzero chain has a decision; decisions reference
    # recorded ticks).
    try:
        data = _read_bytes(path)
        header, ticks = decode_file(data)
    except ReplayError as e:
        _invalid(path, e)
        return 1
    off = HEADER_SIZE
    for t in ticks:
        (length,) = struct.unpack_from("<I", data, off)
        off += 4
        payload = data[off:off + length]
        off += length
        if encode_tick(t, header["version"]) != payload:
            print(f"{path}: FAIL: tick {t['tick_no']} not canonical "
                  "(decode->encode differs)")
            return 1
    tick_nos = {t["tick_no"] for t in ticks}
    chains: dict[int, int] = {}
    orphan = 0
    for t in ticks:
        for d in t["decisions"]:
            if d["chain_id"]:
                chains[d["chain_id"]] = chains.get(d["chain_id"], 0) + 1
            if d["tick"] not in tick_nos:
                orphan += 1
    if orphan:
        print(f"{path}: FAIL: {orphan} decision(s) reference missing ticks")
        return 1
    print(f"{path}: PASS ticks={len(ticks)} "
          f"orders={sum(len(t['orders']) for t in ticks)} "
          f"decisions={sum(len(t['decisions']) for t in ticks)} "
          f"chains={len(chains)}")
    return 0


def _blank_tick(tick_no: int) -> dict:
    z3 = (0.0, 0.0, 0.0)
    return {"tick_no": tick_no, "game_time": float(tick_no) / 30.0,
            "dota_time": float(tick_no) / 30.0, "game_state": 5,
            "is_daytime": 1, "game_paused": 0, "input_captured": 0,
            "time_of_day": 0.5, "local_hero": 7, "local_player_id": 0,
            "next_handle_seq": 100, "glyph_cd": [0.0] * 15,
            "scan_cd": [0.0] * 15, "scan_charges": [0] * 15,
            "cursor_screen": (1.0, 2.0), "cursor_world": (3.0, 4.0, 5.0),
            "under_cursor": 0, "down_vk": 0, "cam_pos": z3,
            "cam_angles": z3, "cam_distance": 1200.0, "cam_fov": 60.0,
            "units": [], "actions": [], "buffs": [], "schema_fields": [],
            "trees": [], "runes": [], "phys_items": [], "thinkers": [],
            "wards": [], "track_projs": [], "linear_projs": [], "attacks": [],
            "pending_track": [], "pending_attack": [], "economies": [],
            "identities": [], "team_stats": [], "quickbuy": [],
            "item_costs": [], "item_stock": [], "cvar_floats": [],
            "cvar_ints": [], "cvar_strs": [], "panels": [],
            "panel_visible": [], "chat": [], "overhead": [], "text_ev": [],
            "game_ev": [], "gameex": [], "gestures": [], "spawned": [],
            "dying": [],
            "roshan": {"is_alive": 1, "hp": 5000.0, "pos": z3, "loc": 0,
                       "respawn_min": 0.0, "respawn_max": 0.0},
            "tps": [], "camps": [], "orders": [], "render_delta": 0,
            "decisions": []}


def _rich_tick(tick_no: int) -> dict:
    t = _blank_tick(tick_no)
    t["down_vk"] = 0x41
    t["units"] = [
        {"handle": 9, "is_local": 0, "name": "npc_dota_hero_lion",
         "class": "CDOTA_Unit_Hero_Lion", "class_hash": 11,
         "name_hash": 12, "kind": 1, "team": 3, "life_state": 0,
         "is_alive": 1, "is_dormant": 0, "is_illusion": 0, "is_clone": 0,
         "real_hero": 0, "pos": (100.0, -200.0, 128.0), "yaw": 1.5,
         "hp": 500.0, "max_hp": 1000.0, "hp_regen": 2.0, "mana": 300.0,
         "max_mana": 400.0, "mana_regen": 1.0, "armor": 3.0,
         "magic_resist": 0.25, "move_speed": 290.0, "attack_range": 600.0,
         "level": 6, "str": 20.0, "agi": 21.0, "intel": 22.0,
         "states": 5, "visible_by_teams": 3, "abilities": [21, 20],
         "items": [30], "buffs": [40]},
        {"handle": 3, "is_local": 1, "name": "npc_dota_hero_pudge",
         "class": "CDOTA_Unit_Hero_Pudge", "class_hash": 13,
         "name_hash": 14, "kind": 1, "team": 2, "life_state": 0,
         "is_alive": 1, "is_dormant": 0, "is_illusion": 0, "is_clone": 0,
         "real_hero": 0, "pos": (0.0, 0.0, 0.0), "yaw": 0.0, "hp": 800.0,
         "max_hp": 1200.0, "hp_regen": 3.0, "mana": 100.0,
         "max_mana": 200.0, "mana_regen": 0.5, "armor": 4.0,
         "magic_resist": 0.3, "move_speed": 285.0, "attack_range": 150.0,
         "level": 7, "str": 25.0, "agi": 15.0, "intel": 18.0,
         "states": 0, "visible_by_teams": 3, "abilities": [],
         "items": [], "buffs": []}]
    t["actions"] = [
        {"handle": 20, "owner": 9, "name": "lion_voodoo", "charges": 0,
         "cost": 100, "is_item": 0, "info_id": 20, "info_owner": 9,
         "name_hash": 77, "slot": 2, "level": 1, "is_learned": 1,
         "is_ready": 1, "is_toggled": 0, "is_in_phase": 0, "is_hidden": 0,
         "is_autocast": 0, "is_in_backpack": 0, "is_in_stash": 0,
         "cd_rem": 0.0, "cd_max": 20.0, "mana_cost": 200.0,
         "cast_range": 500.0, "cast_point": 0.3, "delay": 0.0,
         "stun_duration": 2.5, "behavior": 8,
         "specials": [(101, 2.5), (100, 500.0)]}]
    t["buffs"] = [
        {"handle": 40, "parent": 9, "name": "modifier_hex",
         "name_hash": 55, "duration": 2.5, "die_time": 100.5, "stacks": 1,
         "is_debuff": 1, "caster": 9, "ability": 20}]
    t["schema_fields"] = [{"target": 9, "key": 7, "bytes": b"\x01\x02"}]
    t["trees"] = [{"id": 1, "tree_id": 5, "pos": (1.0, 2.0, 3.0),
                   "is_alive": 1, "is_temp": 0}]
    t["runes"] = [{"id": 2, "type": -1, "pos": (4.0, 5.0, 6.0),
                   "spawn_time": 10.0}]
    t["phys_items"] = [{"id": 3, "item": 31, "item_hash": 90,
                        "pos": (7.0, 8.0, 9.0), "spawn_time": 11.0}]
    t["thinkers"] = [{"id": 4, "caster": 9, "ability": 20,
                      "modifier_hash": 91, "pos": (1.0, 1.0, 1.0),
                      "radius": 300.0, "create_time": 12.0,
                      "expire_time": 20.0}]
    t["wards"] = [{"id": 5, "owner": 3, "team": 2, "pos": (2.0, 2.0, 2.0),
                   "is_sentry": 0, "vision_range": 1400.0,
                   "spawn_time": 13.0, "expire_time": 400.0}]
    t["track_projs"] = [{"source": 9, "target": 3, "ability": 20,
                         "pos": (0.0, 0.0, 0.0),
                         "target_pos": (100.0, 100.0, 0.0), "speed": 900.0,
                         "dodgeable": 1, "is_attack": 0, "handle_id": 61}]
    t["linear_projs"] = [{"source": 9, "ability": 20,
                          "origin": (0.0, 0.0, 0.0),
                          "velocity": (1.0, 0.0, 0.0), "max_dist": 1000.0,
                          "max_speed": 900.0, "fow_radius": 200.0,
                          "handle_id": 62}]
    t["attacks"] = [{"source": 9, "target": 3,
                     "source_pos": (0.0, 0.0, 0.0),
                     "target_pos": (100.0, 0.0, 0.0), "start_time": 1.0,
                     "attack_point": 0.5, "impact_time": 1.5,
                     "damage": 50.0, "is_ranged": 1, "is_crit": 0}]
    t["pending_track"] = [dict(t["track_projs"][0])]
    t["pending_attack"] = [dict(t["attacks"][0])]
    t["economies"] = [{"player_id": 0, "team": 2, "hero": 3,
                       "reliable_gold": 100, "unreliable_gold": 200,
                       "total_gold": 300, "net_worth": 5000,
                       "last_hits": 50, "denies": 5, "kills": 3,
                       "deaths": 1, "assists": 4, "buyback_cost": 0,
                       "buyback_cooldown": 0.0, "can_buyback": 0,
                       "gpm": 600.0, "xpm": 550.0, "valid_mask": 63,
                       "level": 7, "streak": 2, "respawn_seconds": 0,
                       "total_earned_gold": 4000, "total_earned_xp": 5000,
                       "hero_damage": 1000.0, "tower_damage": 500.0}]
    t["identities"] = [{"player_id": 0, "team": 2, "name_hash": 123,
                        "xuid": 999, "userid": 1, "is_bot": 0,
                        "is_hltv": 0, "has_identity": 1}]
    t["team_stats"] = [{"team": 2, "entity": 1000, "valid": 1,
                        "read_mask": 3, "score": 10, "hero_kills": 10,
                        "tower_kills": 2, "barracks_kills": 0,
                        "name_hash": 321}]
    t["quickbuy"] = [{"player_id": 0, "items": [90, 91]}]
    t["item_costs"] = [{"hash": 90, "cost": 1400}]
    t["item_stock"] = [{"hash": 90, "stock": [1] * 15}]
    t["cvar_floats"] = [{"hash": 1, "value": 1.5}]
    t["cvar_ints"] = [{"hash": 2, "value": -3}]
    t["cvar_strs"] = [{"hash": 3, "value": "abc"}]
    t["panels"] = [{"hash": 4, "rect": (1.0, 2.0, 3.0, 4.0)}]
    t["panel_visible"] = [{"hash": 4, "visible": 1}]
    t["chat"] = [{"channel": 1, "sender": 3, "text": "gl hf"}]
    t["overhead"] = [{"unit": 9, "alert": 2, "value": 100}]
    t["text_ev"] = [{"codepoint": 65, "vk": 65}]
    t["game_ev"] = [{"name": 6, "entity": 9, "n": -7, "f": 0.5}]
    t["gameex"] = [{"name": 8, "entity": 9,
                    "values": [{"key_hash": 9, "type": 1, "i": -123,
                                "f": 1.25}]}]
    t["gestures"] = [{"unit": 9, "activity": 1500, "rate": 1.0}]
    t["spawned"] = [9, 3]
    t["dying"] = [50]
    t["tps"] = [{"hero": 9, "start_pos": (0.0, 0.0, 0.0),
                 "end_pos": (100.0, 100.0, 0.0), "color": (255, 0, 0, 255),
                 "end_time": 90.0}]
    t["camps"] = [{"id": 10, "tier": 1, "pos": (5.0, 5.0, 5.0),
                   "stacked": 1}]
    t["orders"] = [{"order": 4, "issuer": 3, "target_unit": 9,
                    "target_pos": (100.0, 0.0, 0.0), "ability": 20,
                    "queue": 0, "show_effects": 1, "execute_fast": 0,
                    "is_from_script": 1,
                    "vector_direction": (0.0, 0.0, 0.0), "int_param": 0}]
    t["render_delta"] = 12
    t["decisions"] = [
        {"tick": tick_no, "game_time": float(tick_no) / 30.0,
         "category": 0, "channel_mask": 0, "priority": 100,
         "tag_hash": 4242, "actor": 3, "pos": (10.0, 20.0, 30.0),
         "chain_id": 777},
        {"tick": tick_no, "game_time": float(tick_no) / 30.0,
         "category": 1, "channel_mask": 1, "priority": 50,
         "tag_hash": 4243, "actor": 3, "pos": (10.0, 20.0, 30.0),
         "chain_id": 777}]
    return t


def self_test() -> int:
    fails = []

    def check(name: str, cond: bool) -> None:
        print(("ok" if cond else "FAIL") + f" self-test: {name}")
        if not cond:
            fails.append(name)

    def _f32(x: float) -> float:
        return struct.unpack("<f", struct.pack("<f", x))[0]

    def _eq(a, b) -> bool:
        # f32-aware equality: the wire rounds every float to 32 bits.
        if isinstance(a, float) and isinstance(b, float):
            return _f32(a) == _f32(b)
        if isinstance(a, dict) and isinstance(b, dict):
            return (a.keys() == b.keys()
                    and all(_eq(a[k], b[k]) for k in a))
        if isinstance(a, (list, tuple)) and isinstance(b, (list, tuple)):
            return len(a) == len(b) and all(_eq(x, y) for x, y in zip(a, b))
        return a == b

    # 1. Round-trip: canonical ticks -> decode -> re-encode identical bytes.
    ticks = [_rich_tick(10), _rich_tick(11)]
    ticks[1]["decisions"] = ticks[1]["decisions"][:1]
    for t in ticks:
        canonical_tick(t)
    data = encode_file("lion", ticks)
    header, got = decode_file(data)
    check("header", header["version"] == 2 and header["plugin"] == "lion"
          and header["tick_count"] == 2)
    check("round-trip fields",
          all(_eq(w, g) for w, g in zip(ticks, got)))
    check("round-trip file bytes", encode_file("lion", got) == data)

    # 2. v1 compat: no decisions on the wire, decoded decisions empty.
    data_v1 = encode_file("lion", ticks, version=1)
    h1, got1 = decode_file(data_v1)
    check("v1 decodes", h1["version"] == 1
          and all(t["decisions"] == [] for t in got1))
    check("v1 orders survive",
          [len(t["orders"]) for t in got1] == [1, 1])

    # 3. Errors mirror the C++ strings.
    for blob, want in [
            (b"XXXX" + data[4:], "not a replay file"),
            (data[:4] + struct.pack("<H", 3) + data[6:],
             "unsupported replay version 3 (expected 2)"),
            (data[:HEADER_SIZE + 2], "truncated at tick 0")]:
        try:
            decode_file(blob)
            check(f"error {want!r}", False)
        except ReplayError as e:
            check(f"error {want!r}", str(e).startswith(want))

    # 3b. SAM-237: too-new files get the compat hint, other errors stay bare.
    import io as _io
    from contextlib import redirect_stdout as _redirect
    _buf = _io.StringIO()
    with _redirect(_buf):
        _invalid("f.fdrp",
                 ReplayError("unsupported replay version 3 (expected 2)"))
    check("too-new hint",
          "unsupported replay version 3 (expected 2)" in _buf.getvalue()
          and "formats.py explain recording" in _buf.getvalue())
    _buf2 = _io.StringIO()
    with _redirect(_buf2):
        _invalid("f.fdrp", ReplayError("truncated"))
    check("other errors stay bare", "совет" not in _buf2.getvalue())

    # 4. Diff: identical -> "", mutated order -> first tick/field.
    check("diff identical", compare_outputs(got, got) == "")
    mutated = copy.deepcopy(got)
    mutated[1]["orders"][0]["int_param"] = 5
    canonical_tick(mutated[1])
    d = compare_outputs(got, mutated)
    check("diff names tick/order/field",
          d == "tick 11 order 0 field 'int_param' differs")

    # 4b. Cross-language golden (mirrors C++ SortOrders in
    # host/include/replay.hpp): ability sorts before target_pos.
    def _order(ability: int, x: float) -> dict:
        return {"order": 4, "issuer": 3, "target_unit": 9,
                "target_pos": (x, 0.0, 0.0), "ability": ability,
                "queue": 0, "show_effects": 0, "execute_fast": 0,
                "is_from_script": 0,
                "vector_direction": (0.0, 0.0, 0.0), "int_param": 0}

    t_ab = _blank_tick(10)
    t_ab["orders"] = [_order(30, 0.0), _order(20, 100.0)]
    canonical_tick(t_ab)
    check("orders sort ability before pos",
          [o["ability"] for o in t_ab["orders"]] == [20, 30])
    data_ab = encode_file("lion", [t_ab])
    _, got_ab = decode_file(data_ab)
    check("orders ability-pos round-trip",
          [o["ability"] for o in got_ab[0]["orders"]] == [20, 30]
          and encode_file("lion", got_ab) == data_ab)

    # 4c. Decisions sort is total: equal (tick, chain, tag) still orders
    # by the remaining fields instead of keeping wire order.
    t_dd = _blank_tick(10)
    t_dd["decisions"] = [
        {"tick": 10, "game_time": 1.0, "category": 0, "channel_mask": 0,
         "priority": 100, "tag_hash": 7, "actor": 9,
         "pos": (0.0, 0.0, 0.0), "chain_id": 1},
        {"tick": 10, "game_time": 1.0, "category": 0, "channel_mask": 0,
         "priority": 100, "tag_hash": 7, "actor": 3,
         "pos": (0.0, 0.0, 0.0), "chain_id": 1}]
    canonical_tick(t_dd)
    check("decisions tie broken by actor",
          [d["actor"] for d in t_dd["decisions"]] == [3, 9])

    # 4d. Broken bytes and missing files are INVALID, not tracebacks.
    try:
        Reader(struct.pack("<I", 1) + b"\xff").string()
        check("bad utf-8 rejected", False)
    except ReplayError:
        check("bad utf-8 rejected", True)
    check("missing file INVALID", cmd_info("/nonexistent-xyz.fdrp") == 1)

    # 4e. Golden (SAM-221): committed recording verifies, renders stable
    # show text, matches the pinned expected; a mutation mismatches.
    with tempfile.TemporaryDirectory() as tmp:
        fx = os.path.join(tmp, "g.fdrp")
        with open(fx, "wb") as f:
            f.write(data)
        ex = os.path.join(tmp, "g.expected")
        _, g_ticks = decode_file(data)
        with open(ex, "w", encoding="utf-8") as f:
            f.write(render_show_all(fx, g_ticks))
        check("golden ok", cmd_golden(fx, ex) == 0)
        with open(ex, "a", encoding="utf-8") as f:
            f.write("extra line\n")
        check("golden mismatch", cmd_golden(fx, ex) == 2)
        check("golden bad file", cmd_golden(fx, ex + ".missing") == 2)
        with open(fx, "r+b") as f:
            f.seek(0)
            f.write(b"XXXX")
        check("golden invalid", cmd_golden(fx, ex) == 1)

    # 5. Prune: age + size budgets, sidecars follow, dry-run keeps.
    with tempfile.TemporaryDirectory() as tmp:
        paths = []
        for i, (age_days, size) in enumerate(
                [(30, 100), (1, 100), (1, 100)]):
            p = os.path.join(tmp, f"m{i}.fdrp")
            with open(p, "wb") as f:
                f.write(b"x" * size)
            old = time.time() - age_days * 86400.0
            os.utime(p, (old, old))
            with open(p + ".journal", "w") as f:
                f.write("j")
            paths.append(p)
        rc = cmd_prune(tmp, 10**9, 7.0, True)
        check("prune dry-run keeps",
              rc == 0 and all(os.path.exists(p) for p in paths))
        rc = cmd_prune(tmp, 150, 7.0, False)
        check("prune age+size",
              rc == 0 and not os.path.exists(paths[0])
              and not os.path.exists(paths[0] + ".journal")
              and not os.path.exists(paths[1])
              and os.path.exists(paths[2]))
    print(f"self-test: {len(fails)} failures")
    return 1 if fails else 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(prog="f3n replay",
                                 description="match recordings without "
                                             "the game (SAM-214)")
    ap.add_argument("--self-test", action="store_true")
    sub = ap.add_subparsers(dest="cmd")
    sub.add_parser("info").add_argument("file")
    sub.add_parser("verify").add_argument("file")
    sh = sub.add_parser("show")
    sh.add_argument("file")
    sh.add_argument("--tick", type=int, default=None)
    sh.add_argument("--chain", type=int, default=0)
    df = sub.add_parser("diff")
    df.add_argument("left")
    df.add_argument("right")
    gd = sub.add_parser("golden")
    gd.add_argument("file")
    gd.add_argument("expected")
    pr = sub.add_parser("prune")
    pr.add_argument("dir")
    pr.add_argument("--max-bytes", type=int, default=256 * 1024 * 1024)
    pr.add_argument("--max-age-days", type=float, default=30.0)
    pr.add_argument("--dry-run", action="store_true")
    sub.add_parser("run").add_argument("file")
    args = ap.parse_args(argv)
    if args.self_test:
        return self_test()
    if args.cmd == "info":
        return cmd_info(args.file)
    if args.cmd == "verify":
        return cmd_verify(args.file)
    if args.cmd == "show":
        return cmd_show(args.file, args.tick, args.chain)
    if args.cmd == "diff":
        return cmd_diff(args.left, args.right)
    if args.cmd == "golden":
        return cmd_golden(args.file, args.expected)
    if args.cmd == "prune":
        return cmd_prune(args.dir, args.max_bytes, args.max_age_days,
                         args.dry_run)
    if args.cmd == "run":
        return cmd_run(args.file)
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main())
