# Реестр болей живых скриптов Umbrella (SAM-67 → S2, SAM-66)

Статус: реестр опубликован (36 болей, П1–П36). Правок кода SDK и чужих скриптов в задаче
нет — только этот файл. Чужие скрипты здесь улики, а не кодовая база: они не редактируются
и не «улучшаются».
Открытый пункт ревью 2026-12-07: §0 (пофайловый инвентарь пака) НЕ ЗАКРЫТ — файлов пака нет
в воркспейсе, снять можно только на дедике; что именно missing и какими командами — в §0.
Снятие требования §0 — решение владельца.

## Источники и как читать счётчики

Корпус собран владельцем из трёх частей (состав — §0). Первоисточники улик:

- **П** — первичный проход Muse по loose-паку (8 находок, см. TASK.md);
- **О1** — разбор №1 «состояние, события, наблюдаемость» (13 находок, 508 файлов / ~559 тыс. строк);
- **О2** — разбор №2 «урон, предикт, игровая математика» (10 находок + 6 таблиц расхождений формул);
- **Г1** — глубокий проход Muse (стартовая база: ордера, диагностика, симуляция, шина, лимиты);
- **Г2** — глубокий проход №2, доп. 2–5 (ордера/касты, урон, события, модульность/данные);
- **К** — дамп каталога script-manager (241 скрипт → 508 Lua-файлов, 558 965 строк, 54 МБ).

Каждый счётчик ниже — это `значение · источник · методика grep`, чтобы счёт был воспроизводим
на дедике с распакованным паком. Методика: `rg -l`/`rg -c` по корню корпуса, loose-файлы +
распакованные zip/rar + каталог поровну. Уровни доказательств (честно, без выдуманных строк):
`файл:строка` — точная строка из отчёта разбора (первоисточник — комментарии задачи);
`[файл целиком]` — улика занимает весь файл/таблицу, точечных строк в отчётах нет, строки снять
на дедике; `[по отчёту]` — значение из отчёта, локальный пересчёт в этой сессии был невозможен
(пака нет в воркспейсе) — перепроверить на дедике перед S2.

Классы болей: **НЕТ-ДАННЫХ**, **НЕТ-ТИПОВ**, **НЕТ-ASYNC**, **НЕТ-БИБЛИОТЕКИ** (платформенной),
**НЕТ-КОНСТАНТ-МИРА**, **НЕТ-ОШИБОК** (как типов), **НЕТ-PERF-КОНТРОЛЯ**, **БОЙЛЕРПЛЕЙТ-ЖЦ**
(жизненный цикл), **НЕТ-СОБЫТИЙ** (типизированных), **НЕТ-НАБЛЮДАЕМОСТИ**, **НЕТ-ИНФРАСТРУКТУРЫ**
(дистрибуция/версии/зависимости), **ИНОЕ**.

Правило архитектуры (поправка владельца 2026-12-06, SAM-55): боли закрываются честными
механизмами слоёв low/core/high, а не сахаром-фасадом. Антидот каждой боли ссылается на задачу
набора SAM-56..SAM-66; если механизма нет ни в одной — пометка **ДЫРА: нужна новая задача**
(сводно — §2, это главный выход реестра для S2).

## §0. Инвентарь корпуса (что считали)

| # | Часть корпуса | Файлы | Строки / объём | Статус в этой сессии |
|---|---|---|---|---|
| 1 | Loose-пак владельца (`.lua`/`.txt`: Tinker-серия, Arc Warden, фарм/пулл/стак/курьер/варды, `Tinker.lua`, `pl_v2.lua`, `cooldown.lua`, `Bottle_Tracker.lua`, `courier_inv.lua`, `fpsboost_s.lua`, `qLocalizer.lua`, `show_me_xp.lua`, `lane_pull`, `stacker`, `courier_river_route_mvp` и др.) | 34 loose-файла Lua | ~103 000 строк [по отчёту П] | Файлов нет в воркспейсе; улики — по отчётам |
| 2 | `tinker-autobrain-farm`, ветка master | 1 проект (`lib/`: `ability_data.lua`, `hero_data.lua`, `item_data.lua`, `damage.lua`, `geometry.lua`, `dedup.lua`, `channel_gate.lua`, `order.lua`, `timing.lua`, `threat_data.lua`, `lane.lua`, `march_sim.lua`, `signal.lua`, `tinker_auto_farm__*.lua`; `tools/run_tests.lua`; `README`; changelog 400+ версий) | `ability_data.lua` 592 КБ, `hero_data.lua` 133 КБ, `item_data.lua` 161 КБ, `threat_data.lua` 4 176 строк [по отчётам П, Г1] | Считать один раз вместе с п.3 |
| 3 | `tinker-autobrain-farm`, тег 0.1.415 | Тот же проект, более ранняя версия | Дельта — ниже | Считать один раз с п.2; разрывы версий — улика |
| 4 | `scripts.rar` | Архив владельца | Нераскрыт | В окружении Muse не открылся [П]; на дедике распаковать и включить в корпус перед S2 |
| 5 | Каталог script-manager (`catalog.json` → `https://raw.githubusercontent.com/4uJIuH/umbrella-scripts/main/scripts/manager/catalog.json`): `control_ally.lua` (10 409 строк), `incoming_damage_hud.lua` (1 846), `fog_of_war_predictor.lua` (1 486), `dynamic_island_dota.lua` (16 461; guard `Sdk.Guard` — строка 12733, см. П30/П31), `invoker_ss.lua` (10 273), `self_play_bot__last_hit.lua` (713), `enemy_cooldowns.lua` (470), `tinker_auto_farm__damage.lua` (345), `dota1x6_pack.lua` (37 077), `achievements.lua`, `ai_chat_responder.lua`, `techies_brain.lua`, `ArcWardenWavePusher.lua`, `mana_void_killer.lua`, `meepo_v2.lua`, `beastmaster_razorbacks.lua`, `auto_stack`, `auto_spark.lua`, `courier_build_route.lua`, `script_manager.lua` (`qLocalization`, строки 11–320), `self_play_bot__roshan.lua`, `qLocalizer` (вшит в 62 файла), `ulib` (вендорится в 3 пакета) и др. `musicui.lua` — НЕ монолит: в дампе это RAR v5 34 МБ с `MusicUI.exe` [Г2-разбор №3 §12]; цифра «127 793 строк» — артефакт подсчёта строк по бинарю, на дедике подтвердить `file musicui.lua`. | 241 скрипт → 508 Lua-файлов, успешно 240/241 | 558 965 строк, 54 МБ [К] | Включать в реестр наравне с loose-паком |

### Проверка наличия пака в репозитории и статус пофайлового инвентаря

Поиск по именам файлов пака в репозитории и в /tmp совпадений не дал: `Tinker.lua`, `pl_v2.lua`, `cooldown.lua`, `Bottle_Tracker.lua`, `courier_inv.lua`, `fpsboost_s.lua`, `qLocalizer.lua`, `show_me_xp.lua`, `script_manager.lua`, `script-pack-deep-dive.md`, `report-*.md`, `catalog.json`, `*autobrain*`, `*script*pack*`, владельческие `*.zip`/`scripts.rar`. Широкий проход по `**/*.zip`/`**/*.rar` владельческих архивов не показал (в выдаче посторонний `third_party/wrapper-master.zip`). Маркеры содержимого пака (`OnPrepareUnitOrders`, `version_marker`, `musicui`, `GetOrderQueue`) встречаются только в наших docs/TASK/плагинах — чужих Lua-файлов в репозитории нет. Размеры/строки по несуществующим здесь файлам не восстанавливаю: выдумывать улики нельзя.

**§0 ОТКРЫТ (дедлайн «до SAM-68» из ревью 2026-12-06 прошёл).** Закрыть §0 может только прогон
команд ниже на дедике, где пак есть, либо явное снятие требования владельцем.

Известные имена файлов пака (по тексту задачи и отчётам — без байтов/строк, их снять на дедике):
loose — `Tinker.lua`, `pl_v2.lua`, `cooldown.lua`, `Bottle_Tracker.lua`, `courier_inv.lua`,
`fpsboost_s.lua`, `qLocalizer.lua`, `show_me_xp.lua`, `lane_pull*`, `stacker*`,
`courier_river_route_mvp*` + неназванные файлы Tinker-серии, Arc Warden, фарм/пулл/стак/курьер/варды
(всего 34); autobrain — `lib/ability_data.lua`, `lib/hero_data.lua`, `lib/item_data.lua`,
`lib/damage.lua`, `lib/geometry.lua`, `lib/dedup.lua`, `lib/channel_gate.lua`, `lib/order.lua`,
`lib/timing.lua`, `lib/threat_data.lua`, `lib/lane.lua`, `lib/march_sim.lua`, `lib/signal.lua`,
`tinker_auto_farm__*.lua`, `tools/run_tests.lua`, `README`, changelog; материалы разборов —
`script-pack-deep-dive.md`, `script-pack-reports/report-1..4-*.md`, `script_manager.lua`,
`catalog.json`; архивы — 2 × zip autobrain (master, 0.1.415), `scripts.rar`.

| Часть пака | Что должно быть в инвентаре | Статус |
|---|---|---|
| 34 loose-файла | имя, байты и строки каждого файла | Файлов нет в репозитории; брать из отчёта П/дедика |
| autobrain master + 0.1.415 | состав обоих zip и дельта версий | Zip нет в репозитории; проект считать один раз, дельта зафиксирована ниже |
| `scripts.rar` | состав после распаковки | Архива нет в репозитории; распаковать и включить на дедике |
| каталог script-manager | 241 скрипт / 508 файлов, успешно 240/241 | Дампа нет в репозитории; брать из отчёта К |

Как снять недостающее на дедике, где пак есть:

```sh
PACK_DIR=/path/to/owner-pack
find "$PACK_DIR" -maxdepth 2 -type f \( -name '*.lua' -o -name '*.txt' -o -name '*.zip' -o -name '*.rar' \) -print | sort
find "$PACK_DIR" -maxdepth 1 -type f \( -name '*.lua' -o -name '*.txt' \) -print0 | sort -z | xargs -0 wc -l -c
mkdir -p /tmp/sam67-pack/scripts-rar /tmp/sam67-pack/autobrain-master /tmp/sam67-pack/autobrain-0.1.415
unrar x "$PACK_DIR/scripts.rar" /tmp/sam67-pack/scripts-rar/
unzip -q "$PACK_DIR"/*autobrain*master*.zip -d /tmp/sam67-pack/autobrain-master
unzip -q "$PACK_DIR"/*autobrain*0.1.415*.zip -d /tmp/sam67-pack/autobrain-0.1.415
find /tmp/sam67-pack -type f -print0 | sort -z | xargs -0 wc -l -c
```

