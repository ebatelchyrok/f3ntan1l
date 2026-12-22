# Формат записи входов плагина (replay, R11)

Версия формата: 2 (SAM-214). Статус: рекордер хоста (`host/src/replay.cpp`,
`host/src/replay_host.cpp`, хуки `FentanylTick`/`Order_Submit`, секция меню)
пишет профиль R11 (мета §1 + входы §2 + камера §3 + живой снапшот §4–§8
+ события §9 + omni §10 + выходы §11) и журнал решений §12 (только v2).
Проигрыватель — `ReplayPlayer` в `host/include/replay.hpp` (seek/step,
цепочки §12, diff прогонов), CLI — `tools/f3n_replay.py`
(`info`/`verify`/`show`/`diff`/`prune`/`run`); прогон плагина на записи
в MockWorld — следующий шаг (см. историю версий ниже).

## Зачем

Повторить поведение плагина без живой игры: запись входов тик за тиком,
прогон на записи (брейкпоинты, пошаговый проход, регрессионные тесты).
Детерминизм — требование rayon-слоя (дизайн §6.5), replay делает его проверяемым.

R8 (инкрементальный снапшот) закрыт ответом на вопрос 2 (§8): движок не даёт
dirty-битов, поэтому снапшот пишется ПОЛНЫЙ на каждый тик. Выборочная запись
только читаемых плагином колонок — следующий шаг после появления учёта чтений.

## Общие правила

- Порядок байтов — little-endian. Платформы x86-64 LE; на BE чтение отклоняется.
- Числа: `u8/i8/u16/i16/u32/i32/u64/i64`, `f32` (IEEE-754), `bool` как `u8`
  (0/1, иное значение — повреждение), `str` как `u32 len + len байт UTF-8`,
  `vec<T>` как `u32 n + n элементов`, `map<K,V>` как `u32 n + n пар`,
  отсортированных по ключу (канонический порядок байтов).
- Енумы пакуются фиксированной шириной из таблицы ниже (не шириной компилятора):
  `team u8`, `kind u8`, `gamestate i32`, `runetype i32`, `behavior u64`,
  `unitstate u64`, `attachment u32`, `roshanloc u8`, `shoptype i32`.
- Паддинга НЕТ: поля идут плотно в порядке спеки. Порядок полей здесь —
  контракт; менять только с bump версии.
- Целые тики: входы тика N — состояние мира ПОСЛЕ `BeginTick(N)`, выходы —
  ордера, поданные плагином во время тика N (перехват `Order_Submit` после
  `OnPrepareUnitOrders`/`OnOrderIntercept`), плюс дельта счётчика отрисовки.

## Файл

```
header                       # 36 байт
per-tick chunk × tick_count  # u32 chunk_len + payload
```

Header (36 байт: 4+2+2+4+4+16+4):

| Поле | Тип | Значение |
|---|---|---|
| magic | `u8[4]` | `{'F','D','R','P'}` |
| version | `u16` | `1` |
| flags | `u16` | `0`, ненулевое — повреждение |
| tick_count | `u32` | число чанков (патчится при `Stop`) |
| tick_rate_hz | `u32` | 30 (информация, не часы replay) |
| plugin_name | `u8[16]` | имя плагина из меню, NUL-паддинг |
| reserved | `u32` | `0` |

Chunk payload (порядок секций фиксирован):

1. `tick_no u32`, `game_time f32`, `dota_time f32`, `game_state i32`,
   `is_daytime u8`, `game_paused u8`, `input_captured u8`, `pad u8`,
   `time_of_day f32`, `local_hero u64`, `local_player_id i32`,
   `next_handle_seq u64`,
   `glyph_cd [15×f32]`, `scan_cd [15×f32]`, `scan_charges [15×i32]`.
2. Input: `cursor_screen 2×f32`, `cursor_world 3×f32`, `under_cursor u64`,
   `keys_down map<u32,u8>`, `pressed map<u32,u8>`, `prev map<u32,u8>`.
