# Map data extraction (SAM-182, [owner-check])

Static map tables live in `sdk/include/dota/generated/map_data.gen.hpp`
(`dota::map_data`): ward spots, rune spawns, neutral camp boxes, lane
waypoints, objective spots. Typed zones (`dota::map::Zone`,
`dota::map::CollectStaticZones`) and the BVH index (`dota::map::BvhIndex`)
in `sdk/include/dota/map_index.hpp` build on these tables plus the
canonical `dota::map` constants — no invented coordinates (AGENTS.md §2).

## Current committed state

- Ward spots: 100 rows parsed from the real VPK (`scripts/ward_locations.txt`).
- Rune spawns, camp boxes, lane waypoints, objective spots: empty. This is
  an honest parse result, not a placeholder: the compiled map's entity lump
  (`default_ents.vents_c`, 129631 bytes) has an undecodable record payload
  (high-entropy bytes, no recognized compression), so per-class positions
  cannot be extracted; the generator probe in the header records this.
- Lane/Roshan/HighGround static zones: no committed source. Build them live
  (World queries, Roshan entity, GridNav) and push them into the same
  `BvhIndex`; `CollectStaticZones` documents this per kind.

## Extraction command (real game files)

Requires a Dota 2 install. The generator was retired from `tools/`; the
exact revision kept in history is bit-stable for the current header:

```powershell
$VPK = "C:\Program Files (x86)\Steam\steamapps\common\dota 2 beta\game\dota"
git show 4651faabb:tools/gen_map_data.py | python3 - --vpk "$VPK" `
  --out sdk/include/dota/generated/map_data.gen.hpp `
  --dump /tmp/map_probe.txt
```

Linux shell equivalent:

```sh
VPK="$HOME/.steam/steam/steamapps/common/dota 2 beta/game/dota"
git show 4651faabb:tools/gen_map_data.py \
  | python3 - --vpk "$VPK" \
  --out sdk/include/dota/generated/map_data.gen.hpp \
  --dump /tmp/map_probe.txt
```

What it reads inside the VPK dir: `pak01_dir.vpk`
(`scripts/ward_locations.txt`, `resource/overviews/dota.txt`) and
`maps/dota.vpk` (compiled entity lump + `world_layer_*` lumps). Missing
VPK or missing files: warns on stderr and exits 0 without touching the
output, so regeneration never breaks machines without the game installed.

## Acceptance after extraction

- `World::WardSpots()` non-empty, ids sorted/unique (Suite 26).
- Every camp box has a matching `ZoneKind::Camp` zone by row id with
  `Zone::Contains(center)` (Suite SAM-182 §3).
- Every rune spawn is `GridNav::IsTraversable` (Suite SAM-182 §3).
- If the entity lump ever decodes (new format findings), camp/rune tables
  grow and the same suites turn from SKIP into real coverage with no code
  changes — that is the day-one check for this document.