### Проверка наличия пака в репозитории и статус пофайлового инвентаря

Поиск по именам файлов пака в репозитории и в /tmp совпадений не дал: `Tinker.lua`, `pl_v2.lua`, `cooldown.lua`, `Bottle_Tracker.lua`, `courier_inv.lua`, `fpsboost_s.lua`, `qLocalizer.lua`, `show_me_xp.lua`, `script_manager.lua`, `script-pack-deep-dive.md`, `report-*.md`, `catalog.json`, `*autobrain*`, `*script*pack*`, владельческие `*.zip`/`scripts.rar`. Широкий проход по `**/*.zip`/`**/*.rar` владельческих архивов не показал (в выдаче посторонний `third_party/wrapper-master.zip`). Маркеры содержимого пака (`OnPrepareUnitOrders`, `version_marker`, `musicui`, `GetOrderQueue`) встречаются только в наших docs/TASK/плагинах — чужих Lua-файлов в репозитории нет. Размеры/строки по несуществующим здесь файлам не восстанавливаю: выдумывать улики нельзя.

| Часть пака | Что должно быть в инвентаре | Статус |
|---|---|---|
| 34 loose-файла | имя, байты и строки каждого файла | Файлов нет в репозитории; брать из отчёта П/дедика |
| autobrain master + 0.1.415 | состав обоих zip и дельта версий | Zip нет в репозитории; проект считать один раз, дельта зафиксирована ниже |
| `scripts.rar` | состав после распаковки | Архива нет в репозитории; распаковать и включить на дедике |
| каталог script-manager | 241 скрипт / 508 файлов, успешно 240/241 | Дампа нет в репозитории; брать из отчёта К |

Как снять недостающее на дедике, где пак есть:

```sh
PACK_DIR=/path/to/owner-pack
find "$PACK_DIR" -maxdepth 2 -type f \( -name '*.lua' -o -name '*.txt' -o -name '*.zip' -o -name '*.rar' \) -print | sort
find "$PACK_DIR" -maxdepth 1 -type f \( -name '*.lua' -o -name '*.txt' \) -print0 | sort -z | xargs -0 wc -l -c
mkdir -p /tmp/sam67-pack/scripts-rar /tmp/sam67-pack/autobrain-master /tmp/sam67-pack/autobrain-0.1.415
unrar x "$PACK_DIR/scripts.rar" /tmp/sam67-pack/scripts-rar/
unzip -q "$PACK_DIR"/*autobrain*master*.zip -d /tmp/sam67-pack/autobrain-master
unzip -q "$PACK_DIR"/*autobrain*0.1.415*.zip -d /tmp/sam67-pack/autobrain-0.1.415
find /tmp/sam67-pack -type f -print0 | sort -z | xargs -0 wc -l -c
```

### Autobrain master vs 0.1.415: один проект, расхождения версий (что автору пришлось чинить)

Дельта версий по changelog (400+ версий) и коду [Г1] — сама по себе улика цены боли:

- ручная математика ломалась и правилась: `damage.lua` — «v6.15.142 bug: post-armor physical
  damage was summed straight into a magic-resist-frame total» (мульти-инстанс урон);
  `dedup.lua` — редизайн после поломки внешних читателей состояния;
- диагностика нарастала третью changelog: death logging, «refusal census» для blink, офлайн-реконструкция
  поездок по логам и волновому клоку — автор чинил слепоту платформы логами;
- `lib/order.lua` — зеркало очереди ордеров с TTL 2.5 с («`Humanizer.GetOrderQueue()` does NOT expose
  the identifier field»), слой `"def"` с `execute_fast=true` («Layer 2 must beat the humanizer»);
- рантайм-лимиты уродовали код между версиями: README — «200 local slots in the main chunk —
  the tightest constraint», общие `scripts/lib` разных пакетов перезаписывают друг друга,
  stale-library tripwire «silently unable to print since it was added», версионирование — копии файлов.

## §1. Боли (одна запись = одна боль)

### П1. Рукописные копии статических данных игры внутри скриптов [НЕТ-ДАННЫХ]
API не отдаёт статические данные (кулдауны/мана/каст-поинт/спешлы по уровням, базовые статы
героев, таланты, фасетки) типизированно — авторы держат приватную копию KV игры литералами.
**Доказательства:** `Tinker.lua` [файл целиком] — 31 696 строк, из них 422 таблицы абилок
и 399 записей героев [П]; autobrain [файлы целиком]: `lib/ability_data.lua` 592 КБ,
`lib/hero_data.lua` 133 КБ, `lib/item_data.lua` 161 КБ [П]; пакет `self_play_bot` везёт
`self_play/data/abilities.json`, `heroes.json`, `items.json`, `guides.json`, а `draft_helper`
тянет данные драфта с HTTP в рантайме [Г2-разбор №3 §§9, 11]. **Счётчик:** объём таблиц —
`rg -c '^\s*(cooldown|mana|cast_point)' --glob '*.lua'` + `wc -c lib/*_data.lua`; копия
в loose-паке — тысячи строк на скрипт [по отчёту].
**Цена:** копия гниёт каждый патч молча (неверный кулдаун/мана → сорванные комбо и фарм-ротации);
автор платит сотнями килобайт и ручной синхронизацией с KV. **Антидот:** GameIR + кодоген до
конца — спешлы и статы как типизированные данные с доступом по `AbilityId`/`HeroId`/`ItemId`
(SAM-62); строковые доменные вызовы запретить гейтом (SAM-66).

### П2. Stringly-адресация способностей, предметов, модификаторов [НЕТ-ТИПОВ]
Сущности именуются строками в коде вместо ID. **Доказательства:** 95+ строковых лукапов
абилок/предметов/модификаторов [П]; литералы имён предметов сотнями: `"item_blink"` ×108,
`"item_cyclone"` ×64, `"item_black_king_bar"` ×63 [П]; уникальных
строковых имён предметов по полному корпусу — 497 [К]; литералов `"modifier_..."` — 2 083,
уникальных 742 [О1]; `Modifier.GetName` со сравнением строкой — 159 мест [О1]; строковые имена
предметов в таблице исключений — `control_ally.lua:9496` (`DamageTypeOverride`: все 5 уровней
Dagon, Ethereal Blade); строковое сравнение модификатора — `dynamic_island_dota.lua:6148`
(`mn == "modifier_item_aegis"`).
**Счётчик:** `rg -o '"item_[a-z_]+"' --glob '*.lua' | sort | uniq -c` (имена),
`rg -c '"modifier_' --glob '*.lua'` (модификаторы), `rg -c 'GetAbility\(|GetItem\('` (лукапы).
**Цена:** опечатка в строке = молча несуществующая способность на проде; переименование в патче
ломает все скрипты разом; рефакторинг невозможен. **Антидот:** compile-time FNV-1a
enum-идентификаторы `AbilityId`/`ItemId`/`BuffId`/`HeroId` — уже инвариант AGENTS.md §2 и
сгенерированные `abilities.gen.hpp`/`items*.gen.hpp`/`buffs.gen.hpp`; добить запретом строковых
доменных вызовов в CI-гейте (SAM-66).

### П3. Спешлы читаются строковыми ключами с ручной агрегацией [НЕТ-ДАННЫХ / НЕТ-ТИПОВ]
Типа и агрегации спешла в API нет — авторы перебирают строковые ключи и сами решают, как
схлопывать значения по уровням. **Доказательства:** `control_ally.lua` — `rawDamage` сначала
пробует `Ability.GetDamage`, при нуле перебирает `"damage"`, `"base_damage"`, `"main_damage"`,
`"finger_damage"`, `"laguna_damage"`, `"max_damage"` — тот же KillSteal-блок (`control_ally.lua:9460…`,
`rawDamage` идёт дальше по файлу после `KillStealDeny`) [О2]; таблица `SPELL_DMG` в
`incoming_damage_hud.lua` [файл целиком] — 510 записей вида
`zuus_thundergods_wrath = {t=2, avg=false, "damage"}`
(какой ключ читать и как агрегировать) [О2]; ещё 13+ файлов со своими таблицами спешл-ключей
(`mana_void_killer`, `kotl_illuminate_pro`, `terrorblade_sunder_dagon`, `snapfire_cookie_landing`…)
[О2]. **Счётчик:** строковый `GetLevelSpecialValueFor`/`GetSpecialValue` — 258 вызовов [О2]
(`rg -c 'GetLevelSpecialValueFor|GetSpecialValue'`); `Ability.GetDamage` — всего 88 вызовов [О2].
**Цена:** новый герой/реворк = ручная правка N таблиц; неверный ключ = занижение урона и проигранные
килл-стилы. **Антидот:** кодоген спешлов: имя + тип + агрегация из KV, прямой доступ по полю
(SAM-62).

### П4. `Ability.GetDamage` / `GetDamageType` недостоверны — авторы перекрывают их deny-листами [НЕТ-ДАННЫХ]
Платформенные геттеры урона врут на DoT/ченнелах и части предметов — авторы ведут списки
исключений руками. **Доказательства:** `control_ally.lua:9460` — «Damage-over-time / channelled
abilities whose Ability.GetDamage does not represent a single reliable burst» + `KillStealDeny`
из 15 абилок (Maledict, Poison Nova, Life Drain…) [О2]; `control_ally.lua:9496` —
«Damage type for items whose Ability.GetDamageType does not report reliably» + `DamageTypeOverride`
(все 5 уровней Dagon, Ethereal Blade) [О2]; один KillSteal-блок — ~250 строк поверх 10 409 строк
файла [О2]. **Счётчик:** методика та же, что в П3 (88 vs 258). **Цена:** килл-стил либо добивает
своих по DoT, либо пропускает фраги; каждый патч требует ручной перепроверки списков.
**Антидот:** урон и тип урона — данные IR с типом и единицами; DoT/channelled — атрибут в IR,
а не ручной deny-лист (SAM-62); оценка урона — платформенный сервис (ДЫРА Д1, §2).

