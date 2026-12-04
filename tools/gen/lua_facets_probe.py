"""Probe for `just tail-ids-check`: sorted lua facet names as JSON.

Union of `facets` lists over the generated hero roster
(canonical heroes + discovered extras), exactly like the FacetId section.
Uses input-layer discovery + lua parsing; the Rust port consumes the union.
"""

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, "tools")

from gen.probe_inputs import (  # noqa: E402
    DEFAULT_ZIP,
    hero_roster_names,
    lua_hero_spec,
    parse_lua_game_dumps,
    resolve_dump_dir,
    resolve_lua_lib_dir,
    resolve_vpk_dir,
)


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--canonical-heroes", type=Path, required=True)
    ap.add_argument("--wrapper-zip", type=Path, default=None)
    ap.add_argument("--vpk-dir", type=Path, default=None)
    ap.add_argument("--dump-dir", type=Path, default=None)
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()

    repo_root = Path(__file__).resolve().parents[2]
    canon = json.loads(args.canonical_heroes.read_text(encoding="utf-8"))
    canon_names = [e["name"] for e in canon]
    canon_clses = [e["cls"] for e in canon]

    zip_path = args.wrapper_zip or DEFAULT_ZIP
    dump_dir = resolve_dump_dir(repo_root, args.dump_dir)
    resolve_vpk_dir(args.vpk_dir)

    roots: list[Path] = []
    if dump_dir:
        base = (
            (dump_dir / "internal-sdk")
            if (dump_dir / "internal-sdk").exists()
            else dump_dir
        )
        for sub in ("client/structs", "client", "server/structs", "server"):
            p = base / sub
            if p.exists():
                roots.append(p)
    tp = repo_root / "third_party" / "internal-sdk" / "client" / "structs"
    if tp.exists() and tp not in roots:
        roots.append(tp)

    lua_db = parse_lua_game_dumps(resolve_lua_lib_dir(repo_root, None))
    lua_hnames = sorted(lua_db.heroes.keys())
    roster = hero_roster_names(
        canon_names, canon_clses, zip_path, roots, lua_hnames
    )

    facet_set: set[str] = set()
    for hname in roster:
        facets = lua_hero_spec(lua_db, hname).get("facets")
        if isinstance(facets, list):
            facet_set.update(f for f in facets if isinstance(f, str))
    names = sorted(facet_set)
    args.out.write_text(json.dumps(names), encoding="utf-8")
    print(f"[lua_facets_probe] wrote {args.out} ({len(names)} facets)")


if __name__ == "__main__":
    main()
