"""CI-вход аудита COFF .obj на externals вне whitelist (SAM-70).

Переиспользует load_safe_coff_externals/audit_coff_obj из
verify_sdk_production.py 1:1 — тот же оракул, что и локальный `just verify`,
но как отдельный чек без полной пересборки //... и прогона сьютов.

Покрытие: ВСЕ .obj-файлы из `buck2 build --show-output`, независимо от имени
таргета. `//plugins:all_plugins_coff` — это filegroup поверх всех
`<plugin>_obj` (см. dota_plugins() в bzl/dota_rules.bzl, glob в plugins/BUCK),
поэтому новый плагин попадает в аудит автоматически. Фильтр покрытия по
суффиксу имени таргета (`*_obj`) здесь запрещён: filegroup-агрегат под него
не подпадает и чек молча занижал бы покрытие. Единственное разрешённое
использование суффикса — гейт single-source (ровно один .obj на *_obj-таргет).

Строгость: каждая непустая строка --show-output обязана распарситься
(parse_show_output); иначе чек падает с ошибкой, а не аудирует обрезанный
список (например, при потере первой строки из-за BOM — файл читается как
utf-8-sig, но несовпадение счётчиков всё равно ловится).

Использование (из корня репозитория):
  buck2 build //tests:test_omni_plugin_obj //plugins:all_plugins_coff --show-output > show.txt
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

    raw_lines = [line.strip() for line in text.splitlines() if line.strip()]
    parsed_total = sum(len(paths) for paths in outputs.values())
    if parsed_total != len(raw_lines):
        print(
            "[obj-audit] ERROR: parsed "
            f"{parsed_total} of {len(raw_lines)} non-empty --show-output "
            "lines; refusing to audit partial coverage. Unparsed lines:"
        )
        for line in raw_lines[:20]:
            print(f"[obj-audit] UNPARSED: {line}")
        return 1

    # Гейт инварианта dota_plugin (SAM-70): :<name>_obj — alias ровно на один
    # .obj (:<name>_coff[objects] одноисходниковой библиотеки). Больше одного
    # .obj под *_obj-таргетом = сломан инвариант single-source.
    single_src_violations = sorted(
        f"{t}: {len([p for p in paths if p.suffix.lower() == '.obj'])} .obj files"
        for t, paths in outputs.items()
        if t.split(":")[-1].endswith("_obj")
        and len([p for p in paths if p.suffix.lower() == ".obj"]) != 1
    )
    if single_src_violations:
        print(
            "[obj-audit] ERROR: *_obj target must map to exactly one .obj "
            "(dota_plugin single-source invariant):"
        )
        for item in single_src_violations:
            print(f"[obj-audit] SINGLE-SOURCE VIOLATION: {item}")
        return 1

    obj_items = sorted(
        (target, path)
        for target, paths in outputs.items()
        for path in paths
        if path.suffix.lower() == ".obj"
    )
    if not obj_items:
        print("[obj-audit] ERROR: no .obj outputs in buck --show-output")
        return 1
    print(
        f"[obj-audit] auditing {len(obj_items)} .obj files "
        f"from {len({t for t, _ in obj_items})} targets"
    )

    failed = False
    for target, path in obj_items:
        errs: list[str] = v.audit_coff_obj(Path(path), safe)
        if errs:
            failed = True
            print(f"[obj-audit] FAIL {target} ({path}): " + "; ".join(errs))
        else:
            print(f"[obj-audit] OK {target} ({Path(path).name})")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