### П5. Единицы измерения API неясны — нормировка «если > 1, поделить на 100» [НЕТ-ТИПОВ]
Авторы не знают, в чём API отдаёт магрез/усиление, и угадывают нормировкой. **Доказательства:**
`incoming_damage_hud.lua:1255` `myMultipliers()`: магрез `if mr > 1 then mr = mr / 100 end;
mag = 1 - mr` [О2]; spell amp — 4 диалекта: `amp > 1 ? amp/100 : amp` с clamp [0,1]
(`control_ally` `spellAmp()`), тот же тернарник инлайн (`Tinker.lua:1806`), безусловно `/100` с
`clamp(1 + amp/100, 0, 1)` — clamp сверху в 1 означает, что усиление никогда не увеличивает урон
(похоже на баг, `invoker_ss.lua:5890`), вообще без API — ручной слайдер меню
(`dota1x6_pack.lua:29858`) [О2]; формула брони — 5 диалектов, один неверный
(`1 - a/(a + 20)` с комментарием «редакшн +-», `pl_v2.lua:955`), один с инвертированной семантикой
(reduction вместо множителя, `meepo_v2.lua:3192`), обратный вывод с пирсингом и фолбэк-ветка
«если множитель сошёл с ума (вне (0,2])» (`incoming_damage_hud.lua:1241,1259`), канон
`1 - (0.06·a)/(1 + 0.06·|a|)` (`tinker_auto_farm__lane.lua:717`, `beastmaster_razorbacks.lua:1108,1289`,
`Tinker.lua:10924`) [О2]. **Счётчик:** `rg -c '> 1 then.*/ 100|/100'` + ручной разбор диалектов
(таблица — О2 §«Формулы» [по отчёту]). **Цена:** баги нормировки напрямую меняют урон в обе стороны;
два скрипта считают один Ethereal Blade по-разному (сумма атрибутов vs primary×multiplier) —
кто-то врёт [О2]. **Антидот:** сильные типы единиц в API (`Percent01` vs процент — разные типы,
смешать нельзя); единая математика митигации в `CNPC::ApplyDamage` (существует —
`sdk/include/dota/damage.hpp`), запретить ручные формулы гейтом (SAM-66).

### П6. Модификаторы — строки; таксономии и длительности — руками [НЕТ-ДАННЫХ / НЕТ-ТИПОВ]
**Доказательства:** 2 083 литерала `"modifier_..."`, 742 уникальных [О1]; строковое сравнение
модификатора в коде — `dynamic_island_dota.lua:6148` (`mn == "modifier_item_aegis"`, ветка
«holder is in fog»); строковые имена в таблице исключений — `control_ally.lua:9496`
(`DamageTypeOverride`); пакет Tinker — отдельная `threat_data` [файл целиком] на 4 176 строк:
рукописная таксономия угроз (severity, чем снимается), наполовину выводимая из данных игры
[Г1]; списки «неубиваемых» — ручные таблицы строк
(`control_ally.lua` `UNKILLABLE_MODIFIERS`: Shallow Grave, False Promise, Borrowed Time, Aegis…)
[О2]; длительности и момент снятия — из собственных сторов, остаток — через
`pcall(NPC.GetModifierProperty, …)` (`invoker_ss.lua`: `tornadoStatusFactor`,
`objectiveSunDamage` с суммой `MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE(+_UNIQUE)` и делением
урона на число целей `sunSplitCount`) [О2]. **Счётчик:** `rg -o '"modifier_[a-z_0-9]+"' | sort -u`
(742 [О1]); `rg -c 'GetModifierProperty'` — все вызовы обернуть бы в типизированные аксессоры.
**Цена:** каждый новый модификатор патча — ручная запись в таксономию; строковое сравнение вместо
типа — класс опечаточных багов. **Антидот:** типизированные ID модификаторов из кодогена +
генерируемые атрибуты (dispellable, pierces, delivery) данными (SAM-62); остаточные длительности —
из observation-сервиса (ДЫРА Д2); проценты — типом, без pcall-обёрток.

### П7. Асинхронности нет — комбо и ротации пишутся polling-стейтмашинами [НЕТ-ASYNC]
Комбо и фарм-ротации = ручные таймеры и флаги состояния на каждый тик. **Доказательства:**
279 вхождений `os.clock`/`GetGameTime()`-поллинга и 41 определение `OnUpdate` в loose-паке,
42 магических числа задержек [П]; по полному корпусу: поллинг времени — 1 196 [К], `OnUpdate` —
313 файлов [О1; в отчёте — «скриптов», при 241 скрипте каталога читать как файлов]; секвенция
Invoker как стейтмашина — `invoker_beta.lua:2994-3001` (`invokeSequence{recipe, step=1, nextAt,
castIssued=false, confirmDeadline}`) и `:3010-3060` (`updateInvokeSequence`: шаг орба каждые
`cfg.invokeOrbInterval`, подтверждение до `confirmDeadline`, иначе «confirmation timed out») [Г2];
спам-машина блинка с двумя интервалами — `aegis_blinkout_cone.lua:17-21`
(`PRE_RESPAWN_SPAM_INTERVAL = 0.10`, `ALIVE_SPAM_RETRY_INTERVAL = 0.20`) [Г2].
Не дубль П20: здесь — секвенции/комбо как стейтмашины (нет async), там — ритм доставки и троттлинг
подписок. **Счётчик:** `rg -c 'os\.clock|GetGameTime'` (279 loose / 1 196 full [по отчётам]);
`rg -c '^\s*(function )?(.*:)?OnUpdate'` (41 / 313); `rg -c 'nextUpdate|updateDelay'`.
**Цена:** каждое комбо — конечный автомат с дрейфом таймингов; лаги кадра срывают ротацию;
читать и чинить такое нельзя — только переписывать. **Антидот:** честный async поверх нативного
`co_await` над `fn::Option`/`fn::Result` без исключений (инвариант AGENTS.md §5, задел —
`sdk/include/dota/async.hpp`, `fn/task.hpp`, `fn/sleeper.hpp`): последовательность комбо как
корутина с таймерами платформы; довести до ума в SAM-58/59.

### П8. Каст не возвращает результат — подтверждение собирают из 5 косвенных сигналов [НЕТ-СОБЫТИЙ]
Методы каста возвращают nil («успех» = ордер принят); действительно ли спелл ушёл, авторы
вычисляют сами. **Доказательства:** `techies_brain.lua:915` — «cast methods return nil; successful
invocation means order submitted. Cooldown verification below decides whether it actually fired»
[Г2]; pending-cast реестры — 8 файлов, минимум 3 независимые реализации [Г2]; сигналы
подтверждения: кулдаун, заряды, `SecondsSinceLastUse`, `GetCastStartTime`, `IsInAbilityPhase` [Г2]; машина подтверждения с откатом резерваций при провале — `control_ally.lua:8621` (`Combat.confirmPendingCast`, пять сигналов сразу); «No cast confirmation for X; trying another cover» — `anti_rubick.lua:1040` [Г2].
**Счётчик:** `rg -l 'SecondsSinceLastUse|GetCastStartTime|IsInAbilityPhase'` (pending-реестры — 8
[по отчёту]); `rg -c 'GetCastPoint'` — 222 [Г2] (время доставки каста turn+castpoint тоже руками).
**Цена:** двойные касты / проглоченные касты; каждый автор пишет свой трекер подтверждений.
**Антидот:** результат каста как тип (`fn::Result` с причиной отказа) + событие подтверждения;
история решений — decision-trace (ДЫРА Д4, §2). Частично — SAM-58/59 (async-ордера).

### П9. Собственная очередь ордеров непрозрачна — скрипт пишет зеркало с TTL [НЕТ-НАБЛЮДАЕМОСТИ]
**Доказательства:** autobrain `lib/order.lua:11-12`: «Duplicate detection:
`Humanizer.GetOrderQueue()` does NOT expose the identifier field, so we mirror our own pending
registry keyed by id with a 2.5s TTL» [Г2]; `:26` — `PENDING_TTL = 2.5`, `:244` — запись
`expires = t + PENDING_TTL`, `:255-270` — frame-GC протухших записей каждый кадр [Г2]; `:227-231` —
«execute_fast forced true for layer=="def"», в шапке файла: «Layer 2 must beat the humanizer» —
скрипт вынужден обгонять платформенный humanizer [Г2]; `pcall(Humanizer.IsSafeToCastOrder)` —
не доверяют даже гейту безопасности каста (`backwards_cast.lua:260`) [Г2]. **Счётчик:**
`rg -c 'GetOrderQueue|pending.*registry|execute_fast'` (`execute_fast` — 22 вхождения / 8 файлов,
весь `Humanizer.*` — 70 / 23 файла [Г2]); дедуп по кадрам — отдельный `lib/dedup.lua`
с редизайном после поломки внешних читателей [Г1]. **Цена:** гонка скрипта с собственным
humanizer платформы; зеркало с TTL врёт при лаге. **Антидот:** OrderTag-тип + полная интроспекция
своей очереди ордеров + humanizer как настраиваемая политика слоя Orders с приоритетами,
а не соперник (SAM-58/59; инвариант: честный механизм low-слоя, не сахар); видимость решений
очереди — в decision-trace (ДЫРА Д4, §2).

### П10. Арбитраж чужих ордеров — массовый сценарий без платформенного примитива [НЕТ-СОБЫТИЙ]
79 из 241 скриптов перехватывают `OnPrepareUnitOrders` [К] — интроспекция и вето ордеров нужны
экосистеме как база, а не ниша. **Доказательства:** `control_ally.lua:3281` — «the identifier is
never delivered to any OnPrepareUnitOrders handler; its value is irrelevant»: автор возвращает
константу вместо идентификатора [Г2]; свои/чужые ордера различаются флагами `issuingOrder`
и гвардами по времени [Г2]; паттерн «ручной ордер игрока → пауза автоматики» — 14 файлов [Г2];
резервации целей — 4 параллельные системы в одном `control_ally` (`disableReservations`,
`linkensReservations`, `positionReservations`, `supportReservations` — запись
`reserveUntil = now + castPoint + 0.30`, `control_ally.lua:10324-10328`) [Г2]; мультиплексор
арбитража пака — `dota1x6_pack.lua:2427-2432` (у каждого модуля свой `OnPrepareUnitOrders`
с `A.orderLocked(data)` и `return false` как вето) [Г2]; различение ручного ордера игрока —
`invoker_beta.lua:8413-8440` (флаг `state.issuingOrder`, гвард `orderGuardUntil`,
`abortPlan("Manual ability order took priority.")`) [Г2]; фильтр чужого в обработчике —
`control_ally.lua:10278-10330` («не наш герой / не каст-ордер / не дизейбл» по трём косвенным
признакам) [Г2]; троттлинг переиздания ордеров — у каждого свой [Г2]. **Счётчик:**
`rg -l 'OnPrepareUnitOrders'` — 79/241 [К];
`rg -l 'issuingOrder'`; `rg -c 'player.*order.*pause|manual.*order'` (14 [по отчёту]).
**Цена:** скрипты дерутся за героя: двойные ордера, срыв ручного управления, спам переизданий.
**Антидот:** происхождение ордера как данные события (кто издал: игрок/скрипт/какой), интроспекция
и вето через типизированный контекст (`InterceptContext` уже есть в `sdk/include/dota/services.hpp` —
довести до ордеров); троттлинг переизданий и резервации целей — примитивы платформы (SAM-58/59
или ДЫРА, решить в S2).

