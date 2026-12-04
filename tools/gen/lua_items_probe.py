"""Probe for `just item-ids-check`: sorted lua item inames as JSON.

Uses the REAL `parse_lua_game_dumps` parser; the Rust port consumes the
iname list (behavior flags don't affect the ItemId section) so the lua
table syntax itself stays Python-side.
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
    inames = sorted(lua_db.items)
    args.out.write_text(json.dumps(inames), encoding="utf-8")
    print(f"[lua_items_probe] wrote {args.out} ({len(inames)} inames)")


if __name__ == "__main__":
    main()
