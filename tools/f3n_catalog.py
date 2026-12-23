#!/usr/bin/env python3
"""SAM-224 (plan_v3 B4-8/U-27/K-18/Z-05/Q): каталог плагинов и установщик.

Статический индекс (JSON, format_version 1) + установка/обновление/откат:
хостинг вне скоупа — индекс читается из настраиваемого файла или URL
(`--index` / `FENTANYL_CATALOG`), хост подхватит его позже ([owner-check]
по инфраструктуре). Вся криптография — ed25519 из tools/f3n_keys.py
(stdlib only); подпись покрывает package_sha256 пакета .f3p.

Правила доверия (K-18):
- из каталога ставится только подписанное (ключ из trusted_keys индекса,
  не отозван); неподписанное/подменённое отклоняется;
- локальный пакет без подписи ставится только с явного согласия
  (--allow-unsigned) и всегда с предупреждением;
- карточка прав (U-16, B4-5) показывается перед включением: что делает
  плагин, какие права просит и что они значат, кто автор, подпись,
  совместимость. Подпись защищает от подмены, не от злого кода
  подписанного автора — права показываются всегда.

Хранилище: <store>/<name>/<version>/ (распаковка) + <store>/<name>/
<version>.receipt.json + installed.json {current, previous}.

Usage:
  python3 tools/f3n_catalog.py --self-test   # QA приёмки, без артефактов
"""

from __future__ import annotations

import hashlib
import json
import os
import re
import sys
import tempfile
import urllib.request
import zipfile
from pathlib import Path

INDEX_VERSION = 1
INDEX_ENV = "FENTANYL_CATALOG"

_VERSION_RE = re.compile(r"\d+\.\d+(\.\d+)?")


def _f3p():
    try:
        import f3p as mod  # type: ignore[import-not-found]

        return mod
    except ImportError:
        import importlib.util

        path = Path(__file__).resolve().parent / "f3p.py"
        spec = importlib.util.spec_from_file_location("f3p", path)
        if spec is None or spec.loader is None:
            raise _err("F3P_02", f"corrupt install: sibling {path} missing")
        mod = importlib.util.module_from_spec(spec)
        sys.modules["f3p"] = mod
        spec.loader.exec_module(mod)
        return mod


def _keys():
    try:
        import f3n_keys as mod  # type: ignore[import-not-found]

        return mod
    except ImportError:
        import importlib.util

        path = Path(__file__).resolve().parent / "f3n_keys.py"
        spec = importlib.util.spec_from_file_location("f3n_keys", path)
        if spec is None or spec.loader is None:
            raise _err("F3P_02", f"corrupt install: sibling {path} missing")
        mod = importlib.util.module_from_spec(spec)
        sys.modules["f3n_keys"] = mod
        spec.loader.exec_module(mod)
        return mod


def _err(code: str, text: str):
    return _f3p().F3PError(code, text)


def parse_version(s: str) -> tuple[int, ...]:
    """Строгая версия x.y[.z] (та же грамматика, что в манифесте)."""
    if not isinstance(s, str) or not _VERSION_RE.fullmatch(s):
        raise _err("F3P_05", f"bad version {s!r} (want x.y[.z])")
    return tuple(int(p) for p in s.split("."))


def is_newer(a: str, b: str) -> bool:
    va, vb = parse_version(a), parse_version(b)
    n = max(len(va), len(vb))
    pa = va + (0,) * (n - len(va))
    pb = vb + (0,) * (n - len(vb))
    return pa > pb


def resolve_index_source(explicit: str | None) -> str:
    """Явный --index, иначе FENTANYL_CATALOG, иначе отказ (fail closed)."""
    src = explicit or os.environ.get(INDEX_ENV, "")
    if not src:
        raise _err(
            "F3P_02",
            "no catalog index configured (pass --index <file|url> "
            f"or set {INDEX_ENV})",
        )
    return src


def _read_source(source: str) -> tuple[bytes, Path | None]:
    """Байты индекса + базовый каталог для относительных file-ссылок."""
    if source.startswith(("http://", "https://")):
        try:
            with urllib.request.urlopen(source, timeout=30) as r:
                return r.read(), None
        except (OSError, ValueError) as e:
            raise _err("F3P_02", f"catalog index unreadable: {source} ({e})") from e
    p = Path(source)
    try:
        return p.read_bytes(), p.resolve().parent
    except OSError as e:
        raise _err("F3P_02", f"catalog index unreadable: {source} ({e})") from e


def load_index(source: str | None) -> tuple[dict, Path | None]:
    """Загрузить индекс; format_version проверяется ПЕРВЫМ (как в .f3p)."""
    raw, base = _read_source(resolve_index_source(source))
    try:
        idx = json.loads(raw.decode("utf-8"))
    except (ValueError, UnicodeDecodeError) as e:
        raise _err("F3P_02", f"catalog index corrupt: unreadable JSON ({e})") from e
    if not isinstance(idx, dict):
        raise _err("F3P_02", "catalog index corrupt: top-level JSON must be an object")
    if type(idx.get("format_version")) is not int or idx.get("format_version") != INDEX_VERSION:
        raise _err(
            "F3P_01",
            f"unknown catalog index version: {idx.get('format_version')!r} "
            f"(want {INDEX_VERSION})",
        )
    if not isinstance(idx.get("packages", []), list):
        raise _err("F3P_02", "catalog index corrupt: 'packages' must be a list")
    return idx, base


