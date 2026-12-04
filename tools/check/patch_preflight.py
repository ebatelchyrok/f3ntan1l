#!/usr/bin/env python3
"""Fail-closed preflight for a game patch: can the SDK still be trusted?

One command answers the only question that matters after Dota 2 updates:
*"do the committed patterns, layouts and the live dump pipeline still describe
the build that is installed right now?"* Every gate maps to one evidence layer,
and the script refuses to call anything green that it did not actually verify:

  revision-pin          `source2-dump/EXPECTED_REVISION` == steam.inf
                        SourceRevision, ClientVersion == ServerVersion. A new
                        build makes every live-path result meaningless, so a
                        mismatch is a hard RED and the runbook says "do not
                        trust live paths" (docs/post-patch-runbook.md).
  schema-check          tools/check/check_schema_manifest.py -- committed manifest vs
                        the newest schema dump (missing/unreadable dump is RED).
  patterns-check        tools/check/check_patterns.py -- every generated header
                        resolver comes from patterns.json, no stale namespace.
  entity-patterns-check tools/check/check_entity_patterns.py -- the entity semantic
                        cluster resolves once, at the documented anchor, with the
                        documented displacements in the installed client.dll.
  probe-patterns-check  source2-dump/fenv-schema/worker/tools/check_probe_patterns.py
                        -- the worker probe table matches patterns.json and each
                        signature still hits its documented anchor.
  dump-probe            native `fenv-schema dump --dry-run` when the tool is
                        built (PE validation, nothing injected); otherwise a
                        source-mode equivalent: the required game modules parse
                        as PE and the newest live IR is a readable live-mode
                        dump.

Exit codes: 0 only when every gate is GREEN; 1 when any gate is RED; 2 when
no gate is RED but at least one gate is SKIP. SKIP is never reported as GREEN,
and failing gates print the exact command to run next.

Override the pinned build to test the mismatch path without editing the pin:

  set FENTANYL_EXPECTED_REVISION=1        # or --expected-revision 1
  just patch-check

CLI:
  python tools/check/patch_preflight.py [--expected-revision <rev>]
                                  [--steam-dota-dir <dir>] [--pin <file>]
                                  [--fenv-schema-exe <path>] [--live-ir <path>]
                                  [--game dota2] [--verbose]
"""

from __future__ import annotations

import argparse
import os
import re
import struct
import subprocess
import sys
from dataclasses import dataclass, field
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from lib.fentanyl_paths import steam_dota_dir as _steam_dota_dir

DEFAULT_STEAM_DOTA: Path | None = _steam_dota_dir()
DEFAULT_PIN = REPO_ROOT / "source2-dump" / "EXPECTED_REVISION"
DEFAULT_FENV_SCHEMA_EXE = (
    REPO_ROOT
    / "source2-dump"
    / "fenv-schema"
    / "build"
    / "bin"
    / "Release"
    / "fenv-schema.exe"
)
PROBE_CHECKER = (
    REPO_ROOT
    / "source2-dump"
    / "fenv-schema"
    / "worker"
    / "tools"
    / "check_probe_patterns.py"
)
PROBE_HEADER = (
    REPO_ROOT / "source2-dump" / "fenv-schema" / "worker" / "src" / "probe_patterns.hpp"
)
PATTERNS_JSON = REPO_ROOT / "source2-dump" / "patterns.json"
RUNBOOK = "docs/post-patch-runbook.md"

GREEN = "GREEN"
RED = "RED"
SKIP = "SKIP"
SCHEMA_SKIP_LINE = (
    "WARN: no schema dump found (source2-dump/schema-dump/); drift check skipped"
)

# Game-side layout, verified with `dir` on this machine (build 6989):
#   <steam>/game/dota/bin/win64/client.dll, server.dll
#   <steam>/game/bin/win64/engine2.dll, schemasystem.dll
#   <steam>/game/dota/steam.inf          (build identity)
GAME_MODULE_DIRS = (
    ("dota", "bin", "win64"),
    ("bin", "win64"),
)
REQUIRED_MODULES = ("client.dll", "server.dll", "schemasystem.dll", "engine2.dll")
STEAM_INF_REL = ("game", "dota", "steam.inf")


