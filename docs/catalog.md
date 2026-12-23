# Каталог плагинов (SAM-224, plan_v3 B4-8/U-27/K-18/Z-05)

Статический индекс (JSON, `format_version: 1`), который читается
из настраиваемого файла или URL (`--index`, иначе `FENTANYL_CATALOG`).
Хостинг индекса вне скоупа: владелец каталога правит файл вручную
или через `f3n publish`; чтение хостом из настраиваемого пути —
owner-check по инфраструктуре.

## Формат индекса

```json
{
  "format_version": 1,
  "trusted_keys": {"project-key": "<ed25519 pub hex>"},
  "revoked_keys": [],
  "packages": [{
    "name": "demo", "version": "1.2.0",
    "summary": "...", "author": "author-key", "key_id": "author-key",
    "public": "<ed25519 pub hex>",
    "package_sha256": "...", "manifest_sha256": "...", "sig": "...",
    "caps_required": ["kCapDraw"], "caps_optional": [],
    "compat": {"game": ">=7.38", "sdk": "3"},
    "url": "https://example.com/demo-1.2.0.f3p"
  }]
}
```

`file` вместо `url` — путь относительно каталога с индексом.
Версия индекса проверяется первой (`F3P_01`), дальше — хеш (`F3P_03`)
и подпись (`F3P_05` при отзыве).

## Ключи

- `f3n keygen --key-id ID --out key.json` — приватный ключ (никому не показывать).
- `f3n pack SRC OUT --sign-key key.json` — подпись package_sha256 (ed25519,
  `tools/f3n_keys.py`, stdlib).
- Keyring-файл `{"keys": {...}, "revoked": [...]}` — для `publish/install/doctor`.
- `publish` кладёт открытый ключ автора в `trusted_keys` индекса;
  конфликт ключа отклоняется (ротация — правкой владельца).
- `revoked_keys` — отзыв: проверенная подпись отозванным ключом отклоняется.

## Установка, обновление, откат

- `f3n publish PKG --index catalog.json --location URL --keyring ring.json` —
  готовит запись каталога; неподписанный в каталог не попадает (`F3P_03`).
- `f3n install --name N --index catalog.json [--version V]` — только подписанное;
  подмена отклоняется (`F3P_03`).
- `f3n install PKG [--allow-unsigned]` — локальный пакет; без подписи только
  с явного согласия и всегда с предупреждением.
- `f3n update NAME --index ...` / `f3n rollback NAME` — обновление до новейшей
  версии каталога и откат к предыдущей (swap current/previous).
- Перед включением показывается карточка прав (U-16/B4-5): что делает плагин,
  права словами, автор, подпись, совместимость.
- Хранилище: `<store>/<name>/<version>/` + `<version>.receipt.json` +
  `installed.json {current, previous}`; по умолчанию `~/.f3n/plugins`.
- `f3n doctor --pkg P.f3p [--keyring ...]` / `--store DIR` — перепроверка
  подписей и хешей локально.

## Честная граница

Подпись защищает от подмены, не от злого кода подписанного автора:
права показываются всегда, даже для подписанных пакетов.