### П11. Годность каста компонуется конъюнкцией 5+ проверок — готовые предикаты врут [НЕТ-ТИПОВ]
**Доказательства:** autobrain `lib/order.lua:190-198` — «Ability.IsReady returns true for
UNLEARNED abilities (no CD gate)… the pending registry still records it, blocking re-issue for
2.5s. Same gotcha that bit Sniper v6.2», после чего ручная проверка
`Ability.GetLevel(ability) <= 0` [Г2]; годность конъюнкцией двух механизмов —
`control_ally.lua:3270-3272` (`cooldownRemaining(ability) <= 0.03 and
Ability.IsCastable(ability, mana)`); шаги 3 и 5 `Order.Issue` — ручные проверки alive/dormant
издателя, alive цели, наличия позиции/абилки по типу ордера (таблицы `NEEDS_TARGET` /
`NEEDS_ABILITY` автор ведёт сам) [Г2]. **Счётчик:** `IsCastable` — 259 вхождений / 90 файлов,
`IsSilenced` — 88, `IsStunned` — 175 / 98 файлов [Г2] (`rg -c 'IsCastable|IsSilenced|IsStunned'`);
`GetCooldown` — 311 / 99 файлов [Г2]. **Цена:** каст в сайленс/без маны = потерянный кулдаун
и смерть; краевые случаи расползаются по копипасте. **Антидот:** один честный предикат годности
с типизированной причиной неготовности (`CastCheck -> Result<Ok, CastError>`, `fn::Result`-стиль,
без исключений) + запрет ручных конъюнкций гейтом (SAM-66); если SAM-58/59 его не закроет —
ДЫРА Д7, решить в S2.

### П12. Время доставки каста (turn + cast point) считает каждый сам [НЕТ-БИБЛИОТЕКИ]
**Доказательства:** `GetCastPoint` — 222 вызова по корпусу [Г2]; разворот к цели — своя угловая
математика через acos (`self_play_bot__last_hit.lua` `timing()`: attack point / attack speed +
разворот + `NetChannel.GetAvgLatency` + flight) [О2]; `ArcWardenWavePusher.lua` — прямое
attack point + `dist/speed` без итераций [О2] (два диалекта одного вычисления); композиция
«когда каст реально произойдёт» с магическим запасом — `control_ally.lua:10325`
(`reserveUntil = now + castPoint + 0.30`) [Г2]; экстраполяция HP цели на момент прилёта —
`ArcWardenWavePusher.lua:2315` (`predicted_hp = current_hp - projectile_damage - dps *
(total_time + lead)`) [О1].
**Счётчик:** `rg -c 'GetCastPoint'` — 222 [Г2]; `rg -c 'GetAvgLatency|TurnTime|turn.*time'`.
**Цена:** предикт мажет на величину разворота; ласт-хит и комбо рассыпаются по пингу.
**Антидот:** время доставки — функция sim-слоя платформы на снапшоте (ДЫРА Д1); latency — вход
симуляции, а не слагаемое в каждом скрипте.

### П13. Last-seen ведёт каждый скрипт: «последняя виденная» картина мира — руками [НЕТ-ДАННЫХ]
API отдаёт только мгновенное чтение — историю видимости авторы хранят сами.
**Доказательства:** `Entity.IsDormant` — 529 вхождений в 199 файлах [О1] (в loose-версии счёта —
149 [Г1]); `Hero.GetLastMaphackPos` — 34 [О1]; самодельные `last_seen`/`LastVisible` — 92 вхождения
в 20 файлах [О1]; целый `fog_of_war_predictor.lua` (1 486 строк) — самодельный движок предсказания
позиций в тумане: `state.lastSignalTime` (:250), `ApplySignalReanchor`, `BuildRouteToEndpoint` [О1].
**Счётчик:** `rg -c 'IsDormant'` (529/199); `rg -c 'GetLastMaphackPos|GetLastVisibleTime'`;
`rg -li 'last_seen|LastVisible'`. **Цена:** почти каждый второй скрипт корпуса держит свой стор
видимости; предсказания расходятся, код дублируется сотнями строк. **Антидот:** платформенный
last-seen трекер: сущность → последняя известная позиция, время, источник (видение/dormant-событие/
партикл), возраст данных — типом, а не ручными таблицами и не «maphack»-именами (ДЫРА Д2, §2).

### П14. Кулдауны врагов — observation-store с экстраполяцией в тумане [НЕТ-ДАННЫХ]
**Доказательства:** `enemy_cooldowns.lua:303` — `helpers.observe()` сохраняет
`{remaining, length, endsAt = now + remaining}`; `:386` — `helpers.prune()` чистит протухшее;
`:352` — обход «видимых врагов» по интервалу; тултип честно признаёт модель: «Continue the last
observed cooldown in fog. ~ marks an estimate; unseen casts and resets are unknown» [О1]; отдельный
470-строчный скрипт только под это + `cooldown.lua` в loose-паке [О1]. **Счётчик:** рукописных
таблиц кулдаунов по корпусу — 846 [К] (`rg -c 'endsAt|remaining.*length|observe.*cooldown'`).
**Цена:** каждый пишет свой стор с prune-циклами; сбросы/таланты в тумане не видны никому.
**Антидот:** сервис наблюдения кулдаунов платформы: последнее наблюдённое значение + момент +
уверенность/estimate-флаг для абилок и предметов всех юнитов (ДЫРА Д2).

### П15. Данные добываются скрейпингом Panorama-UI, когда API молчит [НЕТ-ДАННЫХ / маркер дыры]
**Доказательства:** `cooldown.lua:114` — `Panorama.GetByName("center_with_stats")`, цепочки
`FindChild("PortraitGroup")` **и fallback на опечатку самой игры** `FindChild("PortraitGruop")`
(:125); `:663` — поиск панелей абилок по формату `"Ability%d"`; собственный `panel_cache`
с интервалами пересканирования (:345) [О1]. 807 строк скрипта — почти целиком обход UI-дерева
ради состояния, которого нет в API. **Счётчик:** `rg -l 'Panorama\.|FindChild|GetByName'`.
**Цена:** ломается от любого рескина UI; каждый тик — обход дерева панелей.
**Антидот:** полное читаемое состояние через low-слой API (SAM-62 по данным; недостающее —
ДЫРА Д2). Правило реестра: **каждый UI-скрейпинг в чужом скрипте — маркер дыры API**, в S2 такие
места разбирать поименно. Гейт SAM-66: скрейпинг UI ради данных игрового состояния — запрещённая
практика рефов.

### П16. Игровые часы выводятся формулами и «догадками о фазе» [НЕТ-КОНСТАНТ-МИРА]
**Доказательства:** `tinker_auto_farm__lane.lua:1235` — «the WAVE_PHASE=17 guess partly compensated,
hiding it»; своя библиотека `Schedule.NextWaveArrival(now, period, phase, last_wave_t)` (:1238),
`NextOnGrid` дублируется по пакету Tinker [О1]; `tinker_auto_farm__Tinker.lua:586` —
`WAVE_PERIOD = 30`, `Lane.Schedule.NextWaveArrival` / `NextOnGrid` (:2435, :3167, :4373, :4601),
`Lane.InterceptETA` [О2]; `tinker_helper.lua:1052` — `NextNeutralCampRespawnTime`:
`(math.floor(now / 60) + 1) * 60 + 0.25` — формула респавна кемпов с магической поправкой 0.25,
вокруг — ручной стор `camp.farmed / camp.respawnAt` (:1058) [О1]; в autobrain это отдельный
`lane.lua` на ~1 500 строк [О2]. **Счётчик:** `rg -c 'WAVE_PERIOD|WAVE_PHASE|NextWaveArrival|respawnAt'`.
**Цена:** смена таймингов патчем молча ломает все фарм/стак-скрипты; константы расходятся между
скриптами. **Антидот:** игровые часы как данные платформы: расписание волн по линиям, сетка
респавна кемпов/рун, время до следующего события — именованные типизированные запросы
(ДЫРА Д3; задел в нашем SDK — `map_data.gen.hpp`/`map_data.hpp`, сегодня населены только вард-споты).

### П17. Рошан и Aegis собираются из трёх косвенных сигналов [НЕТ-СОБЫТИЙ]
**Доказательства:** `dynamic_island_dota.lua:6130` — `OnChatEvent` ловит `CHAT_MESSAGE_AEGIS` /
`AEGIS_STOLEN` и ищет героя перебором всех игроков по `data.playerid_1`; `:6148` —
`OnModifierDestroy` с проверкой `mn == "modifier_item_aegis"` и веткой «holder is in fog, timer
kept»; состояние — ручные поля `GameTracker.Roshan.AegisExpiryTime / AegisHolder` [О1];
отдельный `self_play_bot__roshan.lua` ведёт свои семплы урона и окна контакта [О1].
**Счётчик:** «roshan» — 709 вхождений в 61 файле, «aegis» — 25 файлов [О1]
(`rg -li roshan | wc -l`; `rg -c 'AEGIS|AegisExpiryTime'`). **Цена:** таймер в тумане — гадание;
три канала легко расходятся. **Антидот:** объектные таймеры как данные и события: статус Рошана
(жив/окно респавна min–max), носитель Aegis и момент истечения — типизированное состояние +
типизированные события (ДЫРА Д3).

### П18. Пейлоады событий — недокументированные поля и магические числа [НЕТ-СОБЫТИЙ]
**Доказательства:** `achievements.lua:2716` — «BUYBACK — playerid_1 выкупившийся (проверено
в рейтинге)»: семантика поля установлена эмпирически [О1]; `:1296` — скрипт сам строит обратную
карту имён enum (`CHAT_NAMES[value] = name:gsub(...)`); `:1557` — байбэк достаётся как
`tonumber(td.last_buyback_time)` из непрозрачной team-data; данные лобби парсятся регуляркой
по JSON-строке `json:match('"field"%s*:%s*"?([%w_]+)"?')` [О1]; `ai_chat_responder.lua:457` —
магическое `channel_type 12 = team chat` комментарием [О1]. Событийных подписок мало (GameEvents —
4 файла) именно потому, что пейлоады непрозрачны: все вместо событий поллят состояние [О1].
**Счётчик:** `rg -c 'playerid_1|channel_type|CHAT_MESSAGE_'`; `rg -l 'GameEvents'`.
**Цена:** реверс-инжиниринг вместо документации; смена формата = молчаливая ложь.
**Антидот:** типизированные события с документированными структурами пейлоада (кто/кого/чем/когда —
полями типов, не `playerid_1`), включая чат (enum канала, флаг «своё сообщение»); сгенерированные
`game_events.gen.hpp` / `game_event_payloads.gen.hpp` уже есть — добить покрытием и гейтом (SAM-66).