def _checked_key_id(kid: object, where: str) -> str:
    """check_key_id без сырого ValueError наружу (всё — F3PError)."""
    try:
        return _keys().check_key_id(kid)  # type: ignore[arg-type]
    except ValueError as e:
        raise _err("F3P_02", f"{where} corrupt: bad key id ({e})") from e


def index_keys(idx: dict) -> tuple[dict[str, str], list[str]]:
    """trusted_keys + revoked_keys индекса, строго (fail closed)."""
    keys, revoked = idx.get("trusted_keys", {}), idx.get("revoked_keys", [])
    if not isinstance(keys, dict) or not isinstance(revoked, list):
        raise _err("F3P_02", "catalog index corrupt: 'trusted_keys'/'revoked_keys' shape")
    ring: dict[str, str] = {}
    for kid, pub in keys.items():
        _checked_key_id(kid, "catalog index")
        try:
            raw = bytes.fromhex(pub)
        except (ValueError, TypeError) as e:
            raise _err("F3P_02", f"catalog index corrupt: bad key {kid!r}") from e
        if len(raw) != 32:
            raise _err("F3P_02", f"catalog index corrupt: bad key {kid!r}")
        ring[kid] = raw.hex()
    for kid in revoked:
        _checked_key_id(kid, "catalog index")
    return ring, list(revoked)


def find_entry(idx: dict, name: str, version: str | None = None) -> dict:
    """Запись пакета; без версии — новейшая. Не найдено — F3P_02."""
    cands = [e for e in idx.get("packages", [])
             if isinstance(e, dict) and e.get("name") == name]
    if version is not None:
        parse_version(version)
        cands = [e for e in cands if e.get("version") == version]
    if not cands:
        want = f"{name} {version}" if version else name
        raise _err("F3P_02", f"package not in catalog: {want}")
    for e in cands:
        if not isinstance(e.get("version"), str):
            raise _err("F3P_02",
                       f"catalog entry {name!r} corrupt: no version")
    try:
        cands.sort(key=lambda e: parse_version(e["version"]))
    except _f3p().F3PError as e:
        raise _err("F3P_02",
                   f"catalog entry {name!r} corrupt: bad version ({e.text})") from e
    return cands[-1]


def _entry_location(entry: dict) -> str:
    loc = entry.get("file") or entry.get("url")
    if not isinstance(loc, str) or not loc:
        raise _err("F3P_02", f"catalog entry {entry.get('name')}: no file/url")
    return loc


def fetch_package_bytes(location: str, base: Path | None) -> bytes:
    """Байты .f3p по file (относительно индекса) или http(s) URL."""
    if location.startswith(("http://", "https://")):
        try:
            with urllib.request.urlopen(location, timeout=60) as r:
                return r.read()
        except (OSError, ValueError) as e:
            raise _err("F3P_02", f"package download failed: {location} ({e})") from e
    p = Path(location)
    if not p.is_absolute() and base is not None:
        p = base / p
    try:
        return p.read_bytes()
    except OSError as e:
        raise _err("F3P_02", f"package file unreadable: {location} ({e})") from e


def check_entry_package(
    entry: dict, pkg_path: str | Path, ring: dict[str, str], revoked: list[str]
) -> dict:
    """Сверить пакет с записью каталога: хеш + подпись. Возвращает report."""
    f3p = _f3p()
    if not isinstance(entry.get("key_id"), str) or not entry["key_id"]:
        raise _err("F3P_03", f"catalog entry {entry.get('name')}: no key_id (unsigned entry)")
    try:
        rep = f3p.verify(pkg_path, catalog_keys=(entry["key_id"],),
                         trusted_keys=ring, revoked=tuple(revoked))
    except f3p.F3PError as e:
        if e.code == "F3P_05" and e.text.startswith("revoked"):
            raise
        raise _err("F3P_03", f"catalog package rejected: {e.text}") from e
    if rep["trust"] != "catalog":
        raise _err(
            "F3P_03",
            f"catalog package {rep['name']} is not signed by {entry['key_id']!r}: "
            + rep["warning"],
        )
    if rep["name"] != entry.get("name") or rep["version"] != entry.get("version"):
        raise _err(
            "F3P_03",
            f"catalog entry/packagemismatch: index has "
            f"{entry.get('name')} {entry.get('version')}, package is "
            f"{rep['name']} {rep['version']}",
        )
    with zipfile.ZipFile(pkg_path) as z:
        pinned = json.loads(z.read("sig").decode("utf-8"))
    for field in ("package_sha256", "manifest_sha256"):
        if pinned.get(field) != entry.get(field):
            raise _err("F3P_03", f"catalog entry hash differs: {field}")
    key_id = entry["key_id"]
    pub = ring.get(key_id)
    if not isinstance(entry.get("public"), str) or entry["public"] != pub:
        raise _err("F3P_03",
                   f"catalog entry/public mismatch for {rep['name']}: "
                   f"entry key {key_id!r} differs from the trusted keyring")
    entry_sig = entry.get("sig")
    pkg_sigs = pinned.get("signatures", [])
    if (not isinstance(entry_sig, str) or not entry_sig
            or not isinstance(pub, str)
            or not any(isinstance(s, dict) and s.get("key_id") == key_id
                       and s.get("sig") == entry_sig for s in pkg_sigs)
            or not _keys().verify_package_hex(
                pub, pinned["package_sha256"], entry_sig)):
        raise _err("F3P_03",
                   f"catalog entry signature mismatch for {rep['name']}: "
                   "entry sig is not the package signature of this key")
    return rep


