# spdlog (vendored) — notes for this repository

Upstream: <https://github.com/gabime/spdlog> (MIT), pinned at v1.17.0 —
see `UPSTREAM_COMMIT` for the exact revision and the update procedure
(copy the new tree over this directory, re-apply the deletions above,
rebuild dependents).

Header-only usage only: `SPDLOG_COMPILED_LIB` is never defined, so the
`src/` tree is not vendored at all. Consumed by kananlib's logging macros
(which degrade to no-ops if the headers were absent — vendoring them keeps
logging live). Host-only: never add to COFF (.obj) plugin targets.

## Decision (2026-12, SAM-48): kananlib-only dependency, not a unified logger

spdlog stays exactly what it is — the logging backend behind kananlib's
macros (`//third_party/kananlib:kananlib` → `//third_party/spdlog:spdlog`,
plus the CMake `fetch-spdlog` path). It is deliberately NOT adopted as the
unified logger for host/tools: the host has its own minimal log surface and
fenv-schema ships `worker_log.cpp`, both intentionally dependency-free;
pulling a formatting-heavy logger into the host would widen the injection
surface for zero functional gain. Revisit only if a host tool needs
structured/log-rotated output that the minimal loggers cannot provide.
