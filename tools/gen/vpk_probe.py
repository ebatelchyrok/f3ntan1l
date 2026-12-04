#!/usr/bin/env python3
"""Reference VPK extractor for cross-checking the Rust port (NOT production).

Reads raw bytes with the same tree walk as gen_domain_sdk.parse_vpk_npc_scripts
and parses KeyValues with the same _parse_kv_text, then writes both next to
each other so `just vpk-check` can diff them byte-for-byte against the Rust
output. Deterministic output names: py_<vpk_path with / as _>.{bin,json}.

Usage:
  python tools/gen/vpk_probe.py --vpk-dir <game/dota> --out-dir DIR --vpk-path scripts/npc/items.txt
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))

from gen.probe_inputs import _parse_kv_text, read_vpk_bytes  # noqa: E402


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--vpk-dir", required=True, type=Path)
    parser.add_argument("--out-dir", required=True, type=Path)
    parser.add_argument("--vpk-path", required=True)
    args = parser.parse_args()

    raw = read_vpk_bytes(args.vpk_dir, args.vpk_path)
    if raw is None:
        print(f"ERROR: vpk entry missing or unreadable: {args.vpk_path}", file=sys.stderr)
        return 1
    safe = args.vpk_path.replace("/", "_")
    args.out_dir.mkdir(parents=True, exist_ok=True)
    (args.out_dir / f"py_{safe}.bin").write_bytes(raw)
    text = raw.decode("utf-8", errors="ignore")
    parsed = _parse_kv_text(text)
    (args.out_dir / f"py_{safe}.json").write_text(
        json.dumps(parsed, ensure_ascii=False), encoding="utf-8")
    print(f"wrote {args.vpk_path}: {len(raw)} bytes, top-level keys: "
          f"{len(parsed) if isinstance(parsed, dict) else '?'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
