# Steam Source 2 / Dota 2 dumps and tooling

This directory holds raw dumps produced by the vendored Source 2 schema + RTTI
extractor (`dezlock-dump.exe`, source tree: `dezlock-dump/`).

## Layout

- `dezlock-dump.exe` / `dezlock-worker.dll` — the vendored dumper (read-only, no game modification).
- `dezlock-dump/` — full source of the dumper (C++/CMake project).
- `schema-dump/<game>/` — generated dumps: `client.txt`, `server.txt`, `_globals.txt`,
  `_protobuf-messages.txt`, `sdk/`, `signatures/`, `interfaces/`, `_all-vtables.hpp`, …
- `patterns.json` — runtime-scannable patterns for global pointers (`dota2`, `cs2`, `deadlock`…);
  its `probe_entries` array holds the read-only gameplay-probe signatures used by
  `fenv-schema/worker` (validated by `worker/tools/check_probe_patterns.py`).
- `sdk-cherry-pick.json` — inline helpers injected into generated structs.

## Regenerating (human entry points)

| Command | What it does |
|---|---|
| `just dump` | Снять схему с запущенной Dota 2 (`source2-dump/dezlock-dump.exe`, нужен админ). Игру не меняет. |
| `just regen [dump_dir]` | Самый свежий `source2-dump/schema-dump/*` копируется в `third_party/internal-sdk`, паттерны собираются из `patterns.json` без RVA, затем генерируются доменные типы. |
| `just update-offsets` | `git fetch` субмодуля [dota2dumped](https://github.com/ikhsanprasetyo/dota2dumped) и тот же `regen`. |
| `just doctor` | Тулчейн и входы генерации. Путей к чужим дискам нет. |

Generators pick inputs automatically; overrides (env vars, in `tools/gen_domain_sdk.py`):
`FENTANYL_DUMP_DIR`, `FENTANYL_DOTA2DUMPED_DIR`, `FENTANYL_VPK_DIR`, `FENTANYL_WRAPPER_ZIP`,
`FENTANYL_LUA_LIB_DIR`.
