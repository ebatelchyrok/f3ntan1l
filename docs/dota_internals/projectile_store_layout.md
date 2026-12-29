# Projectile store layout — linear + tracking (offline decode, 2026-12-28)

Статус: **частично декодировано офлайн; живая верификация E6 не выполнена**
(в среде нет `client.dll`, IDA и живого лобби). Линейный стор декодирован до
полей идентичности/позиции/скорости; группа скаляров элемента и layout
tracking-элемента остаются UNRESOLVED. Ни SDK, ни плагины не читают стор по
сырым смещениям: единственная поверхность — ABI
`Projectiles_GetLinear` / `Projectiles_GetTracking`, а хост по-прежнему отдаёт
mock/runtime-стор.

Источники: `docs/dota_internals/live_mechanisms.md` §2,
`docs/dota_internals/actuation_paths.md` §3, `docs/dota_internals/live_probe_findings.md` §6,
`docs/ida_contracts/gameplay_core_full.md` §2.3,
`source2-dump/patterns.json` (`ProjectileSpawnCore`).

## 1. C_DOTA_ProjectileManager

| Смещение | Поле | Статус | Доказательство |
|---|---|---|---|
| `+0x38` (56) | `tracking[1024]` — 1024 ptr по 8 B | presence VERIFIED-live; element layout partial | `live_probe_findings.md` §6: живые heap-указатели, меняются между сэмплами, хвост нулевой |
| `+0x2038` (8248) | `m_hProjectiles[1024]` — 1024 ptr по 8 B | offset VERIFIED-prior + pinned паттерном | `sub_181BED250`: `lea rax,[rcx+0x2038]`; `ProjectileSpawnCore` теперь проверяет `disp=0x2038`; destroy сканирует `a1+8248` |
| capacity | 1024 | VERIFIED | строка `... list is full (%d == MAX_PROJECTILES)`, `operator new(0xB0)` / `delete(...,0xB0)` |
| count | нет отдельного счётчика | VERIFIED | вставка ищет первый NULL-слот (`while(*slot){...}`), destroy обнуляет слот |

Следствия для читателя:

- слот — указатель на элемент; `NULL` = свободный слот; destroy ставит `NULL`
  (дырки возможны), поэтому обход идёт по всем 1024 слотам, а не до первого NULL;
- при создании элемент `new(0xB0)`; destroy удаляет по совпадению
  `*(slot_entry + 0x40) == handle`;
- менеджер — GameSystem singleton (`client.dll` global, RVA только как
  evidence в доках); в host/worker он должен резолвиться паттерном/идентити-гейтом,
  не литеральным RVA. RTTI/identity-цепочка снята в `live_probe_findings.md` §6.

## 2. Linear element (0xB0 = 176 B)

| Смещение | Размер | Содержимое | Статус |
|---|---|---|---|
| `+0x00/+0x08/+0x10` | 3×8 | intrusive list node (unlink в destroy) | VERIFIED |
| `+0x20` | 8 | копия из spawn-параметров | UNRESOLVED |
| `+0x28` | 4 | dword из параметров | UNRESOLVED |
| `+0x2C` | 4 | float (max-abs-подобный) | INFERRED |
| `+0x30` | 16 | effect block (`sub_1838D5810`) | UNRESOLVED |
| `+0x40` | 4 | `handle_id` — create пишет, destroy матчит | VERIFIED |
| `+0x44` | 12 | origin #1 (vec3) | INFERRED (копия verified, семантика нет) |
| `+0x50` | 12 | origin #2 (vec3) | INFERRED |
| `+0x5C` | 12 | velocity #1 (vec3) | INFERRED |
| `+0x68` | 12 | velocity #2 (vec3) | INFERRED |
| `+0x64` / `+0x70` | 4+4 | z-доли velocity #1/#2, обе копии `params+44` | INFERRED; пересекается с vec3-слотами — проверить в E6 |
| `+0x74` | 8 | копия `params+48` | UNRESOLVED |
| `+0x7C/+0x80/+0x84` | 3×4 | копии `params+56/60/64` (кандидаты в speed/dist/fow) | UNRESOLVED: маппинг на `max_dist/max_speed/fow_radius` не доказан |
| `+0x88` | 1 | byte `params+68` (флаг?) | UNRESOLVED |
| `+0x8C` | 4 | dword `params+72` | UNRESOLVED |
| `+0x90` | 4 | `source` entity handle (`params+16`), валидируется entity-system | VERIFIED |
| `+0x94` | 4 | не заполняется при создании | UNRESOLVED |
| `+0x98` | 4 | init `-1` | VERIFIED |
| `+0xA0` | 8 | init `0` | VERIFIED |

