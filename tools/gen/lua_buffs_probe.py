"""Probe for `just buff-ids-check`: sorted lua modifier names as JSON.

Union of threat_profiles / tether_ranges / threats_on_self keys, exactly
like `augment_discovery_from_lua`. Uses the REAL `parse_lua_game_dumps`
parser; the Rust port consumes the name list.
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
    names = sorted(
        set(lua_db.threat_profiles.keys())
        | set(lua_db.tether_ranges.keys())
        | set(lua_db.threats_on_self.keys())
    )
    args.out.write_text(json.dumps(names), encoding="utf-8")
    print(f"[lua_buffs_probe] wrote {args.out} ({len(names)} names)")


if __name__ == "__main__":
    main()