### П19. Проджектайлы: сырые колбэки есть, трекера нет — жизненный цикл ведут сами [НЕТ-ДАННЫХ]
**Доказательства:** «projectile» — 1 179 вхождений в 79 файлах; `OnProjectile` — 27 подписок,
`OnLinearProjectileCreate` — 25: момент создания дают, а где снаряд сейчас / долетел ли / по кому —
каждый ведёт сам [О1]; обработчики проджектайлов в `tinker_auto_farm__damage.lua` — заглушки:
«OnProjectile — speculative incoming-damage entries… v1 stub» [О2]; self_play last-hit строит реестр
событий из 5 колбэков анимаций (`animation/projectile/animationEnd/ordered/hurt`) на один учёт удара
[О2]; ArcWarden в `OnProjectile` берёт `data.moveSpeed or NPC.GetAttackProjectileSpeed(source)
or 900` — скорость угадывается с захардкоженным фолбэком 900 [О2]; `ArcWardenWavePusher.lua:2315` —
`predicted_hp = current_hp - projectile_damage - dps * (total_time + lead)` [О1].
**Счётчик:** `rg -c 'OnProjectile|OnLinearProjectileCreate'` (27/25 [О1]); `rg -li projectile`
(79 файлов, из них 33 работают с Projectile напрямую [О2]); `rg -c 'or 900'`. **Цена:** атрибуции урона нет — учёт строится по анимациям;
предсказание HP на момент прилёта мажет. **Антидот:** трекер проджектайлов платформы: реестр
летящих (источник, цель, скорость, ETA, точка перехвата) как запрашиваемое состояние + событие
«долёт/промах» (ДЫРА Д1/D2 стык; задел — `trackers::ActiveParticles*` в `umbrella_parity.hpp`,
проджектайлов там нет — зафиксировать в S2).

### П20. Polling вместо событий + ручной троттлинг: платформа не даёт ритма [НЕТ-СОБЫТИЙ]
**Доказательства:** `OnUpdate` — 313 файлов поллят всё каждый кадр [О1; в отчёте — «скриптов»,
при 241 скрипте каталога читать как файлов]; поверх — ручные заслонки:
`dynamic_island_dota.lua:5412` — `if now - GameTracker.LastScanTime < 0.1 then return end` внутри
собственного `ProcessGameEvents`; `enemy_cooldowns.lua` — свои `observationInterval`/`handleInterval`;
гейт переиздания ордера — `anti_rubick.lua:32` (`RETRY_INTERVAL = 0.1, RETRY_WINDOW = 2.0`)
и `:1045` (`now - lastOrderTime < RETRY_INTERVAL`) [Г2]; условие переиздания руками —
`arc_warden_blocker.lua:1058` («не чаще 0.08с ИЛИ если цель сдвинулась > 50 юнитов») [Г2];
паттерны `nextUpdate`/`updateDelay` — в десятках файлов [О1]. «Событийная» модель сводится к ручному
циклу с ручным троттлингом. Не дубль П7: здесь — ритм доставки/троттлинг подписок и переизданий
(политика платформы), там — секвенции как стейтмашины. **Счётчик:** см. П7 +
`rg -c 'LastScanTime|observationInterval|handleInterval'`; полей-троттлеров `next_order_time` —
73, `next_allowed_time` — 13 [Г2].
**Цена:** либо жрёт кадр, либо пропускает события; троттлинг наугад. **Антидот:** подписки с политикой
доставки и встроенным троттлингом (интервал/коалесценция — параметры подписки) + change-события на
состояние вместо покадрового пересканирования мира (SAM-58/59; RAII-отписка уже инвариант
AGENTS.md §3 — опереться на неё).

### П21. Детект действий в тумане — через партиклы, с ручной дедупликацией каналов [НЕТ-СОБЫТИЙ]
**Доказательства:** `ai_chat_responder.lua:746` — «Primary smoke detection: the smoke_of_deceit
particle replicates to every client regardless of vision… Works in fog where OnModifierCreate can't
reach»; рядом второй путь через `OnModifierCreate` (:714) и ручной дедуп `SMOKE_DEDUPE_WINDOW = 8` +
`lastSmokeWarnAt` (:700–710): один факт приходит двумя каналами [О1]; там же `:45` — кольцевой буфер
собственных ответов `recentSelfReplies` на 8: скрипт сам отличает эхо своих сообщений в чате [О1].
Паттерн «партикл = прокси события» — `OnParticleCreate` в 51 скрипте [О1].
**Счётчик:** `rg -l 'OnParticleCreate'` (51 [О1]); `rg -c 'DEDUPE_WINDOW|lastSmokeWarnAt'`.
**Цена:** пропущенный/задвоенный варнинг; окно дедупа — магическая константа.
**Антидот:** типизированные реплицируемые сигналы как события платформы (использование
Smoke/предметов вне видения — событие с источником и уверенностью), дедупликация каналов —
на платформе, а не окнами-константами (ДЫРА Д2/Д4 стык).

### П22. Курьер, байбэк и респауны — ручные стейт-машины и чтение «сырых» полей [НЕТ-ДАННЫХ]
**Доказательства:** `courier_build_route.lua:96` — ручная таблица состояния
`{is_run, player, courier, route, route_index, next_order_time}` с поллингом
`GlobalVars.GetCurTime()` (:137): весь жизненный цикл доставки ведёт скрипт [О1]; «courier» —
816 вхождений по корпусу [О1]; респаун — 329 вхождений в 42 файлах при всего 18 использованиях
готового `GetRespawnTime` [О1]; байбэк — 126 вхождений в 15 файлах, статус — из непрозрачных
полей team-data (см. П18) [О1]. **Счётчик:** `rg -li courier` (816 [О1]);
`rg -c 'GetRespawnTime'` (18) vs `rg -li respawn` (329/42); `rg -li buyback` (126/15).
**Цена:** доставка/байбэк-тайминги врут; каждый пишет свой `next_order_time`.
**Антидот:** таймлайн игроков и курьера как данные: момент респауна, статус/кулдаун байбэка,
состояние курьера (жив, маршрут, что везёт, ETA) — типизированные запросы и события изменения
(ДЫРА Д2/Д3 стык).

### П23. Хардкод мировых координат: кемпы, маршруты, пуллы — литералами `Vector(` [НЕТ-КОНСТАНТ-МИРА]
Именованных констант мира (кемпы, руны, ворота, фонтаны как данные) API не даёт.
**Доказательства:** 237 литералов `Vector(x, …)` в loose-паке — позиции кемпов, маршруты курьера
(`courier_river_route_mvp`), пуллы (`lane_pull`), стаки (`stacker`) [П]; ещё 398 сверх loose-пака
по каталогу [К]; 1 665 конструирований `Vector(` по полному корпусу [О2]. Имена скриптов-носителей —
из отчёта П, пофайловые строки `Vector(` снять на дедике (`rg -n 'Vector\s*\('`, файлы пака
отсутствуют в воркспейсе — §0).
**Счётчик:** `rg -c 'Vector\s*\('` (237 loose [П] / 1 665 full [О2]).
**Цена:** смена карты = ручной перебор сотен литералов; координаты без имён нельзя проверить.
**Антидот:** именованные константы мира как данные кодогена (кемпы/руны/пулл-споты/варды —
таблицы + `Nearest*`); задел — `sdk/include/dota/map_data.hpp` + `map_data.gen.hpp` (сегодня
населены только вард-споты из `ward_locations.txt`, остальное — честные nullptr: добить в SAM-62,
координаты из VPK, никакого хардкода).

### П24. Игровая математика пишется руками и копипастится с расхождениями [НЕТ-БИБЛИОТЕКИ]
Формулы — в каждом скрипте свои, варианты противоречат друг другу (полная таблица — О2 §«Формулы»).
**Доказательства:** броня — 5 диалектов (канон / инвертированная reduction / неверная `1-a/(a+20)`
/ обратный вывод с пирсингом / фолбэк-ветка), минимум в 3 скриптах loose-пака [П, О2];
spell amp — 4 диалекта, один с багом (П5); Ethereal Blade — 2 противоречащие формулы (П5);
проверка «убьёт ли» — 4 диалекта (`floor(min×mult)`-полоса; `removed >= hp + extra_hp`;
`damage >= effectiveHealth × LETHAL_MARGIN`; `predicted_hp <= my_damage` с экстраполяцией DPS)
[О2]; время полёта снаряда — 2 диалекта (итеративный перехват с 3 итерациями и вычетом hull radius
vs прямое `attack point + dist/speed`) [О2]; `invoker_ss.lua` — `tornadoStatusFactor` со статус-резистом
по своей формуле, `clamp((1-r/100)×(1-s/100), 0.05, 1)` [О2].
**Счётчик:** `rg -c '0\.06'` (броня); `rg -c 'LETHAL_MARGIN|diesTo|effectiveHealth'`; диалекты —
ручной разбор, таблица О2 [по отчёту]. **Цена:** неверная формула = неверные решения в каждом бою;
расхождения между скриптами неустранимы копипастой. **Антидот:** одна math-библиотека платформы
с тестами (distance/intercept/ETA/митигация) + запрет ручных формул гейтом (SAM-66); оценка урона —
сервис (ДЫРА Д1). Задел — `damage.hpp` (фасады без новых формул), `Spatial::BestCircleAoE*`
в `services.hpp`.

### П25. Истории урона в API нет — damage feed строят сами, двумя путями сразу [НЕТ-ДАННЫХ]
**Доказательства:** `tinker_auto_farm__damage.lua` [файл целиком] — 345 строк: кольцевые буферы на 64 записи/сущность,
GC, дедуп по кадрам и **два источника**: typed `OnEntityHurt` + fallback-поллинг
`Hero.GetLastHurtTime`/`GetHurtAmount` — с комментарием «The two bases may not match, so keep them
separate» [О2]; там же `Damage.Kills`/`MitigatedToRawHP` с покадровой историей бага [О2].
**Счётчик:** `rg -c 'OnEntityHurt|GetLastHurtTime|GetHurtAmount'`.
**Цена:** два пути с разными временными базами; мульти-инстанс урон (Assassinate = магический +
физический инстансы) платформа не считает — автор считает сам, с багами (v6.15.142 [Г1]).
**Антидот:** платформенный damage-history сервис (окно недавнего урона по сущности/источнику как
сервис хоста) + оценка урона по инстансам с типом на инстанс (ДЫРА Д1).