def render_rights_card(rep: dict, author: str = "", compat: dict | None = None) -> str:
    """Карточка прав (U-16/B4-5): что делает, права словами, автор, подпись."""
    f3p = _f3p()
    compat = compat or {}
    lines = [f"Плагин {rep['name']} {rep['version']}"]
    lines.append(f"Автор: {author or 'неизвестен'}")
    trust = rep.get("trust", "unsigned")
    if trust == "catalog":
        by = ", ".join(rep.get("verified_signatures", []))
        lines.append(f"Доверие: каталог (подпись {by})")
    elif trust == "local":
        by = ", ".join(rep.get("verified_signatures", []))
        lines.append(f"Доверие: известный автор (подпись {by})")
    else:
        lines.append("Доверие: НЕИЗВЕСТНЫЙ — только хеш, автор не доказан; "
                     "ставьте лишь если доверяете источнику")
        lines.append(f"Предупреждение: {rep.get('warning', '')}")
    lines.append("Права:")
    for cap in rep.get("caps_required", []):
        lines.append(f"  {cap} — {f3p.CAP_BLURBS.get(cap, '?')}")
    if rep.get("caps_optional"):
        lines.append("Необязательные (сокращённый режим без них):")
        for cap in rep["caps_optional"]:
            lines.append(f"  {cap} — {f3p.CAP_BLURBS.get(cap, '?')}")
    game = compat.get("game", "") if isinstance(compat, dict) else ""
    sdk = compat.get("sdk", "") if isinstance(compat, dict) else ""
    if game or sdk:
        lines.append(f"Совместимость: игра {game or '?'}, SDK {sdk or '?'}")
    lines.append("Подпись защищает от подмены, не от злого кода подписанного "
                 "автора: права спрашиваются всегда.")
    return "\n".join(lines)


def _store_dir(store: str | Path) -> Path:
    return Path(store)


def installed_state(store: str | Path, name: str) -> dict | None:
    p = _store_dir(store) / name / "installed.json"
    if not p.is_file():
        return None
    try:
        st = json.loads(p.read_text(encoding="utf-8"))
    except (ValueError, OSError) as e:
        raise _err("F3P_02", f"installed state corrupt for {name!r} ({e})") from e
    if not isinstance(st, dict) or st.get("name") != name:
        raise _err("F3P_02", f"installed state corrupt for {name!r}")
    return st


def _write_state(store: str | Path, name: str, st: dict) -> None:
    d = _store_dir(store) / name
    d.mkdir(parents=True, exist_ok=True)
    (d / "installed.json").write_text(
        json.dumps(st, indent=2, sort_keys=True) + "\n", encoding="utf-8")


def _receipt(store: str | Path, name: str, version: str, rep: dict, sigs: list) -> None:
    d = _store_dir(store) / name
    (d / f"{version}.receipt.json").write_text(json.dumps({
        "name": name, "version": version,
        "package_sha256": _pkg_hash_of_report(rep, d, version),
        "trust": rep["trust"],
        "verified_signatures": rep.get("verified_signatures", []),
        "signatures": sigs,
    }, indent=2, sort_keys=True) + "\n", encoding="utf-8")


