#!/usr/bin/env python3
"""SAM-237 (plan_v3 B7-5): user format evolution for user-visible files.

One place that knows the versions of the four user formats, migrates old
files forward (with a backup first) and tells the user what to do when a
file is too new to read:

  settings.json   envelope {"version", "active_profile", "values", "profiles"}
  .f3p            plugin package (tools/f3p.py FORMAT_VERSION)
  .fdrp           match recording (host/include/replay.hpp kVersion)
  .fdrp.journal   core-journal sidecar (host/src/replay_host.cpp header)

Explicit migration with a backup first matches the plan (V-13/Q-09): the
loader only knows the current format, an old file is upgraded by the
operator/installer, never silently. Runtime forward migration that needs
no files (settings RenamedFrom, replay v1 reads) already lives in C++.

Usage:
  python3 tools/formats.py probe FILE...          # version status per file
  python3 tools/formats.py migrate FILE... [--to N] [--rename OLD=NEW ...] [--dry-run]
  python3 tools/formats.py explain (settings|f3p|recording|journal) [...]
  python3 tools/formats.py --self-test            # old-version fixtures, no artifacts
"""

from __future__ import annotations

import argparse
import importlib.util
import json
import os
import shutil
import sys
import tempfile
import zipfile
from pathlib import Path


# ---- Canonical versions (mirrors; single source of truth stays in C++/tools)
# settings_registry.hpp: missing "version" key means 1 (Cursor default).
SETTINGS_ENVELOPE_VERSION = 1
# tools/f3p.py FORMAT_VERSION.
F3P_FORMAT_VERSION = 1
# host/include/replay.hpp kVersion + tools/f3n_replay.py K_VERSION.
# v1 reads with empty decisions (docs/sdk_v4_replay_format.md history).
FDRP_CURRENT_VERSION = 2
FDRP_READABLE_VERSIONS = (1, 2)
# host/src/replay_host.cpp sidecar header "# fentanyl-corejournal v1".
JOURNAL_FORMAT_VERSION = 1
JOURNAL_HEADER_PREFIX = "# fentanyl-corejournal v"


class FormatError(ValueError):
    """User-format failure with a stable code plus a what-to-do hint."""

    def __init__(self, format: str, code: str, text: str, hint: str) -> None:
        super().__init__(f"[{format}/{code}] {text}")
        self.format = format
        self.code = code
        self.text = text
        self.hint = hint


def _sibling(name: str):
    """Import a sibling tool (tools/<name>.py) by path, no sys.path games."""
    path = Path(__file__).resolve().parent / f"{name}.py"
    spec = importlib.util.spec_from_file_location(name, path)
    if spec is None or spec.loader is None:
        raise FormatError(name, "CORRUPT", f"cannot load sibling tool {path}",
                          "Что случилось: внутренний модуль formats.py не нашёл "
                          f"рядом tools/{name}.py.\n"
                          "Что делать: восстановите файл из репозитория "
                          "(git status покажет пропажу).\n"
                          "Как откатиться: ни один пользовательский файл "
                          "не тронут — миграция не начиналась.")
    mod = importlib.util.module_from_spec(spec)
    sys.modules[name] = mod
    spec.loader.exec_module(mod)
    return mod


# ---- Backup (before any migration rewrite) ---------------------------------

def backup(path: str | os.PathLike) -> tuple[Path, bool]:
    """Copy `path` to `<path>.bak`, refreshing it to the pre-write bytes.

    Returns (backup path, created True/False). Fail-closed: missing source
    raises. The backup is refreshed on every migration so it always holds
    the bytes from right before the latest rewrite (one-step rollback).
    """
    src = Path(path)
    if not src.is_file():
        raise FormatError(src.suffix or "file", "CORRUPT",
                          f"cannot back up {src}: not a file",
                          explain_generic_missing(str(src)))
    bak = src.with_name(src.name + ".bak")
    created = not bak.exists()
    shutil.copyfile(src, bak)
    return bak, created


def _atomic_write(path: Path, data: bytes) -> None:
    """Replace `path` via tmp + os.replace: a torn write never lives at `path`."""
    tmp = path.with_name(path.name + ".migrating")
    tmp.write_bytes(data)
    os.replace(tmp, path)


def _read_file(path: str | os.PathLike, format: str) -> bytes:
    try:
        return Path(path).read_bytes()
    except OSError as e:
        raise FormatError(format, "CORRUPT", f"cannot read file: {e}",
                          explain_generic_missing(str(path))) from e


def explain_generic_missing(path: str) -> str:
    return ("Что случилось: файл для бэкапа не найден.\n"
            f"Что делать: проверьте путь {path} — migration читает файл, "
            "а не создаёт его.\n"
            "Как откатиться: ничего не записано, откат не нужен.")


# ---- User messages (RU): what happened / what to do / how to roll back -----

def explain_settings_too_new(found: int, current: int) -> str:
    return (f"settings.json новее схемы: версия файла {found}, схема знает {current}.\n"
            "Что делать: 1) обновите плагин/f3ntan1l до версии, которая пишет "
            f"схему {found}; 2) либо откройте settings.json и перенесите значения "
            "вручную в файл под текущую схему.\n"
            "Как откатиться: файл НЕ перезаписан — его бэкап не нужен; "
            "загружены значения по умолчанию, ваши данные в файле целы.")


