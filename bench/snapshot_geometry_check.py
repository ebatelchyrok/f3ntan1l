#!/usr/bin/env python3
"""SAM-157: проверка канонической сцены «полный матч» без Windows.

Целочисленная модель генератора tests/snapshot_match_scene.hpp: дублирует
порядок розыгрыша fn::Pcg32 (сид из конфига), формулы позиций и раскладку
строк SoA. Сверяет rows/bbox/grid/chunks/dirty с блоком "expected" из
bench/snapshot_match.json (§2 docs/snapshot_measurements.md).

Использование:
    python3 bench/snapshot_geometry_check.py [bench/snapshot_match.json]
Выход 0 и строка OK — канон сошёлся; иначе FAIL + ненулевой выход.
"""

import json
import sys

MASK64 = (1 << 64) - 1
MASK32 = (1 << 32) - 1


class Pcg32:
    """Точная копия fn::Pcg32 (sdk/include/fn/rand.hpp), seq=1."""

    def __init__(self, seed, seq=1):
        self.state = 0
        self.inc = ((seq << 1) | 1) & MASK64
        self.next_u32()
        self.state = (self.state + seed) & MASK64
        self.next_u32()

    def next_u32(self):
        old = self.state
        self.state = (old * 6364136223846793005 + self.inc) & MASK64
        xorshifted = (((old >> 18) ^ old) >> 27) & MASK32
        rot = (old >> 59) & 63
        if rot == 0:
            return xorshifted
        return ((xorshifted >> rot) | (xorshifted << (32 - rot))) & MASK32

    def range(self, lo, hi):
        if lo >= hi:
            return lo
        n = hi - lo
        return lo + ((self.next_u32() * n) >> 32)


HERO_POS = [
    (-6400, -6200), (-2000, -1800), (1500, 1200), (4200, -800),
    (-800, 3400), (6200, 6000), (1800, 2200), (-1600, -1400),
    (-4300, 900), (900, -3600),
]
TOWERS = [
    (-6600, -6400), (-4600, -4800), (0, -3000), (3000, 0),
    (6600, 6400), (4600, 4800), (0, 3000), (-3000, 0),
]


def build_positions(cfg):
    """Список (x, y) всех строк сцены в порядке раскладки SoA."""
    rng = Pcg32(cfg["seed"])
    pos = []
    heroes = cfg["scene"]["heroes"]
    ill = cfg["scene"]["illusions_per_hero"]
    for i in range(heroes):
        x, y = HERO_POS[i % 10]
        pos.append((float(x), float(y)))
        for k in range(ill):
            pos.append((float(x + (k - 1) * 128), float(y + ((k % 2) * 128 - 64))))
    per_lane = cfg["scene"]["lane_creeps"] // 3
    for lane in range(3):
        off = lane - 1
        for j in range(per_lane):
            jx = rng.range(0, 301) - 150
            jy = rng.range(0, 301) - 150
            t = -6300 + j * 160
            pos.append((float(t + off * 1200 + jx), float(t - off * 1200 + jy)))
    for c in range(2):
        bx, by = (-1800, 1800) if c == 0 else (2000, -2200)
        for s in range(cfg["scene"]["neutrals"] // 2):
            jx = rng.range(0, 301) - 150
            jy = rng.range(0, 301) - 150
            pos.append((
                float(bx + (s % 5) * 128 + jx),
                float(by + (s // 5) * 128 + jy),
            ))
    for i in range(cfg["scene"]["towers"]):
        x, y = TOWERS[i % 8]
        pos.append((float(x), float(y)))
    for i in range(cfg["scene"]["couriers"]):
        pos.append((-6600.0, -6100.0) if i == 0 else (6600.0, 6100.0))
    return pos


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "bench/snapshot_match.json"
    with open(path, encoding="utf-8") as f:
        cfg = json.load(f)
    exp = cfg["expected"]
    fails = []

    def check(name, got, want):
        status = "ok" if got == want else "FAIL"
        print(f"[{status}] {name}: got={got} want={want}")
        if got != want:
            fails.append(name)

    heroes = cfg["scene"]["heroes"]
    ill = cfg["scene"]["illusions_per_hero"]
    hero_rows = heroes + heroes * ill
    rows = (
        hero_rows
        + 3 * (cfg["scene"]["lane_creeps"] // 3)
        + 2 * (cfg["scene"]["neutrals"] // 2)
        + cfg["scene"]["towers"]
        + cfg["scene"]["couriers"]
    )
    check("rows", rows, exp["rows"])

    bytes_per_row = 8 + 12 + 3 * 4 + 1 + 4
    check("bytes_per_row", bytes_per_row, exp["bytes_per_row"])
    bytes_columns = rows * bytes_per_row
    check("bytes_columns", bytes_columns, exp["bytes_columns"])

    pos = build_positions(cfg)
    assert len(pos) == rows, f"model rows {len(pos)} != {rows}"
    xs = [p[0] for p in pos]
    ys = [p[1] for p in pos]
    min_x, max_x = min(xs), max(xs)
    min_y, max_y = min(ys), max(ys)
    print(f"[info] bbox x=[{min_x:.0f},{max_x:.0f}] y=[{min_y:.0f},{max_y:.0f}]")
    nx = int((max_x - min_x) / 512) + 1
    ny = int((max_y - min_y) / 512) + 1
    cells = nx * ny
    print(f"[info] grid {nx}x{ny} cells={cells}")
    check("grid_cells", cells, exp["grid_cells"])
    bytes_grid = cells * 4 + rows * 4
    check("bytes_grid", bytes_grid, exp["bytes_grid"])
    check("bytes_total", bytes_columns + bytes_grid, exp["bytes_total"])

    mut = cfg["mutate_per_tick"]
    changed_rows = mut["drifting_hero_rows"] + mut["damaged_creep_rows"]
    changed_cells = changed_rows  # по одной колонке на грязную строку
    check("changed_cells_tick_b", changed_cells, exp["changed_cells_tick_b"])
    check("total_cells", rows * 7, exp["total_cells"])

    for cs in cfg["chunk_sizes"]:
        chunks = (bytes_columns + cs - 1) // cs
        print(
            f"[info] chunk {cs}: chunks={chunks} "
            f"table={chunks * 8} waste={chunks * cs - bytes_columns}"
        )

    if fails:
        print(f"GEOMETRY FAIL: {','.join(fails)}")
        return 1
    print("GEOMETRY OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
