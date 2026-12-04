"""Probe for class-header gates: lua ability behaviors as JSON.

Maps each lua ability aname to its string behavior list (like
`augment_discovery_from_lua` reads them), sorted by aname. The Rust port
consumes the map to resolve DOTA_ABILITY_BEHAVIOR_* flags.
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


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()

    repo_root = Path(__file__).resolve().parents[2]
    lua_db = parse_lua_game_dumps(resolve_lua_lib_dir(repo_root, None))
    out = {}
    for aname in sorted(lua_db.abilities):
        spec = lua_db.abilities[aname]
        beh = spec.get("behavior") if isinstance(spec, dict) else None
        out[aname] = [b for b in beh if isinstance(b, str)] if isinstance(beh, list) else []
    args.out.write_text(json.dumps(out), encoding="utf-8")
    print(f"[lua_abilities_probe] wrote {args.out} ({len(out)} anames)")


if __name__ == "__main__":
    main()