3. Camera: `pos 3×f32`, `angles 3×f32`, `distance f32`, `fov f32`.
4. Units `vec`: `handle u64`, `is_local u8`, `name str`, `class str`,
   HeroInfo: `id u64`, `name_hash u32`, `kind u8`, `team u8`,
   `life_state u8`, `is_alive/is_dormant/is_illusion/is_clone 4×u8`,
   `real_hero u64`, `pos 3×f32`, `yaw/hp/max_hp/hp_regen/mana/max_mana/
   mana_regen/armor/magic_resist/move_speed/attack_range 12×f32`,
   `level u8`, `str/agi/intel 3×f32`, `states u64`, `visible_by_teams u32`;
   затем `abilities vec<u64>`, `items vec<u64>`, `buffs vec<u64>`.
   Канонический порядок — по `handle`.
5. Actions `vec` (по `handle`): `handle u64`, `owner u64`, `name str`,
   `charges i32`, `cost i32`, `is_item u8`, ActionInfo:
   `id u64`, `owner u64`, `name_hash u32`, `slot/level u8`,
   `is_learned/is_ready/is_toggled/is_in_phase/is_hidden/
   is_autocast/is_in_backpack/is_in_stash 8×u8`,
   `cd_rem/cd_max/mana_cost/cast_range/cast_point/
   delay/stun_duration 7×f32`, `behavior u64`;
   `specials map<u32,f32>`.
6. Buffs `vec` (по `handle`): `handle/parent u64`, `name str`,
   `name_hash u32`, `duration/die_time f32`, `stacks i32`, `is_debuff u8`,
   `caster/ability u64`.
7. Schema fields `vec` (по `(target,key)`): `target u64`, `key u32`,
   `bytes vec<u8>`.
8. Массивы мира (каждый `vec` пак-элементов; все числа/хендлы/enuмы
   по ширине выше, `Vec3=3×f32`, `Color=4×u8`, строки как `str`):
   trees, runes, physical_items, thinkers, wards, tracking_projectiles,
   linear_projectiles, attacks, pending_tracking, pending_attack;
   economies `map<i32,PlayerEconomyAbi>` (21 поле: player_id i32, team u8,
   hero u64, 10×i32 счётчиков, buyback_cooldown f32, can_buyback u8,
   gpm/xpm f32, valid_mask u32, level/streak/respawn/total_gold/total_xp i32,
   hero_damage/tower_damage f32);
   identities `map<i32,PlayerInfoAbi>`; team_stats `map<u8,TeamStatsAbi>`;
   quickbuy `map<i32,vec<u32>>`; item_costs `map<u32,i32>`;
   item_stock `map<u32,15×i32>`; cvar_floats `map<u32,f32>`;
   cvar_ints `map<u32,i32>`; cvar_strings `map<u32,str>`;
   panorama_panels `map<u32,4×f32>`; panorama_visible `map<u32,u8>`.
9. События (только новые с прошлого тика, oldest-first, 8 секций `vec`):
   chat (`channel u32`, `sender u64`, `text[96]` как 96×u8),
   overhead (`unit u64`, `alert u32`, `value i32`),
   text (`codepoint u32`, `vk u16`),
   game (`name u32`, `entity u64`, `n i32`, `f f32`),
   gameex (`name u32`, `entity u64`, `value_count u8`,
   `values[value_count]`: `key u32`, `type u8`, `i i64`, `f f32`),
   gesture (`unit u64`, `activity i32`, `rate f32`),
   spawned `vec<u64>`, dying `vec<u64>`.
10. Omni: roshan (`is_alive u8`, `hp f32`, `pos 3×f32`, `loc u8`,
    `respawn_min/max f32`), tps `vec` (`hero u64`, `start/end 3×f32`,
    `color 4×u8`, `end_time f32`), camps `vec` (`id u32`, `tier u8`,
    `pos 3×f32`, `stacked u8`).
