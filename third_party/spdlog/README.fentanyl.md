# spdlog (vendored) — notes for this repository

Upstream: <https://github.com/gabime/spdlog> (MIT), pinned at v1.17.0 —
see `UPSTREAM_COMMIT` for the exact revision and the update procedure
(copy the new tree over this directory, re-apply the deletions above,
rebuild dependents).

Header-only usage only: `SPDLOG_COMPILED_LIB` is never defined, so the
`src/` tree is not vendored at all. Consumed by kananlib's logging macros
(which degrade to no-ops if the headers were absent — vendoring them keeps
logging live). Host-only: never add to COFF (.obj) plugin targets.