@dataclass
class Gate:
    name: str
    status: str
    detail: str
    next_command: str = ""
    output: list[str] = field(default_factory=list)


@dataclass
class BuildInfo:
    client_version: str = ""
    server_version: str = ""
    source_revision: str = ""
    version_date: str = ""
    path: Path | None = None


def _env(name: str, default: str = "") -> str:
    return os.environ.get(name, default) or default


def parse_steam_inf(path: Path) -> BuildInfo | str:
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        return f"cannot read {path}: {exc}"
    info = BuildInfo(path=path)
    for raw in text.splitlines():
        line = raw.strip()
        if not line or line.startswith("//") or "=" not in line:
            continue
        key, _, value = line.partition("=")
        key = key.strip()
        value = value.strip()
        if key == "ClientVersion":
            info.client_version = value
        elif key == "ServerVersion":
            info.server_version = value
        elif key == "SourceRevision":
            info.source_revision = value
        elif key == "VersionDate":
            info.version_date = value
    if not info.source_revision:
        return f"{path} has no SourceRevision line"
    if not info.client_version:
        return f"{path} has no ClientVersion line"
    return info


def read_pin(path: Path) -> str | None:
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return None
    for line in text.splitlines():
        line = line.strip()
        if line and not line.startswith("#"):
            return line
    return None


def gate_revision(
    pin_path: Path, expected_override: str | None, steam_dota: Path | None
) -> tuple[Gate, BuildInfo | None, bool]:
    """Build-identity gate. Returns (gate, build_info, revision_ok)."""
    if steam_dota is None:
        return (
            Gate(
                "revision-pin",
                RED,
                "Dota 2 install not found "
                "(set --steam-dota-dir / FENTANYL_STEAM_DOTA_DIR / "
                "FENTANYL_DOTA2_BIN_DIR, or install via Steam)",
                f"check --steam-dota-dir / FENTANYL_STEAM_DOTA_DIR; runbook {RUNBOOK}#0-build-identity",
            ),
            None,
            False,
        )
    steam_inf = steam_dota.joinpath(*STEAM_INF_REL)
    parsed = parse_steam_inf(steam_inf)
    if isinstance(parsed, str):
        return (
            Gate(
                "revision-pin",
                RED,
                parsed,
                f"check --steam-dota-dir / FENTANYL_STEAM_DOTA_DIR; runbook {RUNBOOK}#0-build-identity",
            ),
            None,
            False,
        )
    build = parsed

    pinned = expected_override or read_pin(pin_path)
    source = "--expected-revision" if expected_override else str(pin_path)
    if not pinned:
        return (
            Gate(
                "revision-pin",
                RED,
                f"no pinned revision ({pin_path} missing or empty)",
                f"write the current SourceRevision {build.source_revision} to {pin_path} "
                f"only after a full green run + live re-dump ({RUNBOOK}#0-build-identity)",
            ),
            build,
            False,
        )

    problems: list[str] = []
    if build.client_version != build.server_version:
        problems.append(
            f"mixed install: ClientVersion={build.client_version} != "
            f"ServerVersion={build.server_version}"
        )
    if pinned != build.source_revision:
        problems.append(
            f"pinned={pinned} but steam.inf SourceRevision={build.source_revision} "
            f"(ClientVersion {build.client_version}, {build.version_date or 'no date'})"
        )

    if problems:
        detail = (
            "contract UNVERIFIED for this build, do not trust live paths -- "
            + "; ".join(problems)
        )
        return (
            Gate(
                "revision-pin",
                RED,
                detail,
                f"read {RUNBOOK}#0-build-identity; do NOT update {pin_path} until "
                f"every gate is green AND the live re-dump matches",
            ),
            build,
            False,
        )

    return (
        Gate(
            "revision-pin",
            GREEN,
            f"SourceRevision {build.source_revision} == pin ({source}); "
            f"Client {build.client_version} == Server {build.server_version}",
        ),
        build,
        True,
    )


