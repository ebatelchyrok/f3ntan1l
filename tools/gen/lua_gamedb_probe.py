"""Probe for `just game-database-check`: full Lua game DB as JSON.

Uses the REAL `parse_lua_game_dumps` parser; the Rust port consumes the
spec tables while the lua table syntax itself stays Python-side. Only
JSON-serializable projections are dumped (threat profiles, tether ranges
and save tables included).
"""

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, "tools")

from gen.probe_inputs import (  # noqa: E402
    parse_lua_game_dumps,
    resolve_lua_lib_dir,
)


def _num(x):
    if isinstance(x, bool):
        return x
    if isinstance(x, (int, float)):
        return x
    return x


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()

    repo_root = Path(__file__).resolve().parents[2]
    lua_db = parse_lua_game_dumps(resolve_lua_lib_dir(repo_root, None))
    data = {
        "items": lua_db.items,
        "abilities": lua_db.abilities,
        "heroes": lua_db.heroes,
        "threat_profiles": lua_db.threat_profiles,
        "tether_ranges": {k: _num(v) for k, v in lua_db.tether_ranges.items()},
        "threats_on_self": lua_db.threats_on_self,
        "save_kinds": lua_db.save_kinds,
        "save_geometry": lua_db.save_geometry,
    }
    args.out.write_text(json.dumps(data), encoding="utf-8")
    print(
        f"[lua_gamedb_probe] wrote {args.out} "
        f"({len(lua_db.items)} items, {len(lua_db.abilities)} abilities, "
        f"{len(lua_db.heroes)} heroes)"
    )


if __name__ == "__main__":
    main()