def _pkg_hash_of_report(rep: dict, _d: Path, _v: str) -> str:
    # package_sha256 хранится в распакованном sig-файле (пин уже проверен).
    try:
        pinned = json.loads((_d / _v / "sig").read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        raise _err("F3P_02", f"installed package corrupt ({e})") from e
    return pinned.get("package_sha256", "")


_STORE_NAME_RE = re.compile(r"[A-Za-z0-9][A-Za-z0-9_.-]{0,63}")


def _check_store_name(name: str) -> str:
    """Имя плагина как сегмент пути store: без слэшей, `..` и абсолюта.

    Манифест разрешает любую непустую строку, поэтому имя из пакета
    (данные атакующего) проверяется здесь, до первого использования в пути.
    """
    if not isinstance(name, str) or not _STORE_NAME_RE.fullmatch(name):
        raise _err("F3P_02",
                   f"unsafe plugin name {name!r} "
                   "(want [A-Za-z0-9_.-]{1,64}, начинается с буквы/цифры)")
    return name


def _install_unpacked(pkg_path: str | Path, store: str | Path, name: str,
                      version: str, rep: dict, sigs: list) -> None:
    f3p = _f3p()
    _check_store_name(name)
    parse_version(version)
    dest = _store_dir(store) / name / version
    if dest.exists():
        import shutil

        shutil.rmtree(dest)
    rep2 = f3p.unpack(pkg_path, dest)
    assert rep2["name"] == name and rep2["version"] == version
    _receipt(store, name, version, rep, sigs)


def _package_sigs(pkg_path: str | Path) -> list:
    with zipfile.ZipFile(pkg_path) as z:
        return json.loads(z.read("sig").decode("utf-8")).get("signatures", [])


def install_local(
    pkg_path: str | Path,
    store: str | Path,
    trusted_keys: dict[str, str] | None = None,
    local_keys: tuple[str, ...] = (),
    revoked: tuple[str, ...] | list[str] = (),
    allow_unsigned: bool = False,
) -> dict:
    """Установить локальный .f3p. Без подписи — только с allow_unsigned."""
    f3p = _f3p()
    try:
        rep = f3p.verify(pkg_path, local_keys=tuple(local_keys),
                         trusted_keys=trusted_keys or {}, revoked=tuple(revoked))
    except f3p.F3PError:
        raise
    if rep["trust"] == "unsigned" and not allow_unsigned:
        raise _err(
            "F3P_03",
            f"local package {rep['name']} is unsigned: {rep['warning']} "
            "(повторите с --allow-unsigned, если доверяете источнику)",
        )
    _check_store_name(rep["name"])
    parse_version(rep["version"])
    st = installed_state(store, rep["name"]) or {"name": rep["name"],
                                                 "current": None, "previous": None}
    _install_unpacked(pkg_path, store, rep["name"], rep["version"], rep,
                      _package_sigs(pkg_path))
    if st.get("current") != rep["version"]:
        st["previous"] = st.get("current")
    st["current"] = rep["version"]
    _write_state(store, rep["name"], st)
    rep["rights_card"] = render_rights_card(rep)
    return rep


def _check_pinned(entry: dict, ring: dict[str, str],
                  user_ring: dict[str, str]) -> None:
    """Якорь доверия — пин ключницы пользователя, а не самоотчёт индекса.

    Без пина индекс сам себе доверяет: чужой индекс со своим ключом
    и своим подписанным пакетом ставился бы как trust=catalog.
    """
    kid = entry.get("key_id")
    if not isinstance(kid, str) or not kid:
        raise _err("F3P_03",
                   f"catalog entry {entry.get('name')}: no key_id (unsigned entry)")
    if kid not in ring:
        raise _err("F3P_03",
                   f"catalog entry {entry.get('name')}: key {kid!r} "
                   "not in index trusted_keys")
    if kid not in user_ring:
        raise _err("F3P_03",
                   f"catalog key {kid!r} is not pinned by your keyring "
                   "(pass --keyring with this key to trust the catalog)")
    if ring[kid] != user_ring[kid]:
        raise _err("F3P_03",
                   f"catalog key {kid!r} mismatch: index public differs "
                   "from your keyring pin (possible substitution)")


def install_from_catalog(
    index_source: str | None,
    name: str,
    store: str | Path,
    version: str | None = None,
    extra_keys: dict[str, str] | None = None,
    extra_revoked: tuple[str, ...] | list[str] = (),
) -> dict:
    """Установить из каталога (подписанное + пин ключа; подмена — F3P_03)."""
    idx, base = load_index(index_source)
    ring, revoked = index_keys(idx)
    user_ring = dict(extra_keys or {})
    merged = {**ring, **user_ring}  # пин пользователя побеждает индекс
    revoked_all = list(dict.fromkeys([*revoked, *(extra_revoked or [])]))
    entry = find_entry(idx, name, version)
    _check_pinned(entry, ring, user_ring)
    data = fetch_package_bytes(_entry_location(entry), base)
    with tempfile.TemporaryDirectory() as td:
        pkg = Path(td) / "pkg.f3p"
        pkg.write_bytes(data)
        rep = check_entry_package(entry, pkg, merged, revoked_all)
        _check_store_name(rep["name"])
        parse_version(rep["version"])
        st = installed_state(store, rep["name"]) or {"name": rep["name"],
                                                     "current": None,
                                                     "previous": None}
        _install_unpacked(pkg, store, rep["name"], rep["version"], rep,
                          _package_sigs(pkg))
        if st.get("current") != rep["version"]:
            st["previous"] = st.get("current")
        st["current"] = rep["version"]
        _write_state(store, rep["name"], st)
    rep["rights_card"] = render_rights_card(rep, author=entry.get("author", ""),
                                            compat=entry.get("compat"))
    return rep


def update_plugin(
    index_source: str | None, name: str, store: str | Path,
    extra_keys: dict[str, str] | None = None,
    extra_revoked: tuple[str, ...] | list[str] = (),
) -> dict:
    """Обновить до новейшей версии каталога; нечего обновлять — F3P_02."""
    _check_store_name(name)
    st = installed_state(store, name)
    if st is None or not st.get("current"):
        raise _err("F3P_02", f"plugin not installed: {name}")
    idx, _ = load_index(index_source)
    latest = find_entry(idx, name)
    if not is_newer(latest["version"], st["current"]):
        raise _err("F3P_02",
                   f"no update for {name}: installed {st['current']}, "
                   f"catalog has {latest['version']}")
    rep = install_from_catalog(index_source, name, store, latest["version"],
                               extra_keys, extra_revoked)
    rep["updated_from"] = st["current"]
    return rep


def rollback_plugin(store: str | Path, name: str) -> dict:
    """Откатить к предыдущей версии (swap current/previous)."""
    _check_store_name(name)
    st = installed_state(store, name)
    if st is None or not st.get("current") or not st.get("previous"):
        raise _err("F3P_02", f"nothing to roll back for {name!r}")
    cur, prev = st["current"], st["previous"]
    if not (_store_dir(store) / name / prev).is_dir():
        raise _err("F3P_02", f"previous version files missing for {name} {prev}")
    st["current"], st["previous"] = prev, cur
    _write_state(store, name, st)
    return {"name": name, "current": prev, "previous": cur}


def make_entry(
    pkg_path: str | Path,
    ring: dict[str, str],
    revoked: list[str] | tuple[str, ...] = (),
    summary: str = "",
    author: str = "",
    location: str = "",
    compat: dict | None = None,
) -> dict:
    """Запись каталога для пакета. Неподписанный в каталог не попадает."""
    f3p = _f3p()
    ids = tuple(ring)
    try:
        rep = f3p.verify(pkg_path, catalog_keys=ids, local_keys=ids,
                         trusted_keys=ring, revoked=tuple(revoked))
    except f3p.F3PError as e:
        raise _err("F3P_03", f"publish rejected: {e.text}") from e
    if rep["trust"] == "unsigned":
        raise _err("F3P_03",
                   f"publish rejected: package {rep['name']} is unsigned — "
                   "в общий каталог только подписанные пакеты")
    key_id = rep["verified_signatures"][0]
    with zipfile.ZipFile(pkg_path) as z:
        pinned = json.loads(z.read("sig").decode("utf-8"))
    entry: dict = {
        "name": rep["name"], "version": rep["version"],
        "summary": summary, "author": author or key_id, "key_id": key_id,
        "public": ring[key_id],
        "package_sha256": pinned["package_sha256"],
        "manifest_sha256": pinned["manifest_sha256"],
        "sig": next(s["sig"] for s in pinned["signatures"]
                    if s.get("key_id") == key_id),
        "caps_required": rep["caps_required"],
        "caps_optional": rep.get("caps_optional", []),
        "compat": compat or {},
    }
    if location.startswith(("http://", "https://")):
        entry["url"] = location
    elif location:
        entry["file"] = location
    else:
        raise _err("F3P_02", "publish needs a package location (url or file)")
    return entry


def publish_entry(index_path: str | Path, entry: dict) -> dict:
    """Создать/дополнить индекс: версия проверяется первой, запись
    (name, version) заменяется. Хостинг индекса вне скоупа — файл правит
    владелец каталога вручную или этим же вызовом."""
    p = Path(index_path)
    if p.is_file():
        try:
            idx = json.loads(p.read_text(encoding="utf-8"))
        except (ValueError, OSError) as e:
            raise _err("F3P_02", f"catalog index corrupt: unreadable ({e})") from e
        if not isinstance(idx, dict):
            raise _err("F3P_02", "catalog index corrupt: top-level must be an object")
        if type(idx.get("format_version")) is not int or idx.get("format_version") != INDEX_VERSION:
            raise _err("F3P_01",
                       f"unknown catalog index version: {idx.get('format_version')!r}")
        idx.setdefault("packages", [])
        idx.setdefault("trusted_keys", {})
        idx.setdefault("revoked_keys", [])
    else:
        idx = {"format_version": INDEX_VERSION, "packages": [],
               "trusted_keys": {}, "revoked_keys": []}
    if not isinstance(idx.get("packages"), list):
        raise _err("F3P_02", "catalog index corrupt: 'packages' must be a list")
    parse_version(entry.get("version", ""))
    if not entry.get("name") or not entry.get("key_id"):
        raise _err("F3P_05", "publish entry needs name + key_id")
    if not isinstance(idx.get("trusted_keys"), dict):
        raise _err("F3P_02", "catalog index corrupt: 'trusted_keys' must be an object")
    if entry.get("public"):
        have = idx["trusted_keys"].get(entry["key_id"])
        if have is not None and have != entry["public"]:
            raise _err("F3P_05",
                       f"publish rejected: key {entry['key_id']!r} conflicts "
                       "with the index keyring (rotation needs owner edit)")
        idx["trusted_keys"][entry["key_id"]] = entry["public"]
    idx["packages"] = [e for e in idx["packages"]
                       if not (isinstance(e, dict) and e.get("name") == entry["name"]
                               and e.get("version") == entry["version"])]
    idx["packages"].append(entry)
    idx["packages"].sort(key=lambda e: (e.get("name", ""), parse_version(e["version"])))
    p.write_text(json.dumps(idx, indent=2, sort_keys=True, ensure_ascii=False) + "\n",
                 encoding="utf-8")
    return entry


def check_package_file(
    pkg_path: str | Path, ring: dict[str, str], revoked: list[str]
) -> dict:
    """Одна проверка для f3n doctor --pkg: подпись+хеш локального файла."""
    f3p = _f3p()
    ids = tuple(ring)
    try:
        rep = f3p.verify(pkg_path, catalog_keys=ids, local_keys=ids,
                         trusted_keys=ring, revoked=tuple(revoked))
    except f3p.F3PError as e:
        return {"ok": False, "package": str(pkg_path),
                "detail": f"отклонён [{e.code}]: {e.text}"}
    if rep["trust"] == "unsigned":
        return {"ok": True, "package": str(pkg_path), "warning": True,
                "detail": f"{rep['name']} {rep['version']}: без подписи — {rep['warning']}"}
    by = ", ".join(rep.get("verified_signatures", []))
    return {"ok": True, "package": str(pkg_path),
            "detail": f"{rep['name']} {rep['version']}: подпись {by} ({rep['trust']})"}


def check_store(
    store: str | Path, ring: dict[str, str], revoked: list[str]
) -> list[dict]:
    """Перепроверить установленное: хеши распакованных файлов + подпись пина."""
    f3p = _f3p()
    out: list[dict] = []
    base = _store_dir(store)
    if not base.is_dir():
        return [{"ok": True, "plugin": "(пусто)",
                 "detail": f"хранилище {store} пусто"}]
    for child in sorted(base.iterdir()):
        if not child.is_dir():
            continue
        st = installed_state(store, child.name)
        if st is None or not st.get("current"):
            out.append({"ok": True, "plugin": child.name, "warning": True,
                        "detail": f"{child.name}: установлен без учёта версий"})
            continue
        cur = st["current"]
        receipt_p = child / f"{cur}.receipt.json"
        try:
            receipt = json.loads(receipt_p.read_text(encoding="utf-8"))
        except (OSError, ValueError) as e:
            out.append({"ok": False, "plugin": child.name,
                        "detail": f"{child.name} {cur}: чек установки нечитаем ({e})"})
            continue
        prob = _recheck_dir(child / cur, receipt, ring, revoked)
        if prob is None:
            kids = _verified_kids(receipt.get("package_sha256", ""),
                                  receipt.get("signatures", []),
                                  ring, revoked) if ring else []
            if kids:
                out.append({"ok": True, "plugin": child.name,
                            "detail": f"{child.name} {cur}: файлы целы, "
                                      f"подпись {', '.join(kids)}"})
            else:
                out.append({"ok": True, "plugin": child.name, "warning": True,
                            "detail": f"{child.name} {cur}: файлы целы, "
                                      "подпись не проверена "
                                      "(нет ключницы: повторите с --keyring)"})
        else:
            out.append({"ok": False, "plugin": child.name,
                        "detail": f"{child.name} {cur}: {prob}"})
    return out


def _verified_kids(package_hash: str, sigs: object, ring: dict,
                   revoked: list) -> list[str]:
    """Ключи с криптографически верной подписью (не самоотчёт receipt)."""
    out: list[str] = []
    if not isinstance(package_hash, str) or not isinstance(sigs, list):
        return out
    for s in sigs:
        if not isinstance(s, dict):
            continue
        kid = s.get("key_id", "")
        if not isinstance(kid, str) or kid in revoked or kid not in ring:
            continue
        if _keys().verify_package_hex(ring[kid], package_hash,
                                       s.get("sig", "")):
            out.append(kid)
    return sorted(set(out))


def _recheck_dir(d: Path, receipt: dict, ring: dict, revoked: list) -> str | None:
    """None = чисто, иначе текст проблемы (подмена файлов или подписи)."""
    f3p = _f3p()
    man_p = d / ".f3n.manifest"
    sig_p = d / "sig"
    try:
        man = json.loads(man_p.read_text(encoding="utf-8"))
        pinned = json.loads(sig_p.read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        return f"манифест/подпись нечитаемы ({e})"
    want = man.get("files", {})
    if not isinstance(want, dict):
        return "нет хеш-карты files в манифесте"
    for name, digest in want.items():
        if name == ".f3n.manifest":
            continue
        try:
            data = (d / name).read_bytes()
        except OSError:
            return f"файл пропал: {name}"
        if hashlib.sha256(data).hexdigest() != digest:
            return f"подмена файла: {name}"
    package_hash = hashlib.sha256(
        "".join(f"{k}:{want[k]}" for k in sorted(want) if k != ".f3n.manifest"
                ).encode("utf-8")).hexdigest()
    if package_hash != receipt.get("package_sha256") or \
            pinned.get("package_sha256") != receipt.get("package_sha256"):
        return "хеш пакета не сошёлся с чеком установки"
    if ring and receipt.get("signatures"):
        sigs = receipt["signatures"]
        if isinstance(sigs, list):
            for s in sigs:
                if not isinstance(s, dict):
                    continue
                kid = s.get("key_id", "")
                if (isinstance(kid, str) and kid in revoked
                        and _keys().verify_package_hex(
                            ring.get(kid, ""), package_hash,
                            s.get("sig", ""))):
                    return f"ключ отозван: {kid}"
        if not _verified_kids(package_hash, sigs, ring, revoked):
            return "ни одна подпись чека не проверяется ключницей"
    return None


def self_test() -> int:
    """QA приёмки SAM-224: подмена отклонена, каталог без подписи отклонён,
    локальный без подписи — с предупреждением, откат обновления."""
    failures = 0

    def check(cond: bool, label: str) -> None:
        nonlocal failures
        print(("PASS " if cond else "FAIL ") + label)
        if not cond:
            failures += 1

    def expect_code(fn, code: str, label: str) -> None:
        f3p = _f3p()
        try:
            fn()
        except f3p.F3PError as e:
            check(e.code == code, f"{label} (got {e.code}: {e.text})")
        else:
            check(False, f"{label} (no error raised)")

    f3p = _f3p()
    keys = _keys()
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        author = keys.keygen("author-key")
        ring = {"author-key": author["public"]}

        def author_dir(name: str, version: str) -> Path:
            d = t / f"src-{name}-{version}"
            d.mkdir(exist_ok=True)
            f3p._write_author_dir(d)
            man = json.loads((d / ".f3n.manifest").read_text(encoding="utf-8"))
            man["name"], man["version"] = name, version
            (d / ".f3n.manifest").write_text(json.dumps(man), encoding="utf-8")
            return d

        # v1 подписанного пакета + индекс + publish.
        d1 = author_dir("demo", "1.0.0")
        pkg1 = t / "demo-1.f3p"
        f3p.pack(d1, pkg1, sign_with=[("author-key", author["seed"])])
        idx_path = t / "catalog.json"
        (t / "ring.json").write_text(
            json.dumps({"keys": ring, "revoked": []}), encoding="utf-8")
        entry = make_entry(pkg1, ring, [], summary="demo",
                           author="author-key", location=str(pkg1))
        check(entry["key_id"] == "author-key"
              and entry["package_sha256"] and entry["sig"], "publish-entry")
        publish_entry(idx_path, entry)
        idx = json.loads(idx_path.read_text(encoding="utf-8"))
        check(idx["format_version"] == 1 and len(idx["packages"]) == 1,
              "index-format-version")
        # Будущая версия индекса отклоняется первой (как F3P_01 в пакетах).
        bad_idx = t / "bad-index.json"
        bad_idx.write_text(json.dumps({"format_version": 99, "packages": []}),
                           encoding="utf-8")
        expect_code(lambda: load_index(str(bad_idx)), "F3P_01",
                    "future index version rejected first")

        # Установка из каталога + карточка прав.
        store = t / "store"
        expect_code(lambda: install_from_catalog(str(idx_path), "demo",
                                                 t / "store-nopin"),
                    "F3P_03", "catalog install without key pin rejected")
        rep = install_from_catalog(str(idx_path), "demo", store,
                                   extra_keys=ring)
        check(rep["trust"] == "catalog" and rep["version"] == "1.0.0",
              "install-from-catalog")
        card = rep["rights_card"]
        check("kCapDraw" in card and "каталог" in card and "Автор" in card,
              "rights-card-shown")
        check(((store / "demo" / "1.0.0" / "plugin.obj").is_file()),
              "install-unpacked")

        # Подмена пакета в каталоге отклонена (хеш не сошёлся).
        evil = t / "evil.f3p"
        f3p.pack(d1, evil, sign_with=[("author-key", author["seed"])])
        entries = f3p._read_entries(evil)
        entries["meta/tool.json"] = b'{"evil":true}'
        f3p._rezip_with(entries, evil)
        evil_idx = t / "evil-index.json"
        evil_entry = dict(entry, file=str(evil))
        evil_idx.write_text(json.dumps(
            {"format_version": 1, "trusted_keys": ring, "revoked_keys": [],
             "packages": [evil_entry]}, indent=2), encoding="utf-8")
        expect_code(lambda: install_from_catalog(str(evil_idx), "demo",
                                                 t / "store2",
                                                 extra_keys=ring),
                    "F3P_03", "substituted catalog package rejected")

        # Неподписанный пакет в каталог не попадает и не ставится из него.
        du = author_dir("plain", "1.0.0")
        pkgu = t / "plain.f3p"
        f3p.pack(du, pkgu)
        expect_code(lambda: make_entry(pkgu, ring, [], location=str(pkgu)),
                    "F3P_03", "unsigned package not publishable")
        unsigned_idx = t / "unsigned-index.json"
        unsigned_idx.write_text(json.dumps(
            {"format_version": 1, "trusted_keys": ring, "revoked_keys": [],
             "packages": [{"name": "plain", "version": "1.0.0",
                           "key_id": "author-key", "package_sha256": "x" * 64,
                           "manifest_sha256": "y" * 64, "sig": "z" * 128,
                           "caps_required": ["kCapDraw"], "file": str(pkgu)}]},
            indent=2), encoding="utf-8")
        expect_code(lambda: install_from_catalog(str(unsigned_idx), "plain",
                                                 t / "store3",
                                                 extra_keys=ring),
                    "F3P_03", "unsigned package from catalog rejected")

        # Локальный неподписанный: без согласия отказ, с согласием — стоит.
        expect_code(lambda: install_local(pkgu, t / "store4"),
                    "F3P_03", "local unsigned needs consent")
        rep_u = install_local(pkgu, t / "store4", allow_unsigned=True)
        check(rep_u["trust"] == "unsigned" and "НЕИЗВЕСТНЫЙ" in rep_u["rights_card"],
              "local unsigned installs with warning")

        # Отзыв ключа: установка из каталога закрыта.
        revoked_idx = t / "revoked-index.json"
        revoked_idx.write_text(json.dumps(
            {"format_version": 1, "trusted_keys": ring,
             "revoked_keys": ["author-key"], "packages": [entry]},
            indent=2), encoding="utf-8")
        expect_code(lambda: install_from_catalog(str(revoked_idx), "demo",
                                                 t / "store5",
                                                 extra_keys=ring),
                    "F3P_05", "revoked key rejected")
        # Отзыв из ключницы пользователя тоже закрывает установку из каталога.
        expect_code(lambda: install_from_catalog(str(idx_path), "demo",
                                                 t / "store5b",
                                                 extra_keys=ring,
                                                 extra_revoked=["author-key"]),
                    "F3P_05", "user-keyring revoked key rejected")
        # Чужой индекс со своим ключом и своим пакетом: без пина — отказ,
        # с чужим пином под тем же key_id — отказ, со своим пином — стоит.
        rogue = keys.keygen("rogue-key")
        rogue_ring = {"rogue-key": rogue["public"]}
        rd = author_dir("rogue", "1.0.0")
        rogue_pkg = t / "rogue.f3p"
        f3p.pack(rd, rogue_pkg, sign_with=[("rogue-key", rogue["seed"])])
        rogue_entry = make_entry(rogue_pkg, rogue_ring, [],
                                 summary="rogue", author="rogue-key",
                                 location=str(rogue_pkg))
        rogue_idx = t / "rogue-index.json"
        rogue_idx.write_text(json.dumps(
            {"format_version": 1, "trusted_keys": rogue_ring,
             "revoked_keys": [], "packages": [rogue_entry]}, indent=2),
            encoding="utf-8")
        expect_code(lambda: install_from_catalog(str(rogue_idx), "rogue",
                                                 t / "store6"),
                    "F3P_03", "rogue index without pin rejected")
        expect_code(lambda: install_from_catalog(
                        str(rogue_idx), "rogue", t / "store6",
                        extra_keys={"rogue-key": author["public"]}),
                    "F3P_03", "rogue index with foreign pin rejected")
        rep_rogue = install_from_catalog(str(rogue_idx), "rogue",
                                         t / "store6", extra_keys=rogue_ring)
        check(rep_rogue["trust"] == "catalog", "rogue index with own pin installs")
        # Имя из манифеста не становится путём: ../escape отклонён до записи.
        dd = author_dir("evilname", "1.0.0")
        man = json.loads((dd / ".f3n.manifest").read_text(encoding="utf-8"))
        man["name"] = "../escape"
        (dd / ".f3n.manifest").write_text(json.dumps(man), encoding="utf-8")
        escape_pkg = t / "escape.f3p"
        f3p.pack(dd, escape_pkg, sign_with=[("author-key", author["seed"])])
        sentinel = t / "sentinel.txt"
        sentinel.write_text("keep", encoding="utf-8")
        expect_code(lambda: install_local(escape_pkg, t / "store7",
                                          trusted_keys=ring,
                                          local_keys=("author-key",),
                                          allow_unsigned=True),
                    "F3P_02", "traversal plugin name rejected")
        check(sentinel.read_text(encoding="utf-8") == "keep"
              and not (t / "escape").exists()
              and not (t / "store7").exists(),
              "traversal-no-write-outside-store")
        # Битый индекс: ключ ../x и запись без версии — F3PError, не сырое.
        badkey_idx = t / "badkey-index.json"
        badkey_idx.write_text(json.dumps(
            {"format_version": 1, "trusted_keys": {"../x": "ab" * 32},
             "revoked_keys": [], "packages": []}, indent=2), encoding="utf-8")
        expect_code(lambda: install_from_catalog(str(badkey_idx), "demo",
                                                 t / "store8",
                                                 extra_keys=ring),
                    "F3P_02", "bad key_id in index is F3P_02")
        nover_idx = t / "nover-index.json"
        nover_idx.write_text(json.dumps(
            {"format_version": 1, "trusted_keys": ring, "revoked_keys": [],
             "packages": [{"name": "demo", "key_id": "author-key"}]},
            indent=2), encoding="utf-8")
        expect_code(lambda: find_entry(json.loads(
            nover_idx.read_text(encoding="utf-8")), "demo"),
            "F3P_02", "entry without version is F3P_02")
        # Поля записи sig/public сверяются: чужие значения — отказ.
        wrong_sig = dict(entry, sig="00" * 64)
        wrongsig_idx = t / "wrongsig-index.json"
        wrongsig_idx.write_text(json.dumps(
            {"format_version": 1, "trusted_keys": ring, "revoked_keys": [],
             "packages": [wrong_sig]}, indent=2), encoding="utf-8")
        expect_code(lambda: install_from_catalog(str(wrongsig_idx), "demo",
                                                 t / "store9",
                                                 extra_keys=ring),
                    "F3P_03", "entry sig mismatch rejected")
        wrong_pub = dict(entry, public=rogue["public"])
        wrongpub_idx = t / "wrongpub-index.json"
        wrongpub_idx.write_text(json.dumps(
            {"format_version": 1, "trusted_keys": ring, "revoked_keys": [],
             "packages": [wrong_pub]}, indent=2), encoding="utf-8")
        expect_code(lambda: install_from_catalog(str(wrongpub_idx), "demo",
                                                 t / "store10",
                                                 extra_keys=ring),
                    "F3P_03", "entry public mismatch rejected")

        # Обновление 1.0.0 -> 2.0.0 и откат к 1.0.0.
        d2 = author_dir("demo", "2.0.0")
        pkg2 = t / "demo-2.f3p"
        f3p.pack(d2, pkg2, sign_with=[("author-key", author["seed"])])
        entry2 = make_entry(pkg2, ring, [], summary="demo v2",
                            author="author-key", location=str(pkg2))
        publish_entry(idx_path, entry2)
        rep_up = update_plugin(str(idx_path), "demo", store,
                               extra_keys=ring)
        check(rep_up["version"] == "2.0.0"
              and rep_up.get("updated_from") == "1.0.0"
              and installed_state(store, "demo")["current"] == "2.0.0",
              "update-to-newer")
        expect_code(lambda: update_plugin(str(idx_path), "demo", store),
                    "F3P_02", "update-when-current")
        rb = rollback_plugin(store, "demo")
        check(rb["current"] == "1.0.0"
              and (store / "demo" / "1.0.0" / "plugin.obj").is_file(),
              "rollback-restores-previous")

        # doctor: пакет и хранилище.
        r1 = check_package_file(pkg1, ring, [])
        r2 = check_package_file(pkgu, ring, [])
        check(r1["ok"] and not r1.get("warning") and r2["ok"] and r2.get("warning"),
              "doctor-package-signed-and-unsigned")
        store_checks = check_store(store, ring, [])
        check(all(c["ok"] for c in store_checks) and store_checks,
              "doctor-store-clean")
        # doctor без ключницы: подпись не claimed, а «не проверена».
        nokey_checks = check_store(store, {}, [])
        check(nokey_checks
              and all(c.get("warning") for c in nokey_checks)
              and all("не проверена" in c["detail"] for c in nokey_checks)
              and not any("подпись author-key" in c["detail"]
                          for c in nokey_checks),
              "doctor-store-no-keyring-warns")
        tampered = store / "demo" / "1.0.0" / "meta" / "tool.json"
        tampered.write_bytes(b'{"evil":true}')
        store_checks2 = check_store(store, ring, [])
        check(any(not c["ok"] for c in store_checks2),
              "doctor-store-tamper-detected")

    print("f3n_catalog --self-test: " + ("OK" if failures == 0 else f"{failures} FAILURES"))
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(self_test() if "--self-test" in sys.argv[1:] else
             (print(__doc__.strip()), 2)[1])