def _run(args: list[str], timeout: int, verbose: bool) -> tuple[int, str]:
    env = dict(os.environ)
    env.setdefault("PYTHONIOENCODING", "utf-8")
    try:
        proc = subprocess.run(
            args,
            cwd=str(REPO_ROOT),
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            timeout=timeout,
            env=env,
        )
    except (OSError, subprocess.TimeoutExpired) as exc:
        return 1, f"FAILED to run {' '.join(args)}: {exc}"
    text = (proc.stdout or "") + (proc.stderr or "")
    if verbose:
        text = f"$ {' '.join(args)}\n{text}"
    return proc.returncode, text.rstrip()


def _py(*parts: str) -> list[str]:
    return [sys.executable, *parts]


def gate_schema(verbose: bool) -> Gate:
    rc, text = _run(_py("tools/check/check_schema_manifest.py"), 120, verbose)
    out = text.splitlines()
    if rc == 0 and SCHEMA_SKIP_LINE in out:
        return Gate(
            "schema-check",
            SKIP,
            "no schema dump (source2-dump/schema-dump/); drift check skipped",
            "just dump   # then: just regen",
            out,
        )
    if rc == 0:
        last = out[-1] if out else "ok"
        return Gate("schema-check", GREEN, last, output=out)
    return Gate(
        "schema-check",
        RED,
        "schema manifest check failed (missing/unreadable dump or drift)",
        "just dump   # then: just regen",
        out,
    )


def gate_patterns(verbose: bool, game: str) -> Gate:
    rc, text = _run(_py("tools/check/check_patterns.py", "--game", game), 120, verbose)
    out = text.splitlines()
    if rc == 0:
        last = out[-1] if out else "ok"
        return Gate("patterns-check", GREEN, last, output=out)
    return Gate(
        "patterns-check",
        RED,
        "generated headers and patterns.json disagree",
        "python tools/gen/import_schema.py && just patterns-check",
        out,
    )


def _tooling_failure(text: str) -> bool:
    """True when the child died instead of reporting drift."""
    return (
        "Traceback (most recent call last)" in text
        or "MemoryError" in text
        or "FAILED to run" in text
    )


def gate_entity_patterns(client_dll: Path, patterns: Path, verbose: bool) -> Gate:
    rc, text = _run(
        _py(
            "tools/check/check_entity_patterns.py",
            "--client-dll",
            str(client_dll),
            "--patterns",
            str(patterns),
        ),
        300,
        verbose,
    )
    out = text.splitlines()
    if rc == 0:
        return Gate(
            "entity-patterns-check", GREEN, "cluster pinned, unique anchor", output=out
        )
    if _tooling_failure(text):
        return Gate(
            "entity-patterns-check",
            RED,
            "checker crashed before it could prove the cluster (resource/tooling "
            "error, not layout drift) -- evidence is inconclusive, treat as RED",
            "python tools/check/check_entity_patterns.py  # rerun standalone",
            out,
        )
    return Gate(
        "entity-patterns-check",
        RED,
        "entity semantic cluster no longer resolves as documented",
        f"just dump && just regen; re-derive the cluster ({RUNBOOK}#layer-3-struct-layouts)",
        out,
    )


def gate_probe_patterns(
    client_dll: Path, server_dll: Path, patterns: Path, verbose: bool
) -> Gate:
    rc, text = _run(
        _py(
            str(PROBE_CHECKER),
            "--patterns",
            str(patterns),
            "--header",
            str(PROBE_HEADER),
            "--client-dll",
            str(client_dll),
            "--server-dll",
            str(server_dll),
        ),
        300,
        verbose,
    )
    out = text.splitlines()
    if rc == 0:
        last = out[-1] if out else "ok"
        return Gate("probe-patterns-check", GREEN, last, output=out)
    if _tooling_failure(text):
        return Gate(
            "probe-patterns-check",
            RED,
            "checker crashed before it could prove the anchors (resource/tooling "
            "error, not signature drift) -- evidence is inconclusive, treat as RED",
            "python source2-dump/fenv-schema/worker/tools/check_probe_patterns.py "
            "# rerun standalone with more free memory",
            out,
        )
    return Gate(
        "probe-patterns-check",
        RED,
        "a worker probe signature drifted from patterns.json or its anchor",
        f"just dump; refresh probe_entries + probe_patterns.hpp ({RUNBOOK}#layer-1-pattern-signatures)",
        out,
    )