Чего не хватает для полного `LinearProjectileEventAbi` (`source, ability,
origin, velocity, max_dist, max_speed, fow_radius, handle_id`): не доказаны
`ability` (в элементе не найден) и маппинг скалярной группы `+0x7C..+0x8C` на
`max_dist/max_speed/fow_radius`. Поэтому в live-стор нельзя публиковать поля с
нулями вместо неизвестных значений — это нарушит fail-closed.

## 3. Tracking element (`+0x38` array)

Снят один образец в живом процессе (`live_probe_findings.md` §6):

| Смещение | Значение | Интерпретация |
|---|---|---|
| `+0x08` | `0x2EE` (750) | speed-подобный dword |
| `+0x0C` | vec3 ≈ (473.3, 439.5, 228.1) | позиция |
| `+0x18` | `0x01C701D8` | две u16-ручки: source `0x01D8`, target `0x01C7` |
| `+0x20` | `0xFFFFFFFF` | sentinel |
| `+0x24` | vec3 ≈ (468.3, 433.3, 224.5) | target/конечная позиция |

Второй указатель из того же массива не совпал с этим layout — **гомогенность
элементов не доказана**, флаги/`ability`/`is_attack`/`expire` не декодированы.
Читатель только считает ненулевые слоты и не разыменовывает элементы.

## 4. Реализованный store-ридер (fenv-schema worker)

`source2-dump/fenv-schema/worker/src/game_probes.cpp`:

- `DecodeLinearProjectileElement(bytes, out, reason)` — pure-декодер 0xB0
  байт: `handle_id=+0x40`, `origin=+0x44`, `velocity=+0x5C`,
  `source_handle=+0x90`; отклоняет нулевой handle и не-конечные float;
  не интерпретирует UNRESOLVED-поля.
- `ReadProjectileStore(manager, out, reason)` — для уже
  identity-валидированного менеджера: SEH-чтение двух массивов по 1024
  указателя, обход всех слотов (NULL — дырка, не конец), подсчёт занятых
  слотов, декод линейных элементов, счёт `unreadable_slots` вместо угадывания.
  Tracking-элементы не читаются.
- `gameplay_abi.hpp` — именованные константы layout + `static_assert`.
- `ProbeProjectileStore` остаётся **Blocked** с reason
  `projectile-manager-root-unverified`: резолвера менеджера нет, а без него
  ридер никто не вызывает. `ProjectileSpawnCore` паттерн теперь пиннит
  смещение линейного стора `0x2038` (при дрейфе паттерна probe гаснет).
- Self-test (`worker/test/walker_self_test.cpp`): синтетический менеджер,
  разреженный стор (slot0=NULL, slot1=элемент), декод полей, нулевой handle,
  NaN, указатель ниже `kMinValidAddress`, нулевой менеджер.

## 5. Живая верификация E6 (что осталось сделать в лобби)

1. Приватное лобби с ботами; один ranged-герой, один герой с linear-скиллом
   (например Mirana Sacred Arrow).
2. Выстрел обычной атакой + запуск linear-скилла; на время полёта снять
   `manager+0x2038` (16 слотов) и `manager+0x38` (16 слотов) read-only
   пробой с SEH; зафиксировать `*(slot+0x40)` и сравнить с
   `handle` из `CreateLinearProjectile` (471).
3. Сверить `origin/velocity` с наблюдаемым полётом; дважды поменять
   `max_speed`/`distance`/`fow_radius` в параметрах скилла и найти, какие из
   `+0x7C/+0x80/+0x84/+0x88/+0x8C` изменились — закрыть маппинг
   `max_dist/max_speed/fow_radius`.
4. Повторить для tracking-элемента на одной ranged-атаке: подтвердить
   гомогенность, найти `ability`/`is_attack`/`expire`/`dodgeable`.
5. Только после этого: добавить pattern-резолвер менеджера (без RVA), включить
   заполнение `g_Runtime.linear_projectiles`/`tracking_projectiles` в host
   (под vtable/identity-гейтом и SEH), затем `Projectiles::IncomingToStream`
   заработает на живых данных без изменений в SDK/плагинах.

Критерий приёмки E6: 10 минут read-only чтения без расхождений с create/destroy
сообщениями и без обращений к освобождённой памяти; при драфте layout-гейт
выключает live-fill (fail-closed), mock-путь не меняется.
