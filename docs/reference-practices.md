# Эталонные практики референсов: adoption-список (SAM-65, набор R2)

Каждая практика из каталога R1 доведена до идеала в наших условиях
(кодоген из GameIR, сильные типы, три равноправных слоя low/core/high по
поправке владельца 2026-12-06) и обкатана минимум в одном эталоне MockWorld.
Практика без обкатки считается декларированной, а не внедрённой.

Слои: **low** — прямой доступ к вербам/сырым данным, ничего не скрыто;
**core** — тонкие прозрачные обёртки (inline, ноль аллокаций вне
scratch/arena); **high** — строго opt-in сахар поверх core.

PR: открывает поллер; ссылки ниже ведут на место в SDK и номер обкаточного
сьюта (`tests/fentanyl_sdk_tests.cpp`).

## P1. Umbrella `identifier` + 3 стадии ордера с вето

Идеальная форма: строка заменена типом `orders::OrderTag{module, seq}`,
стадии — типизированные события `OrderStageEvent` с решением
`orders::OrderDecision{Allow, Veto, Rewrite}`; вето — это
`OrderError::Vetoed` из `fn::Result`, а не `return false`.
Место: `sdk/include/dota/orders.hpp` (OrderTag, OrderDecision, ReviewOrder,
ResolveStage, Submit). Обкатка: Suite 40, блок P1 (veto без трафика в хост,
allow/rewrite с тегом и записью в очередь).
Боль-закрытие: П9, П10 (`docs/umbrella-script-pains.md`).

## P2. Umbrella Humanizer как платформа

Идеальная форма: политика в одном месте — `orders::SubmitGated` +
`orders::OrderGatePolicy`: гейт фазы Orders (`PhaseBeacon`, строгий Unknown),
бюджет тика Humanizer, manual override, чужая аренда. Входы — явные значения
(`IsUnderManualOverride` / `IsUnitClaimedByOther` из `umbrella_parity.hpp`,
`Humanizer::OrdersCanBeCastedThisTick`), заголовок `orders.hpp` остаётся
без зависимостей. Каждый неуспешный гейт — своя причина (`WrongPhase`,
`BudgetExhausted`, `Vetoed`), хост не тронут.
Место: `sdk/include/dota/orders.hpp` (SubmitGated). Фаза:
`sdk/include/dota/phase.hpp` (PhaseGate, SAM-60). Обкатка: Suite 40, блок P2
(четыре гейта — ноль эмиссий, затем успешная эмиссия).
Боль-закрытие: П9 (`docs/umbrella-script-pains.md`).

## P3. Umbrella протокол коллекций и радиус-запросы

Идеальная форма: единый протокол на query-слое — `UnitStream`/`ObjectStream`
(фильтры-цепочки, кап верба честно виден через `Overflowed()`), ускорение
радиуса — `SpatialGrid` поверх снапшота (`SnapRowsInRadius`), параллелизм —
`ParQuery`/`ParFromSpan` (SAM-60). Без фиксированных списков-спецслучаев:
`Camps::InRadiusInto`, трекеры и волны — те же стримы поверх тех же вербов.
Место: `sdk/include/dota/query.hpp`, `sdk/include/dota/par_query.hpp`,
`sdk/include/dota/snapshot.hpp`. Обкатка: Suite 39 (грид/пар-запросы,
fork-join, детерминизм) + Suite 40, блок P3 (EnemiesOf/Alive/InRadiusOf).
Боль-закрытие: П13, П19, П28 (`docs/umbrella-script-pains.md`).

## P4. Melonity type guards

Идеальная форма: где тип известен статически — compile-time типизация
(`As<T>()`/`Is()` по `kId`, сужение через `fn::Option`); строковые перегрузки
(`Special(string)`, `GetAbility(string)`, `GetModifier(string)`)
депрекейтед. Где тип неизвестен — честный runtime-тег (`NameHash`) с тем же
сужением, а не молчаливый фолбэк.
Место: `sdk/include/dota/entities.hpp` (CAbility::As/Is, CNPC::As,
CModifier::As). Обкатка: Suite 40, блок P4+P8 (позитивное и негативное
сужение), ранее — Suite 2 (`As<heroes::Lina>`).
Боль-закрытие: П2, П6 (`docs/umbrella-script-pains.md`).

## P5. Melonity 3 этажа ордеров

