"""CI-вход аудита COFF .obj на externals вне whitelist (SAM-70).

Переиспользует load_safe_coff_externals/audit_coff_obj/discover_coff_groups/
resolve_group_obj из verify_sdk_production.py 1:1 — тот же оракул, что и
локальный `just verify`, но как отдельный чек без полной пересборки //... и
прогона сьютов.

Покрытие: один .obj на каждую dota_plugin-группу (`:<name>_dll` +
`:<name>_coff` + `:<name>_obj`) из пакетов //plugins и //tests. Новый плагин
попадает в аудит автоматически (через `//plugins/...` в show-output, без
ручного списка). Фильтр покрытия по суффиксу имени таргета (`*_obj`) здесь
запрещён: show-output НЕ отдаёт строк для `:name_obj`-алиасов
(`:coff[objects]`) и filegroup поверх них, и чек молча занижал бы покрытие
до нуля. Путь .obj выводится из sibling `:name_coff`-библиотеки (у неё
default output есть всегда): рекурсивно `<target-dir>/__objects__/**/*.obj`
(prelude именует объекты по qualified short_path, плоско не лежит).
Единственное разрешённое использование суффиксов — гейты single-source
(ровно один .obj на группу) и пропуск агрегатов `all_plugins_*`.

Строгость (без ложных падений на шуме stdout): ожидаемое множество групп
//plugins выводится из `plugins/*.cpp` (ровно один .cpp на группу по
инварианту dota_plugin) и сверяется ТОЧНО — недостача (обрезанный список)
и лишнее (неизвестный таргет) валят чек. Непарсящиеся строки show-output
печатаются как WARNING, а не ошибка: gates покрытия выше ловят любую потерю
группы, а повреждённый путь — громкую ошибку резолва ниже (несуществующий
каталог `__objects__`, дубли lib-выходов). Файл читается как utf-8-sig.

Использование (из корня репозитория):
  buck2 build //tests:test_omni_plugin_coff //plugins/... --show-output > show.txt
  python tools/ci/obj_audit.py --show-output show.txt
"""

import argparse
import os
import sys
from pathlib import Path

sys.path.insert(
    0,
    os.path.join(
        ".agents", "skills", "fentanyl-sdk-engineering", "scripts"
    ),
)

import verify_sdk_production as v


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Audit built COFF .obj files against the safe-external whitelist."
    )
    ap.add_argument(
        "--show-output",
        required=True,
        help="file with `buck2 build --show-output` stdout",
    )
    args = ap.parse_args()

    repo = v.find_repo_root()
    safe = v.load_safe_coff_externals(repo / "host" / "src" / "coff_loader.cpp")
    print(f"[obj-audit] whitelist entries: {len(safe)}")

    with open(args.show_output, encoding="utf-8-sig") as f:
        text = f.read()
    outputs = v.parse_show_output(text, repo)

    # Шум stdout (не пары `<target> <path>`) — только WARNING: точное
    # покрытие ниже ловит любую потерю группы, так что молча обрезанный
    # аудит невозможен, а ложного красного на мусоре buck2 больше нет.
    parsed_targets = set(outputs)
    for line in text.splitlines():
        s = line.strip()
        if not s:
            continue
        parts = s.split(None, 1)
        if len(parts) != 2 or v.normalize_target(parts[0]) not in parsed_targets:
            print(f"[obj-audit] WARNING: unparsed --show-output line: {s}")

    # Группы dota_plugin вместо сырого перебора .obj-строк: show-output не
    # отдаёт строк для :name_obj-алиасов и filegroup поверх них (см. модульный
    # docstring), поэтому покрытие строится от :name_coff-библиотек.
    groups = v.discover_coff_groups(outputs, ("//plugins", "//tests"))
    if ("//tests", "test_omni_plugin") not in groups:
        print(
            "[obj-audit] ERROR: missing //tests:test_omni_plugin_coff "
            "in buck --show-output"
        )
        return 1
    # Точное покрытие //plugins: ожидаемое множество — это ровно *.cpp
    # каталога (dota_plugin: один исходник = одна группа). Недостача =
    # обрезанный show-output, лишнее = неизвестный таргет; оба валят чек.
    expected_plugins = sorted(
        p.stem for p in (repo / "plugins").glob("*.cpp") if p.is_file()
    )
    if not expected_plugins:
        print("[obj-audit] ERROR: no plugin sources in plugins/*.cpp")
        return 1
    actual_plugins = sorted(
        base for (package, base) in groups if package == "//plugins"
    )
    if actual_plugins != expected_plugins:
        print(
            "[obj-audit] ERROR: plugin COFF group mismatch: "
            f"expected {len(expected_plugins)} from plugins/*.cpp, "
            f"got {len(actual_plugins)} in buck --show-output"
        )
        print(f"[obj-audit] missing: {sorted(set(expected_plugins) - set(actual_plugins))}")
        print(f"[obj-audit] unexpected: {sorted(set(actual_plugins) - set(expected_plugins))}")
        return 1

    resolved: list[tuple[str, Path]] = []
    resolution_errors: list[str] = []
    for package, base in sorted(groups):
        try:
            obj_path = v.resolve_group_obj(
                outputs, package, base, groups[(package, base)]
            )
        except RuntimeError as exc:
            resolution_errors.append(str(exc))
            continue
        resolved.append((f"{package}:{base}", obj_path))
    if resolution_errors:
        print("[obj-audit] ERROR: failed to resolve COFF .obj for some groups:")
        for err in resolution_errors:
            print(f"[obj-audit] RESOLUTION FAILURE: {err}")
        return 1
    if not resolved:
        print("[obj-audit] ERROR: no .obj outputs in buck --show-output")
        return 1
    print(
        f"[obj-audit] auditing {len(resolved)} .obj files "
        f"from {len({t for t, _ in resolved})} targets"
    )

    failed = False
    for target, path in resolved:
        errs: list[str] = v.audit_coff_obj(Path(path), safe)
        if errs:
            failed = True
            print(f"[obj-audit] FAIL {target} ({path}): " + "; ".join(errs))
        else:
            print(f"[obj-audit] OK {target} ({Path(path).name})")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
