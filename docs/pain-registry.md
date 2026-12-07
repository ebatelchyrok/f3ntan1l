# Реестр головных болей референсов → гейты SAM-66

Каждая худшая практика каталога R1 (`docs/umbrella-script-pains.md`, П1–П36;
практики-приёмы — `docs/reference-practices.md`, P1–P8) превращается здесь
в проверку: структурную (тип/генератор), линт-гейт или — честно — правило
ревью, где гейт невозможен. Гейты живут в `tools/refgate/refgate.py`
(рецепт `just refgate-check`); негативная фикстура
`tools/refgate/negatives/*.bad.hpp` обязана падать на своём гейте.

Слои (поправка владельца 2026-12-06, без фасадов): low — прямой доступ
к вербам, ничего не скрыто; core — тонкие прозрачные обёртки; high —
строго opt-in сахар. Каждый механизм ниже раскладывает практику по слоям,
а не копирует её.

## Гейты

### G1. Stringly-typed адресация (a — сигнатуры, b — литералы)
- Боль: П2 «Stringly-адресация»: 95+ строковых лукапов, `"item_blink"` ×108,
  `"modifier_..."` ×2083 (742 уникальных), `Modifier.GetName` со сравнением
  строкой ×159. Цитата-паттерн референса: `GetAbility("tinker_laser")`.
- Проявление у автора: опечатка = молча несуществующая способность на проде;
  переименование в патче ломает все скрипты разом.
- Наш механизм: compile-time FNV-1a ID (`AbilityId`/`ItemId`/`BuffId`/`HeroId`,
  `SpecialKey`), строковые перегрузки — только `[[deprecated]]` (AGENTS.md §2).
- Проверка: G1a — новая строковая перегрузка доменного лукапа вне
  grandfather-списка = fail; G1b — литерал `"npc_dota_*"/"item_*"/"modifier_*"`
  вне `generated/`/low-слоя = fail. Живые перегрузки: `entities.hpp`
  (`Special`/`Item`/`GetItem`/`Ability`/`GetAbility`/`Buff`/`GetModifier`/
  `HasModifier`/`GetSpecialValueFor`), `sdk/traits.hpp::Special`,
  `core_objects.hpp` (`WhoSelectedHero`/`IsHeroSelected` — lobby lookup,
  typed-overload это S2-follow-up). Разрешённые строки: имена костей/аттачей
  (`BonePos`), asset-пути частиц, текст меню/локализация — не доменные ID.

### G2. Boolean-trap хвосты и длинные позиционные списки опций
- Боль: П32 (`Menu.Find("SettingsHidden", "", "", "", "Main", "Language")` —
  5 позиционных строк; `refresh_disabled` — ручная синхронизация ×74/20).
- Проявление: переименование пункта меню ломает путь; каждое состояние —
  свой синхронизатор.
- Наш механизм: опции — только структуры с designated-init / билдеры
  (`OrderBuilder`, `OrderGatePolicy`, `CMenuSliderInt/Switch` — ≤4 явных
  параметра); core-гейт `SubmitGated` берёт политику структурой.
- Проверка: G2 — ≥2 bool подряд либо >4 параметров с bool/string-хвостом
  в рукописной публичной поверхности = fail. Canvas-API (`Render`,
  `vscript::DebugDraw*`) исключены осознанно: координаты кисти позиционны
  по природе. Grandfather-список — существующие хвосты (`Cast*`,
  `omit_illusions/omit_dormant`, `SubmitGated`, `IssueTagged`, `TryWard`,
  `GetDOTATime`/`DotaTime`, `RecordDecision`, `SetFogClip`).

### G3. Ошибки-сентинелы (a — `-1`, b — `nullptr`)
- Боль: П30 (`pcall` ×407 loose / ×2303 full — ошибки как молчание),
  П8 (каст возвращает nil, подтверждение собирают из 5 косвенных сигналов).
- Проявление: ошибка = молчание или строка в никуда; причину отказа гейта
  узнать негде.
- Наш механизм: публичные fallible-операции — только `fn::Result`/`fn::Option`
  (`OrderError{NoBridge,BadOrder,BadIssuer,BadTarget,BadAbility,Vetoed,
  WrongPhase,BudgetExhausted}`, `CastError`, `CastReport`); изоляция ошибок
  колбэков — на платформе, а не pcall-обёртках авторов.