11. Выходы: orders `vec` (OrderEvent: `order u32`, `issuer/target u64`,
    `target_pos 3×f32`, `ability u64`, `queue/shown/fast/from_script 4×u8`,
    `vector_direction 3×f32`, `int_param i32`), затем `render_delta u64`.
    Канонический порядок ордеров — `(order, issuer, target_unit, ability,
    target_pos, int_param, queue, show_effects, execute_fast,
    is_from_script, vector_direction)` (тот же в `tools/f3n_replay.py`).
12. Решения (только v2, SAM-214): decisions `vec` (зеркало
    `dota::FlightRecordEntry`: `tick u32`, `game_time f32`, `category u8`,
    `channel_mask u8`, `priority u16`, `tag_hash u32`, `actor u64`,
    `pos 3×f32`, `chain_id u64`). Только новые с прошлого тика,
    oldest-first только на проводе; канонический порядок — полный ключ
    `(tick, chain_id, tag_hash, priority, category, channel_mask, actor,
    game_time, pos)` (тот же в `tools/f3n_replay.py`); `chain_id` связывает
    «событие → решение → ордер» (0 = вне цепочки, конвенция A-19).
    Кап — 256 записей на тик (старейшие); переполнение spillover-буфером
    переносится в следующий тик (свои `tick` записи сохраняют), потерь нет.
    Кольцо хоста глобальное (все плагины — поля plugin в записи нет):
    §12 в файле host-wide, без разбивки по плагинам.

## История версий

- v1 (SAM-123): §1–§11, чанк кончается на `render_delta`.
- v2 (SAM-214): + §12 решений с `chain_id`. Читатель принимает v1
  (решения пустые) и v2, пишет всегда v2; чужую версию отклоняет
  (`unsupported replay version N (expected 2)`).
- Эволюция для пользователя (SAM-237, `tools/formats.py`): v1 → v2
  мигрирует командой `migrate` (пейлоад тиков сохраняется байт в байт,
  дописывается пустая §12; оригинал — в `FILE.fdrp.bak`, повторный прогон
  старый бэкап не трогает). Чужая версия — отказ до любой записи с текстом,
  что делать (обновить f3ntan1l) и как откатиться (открыть запись прошлой
  версией). Рядом с записью хост кладёт sidecar `<запись>.journal` с ядром
  журнала (`# fentanyl-corejournal v1`, одна строка на событие); его версия
  проверяется так же, а сам sidecar на открытие записи не влияет.

Вне скоупа R11 (причина): `PlayerResourceStatsAbi` (внутри `string_view`,
несериализуем без таблицы строк), per-primitive аргументы отрисовки
(только счётчик; полный поток draw — отдельной задачей), wall-clock
вербы (`Clock_GetRealTime`, `Jobs_NowNs` — replay фиксирует только
игровое время, чтение реальных часов под replay — nondeterministic
и в golden-сценариях запрещено).

## Ошибки (строкой, без крэша)

- Не `FDRP` → `not a replay file`.
- `version != 1,2` → `unsupported replay version N (expected 2)`.
- Обрыв (`chunk_len` шире остатка, конец раньше `tick_count` чанков) →
  `truncated at tick N (need M bytes, have K)`.
- Ненулевые `flags`/`reserved`, `bool > 1`, мусор в enum-диапазоне —
  игнорируется чтением (толерантность), кроме `flags != 0` в header.

## Детерминизм

- Одинаковые байты на 1 и 6 воркерах: снапшоты каноничны (сортировка),
  воркеры rayon дают ordered reduce (§6.5 дизайна); тест гоняет replay
  при обоих значениях и сравнивает выходы.
- Круг: сценарий → запись → replay → выходы байт-в-байт.
- Негатив: изменённый плагин → падение с первым расходящимся тиком,
  номером ордера и полем.

## Оценка размера (метод; цифры — §8 вопрос 3 дизайна)

Замер на синтетике: байты/тик ÷ тики × 72000 (40 мин × 60 × 30).
Линейно от числа юнитов; ориентир — сценарий `burst` (~2 юнита).