class PeProbeError(Exception):
    pass


def pe_summary(path: Path) -> dict:
    """Minimal PE header check: MZ/PE, machine, section names. No writes."""
    try:
        size = path.stat().st_size
        with path.open("rb") as handle:
            head = handle.read(8192)
    except OSError as exc:
        raise PeProbeError(f"cannot read {path}: {exc}") from exc
    if len(head) < 0x40 or head[:2] != b"MZ":
        raise PeProbeError(f"{path} is not a PE file (no MZ)")
    e_lfanew = struct.unpack_from("<I", head, 0x3C)[0]
    if head[e_lfanew : e_lfanew + 4] != b"PE\0\0":
        raise PeProbeError(f"{path} has no PE signature")
    coff = e_lfanew + 4
    if coff + 20 > len(head):
        raise PeProbeError(f"{path} has a truncated COFF header")
    machine, nsections = struct.unpack_from("<HH", head, coff)
    opt_size = struct.unpack_from("<H", head, coff + 16)[0]
    sections_at = coff + 20 + opt_size
    sections: list[str] = []
    for index in range(nsections):
        off = sections_at + index * 40
        if off + 8 > len(head):
            raise PeProbeError(f"{path} section table exceeds the header read")
        sections.append(head[off : off + 8].rstrip(b"\0").decode("ascii", "replace"))
    if ".text" not in sections:
        raise PeProbeError(f"{path} has no .text section")
    return {"size": size, "machine": machine, "sections": sections}


def inspect_live_ir(path: Path) -> str:
    """Reads the leading `meta` object of a live IR without parsing 200+ MB."""
    try:
        with path.open("rb") as handle:
            head = handle.read(16384)
        size = path.stat().st_size
        mtime = path.stat().st_mtime
    except OSError as exc:
        raise PeProbeError(f"cannot read {path}: {exc}") from exc
    text = head.decode("utf-8", "replace")
    mode = re.search(r'"mode"\s*:\s*"([^"]+)"', text)
    classes = re.search(r'"schema_class_count"\s*:\s*(\d+)', text)
    fields = re.search(r'"schema_field_count"\s*:\s*(\d+)', text)
    if not mode or not classes or not fields:
        raise PeProbeError(f"{path} has no readable live meta block")
    if mode.group(1) != "live":
        raise PeProbeError(f"{path} mode={mode.group(1)!r}, a live dump is required")
    if int(classes.group(1)) <= 0 or int(fields.group(1)) <= 0:
        raise PeProbeError(f"{path} reports an empty schema")
    return (
        f"{path} live IR: {int(classes.group(1))} classes / "
        f"{int(fields.group(1))} fields, {size / (1024 * 1024):.0f} MB"
    )