def explain_settings_migrated(report: dict) -> str:
    return (f"settings.json migrated: {report['migrated']} значений перенесено "
            f"(версия {report['from']} -> {report['to']}).\n"
            f"Бэкап до миграции: {report['backup']}.\n"
            "Как откатиться: закройте игру/плагин, скопируйте бэкап обратно "
            "поверх settings.json.")


def explain_f3p(code: str, detail: str = "") -> str:
    if code == "F3P_01":
        return ("Пакет .f3p новее программы и не может быть установлен.\n"
                "Что делать: 1) обновите f3ntan1l до версии с поддержкой этого "
                "формата пакета; 2) либо возьмите сборку пакета под вашу версию "
                f"(сейчас нужна {F3P_FORMAT_VERSION}). {detail}\n"
                "Как откатиться: установка не начиналась — старый плагин на месте; "
                "если пакет уже распакован, удалите его каталог вручную.".rstrip())
    return ("Пакет .f3p отклонён проверкой "
            f"({code}). {detail}\n"
            "Что делать: переустановите пакет из доверенного источника; "
            "при повторе приложите вывод verify к отчёту о проблеме.\n"
            "Как откатиться: установленный раньше плагин не тронут — "
            "установка прерывается до замены файлов.".rstrip())


def explain_recording_too_new(found: int) -> str:
    return (f"Запись матча новее программы: версия {found}, читаются "
            f"{FDRP_READABLE_VERSIONS}.\n"
            "Что делать: 1) обновите f3ntan1l/f3n до версии с поддержкой записей "
            f"v{found}; 2) либо откройте запись прошлой версией "
            "(v1 открывается текущей: решения будут пустыми).\n"
            "Как откатиться: запись НЕ изменена — бэкап не нужен; для перекодировки "
            "v1 -> v2 запустите: python3 tools/formats.py migrate FILE.fdrp.")


def explain_journal_too_new(found: int) -> str:
    return (f"Журнал ядра новее программы: версия {found}, читается "
            f"{JOURNAL_FORMAT_VERSION}.\n"
            "Что делать: обновите f3ntan1l; сам матч (.fdrp) при этом обычно "
            "открывается — журнал лишь дополнение к записи.\n"
            "Как откатиться: sidecar НЕ перезаписан — удалите его или оставьте: "
            "на саму запись он не влияет.")


# ---- settings.json envelope -------------------------------------------------

def probe_settings(data: bytes) -> dict:
    """Read the settings envelope version (missing key means 1, like C++)."""
    try:
        doc = json.loads(data.decode("utf-8"))
    except (ValueError, UnicodeDecodeError) as e:
        raise FormatError("settings", "CORRUPT", f"bad JSON: {e}",
                          "Что случилось: settings.json не парсится.\n"
                          "Что делать: откройте файл — в отчёте ниже позиция "
                          "ошибки; исправьте и сохраните.\n"
                          "Как откатиться: файл НЕ перезаписан.")
    if not isinstance(doc, dict):
        raise FormatError("settings", "CORRUPT", "top-level JSON must be an object",
                          "Что случилось: корень settings.json — не объект.\n"
                          "Что делать: восстановите файл из бэкапа (*.bak рядом) "
                          "или удалите его — плагин создаст значения по умолчанию.\n"
                          "Как откатиться: файл НЕ перезаписан.")
    raw = doc.get("version", 1)
    if isinstance(raw, bool) or not isinstance(raw, (int, float)) or raw != int(raw):
        raise FormatError("settings", "CORRUPT", f"bad version: {raw!r}",
                          "Что случилось: поле version — не целое число.\n"
                          "Что делать: поставьте целую версию схемы "
                          "(обычно 1) или удалите поле — будет 1.\n"
                          "Как откатиться: файл НЕ перезаписан.")
    version = int(raw)
    if version < 0:
        # Mirrors C++ Registry::Load: the JSON number is cast to uint32_t,
        # so a negative version reads as newer than any schema.
        raise FormatError("settings", "TOO_NEW",
                          f"file version {version} is newer than schema "
                          f"{SETTINGS_ENVELOPE_VERSION}",
                          explain_settings_too_new(version,
                                                   SETTINGS_ENVELOPE_VERSION))
    return {"format": "settings", "version": version,
            "has_version_key": "version" in doc,
            "top_keys": sorted(doc.keys()),
            "values": len(doc.get("values", {}) or {}),
            "profiles": sorted((doc.get("profiles", {}) or {}).keys())}


def _apply_renames(section: dict, renames: dict[str, str]) -> int:
    moved = 0
    for old, new in renames.items():
        if old in section and new not in section:
            section[new] = section.pop(old)
            moved += 1
    return moved


def migrate_settings(data: bytes, renames: dict[str, str],
                     current: int = SETTINGS_ENVELOPE_VERSION) -> tuple[bytes, dict]:
    """Forward-migrate a settings envelope: renames + version stamp.

    Mirrors Registry::Load version rule: newer-than-schema is refused
    (no write, no backup). Unknown keys survive (dict round-trip).
    """
    if current > SETTINGS_ENVELOPE_VERSION:
        raise FormatError("settings", "TOO_NEW",
                          f"cannot write settings version {current} "
                          f"(writer knows {SETTINGS_ENVELOPE_VERSION})",
                          explain_settings_too_new(current,
                                                   SETTINGS_ENVELOPE_VERSION))
    info = probe_settings(data)  # fail-closed on corrupt input
    found = info["version"]
    if found > current:
        raise FormatError("settings", "TOO_NEW",
                          f"file version {found} is newer than schema {current}",
                          explain_settings_too_new(found, current))
    doc = json.loads(data.decode("utf-8"))
    moved = 0
    if isinstance(doc.get("values"), dict):
        moved += _apply_renames(doc["values"], renames)
    profiles = doc.get("profiles")
    if isinstance(profiles, dict):
        for snap in profiles.values():
            if isinstance(snap, dict):
                moved += _apply_renames(snap, renames)
    doc["version"] = current
    out = (json.dumps(doc, indent=2, ensure_ascii=False) + "\n").encode("utf-8")
    return out, {"format": "settings", "from": found, "to": current,
                 "migrated": moved}