### П26. Last-hit предикт — целая подсистема, которую каждый серьёзный автор пишет заново [НЕТ-БИБЛИОТЕКИ]
**Доказательства:** `self_play_bot__last_hit.lua` — 713 строк: `flight()` (время полёта с 3 итерациями
уточнения по движущейся цели и радиусом корпуса); `timing()` (attack point / attack speed + разворот
через acos + `NetChannel.GetAvgLatency` + flight); `damage()` (полоса min/max × armor mult, бонус
Quelling из своего каталога предметов, `creep_piercing` ×1.5/×0.5, эмпирически выученные профили
`samples >= 3` → scale ±4%); `ledger()` (проекция циклов атак на 3 удара); `contest()` (окна
денайа врага) [О2]. Второй независимый вариант — `ArcWardenWavePusher.lua:2310`
(`predicted_hp = hp − projectile_damage − dps × (total_time + lead)`, DPS трекается своим
`UpdateCreepDPS` :1489, `lead` — ручной слайдер, default 40 мс) [О2]; волновой клок и геометрия
лейна — отдельная наука (`WAVE_PERIOD`, `InterceptETA`, `lane.lua` ~1 500 строк; см. П16).
**Счётчик:** `rg -l 'predicted_hp|UpdateCreepDPS|ledger|contest.*deny'`; объём — 713 строк одного
модуля + второй вариант целиком [О2]. **Цена:** тысячи строк на скрипт ради базовой механики;
два автора — два разных предикта, оба приблизительные. **Антидот:** sim-слой платформы: проекция
циклов атак/снарядов и last-hit solver на снапшоте — платформа считает «кто и когда ударит и
сколько снимет», автор задаёт только политику (ДЫРА Д1; подтверждает приоритет SAM-41/MockWorld [Г1]).

### П27. «Эффективное HP» каждый считает со своими поправками и страховочными множителями [НЕТ-БИБЛИОТЕКИ]
**Доказательства:** барьеры учитывают руками минимум в трёх местах:
`tinker_auto_farm__target.lua:234` (`NPC.GetBarriers` → physical/magic/all по отдельности),
`mana_void_killer.lua:226` (`effectiveHealth()`), `dota1x6_pack.lua:29902` (`A.barriers()`) [О2];
сверху — страховочные множители: `mana_void_killer.lua:33` — «Require slightly more than the raw
pool: regen and damage ticks can otherwise…», `LETHAL_MARGIN` в `diesTo` (:258) [О2];
`invoker_ss.lua` — `clamp` снизу 0.05 в `tornadoStatusFactor` [О2].
**Счётчик:** `rg -c 'GetBarriers|effectiveHealth|LETHAL_MARGIN'`.
**Цена:** порог «убьёт ли» у каждого свой; запасы прячут неточность модели вместо её исправления.
**Антидот:** платформенный `EffectiveHealth` (HP + барьеры по типам + реген за окно + неубиваемость
состоянием-типом, а не строковым списком модификаторов) как часть сервиса модели урона (ДЫРА Д1).

### П28. Геометрия: 24 файла определяют свои distance-хелперы [НЕТ-БИБЛИОТЕКИ]
**Доказательства:** 24 файла со своими `Dist2D`/`Distance2D`/`dist` [О2]; intercept считается минимум
в трёх местах независимо (tinker `Lane.InterceptETA`, self_play `flight()` с итерациями, arc pusher —
через DPS-экстраполяцию вообще без перехвата) [О2].
**Счётчик:** `rg -l 'function Dist2D|function Distance2D|local.*dist = function'` (24 [О2]);
`rg -c 'InterceptETA|flight\(\)'`.
**Цена:** 24 диалекта одной функции; формулы расходятся в деталях (радиусы корпуса, итерации).
**Антидот:** одна math-библиотека платформы (distance/intercept/ETA) с тестами вместо 24 диалектов;
в нашем SDK задел — `Dist2D`/`InRange` в `sdk/include/dota/dx.hpp`, `Spatial::*` в `services.hpp` —
довести до полного покрытия и запретить свои копии гейтом (SAM-66).

### П29. Монолиты и ноль переиспользования: базовые проверки переизобретаются в 29 файлах [ИНОЕ]
Общей библиотеки скриптового уровня экосистема не имеет — каждый проект тащит свой `lib/`.
**Доказательства:** файлы по 6–31 тыс. строк в loose-паке [П]; базовые проверки (`IsAlive` и т.п.)
переизобретаются в 29 файлах [П]; по каталогу: `clamp` переопределён в 36 файлах, `log` — в 31
[К]; 930 имён функций продублированы между файлами [Г2]; текстовые монолиты — `dota1x6_pack.lua`
(37 077 строк, собран билд-скриптом из 31 исходника с git-хэшами: «built 2026-10-05 from:
bane_1x6_combo 59e517ff, …», собственный реестр `local modules = {}`, строки 253–337 — свои
`ENCODE`/`DECODE` конфигов) и `dynamic_island_dota.lua` (16 461 строка) [Г2]; `musicui.lua` —
не монолит, а RAR v5 34 МБ с `MusicUI.exe` в дампе (см. §0, П34); вшитая копипастой в 62 скрипта
локализация — `script_manager.lua:11-320` (`qLocalization`, ~310 строк до первого содержательного
кода) и `!_qLocalizer.lua` (318 строк) в пакете `self_play_bot` [Г2]; свой `lib/` у каждого пакета (autobrain: damage, geometry, dedup, channel_gate,
order, timing, lane, march_sim, signal…), `ulib` — самодельная stdlib, вендорится в 3 пакета [Г2];
пакеты общаются глобалами (коллизия = молчаливая перезапись) [Г2].
**Счётчик:** `rg -l 'function clamp'` (36 [К]); `rg -l 'local function log\('` (32 [О1] / 31 [К]);
`rg -c 'function IsAlive|IsAlive ='` (29 файлов [П]); дубли имён — отчёт Г2 [по отчёту].
**Цена:** фикс в одном месте не чинит остальные 35 копий; глобальные коллизии — молчаливые.
**Антидот:** состав платформенной библиотеки — §3 (сверка с `fn::`, SAM-61); изоляция модулей
и запрет глобальных коллизий — ДЫРА Д5/Д6; дубли базовых хелперов — в запреты рефов (SAM-66).

### П30. `pcall` как система обработки ошибок — ошибок-типов нет [НЕТ-ОШИБОК]
**Доказательства:** `pcall` — 407 вхождений в loose-паке [П], 2 303 по полному корпусу [К];
авторы оборачивают вызовы API в pcall от безысходности [П]; `dynamic_island_dota.lua` строит два
guard-обёртки ошибок (`Fuse.Guard` :1956 и `Sdk.Guard` :12733) — каждый колбэк оборачивается
вручную [О1]; `invoker_ss.lua` читает свойства модификаторов через `pcall(NPC.GetModifierProperty…)`
[О2]. **Счётчик:** `rg -c 'pcall'` (407 / 2 303 [по отчётам]); `rg -c 'Guard\('`.
**Цена:** ошибка = молчание или строка в никуда; причину отказа гейта узнать негде (см. П31);
изоляция ошибок колбэков — на авторах. **Антидот:** ошибки как типы (`fn::Result`/`fn::Option`,
без исключений — инвариант AGENTS.md §5; `fn/result.hpp`, `fn/option.hpp` уже есть) +
изоляция ошибок колбэков платформой, а не pcall-обёртками авторов (ДЫРА Д4, §2);
причины отказов — структурированные события decision-trace (там же).

### П31. Ноль наблюдаемости: свой лог-фреймворк в каждом скрипте, decision-trace нет [НЕТ-НАБЛЮДАЕМОСТИ]
**Доказательства:** `local function log(` переопределён в 32 файлах (напр. `invoker_jarvis.lua:832`:
свой `K.TAG` + debug-флаг поверх `Log.Write`) [О1]; `Log.Write` — 305 вхождений в 139 файлах [О1];
`dynamic_island_dota.lua` — собственный `Dbg.Log` с категориями (`Dbg.Log("roshan", …)`) [О1];
треть changelog autobrain — ручная диагностика: death logging, «refusal census» для blink
(«логировал только успех — понять, какой гейт отказал, было невозможно»), офлайн-реконструкция
поездок по логам и wave clock [Г1]; в корпусе каталога — death log и refusal census как
диагностические подсистемы [О1]. **Счётчик:** `rg -l 'local function log'` (32 [О1]);
`rg -c 'Log\.Write'` (305/139 [О1]).
**Цена:** автор не может ответить «почему ордер не ушёл»; диагностика пишется дольше фичи.
**Антидот:** платформенный структурированный лог (уровни, теги/категории) + decision-trace
(структурированные события «гейт отказал по причине X», «ордер ушёл/не ушёл») (ДЫРА Д4).

### П32. Меню: строковые пути и ручная синхронизация виджетов [БОЙЛЕРПЛЕЙТ-ЖЦ]
**Доказательства:** `Menu.Find("SettingsHidden", "", "", "", "Main", "Language")` — 5 позиционных
строк [Г1]; `refresh_disabled` — ручная синхронизация Disabled-состояний: 74 вхождения в 20 файлах,
каноничный вид — `auto_spark.lua:97` (функция выставляет `Disabled(…)` каждому из 6+ виджетов по
комбинации флагов, вешается `SetCallback(refresh_disabled)` на каждый контрол, :110–111) [О1];
Config — только скаляры (434 вызова): структуры — JSON-строкой в `WriteString` [Г2];
самодельный JSON-стор — `ulib/store.lua` (`achievements__2.lua`, строки 1–60: путь из
`Engine.GetCheatDirectory()` + ручной бэкслэш, запись через tmp+`os.rename`), тот же tmp+rename —
в `counter_items__3.lua` и самообновлении `draft_helper.lua` (строки 2063, 2510) [Г2];
профиль+история матчей поверх скаляров — `self_play_bot__persist.lua` [файл целиком]:
валидация диапазонов руками, история — `Config.WriteString("history", JSON:encode(list))`,
чтение — `pcall(JSON:decode)`, обрезка до 8 записей руками [Г2].
**Счётчик:** `rg -c 'refresh_disabled'` (74/20 [О1]); `rg -c 'Menu\.Find'`; `rg -c 'WriteString|ReadString'`
(скаляры 434 [Г2]). **Цена:** переименование пункта меню ломает путь; каждое состояние — свой
синхронизатор; структуры конфига без схемы. **Антидот:** декларативные зависимости в меню-API
(`widget:BindEnabled(expr)` / группы доступности одним описанием) + типизированная персистентность
модуля (структуры, миграции) как сервис хоста (ДЫРА Д5).