- Проверка: G3a — `return -1` вне grandfather (player-id лукапы
  `WhoSelectedHero`/`GetNthPlayerIDOnTeam`, `SecondsToRune`,
  `HexVal`, `ExecNowSec`, локальный ранжирующий ключ `slot_of`) = fail;
  G3b — `return nullptr` вне grandfather (приватные слот-пробы
  `FindSlot`, `CvarProbe::CommandBase`, `FindDescriptor`,
  аллокаторные цепочки `AllocCoroBytes`/`PhaseGateOp::Alloc`) = fail.

### G4. Возвращаемые ссылки на внутренние мутабельные массивы
- Боль: П13 (last-seen сторы руками), П9 (зеркало очереди с TTL 2.5с врёт
  при лаге) — общее: разделяемое мутабельное состояние без владельца.
- Проявление: мутация возвращённого списка отравляет следующие запросы;
  под `fn::par` — гонки.
- Наш механизм: публичный query-API пишет в caller-provided `std::span`
  (`*Into`), возвращает значения (`*Stream`, `UnitStream`, `fn::Vec`) или
  `std::span<const T>`; shared-scratch — только legacy с маркером.
- Проверка: G4 — возврат `std::span<T>` с немутабельным `T` = fail;
  существующий scratch-гейт `verify_sdk_production.py` (`run_scratch_checks`)
  не дублируется, а цитируется. Пруф-тест: Suite 16
  (`tests/fentanyl_sdk_tests.cpp` — aliasing: мутация caller-буфера не влияет
  на следующие запросы; `*Into` клампится; Stream/Into консистентны).

### G5. Глобалы и monkey-patching
- Боль: П29 (пакеты общаются глобалами, коллизия = молчаливая перезапись),
  П35 (`signal.lua`: реестр на module-singleton, «sandbox doesn't expose
  `_G`»), П34 (самоапдейтеры, tmp+rename ×3).
- Проявление: два скрипта не могут договориться без глобального хака;
  обновление = перезапись файлов скриптом.
- Наш механизм: структурно — в COFF-окружении нет механизма патчить чужие
  прототипы/глобалы; синглтонов вне owner-модели нет: `FlightRecorder`
  stateless поверх host-вербов, `PhaseBeacon`/`NextTag` принадлежат игровому
  потоку, состояние плагина — в его объекте (RAII-отписка в `OnUnload`,
  инвариант AGENTS.md §3); `DoUniqueString` закрыт сервером
  (`p1_disposition.tsv:26` — «No VM unique-string state»).
- Проверка: G5 — мутабельный `static` без маркера (`legacy`/`deprecated`/
  `intentional singleton|pool`, `game thread only`, `owner: host`) и вне
  grandfather (`s_seq`, `s_phase_`, `StaticGatePool::s`) = fail. Хост владеет
  таблицей (`detail::g_Api`, токен владельца) — это owner-модель, не глобал.

### G6. Хардкод сущностей (case) + доменные литералы (см. G1b)
- Боль: П1 (422 таблицы абилок + 399 героев в `Tinker.lua`; `ability_data`
  592 КБ), П6 (таксономия угроз 4176 строк руками), П4 (deny-листы
  `KillStealDeny`, `DamageTypeOverride`).
- Проявление: копия гниёт каждый патч молча; новый модификатор = ручная
  запись в таксономию.
- Наш механизм: GameIR + кодоген до конца (SAM-62): спешлы/статы/ID —
  типизированные данные, прямой доступ по полю; ручных таблиц в платформе
  нет.
- Проверка: G6case — `case AbilityId::/HeroId::/ItemId::/BuffId::/SpecialKeyId::`
  вне `generated/` = fail (единственный grandfather —
  `tactical_intelligence.hpp::ExecuteItemSave`, policy-таблица с миграционной
  пометой в SAM-62); G1b покрывает строковую форму того же греха; покрытие
  кодогена уже закрыто `wrapper-coverage-check`/`vscript-coverage-check`.