def migrate_settings_file(path: str | os.PathLike, renames: dict[str, str],
                          current: int = SETTINGS_ENVELOPE_VERSION,
                          dry_run: bool = False) -> dict:
    src = Path(path)
    raw = _read_file(src, "settings")
    out, report = migrate_settings(raw, renames, current)
    # No semantic change (whitespace-only diff, nothing renamed, version
    # already stamped): leave the file alone — no backup, no rewrite.
    if json.loads(raw.decode("utf-8")) == json.loads(out.decode("utf-8")):
        report.update({"backup": None, "rewrote": False, "path": str(src),
                       "migrated": False})
        return report
    if dry_run:
        report.update({"backup": None, "rewrote": False, "path": str(src),
                       "dry_run": True})
        return report
    bak, _ = backup(src)
    _atomic_write(src, out)
    report.update({"backup": str(bak), "rewrote": True, "path": str(src),
                   "hint": explain_settings_migrated({**report, "backup": str(bak)})})
    return report


# ---- .fdrp match recordings (codec lives in tools/f3n_replay.py) ------------

def probe_fdrp(data: bytes) -> dict:
    replay = _sibling("f3n_replay")
    try:
        header, ticks = replay.decode_file(data)
    except replay.ReplayError as e:
        msg = str(e)
        if msg.startswith("unsupported replay version"):
            found = _version_from_message(msg)
            raise FormatError("recording", "TOO_NEW", msg,
                              explain_recording_too_new(found)) from e
        raise FormatError("recording", "CORRUPT", msg,
                          "Что случилось: запись матча повреждена "
                          f"({msg}).\n"
                          "Что делать: проверьте файл командой "
                          "python3 tools/f3n_replay.py verify FILE; "
                          "оборванные хвосты не чинятся — нужна целая запись.\n"
                          "Как откатиться: файл НЕ изменён; возьмите запись "
                          "из бэкапа или перепишите матч.") from e
    return {"format": "recording", "version": header["version"],
            "ticks": len(ticks), "plugin": header["plugin"],
            "orders": sum(len(t["orders"]) for t in ticks),
            "decisions": sum(len(t["decisions"]) for t in ticks)}


def _version_from_message(msg: str) -> int:
    for tok in msg.split():
        if tok.isdigit():
            return int(tok)
    return -1


def migrate_fdrp(data: bytes,
                 current: int = FDRP_CURRENT_VERSION) -> tuple[bytes, dict]:
    """Forward-migrate a recording to the current version (v1 -> v2).

    The payload is unchanged (v2 only appends the decisions section, empty
    for migrated ticks); the migrated file re-decodes to identical ticks.
    """
    if current > FDRP_CURRENT_VERSION:
        raise FormatError("recording", "TOO_NEW",
                          f"cannot write replay version {current} "
                          f"(writer knows {FDRP_CURRENT_VERSION})",
                          explain_recording_too_new(current))
    replay = _sibling("f3n_replay")
    try:
        header, ticks = replay.decode_file(data)
    except replay.ReplayError as e:
        msg = str(e)
        if msg.startswith("unsupported replay version"):
            raise FormatError("recording", "TOO_NEW", msg,
                              explain_recording_too_new(
                                  _version_from_message(msg))) from e
        raise FormatError("recording", "CORRUPT", msg,
                          "Что случилось: запись повреждена, миграция "
                          "невозможна.\nКак откатиться: файл НЕ изменён.") from e
    found = header["version"]
    if found > current:
        raise FormatError("recording", "TOO_NEW",
                          f"unsupported replay version {found} "
                          f"(expected {current})",
                          explain_recording_too_new(found))
    if found == current:
        return data, {"format": "recording", "from": found, "to": current,
                      "migrated": False, "ticks": len(ticks)}
    out = replay.encode_file(header["plugin"], ticks, version=current)
    try:
        back, back_ticks = replay.decode_file(out)
    except replay.ReplayError as e:
        raise FormatError("recording", "CORRUPT",
                          f"re-decode mismatch after migration: {e}",
                          "Что случилось: внутренняя ошибка перекодировки — "
                          "миграция остановлена.\n"
                          "Как откатиться: исходный файл НЕ изменён.") from e
    if back["version"] != current or back_ticks != ticks:
        raise FormatError("recording", "CORRUPT",
                          "re-decode mismatch after migration",
                          "Что случилось: внутренняя ошибка перекодировки — "
                          "миграция остановлена.\n"
                          "Как откатиться: исходный файл НЕ изменён.")
    # Append-only evolution: v2 only adds the decisions section, so every
    # migrated (decision-less) tick keeps its v1 bytes as a prefix.
    for t in ticks:
        old, new = replay.encode_tick(t, found), replay.encode_tick(t, current)
        if not new.startswith(old):
            raise FormatError("recording", "CORRUPT",
                              "tick payload changed across versions",
                              "Что случилось: тики v1 не совпали с тиками v2 — "
                              "миграция остановлена.\n"
                              "Как откатиться: исходный файл НЕ изменён.")
    return out, {"format": "recording", "from": found, "to": current,
                 "migrated": True, "ticks": len(ticks)}