### П33. Симуляция — своя, офлайн, константами из KV; mock-окружения нет [НЕТ-БИБЛИОТЕКИ]
**Доказательства:** `lib/march_sim.lua` (autobrain) [файл целиком] моделирует March против волны
(144 робота, скорость 400, `CAST_POINT=0.53` руками из KV), рядом — свой `tools/run_tests.lua` [Г1]; у платформы
нет ни симуляции, ни mock-окружения. Сюда же: `lib/timing.lua` возвращает future-state вердикты
строками (`"safe"` / `"will_be_invuln"` / `"likely_dispel"`) [Г1] — типизированного future-state нет.
**Счётчик:** `rg -l 'march_sim|run_tests|CAST_POINT\s*='`.
**Цена:** симуляция на константах врёт при первом же ребалансе; тесты вне игры невозможны.
**Антидот:** платформенная симуляция / MockWorld (подтверждает приоритет SAM-41 [Г1]) + future-state
типами, а не строками (ДЫРА Д1).

### П34. Дистрибуцию, версии и зависимости сообщество построило само [НЕТ-ИНФРАСТРУКТУРЫ]
**Доказательства:** script-manager — маркетплейс: каталог, рейтинги, автообновления, зависимости
(`qLocalizer`: менеджер докачивает его отдельно, а ещё он вшит копиями в 62 скрипта корпуса —
см. `script_manager.lua:11-320`) [К/Г2]; версионирование — вычитыванием `version_marker`-строки
из тела скрипта (`version_marker = "NONE"` — 189, отсутствует — 49, реальный `SCRIPT_VERSION` —
только 3); валидация загрузки — по магическим байтам и длине >100 [К/Г2]; самообновление вшито
в скрипты: `draft_helper.lua` — подсистема `upd` (~150 строк: `VERSION = "2.0.0-beta.20"`,
`VERSION_URL` на `version.json` в GitHub, ручное сравнение semver, проверка скачанного
вычитыванием `VERSION = "…"` из тела, атомарная замена себя через `.tmp`+rename, `RELOAD_DELAY`)
[Г2]; Config — только скаляры (434 вызова), структуры — JSON-строкой [Г2]; атомарная запись
файлов (tmp+rename) продублирована в 3 проектах [Г2]; `version_marker` мёртв у 238/241
(свободный формат версий: `"2.5"`, `"4.0"`, `"1.0.0-beta.1"`, `"2.0.0-beta.20"` — сравнивать
нечем) [Г2]; данные игры едут JSON-файлами в пакетах (`self_play/data/*.json` — 4 файла)
и HTTP с GitHub в рантайме (draft-данные, билды `leamare/nerds-builds`) [Г2]; `musicui.lua` оказался
RAR v5 34 МБ с `MusicUI.exe` (сигнатура `Rar!`) — дистрибуция без контроля формата [Г2].
**Счётчик:** `rg -c 'version_marker'` (мёртв 238/241 [Г2]); `rg -l 'qLocalizer'` (62 [К]);
`rg -c 'WriteString|auto.*update|http'`.
**Цена:** обновление = перезапись файлов скриптом; мёртвые маркеры версий; exe в RAR вместо скрипта.
**Антидот:** дистрибуция и версионирование модулей на уровне хоста: манифест, зависимости,
обновления — не внутри плагина (ДЫРА Д6). Урок: не отдадим — сообщество построит костыльный аналог [К].

### П35. Межскриптовой координации нет: шина — костыль на module-singleton [НЕТ-ИНФРАСТРУКТУРЫ]
**Доказательства:** `lib/signal.lua` (autobrain) [файл целиком]: реестр мозгов героев на костыле
module-singleton, потому что «sandbox doesn't expose `_G`» (`save_request` между героями) [Г1];
файл №0 пакета `self_play_bot` начинается с `qLocalization = {}` (глобал, не local), файл №1 —
`ai_bridge = {}` (глобал моста) [Г2]; модулей, общающихся через глобалы: точка входа делает
~38 `require("self_play.*")`, `require("self_play.heroes.common")` — 82 вхождения,
`require("self_play.awareness")` — 63, `require("self_play.navigation")` — 31, всего `require` —
230 файлов корпуса [Г2]; события не компонуются: ручной chaining колбэков (`Order.Wire`),
ручной frame-dedup (`lib/dedup.lua`, с редизайном после поломки внешних читателей) [Г1].
**Счётчик:** `rg -c '_G|save_request|Order\.Wire|dedup'`.
**Цена:** два скрипта на двух героях не могут договориться без глобального хака; дедуп у каждого свой.
**Антидот:** типизированная межмодульная шина + изоляция модулей (песочница с явными контрактами,
а не общий `_G`) (ДЫРА Д5/Д6 стык).

### П36. Perf-контроль и рантайм-лимиты уродуют код [НЕТ-PERF-КОНТРОЛЯ / ИНОЕ]
**Доказательства:** скрипт-выключатель графики — `fpsboost_s.lua` [файл целиком]
(производительность/партиклы — политики платформы отсутствуют) [П]; рантайм давит на форму кода:
README autobrain — лимит Lua «200 local slots in the main chunk — the tightest constraint in
this file» [Г1]; общие `scripts/lib` разных пакетов перезаписывают друг друга; stale-library
tripwire «silently unable to print since it was added» [Г1]. Остальные скрипты-костыли целиком —
по своим темам, не дубль этой боли: трекинг кулдаунов — `cooldown.lua` (П14/П15), бутылка/курьер —
`Bottle_Tracker.lua`, `courier_inv.lua` (П22), локализация — `qLocalizer.lua` (П29/П34),
экспа — `show_me_xp.lua`.
**Счётчик:** `rg -l 'fpsboost'` (скрипт-выключатель целиком); `rg -c 'local slots|200 local'`.
**Цена:** производительность — выключением партиклов скриптом; лимиты чанков режут архитектуру.
**Антидот:** perf как данные и политики платформы (бюджеты кадра, уровни детализации частиц —
честный механизм low-слоя, не скрипт-выключатель); лимиты рантайма — в контракт SDK с диагностикой
(ДЫРА Д6, зафиксировать в S2).

## §2. ДЫРА: механизма нет ни в одной задаче набора — нужны новые задачи (главный выход реестра)

Сверка: описания SAM-56..SAM-66 из TASK.md + фактические заголовки `sdk/include/{dota,fn}` этого
репозитория. Linear в этой сессии недоступен — перед S2 сверить с живыми текстами задач;
ниже — честная дельта по тому, что видно в репо.

| # | ДЫРА (нет покрытия) | Закрывает боли | Что уже есть (задел, не решение) | Статус |
|---|---|---|---|---|
| Д1 | Сервис модели урона: митигация по инстансам (тип на инстанс), барьеры, EffectiveHealth, история урона, оценка урона с DoT/channelled-атрибутами, sim-слой предикта (атаки/снаряды, last-hit solver, wave clock, трекер проджектайлов) | П4, П5, П12, П19, П24, П25, П26, П27, П33 | `sdk/include/dota/damage.hpp` — фасады поверх существующего ABI без новых формул; `trackers::ActiveParticles*` — только партиклы; SAM-41/MockWorld — приоритет подтверждён [Г1] | ДЫРА: нужна новая задача (ядро S2) |
| Д2 | Сервисы наблюдения: last-seen трекер (позиция/время/источник типом) + кулдауны врагов с уверенностью (значение/момент/estimate-флаг) + таймлайн игроков и курьера | П13, П14, П15, П21, П22 | Нет: только мгновенные чтения и «maphack»-имена | ДЫРА: нужна новая задача |
| Д3 | Игровые часы и объектные таймеры как данные: волны по линиям, кемпы/руны, статус Рошана (окно min–max), Aegis (носитель, истечение) — состояние + события | П16, П17, П22 | `map_data.gen.hpp`/`map_data.hpp` — только вард-споты, остальное честные nullptr | ДЫРА: нужна новая задача (добить `map_data` + часы) |
| Д4 | Decision-trace и структурированный лог платформы: события решений с причинами («гейт отказал по X», «ордер ушёл/не ушёл»), изоляция ошибок колбэков | П8, П9, П30, П31 | Нет: только `Log.Write` как строка в никуда | ДЫРА: нужна новая задача |
| Д5 | Типизированная персистентность модуля (структуры, миграции) как сервис хоста + типизированная межмодульная шина и декларативные привязки меню (`BindEnabled`) | П32, П35 | Config-скаляры; `InterceptContext<OrderPayload>` есть, но без тега источника/OrderTag | ДЫРА: нужна новая задача |
| Д6 | Дистрибуция и версионирование модулей на уровне хоста (манифест, зависимости, обновления) + контракт рантайм-лимитов с диагностикой | П29, П34, П36 | Нет: версионирование — копии файлов и мёртвые маркеры | ДЫРА: нужна новая задача |
| Д7 | Честный предикат годности каста с типизированной причиной + результат каста как тип (покрытие П8/П11 одним механизмом, если SAM-58/59 его не закрывают) | П8, П11 | `fn::Result`/`fn::Option` есть; применения к кастам нет | Условная ДЫРА: решить в S2, покрыто ли SAM-58/59 |

Итого: 36 болей, из них 26 покрывают 7 позиций ДЫР (Д1–Д7, Д7 — условная: решить в S2, покрыто
ли SAM-58/59; пересечения: П8 — в Д4/Д7, П9 — SAM-58/59 + Д4, П22 — в Д2/Д3). Остальное закрывается
SAM-62 (данные/кодоген — П1–П6, П15, П18, П23), SAM-58/59 (async/ордера — П7–П12), SAM-66
(запреты рефов: строки, ручные формулы, UI-скрейпинг, дубли — П2, П5, П15, П18, П24, П28),
SAM-41 (MockWorld — часть П26/П33), SAM-61 (состав `fn::` — §3).

## §3. Переиспользуемый код авторов: состав платформенной библиотеки (сверка с SAM-61 / `fn::` и core)

Что авторы строят себе сами раз за разом = то, что API обязан был дать. Сверка — против
фактических `sdk/include/fn/*` и `sdk/include/dota/*` этого репозитория (сквозная задача состава —
SAM-61): **есть** (механизм в репо, добить покрытием), **частично** (задел без полного покрытия),
**нет** (ДЫРА, см. §2). Точные границы SAM-61 сверить с живым текстом задачи в S2.

