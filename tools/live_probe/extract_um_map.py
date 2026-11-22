"""Extract UM id -> name mapping from the live table dump.

Input : buck-out/live_um_client_table.txt  (um_oracle.exe output)
Output: buck-out/live_um_client_map.txt    ("<id> <name>" per line)
"""
import io
import re

SRC = r"G:\proj\projects\f3ntyn1l\buck-out\live_um_client_table.txt"
DST = r"G:\proj\projects\f3ntyn1l\buck-out\live_um_client_map.txt"

ROW = re.compile(r'\[1\]=0x([0-9A-Fa-f]+).*?s0="([^"]*)"')

rows = []
with io.open(SRC, encoding="utf-8", errors="ignore") as handle:
    for line in handle:
        match = ROW.search(line)
        if match:
            rows.append((int(match.group(1), 16), match.group(2)))

rows.sort()
with io.open(DST, "w", encoding="utf-8", newline="\n") as handle:
    for msg_id, name in rows:
        handle.write("{0} {1}\n".format(msg_id, name))

ids = {msg_id for msg_id, _ in rows}
low, high = min(ids), max(ids)
gaps = [i for i in range(low, high + 1) if i not in ids]

print("rows={0} range={1}..{2} gaps={3}".format(len(rows), low, high, gaps))
for msg_id, name in rows:
    if any(key in name for key in ("Projectile", "Order", "Damage", "Hurt", "Combat")):
        print("{0} {1}".format(msg_id, name))
