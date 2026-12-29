# source2-dump/vscript-api (vendored dump) — notes for this repository

Raw VScript (Lua) API dump of Dota 2: per-class function signatures
(`lua_client.json`, `lua_server.json`, `lua_server_enums.json`), the
per-build sweep of the whole VScript surface split across engine binaries
(`buckets_<build>.tsv`, `sweep_<build>.tsv`), and the manual review that
assigns every function a disposition (`p1..p5_disposition.tsv`).

## Pin

- Dump build: **6996** (file suffixes `*_6996.tsv`), SourceRevision
  `11274611` — `EXPECTED_REVISION` in this directory.
- Game pin the SDK currently targets: `source2-dump/EXPECTED_REVISION`
  (`11300839`, build 7004). It differs from the dump pin: the sweep data is
  stale until the next re-dump, and the gate says so loudly (see below).

## Consumer

`just vscript-coverage-check` (also run in CI job `checks`) →
`tools/check/vscript_coverage.py`:

- `sweep_<build>.tsv` and `buckets_<build>.tsv` must name the same build and
  the same function set (no duplicates);
- every `p*_disposition.tsv` row names a sweep function and has a known
  disposition (`facade`, `mapped`, `held`, `server`, `held-server`);
- every `facade` row resolves to an implemented symbol in the committed SDK
  headers (`path:line` rows: name within ±15 lines of the pinned line;
  `path::..::Symbol` rows: `Symbol(` defined in that header);
- freshness: this directory's `EXPECTED_REVISION` vs the game pin
  `source2-dump/EXPECTED_REVISION`; mismatch prints a WARN (not a failure) so
  stale sweeps never pass silently.

`python3 tools/check/vscript_coverage.py --self-test` proves the gate flags a
missing symbol, an orphan disposition row, an unknown disposition and a stale
pin.

## Updating on patch-day (together with `EXPECTED_REVISION`)

1. Re-dump the VScript API for the new build (`buckets_<new>.tsv`,
   `sweep_<new>.tsv`, `lua_*.json`); remove the old `*_<old>.tsv` pair so the
   gate keeps seeing exactly one build.
2. Update `EXPECTED_REVISION` here to the new SourceRevision.
3. Re-review `p1..p5_disposition.tsv`: rename/retire rows for changed
   functions, re-pin `path:line` targets.
4. `just vscript-coverage-check` must be green with no WARN.