def migrate_fdrp_file(path: str | os.PathLike,
                      current: int = FDRP_CURRENT_VERSION,
                      dry_run: bool = False) -> dict:
    src = Path(path)
    raw = _read_file(src, "recording")
    out, report = migrate_fdrp(raw, current)
    if out == raw:
        report.update({"backup": None, "rewrote": False, "path": str(src)})
        return report
    if dry_run:
        report.update({"backup": None, "rewrote": False, "path": str(src),
                       "dry_run": True})
        return report
    bak, _ = backup(src)
    _atomic_write(src, out)
    report.update({"backup": str(bak), "rewrote": True, "path": str(src)})
    return report


# ---- .f3p packages (pack/verify/unpack live in tools/f3p.py) ----------------

def probe_f3p(path: str | os.PathLike) -> dict:
    f3p = _sibling("f3p")
    try:
        rep = f3p.verify(str(path))
    except f3p.F3PError as e:
        if e.code == "F3P_01":
            raise FormatError("f3p", "TOO_NEW", str(e),
                              explain_f3p(e.code, e.text)) from e
        raise FormatError("f3p", e.code, str(e),
                          explain_f3p(e.code, e.text)) from e
    except (OSError, ValueError) as e:
        raise FormatError("f3p", "CORRUPT", f"cannot read package: {e}",
                          explain_f3p("F3P_02", str(e))) from e
    try:
        with zipfile.ZipFile(path, "r") as z:
            man = json.loads(z.read(f3p.REQUIRED_FILES[0]).decode("utf-8"))
    except (ValueError, KeyError) as e:  # already verified; do not fail probe
        raise FormatError("f3p", "CORRUPT", f"manifest unreadable: {e}",
                          explain_f3p("F3P_02", str(e))) from e
    return {"format": "f3p", "version": man.get("format_version"),
            "name": rep.get("name"), "trust": rep.get("trust")}


def migrate_f3p_file(path: str | os.PathLike,
                     current: int = F3P_FORMAT_VERSION,
                     dry_run: bool = False) -> dict:
    """Forward-migrate a package: verify, then report.

    verify() already enforces manifest format_version == F3P_FORMAT_VERSION
    (F3P_01 otherwise), so a package that verifies is current: nothing to
    rewrite — no backup, no repack (same honest no-op as other formats).
    A package from a newer format is refused before anything is written.
    """
    f3p = _sibling("f3p")
    src = Path(path)
    try:
        rep = f3p.verify(str(src))
    except f3p.F3PError as e:
        if e.code == "F3P_01":
            raise FormatError("f3p", "TOO_NEW", str(e),
                              explain_f3p(e.code, e.text)) from e
        raise FormatError("f3p", e.code, str(e),
                          explain_f3p(e.code, e.text)) from e
    # verify() already enforces manifest format_version == F3P_FORMAT_VERSION
    # (F3P_01 otherwise), so reaching here means the package is current.
    if current != F3P_FORMAT_VERSION:
        raise FormatError("f3p", "TOO_NEW",
                          f"cannot write package format {current} "
                          f"(writer knows {F3P_FORMAT_VERSION})",
                          explain_f3p("F3P_01", f"запрошен формат {current}"))
    if dry_run:
        return {"format": "f3p", "from": current, "to": current,
                "migrated": False, "backup": None, "rewrote": False,
                "path": str(src), "dry_run": True, "name": rep.get("name")}
    return {"format": "f3p", "from": current, "to": current,
            "migrated": False, "backup": None, "rewrote": False,
            "path": str(src), "name": rep.get("name"),
            "trust": rep.get("trust")}


# ---- core-journal sidecars (<recording>.journal) -----------------------------

def probe_journal(data: bytes) -> dict:
    try:
        text = data.decode("utf-8")
    except UnicodeDecodeError as e:
        raise FormatError("journal", "CORRUPT", f"bad utf-8: {e}",
                          "Что случилось: sidecar журнала не читается.\n"
                          "Что делать: удалите его — при следующей записи матча "
                          "хост создаст новый; на сам матч он не влияет.\n"
                          "Как откатиться: файл НЕ изменён.") from e
    lines = text.split("\n")
    if text.endswith("\n"):
        lines = lines[:-1]
    if not lines or not lines[0].startswith(JOURNAL_HEADER_PREFIX):
        raise FormatError("journal", "CORRUPT", "missing journal header",
                          "Что случилось: первая строка sidecar — не заголовок "
                          "журнала ядра.\n"
                          "Что делать: удалите sidecar — хост пересоздаст его "
                          "вместе со следующей записью матча.\n"
                          "Как откатиться: файл НЕ изменён.")
    head = lines[0][len(JOURNAL_HEADER_PREFIX):].strip()
    ver_s, _, rest = head.partition(" ")
    try:
        version = int(ver_s)
    except ValueError:
        raise FormatError("journal", "CORRUPT", f"bad header: {lines[0]!r}",
                          "Что случилось: заголовок журнала не распознан.\n"
                          "Что делать: удалите sidecar — хост пересоздаст его.\n"
                          "Как откатиться: файл НЕ изменён.") from None
    if version > JOURNAL_FORMAT_VERSION:
        raise FormatError("journal", "TOO_NEW",
                          f"journal version {version} "
                          f"(reader knows {JOURNAL_FORMAT_VERSION})",
                          explain_journal_too_new(version))
    declared = -1
    if rest.startswith("count="):
        try:
            declared = int(rest[len("count="):])
        except ValueError:
            declared = -1
    records = []
    for i, ln in enumerate(lines[1:], start=2):
        if not ln.strip():
            continue
        parts = ln.split()
        if len(parts) != 6:
            raise FormatError("journal", "CORRUPT",
                              f"line {i}: want 6 fields, have {len(parts)}",
                              "Что случилось: строка журнала повреждена.\n"
                              "Что делать: удалите sidecar — хост пересоздаст "
                              "его; сам матч (.fdrp) при этом цел.\n"
                              "Как откатиться: файл НЕ изменён.")
        try:
            records.append(tuple(int(p) for p in parts))
        except ValueError:
            raise FormatError("journal", "CORRUPT",
                              f"line {i}: non-integer field",
                              "Что случилось: строка журнала повреждена.\n"
                              "Что делать: удалите sidecar — хост пересоздаст "
                              "его; сам матч (.fdrp) при этом цел.\n"
                              "Как откатиться: файл НЕ изменён.") from None
    report: dict = {"format": "journal", "version": version,
                    "records": len(records)}
    if declared >= 0 and declared != len(records):
        report["count_warning"] = (f"header says {declared}, "
                                   f"have {len(records)}")
    return report