def gate_dump_probe(
    exe: Path,
    steam_dota: Path | None,
    live_ir: Path | None,
    verbose: bool,
    requested_live_ir: Path | None = None,
) -> Gate:
    if exe.is_file():
        rc, text = _run([str(exe), "dump", "--dry-run"], 180, verbose)
        out = text.splitlines()
        if rc == 0:
            return Gate(
                "dump-probe",
                GREEN,
                "native dry-run: worker PE valid, nothing injected",
                output=out,
            )
        return Gate(
            "dump-probe",
            RED,
            "native dry-run failed (worker image / injector prerequisites)",
            "just fenv-schema-build && just fenv-schema-dump --dry-run",
            out,
        )

    # No built injector on this machine: run the same preconditions in Python
    # instead of pretending a native probe happened.
    out: list[str] = [
        f"fenv-schema.exe not built at {exe}",
        "source-mode dry run (no injection path is exercised)",
    ]
    problems: list[str] = []
    verified: list[str] = []
    if steam_dota is None:
        problems.append(
            "Dota 2 install not found "
            "(set --steam-dota-dir / FENTANYL_STEAM_DOTA_DIR / "
            "FENTANYL_DOTA2_BIN_DIR)"
        )
    for rel in GAME_MODULE_DIRS:
        if steam_dota is None:
            break
        directory = steam_dota / "game" / Path(*rel)
        if not directory.is_dir():
            continue
        for module in REQUIRED_MODULES:
            candidate = directory / module
            if not candidate.is_file():
                continue
            try:
                info = pe_summary(candidate)
            except PeProbeError as exc:
                problems.append(str(exc))
                continue
            verified.append(module)
            out.append(
                f"  OK {module}: {info['size']} bytes, "
                f"machine=0x{info['machine']:04X}, .text present"
            )
    missing = [module for module in REQUIRED_MODULES if module not in verified]
    if missing:
        problems.append(f"missing/unreadable game modules: {', '.join(missing)}")

    ir_note = "no live IR artifact found"
    if requested_live_ir is not None and (
        live_ir is None or live_ir != requested_live_ir
    ):
        problems.append(f"--live-ir/FENTANYL_LIVE_IR not found: {requested_live_ir}")
        out.append(
            f"  note fell back to {live_ir}"
            if live_ir is not None
            else f"  note {ir_note}"
        )
    elif live_ir is not None:
        try:
            ir_note = inspect_live_ir(live_ir)
            out.append(f"  OK {ir_note}")
        except PeProbeError as exc:
            problems.append(str(exc))
    else:
        out.append(f"  note {ir_note}")

    if problems:
        return Gate(
            "dump-probe",
            RED,
            "; ".join(problems),
            "just fenv-schema-build && just fenv-schema-dump --dry-run",
            out,
        )
    if live_ir is None:
        return Gate(
            "dump-probe",
            SKIP,
            "source-mode: game modules PE-valid; no live IR to compare",
            "just fenv-schema-build && just fenv-schema-dump --dry-run",
            out,
        )
    return Gate(
        "dump-probe",
        GREEN,
        f"source-mode: {len(REQUIRED_MODULES)} modules PE-valid, live IR readable",
        output=out,
    )


def resolve_live_ir(explicit: Path | None) -> Path | None:
    candidates: list[Path] = []
    if explicit is not None:
        candidates.append(explicit)
    if _env("FENTANYL_LIVE_IR"):
        candidates.append(Path(_env("FENTANYL_LIVE_IR")))
    temp = Path(os.environ.get("TEMP", ""))
    if str(temp):
        candidates.append(temp / "fenv-ir.json")
    # Pipeline artifact from `just dump` (repo-local, no machine path).
    candidates.append(
        REPO_ROOT / "source2-dump" / "schema-dump" / "dota2" / "fenv-ir.json"
    )
    for candidate in candidates:
        if candidate and candidate.is_file():
            return candidate
    return None