### G7. Полуинициализированные сущности
- Боль: П22 (курьер/байбэк/респауны — ручные стейт-машины), П11
  («IsReady true для UNLEARNED», гоча Sniper v6.2) — чтение неготового
  состояния как готового.
- Проявление: каст в сайленс/без маны = потерянный кулдаун; тайминги врут.
- Наш механизм: жизненный цикл — типом: событие создания отдаёт narrow-тип
  (`OnEntityCreate(CEntity)`, не `CNPC`/`CHero`), спавн — `CNPC` + явный
  `IsWaitingToSpawn()`; годность — `CheckCast`/`CanCast` с причиной
  (`CastError`), а не bool.
- Проверка: G7 — `requires()` AutoWire с широким типом у
  `OnEntityCreate` (строго `CEntity`) / `OnNpcSpawned` (строго `CNPC`) = fail.
  Тест чтения неготового: `tests` (Suite 40 — despawned: `IsValid` true,
  `IsLive` false, снапшот null; `IsWaitingToSpawn` в каст-гейте
  `entities.hpp`).

### G8. Affinity (a — пины L0-сайтов, b — пруф-тест нарушения)
- Боль: П7 (279 поллингов времени, 41 `OnUpdate`), П20 (`OnUpdate` в 313
  скриптах + ручные заслонки `LastScanTime`/`observationInterval`).
- Проявление: либо жрёт кадр, либо пропускает события; троттлинг наугад.
- Наш механизм: affinity — типом планировщика (`TickPhase`/`PhaseBeacon`,
  SAM-60) + `SubmitGated`; нарушение — `OrderError::WrongPhase`, не падение.
- Проверка: G8a — сырые вербы вне ревьюнутых L0-файлов = fail; G8b —
  пруф-тест обязан существовать (`WrongPhase` + `SubmitGated` в tests).

### G9. Опечатки в публичных именах как класс
- Боль: класс `GetPhysicBarrier` (Octarine; в нашем дереве не встречается).
- Наш механизм: имена — продукт кодогена (`wrapper-coverage-check`,
  `vscript-coverage-check`); ручной слой — под словарём.
- Проверка: G9 — ствол известной опечатки вне `generated/` = fail.

### G10. Ручная математика и UI-скрейпинг
- Боль: П24 (5 диалектов брони), П5 (нормировка «если > 1»), П15
  (`cooldown.lua`: `Panorama.GetByName`, `FindChild("PortraitGruop")`).
- Наш механизм: одна math-библиотека (`detail::PhysicalDamageMultiplier`,
  `Spatial::*`); UI-скрейпинга нет как поверхности (`PanelId`).
- Проверка: G10math — литерал `0.06` вне канонического сайта = fail;
  G10scrape — `FindChild(`/`FindPanel(`/`GetByName("` = fail.

## Вердикт
Структурно: G5 (в COFF нет способа патчить чужие глобалы), G9 (имена из
кодогена), половина G1 (ID-типы), половина G7 (narrow-тип создания),
G8-ядро (WrongPhase вместо падения). Линтером: G1a/G1b, G2, G3a/G3b, G4,
G5-маркеры, G6case, G7, G8a/G8b, G9, G10 (`just refgate-check`).
Только ревью: мировые координаты `Vector(` (П23), магические пороги
(`LETHAL_MARGIN`, `SMOKE_DEDUPE_WINDOW`), дубли хелперов сверх сигнатур,
приоритеты policy-таблиц — гейт невозможен, причина указана.

## SAM-70 hook
Тяжёлый контур SAM-70 подключает `just refgate-check`: сначала
`tools/refgate/refgate.py` (зелёный), затем `--negatives` (все 15 фикстур
красные). Новые гейты — функция + `NEG_EXPECT` + фикстура; новые
grandfather'ы — только строкой в `allowlist.txt` с причиной.

## Доказательность
Первоисточники в репо: `third_party/wrapper-master.zip` (Octarine),
`source2-dump/vscript-api/*.tsv`, `docs/umbrella-script-pains.md` (П1–П36).
`umbrella.md`/`melonity-docs-llm.txt` в воркспейсе отсутствуют — ссылки не
приводятся. Предразборы Muse 2026-12-04 — только отправная точка.