def migrate_journal(data: bytes,
                    current: int = JOURNAL_FORMAT_VERSION) -> tuple[bytes, dict]:
    """Forward-migrate a journal sidecar to the canonical current form."""
    if current > JOURNAL_FORMAT_VERSION:
        raise FormatError("journal", "TOO_NEW",
                          f"cannot write journal version {current} "
                          f"(writer knows {JOURNAL_FORMAT_VERSION})",
                          explain_journal_too_new(current))
    info = probe_journal(data)  # fail-closed (too-new and corrupt refuse)
    found = info["version"]
    if found > current:
        raise FormatError("journal", "TOO_NEW",
                          f"journal version {found} (reader knows {current})",
                          explain_journal_too_new(found))
    text = data.decode("utf-8")
    lines = text.split("\n")
    if text.endswith("\n"):
        lines = lines[:-1]
    body = [ln for ln in lines[1:] if ln.strip()]
    out = (f"{JOURNAL_HEADER_PREFIX}{current} count={len(body)}\n" +
           "".join(ln + "\n" for ln in body)).encode("utf-8")
    if out == data:
        return data, {"format": "journal", "from": found, "to": current,
                      "migrated": False, "records": len(body)}
    return out, {"format": "journal", "from": found, "to": current,
                 "migrated": True, "records": len(body)}


def migrate_journal_file(path: str | os.PathLike,
                         current: int = JOURNAL_FORMAT_VERSION,
                         dry_run: bool = False) -> dict:
    src = Path(path)
    raw = _read_file(src, "journal")
    out, report = migrate_journal(raw, current)
    if out == raw:
        report.update({"backup": None, "rewrote": False, "path": str(src)})
        return report
    if dry_run:
        report.update({"backup": None, "rewrote": False, "path": str(src),
                       "dry_run": True})
        return report
    bak, _ = backup(src)
    _atomic_write(src, out)
    report.update({"backup": str(bak), "rewrote": True, "path": str(src)})
    return report


# ---- Detection + CLI ----------------------------------------------------------

def detect(path: str | os.PathLike) -> str:
    name = Path(path).name
    if name.endswith(".f3p"):
        return "f3p"
    if name.endswith(".fdrp"):
        return "recording"
    if name.endswith(".journal"):
        return "journal"
    if name.endswith(".json"):
        return "settings"
    raise FormatError("file", "CORRUPT", f"unknown format by extension: {name}",
                      "Что случилось: формат не опознан по расширению "
                      f"({name}).\n"
                      "Что делать: укажите файл .json (settings), .f3p, .fdrp "
                      "или .journal.\n"
                      "Как откатиться: ничего не записано.")


def cmd_probe(paths: list[str]) -> int:
    rc = 0
    for p in paths:
        try:
            kind = detect(p)
            raw = b"" if kind == "f3p" else _read_file(p, kind)
        except FormatError as e:
            print(f"{p}: ERROR: {e}")
            print(e.hint)
            rc = 1
            continue
        try:
            if kind == "settings":
                info = probe_settings(raw)
            elif kind == "recording":
                info = probe_fdrp(raw)
            elif kind == "journal":
                info = probe_journal(raw)
            else:
                info = probe_f3p(p)
        except FormatError as e:
            print(f"{p}: {e}")
            print(e.hint)
            rc = 1
            continue
        extra = ""
        if kind == "recording":
            extra = (f" ticks={info['ticks']} orders={info['orders']} "
                     f"decisions={info['decisions']} plugin={info['plugin']!r}")
        elif kind == "settings":
            extra = (f" values={info['values']} "
                     f"profiles={info['profiles']}")
        elif kind == "journal":
            extra = f" records={info['records']}"
            if "count_warning" in info:
                extra += f" WARNING: {info['count_warning']}"
        elif kind == "f3p":
            extra = f" name={info['name']!r} trust={info['trust']}"
        print(f"{p}: OK {kind} version={info['version']}{extra}")
    return rc