Идеальная форма: наши слои low/core/high — та же честная градация контроля,
но без отдельных unsafe-миров. Low (`orders::IssueTagged`/`SubmitTagged`,
прямой `Order_Submit`) — первоклассный и открытый; core (`orders::Submit`) —
тонкий и прозрачный; high (combo/humanizer-сахар) — строго opt-in и
раскладывается в вызовы core.
Место: `sdk/include/dota/orders.hpp` (комментарий слоёв L0/L1/L2),
`sdk/include/dota/human.hpp` (Direct*/Arbitrated*). Обкатка: Suite 40,
блок P5 (сырой верб и типизированный submit через один транспорт).
Боль-закрытие: П10 (`docs/umbrella-script-pains.md`).

## P6. Octarine handle index+serial

Идеальная форма: уже наш подход, доведённый до контракта — каждая карта
хоста ключевана полным хэндлом (index+serial), проверка serial происходит на
каждом обращении (`Entity_GetSnapshot`/`Ability_GetSnapshot`/name-hash),
stale-хэндл резолвится в null/0. `CEntity::IsLive`, `CAbility::IsLive`,
`CModifier::IsLive` фиксируют контракт именованно; use-after-despawn —
пустой `Option`/null-снапшот, а не UB.
Место: `sdk/include/dota/types.hpp` (Handle::Index/Serial),
`sdk/include/dota/entities.hpp` (IsLive ×3),
`host/src/schema_bridge_abi_entities.cpp` (Entity_GetSnapshot,
Data_GetRuntimeNameHash), `host/src/detail/mock_world.inl`
(монотонные хэндлы, erase при destroy). Обкатка: Suite 40, блок P6
(well-formed, но despawned: `IsValid` true, `IsLive` false, снапшот null).
Боль-закрытие: П13 (`docs/umbrella-script-pains.md`).

## P7. Octarine производные геттеры

Идеальная форма: производное состояние считается один раз на core-слое из
генерируемых raw-данных. `HeroInfo::HealthPct/ManaPct` — методы снапшота;
`DeriveVitals` — один проход `hp/max_hp/mana/max_mana → pct` (constexpr,
null-safe). `CAbility::DeliveryDelay` — полное время доставки каста
(cast point + разворот кастера + половина пинга) в одном месте вместо
математики в каждом скрипте.
Место: `sdk/include/dota/types.hpp` (VitalDerived, DeriveVitals),
`sdk/include/dota/entities.hpp` (CAbility::DeliveryDelay, CNPC::TurnTime,
HealthPct/ManaPct/EffectiveHP). Обкатка: Suite 40, блок P7 (static_assert на
null + значения из снапшота + границы DeliveryDelay).
Боль-закрытие: П12, П26, П27 (`docs/umbrella-script-pains.md`).

## P8. Octarine аксессоры спешлов

Идеальная форма: та же поверхность (типизированный аксессор на способность),
но генерируется из KV шаблоном кодогена, а не пишется руками:
`tools/codegen-rs/src/classes.rs` (форма `ReadSpecial<T>(SpecialKey::…)`),
плюс канонические `DamageDealt`/`HealAmount`/`AoERadius`/`EffectDuration`.
У Octarine — тысячи рукописных файлов, у нас — перегенерация по патчу VPK.
Место: `sdk/include/dota/generated/abilities/*.gen.hpp`,
`tools/codegen-rs/src/classes.rs`, `tools/codegen-rs/src/specials.rs`
(таблица AbilityValues). Обкатка: Suite 40, блок P4+P8 (типизированные
`LightStrikeArrayDamage/StunDuration/Aoe` + `DamageDealt`), ранее —
Suite 2 и Suite 33 (уровни, дельты талантов/шарда).
Боль-закрытие: П1, П3–П5 (`docs/umbrella-script-pains.md`).

## Замер горячего пути

Новые core-обёртки — header-inline, ноль аллокаций: OrderDecision/ReviewOrder/
ResolveStage/SubmitGated — чистые данные + один verb-вызов; IsLive — один
резолв снапшота (то же обращение, что уже делали геттеры); DeriveVitals —
constexpr на стеке вызывающего; DeliveryDelay — три чтения + арифметика.
Идеальная форма не дороже исходной практики референса ни в одной точке:
ни одного нового выделения, таблицы или скрытого состояния не добавлено
(проверка квоты — `Crt_GetQuotaUsedBytes() == 0` в конце Suite 40).
