#!/usr/bin/env python3
"""Shared workspace path resolution for Fentanyl codegen tools.

Single contract for which schema dump we generate from:

* explicit --dump-dir / FENTANYL_DUMP_DIR wins when it exists;
* otherwise the freshest source2-dump/schema-dump entry wins;
* ties on mtime resolve by directory name (deterministic: plain
  max(mtime) depended on scandir order on some platforms);
* third_party fallback and accepted layouts stay per-caller options
  so every tool keeps its historical contract - only the selection
  algorithm is shared.

All tool scripts run as (python tools/<pkg>/<name>.py) from the repo root;
each inserts tools/ on sys.path, so (from lib.fentanyl_paths import ...)
resolves uniformly from every package.
"""

from __future__ import annotations

import os
from pathlib import Path

SCHEMA_DUMP_SUBDIR = Path("source2-dump") / "schema-dump"

def env_path(name: str):
    raw = os.environ.get(name)
    if not raw:
        return None
    path = Path(raw).expanduser()
    return path if path.exists() else None

def is_dump_dir(path, layouts=("internal-sdk", "client")):
    return bool(path) and any((path / lay).is_dir() for lay in layouts)

def iter_schema_dumps(repo_root):
    schema_root = repo_root / SCHEMA_DUMP_SUBDIR
    if not schema_root.is_dir():
        return []
    return sorted(
        (p for p in schema_root.iterdir() if p.is_dir()), key=lambda p: p.name
    )

def iter_dump_dirs(repo_root):
    dirs = []
    env_dir = env_path("FENTANYL_DUMP_DIR")
    if env_dir:
        dirs.append(env_dir)
    dirs.extend(iter_schema_dumps(repo_root))
    dirs.append(repo_root / "third_party")
    return dirs

def newest_dump_dir(repo_root, *, fallback_to_third_party=True,
                    layouts=("internal-sdk", "client")):
    candidates = []
    env_dir = env_path("FENTANYL_DUMP_DIR")
    if env_dir and is_dump_dir(env_dir, layouts):
        candidates.append(env_dir)
    candidates.extend(
        p for p in iter_schema_dumps(repo_root) if is_dump_dir(p, layouts)
    )
    if not candidates:
        if not fallback_to_third_party:
            return None
        fallback = repo_root / "third_party"
        return fallback if is_dump_dir(fallback, layouts) else None
    return max(candidates, key=lambda p: (p.stat().st_mtime, p.name))


def _steam_roots_from_registry() -> list[Path]:
    """Steam library roots from the Windows registry (no hardcoded drives)."""
    roots: list[Path] = []
    try:
        import winreg

        for hive, subkey in (
            (winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam"),
            (winreg.HKEY_LOCAL_MACHINE, r"SOFTWARE\Valve\Steam"),
            (winreg.HKEY_LOCAL_MACHINE, r"SOFTWARE\Wow6432Node\Valve\Steam"),
        ):
            try:
                with winreg.OpenKey(hive, subkey) as key:
                    value, _ = winreg.QueryValueEx(key, "SteamPath")
                if value:
                    roots.append(Path(value))
            except OSError:
                continue
    except ImportError:
        pass
    return roots


def _libraries_from_vdf(steam_root: Path) -> list[Path]:
    """Parse steamapps/libraryfolders.vdf for extra library dirs (v2/v3)."""
    vdf = steam_root / "steamapps" / "libraryfolders.vdf"
    libs: list[Path] = [steam_root]
    try:
        text = vdf.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return libs
    import re

    for match in re.finditer(r'"path"\s+"([^"]+)"', text):
        libs.append(Path(match.group(1).replace("\\\\", "\\")))
    for match in re.finditer(r'"(\d+)"\s+"([^"]+)"', text):
        candidate = Path(match.group(2).replace("\\\\", "\\"))
        if candidate.is_dir() and candidate not in libs:
            libs.append(candidate)
    return libs


def steam_dota_dir() -> Path | None:
    """Resolve <steam>/.../dota 2 beta without machine-specific defaults.

    Precedence: FENTANYL_STEAM_DOTA_DIR / FENTANYL_DOTA2_BIN_DIR (bin -> root),
    then registry SteamPath + libraryfolders.vdf. A candidate wins only when
    it contains game/dota/steam.inf. Returns None when nothing resolves
    (callers must warn+skip, never guess a drive).
    """
    env_dir = env_path("FENTANYL_STEAM_DOTA_DIR")
    if env_dir and (env_dir / "game" / "dota" / "steam.inf").is_file():
        return env_dir
    env_bin = env_path("FENTANYL_DOTA2_BIN_DIR")
    if env_bin:
        # <steam>/game/bin/win64 -> <steam>
        root = env_bin
        for _ in range(3):
            root = root.parent
        if (root / "game" / "dota" / "steam.inf").is_file():
            return root
    seen: set[str] = set()
    for steam_root in _steam_roots_from_registry():
        for library in _libraries_from_vdf(steam_root):
            dota = library / "steamapps" / "common" / "dota 2 beta"
            key = str(dota).lower()
            if key in seen:
                continue
            seen.add(key)
            if (dota / "game" / "dota" / "steam.inf").is_file():
                return dota
    return None


def dota_bin_dir(steam_dota: Path | None = None) -> Path | None:
    """Resolve <steam>/game/bin/win64 (schemasystem.dll lives here)."""
    env_bin = env_path("FENTANYL_DOTA2_BIN_DIR")
    if env_bin and (env_bin / "schemasystem.dll").is_file():
        return env_bin
    root = steam_dota if steam_dota is not None else steam_dota_dir()
    if root is None:
        return None
    candidate = root / "game" / "bin" / "win64"
    if (candidate / "schemasystem.dll").is_file():
        return candidate
    return None


def dota_game_bin_dir(steam_dota: Path | None = None) -> Path | None:
    """Resolve <steam>/game/dota/bin/win64 (client.dll/server.dll live here)."""
    root = steam_dota if steam_dota is not None else steam_dota_dir()
    if root is None:
        return None
    candidate = root / "game" / "dota" / "bin" / "win64"
    if (candidate / "client.dll").is_file():
        return candidate
    return None


def vpk_dir(steam_dota: Path | None = None) -> Path | None:
    """Resolve <steam>/game/dota (VPK live here, proven by pak01_dir.vpk).

    Precedence: FENTANYL_VPK_DIR, then Steam registry + libraryfolders.vdf.
    Returns None when nothing resolves (callers must warn+skip VPK input,
    never guess a drive).
    """
    env_vpk = env_path("FENTANYL_VPK_DIR")
    if env_vpk and (env_vpk / "pak01_dir.vpk").is_file():
        return env_vpk
    root = steam_dota if steam_dota is not None else steam_dota_dir()
    if root is None:
        return None
    candidate = root / "game" / "dota"
    if (candidate / "pak01_dir.vpk").is_file():
        return candidate
    return None