def cmd_migrate(paths: list[str], to: int | None,
                renames: dict[str, str], dry_run: bool) -> int:
    rc = 0
    for p in paths:
        try:
            kind = detect(p)
        except FormatError as e:
            print(f"{p}: ERROR: {e}")
            print(e.hint)
            rc = 1
            continue
        try:
            if kind == "settings":
                current = to if to is not None else SETTINGS_ENVELOPE_VERSION
                rep = migrate_settings_file(p, renames, current, dry_run)
            elif kind == "recording":
                rep = migrate_fdrp_file(
                    p, to if to is not None else FDRP_CURRENT_VERSION, dry_run)
            elif kind == "journal":
                rep = migrate_journal_file(
                    p, to if to is not None else JOURNAL_FORMAT_VERSION,
                    dry_run)
            else:
                rep = migrate_f3p_file(
                    p, to if to is not None else F3P_FORMAT_VERSION, dry_run)
        except FormatError as e:
            print(f"{p}: {e}")
            print(e.hint)
            rc = 1
            continue
        if rep.get("dry_run"):
            print(f"{p}: dry-run: would migrate "
                  f"{rep.get('from')} -> {rep.get('to')}")
        elif not rep.get("rewrote", True):
            print(f"{p}: already current (version {rep.get('to')}), "
                  "no backup, no rewrite")
        else:
            print(f"{p}: migrated {rep.get('from')} -> {rep.get('to')}, "
                  f"backup {rep.get('backup')}")
            if rep.get("hint"):
                print(rep["hint"])
    return rc


def cmd_explain(args: list[str]) -> int:
    if not args:
        print("usage: formats.py explain (settings|f3p|recording|journal) "
              "[found] [want-or-code]")
        return 2
    kind = args[0]
    try:
        if kind == "settings":
            found = int(args[1]) if len(args) > 1 else 9
            want = int(args[2]) if len(args) > 2 else SETTINGS_ENVELOPE_VERSION
            print(explain_settings_too_new(found, want))
        elif kind == "f3p":
            code = args[1] if len(args) > 1 else "F3P_01"
            print(explain_f3p(code, " ".join(args[2:])))
        elif kind == "recording":
            found = int(args[1]) if len(args) > 1 else 3
            print(explain_recording_too_new(found))
        elif kind == "journal":
            found = int(args[1]) if len(args) > 1 else 2
            print(explain_journal_too_new(found))
        else:
            print(f"unknown format {kind!r}: want "
                  "settings|f3p|recording|journal")
            return 2
    except ValueError:
        print(f"bad version number in {args!r}")
        return 2
    return 0


def _pull_opt(argv: list[str], flag: str,
              takes_value: bool) -> tuple[list[str], list[str] | None]:
    """Pull `flag [value]` out of argv wherever it sits (order-free CLI).

    Returns (remaining argv, values) or (argv, None) when a value is
    missing — the flag stays in place so argparse reports the error.
    """
    out: list[str] = []
    vals: list[str] = []
    i = 0
    while i < len(argv):
        if argv[i] == flag:
            if takes_value:
                if i + 1 >= len(argv):
                    return argv, None
                vals.append(argv[i + 1])
                i += 2
            else:
                vals.append("1")
                i += 1
        else:
            out.append(argv[i])
            i += 1
    return out, vals


def _reorder_migrate(argv: list[str]) -> list[str]:
    # argparse cannot split one nargs="+" positional around an option
    # (`migrate a.json --rename k=v b.json`); normalize options first so
    # users may write files and flags in any order.
    rest, dries = _pull_opt(argv[1:], "--dry-run", False)
    if dries is None:
        return argv
    rest, tos = _pull_opt(rest, "--to", True)
    if tos is None:
        return argv
    rest, renames = _pull_opt(rest, "--rename", True)
    if renames is None:
        return argv
    out = ["migrate"]
    if dries:
        out.append("--dry-run")
    if tos:
        out += ["--to", tos[-1]]
    for r in renames:
        out += ["--rename", r]
    return out + rest


def main(argv=None) -> int:
    if argv is None:
        argv = sys.argv[1:]
    else:
        argv = list(argv)
    if argv[:1] == ["migrate"]:
        argv = _reorder_migrate(argv)
    ap = argparse.ArgumentParser(prog="formats",
                                 description="user format evolution (SAM-237)")
    ap.add_argument("--self-test", action="store_true")
    sub = ap.add_subparsers(dest="cmd")
    pr = sub.add_parser("probe")
    pr.add_argument("files", nargs="+")
    mi = sub.add_parser("migrate")
    mi.add_argument("files", nargs="+")
    mi.add_argument("--to", type=int, default=None)
    mi.add_argument("--rename", action="append", default=[],
                    help="OLD=NEW key rename (settings, repeatable)")
    mi.add_argument("--dry-run", action="store_true")
    ex = sub.add_parser("explain")
    ex.add_argument("args", nargs="*")
    args = ap.parse_args(argv)
    if args.self_test:
        return self_test()
    if args.cmd == "probe":
        return cmd_probe(args.files)
    if args.cmd == "migrate":
        renames: dict[str, str] = {}
        for item in args.rename:
            old, sep, new = item.partition("=")
            if not sep or not old or not new:
                print(f"bad --rename {item!r}: want OLD=NEW")
                return 2
            renames[old] = new
        return cmd_migrate(args.files, args.to, renames, args.dry_run)
    if args.cmd == "explain":
        return cmd_explain(args.args)
    ap.print_help()
    return 2


# ---- Self-test: old-version fixtures for all four formats -------------------