| # | Что строят авторы (файл/паттерн) | Объём [по отчётам] | `fn::` / core-эквивалент в репо | Покрытие |
|---|---|---|---|---|
| 1 | `autobrain/lib/damage.lua` (+ `MitigatedToRawHP`, `Damage.Kills`), `SPELL_DMG` 510 + 17 OVERRIDES (`incoming_damage_hud.lua`), ручная митигация/amp/броня (П4–П6, П24) | 510 записей + 17 формул; `damage.lua` — ядро пакета | `dota/damage.hpp` (фасады без новых формул), `CNPC::ApplyDamage` | частично → Д1 |
| 2 | `autobrain/lib/geometry.lua`, 24 `Dist2D`-диалекта, 3 intercept-реализации (П26, П28) | 24 файла [О2] | `dx::Dist2D`/`InRange` (`dota/dx.hpp`), `Spatial::BestCircleAoE*` (`dota/services.hpp`) | частично (нет intercept/ETA) → Д1 |
| 3 | `autobrain/lib/dedup.lua` (frame-dedup с редизайном), pending-cast реестры 8 файлов (П8, П9) | 8 файлов, ≥3 реализации | Нет платформенного дедупа/реестра подтверждений | нет → Д4 |
| 4 | `autobrain/lib/channel_gate.lua`, ручные таймеры/флаги, `nextUpdate`/`updateDelay` (П7) | 279 / 1 196 поллингов; 41 / 313 `OnUpdate` | `dota/async.hpp`, `fn/task.hpp`, `fn/sleeper.hpp` (задел) | частично → SAM-58/59 |
| 5 | `autobrain/lib/order.lua` (зеркало очереди TTL 2.5 с, humanizer-гонка), `Order.Wire` chaining (П9, П10, П35) | 1 lib + 79 перехватчиков `OnPrepareUnitOrders` | `InterceptContext<OrderPayload>` (`dota/menu_and_callbacks.hpp:1065`) есть, но без тега источника/OrderTag | частично → SAM-58/59 или Д7 |
| 6 | `autobrain/lib/timing.lua` (вердикты строками), `lib/threat_data.lua` 4 176 строк, `UNKILLABLE_MODIFIERS`, `DamageTypeOverride`, `KillStealDeny` 15 (П4, П6, П33) | 4 176 строк таксономии | Типизированных future-state/таксономий нет; `buffs.gen.hpp` — типизированные обёртки без атрибутов (dispell/pierces/delivery) | нет → Д1 |
| 7 | `autobrain/lib/lane.lua` ~1 500 строк, `Schedule.*`, `InterceptETA`, `NextWaveArrival` (П16, П26) | ~1 500 строк | `map_data.*` — только вард-споты | нет → Д3 |
| 8 | `autobrain/lib/march_sim.lua` + `tools/run_tests.lua`, `UpdateCreepDPS`, `ledger`/`contest` (П26, П33) | 713-строчный last-hit + симулятор | Нет sim-слоя | нет → Д1 (+SAM-41) |
| 9 | `autobrain/lib/signal.lua` (module-singleton вместо `_G`), `recentSelfReplies` 8 (П21, П35) | 1 шина-костыль | Нет межмодульной шины | нет → Д5 |
| 10 | Last-seen сторы (`fog_of_war_predictor.lua` 1 486, `helpers.observe/prune`), трекеры проджектайлов/урона (П13, П14, П19, П25) | 1 486 + 470 + 345 строк | `trackers::ActiveParticles*` — только партиклы | частично → Д1/Д2 |
| 11 | Свои лог-фреймворки (`local function log` 32 файла, `Dbg.Log`, `Fuse/Sdk.Guard`, death log, refusal census) (П30, П31) | 305 `Log.Write` / 139 файлов | Нет структурного лога/trace | нет → Д4 |
| 12 | `ulib` (самодельная stdlib, вендорится в 3 пакета), `clamp` ×36, `IsAlive` ×29 файлов (П29) | 930 дублей имён [Г2] | `fn/*` (`vec`, `option`, `result`, `flat_map`, `ring_buffer`, `algo`, `strbuf`…) + `dota/dx.hpp` | частично (есть ядро — нет запрета дублей) → SAM-61 + SAM-66 |
| 13 | `cooldown.lua` (Panorama-скрейпинг 807 строк), `fpsboost_s.lua`, `Bottle_Tracker.lua`, `courier_inv.lua`, `qLocalizer.lua`, `show_me_xp.lua` — скрипты-костыли целиком (П15, П36) | 807 строк одного скрейпинга | Нет соответствующих данных/политик | нет → Д2/Д6 |
| 14 | Меню-синхронизаторы (`refresh_disabled` 74/20), Config-скаляры 434, tmp+rename ×3, самоапдейтер ~150 строк (П32, П34) | 74 + 434 + ~150 | Нет типизированной персистентности/`BindEnabled` | нет → Д5 |

Вывод для S2: ядро `fn::` в репо есть — добивать надо не контейнеры, а доменные сервисы
(урон/sim/наблюдение/часы/trace/шина/персистентность) и запреты дублей (SAM-66).

## §4. Рукописные данные игры: фактическая спецификация GameIR и кодогена (сверка с SAM-62)

Все таблицы ниже — то, что GameIR и кодоген обязаны отдавать типизированно, потому что авторы уже
держат это руками. Сверка — против `sdk/include/dota/generated/*` этого репозитория (сквозная задача —
SAM-62: GameIR, типы, прямой доступ к полям спешлов).

| # | Данные авторов (где лежат) | Состав полей | Объём [по отчётам] | Кодоген в репо | Покрытие |
|---|---|---|---|---|---|
| 1 | Абилки: 422 таблицы в `Tinker.lua`; `lib/ability_data.lua` 592 КБ; `SPELL_DMG` 510 записей + 17 OVERRIDES | cooldown/mana/cast_point/specials по уровням; спешл-ключ + тип агрегации (`t`/`avg`) + scaling (missingHP/mana, beams, primary-attr) | 592 КБ + 510 + 17 | `abilities/*.gen.hpp`, `ability_specials.gen.hpp`, `special_kinds.gen.hpp` | частично (ID и `SpecialValueKind` значения есть — нет правила агрегации, типа и scaling-семантики как данных) → SAM-62 |
| 2 | Герои: 399 записей в `Tinker.lua`; `lib/hero_data.lua` 133 КБ | базовые статы, таланты, фасетки | 133 КБ + 399 | `heroes/*.gen.hpp` + `heroes/all_heroes.gen.hpp` (сводный индекс) | частично (каркас есть — сверить поля талантов/фасеток в S2) → SAM-62 |
| 3 | Предметы: `lib/item_data.lua` 161 КБ; каталог Quelling в last-hit; 497 уникальных строковых имён | статы/кулдауны/спешлы предметов; бонусы (Quelling) | 161 КБ | `items/items*.gen.hpp`, `items.gen.hpp` | частично → SAM-62 |
| 4 | Модификаторы: 2 083 литерала / 742 уникальных; `threat_data` 4 176 строк; `UNKILLABLE_MODIFIERS`; `DamageTypeOverride`; `KillStealDeny` 15 | имя → severity, чем снимается (dispell), pierces, delivery; неубиваемость; тип урона-оверрайд | 4 176 + 742 | `buffs.gen.hpp` — типизированные обёртки без атрибутов | нет атрибутов (dispellable/pierces/delivery) → SAM-62 (генерируемые атрибуты данными) |
| 5 | Мировые координаты: кемпы, маршруты (`courier_river_route_mvp`), пуллы/стаки, варды, руны, ворота | именованная точка + радиус/коробка + расписание | 237 loose + 398 каталог (1 665 `Vector(` full) | `map_data.gen.hpp` — только вард-споты | частично → SAM-62 + Д3 |
| 6 | Авторская семантика поверх данных (НЕ данные игры — отдельный слой): severity угроз, `drop_kinds`, `sunSplitCount`, `LETHAL_MARGIN`, `SMOKE_DEDUPE_WINDOW = 8`, `lead = 40 мс`, `WAVE_PHASE = 17`, `+0.25` к респавну, `or 900` к скорости снаряда, `SAMPLES >= 3 → ±4%` | эвристики/магические константы | точечно по боли | Нет (и не должно быть данными) | Не в GameIR: это политики/пороги — в S2 решить, что из них становится параметром сервиса, а что запретом (SAM-66) |

## Приложение. Карта «боль → задача набора» (для S2 и SAM-66)

| Боль | Задача / ДЫРА |
|---|---|
| П1, П2, П3, П6, П23 | SAM-62 (GameIR/кодоген) + SAM-66 (запрет строк/хардкода) |
| П4, П5, П12, П19, П24–П28, П33 | Д1 (сервис модели урона + sim) / SAM-41 (MockWorld) |
| П7–П12 | SAM-58/59 (async/ордера), П8/П11 — возможно Д7 |
| П13, П14, П21, П22, П15 | Д2 (наблюдение), П15/П18 — ещё и SAM-66 (запрет UI-скрейпинга) |
| П16, П17, П22 | Д3 (часы/таймеры) |
| П18 | SAM-62 (пейлоады) + SAM-66 (запрет магии чисел) |
| П20 | SAM-58/59 (подписки с политикой доставки: интервал/коалесценция; троттлинг переизданий) |
| П29, П32, П34–П36 | Д5/Д6 + SAM-61 (состав `fn::`) |
| П30, П31, П8, П9 | Д4 (trace/лог/изоляция) |

---

*Критерии приёмки по задаче: 36 болей ≥ 20 — да; счётчики с методикой и уровнями доказательств —
да (пересчёт на дедике после распаковки `scripts.rar` — S2); раздел ДЫРА — §2 (7 позиций на
26 болей, Д7 условная); таблицы §3/§4 со сверкой против SAM-61/SAM-62 — да; правок кода SDK
и чужих скриптов — ноль (этот файл — единственное изменение). Ревью 2026-12-07 закрыто:
пофайловые `файл:строка` добиты из отчётов, выдуманных строк нет (где отчёты строк не дают —
пометка `[файл целиком]`); противоречия сняты (musicui — RAR, не монолит; dynamic_island —
16 461 строк; «313» — файлов; П7/П20 и П36/П15 разведены кросс-ссылками); П11 переписана
со значениями счётчиков; антидоты П9/П20/П30 получили номера; итог §2 — «26 болей».
Открытые пункты перед S2 (за дедиком/владельцем, не за этим PR): §0 — пофайловый инвентарь
(команды в §0; либо снятие требования владельцем); распаковать `scripts.rar` и прогнать
методики grep на дедике; сверить Д1–Д7 с живыми текстами SAM-56..66 в Linear; составить
запреты рефов для SAM-66 (строки, ручные формулы, UI-скрейпинг, дубли хелперов).*

