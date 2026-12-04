"""Extract UM id -> name mapping from the live table dump.

Input : buck-out/live_um_client_table.txt  (um_oracle.exe output)
Output: buck-out/live_um_client_map.txt    ("<id> <name>" per line)
"""
import argparse
import io
import re
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
DEFAULT_DIR = REPO_ROOT / "buck-out"
SRC_NAME = "live_um_client_table.txt"
DST_NAME = "live_um_client_map.txt"

ROW = re.compile(r'\[1\]=0x([0-9A-Fa-f]+).*?s0="([^"]*)"')

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--src", type=Path, default=DEFAULT_DIR / SRC_NAME)
    parser.add_argument("--dst", type=Path, default=DEFAULT_DIR / DST_NAME)
    args = parser.parse_args()

    rows = []
    try:
        handle = io.open(args.src, encoding="utf-8", errors="ignore")
    except OSError as exc:
        print(f"ERROR: cannot read {args.src}: {exc}")
        return 1
    with handle:
        for line in handle:
            match = ROW.search(line)
            if match:
                rows.append((int(match.group(1), 16), match.group(2)))
    if not rows:
        print(f"ERROR: no rows parsed from {args.src}")
        return 1

    rows.sort()
    args.dst.parent.mkdir(parents=True, exist_ok=True)
    with io.open(args.dst, "w", encoding="utf-8", newline="\n") as handle:
        for msg_id, name in rows:
            handle.write("{0} {1}\n".format(msg_id, name))

    ids = {msg_id for msg_id, _ in rows}
    low, high = min(ids), max(ids)
    gaps = [i for i in range(low, high + 1) if i not in ids]

    print("rows={0} range={1}..{2} gaps={3}".format(len(rows), low, high, gaps))
    for msg_id, name in rows:
        if any(key in name for key in ("Projectile", "Order", "Damage", "Hurt", "Combat")):
            print("{0} {1}".format(msg_id, name))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