def self_test() -> int:
    """Fixture cases per format: read old, migrate, backup, refuse too-new."""
    failures = 0

    def check(cond: bool, label: str) -> None:
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + label)
        if not cond:
            failures += 1

    def expect_format(fn, code: str, label: str) -> FormatError | None:
        try:
            fn()
        except FormatError as e:
            check(e.code == code, f"{label} (got {e.code}: {e.text})")
            return e
        check(False, f"{label} (no error raised)")
        return None

    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)

        # ---- settings.json ----
        # Old fixture: no "version" key (means 1) + pre-rename key.
        old_settings = b'{"values":{"old_retries":5,"scale":1.5}}'
        info = probe_settings(old_settings)
        check(info["version"] == 1 and not info["has_version_key"],
              "settings: missing version means 1")
        out, rep = migrate_settings(old_settings, {"old_retries": "retries"})
        doc = json.loads(out.decode("utf-8"))
        check(rep["migrated"] == 1 and doc["values"].get("retries") == 5
              and doc["version"] == 1 and "old_retries" not in doc["values"],
              "settings: rename migrated in values")
        check(doc["values"].get("scale") == 1.5,
              "settings: untouched keys survive")
        # Profiles ride along with the same renames.
        prof = (b'{"version":1,"values":{"retries":3},'
                b'"profiles":{"hero:1":{"old_retries":7}}}')
        out_p, rep_p = migrate_settings(prof, {"old_retries": "retries"})
        doc_p = json.loads(out_p.decode("utf-8"))
        check(rep_p["migrated"] == 1
              and doc_p["profiles"]["hero:1"].get("retries") == 7,
              "settings: rename migrated in profiles")
        # Too new: refused, nothing written.
        e = expect_format(
            lambda: migrate_settings(b'{"version":9,"values":{"retries":7}}',
                                     {}, current=1),
            "TOO_NEW", "settings: v9 refused")
        if e is not None:
            check("Что делать" in e.hint and "откат" in e.hint,
                  "settings: hint tells what to do + rollback")
        # File level: backup holds the pre-migration bytes.
        sf = t / "settings.json"
        sf.write_bytes(old_settings)
        rep_f = migrate_settings_file(sf, {"old_retries": "retries"})
        bak = Path(rep_f["backup"])
        check(bak.is_file() and bak.read_bytes() == old_settings
              and sf.read_bytes() != old_settings,
              "settings: .bak keeps pre-migration bytes")
        check("откат" in rep_f.get("hint", ""),
              "settings: file report carries rollback hint")
        # Already current + no renames: no backup, no rewrite.
        cur = t / "cur.json"
        cur.write_bytes(b'{"version": 1, "values": {}}')
        rep_c = migrate_settings_file(cur, {})
        check(rep_c["rewrote"] is False
              and not Path(str(cur) + ".bak").exists(),
              "settings: unchanged file is not rewritten")
        expect_format(
            lambda: migrate_settings_file(
                t / "missing.json", {}, current=1),
            "CORRUPT", "settings: missing file fails closed")

        # ---- .f3p ----
        f3p = _sibling("f3p")
        src = t / "plugsrc"
        src.mkdir()
        f3p._write_author_dir(src)  # same-repo test helper, self-test only
        pkg = t / "plug.f3p"
        f3p.pack(str(src), str(pkg))
        info_p = probe_f3p(pkg)
        check(info_p["version"] == 1 and info_p["name"] == "probe",
              "f3p: v1 package reads")
        rep_m = migrate_f3p_file(pkg)
        check(rep_m["migrated"] is False and rep_m["rewrote"] is False
              and not Path(str(pkg) + ".bak").exists()
              and f3p.verify(str(pkg))["name"] == "probe",
              "f3p: current package is already current, no rewrite")
        # Too new: manifest version 2, re-signed so only the version trips.
        fut = t / "fut.f3p"
        f3p.pack(str(src), str(fut))
        entries = f3p._read_entries(fut)
        man = json.loads(entries[".f3n.manifest"].decode("utf-8"))
        man["format_version"] = 2
        entries[".f3n.manifest"] = json.dumps(man).encode("utf-8")
        f3p._rezip_with(f3p._resign(entries), fut)
        ef = expect_format(lambda: probe_f3p(fut), "TOO_NEW",
                           "f3p: v2 package refused")
        if ef is not None:
            check("Что делать" in ef.hint and "откат" in ef.hint,
                  "f3p: hint tells what to do + rollback")
        check(not Path(str(fut) + ".bak").exists(),
              "f3p: refused file leaves no backup")
        expect_format(lambda: migrate_f3p_file(fut), "TOO_NEW",
                      "f3p: migrate refuses v2 before writing")

        # ---- .fdrp recordings ----
        replay = _sibling("f3n_replay")
        ticks = [replay._blank_tick(1), replay._blank_tick(2)]
        v1 = replay.encode_file("lion", ticks, version=1)
        info_r = probe_fdrp(v1)
        check(info_r["version"] == 1 and info_r["ticks"] == 2
              and info_r["decisions"] == 0,
              "recording: v1 reads, decisions empty")
        out_r, rep_r = migrate_fdrp(v1)
        back, back_ticks = replay.decode_file(out_r)
        _, v1_ticks = replay.decode_file(v1)
        check(back["version"] == 2 and back_ticks == v1_ticks
              and rep_r["migrated"] is True,
              "recording: v1 -> v2 keeps ticks byte-identical")
        v2 = replay.encode_file("lion", ticks, version=2)
        out_c, rep_c2 = migrate_fdrp(v2)
        check(out_c == v2 and rep_c2["migrated"] is False,
              "recording: v2 is already current")
        v3 = replay.encode_file("lion", ticks, version=3)
        er = expect_format(lambda: probe_fdrp(v3), "TOO_NEW",
                           "recording: v3 refused")
        if er is not None:
            check("Что делать" in er.hint and "откат" in er.hint,
                  "recording: hint tells what to do + rollback")
        rf = t / "match.fdrp"
        rf.write_bytes(v1)
        rep_rf = migrate_fdrp_file(rf)
        check(Path(rep_rf["backup"]).read_bytes() == v1
              and replay.decode_file(rf.read_bytes())[0]["version"] == 2,
              "recording: file migrate backs up then upgrades")
        rd = t / "dry.fdrp"
        rd.write_bytes(v1)
        rep_rd = migrate_fdrp_file(rd, dry_run=True)
        check(rep_rd.get("dry_run") is True and rd.read_bytes() == v1
              and not Path(str(rd) + ".bak").exists(),
              "recording: dry-run writes nothing")
        # CLI: files and flags in any order (argparse sandwich quirk).
        rd2 = t / "sand.json"
        rd2.write_bytes(b'{"values":{"a":1}}')
        check(main(["migrate", str(rd2), "--rename", "a=b",
                    "--dry-run"]) == 0
              and rd2.read_bytes() == b'{"values":{"a":1}}'
              and not Path(str(rd2) + ".bak").exists(),
              "cli: sandwiched options parse, dry-run writes nothing")
        check(main(["explain", "recording", "3"]) == 0,
              "cli: explain recording works")

        # ---- journal sidecars ----
        old_j = ("# fentanyl-corejournal v1 count=2\n"
                 "7 1 3 0 0 0\n"
                 "8 1 4 99 1 12\n").encode("utf-8")
        info_j = probe_journal(old_j)
        check(info_j["version"] == 1 and info_j["records"] == 2,
              "journal: v1 sidecar reads")
        out_j, rep_j = migrate_journal(old_j)
        check(out_j == old_j and rep_j["migrated"] is False,
              "journal: canonical v1 is already current")
        uncanon = ("# fentanyl-corejournal v1 count=2\n"
                   "7 1 3 0 0 0\n"
                   "8 1 4 99 1 12").encode("utf-8")  # no trailing newline
        out_u, rep_u = migrate_journal(uncanon)
        check(rep_u["migrated"] is True and out_u == old_j,
              "journal: non-canonical v1 normalizes")
        jf = t / "match.fdrp.journal"
        jf.write_bytes(uncanon)
        rep_jf = migrate_journal_file(jf)
        check(Path(rep_jf["backup"]).read_bytes() == uncanon
              and jf.read_bytes() == old_j,
              "journal: file migrate backs up then normalizes")
        new_j = ("# fentanyl-corejournal v2 count=0\n").encode("utf-8")
        ej = expect_format(lambda: probe_journal(new_j), "TOO_NEW",
                           "journal: v2 refused")
        if ej is not None:
            check("Что делать" in ej.hint and "откат" in ej.hint,
                  "journal: hint tells what to do + rollback")
        expect_format(
            lambda: probe_journal(b"garbage line\n1 2 3\n"), "CORRUPT",
            "journal: headerless sidecar corrupt")
        expect_format(lambda: migrate_journal(new_j), "TOO_NEW",
                      "journal: migrate refuses v2")

        # ---- --to beyond the writer is refused before any write ----
        expect_format(
            lambda: migrate_settings(old_settings, {}, current=9),
            "TOO_NEW", "settings: --to 9 refused")
        expect_format(
            lambda: migrate_journal(old_j, current=2),
            "TOO_NEW", "journal: --to 2 refused")
        expect_format(lambda: migrate_fdrp(v1, current=3), "TOO_NEW",
                      "recording: --to 3 refused without traceback")
        expect_format(lambda: probe_settings(b'{"version":-1}'), "TOO_NEW",
                      "settings: negative version reads as too new")
        rf3 = t / "v1check.fdrp"
        rf3.write_bytes(v1)
        check(main(["migrate", str(rf3), "--to", "3"]) == 1
              and rf3.read_bytes() == v1
              and not Path(str(rf3) + ".bak").exists(),
              "cli: migrate --to 3 refuses with a hint, writes nothing")
        # ---- backup refreshes to the bytes before the latest rewrite ----
        sf.write_bytes(b'{"values":{"edited":true}}')
        rep_f2 = migrate_settings_file(sf, {})
        check(Path(rep_f2["backup"]).read_bytes()
              == b'{"values":{"edited":true}}',
              "settings: second migrate refreshes .bak")
        bf = t / "b.txt"
        bf.write_bytes(b"original")
        b1, created1 = backup(bf)
        bf.write_bytes(b"changed")
        b2, created2 = backup(bf)
        check(created1 is True and created2 is False and b1 == b2
              and b1.read_bytes() == b"changed",
              "backup: re-backup refreshes to latest bytes")
        expect_format(lambda: backup(t / "nope.txt"), "CORRUPT",
                      "backup: missing file fails closed")

        # ---- explain CLI surface ----
        for kind in ("settings", "f3p", "recording", "journal"):
            txt = {"settings": explain_settings_too_new(9, 1),
                   "f3p": explain_f3p("F3P_01"),
                   "recording": explain_recording_too_new(3),
                   "journal": explain_journal_too_new(2)}[kind]
            check("Что делать" in txt and "откат" in txt,
                  f"explain: {kind} message has action + rollback")

    print("self-test: OK" if failures == 0 else f"self-test: {failures} FAILURES")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