def render(build: BuildInfo | None, gates: list[Gate], revision_ok: bool) -> None:
    print("=" * 72)
    print("PATCH PREFLIGHT -- build identity, signatures, dump readiness")
    print("=" * 72)
    print(f"repo : {REPO_ROOT}")
    if build is not None and build.path is not None:
        print(f"game : {build.path.parents[2]}")
        print(
            f"build: ClientVersion {build.client_version} / ServerVersion "
            f"{build.server_version} / SourceRevision {build.source_revision}"
            + (f" ({build.version_date})" if build.version_date else "")
        )
    print()
    width = max(len(gate.name) for gate in gates)
    for gate in gates:
        print(f"{gate.name.ljust(width)}  {gate.status:<5} {gate.detail}")
    failed = [gate for gate in gates if gate.status == RED]
    skipped = [gate for gate in gates if gate.status == SKIP]

    for gate in failed + [g for g in gates if g.status == SKIP and g.output]:
        if not gate.output:
            continue
        print()
        print(f"---- {gate.name} ({gate.status}) ----")
        for line in gate.output:
            print(f"  {line}")

    print()
    if failed:
        print(f"RESULT: RED -- {len(failed)} gate(s) failed")
        if not revision_ok:
            print(
                "NOTE: build identity is unverified; any GREEN above is "
                "diagnostic only and must not be trusted for live paths."
            )
        for gate in failed:
            print(f"NEXT ({gate.name}): {gate.next_command}")
        return
    if skipped:
        print(
            f"RESULT: SKIP -- {len(gates) - len(skipped)}/{len(gates)} gate(s) "
            f"verified, {len(skipped)} skipped (see SKIP)"
        )
        for gate in skipped:
            print(f"SKIP ({gate.name}): {gate.next_command}")
        return
    print(f"RESULT: GREEN -- {len(gates)}/{len(gates)} gate(s) verified")


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Fail-closed patch preflight for the Dota 2 SDK.",
    )
    parser.add_argument(
        "--expected-revision",
        default=_env("FENTANYL_EXPECTED_REVISION") or None,
        help="override the pin (env FENTANYL_EXPECTED_REVISION); test-only",
    )
    parser.add_argument(
        "--pin",
        type=Path,
        default=DEFAULT_PIN,
        help=f"revision pin file (default {DEFAULT_PIN})",
    )
    parser.add_argument(
        "--steam-dota-dir",
        type=Path,
        default=None,
        help="Dota 2 install root that contains game/dota/steam.inf "
        "(default: FENTANYL_STEAM_DOTA_DIR, then Steam registry/vdf)",
    )
    parser.add_argument(
        "--fenv-schema-exe",
        type=Path,
        default=Path(_env("FENV_SCHEMA_EXE", str(DEFAULT_FENV_SCHEMA_EXE))),
        help="built fenv-schema.exe; native dry-run is used when it exists",
    )
    parser.add_argument(
        "--live-ir",
        type=Path,
        default=None,
        help="live dump to inspect in source mode (default: %%TEMP%%/fenv-ir.json, "
        "then source2-dump/schema-dump/dota2/fenv-ir.json)",
    )
    parser.add_argument("--game", default="dota2", help="patterns.json game filter")
    parser.add_argument(
        "--verbose", action="store_true", help="echo each child command line"
    )
    args = parser.parse_args()

    steam_dota = args.steam_dota_dir
    if steam_dota is None:
        env_dota = _env("FENTANYL_STEAM_DOTA_DIR")
        steam_dota = Path(env_dota) if env_dota else DEFAULT_STEAM_DOTA
    if steam_dota is None:
        client_dll = server_dll = None
    else:
        client_dll = steam_dota / "game" / "dota" / "bin" / "win64" / "client.dll"
        server_dll = steam_dota / "game" / "dota" / "bin" / "win64" / "server.dll"

    revision_gate, build, revision_ok = gate_revision(
        args.pin, args.expected_revision, steam_dota
    )

    gates: list[Gate] = [revision_gate]
    if (
        client_dll is not None
        and server_dll is not None
        and client_dll.is_file()
        and server_dll.is_file()
    ):
        gates.append(gate_entity_patterns(client_dll, PATTERNS_JSON, args.verbose))
        gates.append(
            gate_probe_patterns(client_dll, server_dll, PATTERNS_JSON, args.verbose)
        )
    else:
        gates.append(
            Gate(
                "entity-patterns-check",
                RED,
                f"client.dll/server.dll not found under "
                f"{client_dll.parent if client_dll is not None else steam_dota}",
                "check --steam-dota-dir / FENTANYL_STEAM_DOTA_DIR",
            )
        )
        gates.append(
            Gate(
                "probe-patterns-check",
                RED,
                "game modules missing, worker signatures cannot be verified",
                "check --steam-dota-dir / FENTANYL_STEAM_DOTA_DIR",
            )
        )

    gates.insert(1, gate_schema(args.verbose))
    gates.insert(2, gate_patterns(args.verbose, args.game))

    live_ir = resolve_live_ir(args.live_ir)
    requested_live_ir = args.live_ir or (
        Path(_env("FENTANYL_LIVE_IR")) if _env("FENTANYL_LIVE_IR") else None
    )
    gates.append(
        gate_dump_probe(
            args.fenv_schema_exe,
            steam_dota,
            live_ir,
            args.verbose,
            requested_live_ir,
        )
    )

    render(build, gates, revision_ok)
    if any(gate.status == RED for gate in gates):
        return 1
    if any(gate.status == SKIP for gate in gates):
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
